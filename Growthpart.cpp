#include"Growthpart.h"
#include"Animeach.h"
#include"setups.h"
#include"things.h"
#include"fight.h"

#include<iomanip>
#include<sstream>
#include<string>
#include<utility>

using namespace std;

static void characterinfo(character &x,bool allowWeaponChange = true);
static void weaponinfo(const weapon &item);

static bool validShopItem(const shopthing &item){
	if(item.id == -1 || item.itemId < 0 || item.sunning < 0)return false;
	switch(item.tybuy){
		case shopWeapon:return item.itemId < catalogCapacity && weaponpin[item.itemId].id == item.itemId;
		case shopCharacter:{
			if(item.itemId >= catalogCapacity)return false;
			const character &who = charapin[item.itemId];
			return who.id == item.itemId && who.wea;
		}
		case shopItem:return item.itemId < gameItemCount && categoryThings[item.itemId].id == item.itemId;
	}
	return false;
}

static bool shopItemOwned(const shopthing &item){
	switch(item.tybuy){
		case shopWeapon:return false;
		case shopCharacter:return charapin[item.itemId].have;
		case shopItem:{
			const gameitem &stock = categoryThings[item.itemId];
			return stock.equippable && stock.stock > 0;
		}
	}
	return false;
}

static const string &shopItemName(const shopthing &item){
	if(item.tybuy == shopItem)return categoryThings[item.itemId].name;
	if(item.tybuy == shopCharacter)return charapin[item.itemId].name;
	return weaponpin[item.itemId].name;
}

bool buy_prog(const shopthing &item){
	if(!validShopItem(item))return false;
	if(shopItemOwned(item) || player.gold < item.sunning){
		clearScreen();
		if(shopItemOwned(item))linepreep("You already own this item.",2000);
		else linepreep("Your gold isn't enough!",3000);
		return false;
	}
	const string &name = shopItemName(item);
	if(item.tybuy == shopItem){
		clearScreen();
		if(!confirmmenu([&]{frameprintf("Buy 1 %s for %d gold?\n",name.c_str(),item.sunning);}))return false;
		player.gold -= item.sunning;
		categoryThings[item.itemId].stock++;
		return true;
	}

	const bool hiring = item.tybuy == shopCharacter;
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s\nPrice: %d gold\nGold: %d\n",name.c_str(),item.sunning,player.gold);
	};
	pmenu.footer = "Press [c] to cancel";
	bool confirmed = false;
	pmenu.add("See Info",[&]{
		if(hiring)characterinfo(charapin[item.itemId],false);
		else weaponinfo(weaponpin[item.itemId]);
	});
	pmenu.add(hiring ? "Hire" : "Buy",[&]{
		clearScreen();
		confirmed = confirmmenu([&]{
			frameprintf("%s \"%s\" for %d gold?\n",hiring ? "Hire" : "Buy",name.c_str(),item.sunning);
		});
	});
	showmenu(pmenu,[&]{return confirmed;});
	if(!confirmed)return false;

	player.gold -= item.sunning;
	if(hiring){
		character &who = charapin[item.itemId];
		who.have = true;
		who.wea->sumhave++;
	}
	else weaponpin[item.itemId].sumhave++;

	clearScreen();
	frameprintf("%s \"%s\" for %d gold. ",hiring ? "Hired" : "Bought",name.c_str(),item.sunning);
	linepreep("Gold remaining: " + to_string(player.gold),3000);
	return true;
}

template<size_t N>
static void openShop(const char *title,const shopthing (&items)[N]){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s\nGold: %d\n",title,player.gold);
		pmenu.opts.clear();
		for(const shopthing &item : items){
			if(!validShopItem(item))continue;
			const bool owned = shopItemOwned(item);
			ostringstream label;
			if(item.tybuy == shopItem){
				const gameitem &stock = categoryThings[item.itemId];
				label << stock.name << " (" << stock.stock << " owned) - " << item.sunning << " gold";
				pmenu.add(label.str(),[&item]{buy_prog(item);},nullreq,owned ? truefunc : falsefunc);
				continue;
			}
			const bool hiring = item.tybuy == shopCharacter;
			const int star = hiring ? charapin[item.itemId].star : weaponpin[item.itemId].star;
			label << left << setw(24) << shopItemName(item) << star << "*  " << item.sunning << " gold";
			if(hiring && owned)label << "  (Hired)";
			else if(!hiring && weaponpin[item.itemId].sumhave > 0)label << "  (" << weaponpin[item.itemId].sumhave << " owned)";
			pmenu.add(label.str(),[&item]{buy_prog(item);});
		}
	};
	showmenu(pmenu);
}

void charactershop(){openShop("Character Shop",shopcharpin);}

void weaponshop(){openShop("Weapons Shop",shopweapin);}
void materialshop(){openShop("Materials",shopitempin);}

struct MaterialPrice{
	gameItemId id;
	int price;
};

void sellshop(){
	const MaterialPrice prices[] = {{carrotId,20},{pumpkinId,55},{woodId,5},{rockId,2},{mineId,8}};
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Sell Products\nGold: %d\n",player.gold);
		pmenu.opts.clear();
		for(const MaterialPrice &entry : prices){
			gameitem &item = categoryThings[entry.id];
			if(item.stock <= 0)continue;
			const int price = entry.price;
			string label = item.name+" ("+to_string(item.stock)+" owned) - "+to_string(price)+" gold";
			pmenu.add(label,[&item,price]{
				clearScreen();
				if(confirmmenu([&]{frameprintf("Sell 1 %s for %d gold?\n",item.name.c_str(),price);})){
					item.stock--;
					player.gold += price;
				}
			});
		}
		if(pmenu.opts.empty())frameprintf("\nYou have nothing to sell.\n");
	};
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
		pmenu.add("",nullfunc,nullreq,truefunc);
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

static const char *characterClassName(int kind){
	switch(kind){
		case RifleKind:return "Sniper";
		case WandKind:return "Wizard";
		case SwordKind:return "Knight";
		case ArmorKind:return "Defender";
		default:return "Unknown";
	}
}

static void characterinfo(character &x,bool allowWeaponChange/*=true*/){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s   [%s]   ",x.name.c_str(),characterClassName(x.kind));
		for(int i = 0;i < x.star;i++)frameprintf("\u2605");
		frameprintf("\n");
		frameprintf("%-15s%-15s\n",("ATK: " + to_string(x.atk)).c_str(),("HP: " + to_string(x.hp)).c_str());
		frameprintf("%-15s%-15s\n",("DEF: " + to_string(x.def)).c_str(),("RES: " + to_string(x.res)).c_str());
		if(x.sk){
			frameprintf("\nSkill: %s   SP: %d/%d\n",x.sk->name.c_str(),x.sk->firsp,x.sk->needsp);
			printSkillDescription(x.sk->descrip.empty() ? "No skill description." : x.sk->descrip);
		}
		else frameprintf("\nNo skill equipped.\n");
		frameprintf("\nEquipped weapon: %s",x.wea ? x.wea->name.c_str() : "None");
	};
	if(!allowWeaponChange){
		clearScreen();
		pmenu.pre();
		waitforreturn();
		return;
	}
	pmenu.add("Change the weapon",[&]{weaponchange(x);});
	showmenu(pmenu);
}

void charactermenu(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Characters\n");};
	for(character &who : charapin){
		if(who.id == -1)continue;
		string name = who.have ? who.name : who.name + "   (Not Owned)";
		pmenu.add(name,[&who]{characterinfo(who,who.have);});
	}
	showmenu(pmenu);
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

void enemyinfo(EnemyId id){
	const char_bat &x = enemyCatalog[id];
	clearScreen();
	frameprintf("%s\n",x.name.c_str());
	frameprintf("%-15s%-15s\n",("ATK: " + to_string(x.atk)).c_str(),("HP: " + to_string(x.maxhp)).c_str());
	frameprintf("%-15s%-15s\n",("DEF: " + to_string(x.def)).c_str(),("RES: " + to_string(x.res)).c_str());
	if(x.combo > 1)frameprintf("Combo: %dx   ",x.combo);
	if(x.revive > 0)frameprintf("Revive: %dx",x.revive);
	if(x.sk.effect){
		frameprintf("\n\nSkill: %s   SP: %d/%d\n",x.sk.name.c_str(),x.sk.firsp,x.sk.needsp);
		printSkillDescription(x.sk.descrip.empty() ? "No skill description." : x.sk.descrip);
	}
	else frameprintf("\n\nNo skill equipped.");
	waitforreturn();
}

void enemymenu(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Enemies\n");};
	for(int i = 0;i < EnemyCount;i++){
		const EnemyId id = static_cast<EnemyId>(i);
		pmenu.add(enemyCatalog[id].name,[id]{enemyinfo(id);});
	}
	showmenu(pmenu);
}

static void equipitmenu(gameitem &item){
	if(!item.equippable || item.stock <= 0)return;
	const bool equipped = player.equipment == &item;
	clearScreen();
	if(confirmmenu([&]{frameprintf("%s %s?\n",equipped ? "Unequip" : "Equip",item.name.c_str());})){
		player.equipment = equipped ? nullptr : &item;
	}
}

static void eatitmenu(gameitem &item){
	if(!item.edible || item.stock <= 0)return;
	clearScreen();
	if(confirmmenu([&]{frameprintf("Eat one %s?\n",item.name.c_str());})){
		item.stock--,player.stamina = min(player.maxstamina,player.stamina+item.edible);
	}
}

void categorymenu(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Stock\nEquipped tool: %s\n",player.equipment ? player.equipment->name.c_str() : "None");
		pmenu.opts.clear();
		for(gameitem &item : categoryThings){
			if(item.stock <= 0)continue;
			pmenu.add(item.name+" ("+to_string(item.stock)+")",[&item]{
				if(item.edible > 0)eatitmenu(item);
				else equipitmenu(item);
			});
		}
		if(pmenu.opts.empty())frameprintf("Empty Stock!");
	};
	showmenu(pmenu);
}

static const char *taskStatus(const task &item){
	if(item.accepted)return "Accepted";
	return item.judgeAccompolished() ? "Ready" : "In Progress";
}

static void printTaskInfo(const task &item){
	frameprintf("%s [%s]\n%s\n",item.name.c_str(),taskStatus(item),item.descrip.c_str());
	frameprintf("\nRewards\n");
	if(item.award.goldex)frameprintf("%d gold\n",item.award.goldex);
	if(item.award.exp)frameprintf("%d EXP\n",item.award.exp);
	if(item.weaponReward)frameprintf("%d-star %s\n",item.weaponReward->star,item.weaponReward->name.c_str());
}

static void taskinfo(task &item){
	clearScreen();
	if(item.accepted || !item.judgeAccompolished()){
		printTaskInfo(item);
		waitforreturn();
		return;
	}
	if(!confirmmenu([&]{
		printTaskInfo(item);
		frameprintf("\nTurn in this task?\n");
	}))return;

	item.accepted = true;
	if(item.weaponReward){
		item.weaponReward->sumhave++;
		if(item.weaponRecipient)item.weaponRecipient->wea = item.weaponReward;
	}
	if(item.award.goldex || item.award.exp || !item.weaponReward){
		clearScreen();
		frameprintf("Task completed!\n");
		reward_ac(item.award);
	}
	if(item.weaponReward)wea_ac(*item.weaponReward,item.weaponRecipient ? item.weaponRecipient->name : "");
}

void taskmenu(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Task Station\n");
		pmenu.opts.clear();
		for(task &item : alltasks){
			pmenu.add(item.name+" ["+taskStatus(item)+"]",[&item]{taskinfo(item);},
				nullreq,[&item]{return item.accepted;});
		}
	};
	showmenu(pmenu);
}
