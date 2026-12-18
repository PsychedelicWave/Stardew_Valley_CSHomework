#include"fight.h"
#include"Animeach.h"
#include"Growthpart.h"
#include"setups.h"

#include<algorithm>
#include<cassert>
#include<cctype>
#include<cstdlib>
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

static string formatTurns(int turns){
	// Format remaining turns in blue, displaying ∞ when > 99 (permanent duration).
	return string(CLR_BLUE) + (turns > 99 ? "\u221E" : to_string(turns)) + CLR_RESET;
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
				{"StunResist",CLR_CYAN},
				{"cleared stun",CLR_CYAN},
				{"cleared silence",CLR_CYAN},
				{"Protection",CLR_CYAN},
				{"Visualize",CLR_CYAN},
				{"Pierce",CLR_CYAN},
				{"Erode",CLR_CYAN},
				{"Combo",CLR_CYAN},
				{"combo",CLR_CYAN},
				{"Hide",CLR_BGREEN},
				{"Mock",CLR_BGREEN},
				{"Fragile",CLR_RED},
				{"Wither",CLR_RED},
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

double cal_atk(const char_bat &subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);} // Compute effective panel ATK after weapon and additive/percent modifiers.
double cal_def(const char_bat &subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);} // Compute effective panel DEF after weapon and modifiers.
static int cal_res(const char_bat &subj){return max(0,subj.res + subj.wea.res + subj.upres_c);} // Compute effective panel arts RES (floored at 0, uncapped above 100).
int cal_maxhp(const char_bat &subj){return max(1,static_cast<int>(1.0 * subj.maxhp * max(0,100 + subj.upmaxhp_rate) / 100.0 + subj.upmaxhp_c));} // Compute effective panel max HP (minimum 1).

static void applyStatDelta(char_bat &targ,int char_bat::*field,int delta){
	// Apply delta to targ.*field; when max HP modifiers change on a living unit, scale current HP by newMax/oldMax.
	const bool isMaxHp = (field == &char_bat::upmaxhp_rate || field == &char_bat::upmaxhp_c);
	const int oldMax = isMaxHp ? cal_maxhp(targ) : 0;
	targ.*field += delta;
	if(isMaxHp && targ.alive && targ.hp > 0){
		const int newMax = cal_maxhp(targ);
		if(newMax != oldMax){
			targ.hp = max(1,min(newMax,static_cast<int>(1.0 * targ.hp * newMax / oldMax)));
		}
	}
}

static double actual_atk(const char_bat &subj,int rate = 100){
	// Compute actual attack value after applying rate% and all independent multiplicative atkrate buffs.
	double val = cal_atk(subj) * rate / 100.0;
	for(int mult : subj.atkrate)val *= mult / 100.0;
	return max(0.0,val);
}

static double actual_def(const char_bat &self,const char_bat &target,int skDefPierce = 0){
	// Compute effective DEF against self after independent multiplicative defrate% and combatant/skill defpierce%.
	double val = cal_def(target);
	for(int mult : target.defrate)val *= mult / 100.0;
	return max(0.0,val * max(0,100 - self.defpierce) / 100.0 * max(0,100 - skDefPierce) / 100.0);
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

void Fight::rollbackStat(char_bat &targ,const StatField &field,int amount){
	// Revert one stat entry on targ according to its StatField variant.
	if(field.kind == StatField::Multi)eraseOneValue(targ.*(field.multi),amount);
	else if(field.kind == StatField::Accompany){
		auto it = find(targ.accompanyDamages.begin(),targ.accompanyDamages.end(),field.accompany);
		if(it != targ.accompanyDamages.end())targ.accompanyDamages.erase(it);
	}
	else applyStatDelta(targ,field.scalar,-amount);
}

void Fight::addSkillStat_Timeonly(char_bat &self,char_bat &targ,int char_bat::*field,int amount,int roundLimit,bool vanishPriority/*=false*/,bool delayTick/*=false*/){
	// Apply a time-bound independent stat/status change tracked in independentStatList (recording self as caster).
	// field: char_bat member pointer; roundLimit: active turns; vanishPriority: true=tickSide (positive buffs and Wither), false=endTurnSide (other debuffs/controls).
	// delayTick: true skips one decrement when applied right before a matching tick (by convention only action-consuming skills may self-stun immediately).
	if(!targ.alive || !amount || roundLimit <= 0)return;
	if(targ.stunresist && field == &char_bat::stun && amount > 0)return;
	if(field == &char_bat::wither)vanishPriority = true; // Wither always settles and expires on tickSide (no delayTick needed for same-side application).
	independentStatList.push_back({&self,&targ,field,amount,roundLimit,vanishPriority,delayTick});
	applyStatDelta(targ,field,amount);
}

void Fight::addSkillStat_Timeonly(char_bat &self,char_bat &targ,vector<int> char_bat::*field,int amount,int roundLimit,bool vanishPriority/*=false*/,bool delayTick/*=false*/){
	// Overload for time-bound multiplicative buff entries (e.g. &char_bat::atkrate) tracked in independentStatList.
	if(!targ.alive || roundLimit <= 0)return;
	independentStatList.push_back({&self,&targ,field,amount,roundLimit,vanishPriority,delayTick});
	(targ.*field).push_back(amount);
}

vector<char_bat*> Fight::activeBuffCastersTo(const char_bat &targ,initializer_list<int char_bat::*> fields) const{
	// Return deduplicated living teammates on targ's side (excluding targ) who currently have an active positive buff in fields applied onto targ.
	const bool playerSide = (&targ >= chara && &targ < chara + alsum);
	const char_bat *sideBegin = playerSide ? chara : frisk;
	const char_bat *sideEnd = sideBegin + (playerSide ? alsum : ensum);
	auto matchesField = [&](const StatField &f){
		if(f.kind != StatField::Scalar)return false;
		for(auto m : fields)if(f.scalar == m)return true;
		return false;
	};
	vector<char_bat*> out;
	auto tryAdd = [&](char_bat *c){
		if(!c || c == &targ || !c->alive || c < sideBegin || c >= sideEnd)return;
		if(find(out.begin(),out.end(),c) == out.end())out.push_back(c);
	};
	for(const IndependentStat &e : independentStatList){
		if(e.target == &targ && e.amount > 0 && e.roundLimit > 0 && matchesField(e.field))tryAdd(e.caster);
	}
	for(const SkillStat &e : skillStatList){
		if(e.target == &targ && e.amount > 0 && matchesField(e.field))tryAdd(e.caster);
	}
	return out;
}

void Fight::addSkillStat_Skillonly(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once/*=false*/){
	// Apply a skill-bound stat/status change tracked in skillStatList and rolled back on skill_done.
	// field: char_bat member pointer; once: skip duplicates across targets of the same cast.
	if(!targ.alive || !amount)return;
	if(targ.stunresist && field == &char_bat::stun && amount > 0)return;
	if(self.inskill > 0){
		if(once && any_of(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &change){
			return change.caster == &self && change.target == &targ && change.field.kind == StatField::Scalar && change.field.scalar == field;
		}))return;
		skillStatList.push_back({&self,&targ,field,amount});
	}
	applyStatDelta(targ,field,amount);
}

void Fight::addSkillStat_Skillonly(char_bat &self,char_bat &targ,vector<int> char_bat::*field,int amount,bool once/*=false*/){
	// Overload for skill-bound multiplicative buff entries (e.g. &char_bat::atkrate) tracked in skillStatList.
	if(!targ.alive)return;
	if(self.inskill > 0){
		if(once && any_of(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &change){
			return change.caster == &self && change.target == &targ && change.field.kind == StatField::Multi && change.field.multi == field;
		}))return;
		skillStatList.push_back({&self,&targ,field,amount});
	}
	(targ.*field).push_back(amount);
}

void Fight::addSkillStat_Skillonly(char_bat &self,char_bat &targ,const accompanyDamage &acc,bool once/*=false*/){
	// Overload for skill-bound normal-attack bonus damage entries (always bound to caster's active skill & survival).
	if(!targ.alive || !acc.exct || (!acc.rate && !acc.C))return;
	if(self.inskill > 0){
		if(once && any_of(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &change){
			return change.caster == &self && change.target == &targ && change.field.kind == StatField::Accompany && change.field.accompany == acc;
		}))return;
		skillStatList.push_back({&self,&targ,StatField(acc),0});
	}
	targ.accompanyDamages.push_back(acc);
}

void Fight::clearSkillStat_Timeonly(char_bat side[],int size,bool isTickSide,size_t limit){
	// Advance and expire independent buffs on side[0..size-1] whose vanishPriority matches isTickSide (only indices < limit).
	// side/size: combatant array being ticked; isTickSide: true in tickSide, false in endTurnSide; limit: pre-vanish snapshot boundary.
	size_t write = 0;
	for(size_t i = 0;i < independentStatList.size();i++){
		IndependentStat &entry = independentStatList[i];
		if(i < limit && entry.vanishPriority == isTickSide && entry.target >= side && entry.target < side + size){
			if(entry.delayTick)entry.delayTick = false;
			else if(--entry.roundLimit <= 0){
				rollbackStat(*entry.target,entry.field,entry.amount);
				continue;
			}
		}
		if(write != i)independentStatList[write] = entry;
		write++;
	}
	independentStatList.resize(write);
}

void Fight::clearSkillStat_Skillonly(char_bat &self){
	// Roll back and remove all skill-bound stat/status entries cast by self.
	skillStatList.erase(remove_if(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &change){
		if(change.caster != &self)return false;
		rollbackStat(*change.target,change.field,change.amount);
		return true;
	}),skillStatList.end());
}

vector<char_bat*> Fight::activeSkillTargetsOf(const char_bat &caster,int char_bat::*field,bool excludeSelf/*=false*/) const{
	// Return still-living targets currently holding an active skill-bound scalar entry on field cast by caster.
	vector<char_bat*> out;
	for(const SkillStat &change : skillStatList){
		if(change.caster != &caster || change.field.kind != StatField::Scalar || change.field.scalar != field)continue;
		if(!change.target || !change.target->alive || (excludeSelf && change.target == &caster))continue;
		if(find(out.begin(),out.end(),change.target) == out.end())out.push_back(change.target);
	}
	return out;
}

vector<char_bat*> Fight::activeAccompanyTargetsOf(const char_bat &caster) const{
	// Return still-living targets that currently hold an active skill-bound accompanyDamage entry from caster.
	vector<char_bat*> out;
	for(const SkillStat &change : skillStatList){
		if(change.caster == &caster && change.field.kind == StatField::Accompany && change.target && change.target->alive){
			if(find(out.begin(),out.end(),change.target) == out.end())out.push_back(change.target);
		}
	}
	return out;
}

bool Fight::RemoveStat(char_bat &targ,int char_bat::*field){
	// Remove and roll back all active buffs matching (targ, field) from both independentStatList and skillStatList.
	// field: char_bat stat/status member pointer to cleanse (e.g. &char_bat::stun or &char_bat::silent).
	bool removed = false;
	size_t write = 0;
	const size_t origLimit = activeTickIndepCount ? *activeTickIndepCount : 0;
	for(size_t i = 0;i < independentStatList.size();i++){
		IndependentStat &entry = independentStatList[i];
		if(entry.target == &targ && entry.field.kind == StatField::Scalar && entry.field.scalar == field){
			applyStatDelta(targ,field,-entry.amount);
			if(activeTickIndepCount && i < origLimit)(*activeTickIndepCount)--;
			removed = true;
			continue;
		}
		if(write != i)independentStatList[write] = entry;
		write++;
	}
	independentStatList.resize(write);
	skillStatList.erase(remove_if(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &entry){
		if(entry.target != &targ || entry.field.kind != StatField::Scalar || entry.field.scalar != field)return false;
		applyStatDelta(targ,field,-entry.amount);
		removed = true;
		return true;
	}),skillStatList.end());
	return removed;
}

void Fight::clearTargetStat(char_bat &targ){
	// Remove and roll back all active buffs applied to targ across both lists (called on permanent defeat).
	size_t write = 0;
	const size_t origLimit = activeTickIndepCount ? *activeTickIndepCount : 0;
	for(size_t i = 0;i < independentStatList.size();i++){
		IndependentStat &entry = independentStatList[i];
		if(entry.target == &targ){
			rollbackStat(targ,entry.field,entry.amount);
			if(activeTickIndepCount && i < origLimit)(*activeTickIndepCount)--;
			continue;
		}
		if(write != i)independentStatList[write] = entry;
		write++;
	}
	independentStatList.resize(write);
	skillStatList.erase(remove_if(skillStatList.begin(),skillStatList.end(),[&](const SkillStat &entry){
		if(entry.target != &targ)return false;
		rollbackStat(targ,entry.field,entry.amount);
		return true;
	}),skillStatList.end());
}

int Fight::statusRemainingTurns(const char_bat &who,int char_bat::*field) const{
	// Compute the maximum remaining duration of an active status on who across both buff lists.
	// field: reference-counted status member (&char_bat::stun or &char_bat::silent).
	int best = 0;
	for(const IndependentStat &entry : independentStatList){
		if(entry.target == &who && entry.field.kind == StatField::Scalar && entry.field.scalar == field && entry.amount > 0){
			best = max(best,entry.roundLimit);
		}
	}
	for(const SkillStat &entry : skillStatList){
		if(entry.target == &who && entry.field.kind == StatField::Scalar && entry.field.scalar == field && entry.amount > 0 && entry.caster && entry.caster->inskill > 0){
			best = max(best,entry.caster->inskill);
		}
	}
	return best;
}

void Fight::clearSkillState(char_bat &self){
	// Clear self's active duration and roll back all skill-bound buffs cast by self.
	self.inskill = 0;
	clearSkillStat_Skillonly(self);
}

void Fight::runSkillVanish(char_bat &self,bool manual){
	// Execute self's expiration (or manual-stop) skill components, then resync alive state.
	const auto &comps = (manual && !self.sk.effectManualVanish.empty()) ? self.sk.effectManualVanish : self.sk.effectvanish;
	if(comps.empty())return;
	runSkillComponents(self,comps,false);
	syncalive();
}

void Fight::skill_done(const vector<char_bat*> &casters,bool manual/*=false*/){
	// Two-phase skill expiration: zero inskill, run all vanish callbacks first, then roll back all expiring skill-bound buffs.
	vector<char_bat*> expiring;
	for(char_bat *who : casters){
		if(!who || who->inskill <= 0)continue;
		if(find(activeVanishCasters.begin(),activeVanishCasters.end(),who) != activeVanishCasters.end())continue;
		if(find(expiring.begin(),expiring.end(),who) == expiring.end())expiring.push_back(who);
	}
	if(expiring.empty())return;
	for(char_bat *who : expiring)who->inskill = 0;
	const size_t mark = activeVanishCasters.size();
	activeVanishCasters.insert(activeVanishCasters.end(),expiring.begin(),expiring.end());
	for(char_bat *who : expiring)runSkillVanish(*who,manual);
	activeVanishCasters.resize(mark);
	for(char_bat *who : expiring)clearSkillState(*who);
}

void Fight::skill_done(char_bat &self,bool manual/*=false*/){
	// Immediately end self's active skill (run vanish callback before rolling back skill-bound buffs).
	if(self.inskill <= 0)return;
	skill_done(vector<char_bat*>{&self},manual);
}

void Fight::flushSkillDone(){
	// End skills of combatants defeated during a deferred AoE batch using two-phase expiration.
	if(pendingSkillDone.empty())return;
	vector<char_bat*> dying;
	dying.swap(pendingSkillDone);
	skill_done(dying,false);
}

void Fight::endTurnSide(char_bat side[],int size){
	// Process end-of-turn SP gain, HP regen, supply reload, and endTurnSide independent buff expiration (vanishPriority=false).
	// side/size: combatant array and active entry count for the side finishing its turn.
	for(int i = 0;i < size;i++){
		char_bat &self = side[i];
		if(!self.alive)continue;
		if(self.sp < self.sk.needsp && (!self.inskill || self.sk.hindertick))self.sp++;
		if(self.hprecovery > 0)self.hp = min(cal_maxhp(self),self.hp + self.hprecovery);
		if(self.insupply)self.bullets += 3;
	}
	clearSkillStat_Timeonly(side,size,false);
}

void Fight::tickSide(char_bat side[],int size){
	// Settle start-of-turn Wither damage, then expire skills and buffs in order:
	// effectvanish -> skill-bound buff rollback -> pre-existing tickSide independent buffs/Wither.
	// side/size: combatant array and active entry count for the side starting its turn.
	for(int i = 0;i < size;i++){
		char_bat &self = side[i];
		if(self.alive && self.wither > 0){
			const int fragileMul = max(0,100 + self.fragile);
			const int protMul = max(15,100 - self.protection);
			const int dmg = max(1,static_cast<int>(self.wither * fragileMul * protMul / 10000.0));
			self.hp = max(1,self.hp - dmg);
		}
	}
	vector<char_bat*> expiring;
	for(int i = 0;i < size;i++){
		if(!side[i].alive)continue;
		if(side[i].inskill == 1)expiring.push_back(&side[i]);
		else if(side[i].inskill > 1)side[i].inskill--;
	}
	size_t origCount = independentStatList.size();
	size_t *prevLimit = activeTickIndepCount;
	activeTickIndepCount = &origCount;
	skill_done(expiring,false);
	activeTickIndepCount = prevLimit;
	clearSkillStat_Timeonly(side,size,true,origCount);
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
				who.hp = cal_maxhp(who);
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
			for(const auto &cb : who.deathEffect){
				if(cb)cb(*this,who);
			}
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
	// Finish a batch cast: format and display the merged summary + revives, then flush deferred buff rollbacks.
	const string msg = batchLog.format();
	batchLog = BatchLog{};
	deferSkillDone = false;
	if(!msg.empty()){
		clearScreen();
		printfightUI();
		frameprintf("%s",wrapLogText(colorizeBattleLog(msg)).c_str());
		waitforreturn("\n\nPress [c] or [Enter] to continue");
	}
	flushRevives();
	flushSkillDone();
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

int Fight::defeatedOpponentsOf(const char_bat &caster) const{
	// Return how many non-empty opponent formation slots are currently defeated.
	const bool isAlly = (&caster >= chara && &caster < chara + alsum);
	const char_bat *targets = isAlly ? frisk : chara;
	const int size = isAlly ? ensum : alsum;
	int count = 0;
	for(int i = 0;i < size;i++){
		if(!targets[i].name.empty() && !targets[i].alive)count++;
	}
	return count;
}

vector<char_bat*> Fight::aoeOpponentsOf(const char_bat &caster){
	// Return all living opponents targetable by ordinary AoE (respects Hide unless caster has anti_hide > 0).
	const bool isAlly = (&caster >= chara && &caster < chara + alsum);
	char_bat *targets = isAlly ? frisk : chara;
	const int size = isAlly ? ensum : alsum;
	vector<char_bat*> out;
	for(int j = 0;j < size;j++){
		if(canTargetEnemy(caster,targets[j]))out.push_back(&targets[j]);
	}
	return out;
}

vector<char_bat*> Fight::allLivingOpponentsOf(const char_bat &caster){
	// Return all living opponents regardless of Hide (for unconditional all-enemy field effects).
	const bool isAlly = (&caster >= chara && &caster < chara + alsum);
	char_bat *targets = isAlly ? frisk : chara;
	const int size = isAlly ? ensum : alsum;
	vector<char_bat*> out;
	for(int j = 0;j < size;j++){
		if(targets[j].alive)out.push_back(&targets[j]);
	}
	return out;
}

vector<char_bat*> Fight::allLivingAlliesOf(const char_bat &caster){
	// Return all living allies on caster's side.
	const bool isAlly = (&caster >= chara && &caster < chara + alsum);
	char_bat *targets = isAlly ? chara : frisk;
	const int size = isAlly ? alsum : ensum;
	vector<char_bat*> out;
	for(int j = 0;j < size;j++){
		if(targets[j].alive)out.push_back(&targets[j]);
	}
	return out;
}

vector<char_bat*> Fight::collectAutoTargets(char_bat &caster,SkillTarget targetMode){
	// Resolve automatic skillComponent recipients (Self, LowestHpAlly, AllAllies, AoE, or AllEnemiesIgnoreHide).
	if(targetMode == SkillSelf)return {&caster};
	if(targetMode == SkillLowestHpAlly){
		vector<char_bat*> allies = allLivingAlliesOf(caster);
		if(allies.empty())return {};
		char_bat *best = allies[0];
		for(size_t k = 1;k < allies.size();k++){
			if(1LL * allies[k]->hp * cal_maxhp(*best) < 1LL * best->hp * cal_maxhp(*allies[k]))best = allies[k];
		}
		return {best};
	}
	if(targetMode == SkillAllAllies)return allLivingAlliesOf(caster);
	if(targetMode == SkillAllEnemiesIgnoreHide)return allLivingOpponentsOf(caster);
	return aoeOpponentsOf(caster);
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

bool Fight::hasInjuredAllyOf(const char_bat &caster) const{
	// Return true if any living combatant on caster's side is below effective max HP.
	const bool isAlly = (&caster >= chara && &caster < chara + alsum);
	const char_bat *side = isAlly ? chara : frisk;
	const int size = isAlly ? alsum : ensum;
	for(int k = 0;k < size;k++){
		if(side[k].alive && side[k].hp < cal_maxhp(side[k]))return true;
	}
	return false;
}

vector<int> Fight::closestEmptyEnemySlots(const char_bat &caster,int maxCount) const{
	// Return up to maxCount empty or defeated enemy slot indices in 0..4, closest to caster first (leftmost on tie).
	vector<int> slots;
	if(maxCount <= 0)return slots;
	const int casterSlot = (&caster >= frisk && &caster < frisk + 5) ? static_cast<int>(&caster - frisk) : 0;
	for(int k = 0;k < 5;k++){
		if(k >= ensum || !frisk[k].alive)slots.push_back(k);
	}
	sort(slots.begin(),slots.end(),[casterSlot](int a,int b){
		const int da = abs(a - casterSlot),db = abs(b - casterSlot);
		return da != db ? da < db : a < b;
	});
	if(static_cast<int>(slots.size()) > maxCount)slots.resize(maxCount);
	return slots;
}

int Fight::lowestHpRatioOtherEnemySlot(const char_bat &caster) const{
	// Return the living enemy slot index (excluding caster) with the lowest HP/MaxHP ratio (leftmost on tie), or -1.
	int best = -1;
	for(int k = 0;k < ensum;k++){
		if(!frisk[k].alive || &frisk[k] == &caster)continue;
		if(best == -1 || 1LL * frisk[k].hp * cal_maxhp(frisk[best]) < 1LL * frisk[best].hp * cal_maxhp(frisk[k])){
			best = k;
		}
	}
	return best;
}

char_bat &Fight::summonEnemyAt(int slot,const char_bat &tmpl){
	// Place a fresh enemy copy from tmpl into frisk[slot] (0..4), cleaning any prior occupant's state without defeat triggers.
	assert(slot >= 0 && slot < 5);
	while(ensum <= slot){
		frisk[ensum] = char_bat{};
		ensum++;
	}
	char_bat &dest = frisk[slot];
	clearTargetStat(dest);
	clearSkillState(dest);
	pendingSkillDone.erase(remove(pendingSkillDone.begin(),pendingSkillDone.end(),&dest),pendingSkillDone.end());
	for(IndependentStat &entry : independentStatList){
		if(entry.caster == &dest)entry.caster = nullptr;
	}
	dest = tmpl;
	dest.birth_round = max(1,round);
	dest.alive = true;
	enleft = count_if(frisk,frisk + ensum,[](const char_bat &u){return u.alive;});
	return dest;
}

void Fight::wipeEnemySide(){
	// Immediately defeat all remaining living enemies without triggering revives, death effects, or kill counters.
	for(int k = 0;k < ensum;k++){
		if(!frisk[k].alive)continue;
		clearTargetStat(frisk[k]);
		clearSkillState(frisk[k]);
		pendingSkillDone.erase(remove(pendingSkillDone.begin(),pendingSkillDone.end(),&frisk[k]),pendingSkillDone.end());
		frisk[k].revive = 0;
		frisk[k].hp = 0;
		frisk[k].alive = false;
	}
	enleft = 0;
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
	return !who.sk.effects.empty() && who.sk.needsp >= 0 && who.sp >= who.sk.needsp && !who.inskill;
}

static bool isAutoTargetMode(SkillTarget t){
	return t == SkillSelf || t == SkillLowestHpAlly || t == SkillAllAllies
		|| t == SkillAllEnemies || t == SkillAllEnemiesIgnoreHide;
}

static bool isOpponentTargetMode(SkillTarget t){
	return t == SkillEnemy || t == SkillAllEnemies || t == SkillAllEnemiesIgnoreHide;
}

void Fight::startSkill(char_bat &self){
	// Consume SP and enter skill duration/action state for a new skill cast.
	self.sp = 0;
	self.inskill = self.sk.last;
	self.acted = self.sk.consumeact;
}

void Fight::applyComponent(const skillComponent &comp,char_bat &self,char_bat &targ){
	// Execute one skillComponent callback on targ and sync alive/revive state.
	if(comp.effect)comp.effect(*this,self,targ);
	syncalive();
	if(!batchLog.active)flushRevives();
}

void Fight::runSkillComponents(char_bat &exct,const vector<skillComponent> &comps,bool isCast){
	// Execute an ordered list of skillComponents for either player or enemy (initial cast or expiration/manual stop).
	if(comps.empty())return;
	const bool isPlayerSide = (&exct >= chara && &exct < chara + alsum);
	bool hasAllComp = false,hasManualEnemyAmmo = false;
	bool hasAnyOpponent = false,hasRunnableOpponent = false,hasEmptyAoe = false,hasAnyRunnable = false;
	for(const skillComponent &c : comps){
		if(c.target == SkillAllAllies || c.target == SkillAllEnemies || c.target == SkillAllEnemiesIgnoreHide)hasAllComp = true;
		if(!isPlayerSide && c.targ > 1 && !isAutoTargetMode(c.target))hasAllComp = true;
		if(isCast && exct.sk.ammoCost > 0 && c.target == SkillEnemy)hasManualEnemyAmmo = true;
		size_t cnt = 0;
		if(c.target == SkillSelf)cnt = 1;
		else if(c.target == SkillOtherAlly){
			for(char_bat *a : allLivingAlliesOf(exct))if(a != &exct)cnt++;
		}
		else if(c.target == SkillAlly || c.target == SkillLowestHpAlly || c.target == SkillAllAllies){
			cnt = allLivingAlliesOf(exct).size();
		}
		else if(c.target == SkillAllEnemiesIgnoreHide)cnt = allLivingOpponentsOf(exct).size();
		else{
			cnt = aoeOpponentsOf(exct).size();
			if(c.target == SkillAllEnemies && cnt == 0)hasEmptyAoe = true;
		}
		if(cnt > 0)hasAnyRunnable = true;
		if(isOpponentTargetMode(c.target)){
			hasAnyOpponent = true;
			if(cnt > 0)hasRunnableOpponent = true;
		}
	}
	if(isCast){
		if(!isPlayerSide){
			if(hasAnyOpponent ? !hasRunnableOpponent : !hasAnyRunnable)return;
		}
		else if(hasEmptyAoe && !hasRunnableOpponent){
			clearScreen();
			printfightUI();
			if(!confirmmenu([&]{frameprintf("No enemies can be targeted. Cast %s anyway?\n",exct.sk.name.c_str());}))return;
		}
	}

	const string batchTitle = exct.displayName() + (isCast ? " used " + exct.sk.name : "'s " + exct.sk.name + " ended");
	bool started = !isCast;
	auto ensureStarted = [&]{
		if(!started){
			started = true;
			startSkill(exct);
			if(exct.sk.ammoCost > 0 && !hasManualEnemyAmmo)exct.bullets -= exct.sk.actualAmmo();
		}
		if(hasAllComp && !batchLog.active)beginBatch(batchTitle);
	};

	for(const skillComponent &comp : comps){
		if(endgame())break;
		if(isCast && started && !exct.alive)break;
		if(isAutoTargetMode(comp.target)){
			vector<char_bat*> picked = collectAutoTargets(exct,comp.target);
			ensureStarted();
			if(comp.target == SkillAllEnemies && picked.empty() && batchLog.active)batchLog.noTargets = true;
			for(char_bat *targ : picked){
				if(endgame() || (isCast && !exct.alive))break;
				if(comp.target != SkillSelf && !targ->alive)continue;
				applyComponent(comp,exct,*targ);
			}
			continue;
		}

		const bool ally = (comp.target != SkillEnemy);
		if(!isPlayerSide){
			char_bat *targets = ally ? frisk : chara;
			const int sideSize = ally ? ensum : alsum;
			const bool useMockery = !ally && comp.affectedbymock;
			const bool checkHidden = !ally;
			auto validOrder = [&]{
				vector<int> raw = exct.shuffledTargets(targets,sideSize,useMockery,checkHidden);
				if(comp.target == SkillOtherAlly){
					raw.erase(remove_if(raw.begin(),raw.end(),[&](int idx){return &targets[idx] == &exct;}),raw.end());
				}
				return raw;
			};
			vector<int> order = validOrder();
			if(order.empty())continue;
			ensureStarted();
			const int size = static_cast<int>(order.size());
			const int limit = comp.allowrepeatatk ? max(1,comp.targ) : min(max(1,comp.targ),size);
			const bool stepSplashBatch = !hasAllComp && exct.sk.splashrange > 0;
			if(stepSplashBatch && !batchLog.active)beginBatch(batchTitle);
			for(int j = 0;j < limit && (!isCast || exct.alive) && !endgame();j++){
				int pick = -1;
				if(comp.allowrepeatatk){
					vector<int> living = validOrder();
					if(living.empty())break;
					pick = living[0];
				}
				else{
					if(j >= size || !targets[order[j]].alive)continue;
					if(checkHidden && targets[order[j]].hidden > 0 && exct.anti_hide <= 0)continue;
					pick = order[j];
				}
				if(isCast && hasManualEnemyAmmo && !ally){
					if(exct.bullets < exct.sk.actualAmmo())break;
					exct.bullets -= exct.sk.actualAmmo();
				}
				applyComponent(comp,exct,targets[pick]);
			}
			if(stepSplashBatch && batchLog.active)endBatch();
			continue;
		}

		// Player interactive target picker (SkillEnemy / SkillAlly / SkillOtherAlly)
		if(!exct.alive)continue;
		char_bat *targets = ally ? chara : frisk;
		const int size = ally ? alsum : ensum;
		auto canPick = [&](const char_bat &cand){
			if(!ally)return canTargetEnemy(exct,cand);
			return cand.alive && (comp.target != SkillOtherAlly || &cand != &exct);
		};
		int availCount = 0;
		for(int j = 0;j < size;j++)if(canPick(targets[j]))availCount++;
		if(batchLog.active && !batchLog.format().empty())endBatch();
		if(availCount == 0 && (comp.target == SkillOtherAlly || started || hasEmptyAoe)){
			ensureStarted();
			clearScreen();
			printfightUI();
			const char *whoLabel = comp.target == SkillOtherAlly ? "other ally" : (ally ? "ally" : "enemy");
			frameprintf("No valid %s can be selected for this step; skipping.",whoLabel);
			waitforreturn("\n\nPress [c] or [Enter] to continue");
			continue;
		}

		const bool wasStarted = started;
		const int limit = comp.allowrepeatatk ? max(1,comp.targ) : min(max(1,comp.targ),max(1,availCount));
		int atked = 0;
		bool att[5]{};
		menu pmenu;
		pmenu.allowCancel = [&]{
			if(!wasStarted || availCount == 0 || atked > 0)return true;
			clearScreen();
			printfightUI();
			return confirmmenu([]{frameprintf("Skip selecting targets for this step?\n");});
		};
		pmenu.pre = [&]{
			printfightUI();
			pmenu.footer = (wasStarted && availCount > 0 && atked == 0)
				? "Press [c] to skip this step"
				: "Press [c] to return";
			const char *prompt = comp.target == SkillOtherAlly ? "Choose another ally" : (ally ? "Choose an ally" : "Choose an enemy");
			if(limit > 1)frameprintf("%s to use the skill on (%d/%d):",prompt,atked + 1,limit);
			else frameprintf("%s to use the skill on:",prompt);
			pmenu.opts.clear();
			for(int j = 0;j < size;j++){
				char_bat &targ = targets[j];
				const bool selfBlocked = (comp.target == SkillOtherAlly && &targ == &exct);
				const bool hideBlocked = !ally && targ.alive && targ.hidden > 0 && exct.anti_hide <= 0;
				string name = targ.displayName();
				if(!targ.alive)name += string("   ") + CLR_RED + "Defeated" + CLR_RESET;
				else if(selfBlocked)name += "   Self";
				else if(hideBlocked)name += string("   ") + CLR_BGREEN + "Hide" + CLR_RESET;
				else if(!comp.allowrepeatatk && att[j])name += "   Selected";
				else if(ally && targ.stun)name += string("   ") + CLR_RED + "Stunned" + CLR_RESET + " " + formatTurns(statusRemainingTurns(targ,&char_bat::stun));
				vector<pair<funcbool,string>> req = nullreq;
				if(!ally && comp.affectedbymock){
					req.push_back({[&,j]{
						return targets[j].mockery >= maxTargetableMockery(exct,targets,size,att,!comp.allowrepeatatk);
					},"You have to attack an enemy with higher mockery level."});
				}
				pmenu.add(name,[&,j]{
					ensureStarted();
					if(isCast && hasManualEnemyAmmo && !ally)exct.bullets -= exct.sk.actualAmmo();
					att[j] = true;
					atked++;
					const bool stepSplashBatch = !hasAllComp && !ally && exct.sk.splashrange > 0;
					if(stepSplashBatch && !batchLog.active)beginBatch(batchTitle);
					applyComponent(comp,exct,targets[j]);
					if(stepSplashBatch && batchLog.active)endBatch();
				},req,[&,j,selfBlocked,hideBlocked]{
					return !targets[j].alive || selfBlocked || hideBlocked || (!comp.allowrepeatatk && att[j]);
				});
			}
		};
		showmenu(pmenu,[&]{
			if(endgame() || !exct.alive || atked >= limit)return true;
			if(isCast && hasManualEnemyAmmo && !ally && exct.bullets < exct.sk.actualAmmo())return true;
			if(atked > 0){
				bool anyLeft = false;
				for(int j = 0;j < size;j++){
					if(canPick(targets[j]) && (comp.allowrepeatatk || !att[j])){
						anyLeft = true;break;
					}
				}
				if(!anyLeft)return true;
			}
			return false;
		});
		if(!started)return; // Cancelled before picking any target on the first component.
	}
	if(batchLog.active)endBatch();
}

void Fight::skillmenu(int i){
	// Cast player ally chara[i]'s skill via the unified multi-component executor.
	runSkillComponents(chara[i],chara[i].sk.effects,true);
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
	// Perform an AoE normal attack (or AoE heal when mode == 4) for ally chara[i] with merged logging.
	// i: index in chara of the acting ally.
	const bool healMode = (chara[i].mode == 4);
	vector<char_bat*> picked = healMode ? allLivingAlliesOf(chara[i]) : aoeOpponentsOf(chara[i]);
	if(!healMode && picked.empty()){
		clearScreen();
		printfightUI();
		if(!confirmmenu([]{frameprintf("No enemies can be targeted. Attack anyway (still consumes action)?\n");}))return;
		chara[i].acted = true;
		beginBatch(chara[i].displayName() + " attacked all enemies");
		batchLog.noTargets = true;
		endBatch();
		return;
	}
	beginBatch(chara[i].displayName() + (healMode ? " healed all allies" : " attacked all enemies"));
	for(char_bat *targ : picked){
		if(endgame())break;
		if(targ->alive && !playerAttack(chara[i],*targ))break;
	}
	endBatch();
}

void Fight::atkmenu(int i){
	// Open target selection for ally chara[i]'s normal attack (or ally healing when mode == 4).
	// i: index in chara of the acting ally.
	char_bat &exct = chara[i];
	const bool healMode = (exct.mode == 4);
	char_bat *targets = healMode ? chara : frisk;
	const int size = healMode ? alsum : ensum;
	auto canPick = [&](const char_bat &cand){
		return healMode ? cand.alive : canTargetEnemy(exct,cand);
	};
	menu pmenu;
	int atked = 0;
	int availCount = 0;
	for(int j = 0;j < size;j++)if(canPick(targets[j]))availCount++;
	const int limit = exct.allowrepeatatk ? max(1,exct.targ) : min(max(1,exct.targ),max(1,availCount));
	bool att[5]{};
	pmenu.pre = [&]{
		printfightUI();
		const char *prompt = healMode ? "Choose an ally to heal" : "Choose an enemy to attack";
		if(limit > 1)frameprintf("%s (%d/%d):",prompt,atked + 1,limit);
		else frameprintf("%s:",prompt);
		pmenu.opts.clear();
		for(int j = 0;j < size;j++){
			const bool hideBlocked = !healMode && targets[j].alive && targets[j].hidden > 0 && exct.anti_hide <= 0;
			string name = targets[j].displayName();
			if(!targets[j].alive)name += string("   ") + CLR_RED + "Defeated" + CLR_RESET;
			else if(hideBlocked)name += string("   ") + CLR_BGREEN + "Hide" + CLR_RESET;
			else if(!exct.allowrepeatatk && att[j])name += "   Selected";
			else if(healMode && targets[j].stun)name += string("   ") + CLR_RED + "Stunned" + CLR_RESET + " " + formatTurns(statusRemainingTurns(targets[j],&char_bat::stun));
			vector<pair<funcbool,string>> req = nullreq;
			if(!healMode){
				req.push_back({[&,j]{
					return targets[j].mockery >= maxTargetableMockery(exct,targets,size,att,!exct.allowrepeatatk);
				},"You have to attack an enemy with higher mockery level."});
			}
			pmenu.add(name,[&,j]{
				if(!playerAttack(exct,targets[j]))return;
				atked++;
				att[j] = true;
			},req,[&,j,hideBlocked]{return !targets[j].alive || hideBlocked || (!exct.allowrepeatatk && att[j]);});
		}
	};
	showmenu(pmenu,[&]{
		if(endgame() || !exct.alive || atked >= limit || (atked > 0 && exct.wea.usebullets && exct.bullets < exct.combo))return true;
		if(atked > 0){
			bool anyLeft = false;
			for(int j = 0;j < size;j++){
				if(canPick(targets[j]) && (exct.allowrepeatatk || !att[j])){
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
		if(chara[i].inskill)frameprintf("   %sSkill Continuing%s   %s",CLR_BGREEN,CLR_RESET,formatTurns(chara[i].inskill).c_str());
		if(chara[i].silent)frameprintf("   %sSilenced%s   %s",CLR_RED,CLR_RESET,formatTurns(statusRemainingTurns(chara[i],&char_bat::silent)).c_str());
		bool ready = skillready(chara[i]);
		if(ready && !chara[i].silent)frameprintf("'s skill \"%s\" is ready:",chara[i].sk.name.c_str());
		pmenu.opts.clear();
		string skilname = "Use the skill";
		funcbool disabled = [&]{return chara[i].silent != 0;};
		if(ready && chara[i].silent)skilname += string("   ") + CLR_RED + "Silenced" + CLR_RESET;
		pmenu.add(chara[i].mode == 4 ? "Normal Attack (Heal)" : "Normal Attack",[&]{
			if(chara[i].hitAll)attackAll(i);
			else atkmenu(i);
		},{make_pair([&]{return !chara[i].insupply;},"Supplying...")});
		if(ready)pmenu.add(skilname,[&]{skillmenu(i);},{
			make_pair([&]{return !chara[i].insupply;},"Supplying..."),
			make_pair([&]{return chara[i].bullets + chara[i].sk.begin_upbullets >= chara[i].sk.actualAmmo();},"Not enough bullets!")
		},disabled);
		if(chara[i].inskill > 0 && !chara[i].sk.hindertick){
			pmenu.add("Stop the skill",[&]{skill_done(chara[i],true);});
		}
		if(chara[i].wea.usebullets)pmenu.add(chara[i].insupply ? "End Supply Mode" : "Enter Supply Mode",[&]{changesupply(i);});
		pmenu.add("See skill info",[&]{
			clearScreen();
			frameprintf("%s\n\n",chara[i].displayName().c_str());
			if(chara[i].sk.needsp != -1 || !chara[i].sk.descrip.empty())printSkillHeader(chara[i].sk);
			else frameprintf("No skill equipped.\n");
			waitforreturn();
		});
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
				if(chara[i].stun)name += string("   ") + CLR_RED + "Stunned" + CLR_RESET;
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
	if(endgame())return false;
	clearScreen();
	printfightUI();
	if(autoskip)frameprintf("All available operations done,\nswitching to your enemy to take action.");
	else frameprintf("Switching to your enemy to take action.");
	waitforreturn("\n\nPress [c] or [Enter] to continue");
	return true;
}

bool Fight::shouldEnemyCastSkill(const char_bat &exct) const{
	// Skip enemy skill cast if custom canCast fails or if a pure-healing skill (mode == 4) has no injured recipient.
	if(exct.sk.canCast && !exct.sk.canCast(const_cast<Fight&>(*this),exct))return false;
	if(exct.sk.mode != 4)return true;
	for(const skillComponent &c : exct.sk.effects){
		if(c.target == SkillSelf){
			if(exct.hp < cal_maxhp(exct))return true;
		}
		else if(c.target == SkillOtherAlly){
			for(int k = 0;k < ensum;k++){
				if(frisk[k].alive && &frisk[k] != &exct && frisk[k].hp < cal_maxhp(frisk[k]))return true;
			}
		}
		else if(hasInjuredAllyOf(exct))return true;
	}
	return false;
}

void Fight::enemyRound(){
	// Run every living enemy's skill/attack turn, then process enemy end-of-turn and player turn-start ticks.
	for(int i = 0;i < ensum && !endgame();i++){
		char_bat &exct = frisk[i];
		if(exct.stun || !exct.alive)continue;
		if(skillready(exct) && !exct.silent && exct.bullets + exct.sk.begin_upbullets >= exct.sk.actualAmmo()
			&& shouldEnemyCastSkill(exct)){
			runSkillComponents(exct,exct.sk.effects,true);
			if(exct.acted || exct.stun || !exct.alive || endgame())continue;
		}
		if(exct.mode == 4){
			auto pickHealSlot = [&](const bool *exclude){
				int best = -1;
				for(int k = 0;k < ensum;k++){
					if(!frisk[k].alive || (exclude && exclude[k]) || frisk[k].hp >= cal_maxhp(frisk[k]))continue;
					if(best == -1 || 1LL * frisk[k].hp * cal_maxhp(frisk[best]) < 1LL * frisk[best].hp * cal_maxhp(frisk[k])){
						best = k;
					}
				}
				return best;
			};
			if(pickHealSlot(nullptr) == -1)continue;
			if(exct.hitAll){
				beginBatch(exct.displayName() + " healed all allies");
				for(int k = 0;k < ensum && exct.alive && !endgame();k++){
					if(frisk[k].alive)normalAttack(exct,frisk[k]);
				}
				endBatch();
				continue;
			}
			const int limit = max(1,exct.targ);
			const bool batchHeal = limit > 1;
			if(batchHeal)beginBatch(exct.displayName() + " healed");
			bool used[5]{};
			for(int hit = 0;hit < limit && exct.alive && !endgame();hit++){
				const int pick = pickHealSlot(exct.allowrepeatatk ? nullptr : used);
				if(pick == -1)break;
				used[pick] = true;
				normalAttack(exct,frisk[pick]);
			}
			if(batchHeal)endBatch();
			continue;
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
	frameprintf("Going to the next round...");
	waitforreturn("\n\nPress [c] or [Enter] to continue");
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
	// Render one combatant's stats and active status tags (green -> cyan -> red) into the frame buffer.
	// ally: true for player side (shows bullets/supplying).
	if(who.name.empty() && !who.alive)return;
	const string shown = who.displayName();
	if(who.name.size() >= 15)frameprintf("\n%s ",shown.c_str());
	else frameprintf("\n%s%s",shown.c_str(),string(15 - who.name.size(),' ').c_str());
	if(!who.alive){
		frameprintf("%sDefeated%s\n",CLR_RED,CLR_RESET);
		return;
	}
	int hpcnt = who.hp ? W_cos(who.hp) : 1;
	frameprintfColor("HP:%d/%-6d",who.hp,cal_maxhp(who));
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
	if(who.inskill)frameprintf("%sSkill Continuing%s %s   ",CLR_BGREEN,CLR_RESET,formatTurns(who.inskill).c_str());
	if(ally && who.insupply)frameprintf("%sSupplying%s   ",CLR_BGREEN,CLR_RESET);
	if(who.hitAll > 0)frameprintf("%sAOE%s   ",CLR_BGREEN,CLR_RESET);
	if(who.splashrange > 0)frameprintfColor("%sSplash%s %d   ",CLR_BGREEN,CLR_RESET,who.splashrange);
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
	for(const accompanyDamage &acc : who.accompanyDamages){
		if(!acc.exct || !acc.exct->alive || (!acc.rate && !acc.C))continue;
		int pos = 0;
		if(acc.exct >= chara && acc.exct < chara + alsum)pos = static_cast<int>(acc.exct - chara) + 1;
		else if(acc.exct >= frisk && acc.exct < frisk + ensum)pos = static_cast<int>(acc.exct - frisk) + 1;
		if(pos <= 0)continue;
		const int val = static_cast<int>(max(0.0,cal_atk(*acc.exct) * acc.rate / 100.0 + acc.C));
		frameprintf("%sAddition%s (%s%d%s) %s   ",CLR_CYAN,CLR_RESET,CLR_BGREEN,pos,CLR_RESET,colorNum(val).c_str());
	}
	// Red debuffs
	if(who.stun)frameprintf("%sStunned%s %s   ",CLR_RED,CLR_RESET,formatTurns(statusRemainingTurns(who,&char_bat::stun)).c_str());
	if(who.silent)frameprintf("%sSilenced%s %s  ",CLR_RED,CLR_RESET,formatTurns(statusRemainingTurns(who,&char_bat::silent)).c_str());
	if(who.fragile > 0)frameprintfColor("%sFragile%s %d%%   ",CLR_RED,CLR_RESET,who.fragile);
	if(who.wither > 0)frameprintfColor("%sWither%s %d   ",CLR_RED,CLR_RESET,who.wither);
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
	// Compute single-hit post-mitigation damage (minimum 1, 5% floor, actual_def/actual_res pierce, multiplicative Fragile and Protection with 15% floor).
	// attack: pre-mitigation attack value; mode: 1=physical (DEF), 2=arts (RES), other=unmitigated; skPierce: instant skill pierce.
	const int fragileMul = max(0,100 + target.fragile);
	const int protMul = max(15,100 - target.protection);
	if(mode == 1)return max(1,(int)(max(attack / 20,attack - actual_def(self,target,skPierce)) * fragileMul * protMul / 10000.0));
	if(mode == 2)return max(1,(int)(max(attack / 20,attack * (100 - actual_res(self,target,skPierce)) / 100.0) * fragileMul * protMul / 10000.0));
	return static_cast<int>(attack);
}

void Fight::normalAttack(const char_bat &self,char_bat &targ){
	// Execute one normal attack (or ally healing when mode == 4), using splashMainrate/splashrate when splashrange > 0.
	if(self.mode == 4){
		const int hits = max(1,self.combo);
		const int mainHeal = max(1,static_cast<int>(actual_atk(self,self.splashrange > 0 ? self.splashMainrate : 100))) * hits;
		const vector<char_bat*> splashed = self.splashrange > 0 ? splashTargets(targ,self.splashrange) : vector<char_bat*>{};
		auto applyHeal = [&](char_bat &who,int amt){
			const int before = who.hp;
			who.hp = min(cal_maxhp(who),who.hp + amt);
			return who.hp - before;
		};
		if(!batchLog.active && splashed.empty()){
			const int healed = applyHeal(targ,mainHeal);
			logSkill(self.displayName() + " healed " + (&self == &targ ? "itself" : targ.displayName())
				+ " for " + to_string(healed) + " HP!",1500);
			return;
		}
		const bool ownBatch = !batchLog.active;
		if(ownBatch)beginBatch(self.displayName() + " healed " + (&self == &targ ? "itself" : targ.displayName()));
		noteEffect("restored " + to_string(applyHeal(targ,mainHeal)) + " HP",targ);
		const int splashHeal = max(1,static_cast<int>(actual_atk(self,self.splashrate))) * hits;
		for(char_bat *nb : splashed){
			if(!nb->alive)continue;
			noteEffect("restored " + to_string(applyHeal(*nb,splashHeal)) + " HP (Splash)",*nb);
		}
		if(ownBatch)endBatch();
		return;
	}
	const int hits = self.mode == 1 || self.mode == 2 ? self.combo : 1;
	const double mainAtk = actual_atk(self,self.splashrange > 0 ? self.splashMainrate : 100);
	const int mainDmg = damageagainst(mainAtk,self,targ,self.mode) * hits;
	const vector<char_bat*> splashed = self.splashrange > 0 ? splashTargets(targ,self.splashrange) : vector<char_bat*>{};
	auto calcAccompany = [&](const char_bat &victim){
		int extraPhys = 0,extraArts = 0;
		for(const accompanyDamage &acc : self.accompanyDamages){
			if(!acc.exct || !acc.exct->alive || (!acc.rate && !acc.C))continue;
			const double accAtk = max(0.0,cal_atk(*acc.exct) * acc.rate / 100.0 + acc.C);
			const int accHits = acc.maxCombo > 0 ? min(hits,acc.maxCombo) : hits;
			const int bonus = damageagainst(accAtk,*acc.exct,victim,acc.mode) * accHits;
			if(acc.mode == 2)extraArts += bonus;
			else extraPhys += bonus;
		}
		return make_pair(extraPhys,extraArts);
	};
	auto formatExtra = [](int extraPhys,int extraArts){
		string s;
		if(extraPhys > 0)s += "+" + to_string(extraPhys) + " physical";
		if(extraArts > 0){
			if(!s.empty())s += ", ";
			s += "+" + to_string(extraArts) + " arts";
		}
		return s;
	};
	const auto mainExtra = calcAccompany(targ);
	const int mainExtraTotal = mainExtra.first + mainExtra.second;
	if(!batchLog.active && splashed.empty()){
		if(mainExtraTotal == 0){
			applyDamage(self,targ,mainDmg,self.mode);
			return;
		}
		applyDamage(self,targ,mainDmg + mainExtraTotal,self.mode,false);
		const string modeStr = self.mode == 2 ? "arts" : "physical";
		logSkill(self.displayName() + " has done " + to_string(mainDmg) + " " + modeStr
			+ " (" + formatExtra(mainExtra.first,mainExtra.second) + ") damage to " + targ.displayName() + "!",1500,&targ);
		return;
	}
	const bool ownBatch = !batchLog.active;
	if(ownBatch)beginBatch(self.displayName() + " attacked " + targ.displayName());
	string kind = self.mode == 2 ? "arts" : "physical";
	if(hits > 1)kind += " (" + to_string(hits) + " hits)";
	applyDamage(self,targ,mainDmg + mainExtraTotal,self.mode,false);
	noteDamage(targ,mainDmg + mainExtraTotal,kind,formatExtra(mainExtra.first,mainExtra.second));
	const double splashAtk = actual_atk(self,self.splashrate);
	for(char_bat *nb : splashed){
		if(!nb->alive)continue;
		const int sdmg = damageagainst(splashAtk,self,*nb,self.mode) * hits;
		const auto sExtra = calcAccompany(*nb);
		const int sExtraTotal = sExtra.first + sExtra.second;
		const string sExtraStr = formatExtra(sExtra.first,sExtra.second);
		applyDamage(self,*nb,sdmg + sExtraTotal,self.mode,false);
		noteDamage(*nb,sdmg + sExtraTotal,kind,sExtraStr.empty() ? "Splash" : "Splash, " + sExtraStr);
	}
	if(ownBatch)endBatch();
}

int Fight::dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits/*=1*/,bool refresh/*=true*/,int pierce/*=0*/,bool useAtkRate/*=true*/){
	// Deal atkRate% attack damage of the given mode for hits strikes (multiplied after per-hit mitigation).
	// mode: 1=physical/2=arts; atkRate: percentage of ATK; hits: strike count; refresh: false when caller logs damage itself; pierce: instant skill pierce; useAtkRate: false uses panel cal_atk only.
	const double attack = useAtkRate ? actual_atk(self,atkRate) : cal_atk(self) * atkRate / 100.0;
	return applyDamage(self,targ,damageagainst(attack,self,targ,mode,pierce) * hits,mode,refresh);
}

int Fight::dealRawDamage(const char_bat &self,char_bat &targ,int mode,double rawAttack,int hits/*=1*/,bool refresh/*=true*/,int pierce/*=0*/){
	// Deal damage from an explicit pre-mitigation rawAttack value (mitigated by target DEF/RES, self/skill pierce, Fragile, and Protection).
	if(rawAttack <= 0.0)return 0;
	return applyDamage(self,targ,damageagainst(rawAttack,self,targ,mode,pierce) * hits,mode,refresh);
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
	activeVanishCasters.clear();
	activeTickIndepCount = nullptr;
	pendingRevives.clear();
	pendingSkillDone.clear();
	batchLog = BatchLog{};
	deferSkillDone = false;
	round = 0;
	retreated = false;
	alsum = 0;
	for(const character *who : playerteam.ch){
		if(who && who != &Nullchar)chara[alsum++] = charcpy(*who);
	}
	alleft = alsum,ensum = enleft = y,fightname = fightn,done = z;
	for(int i = 0;i < 5;i++)frisk[i] = i < y ? en[i] : char_bat{};
	for(int i = 0;i < y;i++)frisk[i].birth_round = 1;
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
	char1.upmaxhp_c = 0;
	char1.upmaxhp_rate = 0;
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
	char1.birth_round = 1;
	if(char2.sk->needsp == -1)char1.inskill = char2.sk->last;
	else char1.inskill = 0;
	return char1;
}
