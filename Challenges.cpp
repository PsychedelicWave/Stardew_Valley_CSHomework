#include"Challenges.h"

#include<cstring>
#include<string>

using namespace std;

static const vector<DungeonStage> dungeonStages[dungeonFloorCount] = {
	{
		{{Enemy1_1},125,40},
		{{Enemy1_2},175,50},
		{{Enemy1_1,Enemy1_2},245,60},
		{{Enemy1_1,Enemy1_1,Enemy1Boss},305,320}
	},
	{
		{{Enemy2_1,Enemy2_2},385,90},
		{{Enemy2_2,Enemy2_3},425,110},
		{{Enemy2_1,Enemy2_3},460,120},
		{{Enemy2_1,Enemy2_2,Enemy2_2},490,130},
		{{Enemy2_1,Enemy2_2,Enemy2Boss},610,1100}
	},
	{
		{{Enemy3_1,Enemy3_1,Enemy3_3},410,140},
		{{Enemy3_2,Enemy3_4},455,160},
		{{Enemy3_1,Enemy3_3,Enemy3_3},490,180},
		{{Enemy3_2,Enemy3_3,Enemy3_4},525,200},
		{{Enemy3_1,Enemy3_2,Enemy3_3,Enemy3Boss},650,2000}
	},
	{
		{{Enemy4_1,Enemy4_1,Enemy4_2},465,210},
		{{Enemy4_2,Enemy4_2,Enemy4_3},520,230},
		{{Enemy4_1,Enemy4_1,Enemy4_2,Enemy4_3},560,260},
		{{Enemy4_1,Enemy4_2,Enemy4_2,Enemy4_3},595,290},
		{{Enemy4_1,Enemy4_2,Enemy4_3,Enemy4_4},750,3250}
	},
	{
		{{Enemy5_1,Enemy5_2,Enemy5_3},540,310},
		{{Enemy5_2,Enemy5_2,Enemy5_3},600,350},
		{{Enemy5_1,Enemy5_1,Enemy5_2,Enemy5_3},650,400},
		{{Enemy5_1,Enemy5_2,Enemy5_3,Enemy5_4},695,450},
		{{Enemy5_1,Enemy5_2,Enemy5_3,Enemy5_5},865,6250}
	}
};

static bool cleared[dungeonFloorCount][5]{};

int dungeonStageCount(int floor){
	if(floor < 1 || floor > dungeonFloorCount)return 0;
	return static_cast<int>(dungeonStages[floor - 1].size());
}

const DungeonStage *dungeonStage(int floor,int stage){
	if(stage < 1 || stage > dungeonStageCount(floor))return nullptr;
	return &dungeonStages[floor - 1][stage - 1];
}

bool dungeonStageCleared(int floor,int stage){
	return dungeonStage(floor,stage) && cleared[floor - 1][stage - 1];
}

bool dungeonFinalCleared(int floor){
	return dungeonStageCleared(floor,dungeonStageCount(floor));
}

int unlockedDungeonFloor(){
	int floor = 1;
	while(floor < dungeonFloorCount && dungeonFinalCleared(floor))floor++;
	return floor;
}

int dungeonStageRepeatExp(int floor,int stage){
	if(floor != dungeonFloorCount || !dungeonFinalCleared(floor) || !dungeonStageCleared(floor,stage))return 0;
	return stage == dungeonStageCount(floor) ? 1000 : 300;
}

void resetDungeonProgress(){
	memset(cleared,0,sizeof(cleared));
}

void fightDungeonStage(int floor,int stage){
	const DungeonStage *entry = dungeonStage(floor,stage);
	if(!entry || floor > unlockedDungeonFloor())return;

	char_bat enemies[5]{};
	for(size_t i = 0;i < entry->enemies.size();i++)enemies[i] = enemyCatalog[entry->enemies[i]];
	string name = "Dungeon " + to_string(floor) + "-" + to_string(stage);
	if(stage == dungeonStageCount(floor))name += " - Final";
	Fight{}.fight(static_cast<int>(entry->enemies.size()),enemies,name,
		settle(0,dungeonStageRepeatExp(floor,stage),entry->gold,entry->exp,
			[floor,stage]{return !dungeonStageCleared(floor,stage);},
			[floor,stage]{cleared[floor - 1][stage - 1] = true;}));
}
