#include"things.h"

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
void Skills_Starting(){
	initSkill(F_S,"Fallen Star",1,false,18,0);
	F_S.firsp = 17;
	F_S.atk_rate = 190;
	F_S.up_tar = 1;
	F_S.descrip = "Deals 190% ATK as physical damage and hits one extra target.";

	initSkill(Black_F,"Black Mist",2,true,14,5);
	Black_F.firsp = 12;
	Black_F.upatk_rate = 120;
	Black_F.updef_rate = 95;
	Black_F.upres_c = 82;
	Black_F.descrip = "For 5 turns, raises ATK by 120%, DEF by 95%, and RES by 82.";

	initSkill(Lava,"Burn",2,false,7,0);
	Lava.atk_rate = 210;

	initSkill(Meteor,"Meteorolite",2,true,18,0);
	Meteor.atk_rate = 460;
	Meteor.firsp = 15;
	Meteor.up_tar = 127;

	initSkill(Key,"Key to the Order",2,true,18,7);
	Key.upatk_rate = 190;
	Key.upres_c = 90;
	Key.anti_stun = 3;
	Key.weak = 45;
	Key.up_tar = 127;
	Key.firsp = 15;

	initSkill(Charge,"Charge",1,false,5,0);
	Charge.atk_rate = 240;
	Charge.up_combo = 2;

	initSkill(Bursting,"Bursting Mode",1,true,15,3);
	Bursting.upatk_rate = 60;
	Bursting.up_combo = 3;
	Bursting.firsp = 7;
	Bursting.begin_upbullets = 20;
	Bursting.descrip = "Loads 20 rounds. For 3 turns, grants ATK +60% and 3 extra hits.";

	initSkill(OverLoad,"Overloading Mode",1,false,15,3);
	OverLoad.upatk_rate = 56;
	OverLoad.updef_c = -170;
	OverLoad.upres_c = -17;
	OverLoad.begin_upbullets = 1000;
	OverLoad.up_combo = 4;
	OverLoad.stunself = 1;
	OverLoad.firsp = 10;
	OverLoad.done_upbullets = -114514;

	initSkill(Salvation,"Salvation Mode",1,true,16,3);
	Salvation.uphp = -130;
	Salvation.upatk_rate = 25;
	Salvation.updef_rate = 25;
	Salvation.upres_c = 30;
	Salvation.anti_stun = 1;
	Salvation.up_combo = 5;
	Salvation.begin_upbullets = 1000;
	Salvation.done_upbullets = -114514;

	initSkill(Cure,"Cure",4,true,3,0);
	Cure.uphp = 700;

	initSkill(Spring,"Spring",4,false,6,2);
	Spring.uphp = 1400;
	Spring.upatk_c = 400;
	Spring.up_tar = 2;

	initSkill(Target,"Targeted Medicine",4,true,6,5);
	Target.firsp = 16;
	Target.uphp = 3900;
	Target.upatk_c = 1500;
	Target.updef_c = 900;
	Target.upres_c = 90;

	initSkill(Invul,"Invulnerable",0,false,8,5);
	Invul.updef_rate = 100;
	Invul.upres_c = 24;

	initSkill(Indes,"Indestructible",0,true,15,8);
	Indes.uphp = 170;
	Indes.upatk_rate = 80;
	Indes.updef_rate = 130;
	Indes.upres_c = 84;
	Indes.firsp = 12;
	Indes.weak = 90;
	Indes.anti_def_rate = -30;

	initSkill(Impreg,"Impregnable",0,true,18,9);
	Impreg.uphp = 410;
	Impreg.updef_rate = 430;
	Impreg.upres_c = 40;
	Impreg.firsp = 8;
	Impreg.anti_atk_rate = -30;
	Impreg.anti_stun = 2;
	Impreg.selfweak = -55;

	initSkill(MEGALO,"MEGALOVANIA",0,true,16,0);
	// Missing-HP scaling: 85%.
	MEGALO.upatk_c = 2400;

	initSkill(REAN,"REANIMATION",0,false,-1,0);
	// Revival HP: 60%.

	initSkill(GLAMOUR,"MEGALOGLAMOUR",1,false,14,0);
	// Execute threshold: 19%. Target HP scaling: 26%.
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
void Enemies_Starting(){
	Aoli[0].atk = 5;
	Aoli[0].combo = 1;
	Aoli[0].upatk_c = 0;
	Aoli[0].upatk_rate = 0;
	Aoli[0].targ = 1;
	Aoli[0].def = 1;
	Aoli[0].updef_c = 0;
	Aoli[0].updef_rate = 0;
	Aoli[0].hp = 10;
	Aoli[0].maxhp = 10; 
	Aoli[0].mode = 1;
	Aoli[0].name = "Aoligei";
	Aoli[0].res = 1;
	Aoli[0].silent = 0;
	Aoli[0].stun = 0;
	Aoli[0].upres_c = 0;
	Aoli[0].sk = Cure;
	Aoli[0].sp = 0;
	Aoli[0].weaken = 0; 
	Aoli[0].alive = true;
	Aoli[0].inskill = 0;
	
	WTF[0].atk = 10;
	WTF[0].upatk_c = 0;
	WTF[0].upatk_rate = 0;
	WTF[0].targ = 1;
	WTF[0].def = 5;
	WTF[0].updef_c = 0;
	WTF[0].updef_rate = 0;
	WTF[0].hp = 20;
	WTF[0].maxhp = 20; 
	WTF[0].mode = 1;
	WTF[0].name = "WTF";
	WTF[0].res = 10;
	WTF[0].upres_c = 0;
	WTF[0].sk = Charge;
	WTF[0].sp = 1;
	WTF[0].combo = 1;
	WTF[0].silent = 0;
	WTF[0].stun = 0;
	WTF[0].weaken = 0; 
	WTF[0].alive = true;
	WTF[0].inskill = 0;
	
	Greed[0].atk = 5;
	Greed[0].upatk_c = 0;
	Greed[0].upatk_rate = 0;
	Greed[0].targ = 1;
	Greed[0].def = 10;
	Greed[0].updef_c = 0;
	Greed[0].updef_rate = 0;
	Greed[0].hp = 25;
	Greed[0].maxhp = 25; 
	Greed[0].mode = 1;
	Greed[0].name = "Greedy Monster";
	Greed[0].res = 30;
	Greed[0].upres_c = 0;
	Greed[0].sk = Charge;
	Greed[0].sp = 5;
	Greed[0].combo = 1;
	Greed[0].silent = 0;
	Greed[0].stun = 0;
	Greed[0].weaken = 0; 
	Greed[0].alive = true;
	Greed[0].inskill = 0;
	
	Violent[0].atk = 25;
	Violent[0].upatk_c = 0;
	Violent[0].upatk_rate = 0;
	Violent[0].targ = 1;
	Violent[0].def = 0;
	Violent[0].updef_c = 0;
	Violent[0].updef_rate = 0;
	Violent[0].hp = 15;
	Violent[0].maxhp = 15; 
	Violent[0].mode = 1;
	Violent[0].name = "Violent Monster";
	Violent[0].res = 5;
	Violent[0].upres_c = 0;
	Violent[0].sk = Bursting;
	Violent[0].sp = 2;
	Violent[0].combo = 1;
	Violent[0].silent = 0;
	Violent[0].stun = 0;
	Violent[0].weaken = 0; 
	Violent[0].alive = true;
	Violent[0].inskill = 0;
	
	HCLO4.atk = 35;
	HCLO4.upatk_c = 0;
	HCLO4.upatk_rate = 50;
	HCLO4.targ = 2;
	HCLO4.def = 10;
	HCLO4.updef_c = 0;
	HCLO4.updef_rate = 0;
	HCLO4.hp = 15;
	HCLO4.maxhp = 15; 
	HCLO4.mode = 2;
	HCLO4.name = "HCLO4";
	HCLO4.res = 75;
	HCLO4.upres_c = 0;
	HCLO4.sk = Target;
	HCLO4.sp = HCLO4.sk.firsp + 5;
	HCLO4.combo = 1;
	HCLO4.silent = 0;
	HCLO4.stun = 0;
	HCLO4.weaken = -30; 
	HCLO4.alive = true;
	HCLO4.inskill = 0;
	
	Pizza.atk = 1;
	Pizza.upatk_c = 1;
	Pizza.upatk_rate = 50;
	Pizza.targ = 2;
	Pizza.def = 10;
	Pizza.updef_c = 50;
	Pizza.updef_rate = 900;
	Pizza.hp = 514;
	Pizza.maxhp = 514; 
	Pizza.mode = 1;
	Pizza.name = "Pizza Hut";
	Pizza.res = 60;
	Pizza.upres_c = 30;
	Pizza.sk = Cure;
	Pizza.sp = Pizza.sk.firsp;
	Pizza.combo = 2;
	Pizza.silent = 0;
	Pizza.stun = 0;
	Pizza.weaken = 50; 
	Pizza.alive = true;
	Pizza.inskill = 0;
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

