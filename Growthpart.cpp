#include "Growthpart.h"
#include "setups.h"

#include <cstdio>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool buy_prog(const shopthing &whatpro){
	if(whatpro.itemId < 0 || whatpro.itemId >= catalogCapacity)return false;
	if(whatpro.tybuy ? charapin[whatpro.itemId].id == -1 : weaponpin[whatpro.itemId].id == -1)return false;
	const string &name = whatpro.tybuy ? charapin[whatpro.itemId].name : weaponpin[whatpro.itemId].name;
	menu pmenu;
	pmenu.pre = [&]{
		printf("Are you sure to buy \"%s\" in %d gold?\n",name.c_str(),whatpro.sunning);
	};
	bool answered = false,confirmed = false;
	pmenu.add("Yes",[&]{confirmed = true;answered = true;});
	pmenu.add("No",[&]{answered = true;});
	showmenu(pmenu,[&]{return answered;});
	if(confirmed){
		clearScreen();
		if(player.gold < whatpro.sunning){
			linepreep("Your gold isn't enough!",3000);
			return false;
		}
		player.gold -= whatpro.sunning;
		if(whatpro.tybuy)charapin[whatpro.itemId].have = true;
		else weaponpin[whatpro.itemId].sumhave++;
		printf("You use %d gold to buy \"",whatpro.sunning);
		cout << name;
		printf("\".You left %d ",player.gold);
		linepreep("gold.",5000);
		return true;
	}
	return false;
}

void weaponshop(){
	menu pmenu;
	pmenu.pre = []{
		printf("Weapons Shop\n");
		printf("Gold:%d",player.gold);
	};
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	for(const shopthing &item : shopweapin){
		if(item.id == -1 || player.lv < item.nlv)continue;
		ostringstream label;
		label << left << setw(20) << weaponpin[item.itemId].name << item.sunning << "gold";
		pmenu.add(label.str(),[&item]{buy_prog(item);});
	}
	showmenu(pmenu);
}

