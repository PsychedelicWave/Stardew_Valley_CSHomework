#include"gamemap.h"
#include"fight.h"
#include"Growthpart.h"
#include"module.h"
#include"things.h"
#include"platform.h"
using namespace std;

farm farmland[24];
resource resland[resourceCount];
portal portals[25];
challenge mineChallenges[mineChallengeCount];
teleportCircle teleportCircles[teleportCircleCount];
gamemap world[mapcntCount];

static bool portalOpen(const portal &gate){
	return gate.transland && (!gate.unlockIdentity || gate.unlockIdentity());
}

static char portalSymbol(const portal *gate){
	return gate && !portalOpen(*gate) ? 'L' : 'P';
}

void gamemap::print() const{
	const int map = static_cast<int>(player.maploc);
	const bool here = map >= 0 && map < mapcntCount && this == &world[map];
	const char facing[] = " <^>v";
	const char avatar = player.facing >= 1 && player.facing <= 4 ? facing[player.facing] : 'v';
	std::string rows;

	frameprintfColor("%-10s  Equipped Tool:%-8s Stamina:%d/%d\n",name.c_str(),player.equipment ? player.equipment->name.c_str() : "None",player.stamina,player.maxstamina);
	for(int x = 0;x < sizx && x < 30;x++){
		for(int y = 0;y < sizy && y < 30;y++){
			if(here && x == player.locX && y == player.locY){
				rows += avatar;
				continue;
			}

			const land &tile = content[x][y];
			char symbol = '.';
			const char *color = nullptr;
			switch(tile.type){
				case farmId:
					if(tile.farmx){
						const farm &plot = *tile.farmx;
						if(!plot.developed)symbol = 'x';
						else if(!plot.planted)symbol = '~';
						else if(plot.crop)symbol = plot.days_to_harvest > 0 ? 'c' : 'C';
						else symbol = plot.days_to_harvest > 0 ? 'p' : 'P';
					}
					break;
				case resId:
					if(tile.resx && tile.resx->days_to_revive <= 0){
						if(tile.resx->type == 0){ symbol = 'T'; color = CLR_GREEN; }
						else if(tile.resx->type == 1){ symbol = 'R'; color = CLR_GRAY; }
						else if(tile.resx->type == 2){ symbol = 'M'; color = CLR_CYAN; }
					}
					break;
				case portalId:
					symbol = portalSymbol(tile.portx);
					color = CLR_BLUE;
					break;
				case wallId:symbol = '#';break;
				case monsterId:
					if(tile.challx && tile.challx->port){
						if(tile.challx->cleared){
							symbol = portalSymbol(tile.challx->port);
							color = CLR_BLUE;
						}
						else{
							symbol = '!';
							color = CLR_RED;
						}
					}
					else if(tile.challx && !tile.challx->cleared){
						symbol = '@';
						color = CLR_ORANGE;
					}
					break;
				case bedId:symbol = 'B';break;
				case shopId:symbol = '$';break;
				case taskId:symbol = 'U';break;
				case teleportId:
					symbol = '&';
					color = CLR_PURPLE;
					break;
				case wayid:break;
			}
			if(color){ rows += color; rows += symbol; rows += CLR_RESET; }
			else rows += symbol;
		}
		rows += '\n';
	}
	frameprintf("%s",rows.c_str());
	for(const auto &neighbor : neighborMap){
		const int destination = static_cast<int>(neighbor.second);
		if(destination < 0 || destination >= mapcntCount)continue;
		frameprintf("%-10s  ",(direct_to_name(neighbor.first)+" "+world[destination].name).c_str());
	}
	frameprintf("\n\nPress [c] to go to menu.\n\n");
	drawframe();
}

static const int dx[4] = {0,-1,0,1},dy[4] = {-1,0,1,0};//Left,Up,Right,Down,the same with GetDirection.

static bool out_of_border(const gamemap &maploc,int x,int y){
	return(x < 0 || x >= maploc.sizx || y < 0 || y >= maploc.sizy);
}

static bool blocked(const gamemap &maploc,const int x,const int y){
	if(out_of_border(maploc,x,y))return true;
	const land &tile = maploc.content[x][y];
	switch(tile.type){
		case wayid:return false;
		case wallId:
		case bedId:
		case taskId:
		case shopId:
		case teleportId:return true;
		case farmId:return tile.farmx && tile.farmx->days_to_harvest > 0;
		case resId:return tile.resx && tile.resx->days_to_revive <= 0;
		case monsterId:
			if(!tile.challx)return false;
			if(!tile.challx->port)return !tile.challx->cleared;
			return !tile.challx->cleared || !portalOpen(*tile.challx->port);
		case portalId:return !tile.portx || !portalOpen(*tile.portx);
	}
	return true;
}

static bool hasEquipment(gameItemId id){
	return player.equipment && player.equipment->id == id;
}

static void plantProcess(farm* here){
	menu pmenu;bool selected = false;
	pmenu.pre = []{frameprintfColor("Choose one kind of crop to plant(You can harvest %d days later):\n",2);};
	function<void(gameItemId,string,bool)>addcate=[&](gameItemId id,string name,bool type){
		if(categoryThings[id].stock <= 0)return;
		pmenu.add("Plant "+name+" ("+colorNum(categoryThings[id].stock)+" seeds left)",[here,id,type,&selected]{
			here->planted = true;
			here->crop = type;
			here->days_to_harvest = 2;
			categoryThings[id].stock--;
			player.stamina -= 2;
			selected = true;
		},{{[]{return player.stamina >= 2;},"Not enough stamina!"},
			{[]{return hasEquipment(hoeId);},"You need to equip a hoe."}});
	};
	addcate(carrotSeedId,"carrot",true);
	addcate(pumSeedId,"pumpkin",false);
	showinventory(pmenu,"You have no seed left.",[&]{return selected;});
}

static void harvestProcess(farm &here){
	if(here.days_to_harvest > 0){
		linepreep("This crop is still growing.",1500);
		return;
	}
	gameitem &crop = categoryThings[here.crop ? carrotId : pumpkinId];
	clearScreen();
	if(!confirmmenu([&]{frameprintf("Harvest %s?\n",crop.name.c_str());}))return;
	crop.stock++;
	here.planted = false;
	here.days_to_harvest = 0;
}

static void gatherProcess(resource &here,gameItemId item,gameItemId tool,int stamina,const string &action){
	if(here.days_to_revive > 0)return;
	if(!hasEquipment(tool)){
		linepreep("You need to equip the "+categoryThings[tool].name+".",1500);
		return;
	}
	if(player.stamina < stamina){
		linepreep("Not enough stamina!",1500);
		return;
	}
	clearScreen();
	if(!confirmmenu([&]{frameprintfColor("%s (%d stamina)?\n",action.c_str(),stamina);}))return;
	player.stamina -= stamina;
	categoryThings[item].stock++;
	here.days_to_revive = 3;
}

static void chopProcess(resource &here){
	gatherProcess(here,woodId,axeId,2,"Chop Tree");
}

static void miningProcess(resource &here){
	if(here.type == 1)gatherProcess(here,rockId,pickaxeId,2,"Mine Rock");
	else if(here.type == 2)gatherProcess(here,mineId,pickaxeId,3,"Mine Ore");
}

void challengeProcess(challenge &here,const string &mapName,bool resonance/*=false*/,const string &battleBgm/*=""*/){
	if(!resonance && here.cleared)return;
	if(resonance && !here.cleared)return;
	char_bat enemies[5];
	const size_t count = here.enemies.size();
	if(count == 0 || count > sizeof(enemies) / sizeof(enemies[0]))return;
	for(size_t i = 0;i < count;i++){
		const EnemyId id = here.enemies[i];
		if(id < 0 || id >= EnemyCount)return;
		enemies[i] = enemyCatalog[id];
	}

	const string name = !here.title.empty()
		? mapName + " - " + here.title
		: mapName + (here.port ? " - Final Challenge" : " - Challenge");
	const int stamina = resonance ? 0 : 3;
	menu pmenu;
	bool accepted = false;
	pmenu.pre = [&]{
		frameprintf("%s\n",name.c_str());
	};
	for(size_t i = 0;i < count;i++){
		const EnemyId id = here.enemies[i];
		pmenu.add(enemies[i].displayName(),[id]{enemyinfo(id);});
	}
	pmenu.add("",nullfunc,nullreq,truefunc);
	if(stamina > 0){
		pmenu.add("Challenge ("+colorNum(stamina)+" stamina)",[&]{accepted = true;},
			{{[stamina]{return player.stamina >= stamina;},"Not enough stamina!"}});
	}
	else pmenu.add("Challenge ("+colorNum(0)+" stamina)",[&]{accepted = true;});
	showmenu(pmenu,[&]{return accepted;});
	if(!accepted || !manageteam_beforegame())return;
	for(const character *who : playerteam.ch){
		if(who && who != &Nullchar && (!who->wea || !who->sk)){
			clearScreen();
			linepreep("Every team member needs a weapon and a skill.",1500);
			return;
		}
	}
	if(stamina > 0)player.stamina -= stamina;
	if(!battleBgm.empty())playBgm(battleBgm.c_str());
	Fight{}.fight(static_cast<int>(count),enemies,name,here.award);
	if(!battleBgm.empty())playHereBGM();
}

static void bedProcess(){
	clearScreen();
	if(confirmmenu([]{frameprintf("Sleep until tomorrow?\n");}))daypass();
}

static void taskProcess(){
	taskmenu();
}

void playHereBGM(){
	const int map = static_cast<int>(player.maploc);
	if(map >= 0 && map < mapcntCount)playBgm(world[map].bgmname.c_str());
}

static void teleportProcess(teleportCircle &here){
	if(!here.unlocked){
		here.unlocked = true;
		clearScreen();
		linepreep("Teleport circle unlocked!",1500);
	}
	menu pmenu;
	bool moved = false;
	pmenu.pre = []{frameprintf("Choose a teleport destination:\n");};
	for(int m = 0;m < mapcntCount;m++){
		const gamemap &area = world[m];
		for(int r = 0;r < area.sizx;r++){
			for(int c = 0;c < area.sizy;c++){
				const land &tile = area.content[r][c];
				if(tile.type != teleportId || !tile.telepx || !tile.telepx->unlocked)continue;
				pmenu.add(area.name,[&,m,r,c]{
					player.maploc = static_cast<mapcnt>(m);
					player.locX = r;
					player.locY = c;
					playHereBGM();
					moved = true;
				});
			}
		}
	}
	showmenu(pmenu,[&]{return moved;});
}

static void lockedPortalProcess(const portal &gate){
	// Show a locked portal's unlock requirement on a clean screen and wait for confirmation.
	clearScreen();
	frameprintf("This portal is locked.\n");
	if(!gate.unlockDescription.empty())frameprintf("%s\n",gate.unlockDescription.c_str());
	waitforreturn();
}

void interact(){
	if(player.facing < 1 || player.facing > 4)return;
	const int x = player.locX+dx[player.facing-1],y = player.locY+dy[player.facing-1];
	const gamemap &maploc = world[static_cast<int>(player.maploc)];
	if(out_of_border(maploc,x,y))return;
	const land &tile = maploc.content[x][y];
	if(tile.type == farmId && tile.farmx){
		farm *here = tile.farmx;
		if(!here->developed){
			if(hasEquipment(hoeId)){
				if(player.stamina >= 2)here->developed = true,player.stamina-=2;
				else linepreep("Not enough stamina!",1500);
			}
			else linepreep("You need a hoe to develop this piece of farm.",1500);
		}
		else if(!here->planted)plantProcess(here);
		else harvestProcess(*here);
	}
	else if(tile.type == resId && tile.resx){
		if(tile.resx->type == 0)chopProcess(*tile.resx);
		else miningProcess(*tile.resx);
	}
	else if(tile.type == monsterId && tile.challx){
		if(tile.challx->cleared){
			if(tile.challx->port && !portalOpen(*tile.challx->port))lockedPortalProcess(*tile.challx->port);
		}
		else challengeProcess(*tile.challx,maploc.name);
	}
	else if(tile.type == portalId && tile.portx){
		if(!portalOpen(*tile.portx))lockedPortalProcess(*tile.portx);
	}
	else if(tile.type == bedId)bedProcess();
	else if(tile.type == shopId)shop();
	else if(tile.type == taskId)taskProcess();
	else if(tile.type == teleportId && tile.telepx)teleportProcess(*tile.telepx);
}

static void transnexmap(portal &beginport){
	if(!beginport.transland)return;
	clearScreen();
	if(confirmmenu([&]{frameprintf("Are you sure to enter district %s?\n",world[static_cast<int>(beginport.transland->belong)].name.c_str());})){
		const land &nexland = *beginport.transland;
		player.locX = nexland.locationX,player.locY = nexland.locationY;
		player.maploc = nexland.belong;
		playHereBGM();
	}
}

void worldmove(){
	int dir = player.facing;int &x = player.locX,&y = player.locY;
	playHereBGM();
	while(true){
		gamemap* maploc = &world[static_cast<int>(player.maploc)];
		clearScreen();
		(*maploc).print();
		dir = GetDirection();
		switch(dir){
			case 6:
				interact();break;
			case 1:
			case 2:
			case 3:
			case 4:{
				player.facing = dir;
				const int nextX = x+dx[dir-1],nextY = y+dy[dir-1];
				if(!blocked(*maploc,nextX,nextY)){
					const land& tile = maploc->content[nextX][nextY];
					if(tile.type == portalId)transnexmap(*tile.portx);
					else if(tile.type == monsterId && tile.challx && tile.challx->port)transnexmap(*tile.challx->port);
					else x = nextX,y = nextY;
				}
				break;
			}
			case 5:
				categorymenu();break;
		}
		if(!dir)break;
	}
}

void daypass(){
	player.day++,player.stamina = player.maxstamina;
	for(farm &x: farmland){
		if(x.days_to_harvest)x.days_to_harvest--;
	}
	for(resource &x: resland){
		if(x.days_to_revive)x.days_to_revive--;
	}
	clearScreen();
	linepreep("Good night.....Have a nice dream......",2000);
	waitforreturn("\n\nPress [c] or [Enter] to enter the next shiny day!\n");
}
