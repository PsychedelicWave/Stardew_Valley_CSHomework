#pragma once

#include<array>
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
void waitforreturn();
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

enum SkillTarget{SkillEnemy,SkillAlly,SkillSelf};

struct skill{
	std::string name;
	int mode; // 0: no hit, 1: physical, 2: arts, 3: mixed, 4: healing.
	int needsp; // SP required to cast. -1 denotes a passive-only skill.
	int last; // 0: instant, positive: duration in turns, -1: permanent.
	int firsp; // Starting SP for each battle.
	int atk_C = 0; // Flat damage parameter for skill effects.
	int atk_rate = 0; // Skill damage as a percentage of ATK.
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
	int up_tar = 0; // Extra normal attack targets during a buff.
	int selfweak = 0; // Change in damage taken by the buff recipient. Negative grants protection.
	bool consumeact = false; // Whether casting uses the character's action for this round.
	SkillTarget target = SkillEnemy; // Side from which the cast target is chosen.
	std::string descrip; // Text displayed in the character menu.
	std::function<void(Fight &battle,char_bat &self,char_bat &targ)> effect; // Runs once per chosen target.
	std::function<void(Fight &battle,char_bat &self,char_bat &targ)> effectvanish; // Optional cleanup for each target of a timed skill.
	std::function<int(const char_bat &self,const char_bat &targ,int damage)> modifyDamage; // Adjusts outgoing damage after mitigation.
	std::function<void(char_bat &self)> revive; // Runs once on lethal damage for this character's battle copy.
};

enum WeaponKind{RifleKind,WandKind,SwordKind,ArmorKind};

struct weapon{
	int atk,def,res,star,sumhave,kind;
	int id = -1;
	bool usebullets;
	std::string name;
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
	skill sk;
	weapon wea;
	int nextAtkBonus = 0; // Flat ATK bonus spent on the next normal attack action.
};

struct shopthing{
	int itemId = -1;
	bool tybuy; // true: character, false: weapon
	int sunning,nlv;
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
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int firbullets = 0,int combo = 1);
void wea(int itemId,int price,int level,int id);
void cha(int itemId,int price,int level,int id);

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
	void add(const std::string &name,const funcvoid &func,const std::vector<std::pair<funcbool,std::string> > &req = nullreq,const funcbool &disabled = falsefunc);
};

void drawmenu(const menu &pmenu,int now,const char *marker = "     \u2190");
void showmenu(menu &pmenu,const funcbool &exitmenu = falsefunc);

extern int lvneed[101];

struct play{
	std::string name,per_sig;
	int lv,exp,gold;
};
extern play player;

struct team{
	character *ch[5]{};
	std::string teamname;
};

extern team playerteam;

char_bat charcpy(const character &char2);

template <std::size_t N>
std::array<char_bat,N> charcpy(const character (&characters)[N]){
	std::array<char_bat,N> battle{};
	for(std::size_t i = 0;i < N;i++)battle[i] = charcpy(characters[i]);
	return battle;
}

template <std::size_t N>
std::array<char_bat,N> charcpy(character *const (&characters)[N]){
	std::array<char_bat,N> battle{};
	for(std::size_t i = 0;i < N;i++){
		if(characters[i])battle[i] = charcpy(*characters[i]);
	}
	return battle;
}

double cal_atk(const char_bat &subj);
double cal_def(const char_bat &subj);
int cal_res(const char_bat &subj);

struct settle{
	int expextra,goldextra,exp,goldex;funcbool extraif;funcvoid extrado;
	settle(int x,int y,int z,int w,funcbool eif = falsefunc,funcvoid edo = nullfunc){goldex =x,exp=y,goldextra=z,expextra=w,extraif=eif,extrado=edo;}
};

struct Fight{
	private:
	int alsum,ensum;int alleft,enleft;
	char_bat chara[5],frisk[5];std::string fightname;settle done{0,0,0,0};
	struct SkillStat{
		char_bat *caster,*target;
		int char_bat::*field;
		int amount;
	};
	struct SkillCastTarget{
		char_bat *caster,*target;
	};
	std::vector<SkillStat> skillStats;
	std::vector<SkillCastTarget> skillCastTargets;
	bool endgame();
	void updatealive(char_bat side[],int size);
	void skill_done(char_bat &self);
	void tickSkill(char_bat &self);
	void skillmenu(int i);
	void atkmenu(int i);
	void changesupply(int i);
	void opt_menu(int i);
	bool fightmain();
	void printfightUI();
	int cal_dam(const char_bat &subj,const char_bat &obj);
	void syncalive();
	void applyDamage(const char_bat &self,char_bat &targ,int damage,int mode);
	void applySkill(char_bat &self,char_bat &targ);
	void settlement();
	public:
	void dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits = 1);
	// Apply a signed change to a battle stat and undo it when a timed skill expires.
	void addSkillStat(char_bat &self,char_bat &targ,int char_bat::*field,int amount);
	void fight(int y,char_bat en[],std::string fightn,settle z);
};
