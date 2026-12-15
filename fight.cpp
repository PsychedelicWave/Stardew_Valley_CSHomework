#include"fight.h"
#include"Animeach.h"
#include"setups.h"

#include<algorithm>
#include<cctype>
#include<sstream>
using namespace std;

team playerteam = team{{&Nullchar,&Nullchar,&Nullchar,&Nullchar,&Nullchar},"Your Team"};

static double cal_atk(const char_bat &subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);}
static double cal_def(const char_bat &subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);}
static int cal_res(const char_bat &subj){return between(0,subj.res + subj.wea.res + subj.upres_c,100);}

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

void Fight::addSkillStatus(char_bat &targ,int char_bat::*field,int turns){
	if(!targ.alive || turns <= 0)return;
	if(targ.stunresist && field == &char_bat::stun)return;
	targ.*field = max(targ.*field,turns);
}

vector<char_bat*> Fight::clearSkillState(char_bat &self){
	if(self.inskill <= 0)return {};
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
	return targets;
}

void Fight::skill_done(char_bat &self){
	vector<char_bat*> targets = clearSkillState(self);
	if(targets.empty() || !self.sk.effectvanish)return;
	for(char_bat *target : targets)self.sk.effectvanish(*this,self,*target);
	syncalive();
}

void Fight::endTurnSide(char_bat side[],int size){
	for(int i = 0;i < size;i++){
		char_bat &self = side[i];
		if(!self.alive)continue;
		if(self.sp < self.sk.needsp && (!self.inskill || self.sk.hindertick))self.sp++;
		if(self.hprecovery > 0)self.hp = min(self.maxhp,self.hp + self.hprecovery);
		if(self.stun > 0)self.stun--;
		if(self.silent > 0)self.silent--;
		if(self.insupply)self.bullets += 3;
	}
}

void Fight::tickSide(char_bat side[],int size){
	vector<pair<char_bat*,vector<char_bat*>>> vanishing;
	for(int i = 0;i < size;i++){
		if(!side[i].alive)continue;
		if(side[i].inskill == 1){
			vector<char_bat*> targets = clearSkillState(side[i]);
			if(!targets.empty() && side[i].sk.effectvanish)vanishing.push_back({&side[i],move(targets)});
		}
		else if(side[i].inskill > 1)side[i].inskill--;
	}
	// Run expiration callbacks after all expiring buffs roll back so slot order never decides StunResist.
	for(auto &entry : vanishing){
		for(char_bat *target : entry.second)entry.first->sk.effectvanish(*this,*entry.first,*target);
		syncalive();
	}
}

void Fight::updatealive(char_bat side[],int size){
	for(int i = 0;i < size;i++){
		char_bat &who = side[i];
		if(!who.alive)continue;
		if(who.hp <= 0){
			if(who.revive > 0){
				who.revive--;
				who.hp = who.maxhp;
				who.stun = 0;
				who.silent = 0;
				string msg = who.name + " revived! Full HP restored and control effects cleared";
				if(who.revive > 0)msg += " (" + to_string(who.revive) + " revive left)";
				msg += "!";
				pendingRevives.push_back(move(msg));
				continue;
			}
			who.hp = 0;
			who.alive = false;
			skill_done(who);
		}
	}
}

void Fight::flushRevives(){
	if(pendingRevives.empty())return;
	vector<string> msgs;
	msgs.swap(pendingRevives);
	for(const string &msg : msgs)logSkill(msg,1800);
}

void Fight::healAlliesOf(const char_bat &caster,int amount){
	if(amount <= 0)return;
	const bool isPlayer = &caster >= chara && &caster < chara + alsum;
	char_bat *side = isPlayer ? chara : frisk;
	const int size = isPlayer ? alsum : ensum;
	for(int i = 0;i < size;i++){
		if(side[i].alive)side[i].hp = min(side[i].maxhp,side[i].hp + amount);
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

void Fight::startSkill(char_bat &self){
	self.sp = 0;
	self.inskill = self.sk.last;
	self.acted = self.sk.consumeact;
	castIndex = 0;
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
	castIndex++;
	syncalive();
	flushRevives();
}

void Fight::skillmenu(int i){
	char_bat &exct = chara[i];
	if(exct.sk.target == SkillSelf){
		startSkill(exct);
		if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
		applySkill(exct,exct);
		return;
	}
	const bool ally = exct.sk.target == SkillAlly || exct.sk.target == SkillAllAllies;
	char_bat *targets = ally ? chara : frisk;
	const int size = ally ? alsum : ensum;
	if(exct.sk.target == SkillAllAllies || exct.sk.target == SkillAllEnemies){
		startSkill(exct);
		if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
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
			else if(ally && targ.stun)name += "   Stunned " + to_string(targ.stun);
			pmenu.add(name,[&,j]{
				if(atked == 0)startSkill(exct);
				if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
				att[j] = true;
				atked++;
				applySkill(exct,targets[j]);
			},nullreq,[&,j]{return !targets[j].alive || att[j];});
		}
	};
	showmenu(pmenu,[&]{return endgame() || !exct.alive || atked >= limit || exct.bullets < exct.sk.actualAmmo();});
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
	showmenu(pmenu,[&]{return endgame() || !exct.alive || atked >= limit || (atked > 0 && exct.wea.usebullets && exct.bullets < exct.combo);});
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
			make_pair([&]{return chara[i].bullets >= chara[i].sk.actualAmmo();},"Not enough bullets!")
		},disabled);
		if(chara[i].wea.usebullets)pmenu.add(chara[i].insupply ? "End Supply Mode" : "Enter Supply Mode",[&]{changesupply(i);});
	};
	showmenu(pmenu,[&]{return endgame() || !chara[i].alive || chara[i].stun || chara[i].acted;});
}

bool Fight::fightmain(){
	while(true){
		round++;
		if(round > 99){
			clearScreen();
			printfightUI();
			linepreep("Round limit (99) exceeded!",1500);
			return false;
		}
		for(int i = 0;i < alsum;i++)chara[i].acted = false;
		menu pmenu;
		pmenu.pre = [&]{
			printfightUI();
			frameprintf("Choose a character to act:");
			pmenu.opts.clear();
			for(int i = 0;i < alsum;i++){
				string name = chara[i].name;
				funcbool disabled = [&,i]{return !chara[i].alive || chara[i].stun || chara[i].acted;};
				if(!chara[i].alive)name += "   Defeated";
				else{
					if(skillready(chara[i]) && !chara[i].silent)name += " !";
					if(chara[i].stun)name += "   Stunned " + to_string(chara[i].stun);
					if(chara[i].acted)name += "   Acted";
				}
				pmenu.add(name,[&,i]{opt_menu(i);},nullreq,disabled);
			}
		};
		pmenu.footer = "Press [c] to end your turn in advance | Press [b] to retreat";
		pmenu.onB = [&]{
			clearScreen();
			if(confirmmenu([]{frameprintf("Are you sure to retreat from this battle?\n(Stamina will not be refunded.)\n");}))retreated = true;
		};
		showmenu(pmenu,[&]{
			if(retreated)return true;
			for(int i = 0;i < alsum;i++)if(!chara[i].acted && chara[i].alive && !chara[i].stun)return endgame();
			return true;
		});
		if(retreated)return false;
		if(endgame())break;
		bool autoskip = true;
		for(int i = 0;i < alsum;i++)autoskip = autoskip && !(!chara[i].acted && chara[i].alive && !chara[i].stun);
		endTurnSide(chara,alsum);
		tickSide(frisk,ensum);
		if(autoskip){
			clearScreen();
			printfightUI();
			linepreep("All available operations done,\nautomatically switching to your enemy to take action.",3000);
		}
		for(int i = 0;i < ensum && !endgame();i++){
			char_bat &exct = frisk[i];
			if(exct.stun || !exct.alive)continue;
			if(skillready(exct) && !exct.silent && exct.bullets >= exct.sk.actualAmmo()){
				startSkill(exct);
				if(exct.sk.target == SkillSelf){
					if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
					applySkill(exct,exct);
				}
				else{
					const bool ally = exct.sk.target == SkillAlly || exct.sk.target == SkillAllAllies;
					const bool allTargets = exct.sk.target == SkillAllAllies || exct.sk.target == SkillAllEnemies;
					if(allTargets && exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
					char_bat *targets = ally ? frisk : chara;
					auto order = shuffledTargets(targets,ally ? ensum : alsum);
					if(ally && exct.sk.mode == 4){
						sort(order.begin(),order.end(),[&](int lhs,int rhs){
							return 1LL * targets[lhs].hp * targets[rhs].maxhp <
							       1LL * targets[rhs].hp * targets[lhs].maxhp;
						});
					}
					const int size = (int)order.size();
					const int limit = allTargets ? size : min(max(1,exct.sk.tar),size);
					for(int j = 0;j < limit && exct.alive && !endgame();j++){
						if(!targets[order[j]].alive)continue;
						if(!allTargets && exct.sk.ammoCost){
							if(exct.bullets < exct.sk.actualAmmo())break;
							exct.bullets -= exct.sk.actualAmmo();
						}
						applySkill(exct,targets[order[j]]);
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
		endTurnSide(frisk,ensum);
		clearScreen();
		printfightUI();
		exprinp("Going to the next round...",1500);
		tickSide(chara,alsum);
	}
	clearScreen();
	printfightUI();
	if(!enleft)return true;
	else return false;
}

static void printCombatant(const char_bat &who,bool ally){
	frameprintf(who.name.size() >= 15 ? "\n%s " : "\n%-15s",who.name.c_str());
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
	if(who.revive > 0)frameprintf("Revive %d   ",who.revive);
	if(who.hprecovery > 0)frameprintf("Regen %d   ",who.hprecovery);
	if(who.stunresist)frameprintf("StunResist   ");
	if(!ally && who.stun)frameprintf("Stunned %d   ",who.stun);
	if(who.silent)frameprintf("Silenced %d  ",who.silent);
	if(who.inskill)frameprintf("Skill Continuing %d   ",who.inskill);
	if(who.weaken > 0)frameprintf("Weak %d%%   ",who.weaken);
	if(who.weaken < 0)frameprintf("Protection %d%%   ",-who.weaken);
	if(ally && who.insupply)frameprintf("Supplying   ");
}

void Fight::printfightUI(){
	frameprintf("%s   (Round %d)",fightname.c_str(),round);
	frameprintf("\nAllies:");
	for(int i = 0;i < alsum;i++)printCombatant(chara[i],true);
	frameprintf("\n\nEnemies:");
	for(int i = 0;i < ensum;i++)printCombatant(frisk[i],false);
	frameprintf("\n\n");
}

static int damageagainst(double attack,const char_bat &target,int mode){
	if(mode == 1)return max(1,(int)(max(attack / 20,attack - cal_def(target)) * max(15,100 + target.weaken) / 100));
	if(mode == 2)return max(1,(int)(max(attack / 20,attack * (100 - cal_res(target)) / 100) * max(15,100 + target.weaken) / 100));
	return attack;
}

void Fight::normalAttack(const char_bat &self,char_bat &targ){
	const int hits = self.mode == 1 || self.mode == 2 ? self.combo : 1;
	applyDamage(self,targ,damageagainst(cal_atk(self),targ,self.mode) * hits,self.mode);
}

int Fight::dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits/*=1*/,bool refresh/*=true*/){
	const double attack = cal_atk(self) * atkRate / 100.0;
	return applyDamage(self,targ,damageagainst(attack,targ,mode) * hits,mode,refresh);
}

int Fight::applyDamage(const char_bat &self,char_bat &targ,int damage,int mode,bool refresh/*=true*/){
	if(!targ.alive)return 0;
	targ.hp = max(0,targ.hp-damage);
	if(targ.hp == 0)syncalive();
	if(!refresh)return damage;
	clearScreen();
	printfightUI();
	if(mode == 1)frameprintf("%s has done %d physical damage to %s",self.name.c_str(),damage,targ.name.c_str());
	if(mode == 2)frameprintf("%s has done %d arts damage to %s",self.name.c_str(),damage,targ.name.c_str());
	linepreep("!",1500);
	if(!targ.alive)linepreep(targ.name+" has been defeated!",2000);
	flushRevives();
	return damage;
}

void Fight::logSkill(const string &msg,int ms/*=1500*/,const char_bat *targ/*=nullptr*/){
	clearScreen();
	printfightUI();
	// Wrap long combat logs so 80-column terminals do not trip the size guard.
	istringstream words(msg);
	string wrapped,line,word;
	while(words >> word){
		if(!line.empty() && line.size() + 1 + word.size() > 75){
			wrapped += line + '\n';
			line.clear();
		}
		if(!line.empty())line += ' ';
		line += word;
	}
	if(!line.empty())wrapped += line;
	linepreep(wrapped,ms);
	if(targ && !targ->alive)linepreep(targ->name+" has been defeated!",ms);
	flushRevives();
}

void Fight::settlement(){
	linepreep("You Win!\n",1000);
	reward_ac(done);
}

void Fight::fight(int y,char_bat en[],string fightn,settle z){
	skillStats.clear();
	skillCastTargets.clear();
	pendingRevives.clear();
	round = 0;
	castIndex = 0;
	retreated = false;
	alsum = 0;
	for(const character *who : playerteam.ch){
		if(who && who != &Nullchar)chara[alsum++] = charcpy(*who);
	}
	alleft = alsum,ensum = enleft = y,fightname = fightn,done = z;
	for(int i = 0;i < y;i++)frisk[i]=en[i];
	if(fightmain())settlement();
	else if(!retreated){
		linepreep("You Lose......",3000);
		waitforreturn();
	}
}

string code(string str){
	for(char &c : str){
		unsigned char ch = static_cast<unsigned char>(c);
		if(islower(ch))c = static_cast<char>(toupper(ch));
	}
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
