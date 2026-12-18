#include"things.h"
#include"fight.h"
#include"gamemap.h"

#include<algorithm>
#include<cassert>
#include<cstdlib>
#include<cstring>
#include<ctime>

using namespace std;

enum TaskIndex{GoldTask,MaterialsTask,Mine1Task,Mine3Task,Mine5Task};

bool miningSuppliesAccepted(){
	// True once the player has turned in the mining supplies task (unlocks the mine and gear shops).
	return alltasks[MaterialsTask].accepted;
}

static void map_starting();
static void items_starting();
static void tasks_starting();

/* Previous weapon catalog for reference.
void Weapons_Starting(){
	initWeapon(GunId,"Normal Pistol",RifleKind,1,120,0,0);
	initWeapon(NewId,"New Type Pistol",RifleKind,2,200,0,0);
	initWeapon(SniperId,"Sniper Rifle",RifleKind,4,420,0,0);
	initWeapon(TechId,"Gun of Technology",RifleKind,5,615,0,0);
	initWeapon(ExusiaiId,"Vector from Laterano",RifleKind,6,725,0,0);
	initWeapon(OldId,"Old Wand",WandKind,1,55,0,0);
	initWeapon(GoodId,"Nice Wand",WandKind,2,185,0,0);
	initWeapon(WizardId,"Wizard's Wand",WandKind,3,325,0,14);
	initWeapon(StormId,"Wand of Storm",WandKind,5,1200,0,55);
	initWeapon(DestroyId,"Wand of Destroy",WandKind,6,2600,0,110);
	initWeapon(SwordId,"Broken Sword",SwordKind,1,55,100,10);
	initWeapon(SharpId,"Sharp Sword",SwordKind,2,185,155,21);
	initWeapon(KingId,"King's Sword",SwordKind,3,325,275,32);
	initWeapon(HeroId,"Hero's Sword",SwordKind,5,1200,460,57);
	initWeapon(HopeId,"Sword of Hope",SwordKind,6,2600,650,110);
	initWeapon(WornId,"Worn Shield",ArmorKind,1,0,140,0);
	initWeapon(PlocieId,"Police Shield",ArmorKind,2,55,350,14);
	initWeapon(MilitaryId,"Military Shield",ArmorKind,3,140,650,28);
	initWeapon(ArmorId,"Armor",ArmorKind,4,140,1200,33);
	initWeapon(FutureId,"Future Armor",ArmorKind,6,1200,1750,47);
}
*/
static void Weapons_Starting(){
	// Register all purchasable and reward weapons into weaponpin.
	initWeapon(TrainingSwordId,"Hero's Sword",SwordKind,4,21,10,0);
	initWeapon(GuardsLongswordId,"Sword of Hope",SwordKind,5,31,17,2);
	initWeapon(OathboundSwordId,"Excalibur",SwordKind,6,41,24,4);
	initWeapon(WhitewoodWandId,"Wand of Storm",WandKind,4,22,0,4);
	initWeapon(MistCrystalWandId,"Wand of Destroy",WandKind,5,32,0,8);
	initWeapon(MorningStarWandId,"The Elder Wand",WandKind,6,43,0,12);
	initWeapon(ServiceRifleId,"Sniper Rifle",RifleKind,4,26,0,0);
	initWeapon(PrecisionRifleId,"Rifle of Technology",RifleKind,5,38,0,0);
	initWeapon(HawkeyeRifleId,"Laterano Guardian",RifleKind,6,51,0,0);
	initWeapon(IronArmorId,"Police Shield",ArmorKind,4,6,19,3);
	initWeapon(RivetedPlateId,"Future Armor",ArmorKind,5,11,30,6);
	initWeapon(BulwarkPlateId,"Last Defender",ArmorKind,6,16,43,9);
}

/* Previous skill catalog for reference.
skill Charge,Bursting,OverLoad,Salvation,Invul,Indes,Impreg,Black_F,ECore,SakuB;
skill Cure,Spring,Target,Lava,Meteor,Key,MEGALO,REAN,GLAMOUR,F_S,Arcana,Penti;
static void applySkillStatus(int &counter,int rounds){
	// The target ticks its status counters before its next action.
	if(rounds > 0)counter = max(counter,rounds + 1);
}

static void applySkillBuff(Fight &battle,char_bat &self,char_bat &targ){
	const skill &sk = self.sk;
	if(sk.uphp)targ.hp = max(0,min(targ.maxhp,targ.hp + sk.uphp));
	targ.bullets += sk.begin_upbullets;
	applySkillStatus(self.stun,sk.stunself);
	battle.addSkillStat(self,targ,&char_bat::upatk_c,sk.upatk_c);
	battle.addSkillStat(self,targ,&char_bat::upatk_rate,sk.upatk_rate);
	battle.addSkillStat(self,targ,&char_bat::updef_c,sk.updef_c);
	battle.addSkillStat(self,targ,&char_bat::updef_rate,sk.updef_rate);
	battle.addSkillStat(self,targ,&char_bat::upres_c,sk.upres_c);
	battle.addSkillStat(self,targ,&char_bat::combo,sk.up_combo);
	battle.addSkillStat(self,targ,&char_bat::targ,sk.up_tar);
	battle.addSkillStat(self,targ,&char_bat::weaken,sk.selfweak);
}

static void applySkillDebuff(Fight &battle,char_bat &self,char_bat &targ){
	const skill &sk = self.sk;
	battle.addSkillStat(self,targ,&char_bat::upatk_c,sk.anti_atk_c);
	battle.addSkillStat(self,targ,&char_bat::upatk_rate,sk.anti_atk_rate);
	battle.addSkillStat(self,targ,&char_bat::updef_c,sk.anti_def_c);
	battle.addSkillStat(self,targ,&char_bat::updef_rate,sk.anti_def_rate);
	battle.addSkillStat(self,targ,&char_bat::upres_c,sk.anti_res);
	battle.addSkillStat(self,targ,&char_bat::weaken,sk.anti_weak);
	applySkillStatus(targ.stun,sk.anti_stun);
	applySkillStatus(targ.silent,sk.silentime);
}

static void applySkillBuffAndDebuff(Fight &battle,char_bat &self,char_bat &targ){
	applySkillBuff(battle,self,self);
	applySkillDebuff(battle,self,targ);
}

static void expireSkillAmmo(Fight &,char_bat &self,char_bat &){
	self.bullets = max(0,self.bullets + self.sk.done_upbullets);
}

static void dealSkillDamage(Fight &battle,char_bat &self,char_bat &targ){
	const skill &sk = self.sk;
	const int hits = sk.up_combo ? self.combo + sk.up_combo : 1;
	battle.dealDamage(self,targ,sk.mode,sk.atk_rate,hits);
}

void Skills_Starting(){
	initSkill(F_S,"Fallen Star",1,18,0,17,true);
	F_S.atk_rate = 190;
	F_S.tar = 2;
	F_S.effect = dealSkillDamage;
	F_S.descrip = "Deals 190% ATK as physical damage and hits one extra target.";

	initSkill(Black_F,"Black Mist",2,14,5,12);
	Black_F.upatk_rate = 120;
	Black_F.updef_rate = 95;
	Black_F.upres_c = 82;
	Black_F.target = SkillSelf;
	Black_F.effect = applySkillBuff;
	Black_F.descrip = "For 5 turns, raises ATK by 120%, DEF by 95%, and RES by 82.";

	initSkill(Lava,"Burn",2,7,0);
	Lava.atk_rate = 210;
	Lava.effect = dealSkillDamage;

	initSkill(Meteor,"Meteorolite",2,18,0,15);
	Meteor.atk_rate = 460;
	Meteor.tar = 127;
	Meteor.effect = dealSkillDamage;

	initSkill(Key,"Key to the Order",2,18,7,15);
	Key.upatk_rate = 190;
	Key.upres_c = 90;
	Key.anti_stun = 3;
	Key.anti_weak = 45;
	Key.up_tar = 127;
	Key.effect = applySkillBuffAndDebuff;

	initSkill(Charge,"Charge",1,5,0);
	Charge.atk_rate = 240;
	Charge.up_combo = 2;
	Charge.effect = dealSkillDamage;

	initSkill(Bursting,"Bursting Mode",1,15,3,7);
	Bursting.upatk_rate = 60;
	Bursting.up_combo = 3;
	Bursting.begin_upbullets = 20;
	Bursting.target = SkillSelf;
	Bursting.effect = applySkillBuff;
	Bursting.descrip = "Loads 20 rounds. For 3 turns, grants ATK +60% and 3 extra hits.";

	initSkill(OverLoad,"Overloading Mode",1,15,3,10);
	OverLoad.upatk_rate = 56;
	OverLoad.updef_c = -170;
	OverLoad.upres_c = -17;
	OverLoad.begin_upbullets = 1000;
	OverLoad.up_combo = 4;
	OverLoad.stunself = 1;
	OverLoad.done_upbullets = -114514;
	OverLoad.target = SkillSelf;
	OverLoad.effect = applySkillBuff;
	OverLoad.effectvanish = expireSkillAmmo;

	initSkill(Salvation,"Salvation Mode",1,16,3);
	Salvation.uphp = -130;
	Salvation.upatk_rate = 25;
	Salvation.updef_rate = 25;
	Salvation.upres_c = 30;
	Salvation.anti_stun = 1;
	Salvation.up_combo = 5;
	Salvation.begin_upbullets = 1000;
	Salvation.done_upbullets = -114514;
	Salvation.effect = applySkillBuffAndDebuff;
	Salvation.effectvanish = expireSkillAmmo;

	initSkill(Cure,"Cure",4,3,0);
	Cure.uphp = 700;
	Cure.target = SkillAlly;
	Cure.effect = applySkillBuff;

	initSkill(Spring,"Spring",4,6,2);
	Spring.uphp = 1400;
	Spring.upatk_c = 400;
	Spring.up_tar = 2;
	Spring.target = SkillAlly;
	Spring.effect = applySkillBuff;

	initSkill(Target,"Targeted Medicine",4,6,5,16);
	Target.uphp = 3900;
	Target.upatk_c = 1500;
	Target.updef_c = 900;
	Target.upres_c = 90;
	Target.target = SkillAlly;
	Target.effect = applySkillBuff;

	initSkill(Invul,"Invulnerable",0,8,5);
	Invul.updef_rate = 100;
	Invul.upres_c = 24;
	Invul.target = SkillSelf;
	Invul.effect = applySkillBuff;

	initSkill(Indes,"Indestructible",0,15,8,12);
	Indes.uphp = 170;
	Indes.upatk_rate = 80;
	Indes.updef_rate = 130;
	Indes.upres_c = 84;
	Indes.anti_weak = 90;
	Indes.anti_def_rate = -30;
	Indes.effect = applySkillBuffAndDebuff;

	initSkill(Impreg,"Impregnable",0,18,9,8);
	Impreg.uphp = 410;
	Impreg.updef_rate = 430;
	Impreg.upres_c = 40;
	Impreg.anti_atk_rate = -30;
	Impreg.anti_stun = 2;
	Impreg.selfweak = -55;
	Impreg.effect = applySkillBuffAndDebuff;

	initSkill(MEGALO,"MEGALOVANIA",0,16,0);
	// Missing-HP scaling: 85%.
	MEGALO.upatk_c = 2400;
	MEGALO.target = SkillSelf;

	initSkill(REAN,"REANIMATION",0,-1,0);
	// Revival HP: 60%.
	REAN.target = SkillSelf;

	initSkill(GLAMOUR,"MEGALOGLAMOUR",1,14,0);
	// Execute threshold: 19%. Target HP scaling: 26%.
	GLAMOUR.effect = [](Fight &,char_bat &,char_bat &targ){
		targ.maxhp = max(1,static_cast<int>(74LL * targ.maxhp / 100));
		targ.hp = min(targ.hp,targ.maxhp);
	};
}
*/
static skill knight5Skill,knight6Skill,wizard5Skill,wizard6Skill;
static skill sniper5Skill,sniper6Skill,defender5Skill,defender6Skill;
static skill knight5AltSkill,knight6AltSkill,wizard5AltSkill,wizard6AltSkill;
static skill sniper5AltSkill,sniper6AltSkill,defender5AltSkill,defender6AltSkill;
static skill wizard6ThirdSkill,defender5ThirdSkill;
static skill knight6ThirdSkill,sniper6ThirdSkill,defender6ThirdSkill;
static skill wizard5ThirdSkill,sniper5ThirdSkill,knight5ThirdSkill;
static skill sniper6FourthSkill,knight6FourthSkill,defender6FourthSkill,wizard6FourthSkill;
static skill enemy1BossSkill,enemy2BossSkill,enemy3BossSkill;
static skill enemy32Skill,enemy41Skill,enemy44Skill;
static skill enemy51Skill,enemy52Skill,enemy53Skill,enemy54Skill,enemy55Skill;
static skill enemyObs1Skill,enemyObs2Skill,enemyObs3Skill,enemyObs4Skill,enemyObs5Skill;
static skill enemyObsBoss1Skill,enemyObsBoss2Skill,enemyObsBoss3Skill,enemyObsBoss4Skill,enemyObsBoss5Skill,enemyObsBoss6Skill;
static skill enemyVerdict1Skill,enemyVerdict2Skill,enemyVerdict3Skill,enemyVerdict4Skill,enemyVerdict5Skill;
static skill enemyVerdictBoss1Skill,enemyVerdictBoss2Skill,enemyVerdictBoss3Skill,enemyVerdictBoss4Skill,enemyVerdictBoss5Skill;

static const char *damageModeName(int mode){
	// Map numeric damage mode (2=arts, otherwise physical) to its combat log label.
	return mode == 2 ? "arts" : "physical";
}

static int dealSkillDamage(Fight &battle,char_bat &self,char_bat &targ,int hits = 1){
	// Deal self's skill ATK% damage without auto-refreshing UI so the caller can format its own log.
	// hits: strike count multiplied after per-hit mitigation.
	const int pierce = self.sk.mode == 1 ? self.sk.defpierce : (self.sk.mode == 2 ? self.sk.respierce : 0);
	return battle.dealDamage(self,targ,self.sk.mode,self.sk.atk_rate,hits,false,pierce);
}

static void castSkillDamage(Fight &battle,char_bat &self,char_bat &targ){
	// Standard single-target damaging skill callback using self.sk.mode and atk_rate.
	const int dmg = dealSkillDamage(battle,self,targ);
	battle.logSkill(self.displayName()+" used "+self.sk.name+": dealt "+to_string(dmg)+" "
		+damageModeName(self.sk.mode)+" damage to "+targ.displayName()+"!",1500,&targ);
}

static void protectSkillTarget(Fight &battle,char_bat &self,char_bat &targ){
	// Apply self.sk.protection as a skill-bound Protection modifier on targ.
	battle.addSkillStat_Skillonly(self,targ,&char_bat::protection,self.sk.protection);
}

static int healSkillTarget(Fight &,char_bat &self,char_bat &targ){
	// Restore up to self.sk.uphp HP to targ (clamped to effective maxhp) and return the actual HP restored.
	const int before = targ.hp;
	targ.hp = min(cal_maxhp(targ),targ.hp + self.sk.uphp);
	return targ.hp - before;
}

static void castSkillHeal(Fight &battle,char_bat &self,char_bat &targ){
	// Standard single-target healing skill callback using self.sk.uphp.
	const int healed = healSkillTarget(battle,self,targ);
	battle.logSkill(self.displayName()+" used "+self.sk.name+": restored "+to_string(healed)+" HP to "
		+(&self == &targ ? "itself" : targ.displayName())+"!",1500);
}

static char_bat *lowestMaxHpNeighbor(Fight &battle,char_bat &self){
	// Return the living distance-1 adjacent teammate with the lowest effective max HP (leftmost on tie), or nullptr.
	char_bat *best = nullptr;
	for(char_bat *nb : battle.splashTargets(self,1)){
		if(!best || cal_maxhp(*nb) < cal_maxhp(*best))best = nb;
	}
	return best;
}

static void syncKamuiSummonBuffs(Fight &battle,char_bat &kamui,char_bat &summoned){
	// Sync Kamui's active permanent team-wide revive auras (+15% ATK per revive, 20% Protection after 2nd revive) onto a newly summoned ally.
	if(kamui.revive <= 1)battle.addSkillStat_Timeonly(kamui,summoned,&char_bat::upatk_rate,15,PERMANENT_TURNS,true);
	if(kamui.revive <= 0){
		battle.addSkillStat_Timeonly(kamui,summoned,&char_bat::upatk_rate,15,PERMANENT_TURNS,true);
		battle.addSkillStat_Timeonly(kamui,summoned,&char_bat::protection,20,PERMANENT_TURNS,true);
	}
}

static void Skills_Starting(){
	// Configure all playable character and enemy skill definitions and skillComponent lists.
	initSkill(knight5Skill,"Fallen Star",1,4,1,3,true);
	knight5Skill.atk_rate = 170;
	knight5Skill.protection = 20;
	knight5Skill.effects = {{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		protectSkillTarget(battle,self,self);
		battle.logSkill(self.displayName()+" used Fallen Star: dealt "+to_string(dmg)
			+" physical damage to "+targ.displayName()+" and gained 20% Protection!",1500,&targ);
	},true}};
	knight5Skill.descrip = "Immediately deals 170% ATK physical damage to one enemy, and while active, caster gains 20% Protection.";

	initSkill(knight6Skill,"Ano Band",0,5,2,4);
	knight6Skill.uphp = 200;
	knight6Skill.protection = 30;
	knight6Skill.upatk_rate = 35;
	knight6Skill.updef_rate = 50;
	knight6Skill.effects = {{SkillAlly,2,[](Fight &battle,char_bat &self,char_bat &targ){
		const int healed = healSkillTarget(battle,self,targ);
		int spGain = 0;
		if(!targ.sk.effects.empty() && targ.sp < targ.sk.needsp && (!targ.inskill || targ.sk.hindertick)){
			const int before = targ.sp;
			targ.sp = min(targ.sk.needsp,targ.sp + 1);
			spGain = targ.sp - before;
		}
		protectSkillTarget(battle,self,targ);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_rate,self.sk.upatk_rate);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_rate,self.sk.updef_rate);
		battle.logSkill(self.displayName()+" used Ano Band: restored "+to_string(healed)
			+" HP and granted "+targ.displayName()+" +35% ATK, +50% DEF, 30% Protection (2 rounds), and +"+to_string(spGain)+" SP!",1000);
	}}};
	knight6Skill.descrip = "Immediately restores 200 HP and 1 SP to up to 2 allies, and while active, those allies gain +35% ATK, +50% DEF, and 30% Protection.";

	initSkill(wizard5Skill,"Guitar to Kodoku to Aoihoshi",0,5,3,1);
	wizard5Skill.hindertick = false;
	wizard5Skill.anti_atk_rate = -25;
	wizard5Skill.anti_res = -30;
	wizard5Skill.protection = 35;
	wizard5Skill.effects = {
		{SkillAllEnemiesIgnoreHide,[](Fight &battle,char_bat &self,char_bat &targ){
			if(battle.RemoveStat(targ,&char_bat::hidden))battle.noteEffect("cleared Hide",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Timeonly(self,self,&char_bat::mockery,1,1,true);
			battle.addSkillStat_Timeonly(self,self,&char_bat::protection,self.sk.protection,1,true);
			battle.noteSelf("+1 Mock & 35% Protection (1 round)");
		}},
		{SkillAllEnemiesIgnoreHide,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_rate,self.sk.anti_atk_rate);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.anti_res);
			battle.noteEffect("-25% ATK & -30 RES (3 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			const int atkBonus = 20 + 15 * battle.defeatedOpponentsOf(self);
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,atkBonus,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,2,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashMainrate,70,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrate,-35,true);
			battle.noteSelf("+" + to_string(atkBonus)
				+ "% ATK, 170% primary & range-2 65% splash (3 rounds)");
		}}
	};
	wizard5Skill.effectvanish = {{SkillSelf,[](Fight &,char_bat &self,char_bat &){
		if(self.alive)self.sp = min(self.sk.needsp,self.sp + 1);
	}}};
	wizard5Skill.effectManualVanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		if(!self.alive)return;
		self.hp = max(1,self.hp - 300);
		battle.addSkillStat_Timeonly(self,self,&char_bat::fragile,40,2,false,true);
	}}};
	wizard5Skill.descrip = "Immediately removes Hide from all enemies; applies 1 turn of +1 Mock and 35% Protection to caster; while active, all enemies lose 25% ATK and 30 RES, and caster gains +(20 + 15 * defeated enemies)% ATK and range-2 splash normal attacks (170% primary, 65% splash). On expiration, caster gains 1 SP. If stopped manually, caster loses 300 HP and applies 2 turns of 40% Fragile to caster.";

	initSkill(wizard6Skill,"Alter Ego",0,6,3,4);
	wizard6Skill.anti_def_rate = -50;
	wizard6Skill.anti_fragile = 20;
	wizard6Skill.silentime = 2;
	wizard6Skill.effects = {{SkillEnemy,3,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_rate,self.sk.anti_def_rate);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::fragile,self.sk.anti_fragile);
		battle.logSkill(self.displayName()+" used Alter Ego: lowered "+targ.displayName()
			+"'s DEF by 50%, applied 20% Fragile (3 rounds) and 2 rounds of silence!",1000);
	}}};
	wizard6Skill.descrip = "Applies 2 turns of silence to up to 3 enemies, and while active, those enemies lose 50% DEF and suffer 20% Fragile.";

	initSkill(sniper5Skill,"Seiza Ni Naretara",1,4,2,2,true);
	sniper5Skill.hindertick = false;
	sniper5Skill.atk_rate = 300;
	sniper5Skill.splashrange = 1;
	sniper5Skill.splashrate = 50;
	sniper5Skill.defpierce = 45;
	sniper5Skill.upatk_rate = 50;
	sniper5Skill.up_combo = 1;
	sniper5Skill.ammoCost = 1;
	sniper5Skill.anti_stun = 3;
	sniper5Skill.effects = {{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
		const auto splashed = battle.splashTargets(targ,self.sk.splashrange);
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"physical");
		if(targ.alive && targ.stun > 0)battle.noteEffect("3 rounds of stun",targ);
		for(char_bat *nb : splashed){
			if(!nb->alive)continue;
			const int sdmg = battle.dealDamage(self,*nb,1,self.sk.splashrate,1,false,self.sk.defpierce);
			battle.addSkillStat_Timeonly(self,*nb,&char_bat::stun,1,2);
			battle.noteDamage(*nb,sdmg,"physical","Splash");
			if(nb->alive && nb->stun > 0)battle.noteEffect("2 rounds of stun",*nb);
		}
		battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate);
		battle.addSkillStat_Skillonly(self,self,&char_bat::combo,self.sk.up_combo);
		battle.noteSelf("+50% ATK & 2-hit attacks (2 rounds)");
	},true}};
	sniper5Skill.effectManualVanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		battle.addSkillStat_Timeonly(self,self,&char_bat::stun,1,2);
	}}};
	sniper5Skill.descrip = "Spends 1 ammo to immediately deal range-1 physical splash damage ignoring 45% DEF (300% primary, 50% splash) to one enemy, applies 3 turns of stun to the primary target and applies 2 turns of stun to splashed targets, and while active, caster gains +50% ATK and 2-hit normal attacks. If stopped manually, applies 2 turns of stun to caster.";

	initSkill(sniper6Skill,"Salute Bombing",1,7,0,3,true);
	sniper6Skill.atk_rate = 270;
	sniper6Skill.ammoCost = 1;
	sniper6Skill.combo = 3;
	sniper6Skill.anti_stun = 2;
	sniper6Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ,self.sk.combo);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"physical (3 hits)");
		if(targ.alive && targ.stun > 0)battle.noteEffect("2 rounds of stun",targ);
	}}};
	sniper6Skill.descrip = "Spends 3 ammo to immediately deal 3 hits of 270% ATK physical damage to all targetable enemies and apply 2 turns of stun.";

	initSkill(defender5Skill,"Wasurete Yaranai",0,4,2,4);
	defender5Skill.uphp = 458;
	defender5Skill.protection = 19;
	defender5Skill.upmaxhp_rate = 35;
	defender5Skill.effects = {{SkillAlly,2,[](Fight &battle,char_bat &self,char_bat &targ){
		const int healed = healSkillTarget(battle,self,targ);
		protectSkillTarget(battle,self,targ);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::upmaxhp_rate,self.sk.upmaxhp_rate);
		battle.logSkill(self.displayName()+" used Wasurete Yaranai: restored "+to_string(healed)
			+" HP and granted "+targ.displayName()+" 19% Protection and +35% Max HP for 2 rounds!",1000);
	}}};
	defender5Skill.descrip = "Immediately restores 458 HP to up to 2 allies, and while active, those allies gain 19% Protection and +35% Max HP.";

	initSkill(defender6Skill,"Ex-Otogibanashi",0,6,3,5);
	defender6Skill.uphp = 168;
	defender6Skill.protection = 21;
	defender6Skill.effects = {{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Skillonly(self,targ,&char_bat::hprecovery,self.sk.uphp);
		protectSkillTarget(battle,self,targ);
		battle.noteEffect("168 HP/round recovery & 21% Protection (3 rounds)",targ);
	}}};
	defender6Skill.descrip = "While active, all allies gain 168 HP/turn recovery and 21% Protection.";

	initSkill(knight5AltSkill,"Reply",1,3,1,3,true);
	knight5AltSkill.atk_rate = 155;
	knight5AltSkill.splashrange = 1;
	knight5AltSkill.protection = 17;
	knight5AltSkill.uphp = 168;
	knight5AltSkill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::hidden,1,true);
			const auto benefactors = battle.activeBuffCastersTo(self,{&char_bat::hprecovery,&char_bat::stunresist});
			string granted;
			for(char_bat *ally : benefactors){
				battle.addSkillStat_Timeonly(self,*ally,&char_bat::protection,self.sk.protection,2,true);
				if(!granted.empty())granted += ", ";
				granted += ally->displayName();
			}
			battle.logSkill(self.displayName()+" activated Reply: gained Hide (1 round)"
				+(granted.empty() ? "" : " and granted 17% Protection (2 rounds) to " + granted)+"!",1000);
		}},
		{SkillEnemy,2,[](Fight &battle,char_bat &self,char_bat &targ){
			const int range = (self.hprecovery > 0 || self.stunresist > 0) ? 2 : 1;
			const auto splashed = battle.splashTargets(targ,range);
			const int dmg = dealSkillDamage(battle,self,targ);
			battle.noteDamage(targ,dmg,"physical");
			for(char_bat *nb : splashed){
				if(!nb->alive)continue;
				const int sdmg = battle.dealDamage(self,*nb,1,100,1,false,self.sk.defpierce);
				battle.noteDamage(*nb,sdmg,"physical","Splash");
			}
		},true},
		{SkillAlly,3,[](Fight &battle,char_bat &self,char_bat &targ){
			const int healAmt = (self.hprecovery > 0 || self.stunresist > 0) ? self.sk.uphp * 3 / 2 : self.sk.uphp;
			const int before = targ.hp;
			targ.hp = min(cal_maxhp(targ),targ.hp + healAmt);
			battle.logSkill(self.displayName()+" used Reply: restored "+to_string(targ.hp - before)+" HP to "
				+(&self == &targ ? "itself" : targ.displayName())+"!",1000);
		}}
	};
	knight5AltSkill.descrip = "While active, caster gains Hide, and applies 2 turns of 17% Protection to teammates currently granting caster HPRec or StunResist; immediately deals range-1 physical splash damage (155% primary) to up to 2 enemies; immediately restores 168 HP to up to 3 allies. If caster has HPRec or StunResist, splash range increases by 1 and healing increases to 1.5x.";

	initSkill(knight6AltSkill,"Testify",1,5,3,3,true);
	knight6AltSkill.atk_rate = 215;
	knight6AltSkill.combo = 2;
	knight6AltSkill.protection = 22;
	knight6AltSkill.upatk_rate = 60;
	knight6AltSkill.anti_fragile = 15;
	knight6AltSkill.anti_stun = 1;
	knight6AltSkill.effects = {
		{SkillOtherAlly,[](Fight &battle,char_bat &self,char_bat &targ){
			protectSkillTarget(battle,self,targ);
			battle.noteEffect("22% Protection (3 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			protectSkillTarget(battle,self,self);
			battle.noteSelf("22% Protection (3 rounds)");
		}},
		{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
			const int dmg = dealSkillDamage(battle,self,targ,self.sk.combo);
			battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::fragile,self.sk.anti_fragile);
			battle.noteDamage(targ,dmg,"physical (2 hits)");
			if(targ.alive && targ.stun > 0)battle.noteEffect("1 round of stun",targ);
			if(targ.alive)battle.noteEffect("15% Fragile (3 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::mode,2 - self.mode,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,1,true);
			battle.noteSelf("+60% ATK, arts range-1 splash (3 rounds)");
		}}
	};
	knight6AltSkill.effectvanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		for(char_bat *ally : battle.activeSkillTargetsOf(self,&char_bat::protection,true)){
			if(!ally->sk.effects.empty() && ally->sp < ally->sk.needsp && (!ally->inskill || ally->sk.hindertick)){
				ally->sp = min(ally->sk.needsp,ally->sp + 1);
			}
		}
	}}};
	knight6AltSkill.descrip = "While active, one other ally and caster gain 22% Protection; immediately deals 2 hits of 215% ATK physical damage and applies 1 turn of stun to all targetable enemies, and while active, those enemies suffer 15% Fragile; while active, caster gains +60% ATK and arts range-1 splash normal attacks. On expiration, restores 1 SP to the other protected ally.";

	initSkill(wizard5AltSkill,"Blood of Combat",0,8,3,6,true);
	wizard5AltSkill.upatk_rate = 110;
	wizard5AltSkill.up_tar = 1;
	wizard5AltSkill.effects = {
		{SkillOtherAlly,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::wither,150);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_rate,self.sk.upatk_rate);
			battle.logSkill(self.displayName()+" used Blood of Combat: applied 150 Wither and +110% ATK (3 rounds) to "
				+targ.displayName()+"!",1000);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::wither,150,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::mode,4 - self.mode,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::targ,self.sk.up_tar,true);
			battle.logSkill(self.displayName()+" gained 150 Wither, +110% ATK, and 2-target healing normal attacks (3 rounds)!",1000);
		}}
	};
	wizard5AltSkill.descrip = "While active, one other ally and caster suffer 150 Wither and gain +110% ATK, and caster's normal attacks heal up to 2 allies.";

	initSkill(wizard6AltSkill,"Key to the order",0,12,4,7);
	wizard6AltSkill.upres_c = 70;
	wizard6AltSkill.upatk_rate = 210;
	wizard6AltSkill.anti_fragile = 45;
	wizard6AltSkill.silentime = 1;
	wizard6AltSkill.effects = {
		{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::fragile,self.sk.anti_fragile);
			battle.noteEffect("45% Fragile (4 rounds) & 1 round of silence",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::upres_c,self.sk.upres_c,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::hitAll,1,true);
			battle.noteSelf("+210% ATK, +70 RES, AoE attacks (4 rounds)");
		}}
	};
	wizard6AltSkill.descrip = "Applies 1 turn of silence to all targetable enemies, and while active, those enemies suffer 45% Fragile; while active, caster gains +210% ATK, +70 RES, and AoE normal attacks.";

	initSkill(sniper5AltSkill,"Ave Mujica",1,4,0,2,true);
	sniper5AltSkill.atk_rate = 155;
	sniper5AltSkill.ammoCost = 1;
	sniper5AltSkill.silentime = 2;
	sniper5AltSkill.effects = {{SkillEnemy,2,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.logSkill(self.displayName()+" has done "+to_string(dmg)+" physical damage"
			+(targ.alive && targ.silent > 0 ? " and applied 2 rounds of silence" : "")+" to "+targ.displayName()+"!",1000,&targ);
	},true}};
	sniper5AltSkill.descrip = "Spends 1 ammo per target to immediately deal 155% ATK physical damage to up to 2 enemies and apply 2 turns of silence.";

	initSkill(sniper6AltSkill,"Overloading Mode",0,4,3,3);
	sniper6AltSkill.hindertick = false;
	sniper6AltSkill.begin_upbullets = 12;
	sniper6AltSkill.up_combo = 4;
	sniper6AltSkill.updef_rate = -95;
	sniper6AltSkill.upres_c = -100;
	sniper6AltSkill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		self.bullets += self.sk.begin_upbullets;
		battle.addSkillStat_Skillonly(self,self,&char_bat::atkrate,130);
		battle.addSkillStat_Skillonly(self,self,&char_bat::combo,self.sk.up_combo);
		battle.addSkillStat_Skillonly(self,self,&char_bat::updef_rate,self.sk.updef_rate);
		battle.addSkillStat_Skillonly(self,self,&char_bat::upres_c,self.sk.upres_c);
		battle.logSkill(self.displayName()+" activated Overloading Mode: loaded 12 bullets, ATK scaled to 130% and 5-hit attacks (-95% DEF, -100 RES) for 3 rounds!",1500);
	}}};
	sniper6AltSkill.effectvanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		battle.addSkillStat_Timeonly(self,self,&char_bat::stun,1,1);
	}}};
	sniper6AltSkill.descrip = "Immediately loads 12 ammo, and while active, caster's ATK scales to 130% and caster gains 5-hit normal attacks, -95% DEF, and -100 RES. On expiration, applies 1 turn of stun to caster.";

	initSkill(defender5AltSkill,"2000VOLT",0,5,2,4);
	defender5AltSkill.updef_rate = 80;
	defender5AltSkill.upres_c = 20;
	defender5AltSkill.effects = {{SkillAlly,[](Fight &battle,char_bat &self,char_bat &targ){
		int spGain = 0;
		if(!targ.sk.effects.empty() && targ.sp < targ.sk.needsp && (!targ.inskill || targ.sk.hindertick)){
			const int before = targ.sp;
			targ.sp = min(targ.sk.needsp,targ.sp + 2);
			spGain = targ.sp - before;
		}
		battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_rate,self.sk.updef_rate);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.upres_c);
		battle.logSkill(self.displayName()+" used 2000VOLT: granted "+targ.displayName()
			+" +80% DEF, +20 RES (2 rounds), and +"+to_string(spGain)+" SP!",1500);
	}}};
	defender5AltSkill.descrip = "Immediately restores 2 SP to one ally, and while active, that ally gains +80% DEF and +20 RES.";

	initSkill(defender6AltSkill,"Remember",0,5,3,5);
	defender6AltSkill.protection = 43;
	defender6AltSkill.updef_c = 75;
	defender6AltSkill.upres_c = 20;
	defender6AltSkill.effects = {{SkillAlly,3,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_c,self.sk.updef_c);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.upres_c);
		protectSkillTarget(battle,self,targ);
		battle.addSkillStat_Skillonly(self,targ,&char_bat::stunresist,1);
		battle.logSkill(self.displayName()+" used Remember: granted "+targ.displayName()
			+" +75 DEF, +20 RES, 43% Protection, and Stun Resist for 3 rounds!",1000);
	}}};
	defender6AltSkill.descrip = "While active, up to 3 allies gain +75 DEF, +20 RES, 43% Protection, and Stun Resist.";

	initSkill(wizard6ThirdSkill,"Tempestissimo",2,6,3,4,true);
	wizard6ThirdSkill.atk_rate = 350;
	wizard6ThirdSkill.combo = 2;
	wizard6ThirdSkill.anti_res = -10;
	wizard6ThirdSkill.self_fragile = 35;
	wizard6ThirdSkill.effects = {
		{SkillEnemy,3,[](Fight &battle,char_bat &self,char_bat &targ){
			const int spLost = targ.sk.needsp >= 0 ? min(1,targ.sp) : 0;
			if(spLost){
				targ.sp -= spLost;
				battle.noteEffect("SP -" + to_string(spLost),targ);
			}
		}},
		{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::atkrate,75);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.anti_res);
			const int dmg = dealSkillDamage(battle,self,targ,self.sk.combo);
			battle.noteDamage(targ,dmg,"arts (2 hits)");
			if(targ.alive)battle.noteEffect("ATK scaled to 75% & -10 RES (3 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::fragile,self.sk.self_fragile,true);
			battle.noteSelf("35% Fragile (3 rounds)");
		}}
	};
	wizard6ThirdSkill.descrip = "Immediately reduces the SP of up to 3 enemies by 1; while active, all targetable enemies' ATK scales to 75% and they lose 10 RES, then caster immediately deals 2 hits of 350% ATK arts damage to them; while active, caster suffers 35% Fragile.";

	initSkill(defender5ThirdSkill,"Anon Tokyo",0,4,2,3);
	defender5ThirdSkill.updef_c = 30;
	defender5ThirdSkill.upres_c = 12;
	defender5ThirdSkill.upatk_rate = 20;
	defender5ThirdSkill.uphp = 377;
	defender5ThirdSkill.effects = {
		{SkillAlly,2,[](Fight &battle,char_bat &self,char_bat &targ){
			const int healed = healSkillTarget(battle,self,targ);
			const bool clearedStun = battle.RemoveStat(targ,&char_bat::stun);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_c,self.sk.updef_c);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.upres_c);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_rate,self.sk.upatk_rate);
			battle.logSkill(self.displayName()+" used Anon Tokyo: restored "+to_string(healed)
				+" HP, granted "+targ.displayName()+" +30 DEF, +12 RES, +20% ATK (2 rounds)"
				+(clearedStun ? ", cleared stun," : "")+" and gained permanent Stun Resist!",1000);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Timeonly(self,self,&char_bat::stunresist,1,PERMANENT_TURNS,true);
		}}
	};
	defender5ThirdSkill.descrip = "Immediately restores 377 HP and cleanses stun from up to 2 allies, and while active, those allies gain +30 DEF, +12 RES, and +20% ATK; applies permanent Stun Resist to caster.";

	initSkill(knight6ThirdSkill,"Sincerely, Maya",1,7,4,4,true);
	knight6ThirdSkill.atk_rate = 250;
	knight6ThirdSkill.anothermode_rate = 230;
	knight6ThirdSkill.anothermode_c = 0;
	knight6ThirdSkill.silentime = 1;
	knight6ThirdSkill.anti_atk_c = -20;
	knight6ThirdSkill.anti_def_c = -30;
	knight6ThirdSkill.upatk_rate = 110;
	knight6ThirdSkill.effects = {
		{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_c,self.sk.anti_atk_c);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_c,self.sk.anti_def_c);
			const pair<int,int> dmg = battle.dealSkillDualDamage(self,targ);
			battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
			battle.noteDamage(targ,dmg.first + dmg.second,"physical+arts");
			if(targ.alive && targ.silent > 0)battle.noteEffect("1 round of silence",targ);
			if(targ.alive)battle.noteEffect("-20 ATK & -30 DEF (4 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.noteSelf("Arts attacks, +110% ATK, splash 1 (70%) (4 rounds)");
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::mode,2 - self.mode,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrate,-30,true);
		}}
	};
	knight6ThirdSkill.descrip = "While active, all targetable enemies lose 20 ATK and 30 DEF, then caster immediately deals 250% ATK physical and 230% ATK arts damage and applies 1 turn of silence to them; while active, caster gains +110% ATK and arts range-1 splash normal attacks (70% splash).";

	initSkill(sniper6ThirdSkill,"Longbee Run",0,5,3,2);
	sniper6ThirdSkill.hindertick = false;
	sniper6ThirdSkill.up_tar = 1;
	sniper6ThirdSkill.begin_upbullets = 3;
	sniper6ThirdSkill.done_upbullets = 1;
	sniper6ThirdSkill.self_fragile = 30;
	sniper6ThirdSkill.updef_c = -100;
	sniper6ThirdSkill.stunself = 2;
	sniper6ThirdSkill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		self.bullets += self.sk.begin_upbullets;
		battle.addSkillStat_Skillonly(self,self,&char_bat::targ,self.sk.up_tar);
		battle.addSkillStat_Skillonly(self,self,&char_bat::allowrepeatatk,1);
		battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,1);
		battle.addSkillStat_Skillonly(self,self,&char_bat::splashMainrate,105);
		battle.addSkillStat_Skillonly(self,self,&char_bat::splashrate,35);
		battle.addSkillStat_Skillonly(self,self,&char_bat::defpierce,35);
		battle.addSkillStat_Skillonly(self,self,&char_bat::fragile,self.sk.self_fragile);
		battle.addSkillStat_Skillonly(self,self,&char_bat::updef_c,self.sk.updef_c);
		battle.logSkill(self.displayName()+" activated Longbee Run: loaded 3 bullets; for 3 rounds normal attacks hit 2 repeatable targets (205% ATK, range-1 135% splash), 35% Pierce, +30% Fragile, -100 DEF!",1500);
	}}};
	sniper6ThirdSkill.effectvanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		if(self.alive)self.bullets += self.sk.done_upbullets;
		battle.addSkillStat_Timeonly(self,self,&char_bat::stun,1,self.sk.stunself);
	}}};
	sniper6ThirdSkill.descrip = "Immediately loads 3 ammo, and while active, caster's normal attacks hit 2 repeatable targets as range-1 splash attacks (205% primary, 135% splash), and caster gains 35% Pierce and suffers 30% Fragile and -100 DEF. On expiration, loads 1 ammo and applies 2 turns of stun to caster.";

	initSkill(defender6ThirdSkill,"Rui",0,6,4,4);
	defender6ThirdSkill.uphp = 335;
	defender6ThirdSkill.upmaxhp_rate = 80;
	defender6ThirdSkill.updef_c = 115;
	defender6ThirdSkill.upres_c = 40;
	defender6ThirdSkill.effects = {
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			const int healed = healSkillTarget(battle,self,targ);
			battle.noteEffect("restored " + to_string(healed) + " HP",targ);
		}},
		{SkillOtherAlly,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::mockery,-1);
			battle.noteEffect("-1 Mock (4 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::mockery,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::upmaxhp_rate,self.sk.upmaxhp_rate,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::updef_c,self.sk.updef_c,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::upres_c,self.sk.upres_c,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::hprecovery,98,true);
			battle.noteSelf("+1 Mock, +80% Max HP, +115 DEF, +40 RES, 98 HP/round recovery (4 rounds)");
		}}
	};
	defender6ThirdSkill.descrip = "Immediately restores 335 HP to all allies; while active, one other ally loses 1 Mock; while active, caster gains +1 Mock, +80% Max HP, +115 DEF, +40 RES, and 98 HP/turn recovery.";

	initSkill(wizard5ThirdSkill,"Neon Colorbass",2,4,0,1,true);
	wizard5ThirdSkill.atk_rate = 130;
	wizard5ThirdSkill.splashrange = 1;
	wizard5ThirdSkill.splashrate = 200;
	wizard5ThirdSkill.uphp = -250;
	wizard5ThirdSkill.anti_stun = 1;
	wizard5ThirdSkill.silentime = 1;
	wizard5ThirdSkill.effects = {{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
		const int before = self.hp;
		self.hp = max(1,self.hp + self.sk.uphp);
		if(before > self.hp)battle.noteSelf("lost " + to_string(before - self.hp) + " HP");
		const auto splashed = battle.splashTargets(targ,self.sk.splashrange);
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.noteDamage(targ,dmg,"arts");
		if(targ.alive && targ.stun > 0)battle.noteEffect("1 round of stun",targ);
		if(targ.alive && targ.silent > 0)battle.noteEffect("1 round of silence",targ);
		for(char_bat *nb : splashed){
			if(!nb->alive)continue;
			const int sdmg = battle.dealDamage(self,*nb,2,self.sk.splashrate,1,false,self.sk.respierce);
			battle.addSkillStat_Timeonly(self,*nb,&char_bat::stun,1,self.sk.anti_stun);
			battle.addSkillStat_Timeonly(self,*nb,&char_bat::silent,1,self.sk.silentime);
			battle.noteDamage(*nb,sdmg,"arts","Splash");
			if(nb->alive && nb->stun > 0)battle.noteEffect("1 round of stun",*nb);
			if(nb->alive && nb->silent > 0)battle.noteEffect("1 round of silence",*nb);
		}
	},true}};
	wizard5ThirdSkill.descrip = "Costs 250 HP to immediately deal range-1 arts splash damage (130% primary, 200% splash) to one enemy, and applies 1 turn of stun and silence to all targets hit.";

	initSkill(sniper5ThirdSkill,"Undying Macula",1,5,0,2,true);
	sniper5ThirdSkill.atk_rate = 145;
	sniper5ThirdSkill.combo = 2;
	sniper5ThirdSkill.splashrange = 1;
	sniper5ThirdSkill.splashrate = 145;
	sniper5ThirdSkill.anti_stun = 2;
	sniper5ThirdSkill.ammoCost = 1;
	sniper5ThirdSkill.effects = {{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
		const auto splashed = battle.splashTargets(targ,self.sk.splashrange);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::defrate,76,2);
		for(char_bat *nb : splashed){
			if(nb->alive)battle.addSkillStat_Timeonly(self,*nb,&char_bat::defrate,76,2);
		}
		const int dmg = dealSkillDamage(battle,self,targ,self.sk.combo);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"physical (2 hits)");
		if(targ.alive)battle.noteEffect("DEF scaled to 76% (2 rounds)",targ);
		if(targ.alive && targ.stun > 0)battle.noteEffect("2 rounds of stun",targ);
		for(char_bat *nb : splashed){
			if(!nb->alive)continue;
			const int sdmg = battle.dealDamage(self,*nb,1,self.sk.splashrate,self.sk.combo,false,self.sk.defpierce);
			battle.addSkillStat_Timeonly(self,*nb,&char_bat::stun,1,1);
			battle.noteDamage(*nb,sdmg,"physical (2 hits)","Splash");
			if(nb->alive)battle.noteEffect("DEF scaled to 76% (2 rounds)",*nb);
			if(nb->alive && nb->stun > 0)battle.noteEffect("1 round of stun",*nb);
		}
	},true}};
	sniper5ThirdSkill.descrip = "Spends 2 ammo to apply 2 turns of DEF scaled to 76% to one enemy and range-1 adjacent enemies, then immediately deals 2 hits of range-1 physical splash damage (145% primary, 145% splash) to that enemy, and applies 2 turns of stun to the primary target and applies 1 turn of stun to splashed targets.";

	initSkill(knight5ThirdSkill,"Utakotoba",0,4,3,1);
	knight5ThirdSkill.hindertick = false;
	knight5ThirdSkill.up_tar = 1;
	knight5ThirdSkill.upatk_rate = 100;
	knight5ThirdSkill.uphp = 200;
	knight5ThirdSkill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		battle.addSkillStat_Skillonly(self,self,&char_bat::targ,self.sk.up_tar);
		battle.addSkillStat_Skillonly(self,self,&char_bat::allowrepeatatk,1);
		battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate);
		battle.addSkillStat_Skillonly(self,self,&char_bat::hprecovery,self.sk.uphp);
		battle.logSkill(self.displayName()+" activated Utakotoba: +100% ATK, 200 HP/round recovery, and 2 repeatable normal-attack targets for 3 rounds!",1500);
	}}};
	knight5ThirdSkill.descrip = "While active, caster's normal attacks hit 2 repeatable targets, and caster gains +100% ATK and 200 HP/turn recovery.";

	initSkill(sniper6FourthSkill,"Sacrosanct",1,6,3,3,true);
	sniper6FourthSkill.begin_upbullets = 4;
	sniper6FourthSkill.done_upbullets = 2;
	sniper6FourthSkill.ammoCost = 1;
	sniper6FourthSkill.upatk_rate = 120;
	sniper6FourthSkill.atk_rate = 135;
	sniper6FourthSkill.combo = 2;
	sniper6FourthSkill.defpierce = 65;
	sniper6FourthSkill.anti_stun = 2;
	sniper6FourthSkill.up_combo = 1;
	sniper6FourthSkill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			self.bullets += self.sk.begin_upbullets;
			battle.addSkillStat_Skillonly(self,self,&char_bat::hidden,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::anti_hide,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate,true);
			battle.logSkill(self.displayName()+" activated Sacrosanct: loaded 4 bullets and gained Hide, Visualize, and +120% ATK (3 rounds)!",1000);
		}},
		{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
			const int dmg = dealSkillDamage(battle,self,targ,self.sk.combo);
			battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
			battle.logSkill(self.displayName()+" used Sacrosanct: dealt "+to_string(dmg)+" physical damage (2 hits)"
				+(targ.alive && targ.stun > 0 ? " and applied 2 rounds of stun" : "")
				+" to "+targ.displayName()+"!",1500,&targ);
		},true},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::combo,self.sk.up_combo,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::defpierce,40,true);
			battle.logSkill(self.displayName()+" gained 2-hit normal attacks and 40% Pierce (3 rounds)!",1000);
		}}
	};
	sniper6FourthSkill.effectvanish = {{SkillSelf,[](Fight &,char_bat &self,char_bat &){
		if(self.alive)self.bullets += self.sk.done_upbullets;
	}}};
	sniper6FourthSkill.descrip = "Immediately loads 4 ammo, and while active, caster gains Hide, Visualize, and +120% ATK; spends 2 ammo to immediately deal 2 hits of 135% ATK physical damage ignoring 65% DEF to one enemy and apply 2 turns of stun; while active, caster gains 2-hit normal attacks and 40% Pierce. On expiration, loads 2 ammo.";

	initSkill(knight6FourthSkill,"Starry",0,8,5,5);
	knight6FourthSkill.upmaxhp_rate = 20;
	knight6FourthSkill.upres_c = 10;
	knight6FourthSkill.upatk_rate = 105;
	knight6FourthSkill.up_combo = 1;
	knight6FourthSkill.effects = {
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::atkrate,115);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upmaxhp_rate,self.sk.upmaxhp_rate);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.upres_c);
			battle.noteEffect("ATK scaled to 115%, +20% Max HP & +10 RES (5 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::combo,self.sk.up_combo,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::defpierce,30,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrate,-40,true);
			battle.noteSelf("+105% ATK, +1 combo, 30% Pierce, range-1 60% splash (5 rounds)");
		}}
	};
	knight6FourthSkill.effectvanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		battle.addSkillStat_Timeonly(self,self,&char_bat::wither,80,3,true);
	}}};
	knight6FourthSkill.descrip = "While active, all allies' ATK scales to 115%, and they gain +20% Max HP and +10 RES; while active, caster additionally gains +105% ATK, 30% Pierce, and 2-hit range-1 splash normal attacks (60% splash). On expiration, applies 3 turns of 80 Wither to caster.";

	initSkill(defender6FourthSkill,"Twin Bloom",0,4,3,2);
	defender6FourthSkill.hindertick = false;
	defender6FourthSkill.upatk_rate = 20;
	defender6FourthSkill.protection = 16;
	defender6FourthSkill.uphp = 211;
	defender6FourthSkill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			char_bat *nb = lowestMaxHpNeighbor(battle,self);
			if(nb){
				battle.addSkillStat_Skillonly(self,*nb,&char_bat::hidden,1);
				battle.addSkillStat_Skillonly(self,*nb,&char_bat::upatk_rate,self.sk.upatk_rate);
			}
			battle.logSkill(self.displayName()+" activated Twin Bloom"
				+(!nb ? ": no adjacent teammates in range!" : ": granted Hide and +20% ATK (3 rounds) to " + nb->displayName() + "!"),1000);
		}},
		{SkillAlly,3,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::defpierce,18);
			protectSkillTarget(battle,self,targ);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::hprecovery,132);
			battle.logSkill(self.displayName()+" used Twin Bloom: granted "+targ.displayName()
				+" 18% Pierce, 16% Protection, and 132 HP/round recovery (3 rounds)!",1000);
		}}
	};
	defender6FourthSkill.effectManualVanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		const int selfHealed = healSkillTarget(battle,self,self);
		string healedInfo = self.displayName() + " (+" + to_string(selfHealed) + " HP)";
		for(char_bat *nb : battle.splashTargets(self,1)){
			const int healed = healSkillTarget(battle,self,*nb);
			healedInfo += ", " + nb->displayName() + " (+" + to_string(healed) + " HP)";
		}
		battle.logSkill(self.displayName()+" ended Twin Bloom manually: healed " + healedInfo + "!",1000);
	}}};
	defender6FourthSkill.descrip = "While active, the adjacent teammate (distance 1) with the lowest max HP gains Hide and +20% ATK; while active, up to 3 allies gain 18% Pierce, 16% Protection, and 132 HP/turn recovery. If stopped manually, immediately restores 211 HP to caster and all adjacent teammates (distance 1).";

	initSkill(wizard6FourthSkill,"Morning Dew",0,5,3,4);
	wizard6FourthSkill.hindertick = false;
	wizard6FourthSkill.up_tar = 2;
	wizard6FourthSkill.protection = 25;
	wizard6FourthSkill.self_fragile = 30;
	wizard6FourthSkill.updef_rate = -70;
	wizard6FourthSkill.effects = {
		{SkillOtherAlly,[](Fight &battle,char_bat &self,char_bat &targ){
			const int atkShare = static_cast<int>(cal_atk(self) * 70 / 100);
			const int defShare = static_cast<int>(cal_def(self) * 70 / 100);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_c,atkShare);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_c,defShare);
			battle.addSkillStat_Skillonly(self,targ,accompanyDamage{&self,2,50,0,3});
			battle.noteEffect("+" + to_string(atkShare) + " ATK, +" + to_string(defShare) + " DEF & 50% arts bonus dmg (3 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::atkrate,170,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::targ,self.sk.up_tar,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::allowrepeatatk,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::fragile,self.sk.self_fragile,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::updef_rate,self.sk.updef_rate,true);
			battle.noteSelf("ATK scaled to 170%, 3 repeatable targets, 30% Fragile, -70% DEF (3 rounds)");
		}},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			if(&self == &targ)return;
			protectSkillTarget(battle,self,targ);
			battle.noteEffect("25% Protection (3 rounds)",targ);
		}},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::respierce,20);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::hprecovery,52);
			battle.noteEffect("20 Erode & 52 HP/round recovery (3 rounds)",targ);
		}}
	};
	wizard6FourthSkill.effectManualVanish = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		const auto bondedList = battle.activeAccompanyTargetsOf(self);
		if(bondedList.empty())return;
		char_bat *bonded = bondedList[0];
		if(!bonded || !bonded->alive)return;
		battle.beginBatch(self.displayName() + " ended Morning Dew manually");
		const auto enemies = battle.aoeOpponentsOf(*bonded);
		if(enemies.empty())battle.noteSelf("no targetable enemies");
		for(char_bat *enemy : enemies){
			if(!enemy->alive)continue;
			const int dmg = battle.dealDamage(*bonded,*enemy,2,220,1,false,0,false);
			battle.noteDamage(*enemy,dmg,"arts");
		}
		const int healAmt = static_cast<int>(cal_atk(*bonded) * 60 / 100);
		vector<char_bat*> healTargets = {bonded};
		for(char_bat *nb : battle.splashTargets(*bonded,1))healTargets.push_back(nb);
		for(char_bat *ally : healTargets){
			if(!ally->alive)continue;
			const int before = ally->hp;
			ally->hp = min(cal_maxhp(*ally),ally->hp + healAmt);
			battle.noteEffect("restored " + to_string(ally->hp - before) + " HP",*ally);
		}
		battle.endBatch();
	}}};
	wizard6FourthSkill.descrip = "While active, one other ally gains +70% of caster's ATK and +70% of caster's DEF, and that ally's normal attacks deal bonus arts damage equal to 50% of caster's ATK (up to 3 hits per attack); while active, caster's ATK scales to 170%, caster's normal attacks hit 3 repeatable targets, and caster suffers 30% Fragile and -70% DEF; while active, all other allies gain 25% Protection, and all allies gain 20 Erode and 52 HP/turn recovery. If stopped manually, the bonded ally immediately deals 220% of its ATK as arts damage to all targetable enemies and restores 60% of its ATK as HP to all allies within distance 1 of it.";

	initSkill(enemy1BossSkill,"Rusted Cleave",1,3,0,0,true);
	enemy1BossSkill.atk_rate = 140;
	enemy1BossSkill.effects = {{SkillEnemy,castSkillDamage,true}};
	enemy1BossSkill.descrip = "Immediately deals 140% ATK physical damage to one opponent.";

	initSkill(enemy2BossSkill,"Iron Bash",1,3,0,0,true);
	enemy2BossSkill.atk_rate = 160;
	enemy2BossSkill.effects = {{SkillEnemy,castSkillDamage,true}};
	enemy2BossSkill.descrip = "Immediately deals 160% ATK physical damage to one opponent.";

	initSkill(enemy3BossSkill,"Fault Line",1,3,0,0,true);
	enemy3BossSkill.atk_rate = 130;
	enemy3BossSkill.anti_stun = 1;
	enemy3BossSkill.silentime = 1;
	enemy3BossSkill.effects = {{SkillEnemy,2,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.noteDamage(targ,dmg,"physical");
		if(targ.alive && targ.stun > 0)battle.noteEffect("1 round of stun",targ);
		if(targ.alive && targ.silent > 0)battle.noteEffect("1 round of silence",targ);
	},true}};
	enemy3BossSkill.descrip = "Immediately deals 130% ATK physical damage to up to 2 opponents and applies 1 turn of stun and silence.";

	initSkill(enemy32Skill,"Mend Ash",4,3,0,0,true);
	enemy32Skill.uphp = 210;
	enemy32Skill.effects = {{SkillLowestHpAlly,castSkillHeal}};
	enemy32Skill.descrip = "Immediately restores 210 HP to the ally with the lowest HP percentage.";

	initSkill(enemy41Skill,"Ember Burst",2,3,0,0,true);
	enemy41Skill.atk_rate = 145;
	enemy41Skill.effects = {{SkillEnemy,castSkillDamage,true}};
	enemy41Skill.descrip = "Immediately deals 145% ATK arts damage to one opponent.";

	initSkill(enemy44Skill,"Furnace Sweep",2,3,0,0,true);
	enemy44Skill.atk_rate = 155;
	enemy44Skill.uphp = 90;
	enemy44Skill.silentime = 2;
	enemy44Skill.effects = {{SkillEnemy,3,[](Fight &battle,char_bat &self,char_bat &targ){
		const int healed = healSkillTarget(battle,self,self);
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.noteSelfHeal(healed);
		battle.noteDamage(targ,dmg,"arts");
		if(targ.alive && targ.silent > 0)battle.noteEffect("2 rounds of silence",targ);
	},true}};
	enemy44Skill.descrip = "Immediately restores 90 HP to caster per target hit, deals 155% ATK arts damage to up to 3 opponents, and applies 2 turns of silence.";

	initSkill(enemy51Skill,"Greater Mend",4,3,0,0);
	enemy51Skill.uphp = 330;
	enemy51Skill.effects = {{SkillLowestHpAlly,castSkillHeal}};
	enemy51Skill.descrip = "Immediately restores 330 HP to the ally with the lowest HP percentage.";

	initSkill(enemy52Skill,"Rift Strike",1,3,0,0,true);
	enemy52Skill.atk_rate = 120;
	enemy52Skill.effects = {{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ,self.combo);
		battle.logSkill(self.displayName()+" used Rift Strike: dealt "+to_string(dmg)
			+" physical damage ("+to_string(self.combo)+" hits) to "+targ.displayName()+"!",1500,&targ);
	},true}};
	enemy52Skill.descrip = "Immediately deals 4 hits of 120% ATK physical damage to one opponent.";

	initSkill(enemy53Skill,"Onyx Renewal",4,3,0,0);
	enemy53Skill.uphp = 300;
	enemy53Skill.effects = {{SkillSelf,castSkillHeal}};
	enemy53Skill.descrip = "Immediately restores 300 HP to caster.";

	initSkill(enemy54Skill,"Void Lance",2,3,0,0,true);
	enemy54Skill.atk_rate = 145;
	enemy54Skill.effects = {{SkillEnemy,castSkillDamage,true}};
	enemy54Skill.descrip = "Immediately deals 145% ATK arts damage to one opponent.";

	initSkill(enemy55Skill,"Abyssal Sweep",1,3,0,0,true);
	enemy55Skill.atk_rate = 155;
	enemy55Skill.anti_stun = 2;
	enemy55Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"physical");
		if(targ.alive && targ.stun > 0)battle.noteEffect("2 rounds of stun",targ);
	}}};
	enemy55Skill.descrip = "Immediately deals 155% ATK physical damage to all targetable opponents and applies 2 turns of stun.";

	initSkill(enemyObs1Skill,"Armor Break",0,5,3,4);
	enemyObs1Skill.anti_def_rate = -40;
	enemyObs1Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_rate,self.sk.anti_def_rate);
		battle.noteEffect("-40% DEF (3 rounds)",targ);
	}}};
	enemyObs1Skill.descrip = "While active, all targetable opponents lose 40% DEF.";

	initSkill(enemyObs2Skill,"Ward Sunder",0,5,3,4);
	enemyObs2Skill.anti_res = -20;
	enemyObs2Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Skillonly(self,targ,&char_bat::upres_c,self.sk.anti_res);
		battle.noteEffect("-20 RES (3 rounds)",targ);
	}}};
	enemyObs2Skill.descrip = "While active, all targetable opponents lose 20 RES.";

	initSkill(enemyObs3Skill,"Iron Vow",0,5,2,3);
	enemyObs3Skill.uphp = 710;
	enemyObs3Skill.protection = 20;
	enemyObs3Skill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.noteSelfHeal(healSkillTarget(battle,self,self));
		}},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			protectSkillTarget(battle,self,targ);
			battle.noteEffect("20% Protection (2 rounds)",targ);
		}}
	};
	enemyObs3Skill.descrip = "Immediately restores 710 HP to caster; while active, all allies gain 20% Protection.";

	initSkill(enemyObs4Skill,"Abyssal Mark",0,6,3,5);
	enemyObs4Skill.anti_fragile = 30;
	enemyObs4Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Skillonly(self,targ,&char_bat::fragile,self.sk.anti_fragile);
		battle.noteEffect("30% Fragile (3 rounds)",targ);
	}}};
	enemyObs4Skill.descrip = "While active, all targetable opponents suffer 30% Fragile.";

	initSkill(enemyObs5Skill,"Sanctified Barrage",1,4,0,2,true);
	enemyObs5Skill.atk_rate = 110;
	enemyObs5Skill.combo = 7;
	enemyObs5Skill.uphp = 350;
	enemyObs5Skill.effects = {
		{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
			const int dmg = dealSkillDamage(battle,self,targ,self.sk.combo);
			battle.noteDamage(targ,dmg,"physical (7 hits)");
		},true},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			const int healed = healSkillTarget(battle,self,targ);
			battle.noteEffect("restored " + to_string(healed) + " HP",targ);
		}}
	};
	enemyObs5Skill.descrip = "Immediately deals 7 hits of 110% ATK physical damage to one opponent; immediately restores 350 HP to all allies.";

	initSkill(enemyObsBoss1Skill,"Metallic Crash",1,5,0,3,true);
	enemyObsBoss1Skill.atk_rate = 195;
	enemyObsBoss1Skill.anti_stun = 3;
	enemyObsBoss1Skill.effects = {{SkillEnemy,3,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"physical");
		if(targ.alive && targ.stun > 0)battle.noteEffect("3 rounds of stun",targ);
	},true}};
	enemyObsBoss1Skill.descrip = "Immediately deals 195% ATK physical damage to up to 3 opponents and applies 3 turns of stun.";

	initSkill(enemyObsBoss2Skill,"Ashen Cataclysm",2,4,0,3,true);
	enemyObsBoss2Skill.atk_rate = 185;
	enemyObsBoss2Skill.silentime = 2;
	enemyObsBoss2Skill.anti_stun = 2;
	enemyObsBoss2Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"arts");
		if(targ.alive && targ.silent > 0)battle.noteEffect("2 rounds of silence",targ);
		if(targ.alive && targ.stun > 0)battle.noteEffect("2 rounds of stun",targ);
	}}};
	enemyObsBoss2Skill.descrip = "Immediately deals 185% ATK arts damage to all targetable opponents and applies 2 turns of silence and stun.";

	initSkill(enemyObsBoss3Skill,"Overclocked Abyss",0,17,99,0);
	enemyObsBoss3Skill.hindertick = false;
	enemyObsBoss3Skill.upatk_rate = 1000;
	enemyObsBoss3Skill.up_combo = 5;
	enemyObsBoss3Skill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		battle.addSkillStat_Skillonly(self,self,&char_bat::upatk_rate,self.sk.upatk_rate);
		battle.addSkillStat_Skillonly(self,self,&char_bat::combo,self.sk.up_combo);
		battle.logSkill(self.displayName()+" activated Overclocked Abyss: +1000% ATK and +5 combo for 99 rounds!",1500);
	}}};
	enemyObsBoss3Skill.descrip = "While active, caster gains +1000% ATK and +5 normal-attack hits.";

	initSkill(enemyObsBoss4Skill,"Absolute Decree",1,5,0,3,true);
	enemyObsBoss4Skill.atk_rate = 285;
	enemyObsBoss4Skill.silentime = 4;
	enemyObsBoss4Skill.anti_stun = 4;
	enemyObsBoss4Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"physical");
		if(targ.alive && targ.silent > 0)battle.noteEffect("4 rounds of silence",targ);
		if(targ.alive && targ.stun > 0)battle.noteEffect("4 rounds of stun",targ);
	}}};
	enemyObsBoss4Skill.descrip = "Immediately deals 285% ATK physical damage to all targetable opponents and applies 4 turns of silence and stun.";

	initSkill(enemyObsBoss5Skill,"Endless Pilgrimage",2,1,0,1,true);
	enemyObsBoss5Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		const int turnsPresent = max(1,battle.currentRound() - self.birth_round + 1);
		const int rate = turnsPresent * 25 + 200;
		const int dmg = battle.dealDamage(self,targ,2,rate,1,false);
		battle.noteDamage(targ,dmg,"arts (" + to_string(rate) + "%)");
	}}};
	enemyObsBoss5Skill.descrip = "Immediately deals (turns present * 25 + 200)% ATK arts damage to all targetable opponents.";

	initSkill(enemyObsBoss6Skill,"World Ender",1,5,0,0,true);
	enemyObsBoss6Skill.atk_rate = 130;
	enemyObsBoss6Skill.uphp = 800;
	enemyObsBoss6Skill.silentime = 2;
	enemyObsBoss6Skill.anti_stun = 2;
	enemyObsBoss6Skill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			const int healAmt = self.revive == 0 ? 1200 : 800;
			const int before = self.hp;
			self.hp = min(cal_maxhp(self),self.hp + healAmt);
			battle.noteSelfHeal(self.hp - before);
		}},
		{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
			const int rate = self.revive <= 1 ? 160 : 130;
			const int hits = self.revive == 0 ? 2 : 1;
			const int dmg = battle.dealDamage(self,targ,1,rate,hits,false);
			battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
			if(self.revive <= 1)battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
			battle.noteDamage(targ,dmg,hits > 1 ? "physical (2 hits)" : "physical");
			if(targ.alive && targ.silent > 0)battle.noteEffect("2 rounds of silence",targ);
			if(targ.alive && self.revive <= 1 && targ.stun > 0)battle.noteEffect("2 rounds of stun",targ);
		}}
	};
	enemyObsBoss6Skill.descrip = "Immediately restores 800 HP to caster (1200 at 0 revives); immediately deals 130% ATK physical damage to all targetable opponents (160% at <= 1 revive, 2 hits at 0 revives) and applies 2 turns of silence (plus stun at <= 1 revive).";

	initSkill(enemyVerdict1Skill,"Shadow Ambush",0,4,3,4);
	enemyVerdict1Skill.self_fragile = 110;
	enemyVerdict1Skill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		battle.addSkillStat_Skillonly(self,self,&char_bat::hidden,1);
		battle.addSkillStat_Skillonly(self,self,&char_bat::defpierce,35);
		battle.addSkillStat_Skillonly(self,self,&char_bat::fragile,self.sk.self_fragile);
		battle.logSkill(self.displayName()+" activated Shadow Ambush: gained Hide, 35% Pierce, and 110% Fragile for 3 rounds!",1500);
	}}};
	enemyVerdict1Skill.descrip = "While active, caster gains Hide and 35% Pierce and suffers 110% Fragile. Normal attacks prioritize the targetable opponent with the lowest current HP.";

	initSkill(enemyVerdict2Skill,"Blight Decree",0,3,0,3);
	enemyVerdict2Skill.effects = {{SkillEnemy,3,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Timeonly(self,targ,&char_bat::wither,70,7,true);
		battle.noteEffect("70 Wither (7 rounds)",targ);
	}}};
	enemyVerdict2Skill.descrip = "Applies 7 turns of 70 Wither to up to 3 opponents.";

	initSkill(enemyVerdict3Skill,"Thunderclap",2,5,0,2,true);
	enemyVerdict3Skill.atk_rate = 200;
	enemyVerdict3Skill.splashrange = 5;
	enemyVerdict3Skill.splashrate = 100;
	enemyVerdict3Skill.respierce = 20;
	enemyVerdict3Skill.anti_stun = 3;
	enemyVerdict3Skill.effects = {{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
		const auto splashed = battle.splashTargets(targ,self.sk.splashrange);
		const int dmg = dealSkillDamage(battle,self,targ);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::stun,1,self.sk.anti_stun);
		battle.noteDamage(targ,dmg,"arts");
		if(targ.alive && targ.stun > 0)battle.noteEffect("3 rounds of stun",targ);
		for(char_bat *nb : splashed){
			if(!nb->alive)continue;
			const int sdmg = battle.dealDamage(self,*nb,2,self.sk.splashrate,1,false,self.sk.respierce);
			battle.addSkillStat_Timeonly(self,*nb,&char_bat::stun,1,1);
			battle.noteDamage(*nb,sdmg,"arts","Splash");
			if(nb->alive && nb->stun > 0)battle.noteEffect("1 round of stun",*nb);
		}
	},true}};
	enemyVerdict3Skill.descrip = "Immediately deals range-5 arts splash damage ignoring 20 RES (200% primary) to one opponent, and applies 3 turns of stun to the primary target and applies 1 turn of stun to splashed targets.";

	initSkill(enemyVerdict4Skill,"Fanatic Offering",0,6,3,6);
	enemyVerdict4Skill.upatk_rate = 35;
	enemyVerdict4Skill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		char_bat *best = nullptr;
		for(char_bat *ally : battle.allLivingAlliesOf(self)){
			if(ally == &self)continue;
			if(!best || cal_maxhp(*ally) > cal_maxhp(*best))best = ally;
		}
		string allyNote;
		if(best){
			int spGain = 0;
			if(!best->sk.effects.empty() && best->sp < best->sk.needsp && (!best->inskill || best->sk.hindertick)){
				const int before = best->sp;
				best->sp = min(best->sk.needsp,best->sp + 2);
				spGain = best->sp - before;
			}
			battle.addSkillStat_Skillonly(self,*best,&char_bat::upatk_rate,self.sk.upatk_rate);
			battle.addSkillStat_Skillonly(self,*best,&char_bat::respierce,10);
			allyNote = "granted " + best->displayName() + " +" + to_string(spGain) + " SP, +35% ATK, and 10 Erode, and ";
		}
		battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,1,true);
		battle.addSkillStat_Skillonly(self,self,&char_bat::splashMainrate,30,true);
		battle.addSkillStat_Skillonly(self,self,&char_bat::splashrate,-35,true);
		battle.logSkill(self.displayName() + " activated Fanatic Offering: " + allyNote
			+ "gained range-1 splash attacks (130% primary, 65% splash) for 3 rounds!",1500);
	}}};
	enemyVerdict4Skill.descrip = "Immediately restores 2 SP to the other ally with the highest max HP, and while active, that ally gains +35% ATK and 10 Erode; while active, caster gains range-1 splash normal attacks (130% primary, 65% splash).";

	initSkill(enemyVerdict5Skill,"Aerial Bastion",0,3,5,0);
	enemyVerdict5Skill.hindertick = false;
	enemyVerdict5Skill.protection = 15;
	enemyVerdict5Skill.updef_rate = 40;
	enemyVerdict5Skill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::defpierce,26,true);
			battle.noteSelf("26% Pierce (5 rounds)");
		}},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			protectSkillTarget(battle,self,targ);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::hprecovery,94);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_rate,self.sk.updef_rate);
			battle.noteEffect("15% Protection, 94 HP/round recovery & +40% DEF (5 rounds)",targ);
		}}
	};
	enemyVerdict5Skill.descrip = "While active, caster gains 26% Pierce; while active, all allies gain 15% Protection, 94 HP/turn recovery, and +40% DEF.";

	initSkill(enemyVerdictBoss1Skill,"It's showtime!!!",0,10,5,1);
	enemyVerdictBoss1Skill.protection = 30;
	enemyVerdictBoss1Skill.upatk_rate = 65;
	enemyVerdictBoss1Skill.self_fragile = 150;
	enemyVerdictBoss1Skill.effects = {
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			if(&targ == &self)return;
			int spGain = 0;
			if(!targ.sk.effects.empty() && targ.sp < targ.sk.needsp && (!targ.inskill || targ.sk.hindertick)){
				const int before = targ.sp;
				targ.sp = min(targ.sk.needsp,targ.sp + 3);
				spGain = targ.sp - before;
			}
			const bool cStun = battle.RemoveStat(targ,&char_bat::stun);
			const bool cSil = battle.RemoveStat(targ,&char_bat::silent);
			string label = "+" + to_string(spGain) + " SP";
			if(cStun)label += ", cleared stun";
			if(cSil)label += ", cleared silence";
			battle.noteEffect(label,targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::anti_hide,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::stunresist,1,true);
			battle.addSkillStat_Skillonly(self,self,&char_bat::mockery,1,true);
			battle.noteSelf("Visualize, StunResist, +1 Mock, 150% Fragile (5 rounds)");
		}},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			if(&targ == &self)return;
			protectSkillTarget(battle,self,targ);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_rate,self.sk.upatk_rate);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::defpierce,50);
			battle.noteEffect("30% Protection, +65% ATK & 50% Pierce (5 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::fragile,self.sk.self_fragile,true);
		}}
	};
	enemyVerdictBoss1Skill.descrip = "Immediately restores 3 SP and cleanses stun and silence from all other allies; while active, caster gains Visualize, StunResist, and +1 Mock; while active, all other allies gain 30% Protection, +65% ATK, and 50% Pierce; while active, caster suffers 150% Fragile. On revive, immediately restores 20 SP and applies permanent +30% ATK and +30 DEF to all allies. On defeat, applies permanent +150% ATK, +1 Combo, and 60% Protection to all remaining allies.";

	initSkill(enemyVerdictBoss2Skill,"Grand Finale",1,4,4,1,true);
	enemyVerdictBoss2Skill.hindertick = false;
	enemyVerdictBoss2Skill.atk_rate = 200;
	enemyVerdictBoss2Skill.splashrange = 5;
	enemyVerdictBoss2Skill.splashrate = 150;
	enemyVerdictBoss2Skill.defpierce = 40;
	enemyVerdictBoss2Skill.anti_fragile = 30;
	enemyVerdictBoss2Skill.effects = {
		{SkillEnemy,[](Fight &battle,char_bat &self,char_bat &targ){
			const auto splashed = battle.splashTargets(targ,self.sk.splashrange);
			const int dmg = dealSkillDamage(battle,self,targ);
			battle.noteDamage(targ,dmg,"physical");
			for(char_bat *nb : splashed){
				if(!nb->alive)continue;
				const int sdmg = battle.dealDamage(self,*nb,1,self.sk.splashrate,1,false,self.sk.defpierce);
				battle.noteDamage(*nb,sdmg,"physical","Splash");
			}
		},true},
		{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::fragile,self.sk.anti_fragile);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::atkrate,80);
			battle.noteEffect("30% Fragile & ATK scaled to 80% (4 rounds)",targ);
		}}
	};
	enemyVerdictBoss2Skill.descrip = "Immediately deals range-5 physical splash damage ignoring 40% DEF (200% primary, 150% splash) to one opponent; while active, all targetable opponents suffer 30% Fragile and their ATK scales to 80%.";

	initSkill(enemyVerdictBoss3Skill,"Epitaph Harvest",2,6,0,2,true);
	enemyVerdictBoss3Skill.silentime = 3;
	enemyVerdictBoss3Skill.effects = {{SkillAllEnemies,[](Fight &battle,char_bat &self,char_bat &targ){
		battle.addSkillStat_Timeonly(self,targ,&char_bat::wither,100,7,true);
		battle.addSkillStat_Timeonly(self,targ,&char_bat::silent,1,self.sk.silentime);
		const int dmg = battle.dealRawDamage(self,targ,2,targ.wither * 2.5,1,false);
		battle.noteDamage(targ,dmg,"arts");
		if(targ.alive)battle.noteEffect("100 Wither (7 rounds)",targ);
		if(targ.alive && targ.silent > 0)battle.noteEffect("3 rounds of silence",targ);
	}}};
	enemyVerdictBoss3Skill.descrip = "Applies 7 turns of 100 Wither and applies 3 turns of silence to all targetable opponents, then immediately deals arts damage equal to 250% of each target's current Wither to them. On revive, applies permanent 50 Wither to all opponents and permanent 23 Erode to caster. On defeat, removes all Wither from all opponents.";

	initSkill(enemyVerdictBoss4Skill,"Ember",0,6,0,6,true);
	enemyVerdictBoss4Skill.uphp = 555;
	enemyVerdictBoss4Skill.canCast = [](Fight &battle,const char_bat &self){
		return !battle.closestEmptyEnemySlots(self,1).empty() || battle.hasInjuredAllyOf(self);
	};
	enemyVerdictBoss4Skill.effects = {{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
		const int beforeSelf = self.hp;
		self.hp = min(cal_maxhp(self),self.hp + 700);
		const int selfHealed = self.hp - beforeSelf;
		const int summonCount = self.revive <= 1 ? 3 : 2;
		const auto slots = battle.closestEmptyEnemySlots(self,summonCount);
		if(!slots.empty()){
			const EnemyId pool2[5] = {Enemy5_1,Enemy5_3,EnemyObs1,EnemyObs2,EnemyVerdict4};
			const EnemyId pool1[5] = {EnemyObs1,EnemyObs2,EnemyObs4,EnemyVerdict4,EnemyVerdict3};
			const EnemyId pool0[5] = {EnemyObs4,EnemyObs5,EnemyVerdict1,EnemyVerdict3,EnemyVerdict5};
			EnemyId pool[5];
			const EnemyId *src = self.revive >= 2 ? pool2 : (self.revive == 1 ? pool1 : pool0);
			copy(src,src + 5,pool);
			random_shuffle(pool,pool + 5);
			string summoned;
			for(size_t i = 0;i < slots.size();i++){
				char_bat &added = battle.summonEnemyAt(slots[i],enemyCatalog[pool[i]]);
				syncKamuiSummonBuffs(battle,self,added);
				if(!summoned.empty())summoned += ", ";
				summoned += added.displayName();
			}
			battle.logSkill(self.displayName() + " used Ember: restored " + to_string(selfHealed)
				+ " HP to itself and summoned " + summoned + "!",1500);
			return;
		}
		battle.beginBatch(self.displayName() + " used Ember");
		battle.noteSelfHeal(selfHealed);
		for(char_bat *ally : battle.allLivingAlliesOf(self)){
			const int healed = healSkillTarget(battle,self,*ally);
			battle.noteEffect("restored " + to_string(healed) + " HP",*ally);
		}
		battle.endBatch();
	}}};
	const string furnaceTag = string(CLR_RED) + "[BOSS]" + CLR_ORANGE + "Furnace" + CLR_RESET + " " + CLR_ORANGE + "-RESURRECTION-" + CLR_RESET;
	const string rivenTag = string(CLR_RED) + "[BOSS]" + CLR_ORANGE + "Riven" + CLR_RESET + " " + CLR_ORANGE + "Pilgrimage" + CLR_RESET;
	enemyVerdictBoss4Skill.descrip = "Immediately restores 700 HP to caster, then summons up to 2 distinct monsters (up to 3 after first revive) into the empty or defeated formation slots closest to caster, or immediately restores 555 HP to all allies if no slot is available. On first revive, summons "
		+ furnaceTag + " into the closest available slot (or replaces the other ally with the lowest HP percentage), applies permanent +20% Max HP and StunResist to caster, and applies permanent +15% ATK to all allies (including future summons). On second revive, summons "
		+ rivenTag + " by the same rule, applies permanent +20% Max HP to caster, and applies permanent 20% Protection and +15% ATK to all allies (including future summons). On defeat, all remaining allies are defeated immediately.";

	initSkill(enemyVerdictBoss5Skill,"Violet Nocturne",0,6,4,6);
	enemyVerdictBoss5Skill.anti_fragile = 45;
	enemyVerdictBoss5Skill.anti_def_c = -70;
	enemyVerdictBoss5Skill.upatk_rate = 30;
	enemyVerdictBoss5Skill.effects = {
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::hidden,1,true);
		}},
		{SkillAllEnemiesIgnoreHide,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::fragile,self.sk.anti_fragile);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::updef_c,self.sk.anti_def_c);
			battle.noteEffect("45% Fragile & -70 DEF (4 rounds)",targ);
		}},
		{SkillAllAllies,[](Fight &battle,char_bat &self,char_bat &targ){
			battle.addSkillStat_Skillonly(self,targ,&char_bat::upatk_rate,self.sk.upatk_rate);
			battle.addSkillStat_Skillonly(self,targ,&char_bat::respierce,35);
			battle.noteEffect("+30% ATK & 35 Erode (4 rounds)",targ);
		}},
		{SkillSelf,[](Fight &battle,char_bat &self,char_bat &){
			battle.addSkillStat_Skillonly(self,self,&char_bat::splashrange,1,true);
			battle.noteSelf("Hide, range-1 splash (4 rounds)");
		}}
	};
	enemyVerdictBoss5Skill.descrip = "While active, caster gains Hide; while active, all opponents suffer 45% Fragile and lose 70 DEF; while active, all allies gain +30% ATK and 35 Erode; while active, caster gains range-1 splash normal attacks. Has permanent StunResist. On revive, immediately restores 6 SP to caster, applies permanent 20% Pierce to all allies, and applies permanent 15% Fragile to all opponents.";
}

/* Previous character catalog for reference.
void Characters_Starting(){
	player.lv = 1;
	player.exp = 0;
	player.gold = 30;
	player.name = "";
	player.per_sig = ""; 

	initCharacter(TravellerId,"Traveller",SwordKind,5,1,855,361,9,4835,F_S,weaponpin[SwordId],true);
	initCharacter(HitoriId,"Hitori",WandKind,6,2,1243,364,35,4447,Black_F,weaponpin[OldId],false);
	initCharacter(CesiumId,"CsOH",RifleKind,6,1,1939,299,5,3645,Bursting,weaponpin[ExusiaiId],true,3);
	weaponpin[ExusiaiId].sumhave = 1;
}
*/
static void Characters_Starting(){
	// Initialize default player state, playable character roster in charapin, and starting party.
	player = play{"","",1,0,30};
	player.stamina = player.maxstamina = 28 + player.lv * 2;

	initCharacter(TravellerId,"Traveller",SwordKind,5,1,137,46,12,1320,knight5Skill,nullptr,true);
	initCharacter(Knight6Id,"Yamada Ryo",SwordKind,6,1,144,58,14,1600,knight6Skill,weaponpin[TrainingSwordId],false);
	initCharacter(Wizard5Id,"Gotoh Hitori",WandKind,5,2,126,24,25,1010,wizard5Skill,weaponpin[WhitewoodWandId],false);
	initCharacter(Wizard6Id,"Mortis",WandKind,6,2,141,28,30,1160,wizard6Skill,weaponpin[WhitewoodWandId],false);
	initCharacter(Sniper5Id,"Kita Ikuyo",RifleKind,5,1,177,17,6,840,sniper5Skill,weaponpin[ServiceRifleId],false);
	initCharacter(Sniper6Id,"Lemuen",RifleKind,6,1,199,23,9,970,sniper6Skill,weaponpin[ServiceRifleId],false);
	initCharacter(Defender5Id,"Ijichi Nijika",ArmorKind,5,1,86,67,12,1690,defender5Skill,weaponpin[IronArmorId],false);
	initCharacter(Defender6Id,"Tsukimi Yachiyo",ArmorKind,6,1,99,72,16,2000,defender6Skill,weaponpin[IronArmorId],false);

	initCharacter(Knight5AltId,"Kaguya",SwordKind,5,1,145,40,11,1260,knight5AltSkill,weaponpin[TrainingSwordId],false);
	initCharacter(Knight6AltId,"Hikari",SwordKind,6,1,154,52,15,1510,knight6AltSkill,weaponpin[TrainingSwordId],false);
	initCharacter(Wizard5AltId,"Warfarin",WandKind,5,2,118,25,27,1060,wizard5AltSkill,weaponpin[WhitewoodWandId],false);
	initCharacter(Wizard6AltId,"Mostima",WandKind,6,2,153,25,31,1080,wizard6AltSkill,weaponpin[WhitewoodWandId],false);
	initCharacter(Sniper5AltId,"Oblivious",RifleKind,5,1,181,16,5,800,sniper5AltSkill,weaponpin[ServiceRifleId],false);
	initCharacter(Sniper6AltId,"Exusiai",RifleKind,6,1,211,17,6,870,sniper6AltSkill,weaponpin[ServiceRifleId],false);
	initCharacter(Defender5AltId,"Sakuzyo",ArmorKind,5,1,83,70,14,1620,defender5AltSkill,weaponpin[IronArmorId],false);
	initCharacter(Defender6AltId,"Sakoyori Iroha",ArmorKind,6,1,94,89,18,1800,defender6AltSkill,weaponpin[IronArmorId],false);

	initCharacter(Wizard6ThirdId,"Tairitsu",WandKind,6,2,149,26,31,1110,wizard6ThirdSkill,weaponpin[WhitewoodWandId],false);
	initCharacter(Defender5ThirdId,"Anon",ArmorKind,5,1,85,68,13,1650,defender5ThirdSkill,weaponpin[IronArmorId],false);

	initCharacter(Knight6ThirdId,"Lacrymira",SwordKind,6,1,161,48,16,1480,knight6ThirdSkill,weaponpin[TrainingSwordId],false);
	initCharacter(Sniper6ThirdId,"SynclariA",RifleKind,6,1,204,19,8,910,sniper6ThirdSkill,weaponpin[ServiceRifleId],false);
	initCharacter(Defender6ThirdId,"Fun_Strawberry",ArmorKind,6,1,96,80,19,1900,defender6ThirdSkill,weaponpin[IronArmorId],false);
	initCharacter(Wizard5ThirdId,"Psychedelic_Wave",WandKind,5,2,124,24,27,1030,wizard5ThirdSkill,weaponpin[WhitewoodWandId],false);
	initCharacter(Sniper5ThirdId,"Maya",RifleKind,5,1,179,16,6,820,sniper5ThirdSkill,weaponpin[ServiceRifleId],false);
	initCharacter(Knight5ThirdId,"Tomori",SwordKind,5,1,140,44,12,1340,knight5ThirdSkill,weaponpin[TrainingSwordId],false);
	initCharacter(Sniper6FourthId,"Nullity",RifleKind,6,1,205,18,8,905,sniper6FourthSkill,weaponpin[ServiceRifleId],false);
	initCharacter(Knight6FourthId,"Ijichi Seika",SwordKind,6,1,156,53,15,1550,knight6FourthSkill,weaponpin[TrainingSwordId],false);
	initCharacter(Defender6FourthId,"Gardens",ArmorKind,6,1,97,82,18,1860,defender6FourthSkill,weaponpin[IronArmorId],false);
	initCharacter(Wizard6FourthId,"Muelsyse",WandKind,6,2,148,30,30,1130,wizard6FourthSkill,weaponpin[WhitewoodWandId],false);

	for(weapon &item : weaponpin)item.sumhave = 0;
	playerteam = team{{&charapin[TravellerId],&Nullchar,&Nullchar,&Nullchar,&Nullchar},"Your Team"};
}

/* Previous shop catalog for reference.
void Shop_Starting(){
	wea(GunId,100,5,0);
	wea(NewId,250,8,1);
	wea(SniperId,350,15,2);
	wea(OldId,120,5,7);
	wea(GoodId,250,8,8);
	wea(WizardId,600,10,9);
	wea(StormId,1300,20,10);
	wea(SwordId,100,5,11);
	wea(SharpId,350,7,12);
	wea(KingId,700,10,13);
	wea(HeroId,1100,20,14);
	wea(WornId,100,5,15);
	wea(PlocieId,220,7,16);
	wea(MilitaryId,500,10,17);
	wea(ArmorId,900,15,18);
	wea(FutureId,1300,20,19);
}
*/
static void initMaterialShopItem(gameItemId id,int price){
	// Register a material/seed/tool entry in shopitempin at slot id.
	shopitempin[id] = shopthing{id,shopItem,price,id};
}

static void Shop_Starting(){
	// Populate weapon, character, and material shop catalogs.
	wea(GuardsLongswordId,150,0);
	wea(MistCrystalWandId,150,1);
	wea(PrecisionRifleId,165,2);
	wea(RivetedPlateId,165,3);
	wea(OathboundSwordId,410,4);
	wea(MorningStarWandId,420,5);
	wea(HawkeyeRifleId,460,6);
	wea(BulwarkPlateId,440,7);

	cha(Wizard5Id,220,8);
	cha(Sniper5Id,250,9);
	cha(Defender5Id,240,10);
	cha(Knight6Id,555,11);
	cha(Wizard6Id,565,12);
	cha(Sniper6Id,610,13);
	cha(Defender6Id,590,14);

	cha(Knight5AltId,240,15);
	cha(Wizard5AltId,230,16);
	cha(Sniper5AltId,250,17);
	cha(Defender5AltId,240,18);
	cha(Knight6AltId,565,19);
	cha(Wizard6AltId,590,20);
	cha(Sniper6AltId,610,21);
	cha(Defender6AltId,600,22);
	cha(Wizard6ThirdId,600,23);
	cha(Defender5ThirdId,250,24);
	cha(Knight6ThirdId,590,25);
	cha(Sniper6ThirdId,610,26);
	cha(Defender6ThirdId,600,27);
	cha(Wizard5ThirdId,240,28);
	cha(Sniper5ThirdId,250,29);
	cha(Knight5ThirdId,245,30);
	cha(Sniper6FourthId,610,31);
	cha(Knight6FourthId,595,32);
	cha(Defender6FourthId,600,33);
	cha(Wizard6FourthId,600,34);

	initMaterialShopItem(carrotSeedId,8);
	initMaterialShopItem(pumSeedId,20);
	initMaterialShopItem(axeId,35);
	initMaterialShopItem(pickaxeId,45);
}

/* Previous enemy catalog for reference.
char_bat Aoli[3],WTF[3],Greed[6],Violent[6],HCLO4,Pizza;
static void initEnemy(char_bat &enemy,const string &name,int mode,int atk,int def,int res,int hp,const skill &sk){
	enemy.name = name;
	enemy.mode = mode;
	enemy.atk = atk;
	enemy.def = def;
	enemy.res = res;
	enemy.hp = enemy.maxhp = hp;
	enemy.sk = sk;
	enemy.sp = 0;
	enemy.combo = enemy.targ = 1;
	enemy.upatk_c = enemy.upatk_rate = 0;
	enemy.updef_c = enemy.updef_rate = 0;
	enemy.upres_c = 0;
	enemy.stun = enemy.silent = enemy.weaken = enemy.inskill = 0;
	enemy.alive = true;
}

void Enemies_Starting(){
	initEnemy(Aoli[0],"Aoligei",1,5,1,1,10,Cure);

	initEnemy(WTF[0],"WTF",1,10,5,10,20,Charge);
	WTF[0].sp = 1;

	initEnemy(Greed[0],"Greedy Monster",1,5,10,30,25,Charge);
	Greed[0].sp = 5;

	initEnemy(Violent[0],"Violent Monster",1,25,0,5,15,Bursting);
	Violent[0].sp = 2;

	initEnemy(HCLO4,"HCLO4",2,35,10,75,15,Target);
	HCLO4.upatk_rate = 50;
	HCLO4.targ = 2;
	HCLO4.sp = HCLO4.sk.firsp + 5;
	HCLO4.weaken = -30;

	initEnemy(Pizza,"Pizza Hut",1,1,10,60,514,Cure);
	Pizza.upatk_c = 1;
	Pizza.upatk_rate = 50;
	Pizza.targ = 2;
	Pizza.updef_c = 50;
	Pizza.updef_rate = 900;
	Pizza.upres_c = 30;
	Pizza.sp = Pizza.sk.firsp;
	Pizza.combo = 2;
	Pizza.weaken = 50;
}
*/
char_bat enemyCatalog[EnemyCount];
static const skill noEnemySkill{"",0,-1,0,0};

static void initEnemy(EnemyId id,const string &name,int mode,int atk,int def,int res,int hp,const skill &sk = noEnemySkill,int combo = 1,int revive = 0){
	// Populate an enemy template in enemyCatalog[id].
	// mode: normal-attack type (1=physical, 2=arts); combo: normal-attack hits; revive: extra lives with full heal & cleanse.
	char_bat &enemy = enemyCatalog[id];
	enemy = char_bat{};
	enemy.name = name;
	enemy.mode = mode;
	enemy.atk = atk;
	enemy.def = def;
	enemy.res = res;
	enemy.hp = enemy.maxhp = hp;
	enemy.sk = sk;
	enemy.sp = sk.firsp;
	enemy.combo = combo;
	enemy.revive = revive;
	enemy.targ = 1;
	enemy.alive = true;
}

static void Enemies_Starting(){
	// Register all mine and Observatory enemy templates into enemyCatalog.
	initEnemy(Enemy1_1,"Dust Crawler",1,105,22,6,230);
	initEnemy(Enemy1_2,"Rust Sentry",1,135,32,10,370);
	initEnemy(Enemy1Boss,"[BOSS]Rustjaw",1,135,32,10,370,enemy1BossSkill);

	initEnemy(Enemy2_1,"Fang Stalker",1,130,40,12,550,noEnemySkill,2);
	initEnemy(Enemy2_2,"Spark Wisp",2,170,32,18,510);
	initEnemy(Enemy2_3,"Iron Guard",1,190,125,8,920);
	initEnemy(Enemy2Boss,"[BOSS]Rampart",1,190,125,8,920,enemy2BossSkill);

	initEnemy(Enemy3_1,"Slate Scout",1,105,50,10,590,noEnemySkill,3);
	initEnemy(Enemy3_2,"Ash Acolyte",2,185,45,55,750,enemy32Skill);
	initEnemy(Enemy3_3,"Wallbreaker",1,218,105,15,850);
	initEnemy(Enemy3_4,"Granite Guard",1,188,215,10,1350);
	initEnemy(Enemy3Boss,"[BOSS]Gravemaw",1,188,230,20,1350,enemy3BossSkill);

	initEnemy(Enemy4_1,"Ember Adept",2,190,60,75,960,enemy41Skill);
	initEnemy(Enemy4_2,"Cinder Hound",1,130,95,15,1080,noEnemySkill,3);
	initEnemy(Enemy4_3,"Forge Sentry",1,175,280,10,1250);
	initEnemy(Enemy4_4,"[BOSS]Furnace",2,220,47,97,2350,enemy44Skill);

	initEnemy(Enemy5_1,"Abyss Priest",2,199,65,90,1180,enemy51Skill);
	initEnemy(Enemy5_2,"Rift Hunter",1,150,115,35,1250,enemy52Skill,4);
	initEnemy(Enemy5_3,"Onyx Sentry",1,185,350,10,1380,enemy53Skill);
	initEnemy(Enemy5_4,"Void Vanguard",1,215,210,55,1800,enemy54Skill);
	initEnemy(Enemy5_5,"[BOSS]Voidroot",1,244,275,70,3700,enemy55Skill);

	initEnemy(EnemyObs1,"Dantalion",1,240,510,17,2500,enemyObs1Skill);
	initEnemy(EnemyObs2,"Astaroth",2,210,67,92,2500,enemyObs2Skill);
	initEnemy(EnemyObs3,"Eligos",1,210,104,38,2500,enemyObs3Skill,1,1);
	initEnemy(EnemyObs4,"Distorted Shadow",2,210,315,75,1700,enemyObs4Skill);
	initEnemy(EnemyObs5,"Purified Hunter",1,160,136,42,2000,enemyObs5Skill,4);
	initEnemy(EnemyObsBoss1,"[BOSS]Metallica",1,300,799,0,3500,enemyObsBoss1Skill,1,1);
	initEnemy(EnemyObsBoss2,"[BOSS]Furnace -RESURRECTION-",2,300,0,170,3500,enemyObsBoss2Skill,1,1);
	initEnemy(EnemyObsBoss3,"[BOSS]#1f1e33",1,200,411,68,6500,enemyObsBoss3Skill,1,1);
	initEnemy(EnemyObsBoss4,"[BOSS]Designant.",1,300,368,51,2100,enemyObsBoss4Skill,1,2);
	initEnemy(EnemyObsBoss5,"[BOSS]Riven Pilgrimage",2,250,107,14,4000,enemyObsBoss5Skill,1,1);
	initEnemy(EnemyObsBoss6,"[BOSS]Destr0yer",1,350,309,50,4500,enemyObsBoss6Skill,1,2);

	initEnemy(EnemyVerdict1,"Darkness Ambusher",1,400,95,7,2800,enemyVerdict1Skill);
	enemyCatalog[EnemyVerdict1].selectTargets = [](const char_bat &self,const char_bat targets[],int size){
		vector<int> order;
		for(int i = 0;i < size;i++){
			if(!targets[i].alive)continue;
			if(targets[i].hidden > 0 && self.anti_hide <= 0)continue;
			order.push_back(i);
		}
		sort(order.begin(),order.end(),[&](int a,int b){
			if(targets[a].hp != targets[b].hp)return targets[a].hp < targets[b].hp;
			return targets[a].mockery > targets[b].mockery;
		});
		for(size_t i = 0;i < order.size();){
			size_t j = i + 1;
			while(j < order.size() && targets[order[j]].hp == targets[order[i]].hp
				&& targets[order[j]].mockery == targets[order[i]].mockery)j++;
			random_shuffle(order.begin() + i,order.begin() + j);
			i = j;
		}
		return order;
	};

	initEnemy(EnemyVerdict2,"Death Dominator",2,70,110,74,1300,enemyVerdict2Skill,1,1);
	initEnemy(EnemyVerdict3,"Thunder and Lightning",2,170,170,130,3300,enemyVerdict3Skill);
	initEnemy(EnemyVerdict4,"Burning Worshipper",1,137,235,62,3400,enemyVerdict4Skill,2);

	initEnemy(EnemyVerdict5,"Airstrike Harbinger",1,196,588,29,3000,enemyVerdict5Skill);
	enemyCatalog[EnemyVerdict5].splashrange = 1;
	enemyCatalog[EnemyVerdict5].splashMainrate = 150;

	initEnemy(EnemyVerdictBoss1,"[BOSS]Dazzling Highlight",2,170,41,12,4500,enemyVerdictBoss1Skill,1,1);
	enemyCatalog[EnemyVerdictBoss1].reviveffect.push([](Fight &battle,char_bat &self){
		for(char_bat *ally : battle.allLivingAlliesOf(self)){
			if(!ally->sk.effects.empty() && ally->sp < ally->sk.needsp && (!ally->inskill || ally->sk.hindertick)){
				ally->sp = min(ally->sk.needsp,ally->sp + 20);
			}
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::upatk_rate,30,PERMANENT_TURNS,true);
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::updef_c,30,PERMANENT_TURNS,true);
		}
		battle.noteRevive(self.displayName() + "'s encore granted all allies +20 SP, permanent +30% ATK, and permanent +30 DEF!");
	});
	enemyCatalog[EnemyVerdictBoss1].deathEffect.push_back([](Fight &battle,char_bat &self){
		const auto allies = battle.allLivingAlliesOf(self);
		if(allies.empty())return;
		for(char_bat *ally : allies){
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::upatk_rate,150,PERMANENT_TURNS,true);
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::combo,1,PERMANENT_TURNS,true);
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::protection,60,PERMANENT_TURNS,true);
		}
		battle.noteRevive(self.displayName() + "'s curtain call granted all remaining allies permanent +150% ATK, +1 Combo, and 60% Protection!");
	});

	initEnemy(EnemyVerdictBoss2,"[BOSS]Fireworks",1,196,1024,31,7700,enemyVerdictBoss2Skill);
	enemyCatalog[EnemyVerdictBoss2].splashrange = 1;
	enemyCatalog[EnemyVerdictBoss2].splashMainrate = 150;

	initEnemy(EnemyVerdictBoss3,"[BOSS]The Gravekeeper",2,214,186,107,3000,enemyVerdictBoss3Skill,1,1);
	enemyCatalog[EnemyVerdictBoss3].reviveffect.push([](Fight &battle,char_bat &self){
		for(char_bat *op : battle.allLivingOpponentsOf(self)){
			battle.addSkillStat_Timeonly(self,*op,&char_bat::wither,50,PERMANENT_TURNS,true);
		}
		battle.addSkillStat_Timeonly(self,self,&char_bat::respierce,23,PERMANENT_TURNS,true);
		battle.noteRevive(self.displayName() + " inflicted permanent 50 Wither on all opponents and gained permanent 23 Erode!");
	});
	enemyCatalog[EnemyVerdictBoss3].deathEffect.push_back([](Fight &battle,char_bat &self){
		bool clearedAny = false;
		for(char_bat *op : battle.allLivingOpponentsOf(self)){
			if(battle.RemoveStat(*op,&char_bat::wither))clearedAny = true;
		}
		if(clearedAny)battle.noteRevive(self.displayName() + " fell: all Wither effects on your team were cleansed!");
	});

	initEnemy(EnemyVerdictBoss4,"[BOSS]Kamui",4,225,414,57,3700,enemyVerdictBoss4Skill,1,2);
	enemyCatalog[EnemyVerdictBoss4].targ = 2;
	enemyCatalog[EnemyVerdictBoss4].allowrepeatatk = 1;
	auto kamuiReviveSummon = [](Fight &battle,char_bat &self,EnemyId bossId){
		const auto emptySlots = battle.closestEmptyEnemySlots(self,1);
		const int slot = !emptySlots.empty() ? emptySlots[0] : battle.lowestHpRatioOtherEnemySlot(self);
		if(slot < 0)return string();
		const string replaced = emptySlots.empty() ? battle.enemyAt(slot).displayName() : "";
		char_bat &added = battle.summonEnemyAt(slot,enemyCatalog[bossId]);
		syncKamuiSummonBuffs(battle,self,added);
		if(!replaced.empty())return "replaced " + replaced + " with " + added.displayName();
		return "summoned " + added.displayName();
	};
	enemyCatalog[EnemyVerdictBoss4].reviveffect.push([kamuiReviveSummon](Fight &battle,char_bat &self){
		for(char_bat *ally : battle.allLivingAlliesOf(self)){
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::upatk_rate,15,PERMANENT_TURNS,true);
		}
		battle.addSkillStat_Timeonly(self,self,&char_bat::upmaxhp_rate,20,PERMANENT_TURNS,true);
		battle.addSkillStat_Timeonly(self,self,&char_bat::stunresist,1,PERMANENT_TURNS,true);
		const string act = kamuiReviveSummon(battle,self,EnemyObsBoss2);
		battle.noteRevive(self.displayName() + " " + (act.empty() ? "" : act + ", ")
			+ "gained permanent +20% Max HP and StunResist, upgraded Ember to 3 summons, and granted all allies permanent +15% ATK!");
	});
	enemyCatalog[EnemyVerdictBoss4].reviveffect.push([kamuiReviveSummon](Fight &battle,char_bat &self){
		for(char_bat *ally : battle.allLivingAlliesOf(self)){
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::upatk_rate,15,PERMANENT_TURNS,true);
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::protection,20,PERMANENT_TURNS,true);
		}
		battle.addSkillStat_Timeonly(self,self,&char_bat::upmaxhp_rate,20,PERMANENT_TURNS,true);
		const string act = kamuiReviveSummon(battle,self,EnemyObsBoss5);
		battle.noteRevive(self.displayName() + " " + (act.empty() ? "" : act + ", ")
			+ "gained permanent +20% Max HP, and granted all allies permanent 20% Protection and +15% ATK!");
	});
	enemyCatalog[EnemyVerdictBoss4].deathEffect.push_back([](Fight &battle,char_bat &self){
		if(battle.allLivingAlliesOf(self).empty())return;
		battle.wipeEnemySide();
		battle.noteRevive(self.displayName() + " collapsed, taking all remaining enemies down with it!");
	});

	initEnemy(EnemyVerdictBoss5,"[BOSS]Viola",2,247,340,92,2400,enemyVerdictBoss5Skill,1,1);
	enemyCatalog[EnemyVerdictBoss5].stunresist = 1;
	enemyCatalog[EnemyVerdictBoss5].reviveffect.push([](Fight &battle,char_bat &self){
		if(!self.sk.effects.empty() && self.sp < self.sk.needsp && (!self.inskill || self.sk.hindertick)){
			self.sp = min(self.sk.needsp,self.sp + 6);
		}
		for(char_bat *ally : battle.allLivingAlliesOf(self)){
			battle.addSkillStat_Timeonly(self,*ally,&char_bat::defpierce,20,PERMANENT_TURNS,true);
		}
		for(char_bat *op : battle.allLivingOpponentsOf(self)){
			battle.addSkillStat_Timeonly(self,*op,&char_bat::fragile,15,PERMANENT_TURNS,false);
		}
		battle.noteRevive(self.displayName() + " restored 6 SP, granted all allies permanent 20% Pierce, and inflicted permanent 15% Fragile on all opponents!");
	});
}

void Loading(){
	// Initialize RNG and load all game data tables (skills, gear, roster, shops, enemies, maps, tasks) in dependency order.
	srand(time(NULL));
	frameprintf("Loading Skills......");
	drawframe();
	Skills_Starting();
	clearScreen();
	frameprintf("Loading Weapons......");
	drawframe();
	Weapons_Starting();
	items_starting();
	clearScreen(); 
	frameprintf("Loading Characters......");
	drawframe();
	Characters_Starting();
	clearScreen(); 
	frameprintf("Loading Shops......");
	drawframe();
	Shop_Starting();
	clearScreen();
	frameprintf("Loading Enemies......");
	drawframe();
	Enemies_Starting();
	clearScreen();
	frameprintf("Loading Areas......");
	drawframe();
	map_starting();
	clearScreen();
	frameprintf("Loading Tasks......");
	drawframe();
	tasks_starting();
	clearScreen(); 
	linepreep("Load Complete",1000);
	clearScreen(); 
}

static const char* HOME[] = {
    "################",
    "#B............$#",
    "#..............#",
    "#&............U#",
    "#..............#",//neibormap:down:farm
    "#..............#",
    "#..............#",
    "#######P########",
};

static const char* FARM[] = {
    "###########P############",
    "#......................#",
    "#..~~~....~~~..........#",
    "#..~~~....~~~..........#",
    "#......................#",
    "#..~~~....~~~..........#",//neibormap:up:home right:forest
    "#..~~~....~~~..........P",
    "#......................#",
    "#......................#",
    "#......................#",
    "#......................#",
    "########################",
};

static const char* FOREST[] = {
    "########################",
    "#..T..R......T.....T...#",
    "#......T.........R.....#",
    "#..R.............T.....#",
    "#......................#",
    "#...T.........R........#",//neibormap:left:farm right:mine_floor1
    "P......................#",
    "#.....T.......T........#",
    "#..........R...........#",
    "#.T.............T...R..#",
    "#.....&................P",
    "########################",
};

static constexpr int mineRows = 21;
static constexpr int mineColumns = 28;
static constexpr int mineMiddleRow = mineRows / 2;

static const char* MINE1[mineRows] = {
    "############################",
    "#..........................#",
    "#..........................#",
    "#................M.........#",
    "#......@...................#",
    "#..........................#",
    "#........................M.#",
    "#...........M..............#",
    "#..........................#",
    "#....M.....................#",
    "P..........................!",
    "#..................@.......#",
    "#..........................#",
    "#...........M..............#",
    "#..........................#",
    "#..........................#",
    "#......................M...#",
    "#........@.................#",
    "#...M...........M..........#",
    "#..........................#",
    "############################",
};

static const char* MINE2[mineRows] = {
    "############################",
    "#..........................#",
    "#..................M.....M.#",
    "#.......@..................#",
    "#..........................#",
    "#..........................#",
    "#...M......................#",
    "#.....................@....#",
    "#..........................#",
    "#.............M............#",
    "P..........................!",
    "#..........................#",
    "#.....................M....#",
    "#....@.....................#",
    "#..........................#",
    "#..........................#",
    "#..........M...............#",
    "#................@.........#",
    "#.M.....................M..#",
    "#..........................#",
    "############################",
};

static const char* MINE3[mineRows] = {
    "############################",
    "#..........................#",
    "#.M.....M..................#",
    "#..........................#",
    "#...............@..........#",
    "#.......................M..#",
    "#..........................#",
    "#....@.....................#",
    "#..........................#",
    "#.............M............#",
    "P..........................!",
    "#..........................#",
    "#......M...............@...#",
    "#..........................#",
    "#..........................#",
    "#.................M........#",
    "#..........................#",
    "#...........@..............#",
    "#.M.....................M..#",
    "#..........................#",
    "############################",
};

static const char* MINE4[mineRows] = {
    "############################",
    "#..........................#",
    "#...............M..........#",
    "#..........................#",
    "#....@.....................#",
    "#..........................#",
    "#.......................M..#",
    "#............M.............#",
    "#..................@.......#",
    "#.......M..................#",
    "P..........................!",
    "#..........................#",
    "#..............M...........#",
    "#........@...........M.....#",
    "#..........................#",
    "#..........................#",
    "#...M......................#",
    "#..........................#",
    "#.............M........@...#",
    "#..........................#",
    "############################",
};

static const char* MINE5[mineRows] = {
    "############################",
    "#..........................#",
    "#.M......@..........M......#",
    "#..........................#",
    "#..........................#",
    "#..........................#",
    "#.....##M....##.....##.....#",
    "#.....##.....##.....##.....#",
    "#...............M...@......#",
    "#..........................#",
    "P..........................!",
    "#..........................#",
    "#.......................M..#",
    "#....@##.....##.....##.....#",
    "#.....##.....##.....##.....#",
    "#.........M................#",
    "#..........................#",
    "#..........................#",
    "#....M............@......M.#",
    "#&.........................#",
    "#######################P####",
};

static const char* OBSERVATORY[14] = {
    "#########################",
    "#P#######################",
    "#.....................@.#",
    "#######################.#",
    "#######################.#",
    "#.@...................@.#",
    "#.#######################",
    "#.#######################",
    "#.@...................@.#",
    "#######################.#",
    "#######################.#",
    "!.......................#",
    "#########################",
    "#########################"
};

static const char* VERDICT[16] = {
    "#########################",
    "P..........#............#",
    "#..........#............#",
    "#..#########.#########..#",
    "#..#########@#########..#",
    "#..##...............##..#",
    "#..##...............##..#",
    "#..##.......@.......##..#",
    "#..#########.#########..#",
    "#..##...............##..#",
    "#..##.......@.......##..#",
    "#..##......#.#......##..#",
    "#..#########!#########..#",
    "#..###################..#",
    "#..@.................@..#",
    "#########################"
};

struct MineEncounter{
	vector<EnemyId> enemies;
	settle award;
	string title;
	int order = 0;
};

static settle RepeatableMineAward(int gold,int exp){
	// Create a mine reward that pays gold/exp on first clear and 1/5 on repeat clears.
	return settle(gold / 5,exp / 5,gold,exp);
}

// Ordinary encounters follow the row order of '@'. '!' uses the last encounter.
static const vector<MineEncounter> mineEncounters[] = {
	{
		{{Enemy1_1},RepeatableMineAward(120,40)},
		{{Enemy1_2},RepeatableMineAward(165,50)},
		{{Enemy1_1,Enemy1_2},RepeatableMineAward(235,60)},
		{{Enemy1_1,Enemy1_1,Enemy1Boss},{0,0,290,320}},
	},
	{
		{{Enemy2_1,Enemy2_2},RepeatableMineAward(365,90)},
		{{Enemy2_2,Enemy2_3},RepeatableMineAward(405,110)},
		{{Enemy2_1,Enemy2_3},RepeatableMineAward(435,120)},
		{{Enemy2_2,Enemy2_1,Enemy2_2},RepeatableMineAward(465,130)},
		{{Enemy2_2,Enemy2_1,Enemy2Boss},{0,0,580,1100}},
	},
	{
		{{Enemy3_1,Enemy3_3,Enemy3_1},RepeatableMineAward(390,140)},
		{{Enemy3_2,Enemy3_4},RepeatableMineAward(430,160)},
		{{Enemy3_3,Enemy3_1,Enemy3_3},RepeatableMineAward(465,180)},
		{{Enemy3_2,Enemy3_4,Enemy3_3},RepeatableMineAward(500,200)},
		{{Enemy3_2,Enemy3_1,Enemy3_3,Enemy3Boss},{0,0,620,2000}},
	},
	{
		{{Enemy4_1,Enemy4_2,Enemy4_1},RepeatableMineAward(440,210)},
		{{Enemy4_2,Enemy4_3,Enemy4_2},RepeatableMineAward(495,230)},
		{{Enemy4_1,Enemy4_3,Enemy4_1,Enemy4_2},RepeatableMineAward(530,260)},
		{{Enemy4_2,Enemy4_3,Enemy4_2,Enemy4_1},RepeatableMineAward(565,290)},
		{{Enemy4_1,Enemy4_2,Enemy4_3,Enemy4_4},{0,0,715,3250}},
	},
	{
		{{Enemy5_1,Enemy5_3,Enemy5_2},RepeatableMineAward(515,310)},
		{{Enemy5_2,Enemy5_3,Enemy5_2},RepeatableMineAward(570,350)},
		{{Enemy5_1,Enemy5_3,Enemy5_1,Enemy5_2},RepeatableMineAward(620,400)},
		{{Enemy5_1,Enemy5_3,Enemy5_2,Enemy5_4},RepeatableMineAward(660,450)},
		{{Enemy5_1,Enemy5_2,Enemy5_3,Enemy5_5},{0,0,820,6250}},
	},
};

// Row-major order of '@' in OBSERVATORY; row 5 is walked right-to-left, so [5][2] is stage 3 and [5][22] is stage 2.
static const vector<MineEncounter> observatoryEncounters = {
	{{EnemyObs1,Enemy5_3,EnemyObs1,Enemy5_4,EnemyObsBoss1},RepeatableMineAward(900,500),"In Chaos"},
	{{EnemyObs5,EnemyObs3,Enemy5_4,EnemyObs3,EnemyObsBoss3},RepeatableMineAward(1000,600),"Lament Rain",3},
	{{Enemy5_2,EnemyObs2,Enemy5_1,EnemyObs2,EnemyObsBoss2},RepeatableMineAward(950,550),"Tojita Sekai",2},
	{{Enemy4_4,EnemyObs4,EnemyObs2,Enemy5_3,EnemyObsBoss4},RepeatableMineAward(1050,650),"Glitched Universe"},
	{{EnemyObs4,Enemy5_1,Enemy5_2,EnemyObs1,EnemyObsBoss5},RepeatableMineAward(1100,700),"Melodiniq Codex"},
	{{Enemy5_5,EnemyObs4,EnemyObs5,EnemyObs3,EnemyObsBoss6},{0,0,1500,10000},"Abyssgazer"},
};

// Row-major order of '@' in VERDICT; spiral walking order from [1][0] visits [14][3] (1) -> [14][21] (2) -> [4][12] (3) -> [7][12] (4) -> [10][12] (5) -> [12][12] (6).
static const vector<MineEncounter> verdictEncounters = {
	{{EnemyVerdict4,EnemyVerdict4,EnemyVerdictBoss1,EnemyVerdict4,EnemyVerdict4},RepeatableMineAward(1000,600),"Neon Kingdom",3},
	{{EnemyVerdict1,EnemyVerdict3,EnemyVerdictBoss5,EnemyVerdict5,EnemyObs4},RepeatableMineAward(1050,650),"Great Days",4},
	{{EnemyVerdict1,EnemyVerdict3,EnemyObsBoss6,EnemyVerdict5,EnemyObs4},RepeatableMineAward(1100,700),"AXION Crisis",5},
	{{EnemyVerdictBoss3,EnemyVerdict2,EnemyVerdict3,EnemyObs4,EnemyVerdict2},RepeatableMineAward(900,500),"The Gravekeeper of a Dead Tree",1},
	{{EnemyVerdict5,EnemyVerdict1,EnemyVerdictBoss2,EnemyVerdict1,EnemyVerdict5},RepeatableMineAward(950,550),"Cataclysm Cry",2},
	{{EnemyVerdictBoss4},{0,0,1500,10000},"The EmpError",6},
};

static void InitMap(mapcnt id,const string &name,int sizx,int sizy,
	const vector<pair<int,mapcnt>> &neighbors,string bgmname){
	// Initialize metadata for world[id].
	// sizx/sizy: row and column counts; neighbors: {directionCode, mapId} HUD links; bgmname: audio file stem.
	gamemap &map = world[static_cast<int>(id)];
	assert(sizx >= 0 && static_cast<size_t>(sizx) <= sizeof(map.content) / sizeof(map.content[0]));
	assert(sizy >= 0 && static_cast<size_t>(sizy) <= sizeof(map.content[0]) / sizeof(map.content[0][0]));
	map.name = name,map.sizx = sizx,map.sizy = sizy;
	map.neighborMap = neighbors;
	map.id = id,map.bgmname = bgmname;
}

struct MapTileCounts{
	size_t farms=0,resources=0,portals=0,challenges=0,teleports=0;
};

static portal *InitPortal(MapTileCounts &used){
	// Allocate and zero-initialize the next portal slot from the global portals pool.
	// used: running pool allocation counters shared across all maps.
	assert(used.portals < sizeof(portals) / sizeof(portals[0]));
	portal &gate = portals[used.portals++];
	gate = portal{truefunc,nullptr,""};
	return &gate;
}

static void InitMineEncounter(land &tile,const MineEncounter &encounter,bool final,MapTileCounts &used,const string &fallbackTitle,int defaultOrder){
	// Bind a battle encounter from mineChallenges to a map tile and wire its clear hook.
	// final: true for a floor's '!' boss tile (attaches an exit portal); used: pool counters; fallbackTitle: label used when encounter.title is empty; defaultOrder: display order when encounter.order is 0.
	assert(used.challenges < mineChallengeCount);
	challenge *stage = &mineChallenges[used.challenges++];
	tile.type = monsterId;
	tile.challx = stage;
	*stage = challenge{};
	stage->enemies = encounter.enemies;
	stage->title = !encounter.title.empty() ? encounter.title : fallbackTitle;
	stage->order = encounter.order ? encounter.order : defaultOrder;
	if(final)stage->port = InitPortal(used);
	stage->award = encounter.award;
	stage->award.extraif = [stage]{return !stage->cleared;};
	stage->award.extrado = [stage]{stage->cleared = true;};
}

static gamemap &ApplyMapLayout(mapcnt id,const char *const layout[],MapTileCounts &used,
	const vector<MineEncounter> *encounters = nullptr){
	// Parse an ASCII layout grid into world[id].content tiles and allocate linked tile objects.
	// used: global pool counters; encounters: encounter list consumed by '@' and '!' tiles (nullptr for non-combat maps).
	gamemap &map = world[static_cast<int>(id)];
	size_t ordinary = 0;
	bool hasFinal = false;
	for(int x = 0;x < map.sizx;x++){
		assert(strlen(layout[x]) == static_cast<size_t>(map.sizy));
		for(int y = 0;y < map.sizy;y++){
			land &tile = map.content[x][y];
			tile = land{};
			tile.belong = id;
			tile.locationX = x;
			tile.locationY = y;
			const char symbol = layout[x][y];
			switch(symbol){
				case '#':tile.type = wallId;break;
				case '.':tile.type = wayid;break;
				case 'B':tile.type = bedId;break;
				case '$':tile.type = shopId;break;
				case 'U':tile.type = taskId;break;
				case '&':
					assert(used.teleports < teleportCircleCount);
					tile.type = teleportId;
					tile.telepx = &teleportCircles[used.teleports++];
					*tile.telepx = teleportCircle{id == mapcnt::homeId};
					break;
				case 'x':
				case '~':
					assert(used.farms < farmlandCount);
					tile.type = farmId;
					tile.farmx = &farmland[used.farms++];
					break;
				case 'T':
				case 'R':
				case 'M':
					assert(used.resources < sizeof(resland) / sizeof(resland[0]));
					tile.type = resId;
					tile.resx = &resland[used.resources++];
					*tile.resx = resource{static_cast<short>(symbol == 'T' ? 0 : symbol == 'R' ? 1 : 2)};
					break;
				case 'P':
					tile.type = portalId;
					tile.portx = InitPortal(used);
					break;
				case '@':
					assert(encounters && ordinary + 1 < encounters->size());
					InitMineEncounter(tile,(*encounters)[ordinary],false,used,"Stage " + to_string(ordinary + 1),static_cast<int>(ordinary + 1));
					ordinary++;
					break;
				case '!':
					assert(encounters && !encounters->empty() && !hasFinal);
					InitMineEncounter(tile,encounters->back(),true,used,"Final Challenge",static_cast<int>(encounters->size()));
					hasFinal = true;
					break;
				default:assert(false && "Unknown map tile");break;
			}
		}
	}
	assert(!encounters || (hasFinal && ordinary + 1 == encounters->size()));
	return map;
}

static void SinglewayPortals(land &first,land &second,const funcbool &unlockif = truefunc,const string &unlockDesc = ""){
	// Connect a one-way portal from first to second; boss monster tiles also require their encounter to be cleared.
	// unlockif: predicate that must return true to allow travel; unlockDesc: message shown when interacting while locked.
	if(first.type == portalId){
		*first.portx = portal{unlockif,&second,unlockDesc};
		return;
	}
	assert(first.type == monsterId && first.challx && first.challx->port);
	challenge *stage = first.challx;
	*stage->port = portal{[stage,unlockif]{return stage->cleared && (!unlockif || unlockif());},&second,unlockDesc};
}

static void LinkPortals(land &first,land &second){
	// Connect two portal tiles bidirectionally with no extra unlock condition.
	SinglewayPortals(first,second);SinglewayPortals(second,first);
}

static const char* minemusic[5]={"renegade","lettergaldr","panopticon","icecold","wakingshadows"};

static bool mineFinalCleared(mapcnt id){
	// Return true if the boss encounter at the right exit of mine floor id has been cleared.
	const land &tile = world[static_cast<int>(id)].content[mineMiddleRow][mineColumns - 1];
	return tile.type == monsterId && tile.challx && tile.challx->cleared;
}

static void map_starting(){
	// Build all world maps, wire inter-map portals/unlock rules, and place the player at the Home spawn.
	InitMap(mapcnt::homeId,"Home",sizeof(HOME) / sizeof(HOME[0]),strlen(HOME[0]),{{4,mapcnt::farmId}},"altale");
	InitMap(mapcnt::farmId,"Farm",sizeof(FARM) / sizeof(FARM[0]),strlen(FARM[0]),{{2,mapcnt::homeId},{3,mapcnt::ForestId}},"excalibur");
	InitMap(mapcnt::ForestId,"Forest",sizeof(FOREST) / sizeof(FOREST[0]),strlen(FOREST[0]),{{1,mapcnt::farmId},{3,mapcnt::Mine1Id}},"flamefrost");
	MapTileCounts used;
	gamemap &home = ApplyMapLayout(mapcnt::homeId,HOME,used);
	gamemap &farmMap = ApplyMapLayout(mapcnt::farmId,FARM,used);
	gamemap &forest = ApplyMapLayout(mapcnt::ForestId,FOREST,used);

	LinkPortals(home.content[7][7],farmMap.content[0][11]);
	SinglewayPortals(farmMap.content[6][23],forest.content[6][0],[]{return alltasks[GoldTask].accepted;},
		"Turn in the \"Save 150 Gold\" task at the Task Station to unlock the Forest.");
	SinglewayPortals(forest.content[6][0],farmMap.content[6][23]);

	const char *const *const mineLayouts[] = {MINE1,MINE2,MINE3,MINE4,MINE5};
	const int floorCount = sizeof(mineLayouts) / sizeof(mineLayouts[0]);
	land &forestEntrance = forest.content[10][23];
	gamemap *previous = nullptr;
	for(int i = 0;i < floorCount;i++){
		const int index = static_cast<int>(mapcnt::Mine1Id) + i;
		const mapcnt id = static_cast<mapcnt>(index);
		const mapcnt left = static_cast<mapcnt>(index - 1);
		vector<pair<int,mapcnt>> neighbors = {{1,left}};
		if(i < floorCount - 1)neighbors.push_back({3,static_cast<mapcnt>(index + 1)});
		if(id == mapcnt::Mine5Id){
			neighbors.push_back({3,mapcnt::VerdictId});
			neighbors.push_back({4,mapcnt::ObservatoryId});
		}
		InitMap(id,"Mine "+to_string(i + 1),mineRows,mineColumns,neighbors,minemusic[i]);
		gamemap &floor = ApplyMapLayout(id,mineLayouts[i],used,&mineEncounters[i]);
		land &entrance = floor.content[mineMiddleRow][0];
		if(previous)LinkPortals(previous->content[mineMiddleRow][mineColumns - 1],entrance);
		else{
			SinglewayPortals(entrance,forestEntrance);
			SinglewayPortals(forestEntrance,entrance,miningSuppliesAccepted,
				"Turn in the \"Gather Mining Supplies\" task at the Task Station to unlock the Mine.");
		}
		previous = &floor;
	}

	InitMap(mapcnt::ObservatoryId,"Observatory Abyss",sizeof(OBSERVATORY) / sizeof(OBSERVATORY[0]),
		strlen(OBSERVATORY[0]),{{2,mapcnt::Mine5Id}},"observatory");
	gamemap &observatory = ApplyMapLayout(mapcnt::ObservatoryId,OBSERVATORY,used,&observatoryEncounters);
	gamemap &mine5 = world[static_cast<int>(mapcnt::Mine5Id)];
	SinglewayPortals(mine5.content[20][23],observatory.content[1][1],[]{return mineFinalCleared(mapcnt::Mine5Id);},
		"Defeat the boss on Mine 5 to unlock the portal to Observatory Abyss.");
	SinglewayPortals(observatory.content[1][1],mine5.content[20][23]);
	SinglewayPortals(observatory.content[11][0],mine5.content[20][23]);

	InitMap(mapcnt::VerdictId,"Verdict Eclipse",sizeof(VERDICT) / sizeof(VERDICT[0]),
		strlen(VERDICT[0]),{{1,mapcnt::Mine5Id}},"verdict");
	gamemap &verdict = ApplyMapLayout(mapcnt::VerdictId,VERDICT,used,&verdictEncounters);
	LinkPortals(mine5.content[mineMiddleRow][mineColumns - 1],verdict.content[1][0]);
	*verdict.content[12][12].challx->port = portal{[]{return false;},nullptr,
		"This portal leads to deeper floors that have not been opened yet."};
	assert(used.challenges == mineChallengeCount);
	assert(used.teleports == teleportCircleCount);

	player.maploc = mapcnt::homeId;
	player.locX = 1;
	player.locY = 2;
}

static void InitItem(const string &name,gameItemId id,bool equippable = false,int edible = 0){
	// Register an inventory item in categoryThings[id].
	// equippable: true for tools; edible: stamina restored when eaten (0 if not edible).
	categoryThings[id] = gameitem{0,id,name,equippable,edible};
}

static void items_starting(){
	// Populate all inventory items and grant the player the starting Hoe.
	InitItem("Carrot",carrotId,false,10);
	InitItem("Carrot Seed",carrotSeedId);
	InitItem("Pumpkin",pumpkinId,false,8);
	InitItem("Pumpkin Seed",pumSeedId);
	InitItem("Wood",woodId);
	InitItem("Rock",rockId);
	InitItem("Ore",mineId);
	InitItem("Axe",axeId,true);
	InitItem("Pickaxe",pickaxeId,true);
	InitItem("Hoe",hoeId,true);
	categoryThings[hoeId].stock = 1;
}

static void InitTask(TaskIndex id,string name,string descrip,vector<funcbool> req,int gold,int exp,
	weapon *weaponReward = nullptr,character *weaponRecipient = nullptr){
	// Register a task in alltasks[id].
	// req: predicates all required to turn in; weaponReward/weaponRecipient: optional bonus weapon and auto-equip target.
	alltasks[id] = task{move(req),move(name),move(descrip),settle{gold,exp,0,0},false,weaponReward,weaponRecipient};
}

static void tasks_starting(){
	// Define the progression tasks shown at the Task Station.
	InitTask(GoldTask,"Save 150 Gold","Have at least 150 gold. Turn this in to open the forest.",
		{[]{return player.gold >= 150;}},0,40);
	InitTask(MaterialsTask,"Gather Mining Supplies",
		"Have at least 5 rocks and 5 wood. Turn this in to unlock the mine and the weapon and character shops.",
		{[]{return categoryThings[rockId].stock >= 5 && categoryThings[woodId].stock >= 5;}},
		0,0,&weaponpin[TrainingSwordId],&charapin[TravellerId]);
	InitTask(Mine1Task,"Clear Mine 1","Defeat the boss on mine floor 1.",
		{[]{return mineFinalCleared(mapcnt::Mine1Id);}},200,0);
	InitTask(Mine3Task,"Clear Mine 3","Defeat the boss on mine floor 3.",
		{[]{return mineFinalCleared(mapcnt::Mine3Id);}},0,0,&weaponpin[OathboundSwordId]);
	InitTask(Mine5Task,"Clear Mine 5","Defeat the boss on mine floor 5 to unlock the portal to Observatory Abyss.",
		{[]{return mineFinalCleared(mapcnt::Mine5Id);}},1000,0);
}
