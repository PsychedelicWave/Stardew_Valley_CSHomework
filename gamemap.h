#pragma once

#include"setups.h"
#include"things.h"

enum gameItem{
	carrotId,carrotSeedId,pumpkinId,pumSeedId,woodId,rockId,mineId,axeId,hoeId,Count
};
constexpr int gameItemCount = static_cast<int>(gameItem::Count);
const std::string itemName[gameItemCount];

extern int categoryThings[gameItemCount];

enum class mapcnt{
	homeId,farmId,ForestId,Mine1Id,Mine2Id,Mine3Id,Mine4Id,Mine5Id,Count
};
constexpr int mapcntCount = static_cast<int>(mapcnt::Count);

struct farm{
	bool developed=false,planted=false;
	bool crop=false;//true:carrot false:pumpkin
	int days_to_harvest = 0;
};
extern farm farmland[12];

struct resource{
	short type;//0:tree 1:rock 2.mine
	int days_to_revive = 0;
};
extern resource resland[20];

struct land;

struct portal{
	funcbool unlockIdentity;
	land* transland;
};
extern portal portals[20];

struct challenge{
	std::vector<EnemyId> enemies;
	int gold,exp;
	portal* port = nullptr;
	bool cleared = false;
};

enum landKind{
	farmId,resId,wayid,portalId,wallId,monsterId,bedId,shopId,taskId
};

struct land{
	landKind type;
	mapcnt belong;
	union{
		farm* farmx;
		resource* resx;
		portal* portx;
		challenge* challx;
	};
	int locationX,locationY;
};

struct gamemap{
	land content[30][30]{};
	int sizx=0,sizy=0;
	std::string name;
	void print() const;
};
extern gamemap world[mapcntCount];

void daypass();
