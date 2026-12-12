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
		if(whatpro.tybuy){
			character &who = charapin[whatpro.itemId];
			if(!who.have && who.wea)who.wea->sumhave++;
			who.have = true;
		}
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

static void waitforreturn(){
	frameprintf("\n\nPress [c] to return");
	drawframe();
	while(GetDirection() != 0){}
}

static void showinventory(menu &pmenu,const char *empty,const funcbool &exitmenu = falsefunc){
	if(pmenu.opts.empty()){
		clearScreen();
		pmenu.pre();
		frameprintf("%s",empty);
		waitforreturn();
		return;
	}
	showmenu(pmenu,exitmenu);
}

static string weaponlabel(const weapon &item,int &equipped){
	string name = item.name + " (" + to_string(item.sumhave);
	equipped = 0;
	for(const character &who : charapin){
		if(who.id == -1 || !who.have || who.wea != &item)continue;
		name += equipped == 0 ? ", Equipped by:" : ", ";
		name += who.name;
		equipped++;
	}
	return name + ")";
}

static void weaponchange(character &x){
	menu pmenu;
	pmenu.pre = [&]{frameprintf("Change %s's Weapon\n",x.name.c_str());};
	bool changed = false;
	for(weapon &item : weaponpin){
		if(item.id == -1 || item.sumhave <= 0)continue;
		int equipped;
		string name = weaponlabel(item,equipped);
		bool available = x.wea == &item || equipped < item.sumhave;
		pmenu.add(name,[&item,&x,&changed]{x.wea = &item;changed = true;},
			{make_pair([available]{return available;},"All copies of this weapon are equipped.")});
	}
	showinventory(pmenu,"No weapons owned.",[&]{return changed;});
}

static void characterinfo(character &x){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s\n",x.name.c_str());
		frameprintf("%-15s%-15s\n",("ATK: " + to_string(x.atk)).c_str(),("HP: " + to_string(x.hp)).c_str());
		frameprintf("%-15s%-15s\n",("DEF: " + to_string(x.def)).c_str(),("RES: " + to_string(x.res)).c_str());
		if(x.sk){
			frameprintf("\nSkill: %s   SP: %d/%d\n",x.sk->name.c_str(),x.sk->firsp,x.sk->needsp);
			frameprintf("%s\n",x.sk->descrip.empty() ? "No skill description." : x.sk->descrip.c_str());
		}
		else frameprintf("\nNo skill equipped.\n");
		frameprintf("\nEquipped weapon: %s",x.wea ? x.wea->name.c_str() : "None");
	};
	pmenu.add("Change the weapon",[&]{weaponchange(x);});
	showmenu(pmenu);
}

void charactermenu(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Characters\n");};
	for(character &who : charapin){
		if(who.id != -1 && who.have)pmenu.add(who.name,[&who]{characterinfo(who);});
	}
	showinventory(pmenu,"No characters owned.");
}

static void weaponinfo(const weapon &item){
	clearScreen();
	frameprintf("%s   ",item.name.c_str());
	for(int i = 0;i < item.star;i++)frameprintf("\u2605");
	frameprintf("\n%-15s%-15s\n",("ATK Bonus: " + to_string(item.atk)).c_str(),("DEF Bonus: " + to_string(item.def)).c_str());
	frameprintf("%-15s%-15s",("RES Bonus: " + to_string(item.res)).c_str(),(string("Type: ") + weaponkindname(item.kind)).c_str());
	waitforreturn();
}

void weaponmenu(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Weapons\n");};
	for(const weapon &item : weaponpin){
		if(item.id == -1 || item.sumhave <= 0)continue;
		int equipped;
		pmenu.add(weaponlabel(item,equipped),[&item]{weaponinfo(item);});
	}
	showinventory(pmenu,"No weapons owned.");
}
