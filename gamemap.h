#pragma once

#include"setups.h"

enum class mapcnt{
	homeId,farmId,ForestId,Mine1Id,Mine2Id,Mine3Id,Mine4Id,Mine5Id,ObservatoryId,VerdictId,Count
};
constexpr int mapcntCount = static_cast<int>(mapcnt::Count);

struct farm{
	bool developed=false,planted=false;
	bool crop=false;//true:carrot false:pumpkin
	int days_to_harvest = 0;
};
constexpr int farmlandCount = 24;
extern farm farmland[farmlandCount];

struct resource{
	short type;//0:tree 1:rock 2.mine
	int days_to_revive = 0;
};
constexpr int resourceCount = 56;
extern resource resland[resourceCount];

struct land;

struct portal{
	funcbool unlockIdentity;//return true:portable return false:importable
	land* transland;
	std::string unlockDescription = "";
};
extern portal portals[25];

enum EnemyId : int;

struct challenge{
	std::vector<EnemyId> enemies;
	settle award{0,0,0,0};
	portal* port = nullptr;
	bool cleared = false;
	std::string title;
	int order = 0;
};
constexpr int mineChallengeCount = 36;
extern challenge mineChallenges[mineChallengeCount];

struct teleportCircle{
	bool unlocked = false;
};
constexpr int teleportCircleCount = 3;
extern teleportCircle teleportCircles[teleportCircleCount];

enum landKind{
	farmId,resId,wayid,portalId,wallId,monsterId,bedId,shopId,taskId,teleportId
};

struct land{
	landKind type;
	mapcnt belong;
	union{
		farm* farmx;
		resource* resx;
		portal* portx;
		challenge* challx;
		teleportCircle* telepx;
	};
	int locationX,locationY; // Row, column.
};

struct gamemap{
	land content[30][30]{};
	int sizx=0,sizy=0; // Number of rows, columns.
	mapcnt id;
	std::string name,bgmname;
	std::vector<std::pair<int,mapcnt>> neighborMap;
	void print() const;
};
extern gamemap world[mapcntCount];

void playHereBGM();
void challengeProcess(challenge &here,const std::string &mapName,bool resonance = false,const std::string &battleBgm = "");

void worldmove();

void daypass();
