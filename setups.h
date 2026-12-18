#pragma once

#include<functional>
#include<cstddef>
#include<cstdio>
#include<queue>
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

enum SkillTarget{
	SkillEnemy,
	SkillAlly,
	SkillOtherAlly,
	SkillLowestHpAlly,
	SkillSelf,
	SkillAllAllies,
	SkillAllEnemies,
	SkillAllEnemiesIgnoreHide
};

struct skillComponent{
	SkillTarget target = SkillEnemy;
	int targ = 1; // Max targets picked in manual/random modes (ignored by SkillSelf / SkillLowestHpAlly / SkillAll*).
	bool allowrepeatatk = false;
	bool affectedbymock = false;
	std::function<void(Fight &battle,char_bat &self,char_bat &targ)> effect;
	skillComponent() = default;
	skillComponent(SkillTarget t,std::function<void(Fight&,char_bat&,char_bat&)> fn,bool mock = false)
		: target(t),affectedbymock(mock),effect(std::move(fn)){}
	skillComponent(SkillTarget t,int n,std::function<void(Fight&,char_bat&,char_bat&)> fn,bool mock = false,bool repeat = false)
		: target(t),targ(n),allowrepeatatk(repeat),affectedbymock(mock),effect(std::move(fn)){}
};

constexpr int PERMANENT_TURNS = 799; // Independent buff duration representing permanent battle effects (since round > 99 loses).

struct Attack{
	int mode = 0; // 0: no hit, 1: physical, 2: arts, 3: mixed, 4: healing.
	int combo = 1; // Strike count per attack or skill hit.
	int targ = 0; // Target count (0 defaults to 1 for skills; combatants initialize to 1).
	int hitAll = 0; // > 0 means normal attacks hit all targetable opponents.
	int allowrepeatatk = 0; // > 0 allows multi-target attacks/skills to pick the same target repeatedly.
	int splashrange = 0; // Max formation index gap for splash damage (0 disables splash).
	int splashMainrate = 100; // Normal-attack primary target damage % of ATK when splashrange > 0.
	int splashrate = 100; // Splash damage as a percentage of ATK.
	int defpierce = 0; // Physical DEF ignore % (multiplicative with skill defpierce).
	int respierce = 0; // Arts RES ignore flat value (additive with skill respierce).
};

struct skill : public Attack{
	std::string name;
	int needsp = 0; // SP required to cast. -1 denotes a passive-only skill.
	int last = 0; // 0: instant, positive: duration in turns, -1: permanent.
	int firsp = 0; // Starting SP for each battle.
	int atk_C = 0; // Flat damage parameter for skill effects.
	int atk_rate = 0; // Skill damage as a percentage of ATK.
	int upatk_c = 0,upatk_rate = 0; // Flat ATK and percentage ATK changes.
	int updef_c = 0,updef_rate = 0; // Flat DEF and percentage DEF changes.
	int uphp = 0; // Immediate HP change. A negative value costs HP.
	int upmaxhp_c = 0,upmaxhp_rate = 0; // Flat and percentage max HP changes (current HP scales proportionally).
	int upres_c = 0; // Flat change in arts resistance.
	int anothermode_rate = 0,anothermode_c = 0; // Secondary opposite-mode damage (% of ATK and flat bonus); active when mode is 1 or 2.
	int anti_def_c = 0,anti_def_rate = 0; // Signed flat DEF and percentage DEF changes on the enemy.
	int anti_atk_rate = 0,anti_atk_c = 0; // Signed percentage ATK and flat ATK changes on the enemy.
	int anti_res = 0; // Signed change in the enemy's arts resistance.
	int up_combo = 0; // Extra hits for an attack or during a buff.
	int stunself = 0,anti_stun = 0; // Actions the caster or enemy loses to stun.
	int silentime = 0; // Enemy turns in which skills cannot be used.
	int anti_fragile = 0; // Extra damage taken (%) applied to the target.
	int begin_upbullets = 0,done_upbullets = 0; // Ammo changes used by the cast and cleanup callbacks.
	int ammoCost = 0; // Bullets spent once when the skill is cast.
	int up_tar = 0; // Extra normal attack targets during a buff.
	int self_fragile = 0; // Extra damage taken (%) applied to the caster.
	int protection = 0; // Damage reduction (%) granted to the buff recipient.
	bool consumeact = false; // Whether casting uses the character's action for this round.
	bool hindertick = false; // true: off-hand continuing skill (gains SP and accepts SP charge while continuing).
	std::string descrip; // Text displayed in the character menu.
	std::function<bool(Fight &battle,const char_bat &self)> canCast; // Optional enemy AI cast check (false skips casting).
	std::vector<skillComponent> effects; // Ordered components executed when the skill is cast.
	std::vector<skillComponent> effectvanish; // Optional components executed on natural expiration (or caster defeat).
	std::vector<skillComponent> effectManualVanish; // Optional override components executed when stopped manually.
	skill() = default;
	skill(std::string n,int m,int nsp,int l,int fsp = 0)
		: name(std::move(n)),needsp(nsp),last(l),firsp(fsp){ mode = m; }
	int actualAmmo();
};

enum WeaponKind{RifleKind,WandKind,SwordKind,ArmorKind};

struct weapon{
	int atk = 0,def = 0,res = 0,star = 0,sumhave = 0,kind = 0;
	int id = -1;
	bool usebullets = false;
	int extraFirstAmmo = 0;
	std::string name,descrip;
	std::string displayName() const;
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

struct accompanyDamage{
	char_bat *exct = nullptr; // Buff caster whose panel ATK and pierce/erode drive the bonus damage.
	int mode = 1;             // 1: physical, 2: arts.
	int rate = 0;             // Percentage of exct's panel ATK.
	int C = 0;                // Flat attack bonus added after rate%.
	int maxCombo = 0;         // Max hits per attack (0 = unlimited).
	bool operator==(const accompanyDamage &o) const{
		return exct == o.exct && mode == o.mode && rate == o.rate && C == o.C && maxCombo == o.maxCombo;
	}
};

struct char_bat : public Attack{
	std::string name;
	int bullets = 0,hp = 0,maxhp = 0,upmaxhp_c = 0,upmaxhp_rate = 0,sp = 0,res = 0,upres_c = 0,def = 0,updef_c = 0,updef_rate = 0;
	int atk = 0,upatk_c = 0,upatk_rate = 0,stun = 0,silent = 0,fragile = 0,protection = 0,inskill = 0; // stun/silent are ref-counted (> 0 active).
	bool insupply = false,alive = false,acted = false;
	int stunresist = 0; // > 0 means immune to stun.
	int hprecovery = 0; // HP restored automatically at the end of this side's turn.
	int wither = 0; // HP lost automatically at the start of this side's turn (cannot reduce HP below 1).
	int revive = 0;
	int mockery = 0; // Taunt priority level (higher values draw opponent targeting first).
	int hidden = 0; // > 0 blocks opponent targeting unless attacker has anti_hide > 0.
	int anti_hide = 0; // > 0 ignores opponent hidden when targeting.
	int star = 0; // 5/6 for playable characters, 0 for enemies (controls displayName color).
	int birth_round = 1; // 1-based battle round when this combatant entered the field.
	std::vector<int> atkrate; // Independent multiplicative attack-rate buffs (%).
	std::vector<int> defrate; // Independent multiplicative defense-rate buffs (%).
	std::vector<accompanyDamage> accompanyDamages; // Skill-bound bonus damage triggers on normal attacks.
	std::queue<std::function<void(Fight &battle,char_bat &self)>> reviveffect; // FIFO callbacks run immediately upon revive.
	std::vector<std::function<void(Fight &battle,char_bat &self)>> deathEffect; // Callbacks run on permanent defeat before skill-bound rollback.
	std::function<std::vector<int>(const char_bat &self,const char_bat targets[],int size)> selectTargets; // Custom enemy targeting override.
	skill sk;
	weapon wea;
	char_bat(){ targ = 1; }
	std::string displayName() const;
	std::vector<int> shuffledTargets(const char_bat targets[],int size,bool useMockery = true,bool checkHidden = true) const;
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
	funcbool allowCancel = truefunc;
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
