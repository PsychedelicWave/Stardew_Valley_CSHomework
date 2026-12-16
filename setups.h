#pragma once

#include<functional>
#include<cstddef>
#include<cstdio>
#include<string>
#include<utility>
#include<vector>
#include<sstream>

typedef std::function<void()> funcvoid;
typedef std::function<bool()> funcbool;

extern std::ostringstream framecontent;

template<class... Args>
void frameprintf(const char *format,Args... args){
    // Format text with printf syntax and append it to the off-screen frame buffer.
    int len = std::snprintf(nullptr,0,format,args...);
    if(len <= 0)return;

    std::vector<char> text(static_cast<std::size_t>(len) + 1);
    std::snprintf(text.data(),text.size(),format,args...);
    framecontent.write(text.data(),len);
}

std::string colorizeIntFormat(const char *format);

template<class... Args>
void frameprintfColor(const char *format,Args... args){
    // Like frameprintf, wrapping every %...d specifier (and trailing %%) in CLR_BLUE.
    const std::string colored = colorizeIntFormat(format);
    frameprintf(colored.c_str(),args...);
}

void clearScreen();
void drawframe();
int GetDirection();
std::string direct_to_name(int x);
void waitforreturn(std::string footer = "\n\nPress [c] or [Enter] to return");
std::size_t visibleWidth(const std::string &text);

constexpr const char *CLR_RESET  = "\033[0m";
constexpr const char *CLR_RED    = "\033[91m";
constexpr const char *CLR_CYAN   = "\033[96m";
constexpr const char *CLR_BLUE   = "\033[94m";
constexpr const char *CLR_GOLD5  = "\033[38;5;222m";
constexpr const char *CLR_GOLD6  = "\033[38;5;220m";
constexpr const char *CLR_ORANGE = "\033[38;5;208m";
constexpr const char *CLR_GREEN  = "\033[32m";
constexpr const char *CLR_BGREEN = "\033[92m";
constexpr const char *CLR_GRAY   = "\033[38;5;247m";
constexpr const char *CLR_PURPLE = "\033[38;5;135m";

inline std::string colorNum(int value){ return std::string(CLR_BLUE) + std::to_string(value) + CLR_RESET; }
std::string colorizeValues(const std::string &text);
int W_cos(int x);
int between(int le,int targ,int ri);
void linepreep(const char st[],int minisec);
void linepreep(std::string st,int minisec);
void exprinp(const char st[],int minisec);
void exprinp(std::string st,int minisec);
std::string code(std::string str);

const int catalogCapacity = 110;

struct char_bat;
struct Fight;

enum SkillTarget{SkillEnemy,SkillAlly,SkillSelf,SkillAllAllies,SkillAllEnemies};

struct skill{
	std::string name;
	int mode; // 0: no hit, 1: physical, 2: arts, 3: mixed, 4: healing.
	int needsp; // SP required to cast. -1 denotes a passive-only skill.
	int last; // 0: instant, positive: duration in turns, -1: permanent.
	int firsp; // Starting SP for each battle.
	int atk_C = 0; // Flat damage parameter for skill effects.
	int atk_rate = 0; // Skill damage as a percentage of ATK.
	int combo = 1; // Skill damage times.
	int tar = 0; // Number of cast targets. 0 defaults to one.
	int upatk_c = 0,upatk_rate = 0; // Flat ATK and percentage ATK changes.
	int updef_c = 0,updef_rate = 0; // Flat DEF and percentage DEF changes.
	int uphp = 0; // Immediate HP change. A negative value costs HP.
	int upres_c = 0; // Flat change in arts resistance.
	int anothermode_rate = 0,anothermode_c = 0; // Secondary opposite-mode damage (% of ATK and flat bonus); active when mode is 1 or 2.
	int anti_def_c = 0,anti_def_rate = 0; // Signed flat DEF and percentage DEF changes on the enemy.
	int anti_atk_rate = 0,anti_atk_c = 0; // Signed percentage ATK and flat ATK changes on the enemy.
	int anti_res = 0; // Signed change in the enemy's arts resistance.
	int up_combo = 0; // Extra hits for an attack or during a buff.
	int stunself = 0,anti_stun = 0; // Actions the caster or enemy loses to stun.
	int silentime = 0; // Enemy turns in which skills cannot be used.
	int anti_weak = 0; // Extra damage taken by the enemy, in percentage points.
	int begin_upbullets = 0,done_upbullets = 0; // Ammo changes used by the cast and cleanup callbacks.
	int ammoCost = 0; // Bullets spent once when the skill is cast.
	int up_tar = 0; // Extra normal attack targets during a buff.
	int selfweak = 0; // Change in damage taken by the buff recipient. Negative grants protection.
	int splutterange = 0; // Max formation index gap for splash damage on instant skills (0 disables splash).
	int spluttercoefficient = 100; // Splash damage as a percentage of ATK.
	bool allowrepeatatk = false; // Allow multi-target skills (tar > 1) to target the same unit repeatedly.
	bool consumeact = false; // Whether casting uses the character's action for this round.
	bool hindertick = false; // true: off-hand continuing skill (gains SP and accepts SP charge while continuing).
	SkillTarget target = SkillEnemy; // Which side or set of characters the skill can target.
	std::string descrip; // Text displayed in the character menu.
	std::function<void(Fight &battle,char_bat &self,char_bat &targ)> effect; // Runs once per chosen target.
	std::function<void(Fight &battle,char_bat &self,char_bat &targ)> effectvanish; // Optional cleanup for each target of a timed skill.
	int actualAmmo();
};

enum WeaponKind{RifleKind,WandKind,SwordKind,ArmorKind};

struct weapon{
	int atk,def,res,star,sumhave,kind;
	int id = -1;
	bool usebullets;
	int extraFirstAmmo = 0;
	std::string name,descrip;
};

struct character{
	std::string name;
	int mode,hp,res,def,atk,star,kind,firbullets,combo;
	int id = -1;
	bool have;
	skill *sk = nullptr;
	weapon *wea = nullptr;
	std::string displayName() const;
};

struct char_bat{
	std::string name;
	int bullets,mode,hp,maxhp,sp,res,upres_c,def,updef_c,updef_rate;
	int atk,upatk_c,upatk_rate,stun,silent,combo,weaken,targ,inskill; // stun/silent are ref-counted (> 0 active). combo is hit count.
	bool insupply,alive,acted;
	int hitAll = 0; // > 0 means normal attacks hit all living opponents.
	int stunresist = 0; // > 0 means immune to stun.
	int hprecovery = 0; // HP restored automatically at the end of this side's turn.
	int revive = 0;
	int normalAtkRate = 100; // Normal-attack primary target damage percentage of ATK.
	int splutterange = 0; // Max formation index gap for normal-attack splash damage (0 disables splash).
	int spluttercoefficient = 100; // Normal-attack splash damage as a percentage of ATK.
	int allowrepeatatk = 0; // > 0 allows multi-target normal attacks (targ > 1) to hit the same enemy repeatedly.
	int star = 0; // 5/6 for playable characters, 0 for enemies (controls displayName color).
	skill sk;
	weapon wea;
	std::string displayName() const;
};

constexpr short shopWeapon = 0,shopCharacter = 1,shopItem = 2;

struct shopthing{
	int itemId = -1;
	short tybuy = shopWeapon;
	int sunning; // Price in gold.
	int id = -1;
};

extern weapon weaponpin[catalogCapacity];
extern character Nullchar;
extern character charapin[catalogCapacity];
extern shopthing shopweapin[catalogCapacity],shopcharpin[catalogCapacity];

const char *weaponkindname(int kind);
void initSkill(skill &item,const std::string &name,int mode,int needsp,int last,int firsp = 0,bool consumeact = false);
void initWeapon(int id,const std::string &name,int kind,int star,int atk,int def,int res);
void initCharacter(int id,const std::string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon *wea,
                   bool have,int combo = 1);
void initCharacter(int id,const std::string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int combo = 1);
void wea(int itemId,int price,int id);
void cha(int itemId,int price,int id);

extern funcvoid nullfunc;
extern funcbool truefunc,falsefunc;
extern std::vector<std::pair<funcbool,std::string> > nullreq;

struct menuoption{
	std::string name;
	funcvoid func = nullptr;
	std::vector<std::pair<funcbool,std::string> > openrequire;
	funcbool disabled;
};

struct menu{
	funcvoid pre = nullptr;
	std::vector<menuoption>opts;
	std::string footer = "Press [c] to return";
	funcvoid onB = nullptr;
	std::function<void(int)> onBIndex = nullptr;
	void add(const std::string &name,const funcvoid &func,const std::vector<std::pair<funcbool,std::string> > &req = nullreq,const funcbool &disabled = falsefunc);
};

void drawmenu(const menu &pmenu,int now,const char *marker = "     \u2190");
void showmenu(menu &pmenu,const funcbool &exitmenu = falsefunc);
bool confirmmenu(funcvoid pre);
void showinventory(menu &pmenu,const char *empty,const funcbool &exitmenu = falsefunc);

const int maxPlayerLevel = 30;
extern int lvneed[maxPlayerLevel + 1];

enum class mapcnt;

enum gameItemId{
	carrotId,carrotSeedId,pumpkinId,pumSeedId,woodId,rockId,mineId,axeId,pickaxeId,hoeId,giCount
};
constexpr int gameItemCount = static_cast<int>(gameItemId::giCount);
struct gameitem{
	int stock = 0;
	gameItemId id;
	std::string name;
	bool equippable;
	int edible;//when >0 shows how much stamina recovery when eat it.whten = 0,not edible.
};

extern gameitem categoryThings[gameItemCount];
extern shopthing shopitempin[gameItemCount];

struct play{
	std::string name,per_sig;
	int lv,exp,gold,day,stamina,maxstamina;
	int locX,locY; // Row, column.
	mapcnt maploc;
	gameitem* equipment;
	int facing = 4; // Same arrow codes as GetDirection.
};

extern play player;

struct settle{
	int expextra,goldextra,exp,goldex;
	funcbool extraif;
	funcvoid extrado,onwin;
	settle(int x,int y,int z,int w,funcbool eif = []{return false;},funcvoid edo = []{})
		:expextra(w),goldextra(z),exp(y),goldex(x),extraif(std::move(eif)),
		 extrado(std::move(edo)){} // Configure rewards: x/y=normal gold/EXP, z/w=extra (first-clear) gold/EXP, eif/edo=extra condition/hook.
};

struct task{
	std::vector<funcbool> req{};
	std::string name,descrip;
	settle award{0,0,0,0};
	bool accepted = false;
	weapon *weaponReward = nullptr;
	character *weaponRecipient = nullptr;
	bool judgeAccompolished() const;
};
constexpr int tasktot = 5;
extern task alltasks[tasktot];
