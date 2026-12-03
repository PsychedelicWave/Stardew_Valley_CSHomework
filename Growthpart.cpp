#include"Growthpart.h"
#include"setups.h"

#include<cstdio>
#include<iomanip>
#include<iostream>
#include<sstream>
#include<string>

using namespace std;

bool buy_prog(const shopthing &whatpro){
	if(whatpro.itemId < 0 || whatpro.itemId >= catalogCapacity)return false;
	if(whatpro.tybuy ? charapin[whatpro.itemId].id == -1 : weaponpin[whatpro.itemId].id == -1)return false;
	const string &name = whatpro.tybuy ? charapin[whatpro.itemId].name : weaponpin[whatpro.itemId].name;
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Are you sure to buy \"%s\" in %d gold?\n",name.c_str(),whatpro.sunning);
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
		frameprintf("You use %d gold to buy \"",whatpro.sunning);
		frameprintf("%s",name.c_str());
		frameprintf("\".You left %d ",player.gold);
		linepreep("gold.",5000);
		return true;
	}
	return false;
}

void weaponshop(){
	menu pmenu;
	pmenu.pre = []{
		frameprintf("Weapons Shop\n");
		frameprintf("Gold:%d",player.gold);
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

static void chooseteamchar(int pos){
	menu pmenu;
	pmenu.pre = []{frameprintf("Choose a character for this position\n");};
	bool chosen = false;
	for(character &who : charapin){
		if(who.id == -1 || !who.have)continue;
		bool selected = false;
		for(character *member : playerteam.ch){
			if(member == &who){
				selected = true;break;
			}
		}
		string name = who.name;
		if(selected)name += "   Selected";
		pmenu.add(name,[&who,&chosen,pos]{playerteam.ch[pos] = &who;chosen = true;},nullreq,selected ? truefunc : falsefunc);
	}
	pmenu.add("Clear This Position",[&]{playerteam.ch[pos] = &Nullchar;chosen = true;});
	showmenu(pmenu,[&]{return chosen;});
}

void manageteam(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Manage your Team\n");
		pmenu.opts.clear();
		for(int i = 0;i < 5;i++){
			character *who = playerteam.ch[i];
			pmenu.add(who == &Nullchar ? "EMPTY" : who->name,[i]{chooseteamchar(i);});
		}
	};
	showmenu(pmenu);
}

bool manageteam_beforegame(){
	menu pmenu;bool gamein = false;
	pmenu.pre = [&]{
		frameprintf("Manage your Team\n");
		pmenu.opts.clear();
		for(int i = 0;i < 5;i++){
			character *who = playerteam.ch[i];
			pmenu.add(who == &Nullchar ? "EMPTY" : who->name,[i]{chooseteamchar(i);});
		}
		pmenu.add("Start Battle",[&]{gamein = true;},{{[]{
			for(const character *who : playerteam.ch){
				if(who && who != &Nullchar)return true;
			}
			return false;
		},"You should at least add one character in your team"}});
	};
	showmenu(pmenu,[&]{return gamein;});
	return gamein;
}