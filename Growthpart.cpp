#include"Growthpart.h"
#include"Animeach.h"
#include"gamemap.h"
#include"setups.h"
#include"things.h"
#include"fight.h"

#include<algorithm>
#include<sstream>
#include<string>
#include<utility>

using namespace std;

static void characterinfo(character &x,bool allowWeaponChange = true);
static void weaponinfo(const weapon &item);
static const char *characterClassName(int kind);

static bool validShopItem(const shopthing &item){
	// Check whether a shopthing slot is initialized and points to a valid catalog entry.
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
	// Return true if this unique shop listing is already owned (hired character or owned equippable tool).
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
	// Resolve the plain catalog name of a shopthing from its corresponding catalog array.
	if(item.tybuy == shopItem)return categoryThings[item.itemId].name;
	if(item.tybuy == shopCharacter)return charapin[item.itemId].name;
	return weaponpin[item.itemId].name;
}

static string shopItemDisplayName(const shopthing &item){
	// Resolve the display name of a shopthing, applying rarity color for character and 5/6-star weapon listings.
	if(item.tybuy == shopCharacter)return charapin[item.itemId].displayName();
	if(item.tybuy == shopWeapon)return weaponpin[item.itemId].displayName();
	return shopItemName(item);
}

bool buy_prog(const shopthing &item){
	// Run the preview/confirmation purchase flow for one shop listing; returns true if bought.
	if(!validShopItem(item))return false;
	if(shopItemOwned(item) || player.gold < item.sunning){
		clearScreen();
		if(shopItemOwned(item))linepreep("You already own this item.",2000);
		else linepreep("Your gold isn't enough!",3000);
		return false;
	}
	const string name = shopItemDisplayName(item);
	if(item.tybuy == shopItem){
		clearScreen();
		if(!confirmmenu([&]{frameprintfColor("Buy %d %s for %d gold?\n",1,name.c_str(),item.sunning);}))return false;
		player.gold -= item.sunning;
		categoryThings[item.itemId].stock++;
		return true;
	}

	const bool hiring = item.tybuy == shopCharacter;
	menu pmenu;
	pmenu.pre = [&]{
		frameprintfColor("%s\nPrice: %d gold\nGold: %d\n",name.c_str(),item.sunning,player.gold);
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
			frameprintfColor("%s \"%s\" for %d gold?\n",hiring ? "Hire" : "Buy",name.c_str(),item.sunning);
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
	frameprintfColor("%s \"%s\" for %d gold. ",hiring ? "Hired" : "Bought",name.c_str(),item.sunning);
	linepreep("Gold remaining: " + colorNum(player.gold),3000);
	return true;
}

template<size_t N>
static void openShop(const char *title,const shopthing (&items)[N]){
	// Display an interactive shop menu backed by fixed-size catalog array items.
	menu pmenu;
	pmenu.pre = [&]{
		frameprintfColor("%s\nGold: %d\n",title,player.gold);
		pmenu.opts.clear();
		for(const shopthing &item : items){
			if(!validShopItem(item))continue;
			const bool owned = shopItemOwned(item);
			ostringstream label;
			if(item.tybuy == shopItem){
				const gameitem &stock = categoryThings[item.itemId];
				label << stock.name << " (" << colorNum(stock.stock) << " owned) - " << colorNum(item.sunning) << " gold";
				pmenu.add(label.str(),[&item]{buy_prog(item);},nullreq,owned ? truefunc : falsefunc);
				continue;
			}
			const bool hiring = item.tybuy == shopCharacter;
			const int star = hiring ? charapin[item.itemId].star : weaponpin[item.itemId].star;
			const string &plainName = shopItemName(item);
			const size_t pad = plainName.size() < 24 ? 24 - plainName.size() : 1;
			label << shopItemDisplayName(item) << string(pad,' ') << colorNum(star) << "*  " << colorNum(item.sunning) << " gold";
			if(hiring && owned)label << "  (Hired)";
			else if(!hiring && weaponpin[item.itemId].sumhave > 0)label << "  (" << colorNum(weaponpin[item.itemId].sumhave) << " owned)";
			pmenu.add(label.str(),[&item]{buy_prog(item);},nullreq,(hiring && owned) ? truefunc : falsefunc);
		}
	};
	showmenu(pmenu);
}

void charactershop(){openShop("Character Shop",shopcharpin);} // Open the character hiring shop.

void weaponshop(){openShop("Weapons Shop",shopweapin);} // Open the weapon shop.
void materialshop(){openShop("Materials",shopitempin);} // Open the seeds/tools shop.

struct MaterialPrice{
	gameItemId id;
	int price;
};

void sellshop(){
	// Open the selling menu for crops and gathered materials currently in stock.
	const MaterialPrice prices[] = {{carrotId,20},{pumpkinId,55},{woodId,5},{rockId,2},{mineId,8}};
	menu pmenu;
	pmenu.pre = [&]{
		frameprintfColor("Sell Products\nGold: %d\n",player.gold);
		pmenu.opts.clear();
		for(const MaterialPrice &entry : prices){
			gameitem &item = categoryThings[entry.id];
			if(item.stock <= 0)continue;
			const int price = entry.price;
			string label = item.name+" ("+colorNum(item.stock)+" owned) - "+colorNum(price)+" gold";
			pmenu.add(label,[&item,price]{
				clearScreen();
				if(confirmmenu([&]{frameprintfColor("Sell %d %s for %d gold?\n",1,item.name.c_str(),price);})){
					item.stock--;
					player.gold += price;
				}
			});
		}
		if(pmenu.opts.empty())frameprintf("\nYou have nothing to sell.\n");
	};
	showmenu(pmenu);
}

static int findTeamSlot(const character &who){
	// Return who's current party slot index (0-4), or -1 if not in playerteam.
	for(int i = 0;i < 5;i++){
		if(playerteam.ch[i] == &who)return i;
	}
	return -1;
}

static void chooseTeamCharByClass(int pos,int kind,bool &chosen){
	// Pick an owned character of class kind for slot pos (swapping if already in team); [b] opens character info.
	menu pmenu;
	vector<character*> entries;
	pmenu.pre = [kind]{frameprintf("Choose a character - %s\n",characterClassName(kind));};
	pmenu.footer = "Press [b] to view info | Press [c] to return";
	for(character &who : charapin){
		if(who.id == -1 || !who.have || who.kind != kind)continue;
		entries.push_back(&who);
		string name = who.displayName();
		if(findTeamSlot(who) != -1)name += "   In Team";
		pmenu.add(name,[&who,&chosen,pos]{
			const int existing = findTeamSlot(who);
			if(existing != -1)swap(playerteam.ch[pos],playerteam.ch[existing]);
			else playerteam.ch[pos] = &who;
			chosen = true;
		});
	}
	pmenu.onBIndex = [&entries](int idx){
		if(idx >= 0 && idx < static_cast<int>(entries.size()))characterinfo(*entries[idx]);
	};
	showinventory(pmenu,"No owned characters in this class.",[&]{return chosen;});
}

static void chooseteamchar(int pos){
	// Choose a class (or clear) to assign an owned character to party slot pos (0-4).
	menu pmenu;
	pmenu.pre = []{frameprintf("Choose a character for this position\n");};
	bool chosen = false;
	const int classes[] = {SwordKind,WandKind,RifleKind,ArmorKind};
	for(int kind : classes){
		pmenu.add(characterClassName(kind),[pos,kind,&chosen]{chooseTeamCharByClass(pos,kind,chosen);});
	}
	pmenu.add("Clear This Position",[&]{playerteam.ch[pos] = &Nullchar;chosen = true;});
	showmenu(pmenu,[&]{return chosen;});
}

static void attachTeamInfoHotkey(menu &pmenu){
	// Bind [b] on a team-slot menu to inspect the highlighted non-empty party member.
	pmenu.footer = "Press [b] to view info | Press [c] to return";
	pmenu.onBIndex = [](int idx){
		if(idx >= 0 && idx < 5 && playerteam.ch[idx] && playerteam.ch[idx] != &Nullchar){
			characterinfo(*playerteam.ch[idx]);
		}
	};
}

static void addTeamSlots(menu &pmenu){
	// Populate pmenu with the five party slot entries bound to chooseteamchar.
	for(int i = 0;i < 5;i++){
		character *who = playerteam.ch[i];
		pmenu.add(who == &Nullchar ? "EMPTY" : who->displayName(),[i]{chooseteamchar(i);});
	}
}

void manageteam(){
	// Open the standalone team-editing menu from the main menu.
	menu pmenu;
	attachTeamInfoHotkey(pmenu);
	pmenu.pre = [&]{
		frameprintf("Manage your Team\n");
		pmenu.opts.clear();
		addTeamSlots(pmenu);
	};
	showmenu(pmenu);
}

bool manageteam_beforegame(){
	// Open the pre-battle team-editing menu with a Start Battle option; returns true to begin combat.
	menu pmenu;bool gamein = false;
	attachTeamInfoHotkey(pmenu);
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
	// Collect all owned characters currently equipping item.
	vector<character*> owners;
	for(character &who : charapin){
		if(who.id != -1 && who.have && who.wea == &item)owners.push_back(&who);
	}
	return owners;
}

// Leave room for the selection marker in an 80-column terminal.
static const size_t weaponLabelMax = 72;

static string weaponlabel(const weapon &item,const vector<character*> &owners,bool shorten = true){
	// Format a weapon list entry with stock count and current wearers.
	// owners: characters equipping item; shorten: compact long wearer lists to fit 80 columns.
	const string stock = item.displayName() + " (" + colorNum(item.sumhave);
	if(owners.empty())return stock + ")";

	const string first = stock + ", Equipped by:" + owners.front()->displayName();
	string label = first;
	for(size_t i = 1;i < owners.size();i++)label += ", " + owners[i]->displayName();
	label += ")";
	if(!shorten || visibleWidth(label) <= weaponLabelMax)return label;

	const string compact = first + " " + CLR_BLUE + "+" + to_string(owners.size() - 1) + CLR_RESET + ")";
	if(owners.size() > 1 && visibleWidth(compact) <= weaponLabelMax)return compact;
	return stock + ", " + colorNum(static_cast<int>(owners.size())) + " equipped)";
}

static bool exchangeWeapon(character &x,const weapon &item,const vector<character*> &owners){
	// Prompt to swap x's weapon with one of owners when every owned copy of item is already equipped.
	menu pmenu;
	pmenu.pre = [&]{frameprintf("No more %s left,exchange weapon with someone?",item.displayName().c_str());};
	pmenu.footer = "Press [c] to cancel";
	bool exchanged = false;
	for(character *owner : owners){
		pmenu.add(owner->displayName(),[&x,owner,&exchanged]{
			swap(x.wea,owner->wea);
			exchanged = true;
		});
	}
	showmenu(pmenu,[&]{return exchanged;});
	return exchanged;
}

static void weaponchange(character &x){
	// Open the menu to equip or swap any owned weapon matching character x's class.
	menu pmenu;
	pmenu.pre = [&]{frameprintf("Change %s's Weapon\n",x.displayName().c_str());};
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
	// Word-wrap a multi-paragraph skill description to 70 columns into the frame buffer.
	const size_t lineWidth = 70;
	istringstream paragraphs(description);
	string paragraph;
	while(getline(paragraphs,paragraph)){
		istringstream words(paragraph);
		string line,word;
		while(words >> word){
			if(!line.empty() && visibleWidth(line) + 1 + visibleWidth(word) > lineWidth){
				frameprintf("%s\n",colorizeValues(line).c_str());
				line.clear();
			}
			if(!line.empty())line += ' ';
			line += word;
		}
		frameprintf("%s\n",colorizeValues(line).c_str());
	}
}

void printSkillHeader(const skill &sk){
	// Render a 2-line aligned skill header (name/SP/duration, then detached/action flags) and wrapped body.
	const string title = "Skill: " + sk.name;
	const string plainSp = "SP: " + to_string(sk.firsp) + "/" + to_string(sk.needsp);
	const string coloredSp = "SP: " + colorNum(sk.firsp) + "/" + colorNum(sk.needsp);
	const size_t spPad = plainSp.size() < 14 ? 14 - plainSp.size() : 1;
	if(title.size() >= 37)frameprintf("%s  %s%s",title.c_str(),coloredSp.c_str(),string(spPad,' ').c_str());
	else frameprintf("%-38s%s%s",title.c_str(),coloredSp.c_str(),string(spPad,' ').c_str());
	if(sk.last > 0)frameprintfColor("Duration: %d",sk.last);
	else if(sk.last < 0)frameprintf("Duration: Permanent");
	frameprintf("\n");
	const char *modeTag = sk.last == 0 ? "Type: Instant"
		: (sk.last < 0 ? "Type: Passive" : (sk.hindertick ? "Type: Detached" : "Type: Non-Detached"));
	const char *actTag = sk.consumeact ? "Action: Action-Consuming" : "Action: Action-Free";
	frameprintf("%-38s%s\n",modeTag,actTag);
	printSkillDescription(sk.descrip.empty() ? "No skill description." : sk.descrip);
}

static const char *characterClassName(int kind){
	// Map a character's WeaponKind enum value to its class title.
	switch(kind){
		case RifleKind:return "Sniper";
		case WandKind:return "Wizard";
		case SwordKind:return "Knight";
		case ArmorKind:return "Defender";
		default:return "Unknown";
	}
}

static void characterinfo(character &x,bool allowWeaponChange/*=true*/){
	// Display character x's stats, skill, and weapon.
	// allowWeaponChange: false for read-only shop/unowned previews without the Change Weapon menu.
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("%s   [%s]   ",x.displayName().c_str(),characterClassName(x.kind));
		for(int i = 0;i < x.star;i++)frameprintf("\u2605");
		frameprintf("\n");
		frameprintfColor("ATK: %-10dHP: %d\n",x.atk,x.hp);
		frameprintfColor("DEF: %-10dRES: %d\n",x.def,x.res);
		if(x.sk){
			frameprintf("\n");
			printSkillHeader(*x.sk);
		}
		else frameprintf("\nNo skill equipped.\n");
		frameprintf("\nEquipped weapon: %s",x.wea ? x.wea->displayName().c_str() : "None");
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

static void openCharacterClassMenu(int kind){
	// List all characters belonging to WeaponKind class kind (marking unowned ones) and open their info screens.
	// kind: WeaponKind enum selecting the class category.
	menu pmenu;
	pmenu.pre = [kind]{frameprintf("Characters - %s\n",characterClassName(kind));};
	for(character &who : charapin){
		if(who.id == -1 || who.kind != kind)continue;
		string name = who.have ? who.displayName() : who.displayName() + "   (Not Owned)";
		pmenu.add(name,[&who]{characterinfo(who,who.have);});
	}
	showmenu(pmenu);
}

void charactermenu(){
	// Open the top-level character codex grouped by character class.
	menu pmenu;
	pmenu.pre = []{frameprintf("Characters\n");};
	const int classes[] = {SwordKind,WandKind,RifleKind,ArmorKind};
	for(int kind : classes){
		pmenu.add(characterClassName(kind),[kind]{openCharacterClassMenu(kind);});
	}
	showmenu(pmenu);
}

static void weaponinfo(const weapon &item){
	// Display a weapon's stat bonuses, type, and full wearer list (when truncated in menus).
	clearScreen();
	frameprintf("%s   ",item.displayName().c_str());
	for(int i = 0;i < item.star;i++)frameprintf("\u2605");
	frameprintfColor("\nATK Bonus: %-4dDEF Bonus: %d\n",item.atk,item.def);
	frameprintfColor("RES Bonus: %-4dType: %s",item.res,weaponkindname(item.kind));
	const auto owners = weaponOwners(item);
	if(visibleWidth(weaponlabel(item,owners,false)) > weaponLabelMax){
		frameprintf("\nEquipped by:");
		for(const character *who : owners)frameprintf("\n%s",who->displayName().c_str());
	}
	waitforreturn();
}

void weaponmenu(){
	// List all owned weapons and open their detail screens.
	menu pmenu;
	pmenu.pre = []{frameprintf("Weapons\n");};
	for(const weapon &item : weaponpin){
		if(item.id == -1 || item.sumhave <= 0)continue;
		pmenu.add(weaponlabel(item,weaponOwners(item)),[&item]{weaponinfo(item);});
	}
	showinventory(pmenu,"No weapons owned.");
}

void enemyinfo(EnemyId id){
	// Display stats, combo/revive traits, and skill description for enemyCatalog[id].
	const char_bat &x = enemyCatalog[id];
	clearScreen();
	frameprintf("%s\n",x.displayName().c_str());
	frameprintfColor("ATK: %-10dHP: %d\n",x.atk,x.maxhp);
	frameprintfColor("DEF: %-10dRES: %d\n",x.def,x.res);
	if(x.combo > 1)frameprintfColor("Combo: %dx   ",x.combo);
	if(x.revive > 0)frameprintfColor("Revive: %dx",x.revive);
	if(!x.sk.effects.empty()){
		frameprintf("\n\n");
		printSkillHeader(x.sk);
	}
	else frameprintf("\n\nNo skill equipped.");
	waitforreturn();
}

static void openEnemyMapMenu(const string &mapName,const vector<EnemyId> &enemies){
	// List enemies that first appear in mapName and open their detail screens.
	// mapName: map heading; enemies: ordered first-appearance EnemyId list for that map.
	menu pmenu;
	pmenu.pre = [&mapName]{frameprintf("Enemies - %s\n",mapName.c_str());};
	for(EnemyId id : enemies){
		pmenu.add(enemyCatalog[id].displayName(),[id]{enemyinfo(id);});
	}
	showmenu(pmenu);
}

void enemymenu(){
	// Open the top-level enemy codex grouped by first-appearance map (all combat maps always visible).
	struct MapEnemyGroup{
		string mapName;
		vector<EnemyId> enemies;
	};
	vector<MapEnemyGroup> groups;
	bool seen[EnemyCount]{};
	for(int m = 0;m < mapcntCount;m++){
		const gamemap &area = world[m];
		vector<EnemyId> firstSeen;
		vector<const challenge*> stages;
		for(int r = 0;r < area.sizx;r++){
			for(int c = 0;c < area.sizy;c++){
				const land &tile = area.content[r][c];
				if(tile.type == monsterId && tile.challx)stages.push_back(tile.challx);
			}
		}
		sort(stages.begin(),stages.end(),[](const challenge *a,const challenge *b){return a->order < b->order;});
		for(const challenge *stage : stages){
			for(EnemyId id : stage->enemies){
				if(id < 0 || id >= EnemyCount || seen[id])continue;
				seen[id] = true;
				firstSeen.push_back(id);
			}
		}
		if(!firstSeen.empty())groups.push_back({area.name,move(firstSeen)});
	}
	menu pmenu;
	pmenu.pre = []{frameprintf("Enemies\n");};
	for(size_t i = 0;i < groups.size();i++){
		pmenu.add(groups[i].mapName,[&groups,i]{openEnemyMapMenu(groups[i].mapName,groups[i].enemies);});
	}
	showmenu(pmenu);
}

static void equipitmenu(gameitem &item){
	// Confirm equipping or unequipping a tool item as player.equipment.
	if(!item.equippable || item.stock <= 0)return;
	const bool equipped = player.equipment == &item;
	clearScreen();
	if(confirmmenu([&]{frameprintf("%s %s?\n",equipped ? "Unequip" : "Equip",item.name.c_str());})){
		player.equipment = equipped ? nullptr : &item;
	}
}

static void eatitmenu(gameitem &item){
	// Confirm eating one edible item to restore player stamina up to maxstamina.
	if(!item.edible || item.stock <= 0)return;
	clearScreen();
	if(confirmmenu([&]{frameprintf("Eat one %s?\n",item.name.c_str());})){
		item.stock--,player.stamina = min(player.maxstamina,player.stamina+item.edible);
	}
}

void categorymenu(){
	// Open the inventory menu showing owned items and letting the player eat food or equip tools.
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Stock\nEquipped tool: %s\n",player.equipment ? player.equipment->name.c_str() : "None");
		pmenu.opts.clear();
		for(gameitem &item : categoryThings){
			if(item.stock <= 0)continue;
			pmenu.add(item.name+" ("+colorNum(item.stock)+")",[&item]{
				if(item.edible > 0)eatitmenu(item);
				else equipitmenu(item);
			});
		}
		if(pmenu.opts.empty())frameprintf("Empty Stock!");
	};
	showmenu(pmenu);
}

static const char *taskStatus(const task &item){
	// Return the display status label ("Accepted", "Ready", or "In Progress") for a task.
	if(item.accepted)return "Accepted";
	return item.judgeAccompolished() ? "Ready" : "In Progress";
}

static void printTaskInfo(const task &item){
	// Render a task's title, status, description, and reward breakdown into the frame buffer.
	frameprintf("%s [%s]\n%s\n",item.name.c_str(),taskStatus(item),item.descrip.c_str());
	frameprintf("\nRewards\n");
	if(item.award.goldex)frameprintfColor("%d gold\n",item.award.goldex);
	if(item.award.exp)frameprintfColor("%d EXP\n",item.award.exp);
	if(item.weaponReward)frameprintfColor("%d-star %s\n",item.weaponReward->star,item.weaponReward->displayName().c_str());
}

static void taskinfo(task &item){
	// Show a task's details and, if ready, prompt to turn it in and grant its rewards.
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
	if(item.weaponReward)wea_ac(*item.weaponReward,item.weaponRecipient ? item.weaponRecipient->displayName() : "");
}

void taskmenu(){
	// Open the Task Station menu listing all tasks and disabling already-accepted ones.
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
