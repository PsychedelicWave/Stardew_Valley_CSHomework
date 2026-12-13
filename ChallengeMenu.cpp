#include"ChallengeMenu.h"
#include"Challenges.h"
#include"Growthpart.h"

#include<string>

using namespace std;

static void dungeonfloormenu(int floor){
	if(floor < 1 || floor > unlockedDungeonFloor())return;
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Floor %d\nGold: %d\nNormal stages are optional.",floor,player.gold);
		pmenu.opts.clear();
		for(int stage = 1;stage <= dungeonStageCount(floor);stage++){
			const DungeonStage &entry = *dungeonStage(floor,stage);
			string label = to_string(floor) + "-" + to_string(stage);
			if(stage == dungeonStageCount(floor))label += " [Final]";
			if(dungeonStageCleared(floor,stage)){
				label += " [Cleared]   Repeat: 0 gold, " + to_string(dungeonStageRepeatExp(floor,stage)) + " EXP";
			}
			else label += "   First clear: " + to_string(entry.gold) + " gold, " + to_string(entry.exp) + " EXP";
			pmenu.add(label,[floor,stage]{
				if(manageteam_beforegame())fightDungeonStage(floor,stage);
			});
		}
	};
	showmenu(pmenu);
}

void dungeonmenu(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Dungeon\nDefeat a final stage to unlock the next floor.");
		pmenu.opts.clear();
		for(int floor = 1;floor <= dungeonFloorCount;floor++){
			string label = "Floor " + to_string(floor);
			if(floor > unlockedDungeonFloor())label += " [Locked]";
			else if(dungeonFinalCleared(floor))label += " [Final Cleared]";
			pmenu.add(label,[floor]{dungeonfloormenu(floor);},
				{{[floor]{return floor <= unlockedDungeonFloor();},
					"Defeat the final stage of Floor " + to_string(floor - 1) + " first."}});
		}
	};
	showmenu(pmenu);
}
