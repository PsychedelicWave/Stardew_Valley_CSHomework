#include"gamemap.h"
using namespace std;

farm farmland[12];
resource resland[20];
portal portals[20];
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

	for(int y = 0;y < sizy && y < 30;y++){
		for(int x = 0;x < sizx && x < 30;x++){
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
					if(tile.resx && tile.resx->days_to_revive <= 0)symbol = tile.resx->type == 0 ? 'T' : 'R';
					break;
				case portalId:symbol = portalSymbol(tile.portx);break;
				case wallId:symbol = '#';break;
				case monsterId:
					symbol = 'M';
					if(tile.challx && tile.challx->port)symbol = tile.challx->cleared ? portalSymbol(tile.challx->port) : '!';
					break;
				case bedId:symbol = 'B';break;
				case shopId:symbol = 'S';break;
				case taskId:symbol = 'U';break;
				case wayid:break;
			}
			rows += symbol;
		}
		rows += '\n';
	}
	frameprintf("%s",rows.c_str());
}