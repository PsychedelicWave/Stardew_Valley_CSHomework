#pragma once

#include"things.h"

#include<vector>

const int dungeonFloorCount = 5;

struct DungeonStage{
	std::vector<EnemyId> enemies;
	int gold,exp;
};

int dungeonStageCount(int floor);
const DungeonStage *dungeonStage(int floor,int stage);
bool dungeonStageCleared(int floor,int stage);
int dungeonStageRepeatExp(int floor,int stage);
int unlockedDungeonFloor();
bool dungeonFinalCleared(int floor);
void resetDungeonProgress();
void fightDungeonStage(int floor,int stage);
