#pragma once

#include"setups.h"

struct team{
	character *ch[5]{};
	std::string teamname;
};

extern team playerteam;

char_bat charcpy(const character &char2);

struct Fight{
	private:
	int alsum,ensum;int alleft,enleft;int round = 0;int castIndex = 0;bool retreated = false;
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
	std::vector<std::string> pendingRevives;
	bool endgame();
	void startSkill(char_bat &self);
	void updatealive(char_bat side[],int size);
	void flushRevives();
	std::vector<char_bat*> clearSkillState(char_bat &self);
	void skill_done(char_bat &self);
	void endTurnSide(char_bat side[],int size);
	void tickSide(char_bat side[],int size);
	void skillmenu(int i);
	void atkmenu(int i);
	void attackAll(int i);
	bool playerAttack(char_bat &self,char_bat &targ);
	void changesupply(int i);
	void opt_menu(int i);
	bool fightmain();
	void printfightUI();
	void normalAttack(const char_bat &self,char_bat &targ);
	void syncalive();
	int applyDamage(const char_bat &self,char_bat &targ,int damage,int mode,bool refresh = true);
	void applySkill(char_bat &self,char_bat &targ);
	void settlement();
	public:
	int currentRound() const { return round; }
	bool isFirstTarget() const { return castIndex == 0; }
	void healAlliesOf(const char_bat &caster,int amount);
	int dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits = 1,bool refresh = true);
	// Refresh the battle UI and display a skill action log for ms milliseconds.
	void logSkill(const std::string &msg,int ms = 1500,const char_bat *targ = nullptr);
	// Undo timed stat changes on expiration. Set once for a change shared by all targets of a cast.
	void addSkillStat(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once = false);
	// Apply independent countdown statuses (stun/silent) using max duration without expiration rollback.
	void addSkillStatus(char_bat &targ,int char_bat::*field,int turns);
	void fight(int y,char_bat en[],std::string fightn,settle z);
};
