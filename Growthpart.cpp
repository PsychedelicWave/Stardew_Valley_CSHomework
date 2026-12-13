#include"Growthpart.h"
#include"Challenges.h"
#include"setups.h"

#include<algorithm>
#include<cstdio>
#include<iomanip>
#include<iostream>
#include<sstream>
#include<string>
#include<utility>

using namespace std;

static bool validShopItem(const shopthing &item){
	if(item.id == -1 || item.itemId < 0 || item.itemId >= catalogCapacity || item.sunning < 0)return false;
	if(item.tybuy){
		const character &who = charapin[item.itemId];
		return who.id == item.itemId && who.wea;
	}
	return weaponpin[item.itemId].id == item.itemId;
}

static bool shopItemOwned(const shopthing &item){
	return item.tybuy ? charapin[item.itemId].have : weaponpin[item.itemId].sumhave > 0;
}

static bool shopItemUnlocked(const shopthing &item){
	return item.requiredFloor == 0 || dungeonFinalCleared(item.requiredFloor);
}

static const string &shopItemName(const shopthing &item){
	return item.tybuy ? charapin[item.itemId].name : weaponpin[item.itemId].name;
}

bool buy_prog(const shopthing &item){
	if(!validShopItem(item))return false;
	if(shopItemOwned(item) || !shopItemUnlocked(item) || player.gold < item.sunning){
		clearScreen();
		if(shopItemOwned(item))linepreep("You already own this item.",2000);
		else if(!shopItemUnlocked(item)){
			linepreep("Clear the final stage of Floor " + to_string(item.requiredFloor) + " first.",2000);
		}
		else linepreep("Your gold isn't enough!",3000);
		return false;
	}
	const string &name = shopItemName(item);
	const char *action = item.tybuy ? "hire" : "buy";
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Are you sure you want to %s \"%s\" for %d gold?\n",action,name.c_str(),item.sunning);
	};
	bool answered = false,confirmed = false;
	pmenu.add("Yes",[&]{confirmed = true;answered = true;});
	pmenu.add("No",[&]{answered = true;});
	showmenu(pmenu,[&]{return answered;});
	if(!confirmed)return false;

	player.gold -= item.sunning;
	if(item.tybuy){
		character &who = charapin[item.itemId];
		who.have = true;
		who.wea->sumhave++;
	}
	else weaponpin[item.itemId].sumhave++;

	clearScreen();
	frameprintf("%s \"%s\" for %d gold. ",item.tybuy ? "Hired" : "Bought",name.c_str(),item.sunning);
	linepreep("Gold remaining: " + to_string(player.gold),3000);
	return true;
}

static void openShop(const char *title,const shopthing (&items)[catalogCapacity]){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s\nGold: %d\n",title,player.gold);
		pmenu.opts.clear();
		for(const shopthing &item : items){
			if(!validShopItem(item))continue;
			const int star = item.tybuy ? charapin[item.itemId].star : weaponpin[item.itemId].star;
			ostringstream label;
			label << left << setw(24) << shopItemName(item) << star << "*  " << item.sunning << " gold";
			if(shopItemOwned(item))label << (item.tybuy ? "  (Hired)" : "  (Sold)");
			else if(!shopItemUnlocked(item))label << "  (Locked until Floor " << item.requiredFloor << " final clear)";
			pmenu.add(label.str(),[&item]{buy_prog(item);});
		}
	};
	showmenu(pmenu);
}

void charactershop(){openShop("Character Shop",shopcharpin);}

void weaponshop(){openShop("Weapons Shop",shopweapin);}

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


static void addTeamSlots(menu &pmenu){
	for(int i = 0;i < 5;i++){
		character *who = playerteam.ch[i];
		pmenu.add(who == &Nullchar ? "EMPTY" : who->name,[i]{chooseteamchar(i);});
	}
}

void manageteam(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Manage your Team\n");
		pmenu.opts.clear();
		addTeamSlots(pmenu);
	};
	showmenu(pmenu);
}

bool manageteam_beforegame(){
	menu pmenu;bool gamein = false;
	pmenu.pre = [&]{
		frameprintf("Manage your Team\n");
		pmenu.opts.clear();
		addTeamSlots(pmenu);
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

static vector<character*> weaponOwners(const weapon &item){
	vector<character*> owners;
	for(character &who : charapin){
		if(who.id != -1 && who.have && who.wea == &item)owners.push_back(&who);
	}
	return owners;
}

// Leave room for the selection marker in an 80-column terminal.
static const size_t weaponLabelMax = 72;

static string weaponlabel(const weapon &item,const vector<character*> &owners,bool shorten = true){
	const string stock = item.name + " (" + to_string(item.sumhave);
	if(owners.empty())return stock + ")";

	const string first = stock + ", Equipped by:" + owners.front()->name;
	string label = first;
	for(size_t i = 1;i < owners.size();i++)label += ", " + owners[i]->name;
	label += ")";
	if(!shorten || label.size() <= weaponLabelMax)return label;

	const string compact = first + " +" + to_string(owners.size() - 1) + ")";
	if(owners.size() > 1 && compact.size() <= weaponLabelMax)return compact;
	return stock + ", " + to_string(owners.size()) + " equipped)";
}

static bool exchangeWeapon(character &x,const weapon &item,const vector<character*> &owners){
	menu pmenu;
	pmenu.pre = [&]{frameprintf("No more %s left,exchange weapon with someone?",item.name.c_str());};
	pmenu.footer = "Press [c] to cancel";
	bool exchanged = false;
	for(character *owner : owners){
		pmenu.add(owner->name,[&x,owner,&exchanged]{
			swap(x.wea,owner->wea);
			exchanged = true;
		});
	}
	showmenu(pmenu,[&]{return exchanged;});
	return exchanged;
}

static void weaponchange(character &x){
	menu pmenu;
	pmenu.pre = [&]{frameprintf("Change %s's Weapon\n",x.name.c_str());};
	bool changed = false;
	for(weapon &item : weaponpin){
		if(item.id == -1 || item.sumhave <= 0 || item.kind != x.kind)continue;
		const auto owners = weaponOwners(item);
		string name = weaponlabel(item,owners);
		pmenu.add(name,[&item,&x,&changed,owners]{
			if(x.wea == &item || static_cast<int>(owners.size()) < item.sumhave){
				x.wea = &item;
				changed = true;
			}
			else changed = exchangeWeapon(x,item,owners);
		});
	}
	showinventory(pmenu,"No weapons owned.",[&]{return changed;});
}

static void printSkillDescription(const string &description){
	const size_t lineWidth = 70;
	istringstream paragraphs(description);
	string paragraph;
	while(getline(paragraphs,paragraph)){
		istringstream words(paragraph);
		string line,word;
		while(words >> word){
			if(!line.empty() && line.size() + 1 + word.size() > lineWidth){
				frameprintf("%s\n",line.c_str());
				line.clear();
			}
			if(!line.empty())line += ' ';
			line += word;
		}
		frameprintf("%s\n",line.c_str());
	}
}

static void characterinfo(character &x){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s\n",x.name.c_str());
		frameprintf("%-15s%-15s\n",("ATK: " + to_string(x.atk)).c_str(),("HP: " + to_string(x.hp)).c_str());
		frameprintf("%-15s%-15s\n",("DEF: " + to_string(x.def)).c_str(),("RES: " + to_string(x.res)).c_str());
		if(x.sk){
			frameprintf("\nSkill: %s   SP: %d/%d\n",x.sk->name.c_str(),x.sk->firsp,x.sk->needsp);
			printSkillDescription(x.sk->descrip.empty() ? "No skill description." : x.sk->descrip);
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
	const auto owners = weaponOwners(item);
	if(weaponlabel(item,owners,false).size() > weaponLabelMax){
		frameprintf("\nEquipped by:");
		for(const character *who : owners)frameprintf("\n%s",who->name.c_str());
	}
	waitforreturn();
}

void weaponmenu(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Weapons\n");};
	for(const weapon &item : weaponpin){
		if(item.id == -1 || item.sumhave <= 0)continue;
		pmenu.add(weaponlabel(item,weaponOwners(item)),[&item]{weaponinfo(item);});
	}
	showinventory(pmenu,"No weapons owned.");
}

static bool enemyAppearsOnFloor(EnemyId id,int floor){
	for(int stage = 1;stage <= dungeonStageCount(floor);stage++){
		const auto &enemies = dungeonStage(floor,stage)->enemies;
		if(find(enemies.begin(),enemies.end(),id) != enemies.end())return true;
	}
	return false;
}

static void enemyinfo(EnemyId id){
	const char_bat &x = enemyCatalog[id];
	clearScreen();
	frameprintf("%s\n",x.name.c_str());
	frameprintf("%-15s%-15s\n",("ATK: " + to_string(x.atk)).c_str(),("HP: " + to_string(x.maxhp)).c_str());
	frameprintf("%-15s%-15s\n",("DEF: " + to_string(x.def)).c_str(),("RES: " + to_string(x.res)).c_str());
	frameprintf("\nAppears on floors:");
	for(int floor = 1;floor <= dungeonFloorCount;floor++){
		if(enemyAppearsOnFloor(id,floor))frameprintf(" %d",floor);
	}
	if(x.sk.effect){
		frameprintf("\n\nSkill: %s   SP: %d/%d\n",x.sk.name.c_str(),x.sk.firsp,x.sk.needsp);
		printSkillDescription(x.sk.descrip.empty() ? "No skill description." : x.sk.descrip);
	}
	else frameprintf("\n\nNo skill equipped.");
	waitforreturn();
}

static void enemyfloormenu(int floor){
	menu pmenu;
	pmenu.pre = [floor]{frameprintf("Floor %d Enemies\n",floor);};
	for(int i = 0;i < EnemyCount;i++){
		const EnemyId id = static_cast<EnemyId>(i);
		if(enemyAppearsOnFloor(id,floor))pmenu.add(enemyCatalog[id].name,[id]{enemyinfo(id);});
	}
	showinventory(pmenu,"No enemies on this floor.");
}

void enemymenu(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Enemies\n");};
	for(int floor = 1;floor <= dungeonFloorCount;floor++){
		pmenu.add("Floor " + to_string(floor),[floor]{enemyfloormenu(floor);});
	}
	showmenu(pmenu);
}
