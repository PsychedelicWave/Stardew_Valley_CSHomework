#include"Animeach.h"
#include"Growthpart.h"
#include"module.h"
#include"things.h"
#include"platform.h"

#include<cstdio>
#include<iostream>
#include<sstream>

using namespace std;

void mainmenu();

int main(){
	platformInit();
	Loading();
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
		hideCursor(true);
		getline(cin,player.name);
		hideCursor(false);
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
	playerteam.ch[0] = &charapin[TravellerId];
	weaponpin[SwordId].sumhave++;
	wea_ac(weaponpin[SwordId],charapin[TravellerId].name);
	mainmenu(); 
	platformShutdown();
	return 0;
}

void mainmenu(){
	funcvoid pre = [&]{
		frameprintf("Welcome,%s!       Lv.%d     Exp:%d",player.name.c_str(),player.lv,player.exp);
		if(player.lv < 100)frameprintf("/%d",lvneed[player.lv + 1]);
	};
	menu pmenu;
	pmenu.pre = pre;
	pmenu.add("Challenges",fights);
	pmenu.add("Shop",shop,{make_pair([]{return player.lv >= 5;},"You must get level 5!")});
	pmenu.add("Categories",upgrade);
	pmenu.add("Others",others);
	pmenu.footer = "Press [c] to exit the game";
	showmenu(pmenu);
}

