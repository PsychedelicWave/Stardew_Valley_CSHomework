#include"savefile.h"
#include"fight.h"
#include"gamemap.h"
#include"setups.h"

#include<cerrno>
#include<cstdio>
#include<fstream>
#include<iomanip>

#ifdef _WIN32
#include<windows.h>
#else
#include<unistd.h>
#endif

using namespace std;

static const char savePath[] = "save.txt";
static const int saveVersion = 2;
static const int teamSize = sizeof(playerteam.ch) / sizeof(playerteam.ch[0]);

struct SavedChallenge{
	bool cleared = false;
	int daysToRevive = 0;
};

struct SaveData{
	play profile{};
	int toolId = -1;
	string teamName;
	int teamIds[teamSize]{};
	bool owned[catalogCapacity]{};
	int equipped[catalogCapacity]{};
	int stock[catalogCapacity]{};
	int items[gameItemCount]{};
	farm plots[farmlandCount]{};
	int resourceDays[resourceCount]{};
	SavedChallenge challenges[mineChallengeCount]{};
	bool teleports[teleportCircleCount]{};
	bool accepted[tasktot]{};
};

static bool validCharacterId(int id){return id >= 0 && id < catalogCapacity && charapin[id].id == id;}
static bool validWeaponId(int id){return id >= 0 && id < catalogCapacity && weaponpin[id].id == id;}
static bool validItemId(int id){return id >= 0 && id < gameItemCount && categoryThings[id].id == id;}

static const land *findTile(int map,int row,int col){
	if(map < 0 || map >= mapcntCount)return nullptr;
	const gamemap &area = world[map];
	if(row < 0 || row >= area.sizx || col < 0 || col >= area.sizy)return nullptr;
	return &area.content[row][col];
}

static bool validSave(const SaveData &data){
	const play &profile = data.profile;
	if(profile.name.empty() || profile.lv < 1 || profile.lv > maxPlayerLevel || profile.exp < 0 || profile.gold < 0)return false;
	if(profile.day < 0 || profile.stamina < 0 || profile.stamina > profile.maxstamina || profile.facing < 1 || profile.facing > 4)return false;
	const land *position = findTile(static_cast<int>(profile.maploc),profile.locX,profile.locY);
	if(!position || position->type == wallId || position->type == bedId || position->type == shopId || position->type == taskId)return false;
	if(data.toolId != -1 && (!validItemId(data.toolId) || !categoryThings[data.toolId].equippable || data.items[data.toolId] == 0))return false;

	int used[catalogCapacity]{};
	bool anyOwned = false;
	for(int id = 0;id < catalogCapacity;id++){
		if(!data.owned[id])continue;
		if(!validCharacterId(id))return false;
		anyOwned = true;

		const int gear = data.equipped[id];
		if(gear == -1)continue;
		if(!validWeaponId(gear) || charapin[id].kind != weaponpin[gear].kind)return false;
		if(++used[gear] > data.stock[gear])return false;
	}
	if(!anyOwned)return false;

	bool onTeam[catalogCapacity]{};
	for(int id : data.teamIds){
		if(id == -1)continue;
		if(!validCharacterId(id) || !data.owned[id] || onTeam[id])return false;
		onTeam[id] = true;
	}
	return true;
}

static bool readPlayer(istream &file,SaveData &data){
	string tag;
	play &profile = data.profile;
	if(!(file >> tag) || tag != "PLAYER")return false;
	if(!(file >> quoted(profile.name) >> quoted(profile.per_sig) >> profile.lv >> profile.exp >> profile.gold))return false;
	if(profile.lv < 1 || profile.lv > maxPlayerLevel)return false;
	profile.maxstamina = 28 + profile.lv * 2;
	int map;
	if(!(file >> profile.day >> profile.stamina >> map >> profile.locX >> profile.locY >> profile.facing >> data.toolId))return false;
	profile.maploc = static_cast<mapcnt>(map);
	return true;
}

static bool readWorldTile(istream &file,const string &tag,SaveData &data){
	int map,row,col;
	if(!(file >> map >> row >> col))return false;
	const land *tile = findTile(map,row,col);
	if(!tile)return false;

	if(tag == "FARM"){
		if(tile->type != farmId || !tile->farmx)return false;
		farm &plot = data.plots[tile->farmx - farmland];
		if(plot.developed || !(file >> plot.planted >> plot.crop >> plot.days_to_harvest))return false;
		plot.developed = true;
		return plot.days_to_harvest >= 0 && plot.days_to_harvest <= 2 && (plot.planted || plot.days_to_harvest == 0);
	}

	if(tag == "TELEPORT"){
		if(tile->type != teleportId || !tile->telepx)return false;
		bool &unlocked = data.teleports[tile->telepx - teleportCircles];
		if(unlocked)return false;
		unlocked = true;
		return true;
	}

	int days;
	if(!(file >> days) || days < 0 || days > 3)return false;
	if(tag == "RESOURCE"){
		if(tile->type != resId || !tile->resx)return false;
		int &cooldown = data.resourceDays[tile->resx - resland];
		if(cooldown || days == 0)return false;
		cooldown = days;
		return true;
	}
	if(tile->type != monsterId || !tile->challx || (tile->challx->port && days != 0))return false;
	SavedChallenge &stage = data.challenges[tile->challx - mineChallenges];
	if(stage.cleared)return false;
	stage = SavedChallenge{true,days};
	return true;
}

static bool readRecord(istream &file,const string &tag,SaveData &data){
	if(tag == "FARM" || tag == "RESOURCE" || tag == "CHALLENGE" || tag == "TELEPORT")return readWorldTile(file,tag,data);
	if(tag == "TASK"){
		int id;
		if(!(file >> id) || id < 0 || id >= tasktot || data.accepted[id])return false;
		data.accepted[id] = true;
		return true;
	}
	int id,value;
	if(!(file >> id >> value))return false;
	if(tag == "CHARACTER"){
		if(!validCharacterId(id) || data.owned[id] || (value != -1 && !validWeaponId(value)))return false;
		data.owned[id] = true;
		data.equipped[id] = value;
	}
	else if(tag == "WEAPON"){
		if(!validWeaponId(id) || value <= 0 || data.stock[id] != 0)return false;
		data.stock[id] = value;
	}
	else if(tag == "ITEM"){
		if(!validItemId(id) || value <= 0 || data.items[id] != 0)return false;
		data.items[id] = value;
	}
	else return false;
	return true;
}

static bool readSave(istream &file,SaveData &data,string &error){
	string tag;
	int version;
	if(!(file >> tag >> version) || tag != "VERSION")return false;
	if(version != saveVersion){
		error = "Unsupported save version.";
		return false;
	}
	if(!readPlayer(file,data))return false;
	while(file >> tag && tag != "TEAM"){
		if(!readRecord(file,tag,data))return false;
	}
	if(tag != "TEAM" || !(file >> quoted(data.teamName)))return false;
	for(int &id : data.teamIds)if(!(file >> id))return false;
	if(!(file >> tag) || tag != "END")return false;
	file >> ws;
	return file.eof() && !file.bad() && validSave(data);
}

LoadResult loadGame(string &error){
	error.clear();
	errno = 0;
	ifstream file(savePath);
	if(!file){
		if(errno == ENOENT)return LoadResult::Missing;
		error = "Could not open save.txt.";
		return LoadResult::Failed;
	}

	SaveData data;
	if(!readSave(file,data,error)){
		if(error.empty())error = "save.txt is incomplete or contains invalid data.";
		return LoadResult::Failed;
	}

	player = move(data.profile);
	if(data.toolId != -1)player.equipment = &categoryThings[data.toolId];
	playerteam.teamname = move(data.teamName);
	for(int id = 0;id < catalogCapacity;id++){
		if(validWeaponId(id))weaponpin[id].sumhave = data.stock[id];
		if(!validCharacterId(id))continue;
		charapin[id].have = data.owned[id];
		if(!data.owned[id])continue;
		const int gear = data.equipped[id];
		charapin[id].wea = gear == -1 ? nullptr : &weaponpin[gear];
	}
	for(int pos = 0;pos < teamSize;pos++){
		int id = data.teamIds[pos];
		playerteam.ch[pos] = id == -1 ? &Nullchar : &charapin[id];
	}
	for(int id = 0;id < gameItemCount;id++)categoryThings[id].stock = data.items[id];
	for(int id = 0;id < tasktot;id++)alltasks[id].accepted = data.accepted[id];
	for(int id = 0;id < farmlandCount;id++)farmland[id] = data.plots[id];
	for(int id = 0;id < resourceCount;id++)resland[id].days_to_revive = data.resourceDays[id];
	for(int id = 0;id < mineChallengeCount;id++){
		mineChallenges[id].cleared = data.challenges[id].cleared;
		mineChallenges[id].days_to_revive = data.challenges[id].daysToRevive;
	}
	for(int m = 0;m < mapcntCount;m++){
		const gamemap &area = world[m];
		for(int r = 0;r < area.sizx;r++){
			for(int c = 0;c < area.sizy;c++){
				const land &tile = area.content[r][c];
				if(tile.type == teleportId && tile.telepx){
					tile.telepx->unlocked = (m == static_cast<int>(mapcnt::homeId)) || data.teleports[tile.telepx - teleportCircles];
				}
			}
		}
	}
	return LoadResult::Loaded;
}

static void writeWorld(ostream &file){
	// Map coordinates stay the same when another tile is added to a storage array.
	for(int map = 0;map < mapcntCount;map++){
		const gamemap &area = world[map];
		for(int row = 0;row < area.sizx;row++){
			for(int col = 0;col < area.sizy;col++){
				const land &tile = area.content[row][col];
				if(tile.type == farmId && tile.farmx && tile.farmx->developed){
					const farm &plot = *tile.farmx;
					file << "FARM " << map << ' ' << row << ' ' << col << ' '
						<< plot.planted << ' ' << plot.crop << ' ' << plot.days_to_harvest << '\n';
				}
				else if(tile.type == resId && tile.resx && tile.resx->days_to_revive > 0){
					file << "RESOURCE " << map << ' ' << row << ' ' << col << ' ' << tile.resx->days_to_revive << '\n';
				}
				else if(tile.type == monsterId && tile.challx && tile.challx->cleared){
					file << "CHALLENGE " << map << ' ' << row << ' ' << col << ' ' << tile.challx->days_to_revive << '\n';
				}
				else if(tile.type == teleportId && tile.telepx && tile.telepx->unlocked){
					file << "TELEPORT " << map << ' ' << row << ' ' << col << '\n';
				}
			}
		}
	}
}

static void writeSave(ostream &file){
	file << "VERSION " << saveVersion << '\n';
	file << "PLAYER " << quoted(player.name) << ' ' << quoted(player.per_sig) << ' '
		<< player.lv << ' ' << player.exp << ' ' << player.gold << ' ' << player.day << ' ' << player.stamina << ' '
		<< static_cast<int>(player.maploc) << ' ' << player.locX << ' ' << player.locY << ' ' << player.facing << ' '
		<< (player.equipment ? static_cast<int>(player.equipment->id) : -1) << '\n';
	for(const character &who : charapin){
		if(who.id != -1 && who.have)file << "CHARACTER " << who.id << ' ' << (who.wea ? who.wea->id : -1) << '\n';
	}
	for(const weapon &item : weaponpin){
		if(item.id != -1 && item.sumhave > 0)file << "WEAPON " << item.id << ' ' << item.sumhave << '\n';
	}
	for(const gameitem &item : categoryThings){
		if(item.stock > 0)file << "ITEM " << item.id << ' ' << item.stock << '\n';
	}
	for(int id = 0;id < tasktot;id++){
		if(alltasks[id].accepted)file << "TASK " << id << '\n';
	}
	writeWorld(file);
	file << "TEAM " << quoted(playerteam.teamname);
	for(const character *who : playerteam.ch)file << ' ' << (who ? who->id : -1);
	file << "\nEND\n";
}

static string temporarySavePath(){
#ifdef _WIN32
	return string(savePath) + "." + to_string(GetCurrentProcessId()) + ".tmp";
#else
	return string(savePath) + "." + to_string(getpid()) + ".tmp";
#endif
}

static bool replaceSave(const char *tempPath){
#ifdef _WIN32
	return MoveFileExA(tempPath,savePath,MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
	return rename(tempPath,savePath) == 0;
#endif
}

bool saveGame(string &error){
	error.clear();
	const string tempPath = temporarySavePath();
	ofstream file(tempPath);
	if(!file){
		error = "Could not open the temporary save file.";
		return false;
	}

	writeSave(file);
	file.close();
	if(!file){
		remove(tempPath.c_str());
		error = "Could not finish writing the save file.";
		return false;
	}
	if(!replaceSave(tempPath.c_str())){
		remove(tempPath.c_str());
		error = "Could not replace save.txt.";
		return false;
	}
	return true;
}
