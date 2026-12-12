#include"things.h"

#include<algorithm>
#include<cstdio>
#include<cstdlib>
#include<ctime>

using namespace std;

int progress[11],cougoldg,expg;
string ChapName[11];
void Challenges_Starting(){
	progress[0] = 1;
	progress[1] = 5;
	cougoldg = 1;
	expg = 1;
	ChapName[0] = "Great Days";
	ChapName[1] = "Approaching Crisis";
	ChapName[2] = "Adverse Prelude";
	ChapName[3] = "Unavoidable Conflict";
	ChapName[4] = "Vicious Labyrinth";
	ChapName[5] = "Infinite Strife,";
	ChapName[6] = "Inmutable Fate";
	ChapName[7] = "Roaring Flare";
	ChapName[8] = "Final Verdict";
	ChapName[9] = "Great Days";
	ChapName[10] = "Hidden End";
}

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
	MEGALO.effect = [](Fight &,char_bat &self,char_bat &){
		self.nextAtkBonus = self.sk.upatk_c;
	};
	MEGALO.modifyDamage = [](const char_bat &self,const char_bat &,int damage){
		if(self.maxhp <= 0)return damage;
		const int missingHP = max(0,self.maxhp - self.hp);
		return damage + static_cast<int>(85LL * damage * missingHP / (100LL * self.maxhp));
	};

	initSkill(REAN,"REANIMATION",0,-1,0);
	// Revival HP: 60%.
	REAN.target = SkillSelf;
	REAN.revive = [](char_bat &self){
		self.hp = max(1,static_cast<int>(60LL * self.maxhp / 100));
		self.alive = true;
	};

	initSkill(GLAMOUR,"MEGALOGLAMOUR",1,14,0);
	// Execute threshold: 19%. Target HP scaling: 26%.
	GLAMOUR.effect = [](Fight &,char_bat &,char_bat &targ){
		targ.maxhp = max(1,static_cast<int>(74LL * targ.maxhp / 100));
		targ.hp = min(targ.hp,targ.maxhp);
	};
	GLAMOUR.modifyDamage = [](const char_bat &,const char_bat &targ,int damage){
		if(damage > 0 && 100LL * (targ.hp - damage) < 19LL * targ.maxhp)return max(damage,targ.hp);
		return damage;
	};
}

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

void Loading(){
	srand(time(NULL));
	frameprintf("Loading Skills......");
	drawframe();
	Skills_Starting();
	clearScreen();
	frameprintf("Loading Weapons......");
	drawframe();
	Weapons_Starting();
	clearScreen(); 
	frameprintf("Loading Characters......");
	drawframe();
	Characters_Starting();
	clearScreen(); 
	frameprintf("Loading Shops......");
	drawframe();
	Shop_Starting();
	clearScreen();
	frameprintf("Loading Challenges......");
	drawframe();
	Challenges_Starting();
	frameprintf("Loading Enemies......");
	drawframe();
	Enemies_Starting();
	clearScreen(); 
	linepreep("Load Complete",1000);
	clearScreen(); 
}

