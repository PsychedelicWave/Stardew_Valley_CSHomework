#include"savefile.h"
#include"fight.h"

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
static const int saveVersion = 1;
static const int teamSize = sizeof(playerteam.ch) / sizeof(playerteam.ch[0]);

struct SaveData{
	play profile{};
	string teamName;
	int teamIds[teamSize]{};
	bool owned[catalogCapacity]{};
	int equipped[catalogCapacity]{};
	int stock[catalogCapacity]{};
};

static bool validCharacterId(int id){return id >= 0 && id < catalogCapacity && charapin[id].id == id;}
static bool validWeaponId(int id){return id >= 0 && id < catalogCapacity && weaponpin[id].id == id;}

static bool validSave(const SaveData &data){
	const play &profile = data.profile;
	if(profile.name.empty() || profile.lv < 1 || profile.lv > maxPlayerLevel || profile.exp < 0 || profile.gold < 0)return false;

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

static bool readSave(istream &file,SaveData &data,string &error){
	string tag;
	int version;
	if(!(file >> tag >> version) || tag != "VERSION")return false;
	if(version != saveVersion){
		error = "Unsupported save version.";
		return false;
	}

	play &profile = data.profile;
	if(!(file >> tag) || tag != "PLAYER")return false;
	if(!(file >> quoted(profile.name) >> quoted(profile.per_sig) >> profile.lv >> profile.exp >> profile.gold))return false;

	while(file >> tag && tag != "TEAM"){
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
		else return false;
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
	return LoadResult::Loaded;
}

static void writeSave(ostream &file){
	file << "VERSION " << saveVersion << '\n';
	file << "PLAYER " << quoted(player.name) << ' ' << quoted(player.per_sig) << ' '
		<< player.lv << ' ' << player.exp << ' ' << player.gold << '\n';
	for(const character &who : charapin){
		if(who.id != -1 && who.have)file << "CHARACTER " << who.id << ' ' << (who.wea ? who.wea->id : -1) << '\n';
	}
	for(const weapon &item : weaponpin){
		if(item.id != -1 && item.sumhave > 0)file << "WEAPON " << item.id << ' ' << item.sumhave << '\n';
	}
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
