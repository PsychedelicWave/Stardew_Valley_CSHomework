#pragma once

#include <initializer_list>
#include"setups.h"

struct team{
	character *ch[5]{};
	std::string teamname;
};

extern team playerteam;

char_bat charcpy(const character &char2);
double cal_atk(const char_bat &subj);
double cal_def(const char_bat &subj);
int cal_maxhp(const char_bat &subj);

struct Fight{
	private:
	int alsum,ensum;int alleft,enleft;int alliesDefeated = 0,enemiesDefeated = 0;int round = 0;bool retreated = false;
	char_bat chara[5],frisk[5];std::string fightname;settle done{0,0,0,0};
	struct StatField{
		enum Kind{ Scalar, Multi, Accompany } kind = Scalar;
		union{
			int char_bat::*scalar;
			std::vector<int> char_bat::*multi;
		};
		accompanyDamage accompany{};
		StatField() : kind(Scalar),scalar(nullptr){}
		StatField(int char_bat::*f) : kind(Scalar),scalar(f){}
		StatField(std::vector<int> char_bat::*f) : kind(Multi),multi(f){}
		StatField(const accompanyDamage &a) : kind(Accompany),scalar(nullptr),accompany(a){}
	};
	struct IndependentStat{
		char_bat *caster,*target;
		StatField field;
		int amount;
		int roundLimit;
		bool vanishPriority; // true: tick in tickSide, false: tick in endTurnSide.
		bool delayTick; // true: skip one roundLimit decrement and flip to false.
	};
	struct SkillStat{
		char_bat *caster,*target;
		StatField field;
		int amount;
	};
	struct BatchLog{
		bool active = false;
		std::string title;
		int selfHeal = 0;
		bool hasSelfHeal = false;
		bool noTargets = false;
		std::vector<std::string> selfNotes;
		std::string dmgKind;
		std::vector<std::string> damages;
		std::vector<std::pair<std::string,std::vector<std::string>>> effects;
		std::string format() const;
	};
	std::vector<IndependentStat> independentStatList;
	std::vector<SkillStat> skillStatList;
	std::vector<char_bat*> activeVanishCasters;
	size_t *activeTickIndepCount = nullptr;
	std::vector<std::string> pendingRevives;
	BatchLog batchLog;
	bool deferSkillDone = false;
	std::vector<char_bat*> pendingSkillDone;
	bool endgame();
	void startSkill(char_bat &self);
	void updatealive(char_bat side[],int size);
	void flushRevives();
	void flushSkillDone();
	static void rollbackStat(char_bat &targ,const StatField &field,int amount);
	void clearSkillStat_Timeonly(char_bat side[],int size,bool isTickSide,size_t limit = static_cast<size_t>(-1));
	void clearSkillStat_Skillonly(char_bat &self);
	void clearTargetStat(char_bat &targ);
	int statusRemainingTurns(const char_bat &who,int char_bat::*field) const;
	void clearSkillState(char_bat &self);
	void runSkillVanish(char_bat &self,bool manual);
	std::vector<char_bat*> collectAutoTargets(char_bat &caster,SkillTarget targetMode);
	void applyComponent(const skillComponent &comp,char_bat &self,char_bat &targ);
	void runSkillComponents(char_bat &exct,const std::vector<skillComponent> &comps,bool isCast);
	void skill_done(const std::vector<char_bat*> &casters,bool manual = false);
	void skill_done(char_bat &self,bool manual = false);
	void endTurnSide(char_bat side[],int size);
	void tickSide(char_bat side[],int size);
	void skillmenu(int i);
	void atkmenu(int i);
	void attackAll(int i);
	bool playerAttack(char_bat &self,char_bat &targ);
	void changesupply(int i);
	void opt_menu(int i);
	bool shouldEnemyCastSkill(const char_bat &exct) const;
	bool allyRound();
	void enemyRound();
	bool fightmain();
	void printCombatant(const char_bat &who,bool ally) const;
	void printfightUI();
	void normalAttack(const char_bat &self,char_bat &targ);
	void syncalive();
	int applyDamage(const char_bat &self,char_bat &targ,int damage,int mode,bool refresh = true);
	void settlement();
	public:
	int currentRound() const { return round; } // Return the 1-based current battle round.
	int defeatedOpponentsOf(const char_bat &caster) const; // Return permanently defeated opponent count in this wave.
	std::vector<char_bat*> aoeOpponentsOf(const char_bat &caster); // Living opponents targetable by ordinary AoE (respects Hide unless anti_hide > 0).
	std::vector<char_bat*> allLivingOpponentsOf(const char_bat &caster); // All living opponents ignoring Hide (unconditional all-enemy effect).
	std::vector<char_bat*> allLivingAlliesOf(const char_bat &caster); // All living allies on caster's side.
	std::vector<char_bat*> activeBuffCastersTo(const char_bat &targ,std::initializer_list<int char_bat::*> fields) const; // Living teammates currently providing any positive buff in fields onto targ.
	std::vector<char_bat*> activeSkillTargetsOf(const char_bat &caster,int char_bat::*field,bool excludeSelf = false) const; // Living targets currently holding an active skill-bound scalar buff on field from caster.
	std::vector<char_bat*> activeAccompanyTargetsOf(const char_bat &caster) const; // Living allies currently holding an active skill-bound accompanyDamage from caster.
	std::vector<char_bat*> splashTargets(const char_bat &targ,int range);
	bool hasInjuredAllyOf(const char_bat &caster) const;
	std::vector<int> closestEmptyEnemySlots(const char_bat &caster,int maxCount) const;
	int lowestHpRatioOtherEnemySlot(const char_bat &caster) const;
	const char_bat &enemyAt(int slot) const { return frisk[slot]; }
	char_bat &summonEnemyAt(int slot,const char_bat &tmpl);
	void wipeEnemySide();
	int dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits = 1,bool refresh = true,int pierce = 0,bool useAtkRate = true);
	int dealRawDamage(const char_bat &self,char_bat &targ,int mode,double rawAttack,int hits = 1,bool refresh = true,int pierce = 0);
	std::pair<int,int> dealSkillDualDamage(const char_bat &self,char_bat &targ,int hits = 1);
	// Refresh the battle UI and display a skill action log for ms milliseconds.
	void logSkill(const std::string &msg,int ms = 1500,const char_bat *targ = nullptr);
	// Append a revive-callback message to be shown together with revive notices without interrupting batch logs.
	void noteRevive(const std::string &note);
	// Begin/finish and populate a merged multi-target log (deferring mid-AoE skill_done until endBatch).
	void beginBatch(const std::string &title);
	void endBatch();
	void noteSelf(const std::string &note);
	void noteSelfHeal(int amount);
	void noteDamage(const char_bat &targ,int dmg,const std::string &kind,const std::string &extra = "");
	void noteEffect(const std::string &label,const char_bat &targ);
	// Apply a time-bound independent buff/status (vanishPriority: true=tickSide, false=endTurnSide; delayTick skips one decrement).
	void addSkillStat_Timeonly(char_bat &self,char_bat &targ,int char_bat::*field,int amount,int roundLimit,bool vanishPriority = false,bool delayTick = false);
	void addSkillStat_Timeonly(char_bat &self,char_bat &targ,std::vector<int> char_bat::*field,int amount,int roundLimit,bool vanishPriority = false,bool delayTick = false);
	// Apply a skill-bound buff/status rolled back on skill_done. Set once for a change shared by all targets of a cast.
	void addSkillStat_Skillonly(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once = false);
	void addSkillStat_Skillonly(char_bat &self,char_bat &targ,std::vector<int> char_bat::*field,int amount,bool once = false);
	void addSkillStat_Skillonly(char_bat &self,char_bat &targ,const accompanyDamage &acc,bool once = false);
	// Cleanse all active buffs targeting targ on field from both lists; returns true if any entry was removed.
	bool RemoveStat(char_bat &targ,int char_bat::*field);
	void fight(int y,char_bat en[],std::string fightn,settle z);
};
