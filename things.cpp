#include"setups.cpp"
#include"Animeach.cpp"
int progress[11],cougoldg,expg;
string ChapName[11],typayname[5];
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
	Gun.name = "Normal Pistol";
	Gun.kind = 0; 
	Gun.sumhave = 0;
	Gun.lv = 1;//满级10 
	Gun.star = 1;
	Gun.atk = 20 + Gun.lv * 10;
	Gun.def = 0;
	Gun.res = 0;
	Gun.usebullets = 1; 
	
	New.name = "New Type Pistol";
	New.kind = 0;
	New.sumhave = 0;
	New.lv = 1;
	New.star = 2;
	New.atk = 30 + New.lv * 17;
	New.def = 0;
	New.res = 0;
	New.usebullets = 2;
	
	Sniper.name = "Sniper Rifle";
	Sniper.kind = 0;
	Sniper.sumhave = 0;
	Sniper.lv = 1;
	Sniper.star = 4;
	Sniper.atk = 50 + Sniper.lv * 37;
	Sniper.def = 0;
	Sniper.res = 0;
	Sniper.usebullets = 1;
	
	Tech.name = "Gun of Technology";
	Tech.kind = 0;
	Tech.sumhave = 0;
	Tech.lv = 1;
	Tech.star = 5;
	Tech.atk = 65 + Tech.lv * 55;
	Tech.def = 0;
	Tech.res = 0;
	Tech.usebullets = 3;
	
	Exusiai.name = "Vector from Laterano";
	Exusiai.kind = 0;
	Exusiai.sumhave = 0;
	Exusiai.lv = 1;
	Exusiai.star = 6;
	Exusiai.atk = 75 + Exusiai.lv * 65;
	Exusiai.def = 0;
	Exusiai.res = 0;
	Exusiai.usebullets = 2;
	
	Wood.name = "Wood Spear";
	Wood.kind = 1;
	Wood.sumhave = 0;
	Wood.lv = 1;
	Wood.star = 1;
	Wood.atk = 15 + Wood.lv * 10;
	Wood.def = 0;
	Wood.res = 0;
	Wood.usebullets = 0;
	
	Metal.name = "Metal Spear";
	Metal.kind = 1;
	Metal.sumhave = 0;
	Metal.lv = 1;
	Metal.star = 3;
	Metal.atk = 50 + Metal.lv * 25;
	Metal.def = 0;
	Metal.res = 0;
	Metal.usebullets = 0;
	
	Steel.name = "Steel Spear";
	Steel.kind = 1;
	Steel.sumhave = 0;
	Steel.lv = 1;
	Steel.star = 4;
	Steel.atk = 150 + Steel.lv * 100;
	Steel.def = 0;
	Steel.res = 0;
	Steel.usebullets = 0;
	
	Fire.name = "Spear of Fire";
	Fire.kind = 1;
	Fire.sumhave = 0;
	Fire.lv = 1;
	Fire.star = 5;
	Fire.atk = 250 + Fire.lv * 150;
	Fire.def = 0;
	Fire.res = 0;
	Fire.usebullets = 0;
	
	Justice.name = "Spear of Justice";
	Justice.kind = 1;
	Justice.sumhave = 0;
	Justice.lv = 1;
	Justice.star = 6;
	Justice.atk = 750 + Justice.lv * 250;
	Justice.def = 0;
	Justice.res = 0;
	Justice.usebullets = 0;
	
	Old.name = "Old Wand";
	Old.kind = 2;
	Old.sumhave = 0;
	Old.lv = 1;
	Old.star = 1;
	Old.atk = 5 + Old.lv * 5;
	Old.def = 0;
	Old.res = 0;
	Old.usebullets = 0;
	
	Good.name = "Nice Wand";
	Good.kind = 2;
	Good.sumhave = 0;
	Good.lv = 1;
	Good.star = 2;
	Good.atk = 35 + Good.lv * 15;
	Good.def = 0;
	Good.res = 0;
	Good.usebullets = 0;
	
	Wizard.name = "Wizard's Wand";
	Wizard.kind = 2;
	Wizard.sumhave = 0;
	Wizard.lv = 1;
	Wizard.star = 3;
	Wizard.atk = 75 + Wizard.lv * 25;
	Wizard.def = 0;
	Wizard.res = 4 + Wizard.lv * 1;
	Wizard.usebullets = 0;
	
	Storm.name = "Wand of Storm";
	Storm.kind = 2;
	Storm.sumhave = 0;
	Storm.lv = 1;
	Storm.star = 5;
	Storm.atk = 200 + Storm.lv * 100;
	Storm.def = 0;
	Storm.res = 5 + Storm.lv * 5;
	Storm.usebullets = 0;
	
	Destroy.name = "Wand of Destroy";
	Destroy.kind = 2;
	Destroy.sumhave = 0;
	Destroy.lv = 1;
	Destroy.star = 6;
	Destroy.atk = 600 + Destroy.lv * 200;
	Destroy.def = 0;
	Destroy.res = 10 + Destroy.lv * 10;
	Destroy.usebullets = 0;
	
	Sword.name = "Broken Sword";
	Sword.kind = 3;
	Sword.sumhave = 0;
	Sword.lv = 1;
	Sword.star = 1;
	Sword.atk = 5 + Sword.lv * 5;
	Sword.def = Sword.lv * 10;
	Sword.res = Sword.lv * 1;
	Sword.usebullets = 0;
	
	Sharp.name = "Sharp Sword";
	Sharp.kind = 3;
	Sharp.sumhave = 0;
	Sharp.lv = 1;
	Sharp.star = 2;
	Sharp.atk = 35 + Sharp.lv * 15;
	Sharp.def = 5 + Sharp.lv * 15;
	Sharp.res = 1 + Sharp.lv * 2;
	Sharp.usebullets = 0;
	
	King.name = "King's Sword";
	King.kind = 3;
	King.sumhave = 0;
	King.lv = 1;
	King.star = 3;
	King.atk = 75 + King.lv * 25;
	King.def = 25 + King.lv * 25;
	King.res = 2 + King.lv * 3;
	King.usebullets = 0;
	
	Hero.name = "Hero's Sword";
	Hero.kind = 3;
	Hero.sumhave = 0;
	Hero.lv = 1;
	Hero.star = 5;
	Hero.atk = 200 + Hero.lv * 100;
	Hero.def = 60 + Hero.lv * 40;
	Hero.res = 7 + Hero.lv * 5;
	Hero.usebullets = 0;
	
	Hope.name = "Sword of Hope";
	Hope.kind = 3;
	Hope.sumhave = 0;
	Hope.lv = 1;
	Hope.star = 6;
	Hope.atk = 600 + Hope.lv * 200;
	Hope.def = 150 + Hope.lv * 50;
	Hope.res = 10 + Hope.lv * 10;
	Hope.usebullets = 0;
	
	Worn.name = "Worn Shield";
	Worn.kind = 4;
	Worn.sumhave = 0;
	Worn.lv = 1;
	Worn.star = 1;
	Worn.atk = 0;
	Worn.def = 40 + Worn.lv * 10;
	Worn.res = 0;
	Worn.usebullets = 0;
	
	Plocie.name = "Police Shield";
	Plocie.kind = 4;
	Plocie.sumhave = 0;
	Plocie.lv = 1;
	Plocie.star = 2;
	Plocie.atk = 5 + Plocie.lv * 5;
	Plocie.def = 100 + Plocie.lv * 25;
	Plocie.res = 4 + Plocie.lv * 1;
	Plocie.usebullets = 0;
	
	Military.name = "Military Shield";
	Military.kind = 4;
	Military.sumhave = 0;
	Military.lv = 1;
	Military.star = 3;
	Military.atk = 40 + Military.lv * 10;
	Military.def = 150 + Military.lv * 50;
	Military.res = 8 + Military.lv * 2;
	Military.usebullets = 0;
	
	Armor.name = "Armor";
	Armor.kind = 4;
	Armor.sumhave = 0;
	Armor.lv = 1;
	Armor.star = 4;
	Armor.atk = 40 + Armor.lv * 10;
	Armor.def = 200 + Armor.lv * 100;
	Armor.res = 13 + Armor.lv * 2;
	Armor.usebullets = 0;
	
	Future.name = "Future Armor";
	Future.kind = 4;
	Future.sumhave = 0;
	Future.lv = 1;
	Future.star = 6;
	Future.atk = 200 + Future.lv * 100;
	Future.def = 250 + Future.lv * 150;
	Future.res = 17 + Future.lv * 3;
	Future.usebullets = 0;
}

skill Charge,Bursting,OverLoad,Salvation,Invul,Indes,Impreg,Black_F,ECore,SakuB;
skill Cure,Spring,Target,Lava,Meteor,Key,MEGALO,REAN,GLAMOUR,F_S,Arcana,Penti;
void Skills_Starting(){
	F_S.name = "Fallen Star";
	F_S.mode = 1;
	F_S.last = 0;
	F_S.open = false;
	F_S.lv = 0;
	F_S.needsp = 25 - F_S.lv;
	F_S.firsp = 10 + F_S.lv;
	F_S.atk_rate = 155 + F_S.lv * 5; 
	F_S.up_tar = 1;
	
	Black_F.name = "Black Mist";
	Black_F.mode = 2;
	Black_F.last = 5;
	Black_F.open = true;
	Black_F.lv = 0;
	Black_F.needsp = 14;
	Black_F.firsp = 5 + Black_F.lv;
	Black_F.upatk_rate = 10 + Black_F.lv * 15 + Black_F.lv / 5 * 5;
	Black_F.updef_rate = max(0,-10 + Black_F.lv * 15);
	Black_F.upres_c = max(0,-16 + Black_F.lv * 14);
	
	Lava.name = "Burn";
	Lava.mode = 2;
	Lava.last = 0;
	Lava.open = false;
	Lava.lv = 0;
	Lava.atk_rate = 135 + Lava.lv * 10 + min(Lava.lv,1) * 5; 
	Lava.needsp = 7;
	
	Meteor.name = "Meteorolite";
	Meteor.mode = 2;
	Meteor.last = 0;
	Meteor.open = true;
	Meteor.lv = 0;
	Meteor.atk_rate = 250 + Meteor.lv * 30; 
	Meteor.needsp = 18;
	Meteor.firsp = 8 + Meteor.lv;
	Meteor.up_tar = 127;
	
	Key.name = "Key to the Order";
	Key.mode = 2;
	Key.open = true;
	Key.lv = 0;
	Key.last = 4 + max(0,Key.lv - 1) / 2;
	Key.needsp = 25 - Key.lv;
	Key.upatk_rate = 110 + Key.lv * 10 + between(0,Key.lv - 3,1) * 10;
	Key.upres_c = 20 + Key.lv * 10;
	Key.anti_stun = 3;
	Key.weak = 45;
	Key.up_tar = 127;
	Key.firsp = 7 + Key.lv + Key.lv / 5;
	
	Charge.name = "Charge";
	Charge.mode = 1;
	Charge.last = 0;
	Charge.open = false;
	Charge.lv = 0;
	Charge.atk_rate = 110 + Charge.lv * 15 + max(0,Charge.lv - 2) * 5; 
	Charge.needsp = 5;
	Charge.up_combo = 2;
	
	Bursting.name = "Bursting Mode";
	Bursting.mode = 1;
	Bursting.last = 3;
	Bursting.open = true;
	Bursting.lv = 0;
	Bursting.upatk_rate = 25 + Bursting.lv * 5;
	Bursting.up_combo = 3;
	Bursting.needsp = 15;
	Bursting.firsp = 7;
	Bursting.begin_upbullets = 13 + Bursting.lv;
	
	OverLoad.name = "Overloading Mode";
	OverLoad.mode = 1;
	OverLoad.last = 3;
	OverLoad.open = false;
	OverLoad.lv = 0;
	OverLoad.needsp = 15;
	OverLoad.upatk_rate = OverLoad.lv * 8;
	OverLoad.updef_c = -100 + OverLoad.lv * -10;
	OverLoad.upres_c = -10 + OverLoad.lv * -1;
	OverLoad.begin_upbullets = 1000;
	OverLoad.up_combo = 4;
	OverLoad.stunself = 1;
	OverLoad.firsp = 10;
	OverLoad.done_upbullets = -114514;
	
	Salvation.name = "Salvation Mode";
	Salvation.mode = 1;
	Salvation.last = 3;
	Salvation.open = true;
	Salvation.lv = 0;
	Salvation.needsp = 23 - Salvation.lv;
	Salvation.uphp = -200 + Salvation.lv * 10;
	Salvation.upatk_rate = max(0,(Salvation.lv - 2) * 5);
	Salvation.updef_rate = max(0,(Salvation.lv - 2) * 5);
	Salvation.upres_c = max(0,(Salvation.lv - 1) * 5);
	Salvation.anti_stun = 1;
	Salvation.up_combo = 5;
	Salvation.begin_upbullets = 1000;
	Salvation.done_upbullets = -114514;
	
	Cure.name = "Cure";
	Cure.mode = 4;
	Cure.last = 0;
	Cure.open = true;
	Cure.lv = 0;
	Cure.needsp = 7 - (Cure.lv + 1) / 2;
	Cure.uphp = 350 + Cure.lv * 50;
	
	Spring.name = "Spring";
	Spring.mode = 4;
	Spring.last = 2;
	Spring.open = false;
	Spring.lv = 0;
	Spring.needsp = 10 - (Spring.lv + 1) / 2;
	Spring.uphp = 700 + Spring.lv * 100;
	Spring.upatk_c = 50 + Spring.lv * 50;
	Spring.up_tar = 2;
	
	Target.name = "Targeted Medicine";
	Target.mode = 4;
	Target.last = 5;
	Target.open = true;
	Target.lv = 0; 
	Target.needsp = 20 - Target.lv * 2;
	Target.firsp = 5 + (int)(Target.lv * 1.5 + 0.5);
	Target.uphp = 1800 + Target.lv * 300;
	Target.upatk_c = 450 + Target.lv * 150;
	Target.updef_c = 200 + Target.lv * 100;
	Target.upres_c = 20 + Target.lv * 10;
	
	Invul.name = "Invulnerable";
	Invul.mode = 0;
	Invul.last = 5;
	Invul.open = false;
	Invul.lv = 0;
	Invul.needsp = 8;
	Invul.updef_rate = 30 + Invul.lv * 10;
	Invul.upres_c = 10 + Invul.lv * 2;
	
	Indes.name = "Indestructible";
	Indes.mode = 0;
	Indes.open = true;
	Indes.lv = 0;
	Indes.last = 5 + Indes.lv / 2;
	Indes.needsp = 15;
	Indes.uphp = 100 + Indes.lv * 10;
	Indes.upatk_rate = 10 + Indes.lv * 10;
	Indes.updef_rate = 25 + Indes.lv * 15;
	Indes.upres_c = 35 + Indes.lv * 7;
	Indes.firsp = 5 + Indes.lv;
	Indes.weak = 20 + 10 * Indes.lv;
	Indes.anti_def_rate = -30;
	
	Impreg.name = "Impregnable";
	Impreg.mode = 0;
	Impreg.open = true;
	Impreg.lv = 0;
	Impreg.last = 6 + (max(0,Impreg.lv - 1)) / 2;
	Impreg.needsp = 18;
	Impreg.uphp = 200 + Impreg.lv * 30;
	Impreg.updef_rate = 80 + Impreg.lv * 50;
	Impreg.upres_c = 5 + Impreg.lv * 5;
	Impreg.firsp = 8;
	Impreg.anti_atk_rate = -30;
	Impreg.anti_stun = 2;
	Impreg.selfweak = -20 - 5 * Impreg.lv;
	
	MEGALO.name = "MEGALOVANIA";
	MEGALO.mode = 0;
	MEGALO.last = 0;
	MEGALO.open = true;
	MEGALO.lv = 0;
	MEGALO.needsp = 30 - MEGALO.lv * 2;
	MEGALO.upatk_c = 1000 + MEGALO.lv * 200;//被动:伤害最终+生命损失%*(50%+lv*5%)
	
	REAN.name = "REANIMATION";
	REAN.mode = 0;
	REAN.last = 0;
	REAN.open = false;
	REAN.lv = 0;
	REAN.needsp = -1;//复活技能复活血量为25%+lv*5% 
	
	GLAMOUR.name = "MEGALOGLAMOUR";
	GLAMOUR.mode = 1;
	GLAMOUR.last = 0;
	GLAMOUR.open = false;
	GLAMOUR.lv = 0;
	GLAMOUR.needsp = 21 - GLAMOUR.lv * 1;//被动低于5%+2%*lv血量直接击杀主动减少对方5%+lv*3%的血量上限 
}

character lvxingzhe,Danta,Raptor,Soviet,Zhong,Tarta,Cesium;
character Kaltist,Mostima,Exia,Hikari,Tairitsu,Jiu,San,Pap,Charashift;character *pin[100010];
void Characters_Starting(){
	player.lv = 1;
	player.exp = 0;
	player.gold = 30;
	player.coupon = 10;
	player.diamond = 5; 
	player.name = "";
	player.per_sig = ""; 
	player.low_expU = 1;
	player.med_expU = 0;
	player.high_expU = 0;
	
	lvxingzhe.lv = 1;//旅行者 满级atk855 def361 res9 hp4835
	lvxingzhe.elite = 0;
	lvxingzhe.kind = 3;
	lvxingzhe.atk = 5 + lvxingzhe.lv * 5 + lvxingzhe.elite * (lvxingzhe.lv - 40) * 7 + max(lvxingzhe.elite - 1,0) * (lvxingzhe.lv - 80) * 5;
	lvxingzhe.def = 1 + lvxingzhe.lv * 2 + lvxingzhe.elite * (lvxingzhe.lv - 40) * 3 + max(lvxingzhe.elite - 1,0) * (lvxingzhe.lv - 80) * 3;
	lvxingzhe.res = 5 + lvxingzhe.lv / 20;
	lvxingzhe.hp = 5 + lvxingzhe.lv * 5 + lvxingzhe.elite * (lvxingzhe.lv - 40) * 77 + max(lvxingzhe.elite - 1,0) * (lvxingzhe.lv - 80) * 53;
	lvxingzhe.targ = 1;
	lvxingzhe.combo = 1;
	lvxingzhe.exp = 0;
	lvxingzhe.mode = 1;
	lvxingzhe.name = "Traveller";
	lvxingzhe.have = true;
	lvxingzhe.sk = F_S; 
	lvxingzhe.star = 5;
	lvxingzhe.wea = Sword;
	pin[0] = &lvxingzhe;
	
	Danta.lv = 1;//满级atk1243 def364 res35 hp4447
	Danta.elite = 0;
	Danta.kind = 2;
	Danta.atk = 13 + Danta.lv * 7 + Danta.elite * (Danta.lv - 40) * 11 + max(Danta.elite - 1,0) * (Danta.lv - 80) * 5;
	Danta.def = -1 + Danta.lv * 2 + (int)(Danta.elite * (Danta.lv - 40) * 2.5) + max(Danta.elite - 1,0) * (Danta.lv - 80) * 3;
	Danta.res = 20 + Danta.lv / 6;
	Danta.hp = 7 + Danta.lv * 8 + Danta.elite * (Danta.lv - 40) * 63 + max(Danta.elite - 1,0) * (Danta.lv - 80) * 57;
	Danta.targ = 1;
	Danta.combo = 1;
	Danta.exp = 0;
	Danta.mode = 2;
	Danta.name = "Hitori";
	Danta.have = false;
	Danta.sk = Black_F; 
	Danta.star = 6;
	Danta.wea = Old;
	
	Cesium.lv = 1;//满级atk1939 def299 res5 hp3645
	Cesium.elite = 0;
	Cesium.kind = 0;
	Cesium.atk = 19 + Cesium.lv * 11 + Cesium.elite * (Cesium.lv - 40) * 17 + max(Cesium.elite - 1,0) * (Cesium.lv - 80) * 8;
	Cesium.def = -2 + Cesium.lv * 2 + (int)(Cesium.elite * (Cesium.lv - 40) * 1.9) + max(Cesium.elite - 1,0) * (int)((Cesium.lv - 80) * 2.6);
	Cesium.res = 5;
	Cesium.hp = 5 + Cesium.lv * 5 + Cesium.elite * (Cesium.lv - 40) * 55 + max(Cesium.elite - 1,0) * (Cesium.lv - 80) * 44;
	Cesium.targ = 2;
	Cesium.combo = 1;
	Cesium.exp = 0;
	Cesium.mode = 1;
	Cesium.name = "CsOH";
	Cesium.have = true;
	Cesium.sk = Bursting; 
	Cesium.star = 6;
	Cesium.wea = Exusiai;
	Cesium.firbullets = 3;
}

shopthing _Danta,_gun,_new,_sniper,_wood,_metal,_steel,_fire;
shopthing _old,_good,_wizard,_storm,_sword,_sharp,_king,_hero,_worn,_plocie,_military,_armor,_future;
void Shop_Starting(){
	typayname[1] = "gold";
	typayname[2] = "coupon";
	typayname[3] = "diamonds";
	
	_gun.whatwea = Gun;
	_gun.tybuy = false;
	//_gun.nlv = 5;
	_gun.typay = 1;
	_gun.sunning = 1000;
	
	_new.whatwea = New;
	_new.tybuy = false;
	//_new.nlv = 8;
	_new.typay = 1;
	_new.sunning = 2500;
	
	_sniper.whatwea = Sniper;
	_sniper.tybuy = false;
	//_sniper.nlv = 15;
	_sniper.typay = 3;
	_sniper.sunning = 35;
	
	_wood.whatwea = Wood;
	_wood.tybuy = false;
	//_wood.nlv = 5;
	_wood.typay = 3;
	_wood.sunning = 3;
	
	_metal.whatwea = Metal;
	_metal.tybuy = false;
	//_metal.nlv = 10;
	_metal.typay = 2;
	_metal.sunning = 1000;
	
	_steel.whatwea = Steel;
	_steel.tybuy = false;
	//_steel.nlv = 14;
	_steel.typay = 2;
	_steel.sunning = 7000;
	
	_fire.whatwea = Fire;
	_fire.tybuy = false;
	//_fire.nlv = 20;
	_fire.typay = 2;
	_fire.sunning = 12000;
	
	_old.whatwea = Old;
	_old.tybuy = false;
	//_old.nlv = 5;
	_old.typay = 1;
	_old.sunning = 1200;
	
	_good.whatwea = Good;
	_good.tybuy = false;
	//_good.nlv = 8;
	_good.typay = 1;
	_good.sunning = 2500;
	
	_wizard.whatwea = Wizard;
	_wizard.tybuy = false;
	//_wizard.nlv = 10;
	_wizard.typay = 1;
	_wizard.sunning = 6000;
	
	_storm.whatwea = Storm;
	_storm.tybuy = false;
	//_storm.nlv = 20;
	_storm.typay = 2;
	_storm.sunning = 13000;
	
	_sword.whatwea = Sword;
	_sword.tybuy = false;
	//_sword.nlv = 5;
	_sword.typay = 3;
	_sword.sunning = 4;
	
	_sharp.whatwea = Sharp;
	_sharp.tybuy = false;
	//_sharp.nlv = 7;
	_sharp.typay = 3;
	_sharp.sunning = 10;
	
	_king.whatwea = King;
	_king.tybuy = false;
	//_king.nlv = 10;
	_king.typay = 2;
	_king.sunning = 2800;
	
	_hero.whatwea = Hero;
	_hero.tybuy = false;
	//_hero.nlv = 20;
	_hero.typay = 2;
	_hero.sunning = 11000;
	
	_worn.whatwea = Worn;
	_worn.tybuy = false;
	//_worn.nlv = 5;
	_worn.typay = 1;
	_worn.sunning = 1000;
	
	_plocie.whatwea = Plocie;
	_plocie.tybuy = false;
	//_plocie.nlv = 7;
	_plocie.typay = 1;
	_plocie.sunning = 2200;
	
	_military.whatwea = Military;
	_military.tybuy = false;
	//_military.nlv = 10;
	_military.typay = 2;
	_military.sunning = 2500;
	
	_armor.whatwea = Armor;
	_armor.tybuy = false;
	//_armor.nlv = 15;
	_armor.typay = 2;
	_armor.sunning = 4900;
	
	_future.whatwea = Future;
	_future.tybuy = false;
	//_future.nlv = 20;
	_future.typay = 3;
	_future.sunning = 100;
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

