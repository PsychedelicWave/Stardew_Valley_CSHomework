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
    int len = std::snprintf(nullptr,0,format,args...);
    if(len <= 0)return;

    std::vector<char> text(static_cast<std::size_t>(len) + 1);
    std::snprintf(text.data(),text.size(),format,args...);
    framecontent.write(text.data(),len);
}

void clearScreen();
void drawframe();
int GetDirection();
std::string direct_to_name(int x);
void waitforreturn(std::string footer = "\n\nPress [c] to return");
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
	int anothermode = 0; // Replacement damage mode for effects that change it.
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
	std::string name,descrip;
};

struct character{
	std::string name;
	int mode,hp,res,def,atk,star,kind,firbullets,combo;
	int id = -1;
	bool have;
	skill *sk = nullptr;
	weapon *wea = nullptr;
};

struct char_bat{
	std::string name;
	int bullets,mode,hp,maxhp,sp,res,upres_c,def,updef_c,updef_rate;
	int atk,upatk_c,upatk_rate,stun,silent,combo,weaken,targ,inskill; // combo is the number of hits. insupply indicates reload mode.
	bool insupply,alive,acted;
	bool hitAll = false; // Normal attacks hit all living opponents.
	bool stunresist = false; // Immune to stun and silence control effects.
	int hprecovery = 0; // HP restored automatically on each tickSkill.
	int revive = 0;
	skill sk;
	weapon wea;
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
                   bool have,int firbullets = 0,int combo = 1);
void initCharacter(int id,const std::string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int firbullets = 0,int combo = 1);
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
		 extrado(std::move(edo)){}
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
