/*
 * 跨平台终端封装（Windows / macOS / Linux）。
 * 这个文件的内容不需要掌握，无需理解，学会调用文件内的接口即可
 */

#include"platform.h"
#include<cstdio>
#include<cstdlib>
#include<string>
using namespace std;

static bool g_started = false;

static void getTerminalSize(int& rows, int& cols);  // 各平台分别实现
static void renderFrame(const string& frame);
static bool waitAnyKey();

/*
 * 整帧画面的预处理：去掉末尾换行（避免恰好占满终端时多滚一行）；
 * 如果终端放不下整帧画面，就换成一条"请放大窗口"的提示，防止画面滚动、残留
 */
static string prepareFrame(const char* frameText, bool& tooSmall) {
    tooSmall = false;
    string frame = frameText;
    while (!frame.empty() && frame[frame.size() - 1] == '\n') frame.erase(frame.size() - 1);
    int lines = 1, width = 0, maxWidth = 0;
    for (size_t i = 0; i < frame.size(); i++) {
        unsigned char ch = (unsigned char)frame[i];
        if (ch == '\033' && i + 1 < frame.size() && frame[i + 1] == '[') {
            i += 2;
            while (i < frame.size() && !((frame[i] >= 'A' && frame[i] <= 'Z') || (frame[i] >= 'a' && frame[i] <= 'z'))) i++;
            continue;
        }
        if (ch == '\n') { lines++; width = 0; continue; }
        if ((ch & 0xC0) == 0x80) continue;  // UTF-8 后续字节不占列
        width += ch >= 0x80 ? 2 : 1;        // 汉字占两列
        if (width > maxWidth) maxWidth = width;
    }
    int rows = 0, cols = 0;
    getTerminalSize(rows, cols);
    if (rows <= 0 || cols <= 0 || (lines <= rows && maxWidth < cols)) return frame;
    tooSmall = true;
    char buf[200];
    snprintf(buf, sizeof(buf), "终端窗口太小，请放大。\n需要 %d 行 %d 列\n当前 %d 行 %d 列\n放大后按任意键", lines, maxWidth + 1, rows, cols);
    return buf;
}

// 把一整帧画面覆盖到屏幕上（不闪烁）；窗口过小时等待任意键并重绘，不将按键透传给上层
void drawScreen(const char* frameText) {
    while (true) {
        bool tooSmall = false;
        string frame = prepareFrame(frameText, tooSmall);
        renderFrame(frame);
        if (!tooSmall || !waitAnyKey()) break;
    }
}

#ifdef _WIN32
static bool g_useVT = true;  // 终端是否支持 ANSI 转义序列
// ---------------------------------------------------------------- Windows
#include<windows.h>
#include<mmsystem.h>
#include<conio.h>

void hideCursor(bool hide) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;
    if (GetConsoleCursorInfo(out, &cursor)) {
        cursor.bVisible = !hide;
        SetConsoleCursorInfo(out, &cursor);
    }
}

// 程序结束时恢复终端（光标、输入模式、屏幕）
void platformShutdown() {
    if (!g_started) return;
    g_started = false;
    mciSendStringA("close bgm", nullptr, 0, nullptr);
    if (g_useVT) { fputs("\033[0m\033[?1049l", stdout); fflush(stdout); }
    hideCursor(false);
}

// 程序开始时初始化终端（隐藏光标、关闭回显、切换屏幕）
void platformInit() {
    if (g_started) return;
    g_started = true;
    SetConsoleOutputCP(CP_UTF8);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    g_useVT = GetConsoleMode(out, &mode) && SetConsoleMode(out, mode | 0x0004);  // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    atexit(platformShutdown);
    if (g_useVT) {
        fputs("\033[?1049h\033[?1007l", stdout);  // 切换到备用屏幕，退出后恢复原来的终端内容
        fflush(stdout);
    }
    hideCursor(true);
}

// 获取终端当前的行数和列数
static void getTerminalSize(int& rows, int& cols) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)) return;
    rows = info.srWindow.Bottom - info.srWindow.Top + 1;
    cols = info.srWindow.Right - info.srWindow.Left + 1;
}

static void renderFrame(const string& frame) {
    if (!g_useVT) {  // 老版本控制台：退化为 cls（会闪烁，但功能正常）
        system("cls");
        fputs(frame.c_str(), stdout);
        fflush(stdout);
        return;
    }
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {0, 0});
    string out;
    for (size_t i = 0; i < frame.size(); i++) {
        if (frame[i] == '\n') out += "\033[K";  // 擦掉本行剩余的旧内容
        out += frame[i];
    }
    out += "\033[J";  // 擦掉画面下方的旧内容
    fputs(out.c_str(), stdout);
    fflush(stdout);
}

static bool waitAnyKey() {
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) _getch();
    }
    int ch = _getch();
    if (ch == EOF) return false;
    if (ch == 0 || ch == 224) return _getch() != EOF;
    return true;
}

void playBgm(const char* path){
    static std::string current;
    std::string next = path ? path : "";
    if (current == next) return;
    current = next;
    mciSendStringA("close bgm", nullptr, 0, nullptr);
    if (next.empty()) return;
    std::string cmd = "open \"audio/" + next + ".mp3\" type mpegvideo alias bgm";
    mciSendStringA(cmd.c_str(), nullptr, 0, nullptr);
    mciSendStringA("play bgm repeat", nullptr, 0, nullptr);
}

#else
// ------------------------------------------------------- macOS / Linux
#include<sys/ioctl.h>
#include<sys/select.h>
#include<termios.h>
#include<unistd.h>

static struct termios g_oldTerm;

void hideCursor(bool hide) {
    fputs(hide ? "\033[?25l" : "\033[?25h", stdout);
    fflush(stdout);
}

// 程序结束时恢复终端（光标、输入模式、屏幕）
void platformShutdown() {
    if (!g_started) return;
    g_started = false;
    tcsetattr(STDIN_FILENO, TCSANOW, &g_oldTerm);
    fputs("\033[0m\033[?1049l", stdout);  // 离开备用屏幕
    hideCursor(false);
}

// 程序开始时初始化终端（隐藏光标、关闭回显、切换屏幕）
void platformInit() {
    if (g_started) return;
    g_started = true;
    tcgetattr(STDIN_FILENO, &g_oldTerm);
    struct termios raw = g_oldTerm;
    raw.c_lflag &= ~(ICANON | ECHO);  // 不等回车、不回显（保留 Ctrl+C）
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    atexit(platformShutdown);
    /*
     * 切换到备用屏幕（不留滚动记录），隐藏光标。
     */
    fputs("\033[?1049h", stdout);
    hideCursor(true);
}

// 获取终端当前的行数和列数
static void getTerminalSize(int& rows, int& cols) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0) return;
    rows = ws.ws_row;
    cols = ws.ws_col;
}

static void renderFrame(const string& frame) {
    string out = "\033[H";  // 光标回到左上角，直接覆盖旧画面
    for (size_t i = 0; i < frame.size(); i++) {
        if (frame[i] == '\n') out += "\033[K";
        out += frame[i];
    }
    out += "\033[J";
    fputs(out.c_str(), stdout);
    fflush(stdout);
}

static bool waitAnyKey() {
    unsigned char ch = 0;
    if (read(STDIN_FILENO, &ch, 1) <= 0) return false;
    if (ch == 0x1b) {  // Consume trailing bytes of an ANSI escape sequence.
        while (true) {
            fd_set rfds;
            struct timeval tv = {0, 10000};
            FD_ZERO(&rfds);
            FD_SET(STDIN_FILENO, &rfds);
            if (select(STDIN_FILENO + 1, &rfds, nullptr, nullptr, &tv) <= 0) break;
            if (read(STDIN_FILENO, &ch, 1) <= 0) break;
        }
    }
    return true;
}

void playBgm(const char*) {}

#endif
