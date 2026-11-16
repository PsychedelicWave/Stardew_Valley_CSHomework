#include"setups.cpp"
#include"Animeach.cpp"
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

weapon Gun,New,Sniper,Tech,Exusiai,Wood,Metal,Steel,Fire,Justice,Old,Good,Wizard,Storm,Destroy;
weapon Sword,Sharp,King,Hero,Hope,Worn,Plocie,Military,Armor,Future;
void Weapons_Starting(){
	initWeapon(Gun,0,"Normal Pistol",0,1,120,0,0);
	initWeapon(New,1,"New Type Pistol",0,2,200,0,0);
	initWeapon(Sniper,2,"Sniper Rifle",0,4,420,0,0);
	initWeapon(Tech,3,"Gun of Technology",0,5,615,0,0);
	initWeapon(Exusiai,4,"Vector from Laterano",0,6,725,0,0);
	initWeapon(Wood,5,"Wood Spear",1,1,115,0,0);
	initWeapon(Metal,6,"Metal Spear",1,3,300,0,0);
	initWeapon(Steel,7,"Steel Spear",1,4,1150,0,0);
	initWeapon(Fire,8,"Spear of Fire",1,5,1750,0,0);
	initWeapon(Justice,9,"Spear of Justice",1,6,3250,0,0);
	initWeapon(Old,10,"Old Wand",2,1,55,0,0);
	initWeapon(Good,11,"Nice Wand",2,2,185,0,0);
	initWeapon(Wizard,12,"Wizard's Wand",2,3,325,0,14);
	initWeapon(Storm,13,"Wand of Storm",2,5,1200,0,55);
	initWeapon(Destroy,14,"Wand of Destroy",2,6,2600,0,110);
	initWeapon(Sword,15,"Broken Sword",3,1,55,100,10);
	initWeapon(Sharp,16,"Sharp Sword",3,2,185,155,21);
	initWeapon(King,17,"King's Sword",3,3,325,275,32);
	initWeapon(Hero,18,"Hero's Sword",3,5,1200,460,57);
	initWeapon(Hope,19,"Sword of Hope",3,6,2600,650,110);
	initWeapon(Worn,20,"Worn Shield",4,1,0,140,0);
	initWeapon(Plocie,21,"Police Shield",4,2,55,350,14);
	initWeapon(Military,22,"Military Shield",4,3,140,650,28);
	initWeapon(Armor,23,"Armor",4,4,140,1200,33);
	initWeapon(Future,24,"Future Armor",4,6,1200,1750,47);
}

skill Charge,Bursting,OverLoad,Salvation,Invul,Indes,Impreg,Black_F,ECore,SakuB;
skill Cure,Spring,Target,Lava,Meteor,Key,MEGALO,REAN,GLAMOUR,F_S,Arcana,Penti;
void Skills_Starting(){
	initSkill(F_S,"Fallen Star",1,false,18,0);
	F_S.firsp = 17;
	F_S.atk_rate = 190;
	F_S.up_tar = 1;

	initSkill(Black_F,"Black Mist",2,true,14,5);
	Black_F.firsp = 12;
	Black_F.upatk_rate = 120;
	Black_F.updef_rate = 95;
	Black_F.upres_c = 82;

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

character lvxingzhe,Danta,Raptor,Soviet,Zhong,Tarta,Cesium;
character Kaltist,Mostima,Exia,Hikari,Tairitsu,Jiu,San,Pap,Charashift;character *pin[100010];
void Characters_Starting(){
	player.lv = 1;
	player.exp = 0;
	player.gold = 30;
	player.name = "";
	player.per_sig = ""; 
	
	//������ ����atk855 def361 res9 hp4835
	lvxingzhe.kind = 3;
	lvxingzhe.atk = 855;
	lvxingzhe.def = 361;
	lvxingzhe.res = 9;
	lvxingzhe.hp = 4835;
	lvxingzhe.combo = 1;
	lvxingzhe.mode = 1;
	lvxingzhe.name = "Traveller";
	lvxingzhe.have = true;
	lvxingzhe.sk = F_S; 
	lvxingzhe.star = 5;
	lvxingzhe.wea = Sword;
	lvxingzhe.id = 0;
	pin[lvxingzhe.id] = &lvxingzhe;
	
	//����atk1243 def364 res35 hp4447
	Danta.kind = 2;
	Danta.atk = 1243;
	Danta.def = 364;
	Danta.res = 35;
	Danta.hp = 4447;
	Danta.combo = 1;
	Danta.mode = 2;
	Danta.name = "Hitori";
	Danta.have = false;
	Danta.sk = Black_F; 
	Danta.star = 6;
	Danta.wea = Old;
	Danta.id = 1;
	pin[Danta.id] = &Danta;
	
	//����atk1939 def299 res5 hp3645
	Cesium.kind = 0;
	Cesium.atk = 1939;
	Cesium.def = 299;
	Cesium.res = 5;
	Cesium.hp = 3645;
	Cesium.combo = 1;
	Cesium.mode = 1;
	Cesium.name = "CsOH";
	Cesium.have = true;
	Cesium.sk = Bursting; 
	Cesium.star = 6;
	Cesium.wea = Exusiai;
	Cesium.firbullets = 3;
	Cesium.id = 2;
	pin[Cesium.id] = &Cesium;
}

shopthing _Danta,_gun,_new,_sniper,_wood,_metal,_steel,_fire;
shopthing _old,_good,_wizard,_storm,_sword,_sharp,_king,_hero,_worn,_plocie,_military,_armor,_future;
void Shop_Starting(){
	wea(_gun,Gun,100,5,0);
	wea(_new,New,250,8,1);
	wea(_sniper,Sniper,350,15,2);
	wea(_wood,Wood,30,5,3);
	wea(_metal,Metal,100,10,4);
	wea(_steel,Steel,700,14,5);
	wea(_fire,Fire,1200,20,6);
	wea(_old,Old,120,5,7);
	wea(_good,Good,250,8,8);
	wea(_wizard,Wizard,600,10,9);
	wea(_storm,Storm,1300,20,10);
	wea(_sword,Sword,100,5,11);
	wea(_sharp,Sharp,350,7,12);
	wea(_king,King,700,10,13);
	wea(_hero,Hero,1100,20,14);
	wea(_worn,Worn,100,5,15);
	wea(_plocie,Plocie,220,7,16);
	wea(_military,Military,500,10,17);
	wea(_armor,Armor,900,15,18);
	wea(_future,Future,1300,20,19);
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
	printf("Loading Skills......");
	Skills_Starting();
	clearScreen();
	printf("Loading Weapons......");
	Weapons_Starting();
	clearScreen(); 
	printf("Loading Shops......");
	Shop_Starting();
	clearScreen(); 
	printf("Loading Characters......");
	Characters_Starting();
	clearScreen(); 
	printf("Loading Challenges......");
	Challenges_Starting();
	printf("Loading Enemies......");
	Enemies_Starting();
	clearScreen(); 
	linepreep("Load Complete",1000);
	clearScreen(); 
}

