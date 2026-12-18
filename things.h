#pragma once

#include"setups.h"

/* Previous catalog declarations for reference.
enum WeaponId{
	GunId = 0,NewId = 1,SniperId = 2,TechId = 3,ExusiaiId = 4,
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
*/

enum WeaponId{
	TrainingSwordId,GuardsLongswordId,OathboundSwordId,
	WhitewoodWandId,MistCrystalWandId,MorningStarWandId,
	ServiceRifleId,PrecisionRifleId,HawkeyeRifleId,
	IronArmorId,RivetedPlateId,BulwarkPlateId
};

enum CharacterId{
	TravellerId,Knight6Id,Wizard5Id,Wizard6Id,Sniper5Id,Sniper6Id,Defender5Id,Defender6Id,
	Knight5AltId,Knight6AltId,Wizard5AltId,Wizard6AltId,Sniper5AltId,Sniper6AltId,Defender5AltId,Defender6AltId,
	Wizard6ThirdId,Defender5ThirdId,
	Knight6ThirdId,Sniper6ThirdId,Defender6ThirdId,Wizard5ThirdId,Sniper5ThirdId,Knight5ThirdId,
	Sniper6FourthId,Knight6FourthId,Defender6FourthId,Wizard6FourthId
};

enum EnemyId : int{
	Enemy1_1,Enemy1_2,
	Enemy2_1,Enemy2_2,Enemy2_3,
	Enemy3_1,Enemy3_2,Enemy3_3,Enemy3_4,
	Enemy4_1,Enemy4_2,Enemy4_3,Enemy4_4,
	Enemy5_1,Enemy5_2,Enemy5_3,Enemy5_4,Enemy5_5,
	Enemy1Boss,Enemy2Boss,Enemy3Boss,
	EnemyObs1,EnemyObs2,EnemyObs3,EnemyObs4,EnemyObs5,
	EnemyObsBoss1,EnemyObsBoss2,EnemyObsBoss3,EnemyObsBoss4,EnemyObsBoss5,EnemyObsBoss6,
	EnemyVerdict1,EnemyVerdict2,EnemyVerdict3,EnemyVerdict4,EnemyVerdict5,
	EnemyVerdictBoss1,EnemyVerdictBoss2,EnemyVerdictBoss3,EnemyVerdictBoss4,EnemyVerdictBoss5,
	enmyCount
};
constexpr int EnemyCount = enmyCount;
extern char_bat enemyCatalog[EnemyCount];

void Loading();
bool miningSuppliesAccepted();
