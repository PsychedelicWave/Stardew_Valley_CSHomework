#include"Animeach.h"
#include"gamemap.h"
#include"module.h"
#include"platform.h"
#include"savefile.h"
#include"setups.h"
#include"things.h"

#include<iostream>

using namespace std;

void mainmenu();

static bool startNewGame(){
	linepreep("Psychedelic_Wave Games",3000);
	string shorttime = "";
	bool fi = true;
	while(true){
		clearScreen();
		frameprintf("Psychedelic_Wave Games\n");
		if(fi){
			fi = false;goto SKIP_ATT;
		}
		if(player.name.find(" ") != -1){
			frameprintf("Please type no [Space]s.\n");
		}
		else if(shorttime == "METTACRIT" || shorttime == "MTC" || shorttime == "MIKE" || shorttime == "TRICK" || shorttime == "CORIN" || shorttime == "MART" || shorttime == "CART" || shorttime == "ALPHAS" || shorttime == "VOYAGER" || shorttime == "VOYAGER2" || shorttime == "VOYAGER_2" || shorttime == "VOYAGERII" || shorttime == "VOYAGER_II" || shorttime == ""){
			frameprintf("The name has already been chosen.\n");
		}
		else break;
		SKIP_ATT:;
		frameprintf("Your name:");
		drawframe();
		hideCursor(false);
		if(!getline(cin,player.name)){
			hideCursor(true);
			cin.clear();
			return false;
		}
		hideCursor(true);
		shorttime = code(player.name);
	}
	clearScreen();
	exprinp("The Legend ",3000);
	linepreep("of " + player.name,1000);
	frameprintf("\nPress [c] to start\n");
	drawframe();
	int intge;
	do{
		intge = GetDirection();
	}while(intge != 0);
	/*linepreep("Hello," + player.name + ",Let me introduce myself first.",4500);
	linepreep("My name is Mettacrit,the aside of the game.You can call me \"MTC\".",5000);
	linepreep("Before the adventure,let me tell you something first," + player.name + ".",6000);
	linepreep("You are a citizen of a big empire,\"The First Empire of Rolling Sky\",\"The RS\".",6500);
	linepreep("There is a special army in the empire,\"Flames\".",4000);
	linepreep("It's target is to keep the \"Flames\" of The RS when it's in danger......",6000);
	linepreep("......And try to rebuild the country.",3000);
	linepreep("After two years making great efforts,you get the qualification to The Flames.",6250);
	linepreep("Next,you'll have to face a lot of challenges,and try to become a soldier of this special army.",7500);
	linepreep("Now,goto the recruitment place immediately,and start the assessment!",5500);
*/
	char_ac(charapin[TravellerId]);
	return true;
}

int main(){
	platformInit();
	Loading();
	string error;
	const LoadResult result = loadGame(error);
	if(result == LoadResult::Failed){
		menu pmenu;
		pmenu.pre = [&]{
			frameprintf("Could not load the save.\n%s\n",error.c_str());
			frameprintf("Saving a new game will replace the current save.\n");
		};
		pmenu.footer = "Press [c] to exit the game";
		bool start = false;
		pmenu.add("Start a New Game",[&]{start = true;});
		showmenu(pmenu,[&]{return start;});
		if(!start){
			platformShutdown();
			return 0;
		}
	}
	if(result != LoadResult::Loaded && !startNewGame()){
		platformShutdown();
		return 0;
	}
	mainmenu();
	platformShutdown();
	return 0;
}

void mainmenu(){
	playHereBGM();
	funcvoid pre = [&]{
		frameprintfColor("Welcome,%s!       Lv.%d     ",player.name.c_str(),player.lv);
		if(player.lv < maxPlayerLevel)frameprintfColor("Exp:%d/%d",player.exp,lvneed[player.lv + 1]);
		else frameprintf("Max Level");
		frameprintfColor("\nDay:%-5dStamina:%d/%-4dgold:%-5d",player.day,player.stamina,player.maxstamina,player.gold);
	};
	menu pmenu;
	pmenu.pre = pre;
	pmenu.add("World",worldmove);
	pmenu.add("Battle Resonance",battleresonate);
	pmenu.add("Categories",upgrade);
	pmenu.add("Others",others);
	pmenu.footer = "Press [c] to exit the game";
	while(true){
		showmenu(pmenu);
		clearScreen();
		if(confirmmenu([]{frameprintf("Are you sure to exit the game?\n");}))break;
	}
	clearScreen();
	string error;
	if(saveGame(error))linepreep("Game saved.",1000);
	else{
		frameprintf("Could not save the game.\n%s",error.c_str());
		waitforreturn();
	}
}

