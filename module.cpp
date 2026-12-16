#include"module.h"
#include"gamemap.h"
#include"Growthpart.h"
#include"savefile.h"
#include"setups.h"
#include"platform.h"
#include"things.h"

#include<algorithm>
#include<cstdlib>
#include<iostream>
#include<string>
#include<utility>

using namespace std;

void settings(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Settings\n");};
	pmenu.add("Buy a Cheater",[]{linepreep("\nYou liar!",3000);});
	pmenu.add("Shutdown the Computer",[]{system("shutdown -s -t 0");});
	pmenu.add("Developer List",[]{
		clearScreen();
		linepreep("Be built by Psychedelic_Wave",3000);
		linepreep("Story by [Now finding a writer!]",3000);
	});
	showmenu(pmenu);
}

void pl_cent(){
	menu pmenu;
	pmenu.pre = []{
		frameprintf("Player Center\n\nName:");
		frameprintf("%s",player.name.c_str());
		frameprintf("\nPersonal Signature:");
		frameprintf("%s",player.per_sig.c_str());
		frameprintfColor("\n\nLevel:%-14d",player.lv);
		if(player.lv < maxPlayerLevel)frameprintfColor("Exp:%d/%d",player.exp,lvneed[player.lv + 1]);
		else frameprintf("Max Level");
		frameprintfColor("\nGold:%-15d",player.gold);
	};
	pmenu.add("Change your name",[]{
		string shorttime,cinstr;
		bool fi = true;
		while(true){
			clearScreen();
			if(fi){
				fi = false;goto SKIP_ATT;
			}
			if(cinstr.find(" ") != -1){
				frameprintf("Please type no [Space]s.\n");
			}
			else if(shorttime == "")break;
			else if(shorttime == "METTACRIT" || shorttime == "MTC" || shorttime == "MIKE" || shorttime == "TRICK" || shorttime == "CORIN" || shorttime == "MART" || shorttime == "CART" || shorttime == "ALPHAS" || shorttime == "VOYAGER" || shorttime == "VOYAGER2" || shorttime == "VOYAGER_2" || shorttime == "VOYAGERII" || shorttime == "VOYAGER_II"){
				frameprintf("The name has already been chosen.\n");
			}
			else{
				player.name = cinstr;
				break;
			}
			SKIP_ATT:;
			frameprintf("Type your new name below(Do not type anything to cancel):\n");
			drawframe();
			hideCursor(false);
			if(!getline(cin,cinstr)){
				hideCursor(true);
				cin.clear();
				return;
			}
			hideCursor(true);
			shorttime = code(cinstr);
		}
		clearScreen();
		frameprintf("Change complete!Your new name:");
		linepreep(player.name,2000);
	});
	pmenu.add("Set up your Personal Signature",[]{
		clearScreen();
		frameprintf("Your old signature:");
		frameprintf("%s",player.per_sig.c_str());
		frameprintf("\nType [ENTER] to show that you've finished.\n");
		drawframe();
		hideCursor(false);
		string newSig;
		if(!getline(cin,newSig)){
			hideCursor(true);
			cin.clear();
			return;
		}
		player.per_sig = newSig;
		hideCursor(true);
		clearScreen();
		frameprintf("Change complete!Your new Personal Signature:");
		linepreep(player.per_sig,2000);
	});
	showmenu(pmenu);
}

void others(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Others\n");};
	pmenu.add("Settings",settings);
	pmenu.add("Player Center",pl_cent);
	pmenu.add("Save Game",[]{
		clearScreen();
		string error;
		if(saveGame(error))frameprintf("Game saved.");
		else frameprintf("Could not save the game.\n%s",error.c_str());
		waitforreturn();
	});
	showmenu(pmenu);
}

void shop(){
	menu pmenu;
	pmenu.pre = []{frameprintfColor("Gold:%d\n",player.gold);};
	const vector<pair<funcbool,string> > shopReq = {
		{miningSuppliesAccepted,"Turn in Gather Mining Supplies first."}
	};
	pmenu.add("Characters",charactershop,shopReq);
	pmenu.add("Weapons",weaponshop,shopReq);
	pmenu.add("Materials",materialshop);
	pmenu.add("Sell Products",sellshop);
	showmenu(pmenu);
}

void upgrade(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Categories\n");};
	pmenu.add("Manage your Team",manageteam);
	pmenu.add("Characters",charactermenu);
	pmenu.add("Weapons",weaponmenu);
	pmenu.add("Enemies",enemymenu);
	pmenu.add("Stocks",categorymenu);
	showmenu(pmenu);
}

static void openMapResonance(int mapIdx){
	menu pmenu;
	const gamemap &area = world[mapIdx];
	pmenu.pre = [&]{frameprintf("Battle Resonance - %s\n",area.name.c_str());};
	vector<challenge*> stages;
	for(int r = 0;r < area.sizx;r++){
		for(int c = 0;c < area.sizy;c++){
			const land &tile = area.content[r][c];
			if(tile.type == monsterId && tile.challx && tile.challx->cleared)stages.push_back(tile.challx);
		}
	}
	sort(stages.begin(),stages.end(),[](const challenge *a,const challenge *b){return a->order < b->order;});
	for(challenge *stage : stages){
		const string label = !stage->title.empty() ? stage->title : (stage->port ? "Final Challenge" : "Challenge");
		pmenu.add(label,[stage,&area]{challengeProcess(*stage,area.name,true,area.bgmname);});
	}
	showmenu(pmenu);
}

void battleresonate(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Battle Resonance\n");
		pmenu.opts.clear();
		for(int m = 0;m < mapcntCount;m++){
			const gamemap &area = world[m];
			bool anyCleared = false;
			for(int r = 0;r < area.sizx && !anyCleared;r++){
				for(int c = 0;c < area.sizy;c++){
					const land &tile = area.content[r][c];
					if(tile.type == monsterId && tile.challx && tile.challx->cleared){
						anyCleared = true;
						break;
					}
				}
			}
			if(anyCleared)pmenu.add(area.name,[m]{openMapResonance(m);});
		}
		if(pmenu.opts.empty())frameprintf("\nNo cleared stages yet.\n");
	};
	showmenu(pmenu);
}
