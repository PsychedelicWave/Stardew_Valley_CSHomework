#pragma once

#include "setups.h"

enum WeaponId{
	GunId = 0,NewId = 1,SniperId = 2,TechId = 3,ExusiaiId = 4,
	WoodId = 5,MetalId = 6,SteelId = 7,FireId = 8,JusticeId = 9,
	OldId = 10,GoodId = 11,WizardId = 12,StormId = 13,DestroyId = 14,
	SwordId = 15,SharpId = 16,KingId = 17,HeroId = 18,HopeId = 19,
	WornId = 20,PlocieId = 21,MilitaryId = 22,ArmorId = 23,FutureId = 24,
};

enum CharacterId{TravellerId = 0,HitoriId = 1,CesiumId = 2};
// character Raptor,Soviet,Zhong,Tarta;
// character Kaltist,Mostima,Exia,Hikari,Tairitsu,Jiu,San,Pap,Charashift;

extern int progress[11],cougoldg,expg;
extern std::string ChapName[11];
extern char_bat Aoli[3],WTF[3],Greed[6],Violent[6],HCLO4,Pizza;

void Challenges_Starting();
void Weapons_Starting();
void Skills_Starting();
void Characters_Starting();
void Shop_Starting();
void Enemies_Starting();
void Loading();
