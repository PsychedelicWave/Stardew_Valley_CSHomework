#include"setups.h"
#include"platform.h"

#include<algorithm>
#include<cassert>
#include<cstddef>
#include<cctype>
#include<windows.h>
#include<conio.h>

using namespace std;

ostringstream framecontent;

void clearScreen(){
	framecontent.str("");
	framecontent.clear();
}

void drawframe(){
	drawScreen(framecontent.str().c_str());
}

int GetDirection(){
    while(_kbhit()){
        int ch = _getch();
        if(ch == 0 || ch == 224)_getch();
    }
    int ret = 7;
    while(ret == 7){
        int ch = _getch();
        if(ch == 0 || ch == 224){
            switch(_getch()){
                case 72: ret = 2; break; // Up arrow
                case 75: ret = 1; break; // Left arrow
                case 77: ret = 3; break; // Right arrow
                case 80: ret = 4; break; // Down arrow
            }
        }
		else if(ch == 'c' || ch == 'C')ret = 0;
		else if(ch == '\r')ret = 6;
    }
    return ret;
}

void waitforreturn(){
	frameprintf("\n\nPress [c] to return");
	drawframe();
	while(GetDirection() != 0){}
}

int W_cos(int x){
	if(!x)return 0;
	return 1 + W_cos(x / 10);
}

int between(int le,int targ,int ri){
	return max(min(targ,ri),le);
}

void linepreep(const char st[],int minisec){
	frameprintf("%s\n",st);
	drawframe();
	Sleep(minisec);
}
void exprinp(const char st[],int minisec){
	frameprintf("%s",st);
	drawframe();
	Sleep(minisec);
}
void linepreep(string st,int minisec){linepreep(st.c_str(),minisec);}
void exprinp(string st,int minisec){exprinp(st.c_str(),minisec);}

void initSkill(skill &item,const string &name,int mode,int needsp,int last,int firsp/* = 0*/,bool consumeact/*=false*/){
	item = skill{name,mode,needsp,last,firsp};
	item.consumeact = consumeact;
}

const char *weaponkindname(int kind){
	switch(kind){
		case RifleKind:return "Rifle";
		case WandKind:return "Wand";
		case SwordKind:return "Sword";
		case ArmorKind:return "Armor";
		default:return "Unknown";
	}
}

weapon weaponpin[catalogCapacity];
void initWeapon(int id,const string &name,int kind,int star,int atk,int def,int res){
	assert(id >= 0 && id < catalogCapacity);
	assert(weaponpin[id].id == -1 || weaponpin[id].name == name);
	weaponpin[id] = weapon{atk,def,res,star,0,kind,id,kind == RifleKind,name};
}

character Nullchar;

character charapin[catalogCapacity];
void initCharacter(int id,const string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int firbullets/*=0*/,int combo/*=1*/){
	assert(id >= 0 && id < catalogCapacity);
	assert(charapin[id].id == -1 || charapin[id].name == name);
	charapin[id] = character{name,mode,hp,res,def,atk,star,kind,firbullets,combo,id,have,&sk,&wea};
}

shopthing shopweapin[catalogCapacity],shopcharpin[catalogCapacity];
void wea(int itemId,int price,int floor,int id){
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && weaponpin[itemId].id == itemId);
	assert((shopweapin[id].id == -1 || shopweapin[id].itemId == itemId) && shopcharpin[id].id == -1);
	shopweapin[id] = shopthing{itemId,false,price,floor,id};
}

void cha(int itemId,int price,int floor,int id){
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && charapin[itemId].id == itemId);
	assert((shopcharpin[id].id == -1 || shopcharpin[id].itemId == itemId) && shopweapin[id].id == -1);
	shopcharpin[id] = shopthing{itemId,true,price,floor,id};
}

funcvoid nullfunc = []{};
funcbool truefunc = []{return true;};
funcbool falsefunc = []{return false;};
vector<pair<funcbool,string> > nullreq;

void menu::add(const string &name,const funcvoid &func,const vector<pair<funcbool,string> > &req/*=nullreq*/,const funcbool &disabled/*=falsefunc*/){
	opts.push_back(menuoption{name,func,req,disabled});
}

void drawmenu(const menu &pmenu,int now,const char *marker/*="     \u2190"*/){
	int siz = (int)pmenu.opts.size();
	for(int i = 0;i < siz;i++){
		frameprintf("\n%s",pmenu.opts[i].name.c_str());
		if(now == i)frameprintf("%s",marker);
	}
	frameprintf("\n\n%s",pmenu.footer.c_str());
}

void showmenu(menu &pmenu,const funcbool &exitmenu/*=falsefunc*/){
	int now = 0;
    while(!exitmenu()){
        clearScreen();
        if(pmenu.pre)pmenu.pre();
        const int siz = (int)pmenu.opts.size();
        if(now >= siz || pmenu.opts[now].disabled()){
            now = 0;
            while(now < siz && pmenu.opts[now].disabled())now++;
        }
        if(now == siz)return;
        drawmenu(pmenu,now);
        drawframe();
        int intge = GetDirection();
		while(intge != 0 && intge != 6){
			if(intge == 2 || intge == 4){
				const int step = intge == 2 ? -1 : 1;
				int next = now + step;
				while(next >= 0 && next < siz && pmenu.opts[next].disabled())next += step;
				if(next >= 0 && next < siz){
					now = next;
					break;
				}
			}
			intge = GetDirection();
		}
		if(intge == 0)break;
		if(intge == 6){
			bool canex = true;
			for(int i = 0;i < pmenu.opts[now].openrequire.size();i++){
				if(!(pmenu.opts[now].openrequire[i].first())){
					linepreep("\n"+pmenu.opts[now].openrequire[i].second,2000);canex = false;break;
				}
			}
			if(canex && pmenu.opts[now].func)pmenu.opts[now].func();
		}
	}
}

void showinventory(menu &pmenu,const char *empty,const funcbool &exitmenu/*=falsefunc*/){
	if(pmenu.opts.empty()){
		clearScreen();
		if(pmenu.pre)pmenu.pre();
		frameprintf("%s",empty);
		waitforreturn();
		return;
	}
	showmenu(pmenu,exitmenu);
}

// Each entry is the EXP cost to reach the level at that index.
int lvneed[maxPlayerLevel + 1] = {
	0,0,20,30,45,60,80,100,125,155,190,
	230,275,325,380,440,505,575,650,730,815,
	905,1000,1100,1205,1315,1430,1550,1675,1805,1940
};

play player;

team playerteam = team{{&Nullchar,&Nullchar,&Nullchar,&Nullchar,&Nullchar},"Your Team"};

double cal_atk(const char_bat &subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);}
double cal_def(const char_bat &subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);}
int cal_res(const char_bat &subj){return between(0,subj.res + subj.wea.res + subj.upres_c,100);}

bool Fight::endgame(){return !alleft || !enleft;}

void Fight::addSkillStat(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once/*=false*/){
	if(!amount)return;
	if(self.inskill > 0){
		if(once && any_of(skillStats.begin(),skillStats.end(),[&](const SkillStat &change){
			return change.caster == &self && change.target == &targ && change.field == field;
		}))return;
		skillStats.push_back({&self,&targ,field,amount});
	}
	targ.*field += amount;
}

void Fight::skill_done(char_bat &self){
	if(self.inskill <= 0)return;
	self.inskill = 0;
	skillStats.erase(remove_if(skillStats.begin(),skillStats.end(),[&](const SkillStat &change){
		if(change.caster != &self)return false;
		change.target->*change.field -= change.amount;
		return true;
	}),skillStats.end());
	vector<char_bat*> targets;
	for(const SkillCastTarget &cast : skillCastTargets){
		if(cast.caster == &self)targets.push_back(cast.target);
	}
	skillCastTargets.erase(remove_if(skillCastTargets.begin(),skillCastTargets.end(),[&](const SkillCastTarget &cast){
		return cast.caster == &self;
	}),skillCastTargets.end());

	if(targets.empty())return;
	if(auto effectvanish = self.sk.effectvanish){
		for(char_bat *target : targets)effectvanish(*this,self,*target);
		syncalive();
	}
}

void Fight::tickSkill(char_bat &self){
	if(self.sp < self.sk.needsp && !self.inskill)self.sp++;
	if(self.stun)self.stun--;
	if(self.silent)self.silent--;
	// Expiration can apply a status for the next action.
	if(self.inskill == 1)skill_done(self);
	else if(self.inskill > 1)self.inskill--;
}

void Fight::updatealive(char_bat side[],int size){
	for(int i = 0;i < size;i++){
		char_bat &who = side[i];
		if(!who.alive)continue;
		if(who.hp <= 0){
			who.hp = 0;
			who.alive = false;
			skill_done(who);
		}
	}
}

void Fight::syncalive(){
	updatealive(chara,alsum);
	updatealive(frisk,ensum);
	auto alive = [](const char_bat &who){return who.alive;};
	alleft = count_if(chara,chara + alsum,alive);
	enleft = count_if(frisk,frisk + ensum,alive);
}

static bool skillready(const char_bat &who){
	return who.sk.effect && who.sk.needsp >= 0 && who.sp >= who.sk.needsp && !who.inskill;
}

static void startSkill(char_bat &self){
	self.sp = 0;
	self.bullets -= self.sk.ammoCost;
	self.inskill = self.sk.last;
	self.acted = self.sk.consumeact;
}

static vector<int> shuffledTargets(const char_bat side[],int size){
	vector<int> order;
	for(int i = 0;i < size;i++)if(side[i].alive)order.push_back(i);
	random_shuffle(order.begin(),order.end());
	return order;
}

void Fight::applySkill(char_bat &self,char_bat &targ){
	if(self.inskill > 0 && self.sk.effectvanish)skillCastTargets.push_back({&self,&targ});
	self.sk.effect(*this,self,targ);
	syncalive();
}

void Fight::skillmenu(int i){
	char_bat &exct = chara[i];
	if(exct.sk.target == SkillSelf){
		startSkill(exct);
		applySkill(exct,exct);
		return;
	}
	const bool ally = exct.sk.target == SkillAlly || exct.sk.target == SkillAllAllies;
	char_bat *targets = ally ? chara : frisk;
	const int size = ally ? alsum : ensum;
	if(exct.sk.target == SkillAllAllies || exct.sk.target == SkillAllEnemies){
		startSkill(exct);
		for(int j = 0;j < size && exct.alive && !endgame();j++){
			if(targets[j].alive)applySkill(exct,targets[j]);
		}
		return;
	}

	const int limit = min(max(1,exct.sk.tar),ally ? alleft : enleft);
	int atked = 0;
	bool att[5]{};
	menu pmenu;
	pmenu.pre = [&]{
		printfightUI();
		frameprintf("Choose an %s to use the skill on:",ally ? "ally" : "enemy");
		pmenu.opts.clear();
		for(int j = 0;j < size;j++){
			char_bat &targ = targets[j];
			string name = targ.name;
			if(!targ.alive)name += "   Defeated";
			else if(att[j])name += "   Selected";
			pmenu.add(name,[&,j]{
				if(atked == 0)startSkill(exct);
				att[j] = true;
				atked++;
				applySkill(exct,targets[j]);
			},nullreq,[&,j]{return !targets[j].alive || att[j];});
		}
	};
	showmenu(pmenu,[&]{return endgame() || !exct.alive || atked >= limit;});
}

bool Fight::playerAttack(char_bat &self,char_bat &targ){
	if(self.wea.usebullets){
		if(self.bullets < self.combo){
			linepreep("\nNot enough bullets!",2000);
			return false;
		}
		self.bullets -= self.combo;
	}
	normalAttack(self,targ);
	self.acted = true;
	return true;
}

void Fight::attackAll(int i){
	for(int j = 0;j < ensum && !endgame();j++){
		if(frisk[j].alive && !playerAttack(chara[i],frisk[j]))break;
	}
}

void Fight::atkmenu(int i){
	char_bat &exct = chara[i];
	menu pmenu;
	int atked = 0;
	const int limit = min(exct.targ,enleft);
	bool att[5]{};
	pmenu.pre = [&]{
		printfightUI();
		frameprintf("Choose an enemy to attack:");
	};
	for(int j = 0;j < ensum;j++){
		string name = frisk[j].name;
		if(!frisk[j].alive)name += "   Defeated";
		pmenu.add(name,[&,j]{
			if(!playerAttack(exct,frisk[j]))return;
			atked++;
			att[j] = true;
		},{make_pair([&,j]{return !att[j];},"This enemy has been attacked by the same character previously.")},
		[&,j]{return !frisk[j].alive;});
	}
	showmenu(pmenu,[&]{return endgame() || !exct.alive || atked >= limit;});
}

void Fight::changesupply(int i){
	if(chara[i].insupply){
		chara[i].insupply = false;
		chara[i].weaken -= 50;
		chara[i].upres_c += 20;
		chara[i].updef_rate += 50;
	}
	else{
		chara[i].insupply = true;
		chara[i].weaken += 50;
		chara[i].upres_c -= 20;
		chara[i].updef_rate -= 50;
	}
}

void Fight::opt_menu(int i){
	menu pmenu;
	pmenu.pre = [&]{
		printfightUI();
		frameprintf("%s",chara[i].name.c_str());
		if(chara[i].silent)frameprintf("   Silenced   %d",chara[i].silent);
		if(chara[i].inskill)frameprintf("   Skill Continuing   %d",chara[i].inskill);
		bool ready = skillready(chara[i]);
		if(ready && !chara[i].silent)frameprintf("'s skill \"%s\" is ready:",chara[i].sk.name.c_str());
		pmenu.opts.clear();
		string skilname = "Use the skill";
		funcbool disabled = [&]{return chara[i].silent != 0;};
		if(ready && chara[i].silent)skilname += "   Silenced";
		pmenu.add("Normal Attack",[&]{
			if(chara[i].hitAll)attackAll(i);
			else atkmenu(i);
		},{make_pair([&]{return !chara[i].insupply;},"Supplying...")});
		if(ready)pmenu.add(skilname,[&]{skillmenu(i);},{
			make_pair([&]{return !chara[i].insupply;},"Supplying..."),
			make_pair([&]{return chara[i].bullets >= chara[i].sk.ammoCost;},"Not enough bullets!")
		},disabled);
		if(chara[i].wea.usebullets)pmenu.add(chara[i].insupply ? "End Supply Mode" : "Enter Supply Mode",[&]{changesupply(i);});
	};
	showmenu(pmenu,[&]{return endgame() || !chara[i].alive || chara[i].stun || chara[i].acted;});
}

bool Fight::fightmain(){
	while(true){
		for(int i = 0;i < alsum;i++)chara[i].acted = false;
		menu pmenu;
		pmenu.pre = [&]{
			printfightUI();
			frameprintf("Choose a character to act:");
			pmenu.opts.clear();
			for(int i = 0;i < alsum;i++){
				string name = chara[i].name;funcbool disabled = [&,i]{return !chara[i].alive;};
				if(!chara[i].alive)name += "   Defeated";
				else if(skillready(chara[i]) && !chara[i].silent)name += " !";
				pmenu.add(name,[&,i]{opt_menu(i);},{make_pair([&,i]{return !chara[i].stun;},"This character has been stunned."),
				make_pair([&,i]{return !chara[i].acted;},"This character has taken action this round.")},disabled);
			}
		};
		pmenu.footer = "Press [c] to end you turn in advance";
		showmenu(pmenu,[&]{for(int i = 0;i < alsum;i++)if(!chara[i].acted && chara[i].alive && !chara[i].stun)return endgame();return true;});
		if(endgame())break;
		bool autoskip = true;
		for(int i = 0;i < alsum;i++)autoskip = autoskip && !(!chara[i].acted && chara[i].alive && !chara[i].stun);
		for(int i = 0;i < ensum;i++)if(frisk[i].alive)tickSkill(frisk[i]);
		if(autoskip){
			clearScreen();
			printfightUI();
			linepreep("All available operations done, automatically switching to your enemy to take action.",3000);
		}
		for(int i = 0;i < ensum && !endgame();i++){
			char_bat &exct = frisk[i];
			if(exct.stun || !exct.alive)continue;
			if(skillready(exct) && !exct.silent && exct.bullets >= exct.sk.ammoCost){
				startSkill(exct);
				if(exct.sk.target == SkillSelf)applySkill(exct,exct);
				else{
					const bool ally = exct.sk.target == SkillAlly || exct.sk.target == SkillAllAllies;
					const bool allTargets = exct.sk.target == SkillAllAllies || exct.sk.target == SkillAllEnemies;
					char_bat *targets = ally ? frisk : chara;
					auto order = shuffledTargets(targets,ally ? ensum : alsum);
					if(ally && exct.sk.mode == 4){
						stable_sort(order.begin(),order.end(),[&](int lhs,int rhs){
							return 1LL * targets[lhs].hp * targets[rhs].maxhp <
							       1LL * targets[rhs].hp * targets[lhs].maxhp;
						});
					}
					const int size = (int)order.size();
					const int limit = allTargets ? size : min(max(1,exct.sk.tar),size);
					for(int j = 0;j < limit && exct.alive && !endgame();j++){
						if(targets[order[j]].alive)applySkill(exct,targets[order[j]]);
					}
				}
				if(exct.acted || exct.stun || !exct.alive || endgame())continue;
			}
			int atked = 0;
			for(int j : shuffledTargets(chara,alsum)){
				if((!exct.hitAll && atked >= exct.targ) || !exct.alive || endgame())break;
				char_bat &targ = chara[j];
				if(!targ.alive)continue;
				normalAttack(exct,targ);
				atked++;
			}
		}
		if(endgame())break;
		clearScreen();
		printfightUI();
		exprinp("Going to the next round...",1500);
		for(int i = 0;i < alsum;i++)if(chara[i].alive){
			tickSkill(chara[i]);
			if(chara[i].insupply)chara[i].bullets += 3;
		}
	}
	clearScreen();
	printfightUI();
	if(!enleft)return true;
	else return false;
}

static void printCombatant(const char_bat &who,bool ally){
	frameprintf("\n%-15s",who.name.c_str());
	if(!who.alive){
		frameprintf("Defeated\n");
		return;
	}
	int hpcnt = who.hp ? W_cos(who.hp) : 1;
	frameprintf("HP:%d/%-6d",who.hp,who.maxhp);
	for(int i = 1;i <= 4 - hpcnt;i++)frameprintf(" ");
	frameprintf("ATK:%-6dDEF:%-6dRES:%-6d",(int)cal_atk(who),(int)cal_def(who),cal_res(who));
	if(who.sk.needsp != -1){
		if(ally){
			int spcnt = who.sp ? W_cos(who.sp) : 1;
			frameprintf("SP:%d/%-4d",who.sp,who.sk.needsp);
			for(int i = 1;i <= 4 - spcnt;i++)frameprintf(" ");
		}
		else frameprintf("SP:%d/%d",who.sp,who.sk.needsp);
	}
	if(ally && who.wea.usebullets)frameprintf("Bullets:%d",who.bullets);
	frameprintf("\n");
	if(who.combo > 1)frameprintf("combo %-4d",who.combo);
	if(who.stun)frameprintf("Stunned %d   ",who.stun);
	if(who.silent)frameprintf("Silenced %d  ",who.silent);
	if(who.inskill)frameprintf("Skill Continuing %d   ",who.inskill);
	if(who.weaken > 0)frameprintf("Weak %d%%   ",who.weaken);
	if(who.weaken < 0)frameprintf("Protection %d%%   ",-who.weaken);
	if(ally && who.insupply)frameprintf("Supplying   ");
	if(ally && who.acted)frameprintf("Acted");
}

void Fight::printfightUI(){
	frameprintf("%s",fightname.c_str());
	frameprintf("\nAllies:");
	for(int i = 0;i < alsum;i++)printCombatant(chara[i],true);
	frameprintf("\n\nEnemies:");
	for(int i = 0;i < ensum;i++)printCombatant(frisk[i],false);
	frameprintf("\n\n");
}

static int damageagainst(double attack,const char_bat &target,int mode){
	if(mode == 1)return max(1,(int)(max(attack / 20,attack - cal_def(target)) * max(0,100 + target.weaken) / 100));
	if(mode == 2)return max(1,(int)(max(attack / 20,attack * (100 - cal_res(target)) / 100) * max(0,100 + target.weaken) / 100));
	return attack;
}

void Fight::normalAttack(const char_bat &self,char_bat &targ){
	const int hits = self.mode == 1 || self.mode == 2 ? self.combo : 1;
	applyDamage(self,targ,damageagainst(cal_atk(self),targ,self.mode) * hits,self.mode);
}

void Fight::dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits/*=1*/){
	const double attack = cal_atk(self) * atkRate / 100.0;
	applyDamage(self,targ,damageagainst(attack,targ,mode) * hits,mode);
}

void Fight::applyDamage(const char_bat &self,char_bat &targ,int damage,int mode){
	if(!targ.alive)return;
	targ.hp = max(0,targ.hp-damage);
	clearScreen();
	printfightUI();
	if(mode == 1)frameprintf("%s has done %d physical damage to %s",self.name.c_str(),damage,targ.name.c_str());
	if(mode == 2)frameprintf("%s has done %d arts damage to %s",self.name.c_str(),damage,targ.name.c_str());
	linepreep("!",1500);
	if(targ.hp == 0){
		syncalive();
		linepreep(targ.name+" has been defeated!",2000);
	}
}

void Fight::settlement(){
	frameprintf("You Win!\nYou earn ");
	if(done.extraif()){
		player.exp += done.expextra;
		player.gold += done.goldextra;
		frameprintf("%d Exp,",done.expextra);
		linepreep(to_string(done.goldextra)+" gold.",2500);
		done.extrado();
	}
	else{
		player.exp += done.exp;
		player.gold += done.goldex;
		frameprintf("%d Exp,",done.exp);
		linepreep(to_string(done.goldex)+" gold.",2500);
	}
	int forlv = player.lv;
	while(player.lv < maxPlayerLevel && player.exp >= lvneed[player.lv + 1]){
		player.exp -= lvneed[player.lv + 1];
		player.lv++;
	}
	if(player.lv == maxPlayerLevel)player.exp = 0;
	if(forlv != player.lv)frameprintf("Your Lv increases!    %d  \u2192  %d\n",forlv,player.lv);
}

void Fight::fight(int y,char_bat en[],string fightn,settle z){
	skillStats.clear();
	skillCastTargets.clear();
	alsum = 0;
	for(const character *who : playerteam.ch){
		if(who && who != &Nullchar)chara[alsum++] = charcpy(*who);
	}
	alleft = alsum,ensum = enleft = y,fightname = fightn,done = z;
	for(int i = 0;i < y;i++)frisk[i]=en[i];
	if(fightmain())settlement();
	else linepreep("You Lose......",3000);
	waitforreturn();
}

string code(string str){
	for(int i = 0;i < str.size();i++)if(islower(str[i]))str[i] = toupper(str[i]);
	return str;
}

char_bat charcpy(const character &char2){
	if(!char2.sk || !char2.wea)return char_bat{};
	char_bat char1{};
	char1.atk = char2.atk;
	char1.upatk_c = 0;
	char1.upatk_rate = 0;
	char1.targ = 1;
	char1.combo = char2.combo;
	char1.bullets = char2.firbullets;
	char1.def = char2.def;
	char1.updef_c = 0;
	char1.updef_rate = 0;
	char1.hp = char2.hp;
	char1.maxhp = char2.hp;
	char1.mode = char2.mode;
	char1.name = char2.name;
	char1.res = char2.res;
	char1.upres_c = 0;
	char1.silent = 0;
	char1.stun = 0;
	char1.weaken = 0;
	char1.sk = *(char2.sk);
	char1.sp = char2.sk -> firsp;
	char1.wea = *(char2.wea);
	char1.insupply = false;
	char1.alive = true;
	if(char2.sk->needsp == -1)char1.inskill = char2.sk->last;
	else char1.inskill = 0;
	return char1;
}
