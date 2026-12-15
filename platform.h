#pragma once

/*
 * 跨平台终端封装（Windows / macOS / Linux）。
 * 这个文件的内容不需要掌握，无需理解，学会调用文件内的接口即可
 */

void platformInit();      // 程序开始时调用一次：关闭回显、隐藏光标
void platformShutdown();  // 程序结束前调用（也会在退出时自动调用）

void hideCursor(bool hide);

// 把一整帧画面（含 '\n' 的字符串）覆盖到屏幕上，不会闪烁
void drawScreen(const char* frame);

void playBgm(const char* path);