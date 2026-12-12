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

struct skill{
	std::string name; // Modes are 0 (no attack), 1 (physical), 2 (arts), 3 (mixed damage), and 4 (healing).
	int mode,needsp,last,firsp,atk_C = 0,atk_rate = 0,tar = 0,upatk_c = 0,upatk_rate = 0,updef_c = 0,updef_rate = 0;
	int uphp = 0,upres_c = 0,anothermode = 0,anti_def_c = 0,anti_def_rate = 0; //anothermode:change the damage mode to <anothermode> prefix_anti:means dothis to enemy
	int anti_atk_rate = 0,anti_atk_c = 0,anti_res = 0,up_combo = 0,stunself = 0,anti_stun = 0;
	int silentime = 0,anti_weak = 0,begin_upbullets = 0,done_upbullets = 0,up_tar = 0,selfweak = 0;//silentim: slient your enemy for <silentim> rounds.up_tar:increase normal attack targets
	bool consumeact = false;
	std::string descrip;
	std::function<void(Fight &battle,char_bat &self,char_bat &targ)> effect;
}; // needsp = -1 means passive. last = -1 means permanent.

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

double cal_atk(char_bat subj);
double cal_def(char_bat subj);
int cal_res(char_bat subj);
void skill_done(char_bat);

struct settle{
	int expextra,goldextra,exp,goldex;funcbool extraif;funcvoid extrado;
	settle(int x,int y,int z,int w,funcbool eif = falsefunc,funcvoid edo = nullfunc){goldex =x,exp=y,goldextra=z,expextra=w,extraif=eif,extrado=edo;}
};

struct Fight{
	private:
	int alsum,ensum;int alleft,enleft;
	char_bat chara[5],frisk[5];std::string fightname;settle done{0,0,0,0};
	bool endgame();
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
	void dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate);
	void fight(int y,char_bat en[],std::string fightn,settle z);
};
