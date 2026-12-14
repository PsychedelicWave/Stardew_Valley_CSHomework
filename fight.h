#pragma once

#include"setups.h"

struct team{
	character *ch[5]{};
	std::string teamname;
};

extern team playerteam;

char_bat charcpy(const character &char2);

struct settle{
	int expextra,goldextra,exp,goldex;
	funcbool extraif;
	funcvoid extrado,onwin;
	settle(int x,int y,int z,int w,funcbool eif = []{return false;},funcvoid edo = []{})
		:expextra(w),goldextra(z),exp(y),goldex(x),extraif(std::move(eif)),
		 extrado(std::move(edo)){}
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
	void attackAll(int i);
	bool playerAttack(char_bat &self,char_bat &targ);
	void changesupply(int i);
	void opt_menu(int i);
	bool fightmain();
	void printfightUI();
	void normalAttack(const char_bat &self,char_bat &targ);
	void syncalive();
	void applyDamage(const char_bat &self,char_bat &targ,int damage,int mode);
	void applySkill(char_bat &self,char_bat &targ);
	void settlement();
	public:
	void dealDamage(const char_bat &self,char_bat &targ,int mode,int atkRate,int hits = 1);
	// Undo timed stat changes on expiration. Set once for a change shared by all targets of a cast.
	void addSkillStat(char_bat &self,char_bat &targ,int char_bat::*field,int amount,bool once = false);
	void fight(int y,char_bat en[],std::string fightn,settle z);
};
