#include"gamemap.h"
using namespace std;

farm farmland[24];
resource resland[resourceCount];
portal portals[20];
challenge mineChallenges[mineChallengeCount];
gamemap world[mapcntCount];
int categoryThings[gameItemCount];

static char portalSymbol(const portal *gate){
	return gate && gate->unlockIdentity && !gate->unlockIdentity() ? 'L' : 'P';
}

void gamemap::print() const{
	const int map = static_cast<int>(player.maploc);
	const bool here = map >= 0 && map < mapcntCount && this == &world[map];
	const char facing[] = " <^>v";
	const char avatar = player.facing >= 1 && player.facing <= 4 ? facing[player.facing] : 'v';
	std::string rows;

	frameprintf("Current map:%s\n",name.c_str());
	for(int x = 0;x < sizx && x < 30;x++){
		for(int y = 0;y < sizy && y < 30;y++){
			if(here && x == player.locX && y == player.locY){
				rows += avatar;
				continue;
			}

			const land &tile = content[x][y];
			char symbol = '.';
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
						if(tile.resx->type == 0)symbol = 'T';
						else if(tile.resx->type == 1)symbol = 'R';
						else if(tile.resx->type == 2)symbol = 'M';
					}
					break;
				case portalId:symbol = portalSymbol(tile.portx);break;
				case wallId:symbol = '#';break;
				case monsterId:
					if(tile.challx && tile.challx->port)symbol = tile.challx->cleared ? portalSymbol(tile.challx->port) : '!';
					else if(tile.challx && tile.challx->days_to_revive == 0)symbol = '@';
					break;
				case bedId:symbol = 'B';break;
				case shopId:symbol = '$';break;
				case taskId:symbol = 'U';break;
				case wayid:break;
			}
			rows += symbol;
		}
		rows += '\n';
	}
	frameprintf("%s",rows.c_str());
	for(const auto &neighbor : neighborMap){
		const int destination = static_cast<int>(neighbor.second);
		if(destination < 0 || destination >= mapcntCount)continue;
		frameprintf("%-10s  ",(direct_to_name(neighbor.first)+" "+world[destination].name).c_str());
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
	for(challenge &x : mineChallenges){
		if(!x.port && x.days_to_revive > 0)x.days_to_revive--;
	}
}
