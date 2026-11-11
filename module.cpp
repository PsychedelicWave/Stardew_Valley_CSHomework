#include"ChallengeMenu.cpp"
#include"Growthpart.cpp"
void settings(){
	menu pmenu;
	pmenu.pre = []{printf("Settings\n");};
	pmenu.add("Buy a Cheater",truefunc,"",[]{linepreep("\nYou liar!",3000);});
	pmenu.add("Shutdown the Computer",truefunc,"",[]{system("shutdown -s -t 0");});
	pmenu.add("Developer List",truefunc,"",[]{
		clearScreen();
		linepreep("Be built by Psychedelic_Wave",3000);
		linepreep("Story by [Now finding a writer!]",3000);
	});
	showmenu(pmenu);
}

void pl_cent(){
	menu pmenu;
	pmenu.pre = []{
		printf("Player Center\n\nName:");
		cout << player.name;
		printf("\nPersonal Signature:");
		cout << player.per_sig;
		printf("\n\nLevel:%-14d",player.lv);
		printf("Exp:%d/%d",player.exp,lvneed[player.lv + 1]);
		printf("\nGold:%-15d",player.gold);
		printf("Coupons:%d",player.coupon);
		printf("\nDiamonds:%-11d\n",player.diamond);
	};
	pmenu.add("Change your name",truefunc,"",[]{
		string shorttime,cinstr;
		bool fi = true;
		while(true){
			clearScreen();
			if(fi){
				fi = false;goto SKIP_ATT;
			}
			if(cinstr.find(" ") != -1){
				printf("Please type no [Space]s.\n");
			}
			else if(shorttime == "")break;
			else if(shorttime == "METTACRIT" || shorttime == "MTC" || shorttime == "MIKE" || shorttime == "TRICK" || shorttime == "CORIN" || shorttime == "MART" || shorttime == "CART" || shorttime == "ALPHAS" || shorttime == "VOYAGER" || shorttime == "VOYAGER2" || shorttime == "VOYAGER_2" || shorttime == "VOYAGERII" || shorttime == "VOYAGER_II"){
				printf("The name has already been chosen.\n");
			}
			else{
				player.name = cinstr;
				break;
			}
			SKIP_ATT:;
			printf("Type your new name below(Do not type anything to cancel):\n");
			hideCursor(true);
			getline(cin,cinstr);
			hideCursor(false);
			shorttime = code(cinstr);
		}
		clearScreen();
		printf("Change complete!Your new name:");
		stline(player.name,2000);
	});
	pmenu.add("Set up your Personal Signature",truefunc,"",[]{
		clearScreen();
		printf("Your old signature:");
		cout << player.per_sig;
		printf("\nType [ENTER] to show that you've finished.\n");
		hideCursor(true);
		getline(cin,player.per_sig);
		hideCursor(false);
		clearScreen();
		printf("Change complete!Your new Personal Signature:");
		stline(player.per_sig,2000);
	});
	showmenu(pmenu);
}

void others(){
	menu pmenu;
	pmenu.pre = []{printf("Others\n");};
	pmenu.add("Settings",truefunc,"",settings);
	pmenu.add("Achievements",truefunc,"",[]{linepreep("Still developing......",3000);});
	pmenu.add("Player Center",truefunc,"",pl_cent);
	showmenu(pmenu);
}

void activity(){
	menu pmenu;
	pmenu.pre = []{printf("Events\n");};
	funcvoid comingsoon = []{linepreep("Coming Soon......",3000);};
	pmenu.add("UNDERTALE Collection",truefunc,"",comingsoon);
	pmenu.add("Arknights Collection",truefunc,"",comingsoon);
	pmenu.add("Arcaea&Phigros Collection",truefunc,"",comingsoon);
	showmenu(pmenu);
}

void upgrade(){
	menu pmenu;
	pmenu.pre = []{printf("Level:%d    Exp:%d/%d\n",player.lv,player.exp,lvneed[player.lv + 1]);};
	pmenu.add("Characters",truefunc,"",upchar);
	pmenu.add("Weapons",truefunc,"",[]{
		if(player.lv < 5)linepreep("\nYou must get Level 5!",3000);
		else linepreep("Still Developing......",3000);
	});
	showmenu(pmenu);
}

void shop(){
	menu pmenu;
	pmenu.pre = []{printf("Gold:%d    Coupon:%d    Diamond:%d\n",player.gold,player.coupon,player.diamond);};
	pmenu.add("Characters",truefunc,"",[]{linepreep("Still Developing......",3000);});
	pmenu.add("Weapons",truefunc,"",weaponshop);
	pmenu.add("Materials",truefunc,"",[]{
		if(player.lv < 7)linepreep("\nYou must get Level 7!",3000);
		else linepreep("Still Developing......",3000);
	});
	showmenu(pmenu);
}

void fights(){
	menu pmenu;
	pmenu.pre = []{printf("Level:%d\n",player.lv);};
	pmenu.add("Main Story",truefunc,"",Shift);
	pmenu.add("Coupons/Gold Getting",truefunc,"",[]{
		if(player.lv < 5)linepreep("\nYou must get Level 5!",3000);
		else Skadi();
	});
	pmenu.add("Exp Getting",truefunc,"",[]{
		if(player.lv < 5)linepreep("\nYou must get Level 5!",3000);
		else Sans();
	});
	showmenu(pmenu);
}

