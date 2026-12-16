#include"fight.h"
#include"Animeach.h"
#include"setups.h"

#include<algorithm>
#include<cctype>
#include<sstream>
using namespace std;

team playerteam = team{{&Nullchar,&Nullchar,&Nullchar,&Nullchar,&Nullchar},"Your Team"};

static string joinStrings(const vector<string> &items,const char *sep){
	// Concatenate items with sep between adjacent entries.
	string out;
	for(size_t i = 0;i < items.size();i++){
		if(i)out += sep;
		out += items[i];
	}
	return out;
}

static string wrapLogText(const string &msg,size_t maxWidth = 75){
	// Wrap each newline-delimited line to maxWidth columns so 80-column terminals do not trip the size guard.
	istringstream lines(msg);
	string wrapped,raw;
	bool firstLine = true;
	while(getline(lines,raw)){
		if(!firstLine)wrapped += '\n';
		firstLine = false;
		istringstream words(raw);
		string line,word;
		while(words >> word){
			if(!line.empty() && line.size() + 1 + word.size() > maxWidth){
				wrapped += line + '\n';
				line.clear();
			}
			if(!line.empty())line += ' ';
			line += word;
		}
		wrapped += line;
	}
	return wrapped;
}

string Fight::BatchLog::format() const{
	// Assemble collected self notes, per-target damages, and merged effect groups into one multi-line log.
	if(!hasSelfHeal && selfNotes.empty() && damages.empty() && effects.empty())return "";
	string out = title;
	vector<string> headerNotes;
	if(hasSelfHeal)headerNotes.push_back("restored " + to_string(selfHeal) + " HP");
	for(const string &note : selfNotes)headerNotes.push_back(note);
	if(!headerNotes.empty())out += " (" + joinStrings(headerNotes,", ") + ")";
	out += ":";
	if(!damages.empty()){
		out += "\n- Dealt ";
		if(!dmgKind.empty())out += dmgKind + " ";
		out += "damage: " + joinStrings(damages,", ");
	}
	for(const auto &entry : effects){
		out += "\n- " + entry.first + " to " + joinStrings(entry.second,", ");
	}
	return out;
}

static double cal_atk(const char_bat &subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);} // Compute effective ATK after weapon and active modifiers.
static double cal_def(const char_bat &subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);} // Compute effective DEF after weapon and active modifiers.
static int cal_res(const char_bat &subj){return between(0,subj.res + subj.wea.res + subj.upres_c,100);} // Compute effective arts RES clamped to [0, 100].

bool Fight::endgame(){return !alleft || !enleft;} // Return true once either side has no living combatants.

void Fight::addSkillStat(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once/*=false*/){
	// Apply a timed stat delta and record it for rollback when self's skill ends.
	// field: char_bat stat member to modify; once: skip duplicates across targets of the same cast.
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
	// Apply an independent countdown status without expiration rollback, respecting StunResist for stun.
	// field: status counter member (&char_bat::stun or &char_bat::silent); turns: minimum remaining duration to set.
	if(!targ.alive || turns <= 0)return;
	if(targ.stunresist && field == &char_bat::stun)return;
	targ.*field = max(targ.*field,turns);
}

vector<char_bat*> Fight::clearSkillState(char_bat &self){
	// Roll back all SkillStat changes cast by self and return the targets needing effectvanish callbacks.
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
	// Immediately end self's active skill, run its expiration callbacks, and resync alive counts.
	vector<char_bat*> targets = clearSkillState(self);
	if(targets.empty() || !self.sk.effectvanish)return;
	for(char_bat *target : targets)self.sk.effectvanish(*this,self,*target);
	syncalive();
}

void Fight::flushSkillDone(){
	// Roll back skills of combatants defeated during a deferred AoE batch using two-phase expiration.
	if(pendingSkillDone.empty())return;
	vector<char_bat*> dying;
	dying.swap(pendingSkillDone);
	vector<pair<char_bat*,vector<char_bat*>>> vanishing;
	for(char_bat *who : dying){
		vector<char_bat*> targets = clearSkillState(*who);
		if(!targets.empty() && who->sk.effectvanish)vanishing.push_back({who,move(targets)});
	}
	for(auto &entry : vanishing){
		for(char_bat *target : entry.second)entry.first->sk.effectvanish(*this,*entry.first,*target);
		syncalive();
	}
}

void Fight::endTurnSide(char_bat side[],int size){
	// Process end-of-turn SP gain, HP regen, control decay, and supply reload for one side.
	// side/size: combatant array and active entry count for the side finishing its turn.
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
	// Tick down active skill durations at the start of a side's turn; rolls back all expiring buffs before callbacks.
	// side/size: combatant array and active entry count for the side starting its turn.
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
	// Check a side for combatants at <= 0 HP, triggering revive or marking them defeated.
	// side/size: combatant array and active entry count to inspect.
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
			if(deferSkillDone)pendingSkillDone.push_back(&who);
			else skill_done(who);
		}
	}
}

void Fight::flushRevives(){
	// Display any queued revive notices accumulated during recent damage resolution.
	if(pendingRevives.empty())return;
	vector<string> msgs;
	msgs.swap(pendingRevives);
	for(const string &msg : msgs)logSkill(msg,1800);
}

void Fight::beginBatch(const string &title){
	// Start collecting a merged multi-target log and defer skill_done so mid-AoE deaths keep buffs active for the same AoE.
	// title: header prefix shown before the merged result lines.
	batchLog = BatchLog{};
	batchLog.active = true;
	batchLog.title = title;
	deferSkillDone = true;
}

void Fight::endBatch(){
	// Finish a batch cast: flush deferred buff rollbacks, show the merged summary via waitforreturn, then display revives.
	deferSkillDone = false;
	flushSkillDone();
	const string msg = batchLog.format();
	batchLog = BatchLog{};
	if(!msg.empty()){
		clearScreen();
		printfightUI();
		frameprintf("%s",wrapLogText(msg).c_str());
		waitforreturn("\n\nPress [c] to continue");
	}
	flushRevives();
}

void Fight::noteSelf(const string &note){
	// Record a caster-side note once in the active batch header (deduplicated across targets).
	if(!batchLog.active || note.empty())return;
	if(find(batchLog.selfNotes.begin(),batchLog.selfNotes.end(),note) == batchLog.selfNotes.end()){
		batchLog.selfNotes.push_back(note);
	}
}

void Fight::noteSelfHeal(int amount){
	// Accumulate caster self-healing across targets of the active batch cast.
	if(!batchLog.active)return;
	batchLog.hasSelfHeal = true;
	batchLog.selfHeal += amount;
}

void Fight::noteDamage(const char_bat &targ,int dmg,const string &kind,const string &extra/*=""*/){
	// Append one target's damage result to the active batch log.
	// kind: damage type/hit label (e.g. "physical (2 hits)"); extra: optional per-target tag (e.g. "SP -1") when target survives.
	if(!batchLog.active)return;
	if(batchLog.dmgKind.empty())batchLog.dmgKind = kind;
	string entry = to_string(dmg) + " to " + targ.name;
	if(!targ.alive)entry += " (Defeated)";
	else if(!extra.empty())entry += " (" + extra + ")";
	batchLog.damages.push_back(move(entry));
}

void Fight::noteEffect(const string &label,const char_bat &targ){
	// Group targets sharing the same buff/debuff/status label into one merged line.
	// label: effect description merged across all targets receiving it.
	if(!batchLog.active || label.empty())return;
	for(auto &entry : batchLog.effects){
		if(entry.first == label){
			entry.second.push_back(targ.name);
			return;
		}
	}
	batchLog.effects.push_back({label,{targ.name}});
}

vector<char_bat*> Fight::splashTargets(const char_bat &targ,int range){
	// Return living teammates of targ whose formation slot index differs from targ by 1..range.
	// range: maximum slot index distance for splash hits (<= 0 yields empty).
	vector<char_bat*> hits;
	if(range <= 0)return hits;
	const bool isEnemy = &targ >= frisk && &targ < frisk + ensum;
	const bool isPlayer = !isEnemy && &targ >= chara && &targ < chara + alsum;
	if(!isEnemy && !isPlayer)return hits;
	char_bat *side = isEnemy ? frisk : chara;
	const int size = isEnemy ? ensum : alsum;
	const int idx = static_cast<int>(&targ - side);
	for(int k = max(0,idx - range);k <= min(size - 1,idx + range);k++){
		if(k != idx && side[k].alive)hits.push_back(&side[k]);
	}
	return hits;
}

void Fight::healAlliesOf(const char_bat &caster,int amount){
	// Heal every living combatant on caster's side by amount (clamped to maxhp).
	if(amount <= 0)return;
	const bool isPlayer = &caster >= chara && &caster < chara + alsum;
	char_bat *side = isPlayer ? chara : frisk;
	const int size = isPlayer ? alsum : ensum;
	for(int i = 0;i < size;i++){
		if(side[i].alive)side[i].hp = min(side[i].maxhp,side[i].hp + amount);
	}
}

void Fight::syncalive(){
	// Process defeat/revive transitions on both sides and refresh alleft/enleft counts.
	updatealive(chara,alsum);
	updatealive(frisk,ensum);
	auto alive = [](const char_bat &who){return who.alive;};
	alleft = count_if(chara,chara + alsum,alive);
	enleft = count_if(frisk,frisk + ensum,alive);
}

static bool skillready(const char_bat &who){
	// Return true if who has an active skill at full SP and is not already inskill.
	return who.sk.effect && who.sk.needsp >= 0 && who.sp >= who.sk.needsp && !who.inskill;
}

void Fight::startSkill(char_bat &self,int total/*=1*/){
	// Consume SP, enter skill duration/action state, and reset cast counters for a new skill cast.
	// total: expected number of targets processed in this cast (used by isLastTarget).
	self.sp = 0;
	self.inskill = self.sk.last;
	self.acted = self.sk.consumeact;
	castIndex = 0;
	castTotal = max(1,total);
}

static vector<int> shuffledTargets(const char_bat side[],int size){
	// Return a randomly shuffled list of indices for living combatants in side[0..size-1].
	vector<int> order;
	for(int i = 0;i < size;i++)if(side[i].alive)order.push_back(i);
	random_shuffle(order.begin(),order.end());
	return order;
}

void Fight::applySkill(char_bat &self,char_bat &targ){
	// Execute self's skill callback on one target, track expiration targets, and sync alive/revive state.
	if(self.inskill > 0 && self.sk.effectvanish)skillCastTargets.push_back({&self,&targ});
	self.sk.effect(*this,self,targ);
	castIndex++;
	syncalive();
	if(!batchLog.active)flushRevives();
}

void Fight::skillmenu(int i){
	// Handle player skill casting for ally chara[i]: auto-batch AoE skills, or open target selection for manual skills.
	// i: index in chara of the acting ally.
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
		int living = 0;
		for(int j = 0;j < size;j++)if(targets[j].alive)living++;
		startSkill(exct,living);
		if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
		beginBatch(exct.name + " used " + exct.sk.name);
		for(int j = 0;j < size && exct.alive && !endgame();j++){
			if(targets[j].alive)applySkill(exct,targets[j]);
		}
		endBatch();
		return;
	}

	const int limit = exct.sk.allowrepeatatk ? max(1,exct.sk.tar) : min(max(1,exct.sk.tar),ally ? alleft : enleft);
	int atked = 0;
	bool att[5]{};
	menu pmenu;
	pmenu.pre = [&]{
		printfightUI();
		if(limit > 1)frameprintf("Choose an %s to use the skill on (%d/%d):",ally ? "ally" : "enemy",atked + 1,limit);
		else frameprintf("Choose an %s to use the skill on:",ally ? "ally" : "enemy");
		pmenu.opts.clear();
		for(int j = 0;j < size;j++){
			char_bat &targ = targets[j];
			string name = targ.name;
			if(!targ.alive)name += "   Defeated";
			else if(!exct.sk.allowrepeatatk && att[j])name += "   Selected";
			else if(ally && targ.stun)name += "   Stunned " + to_string(targ.stun);
			pmenu.add(name,[&,j]{
				if(atked == 0)startSkill(exct,limit);
				if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
				att[j] = true;
				atked++;
				const bool splashBatch = exct.sk.splutterange > 0;
				if(splashBatch)beginBatch(exct.name + " used " + exct.sk.name);
				applySkill(exct,targets[j]);
				if(splashBatch)endBatch();
			},nullreq,[&,j]{return !targets[j].alive || (!exct.sk.allowrepeatatk && att[j]);});
		}
	};
	showmenu(pmenu,[&]{return endgame() || !exct.alive || atked >= limit || exct.bullets < exct.sk.actualAmmo();});
}

bool Fight::playerAttack(char_bat &self,char_bat &targ){
	// Spend ammo if needed and perform one player normal attack; returns false if ammo is insufficient.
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
	// Perform an AoE normal attack for ally chara[i] against all living enemies with merged logging.
	// i: index in chara of the acting ally.
	beginBatch(chara[i].name + " attacked all enemies");
	for(int j = 0;j < ensum && !endgame();j++){
		if(frisk[j].alive && !playerAttack(chara[i],frisk[j]))break;
	}
	endBatch();
}

void Fight::atkmenu(int i){
	// Open target selection for ally chara[i]'s normal attack (repeating targets allowed when allowrepeatatk is true).
	// i: index in chara of the acting ally.
	char_bat &exct = chara[i];
	menu pmenu;
	int atked = 0;
	const int limit = exct.allowrepeatatk ? max(1,exct.targ) : min(max(1,exct.targ),enleft);
	bool att[5]{};
	pmenu.pre = [&]{
		printfightUI();
		if(limit > 1)frameprintf("Choose an enemy to attack (%d/%d):",atked + 1,limit);
		else frameprintf("Choose an enemy to attack:");
		pmenu.opts.clear();
		for(int j = 0;j < ensum;j++){
			string name = frisk[j].name;
			if(!frisk[j].alive)name += "   Defeated";
			else if(!exct.allowrepeatatk && att[j])name += "   Selected";
			pmenu.add(name,[&,j]{
				if(!playerAttack(exct,frisk[j]))return;
				atked++;
				att[j] = true;
			},nullreq,[&,j]{return !frisk[j].alive || (!exct.allowrepeatatk && att[j]);});
		}
	};
	showmenu(pmenu,[&]{return endgame() || !exct.alive || atked >= limit || (atked > 0 && exct.wea.usebullets && exct.bullets < exct.combo);});
}

void Fight::changesupply(int i){
	// Toggle ammo-reloading supply mode on ally chara[i], applying or removing its defensive penalties.
	// i: index in chara of the toggling ally.
	if(chara[i].insupply){
		chara[i].insupply = false;
		chara[i].weaken -= 25;
		chara[i].upres_c += 20;
		chara[i].updef_rate += 50;
	}
	else{
		chara[i].insupply = true;
		chara[i].weaken += 25;
		chara[i].upres_c -= 20;
		chara[i].updef_rate -= 50;
	}
}

void Fight::opt_menu(int i){
	// Display the per-character action menu (Normal Attack, Skill, Supply Mode) for ally chara[i].
	// i: index in chara of the selected ally.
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
	// Run the main round-by-round battle loop; returns true on player victory, false on defeat/retreat/round limit.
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
					const bool batchCast = allTargets || exct.sk.tar > 1 || exct.sk.splutterange > 0;
					if(allTargets && exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
					char_bat *targets = ally ? frisk : chara;
					const int sideSize = ally ? ensum : alsum;
					auto order = shuffledTargets(targets,sideSize);
					if(ally && exct.sk.mode == 4){
						sort(order.begin(),order.end(),[&](int lhs,int rhs){
							return 1LL * targets[lhs].hp * targets[rhs].maxhp <
							       1LL * targets[rhs].hp * targets[lhs].maxhp;
						});
					}
					const int size = (int)order.size();
					const int limit = allTargets ? size : (exct.sk.allowrepeatatk ? max(1,exct.sk.tar) : min(max(1,exct.sk.tar),size));
					castTotal = max(1,limit);
					if(batchCast)beginBatch(exct.name + " used " + exct.sk.name);
					for(int j = 0;j < limit && exct.alive && !endgame();j++){
						int pick = -1;
						if(!allTargets && exct.sk.allowrepeatatk){
							auto living = shuffledTargets(targets,sideSize);
							if(living.empty())break;
							pick = living[0];
						}
						else{
							if(j >= size || !targets[order[j]].alive)continue;
							pick = order[j];
						}
						if(!allTargets && exct.sk.ammoCost){
							if(exct.bullets < exct.sk.actualAmmo())break;
							exct.bullets -= exct.sk.actualAmmo();
						}
						applySkill(exct,targets[pick]);
					}
					if(batchCast)endBatch();
				}
				if(exct.acted || exct.stun || !exct.alive || endgame())continue;
			}
			const bool batchAttack = exct.hitAll || exct.targ > 1;
			if(batchAttack)beginBatch(exct.name + (exct.hitAll ? " attacked all allies" : " attacked"));
			int atked = 0;
			if(!exct.hitAll && exct.allowrepeatatk && exct.targ > 1){
				for(int j = 0;j < exct.targ && exct.alive && !endgame();j++){
					auto living = shuffledTargets(chara,alsum);
					if(living.empty())break;
					normalAttack(exct,chara[living[0]]);
				}
			}
			else{
				for(int j : shuffledTargets(chara,alsum)){
					if((!exct.hitAll && atked >= exct.targ) || !exct.alive || endgame())break;
					char_bat &targ = chara[j];
					if(!targ.alive)continue;
					normalAttack(exct,targ);
					atked++;
				}
			}
			if(batchAttack)endBatch();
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
	// Render one combatant's stats and active status tags into the frame buffer.
	// ally: true for player side (shows bullets/supplying and omits stun, which the action menu displays).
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
	// Render the battle title, round number, and both teams' status panels.
	frameprintf("%s   (Round %d)",fightname.c_str(),round);
	frameprintf("\nAllies:");
	for(int i = 0;i < alsum;i++)printCombatant(chara[i],true);
	frameprintf("\n\nEnemies:");
	for(int i = 0;i < ensum;i++)printCombatant(frisk[i],false);
	frameprintf("\n\n");
}

static int damageagainst(double attack,const char_bat &target,int mode){
	// Compute single-hit post-mitigation damage (minimum 1, 5% floor, and [15%, ...] weaken/protection multiplier).
	// attack: pre-mitigation attack value; mode: 1=physical (DEF), 2=arts (RES), other=unmitigated.
	if(mode == 1)return max(1,(int)(max(attack / 20,attack - cal_def(target)) * max(15,100 + target.weaken) / 100));
	if(mode == 2)return max(1,(int)(max(attack / 20,attack * (100 - cal_res(target)) / 100) * max(15,100 + target.weaken) / 100));
	return attack;
}

void Fight::normalAttack(const char_bat &self,char_bat &targ){
	// Execute one normal attack (using normalAtkRate% and optional splash within splutterange, costing no extra bullets).
	const int hits = self.mode == 1 || self.mode == 2 ? self.combo : 1;
	const double mainAtk = cal_atk(self) * self.normalAtkRate / 100.0;
	const int mainDmg = damageagainst(mainAtk,targ,self.mode) * hits;
	const vector<char_bat*> splashed = self.splutterange > 0 ? splashTargets(targ,self.splutterange) : vector<char_bat*>{};
	if(!batchLog.active && splashed.empty()){
		applyDamage(self,targ,mainDmg,self.mode);
		return;
	}
	const bool ownBatch = !batchLog.active;
	if(ownBatch)beginBatch(self.name + " attacked " + targ.name);
	string kind = self.mode == 2 ? "arts" : "physical";
	if(hits > 1)kind += " (" + to_string(hits) + " hits)";
	applyDamage(self,targ,mainDmg,self.mode,false);
	noteDamage(targ,mainDmg,kind);
	const double splashAtk = cal_atk(self) * self.spluttercoefficient / 100.0;
	for(char_bat *nb : splashed){
		if(!nb->alive)continue;
		const int sdmg = damageagainst(splashAtk,*nb,self.mode) * hits;
		applyDamage(self,*nb,sdmg,self.mode,false);
		noteDamage(*nb,sdmg,kind,"Splash");
	}
	if(ownBatch)endBatch();
}

int Fight::dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits/*=1*/,bool refresh/*=true*/){
	// Deal atkRate% ATK damage of the given mode for hits strikes (multiplied after per-hit mitigation).
	// mode: 1=physical/2=arts; atkRate: percentage of ATK; hits: strike count; refresh: false when caller logs damage itself.
	const double attack = cal_atk(self) * atkRate / 100.0;
	return applyDamage(self,targ,damageagainst(attack,targ,mode) * hits,mode,refresh);
}

pair<int,int> Fight::dealSkillDualDamage(const char_bat &self,char_bat &targ,int hits/*=1*/){
	// Deal primary skill damage plus opposite-mode secondary damage (anothermode_rate% ATK + anothermode_c) in one strike.
	// hits: strike count multiplied after per-hit mitigation; returns {primaryDmg, secondaryDmg}.
	if(!targ.alive)return {0,0};
	const int mode = self.sk.mode;
	const double primaryAtk = cal_atk(self) * self.sk.atk_rate / 100.0;
	const int primaryDmg = damageagainst(primaryAtk,targ,mode) * hits;
	int secondaryDmg = 0;
	if((mode == 1 || mode == 2) && (self.sk.anothermode_rate || self.sk.anothermode_c)){
		const int otherMode = mode == 1 ? 2 : 1;
		const double otherAtk = max(0.0,cal_atk(self) * self.sk.anothermode_rate / 100.0 + self.sk.anothermode_c);
		secondaryDmg = damageagainst(otherAtk,targ,otherMode) * hits;
	}
	applyDamage(self,targ,primaryDmg + secondaryDmg,mode,false);
	return {primaryDmg,secondaryDmg};
}

int Fight::applyDamage(const char_bat &self,char_bat &targ,int damage,int mode,bool refresh/*=true*/){
	// Subtract damage from targ's HP, sync defeat/revive on 0 HP, and optionally redraw/log immediately.
	// mode: 1=physical/2=arts (controls log wording); refresh: true to show hit/defeat/revive immediately.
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
	// Refresh the battle UI, display a wrapped skill log for ms milliseconds, and flush any queued revives.
	// ms: pause duration in milliseconds; targ: optional target checked to append a defeat notice.
	clearScreen();
	printfightUI();
	linepreep(wrapLogText(msg),ms);
	if(targ && !targ->alive)linepreep(targ->name+" has been defeated!",ms);
	flushRevives();
}

void Fight::settlement(){
	// Announce victory and grant the encounter's settlement rewards.
	linepreep("You Win!\n",1000);
	reward_ac(done);
}

void Fight::fight(int y,char_bat en[],string fightn,settle z){
	// Initialize battle state from playerteam and enemy array, run the fight, and handle win/loss outcome.
	// y: enemy count in en; fightn: battle title; z: victory reward settlement.
	skillStats.clear();
	skillCastTargets.clear();
	pendingRevives.clear();
	pendingSkillDone.clear();
	batchLog = BatchLog{};
	deferSkillDone = false;
	round = 0;
	castIndex = 0;
	castTotal = 0;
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
	// Return an uppercase copy of str (ASCII case conversion).
	for(char &c : str){
		unsigned char ch = static_cast<unsigned char>(c);
		if(islower(ch))c = static_cast<char>(toupper(ch));
	}
	return str;
}

char_bat charcpy(const character &char2){
	// Build a fresh per-battle char_bat snapshot from a persistent character template.
	// char2: roster character whose stats, equipped weapon, and skill are copied.
	if(!char2.sk || !char2.wea)return char_bat{};
	char_bat char1{};
	char1.atk = char2.atk;
	char1.upatk_c = 0;
	char1.upatk_rate = 0;
	char1.targ = 1;
	char1.combo = char2.combo;
	char1.bullets = char2.wea->usebullets ? char2.firbullets + char2.wea->extraFirstAmmo : 0;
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
