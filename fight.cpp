#include"fight.h"
#include"Animeach.h"
#include"setups.h"

#include<algorithm>
#include<cctype>
#include<cstring>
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

static bool matchWordAt(const string &text,size_t pos,const char *word){
	// Return true if word appears at pos bounded by non-alphanumeric characters.
	const size_t len = strlen(word);
	if(pos + len > text.size() || text.compare(pos,len,word) != 0)return false;
	if(pos > 0 && isalnum(static_cast<unsigned char>(text[pos - 1])))return false;
	if(pos + len < text.size() && isalnum(static_cast<unsigned char>(text[pos + len])))return false;
	return true;
}

static string colorizeBattleLog(const string &msg){
	// Color buff/debuff keywords (cyan/red) and numeric values (blue), preserving pre-colored spans and embedded digits.
	string out;
	out.reserve(msg.size() + 64);
	bool inColor = false;
	for(size_t i = 0;i < msg.size();i++){
		if(msg[i] == '\033' && i + 1 < msg.size() && msg[i + 1] == '['){
			size_t j = i + 2;
			while(j < msg.size() && !((msg[j] >= 'A' && msg[j] <= 'Z') || (msg[j] >= 'a' && msg[j] <= 'z')))j++;
			if(j < msg.size())j++;
			const string seq = msg.substr(i,j - i);
			inColor = (seq != CLR_RESET);
			out += seq;
			i = j - 1;
			continue;
		}
		if(inColor){
			out += msg[i];
			continue;
		}
		const bool prevBoundary = (i == 0 || !isalnum(static_cast<unsigned char>(msg[i - 1])));
		if(prevBoundary){
			const pair<const char*,const char*> terms[] = {
				{"HP/round recovery",CLR_CYAN},
				{"Stun Resist",CLR_CYAN},
				{"cleared stun",CLR_CYAN},
				{"Protection",CLR_CYAN},
				{"Visualize",CLR_CYAN},
				{"Pierce",CLR_CYAN},
				{"Erode",CLR_CYAN},
				{"Combo",CLR_CYAN},
				{"combo",CLR_CYAN},
				{"Hide",CLR_BGREEN},
				{"Mock",CLR_BGREEN},
				{"Fragile",CLR_RED},
			};
			bool matched = false;
			for(const auto &term : terms){
				if(matchWordAt(msg,i,term.first)){
					const size_t len = strlen(term.first);
					out += term.second;
					out.append(term.first,len);
					out += CLR_RESET;
					i += len - 1;
					matched = true;
					break;
				}
			}
			if(matched)continue;
			if(matchWordAt(msg,i,"of stun")){
				out += string("of ") + CLR_RED + "stun" + CLR_RESET;
				i += 6;
				continue;
			}
			if(matchWordAt(msg,i,"of silence")){
				out += string("of ") + CLR_RED + "silence" + CLR_RESET;
				i += 9;
				continue;
			}
		}
		out += msg[i];
	}
	return colorizeValues(out);
}

static string wrapLogText(const string &msg,size_t maxWidth = 75){
	// Wrap each newline-delimited line to maxWidth visible columns so 80-column terminals do not trip the size guard.
	istringstream lines(msg);
	string wrapped,raw;
	bool firstLine = true;
	while(getline(lines,raw)){
		if(!firstLine)wrapped += '\n';
		firstLine = false;
		istringstream words(raw);
		string line,word;
		size_t lineWidth = 0;
		while(words >> word){
			const size_t wordWidth = visibleWidth(word);
			if(!line.empty() && lineWidth + 1 + wordWidth > maxWidth){
				wrapped += line + '\n';
				line.clear();
				lineWidth = 0;
			}
			if(!line.empty()){
				line += ' ';
				lineWidth++;
			}
			line += word;
			lineWidth += wordWidth;
		}
		wrapped += line;
	}
	return wrapped;
}

string Fight::BatchLog::format() const{
	// Assemble collected self notes, per-target damages, and merged effect groups into one multi-line log.
	if(!hasSelfHeal && selfNotes.empty() && damages.empty() && effects.empty() && !noTargets)return "";
	string out = title;
	vector<string> headerNotes;
	if(hasSelfHeal)headerNotes.push_back("restored " + to_string(selfHeal) + " HP");
	for(const string &note : selfNotes)headerNotes.push_back(note);
	if(!headerNotes.empty())out += " (" + joinStrings(headerNotes,", ") + ")";
	out += ":";
	if(noTargets)out += "\n- No enemies could be targeted.";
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

static double cal_atk(const char_bat &subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);} // Compute effective panel ATK after weapon and additive/percent modifiers.
static double cal_def(const char_bat &subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);} // Compute effective panel DEF after weapon and modifiers.
static int cal_res(const char_bat &subj){return max(0,subj.res + subj.wea.res + subj.upres_c);} // Compute effective panel arts RES (floored at 0, uncapped above 100).

static double actual_atk(const char_bat &subj,int rate = 100){
	// Compute actual attack value after applying rate% and all independent multiplicative atkrate buffs.
	double val = cal_atk(subj) * rate / 100.0;
	for(int mult : subj.atkrate)val *= mult / 100.0;
	return max(0.0,val);
}

static double actual_def(const char_bat &self,const char_bat &target,int skDefPierce = 0){
	// Compute effective DEF against self after multiplicative combatant and skill defpierce%.
	return max(0.0,cal_def(target) * max(0,100 - self.defpierce) / 100.0 * max(0,100 - skDefPierce) / 100.0);
}

static int actual_res(const char_bat &self,const char_bat &target,int skResPierce = 0){
	// Compute effective arts RES against self after additive combatant and skill respierce (floored at 0).
	return max(0,cal_res(target) - self.respierce - skResPierce);
}

static void eraseOneValue(vector<int> &vec,int value){
	// Remove a single element equal to value from vec (for rolling back multiplicative buffs).
	auto it = find(vec.begin(),vec.end(),value);
	if(it != vec.end())vec.erase(it);
}

static bool canTargetEnemy(const char_bat &attacker,const char_bat &targ){
	// Return true if attacker can directly target opponent targ (living and not blocked by hidden).
	return targ.alive && (targ.hidden <= 0 || attacker.anti_hide > 0);
}

static int maxTargetableMockery(const char_bat &attacker,const char_bat targets[],int size,const bool exclude[],bool useExclude){
	// Return the highest mockery level among currently selectable targets (excluding dead, hidden, and already picked slots).
	bool found = false;
	int best = 0;
	for(int j = 0;j < size;j++){
		if(useExclude && exclude[j])continue;
		if(!canTargetEnemy(attacker,targets[j]))continue;
		if(!found || targets[j].mockery > best){
			best = targets[j].mockery;
			found = true;
		}
	}
	return best;
}

bool Fight::endgame(){return !alleft || !enleft;} // Return true once either side has no living combatants.

void Fight::addSkillStat_Timeonly(char_bat &targ,int char_bat::*field,int amount,int roundLimit,bool vanishPriority/*=false*/,bool delayTick/*=false*/){
	// Apply a time-bound independent stat/status change tracked in independentStatList.
	// field: char_bat member pointer; roundLimit: active turns; vanishPriority: true=tickSide (positive buffs), false=endTurnSide (debuffs/controls).
	// delayTick: true skips one decrement when applied right before a matching tick (by convention only action-consuming skills may self-stun immediately).
	if(!targ.alive || !amount || roundLimit <= 0)return;
	if(targ.stunresist && field == &char_bat::stun && amount > 0)return;
	independentStatList.push_back({&targ,field,amount,roundLimit,vanishPriority,delayTick});
	targ.*field += amount;
}

void Fight::addSkillStat_Skillonly(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once/*=false*/){
	// Apply a skill-bound stat/status change tracked in skillStatList and rolled back on skill_done.
	// field: char_bat member pointer; once: skip duplicates across targets of the same cast.
	if(!targ.alive || !amount)return;
	if(targ.stunresist && field == &char_bat::stun && amount > 0)return;
	if(self.inskill > 0){
		if(once && any_of(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &change){
			return change.caster == &self && change.target == &targ && change.field == field;
		}))return;
		skillStatList.push_back({&self,&targ,field,amount});
	}
	targ.*field += amount;
}

void Fight::addMultiStat_Timeonly(char_bat &targ,vector<int> char_bat::*field,int amount,int roundLimit,bool vanishPriority/*=false*/,bool delayTick/*=false*/){
	// Append a time-bound multiplicative buff entry to targ.*field tracked in independentMultiStatList.
	if(!targ.alive || roundLimit <= 0)return;
	independentMultiStatList.push_back({&targ,field,amount,roundLimit,vanishPriority,delayTick});
	(targ.*field).push_back(amount);
}

void Fight::addMultiStat_Skillonly(char_bat &self,char_bat &targ,vector<int> char_bat::*field,int amount,bool once/*=false*/){
	// Append a skill-bound multiplicative buff entry to targ.*field rolled back on skill_done.
	if(!targ.alive)return;
	if(self.inskill > 0){
		if(once && any_of(skillMultiStatList.begin(),skillMultiStatList.end(),[&](const SkillMultiStat &change){
			return change.caster == &self && change.target == &targ && change.field == field;
		}))return;
		skillMultiStatList.push_back({&self,&targ,field,amount});
	}
	(targ.*field).push_back(amount);
}

void Fight::clearSkillStat_Timeonly(char_bat side[],int size,bool isTickSide){
	// Advance and expire independent buffs on side[0..size-1] whose vanishPriority matches isTickSide.
	// side/size: combatant array being ticked; isTickSide: true in tickSide, false in endTurnSide.
	size_t write = 0;
	for(size_t i = 0;i < independentStatList.size();i++){
		IndependentStat &entry = independentStatList[i];
		if(entry.vanishPriority == isTickSide && entry.target >= side && entry.target < side + size){
			if(entry.delayTick)entry.delayTick = false;
			else if(--entry.roundLimit <= 0){
				entry.target->*(entry.field) -= entry.amount;
				continue;
			}
		}
		if(write != i)independentStatList[write] = entry;
		write++;
	}
	independentStatList.resize(write);

	size_t mwrite = 0;
	for(size_t i = 0;i < independentMultiStatList.size();i++){
		IndependentMultiStat &entry = independentMultiStatList[i];
		if(entry.vanishPriority == isTickSide && entry.target >= side && entry.target < side + size){
			if(entry.delayTick)entry.delayTick = false;
			else if(--entry.roundLimit <= 0){
				eraseOneValue(entry.target->*(entry.field),entry.amount);
				continue;
			}
		}
		if(mwrite != i)independentMultiStatList[mwrite] = entry;
		mwrite++;
	}
	independentMultiStatList.resize(mwrite);
}

void Fight::clearSkillStat_Skillonly(char_bat &self){
	// Roll back and remove all skill-bound stat/status entries cast by self.
	skillStatList.erase(remove_if(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &change){
		if(change.caster != &self)return false;
		change.target->*(change.field) -= change.amount;
		return true;
	}),skillStatList.end());
	skillMultiStatList.erase(remove_if(skillMultiStatList.begin(),skillMultiStatList.end(),[&](const SkillMultiStat &change){
		if(change.caster != &self)return false;
		eraseOneValue(change.target->*(change.field),change.amount);
		return true;
	}),skillMultiStatList.end());
}

bool Fight::RemoveStat(char_bat &targ,int char_bat::*field){
	// Remove and roll back all active buffs matching (targ, field) from both independentStatList and skillStatList.
	// field: char_bat stat/status member pointer to cleanse (e.g. &char_bat::stun or &char_bat::silent).
	bool removed = false;
	independentStatList.erase(remove_if(independentStatList.begin(),independentStatList.end(),[&](const IndependentStat &entry){
		if(entry.target != &targ || entry.field != field)return false;
		targ.*field -= entry.amount;
		removed = true;
		return true;
	}),independentStatList.end());
	skillStatList.erase(remove_if(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &entry){
		if(entry.target != &targ || entry.field != field)return false;
		targ.*field -= entry.amount;
		removed = true;
		return true;
	}),skillStatList.end());
	return removed;
}

void Fight::clearTargetStat(char_bat &targ){
	// Remove and roll back all active buffs applied to targ across both lists (called on permanent defeat).
	independentStatList.erase(remove_if(independentStatList.begin(),independentStatList.end(),[&](const IndependentStat &entry){
		if(entry.target != &targ)return false;
		targ.*(entry.field) -= entry.amount;
		return true;
	}),independentStatList.end());
	skillStatList.erase(remove_if(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &entry){
		if(entry.target != &targ)return false;
		targ.*(entry.field) -= entry.amount;
		return true;
	}),skillStatList.end());
	independentMultiStatList.erase(remove_if(independentMultiStatList.begin(),independentMultiStatList.end(),[&](const IndependentMultiStat &entry){
		if(entry.target != &targ)return false;
		eraseOneValue(targ.*(entry.field),entry.amount);
		return true;
	}),independentMultiStatList.end());
	skillMultiStatList.erase(remove_if(skillMultiStatList.begin(),skillMultiStatList.end(),[&](const SkillMultiStat &entry){
		if(entry.target != &targ)return false;
		eraseOneValue(targ.*(entry.field),entry.amount);
		return true;
	}),skillMultiStatList.end());
}

int Fight::statusRemainingTurns(const char_bat &who,int char_bat::*field) const{
	// Compute the maximum remaining duration of an active status on who across both buff lists.
	// field: reference-counted status member (&char_bat::stun or &char_bat::silent).
	int best = 0;
	for(const IndependentStat &entry : independentStatList){
		if(entry.target == &who && entry.field == field && entry.amount > 0){
			best = max(best,entry.roundLimit);
		}
	}
	for(const SkillStat &entry : skillStatList){
		if(entry.target == &who && entry.field == field && entry.amount > 0 && entry.caster && entry.caster->inskill > 0){
			best = max(best,entry.caster->inskill);
		}
	}
	return best;
}

vector<char_bat*> Fight::clearSkillState(char_bat &self){
	// Roll back all SkillStat entries cast by self and return the targets needing effectvanish callbacks.
	if(self.inskill <= 0)return {};
	self.inskill = 0;
	clearSkillStat_Skillonly(self);
	vector<char_bat*> targets;
	for(const SkillCastTarget &cast : skillCastTargets){
		if(cast.caster == &self)targets.push_back(cast.target);
	}
	skillCastTargets.erase(remove_if(skillCastTargets.begin(),skillCastTargets.end(),[&](const SkillCastTarget &cast){
		return cast.caster == &self;
	}),skillCastTargets.end());
	return targets;
}

void Fight::skill_done(char_bat &self,bool manual/*=false*/){
	// Immediately end self's active skill, run its expiration (or manual-stop) callbacks, and resync alive counts.
	vector<char_bat*> targets = clearSkillState(self);
	const auto &cb = (manual && self.sk.effectManualVanish) ? self.sk.effectManualVanish : self.sk.effectvanish;
	if(targets.empty() || !cb)return;
	for(char_bat *target : targets)cb(*this,self,*target);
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
	// Process end-of-turn SP gain, HP regen, supply reload, and endTurnSide independent buff expiration (vanishPriority=false).
	// side/size: combatant array and active entry count for the side finishing its turn.
	for(int i = 0;i < size;i++){
		char_bat &self = side[i];
		if(!self.alive)continue;
		if(self.sp < self.sk.needsp && (!self.inskill || self.sk.hindertick))self.sp++;
		if(self.hprecovery > 0)self.hp = min(self.maxhp,self.hp + self.hprecovery);
		if(self.insupply)self.bullets += 3;
	}
	clearSkillStat_Timeonly(side,size,false);
}

void Fight::tickSide(char_bat side[],int size){
	// Tick down independent tickSide buffs and active skill durations; rolls back all expiring buffs before callbacks.
	// side/size: combatant array and active entry count for the side starting its turn.
	clearSkillStat_Timeonly(side,size,true);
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
	// Check a side for combatants at <= 0 HP, triggering revive (cleansing controls) or permanent defeat.
	// side/size: combatant array and active entry count to inspect.
	for(int i = 0;i < size;i++){
		char_bat &who = side[i];
		if(!who.alive)continue;
		if(who.hp <= 0){
			if(who.revive > 0){
				who.revive--;
				who.hp = who.maxhp;
				RemoveStat(who,&char_bat::stun);
				RemoveStat(who,&char_bat::silent);
				string msg = who.displayName() + " revived! Full HP restored and control effects cleared";
				if(who.revive > 0)msg += " (" + to_string(who.revive) + " revive left)";
				msg += "!";
				pendingRevives.push_back(move(msg));
				if(!who.reviveffect.empty()){
					auto cb = move(who.reviveffect.front());
					who.reviveffect.pop();
					if(cb)cb(*this,who);
				}
				continue;
			}
			who.hp = 0;
			who.alive = false;
			clearTargetStat(who);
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
	logSkill(joinStrings(msgs,"\n"));
}

void Fight::noteRevive(const string &note){
	// Append a revive-effect message to display alongside revive notices without interrupting batch logs.
	if(!note.empty())pendingRevives.push_back(note);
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
		frameprintf("%s",wrapLogText(colorizeBattleLog(msg)).c_str());
		waitforreturn("\n\nPress [c] or [Enter] to continue");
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
	string entry = to_string(dmg) + " to " + targ.displayName();
	if(!targ.alive)entry += string(" (") + CLR_RED + "Defeated" + CLR_RESET + ")";
	else if(!extra.empty())entry += " (" + extra + ")";
	batchLog.damages.push_back(move(entry));
}

void Fight::noteEffect(const string &label,const char_bat &targ){
	// Group targets sharing the same buff/debuff/status label into one merged line.
	// label: effect description merged across all targets receiving it.
	if(!batchLog.active || label.empty())return;
	const string shown = targ.displayName();
	for(auto &entry : batchLog.effects){
		if(entry.first == label){
			entry.second.push_back(shown);
			return;
		}
	}
	batchLog.effects.push_back({label,{shown}});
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

void Fight::applySkill(char_bat &self,char_bat &targ){
	// Execute self's skill callback on one target, track expiration targets, and sync alive/revive state.
	if(self.inskill > 0 && (self.sk.effectvanish || self.sk.effectManualVanish))skillCastTargets.push_back({&self,&targ});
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
		int targetable = 0;
		for(int j = 0;j < size;j++){
			if(ally ? targets[j].alive : canTargetEnemy(exct,targets[j]))targetable++;
		}
		if(!ally && targetable == 0){
			clearScreen();
			printfightUI();
			if(!confirmmenu([&]{frameprintf("No enemies can be targeted. Cast %s anyway?\n",exct.sk.name.c_str());}))return;
		}
		startSkill(exct,targetable);
		if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
		beginBatch(exct.displayName() + " used " + exct.sk.name);
		if(!ally && targetable == 0)batchLog.noTargets = true;
		for(int j = 0;j < size && exct.alive && !endgame();j++){
			if(ally ? targets[j].alive : canTargetEnemy(exct,targets[j]))applySkill(exct,targets[j]);
		}
		if(exct.alive && exct.sk.selfEffect){
			exct.sk.selfEffect(*this,exct);
			syncalive();
		}
		endBatch();
		return;
	}

	int availCount = 0;
	for(int j = 0;j < size;j++){
		if(ally ? targets[j].alive : canTargetEnemy(exct,targets[j]))availCount++;
	}
	const int limit = exct.sk.allowrepeatatk ? max(1,exct.sk.targ) : min(max(1,exct.sk.targ),max(1,availCount));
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
			const bool hideBlocked = !ally && targ.alive && targ.hidden > 0 && exct.anti_hide <= 0;
			string name = targ.displayName();
			if(!targ.alive)name += string("   ") + CLR_RED + "Defeated" + CLR_RESET;
			else if(hideBlocked)name += string("   ") + CLR_BGREEN + "Hide" + CLR_RESET;
			else if(!exct.sk.allowrepeatatk && att[j])name += "   Selected";
			else if(ally && targ.stun)name += string("   ") + CLR_RED + "Stunned" + CLR_RESET + " " + CLR_BLUE + to_string(statusRemainingTurns(targ,&char_bat::stun)) + CLR_RESET;
			vector<pair<funcbool,string>> req = nullreq;
			if(!ally && exct.sk.affectedbymock){
				req.push_back({[&,j]{
					return targets[j].mockery >= maxTargetableMockery(exct,targets,size,att,!exct.sk.allowrepeatatk);
				},"You have to attack an enemy with higher mockery level."});
			}
			pmenu.add(name,[&,j]{
				if(atked == 0)startSkill(exct,limit);
				if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
				att[j] = true;
				atked++;
				const bool splashBatch = exct.sk.splashrange > 0;
				if(splashBatch)beginBatch(exct.displayName() + " used " + exct.sk.name);
				applySkill(exct,targets[j]);
				if(splashBatch)endBatch();
			},req,[&,j,hideBlocked]{return !targets[j].alive || hideBlocked || (!exct.sk.allowrepeatatk && att[j]);});
		}
	};
	showmenu(pmenu,[&]{
		if(endgame() || !exct.alive || atked >= limit || exct.bullets < exct.sk.actualAmmo())return true;
		if(atked > 0){
			bool anyLeft = false;
			for(int j = 0;j < size;j++){
				if((ally ? targets[j].alive : canTargetEnemy(exct,targets[j])) && (exct.sk.allowrepeatatk || !att[j])){
					anyLeft = true;break;
				}
			}
			if(!anyLeft)return true;
		}
		return false;
	});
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
	// Perform an AoE normal attack for ally chara[i] against all targetable enemies with merged logging.
	// i: index in chara of the acting ally.
	int targetable = 0;
	for(int j = 0;j < ensum;j++)if(canTargetEnemy(chara[i],frisk[j]))targetable++;
	if(targetable == 0){
		clearScreen();
		printfightUI();
		if(!confirmmenu([]{frameprintf("No enemies can be targeted. Attack anyway (still consumes action)?\n");}))return;
		chara[i].acted = true;
		beginBatch(chara[i].displayName() + " attacked all enemies");
		batchLog.noTargets = true;
		endBatch();
		return;
	}
	beginBatch(chara[i].displayName() + " attacked all enemies");
	for(int j = 0;j < ensum && !endgame();j++){
		if(canTargetEnemy(chara[i],frisk[j]) && !playerAttack(chara[i],frisk[j]))break;
	}
	endBatch();
}

void Fight::atkmenu(int i){
	// Open target selection for ally chara[i]'s normal attack (repeating targets allowed when allowrepeatatk is true).
	// i: index in chara of the acting ally.
	char_bat &exct = chara[i];
	menu pmenu;
	int atked = 0;
	int availCount = 0;
	for(int j = 0;j < ensum;j++)if(canTargetEnemy(exct,frisk[j]))availCount++;
	const int limit = exct.allowrepeatatk ? max(1,exct.targ) : min(max(1,exct.targ),max(1,availCount));
	bool att[5]{};
	pmenu.pre = [&]{
		printfightUI();
		if(limit > 1)frameprintf("Choose an enemy to attack (%d/%d):",atked + 1,limit);
		else frameprintf("Choose an enemy to attack:");
		pmenu.opts.clear();
		for(int j = 0;j < ensum;j++){
			const bool hideBlocked = frisk[j].alive && frisk[j].hidden > 0 && exct.anti_hide <= 0;
			string name = frisk[j].displayName();
			if(!frisk[j].alive)name += string("   ") + CLR_RED + "Defeated" + CLR_RESET;
			else if(hideBlocked)name += string("   ") + CLR_BGREEN + "Hide" + CLR_RESET;
			else if(!exct.allowrepeatatk && att[j])name += "   Selected";
			pmenu.add(name,[&,j]{
				if(!playerAttack(exct,frisk[j]))return;
				atked++;
				att[j] = true;
			},{{[&,j]{
				return frisk[j].mockery >= maxTargetableMockery(exct,frisk,ensum,att,!exct.allowrepeatatk);
			},"You have to attack an enemy with higher mockery level."}},
			[&,j,hideBlocked]{return !frisk[j].alive || hideBlocked || (!exct.allowrepeatatk && att[j]);});
		}
	};
	showmenu(pmenu,[&]{
		if(endgame() || !exct.alive || atked >= limit || (atked > 0 && exct.wea.usebullets && exct.bullets < exct.combo))return true;
		if(atked > 0){
			bool anyLeft = false;
			for(int j = 0;j < ensum;j++){
				if(canTargetEnemy(exct,frisk[j]) && (exct.allowrepeatatk || !att[j])){
					anyLeft = true;break;
				}
			}
			if(!anyLeft)return true;
		}
		return false;
	});
}

void Fight::changesupply(int i){
	// Toggle ammo-reloading supply mode on ally chara[i], applying or removing its defensive penalties.
	// i: index in chara of the toggling ally.
	if(chara[i].insupply){
		chara[i].insupply = false;
		chara[i].fragile -= 25;
		chara[i].upres_c += 20;
		chara[i].updef_rate += 50;
	}
	else{
		chara[i].insupply = true;
		chara[i].fragile += 25;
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
		frameprintf("%s",chara[i].displayName().c_str());
		if(chara[i].inskill)frameprintfColor("   %sSkill Continuing%s   %d",CLR_BGREEN,CLR_RESET,chara[i].inskill);
		if(chara[i].silent)frameprintfColor("   %sSilenced%s   %d",CLR_RED,CLR_RESET,statusRemainingTurns(chara[i],&char_bat::silent));
		bool ready = skillready(chara[i]);
		if(ready && !chara[i].silent)frameprintf("'s skill \"%s\" is ready:",chara[i].sk.name.c_str());
		pmenu.opts.clear();
		string skilname = "Use the skill";
		funcbool disabled = [&]{return chara[i].silent != 0;};
		if(ready && chara[i].silent)skilname += string("   ") + CLR_RED + "Silenced" + CLR_RESET;
		pmenu.add("Normal Attack",[&]{
			if(chara[i].hitAll)attackAll(i);
			else atkmenu(i);
		},{make_pair([&]{return !chara[i].insupply;},"Supplying...")});
		if(ready)pmenu.add(skilname,[&]{skillmenu(i);},{
			make_pair([&]{return !chara[i].insupply;},"Supplying..."),
			make_pair([&]{return chara[i].bullets >= chara[i].sk.actualAmmo();},"Not enough bullets!")
		},disabled);
		if(chara[i].inskill > 0 && !chara[i].sk.hindertick){
			pmenu.add("Stop the skill",[&]{skill_done(chara[i],true);});
		}
		if(chara[i].wea.usebullets)pmenu.add(chara[i].insupply ? "End Supply Mode" : "Enter Supply Mode",[&]{changesupply(i);});
	};
	showmenu(pmenu,[&]{return endgame() || !chara[i].alive || chara[i].stun || chara[i].acted;});
}

bool Fight::allyRound(){
	// Run the player's action phase, end-of-turn player ticks, and enemy turn-start ticks. Returns false on retreat or battle end.
	for(int i = 0;i < alsum;i++)chara[i].acted = false;
	menu pmenu;
	pmenu.pre = [&]{
		printfightUI();
		frameprintf("Choose a character to act:");
		pmenu.opts.clear();
		for(int i = 0;i < alsum;i++){
			string name = chara[i].displayName();
			funcbool disabled = [&,i]{return !chara[i].alive || chara[i].stun || chara[i].acted;};
			if(!chara[i].alive)name += string("   ") + CLR_RED + "Defeated" + CLR_RESET;
			else{
				if(skillready(chara[i]) && !chara[i].silent)name += string(" ") + CLR_BGREEN + "!" + CLR_RESET;
				if(chara[i].stun)name += string("   ") + CLR_RED + "Stunned" + CLR_RESET + " " + CLR_BLUE + to_string(statusRemainingTurns(chara[i],&char_bat::stun)) + CLR_RESET;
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
	if(retreated || endgame())return false;
	bool autoskip = true;
	for(int i = 0;i < alsum;i++)autoskip = autoskip && !(!chara[i].acted && chara[i].alive && !chara[i].stun);
	endTurnSide(chara,alsum);
	tickSide(frisk,ensum);
	if(autoskip){
		clearScreen();
		printfightUI();
		linepreep("All available operations done,\nautomatically switching to your enemy to take action.",800);
	}
	return true;
}

void Fight::enemyRound(){
	// Run every living enemy's skill/attack turn, then process enemy end-of-turn and player turn-start ticks.
	for(int i = 0;i < ensum && !endgame();i++){
		char_bat &exct = frisk[i];
		if(exct.stun || !exct.alive)continue;
		if(skillready(exct) && !exct.silent && exct.bullets >= exct.sk.actualAmmo()){
			if(exct.sk.target == SkillSelf){
				startSkill(exct);
				if(exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
				applySkill(exct,exct);
				if(exct.alive && exct.sk.selfEffect){
					exct.sk.selfEffect(*this,exct);
					syncalive();
				}
			}
			else{
				const bool ally = exct.sk.target == SkillAlly || exct.sk.target == SkillAllAllies;
				const bool allTargets = exct.sk.target == SkillAllAllies || exct.sk.target == SkillAllEnemies;
				const bool useMockery = !ally && exct.sk.affectedbymock;
				const bool checkHidden = !ally;
				char_bat *targets = ally ? frisk : chara;
				const int sideSize = ally ? ensum : alsum;
				auto order = exct.shuffledTargets(targets,sideSize,useMockery,checkHidden);
				if(!order.empty()){
					if(ally && exct.sk.mode == 4){
						sort(order.begin(),order.end(),[&](int lhs,int rhs){
							return 1LL * targets[lhs].hp * targets[rhs].maxhp <
							       1LL * targets[rhs].hp * targets[lhs].maxhp;
						});
					}
					const int size = (int)order.size();
					const int limit = allTargets ? size : (exct.sk.allowrepeatatk ? max(1,exct.sk.targ) : min(max(1,exct.sk.targ),size));
					const bool batchCast = allTargets || exct.sk.targ > 1 || exct.sk.splashrange > 0;
					startSkill(exct,limit);
					if(allTargets && exct.sk.ammoCost)exct.bullets -= exct.sk.actualAmmo();
					if(batchCast)beginBatch(exct.displayName() + " used " + exct.sk.name);
					for(int j = 0;j < limit && exct.alive && !endgame();j++){
						int pick = -1;
						if(!allTargets && exct.sk.allowrepeatatk){
							auto living = exct.shuffledTargets(targets,sideSize,useMockery,checkHidden);
							if(living.empty())break;
							pick = living[0];
						}
						else{
							if(j >= size || !targets[order[j]].alive)continue;
							if(checkHidden && targets[order[j]].hidden > 0 && exct.anti_hide <= 0)continue;
							pick = order[j];
						}
						if(!allTargets && exct.sk.ammoCost){
							if(exct.bullets < exct.sk.actualAmmo())break;
							exct.bullets -= exct.sk.actualAmmo();
						}
						applySkill(exct,targets[pick]);
					}
					if(exct.alive && exct.sk.selfEffect){
						exct.sk.selfEffect(*this,exct);
						syncalive();
					}
					if(batchCast)endBatch();
				}
			}
			if(exct.acted || exct.stun || !exct.alive || endgame())continue;
		}
		auto attackOrder = exct.shuffledTargets(chara,alsum,true,true);
		if(attackOrder.empty())continue;
		const bool batchAttack = exct.hitAll || exct.targ > 1;
		if(batchAttack)beginBatch(exct.displayName() + (exct.hitAll ? " attacked all allies" : " attacked"));
		int atked = 0;
		if(!exct.hitAll && exct.allowrepeatatk && exct.targ > 1){
			for(int j = 0;j < exct.targ && exct.alive && !endgame();j++){
				auto living = exct.shuffledTargets(chara,alsum,true,true);
				if(living.empty())break;
				normalAttack(exct,chara[living[0]]);
			}
		}
		else{
			for(int j : attackOrder){
				if((!exct.hitAll && atked >= exct.targ) || !exct.alive || endgame())break;
				char_bat &targ = chara[j];
				if(!canTargetEnemy(exct,targ))continue;
				normalAttack(exct,targ);
				atked++;
			}
		}
		if(batchAttack)endBatch();
	}
	if(endgame())return;
	endTurnSide(frisk,ensum);
	clearScreen();
	printfightUI();
	exprinp("Going to the next round...",600);
	tickSide(chara,alsum);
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
		if(!allyRound())break;
		enemyRound();
		if(endgame())break;
	}
	clearScreen();
	printfightUI();
	return !retreated && !enleft;
}

void Fight::printCombatant(const char_bat &who,bool ally) const{
	// Render one combatant's stats and active status tags (green -> cyan -> red; hitAll omitted) into the frame buffer.
	// ally: true for player side (shows bullets/supplying and omits stun, which the action menu displays).
	const string shown = who.displayName();
	if(who.name.size() >= 15)frameprintf("\n%s ",shown.c_str());
	else frameprintf("\n%s%s",shown.c_str(),string(15 - who.name.size(),' ').c_str());
	if(!who.alive){
		frameprintf("%sDefeated%s\n",CLR_RED,CLR_RESET);
		return;
	}
	int hpcnt = who.hp ? W_cos(who.hp) : 1;
	frameprintfColor("HP:%d/%-6d",who.hp,who.maxhp);
	for(int i = 1;i <= 4 - hpcnt;i++)frameprintf(" ");
	frameprintfColor("ATK:%-6dDEF:%-6dRES:%-6d",(int)cal_atk(who),(int)cal_def(who),cal_res(who));
	if(who.sk.needsp != -1){
		if(ally){
			int spcnt = who.sp ? W_cos(who.sp) : 1;
			frameprintfColor("SP:%d/%-4d",who.sp,who.sk.needsp);
			for(int i = 1;i <= 4 - spcnt;i++)frameprintf(" ");
		}
		else frameprintfColor("SP:%d/%d",who.sp,who.sk.needsp);
	}
	if(ally && who.wea.usebullets)frameprintfColor("Bullets:%d",who.bullets);
	frameprintf("\n");
	// Green status tags
	if(who.inskill)frameprintfColor("%sSkill Continuing%s %d   ",CLR_BGREEN,CLR_RESET,who.inskill);
	if(ally && who.insupply)frameprintf("%sSupplying%s   ",CLR_BGREEN,CLR_RESET);
	if(who.mockery != 0)frameprintfColor("%sMock%s %d   ",CLR_BGREEN,CLR_RESET,who.mockery);
	if(who.hidden > 0)frameprintf("%sHide%s   ",CLR_BGREEN,CLR_RESET);
	// Cyan positive buffs
	if(who.combo > 1)frameprintfColor("%sCombo%s %-4d",CLR_CYAN,CLR_RESET,who.combo);
	if(who.revive > 0)frameprintfColor("%sRevive%s %d   ",CLR_CYAN,CLR_RESET,who.revive);
	if(who.hprecovery > 0)frameprintfColor("%sHPRec%s %d   ",CLR_CYAN,CLR_RESET,who.hprecovery);
	if(who.protection > 0)frameprintfColor("%sProtection%s %d%%   ",CLR_CYAN,CLR_RESET,who.protection);
	if(who.defpierce > 0)frameprintfColor("%sPierce%s %d%%   ",CLR_CYAN,CLR_RESET,who.defpierce);
	if(who.respierce > 0)frameprintfColor("%sErode%s %d   ",CLR_CYAN,CLR_RESET,who.respierce);
	if(who.anti_hide > 0)frameprintf("%sVisualize%s   ",CLR_CYAN,CLR_RESET);
	if(who.stunresist)frameprintf("%sStunResist%s   ",CLR_CYAN,CLR_RESET);
	// Red debuffs
	if(!ally && who.stun)frameprintfColor("%sStunned%s %d   ",CLR_RED,CLR_RESET,statusRemainingTurns(who,&char_bat::stun));
	if(who.silent)frameprintfColor("%sSilenced%s %d  ",CLR_RED,CLR_RESET,statusRemainingTurns(who,&char_bat::silent));
	if(who.fragile > 0)frameprintfColor("%sFragile%s %d%%   ",CLR_RED,CLR_RESET,who.fragile);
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

static int damageagainst(double attack,const char_bat &self,const char_bat &target,int mode,int skPierce = 0){
	// Compute single-hit post-mitigation damage (minimum 1, 5% floor, actual_def/actual_res pierce, multiplicative Fragile and Protection with 10% floor).
	// attack: pre-mitigation attack value; mode: 1=physical (DEF), 2=arts (RES), other=unmitigated; skPierce: instant skill pierce.
	const int fragileMul = max(0,100 + target.fragile);
	const int protMul = max(10,100 - target.protection);
	if(mode == 1)return max(1,(int)(max(attack / 20,attack - actual_def(self,target,skPierce)) * fragileMul * protMul / 10000.0));
	if(mode == 2)return max(1,(int)(max(attack / 20,attack * (100 - actual_res(self,target,skPierce)) / 100.0) * fragileMul * protMul / 10000.0));
	return static_cast<int>(attack);
}

void Fight::normalAttack(const char_bat &self,char_bat &targ){
	// Execute one normal attack (using splashMainrate% when splashrange > 0, and splashrate% for splash, costing no extra bullets).
	const int hits = self.mode == 1 || self.mode == 2 ? self.combo : 1;
	const double mainAtk = actual_atk(self,self.splashrange > 0 ? self.splashMainrate : 100);
	const int mainDmg = damageagainst(mainAtk,self,targ,self.mode) * hits;
	const vector<char_bat*> splashed = self.splashrange > 0 ? splashTargets(targ,self.splashrange) : vector<char_bat*>{};
	if(!batchLog.active && splashed.empty()){
		applyDamage(self,targ,mainDmg,self.mode);
		return;
	}
	const bool ownBatch = !batchLog.active;
	if(ownBatch)beginBatch(self.displayName() + " attacked " + targ.displayName());
	string kind = self.mode == 2 ? "arts" : "physical";
	if(hits > 1)kind += " (" + to_string(hits) + " hits)";
	applyDamage(self,targ,mainDmg,self.mode,false);
	noteDamage(targ,mainDmg,kind);
	const double splashAtk = actual_atk(self,self.splashrate);
	for(char_bat *nb : splashed){
		if(!nb->alive)continue;
		const int sdmg = damageagainst(splashAtk,self,*nb,self.mode) * hits;
		applyDamage(self,*nb,sdmg,self.mode,false);
		noteDamage(*nb,sdmg,kind,"Splash");
	}
	if(ownBatch)endBatch();
}

int Fight::dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits/*=1*/,bool refresh/*=true*/,int pierce/*=0*/){
	// Deal atkRate% actual_atk damage of the given mode for hits strikes (multiplied after per-hit mitigation).
	// mode: 1=physical/2=arts; atkRate: percentage of ATK; hits: strike count; refresh: false when caller logs damage itself; pierce: instant skill pierce.
	const double attack = actual_atk(self,atkRate);
	return applyDamage(self,targ,damageagainst(attack,self,targ,mode,pierce) * hits,mode,refresh);
}

pair<int,int> Fight::dealSkillDualDamage(const char_bat &self,char_bat &targ,int hits/*=1*/){
	// Deal primary skill damage plus opposite-mode secondary damage (anothermode_rate% actual_atk + anothermode_c) in one strike.
	// hits: strike count multiplied after per-hit mitigation; returns {primaryDmg, secondaryDmg}.
	if(!targ.alive)return {0,0};
	const int mode = self.sk.mode;
	const int pPierce = mode == 1 ? self.sk.defpierce : (mode == 2 ? self.sk.respierce : 0);
	const double primaryAtk = actual_atk(self,self.sk.atk_rate);
	const int primaryDmg = damageagainst(primaryAtk,self,targ,mode,pPierce) * hits;
	int secondaryDmg = 0;
	if((mode == 1 || mode == 2) && (self.sk.anothermode_rate || self.sk.anothermode_c)){
		const int otherMode = mode == 1 ? 2 : 1;
		const int sPierce = otherMode == 1 ? self.sk.defpierce : self.sk.respierce;
		const double otherAtk = max(0.0,actual_atk(self,self.sk.anothermode_rate) + self.sk.anothermode_c);
		secondaryDmg = damageagainst(otherAtk,self,targ,otherMode,sPierce) * hits;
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
	if(mode == 1)frameprintfColor("%s has done %d physical damage to %s!\n",self.displayName().c_str(),damage,targ.displayName().c_str());
	if(mode == 2)frameprintfColor("%s has done %d arts damage to %s!\n",self.displayName().c_str(),damage,targ.displayName().c_str());
	if(!targ.alive)frameprintf("%s has been %sdefeated%s!\n",targ.displayName().c_str(),CLR_RED,CLR_RESET);
	waitforreturn("\nPress [c] or [Enter] to continue");
	flushRevives();
	return damage;
}

void Fight::logSkill(const string &msg,int /*ms*/,const char_bat *targ/*=nullptr*/){
	// Refresh the battle UI, display a wrapped skill log until confirmed, and flush any queued revives.
	// targ: optional target checked to append a defeat notice on the same frame.
	clearScreen();
	printfightUI();
	frameprintf("%s\n",wrapLogText(colorizeBattleLog(msg)).c_str());
	if(targ && !targ->alive)frameprintf("%s has been %sdefeated%s!\n",targ->displayName().c_str(),CLR_RED,CLR_RESET);
	waitforreturn("\nPress [c] or [Enter] to continue");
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
	independentStatList.clear();
	skillStatList.clear();
	independentMultiStatList.clear();
	skillMultiStatList.clear();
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
	char1.star = char2.star;
	char1.res = char2.res;
	char1.upres_c = 0;
	char1.silent = 0;
	char1.stun = 0;
	char1.fragile = 0;
	char1.protection = 0;
	char1.sk = *(char2.sk);
	char1.sp = char2.sk -> firsp;
	char1.wea = *(char2.wea);
	char1.insupply = false;
	char1.alive = true;
	if(char2.sk->needsp == -1)char1.inskill = char2.sk->last;
	else char1.inskill = 0;
	return char1;
}
