#include"module.h"
#include"ChallengeMenu.h"
#include"Growthpart.h"
#include"setups.h"
#include"platform.h"

#include<cstdio>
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
		frameprintf("\n\nLevel:%-14d",player.lv);
		frameprintf("Exp:%d",player.exp);
		if(player.lv < 100)frameprintf("/%d",lvneed[player.lv + 1]);
		frameprintf("\nGold:%-15d",player.gold);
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
			hideCursor(true);
			drawframe();
			getline(cin,cinstr);
			hideCursor(false);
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
		hideCursor(true);
		drawframe();
		getline(cin,player.per_sig);
		hideCursor(false);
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
	pmenu.add("Achievements",[]{linepreep("\nStill developing......",3000);});
	pmenu.add("Player Center",pl_cent);
	showmenu(pmenu);
}

void activity(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Events\n");};
	funcvoid comingsoon = []{linepreep("\nComing Soon......",3000);};
	pmenu.add("UNDERTALE Collection",comingsoon);
	pmenu.add("Arknights Collection",comingsoon);
	pmenu.add("Arcaea&Phigros Collection",comingsoon);
	showmenu(pmenu);
}

void shop(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Gold:%d\n",player.gold);};
	funcvoid stilldeveloping = []{linepreep("\nStill Developing......",3000);};
	pmenu.add("Characters",stilldeveloping);
	pmenu.add("Weapons",weaponshop);
	pmenu.add("Materials",stilldeveloping,
		{make_pair([]{return player.lv >= 7;},"You must get Level 7!")});
	showmenu(pmenu);
}

void fights(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Level:%d\n",player.lv);};
	pmenu.add("Main Story",Shift);
	pmenu.add("Gold Getting",Skadi,
		{make_pair([]{return player.lv >= 5;},"You must get Level 5!")});
	pmenu.add("Exp Getting",Sans,
		{make_pair([]{return player.lv >= 5;},"You must get Level 5!")});
	showmenu(pmenu);
}

void upgrade(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Categories\n");};
	pmenu.add("Manage your Team",manageteam);
	pmenu.add("Characters",charactermenu);
	pmenu.add("Weapons",weaponmenu);
	showmenu(pmenu);
}