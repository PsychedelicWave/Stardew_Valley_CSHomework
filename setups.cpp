#include"setups.h"
#include"platform.h"

#include<algorithm>
#include<cassert>
#include<cstddef>
#include<cctype>
#include<windows.h>
#include<conio.h>

using namespace std;

ostringstream framecontent;

void clearScreen(){
	framecontent.str("");
	framecontent.clear();
}

void drawframe(){
	drawScreen(framecontent.str().c_str());
}

int GetDirection(){
    while(_kbhit()){
        int ch = _getch();
        if(ch == 0 || ch == 224)_getch();
    }
    int ret = 7;
    while(ret == 7){
        int ch = _getch();
        if(ch == 0 || ch == 224){
            switch(_getch()){
                case 72: ret = 2; break; // Up arrow
                case 75: ret = 1; break; // Left arrow
                case 77: ret = 3; break; // Right arrow
                case 80: ret = 4; break; // Down arrow
            }
        }
		else if(ch == 'c' || ch == 'C')ret = 0;
		else if(ch == '\r')ret = 6;
    }
    return ret;
}

void waitforreturn(){
	frameprintf("\n\nPress [c] to return");
	drawframe();
	while(GetDirection() != 0){}
}

int W_cos(int x){
	if(!x)return 0;
	return 1 + W_cos(x / 10);
}

int between(int le,int targ,int ri){
	return max(min(targ,ri),le);
}

void linepreep(const char st[],int minisec){
	frameprintf("%s\n",st);
	drawframe();
	Sleep(minisec);
}
void exprinp(const char st[],int minisec){
	frameprintf("%s",st);
	drawframe();
	Sleep(minisec);
}
void linepreep(string st,int minisec){linepreep(st.c_str(),minisec);}
void exprinp(string st,int minisec){exprinp(st.c_str(),minisec);}

void initSkill(skill &item,const string &name,int mode,int needsp,int last,int firsp/* = 0*/,bool consumeact/*=false*/){
	item = skill{name,mode,needsp,last,firsp};
	item.consumeact = consumeact;
}

const char *weaponkindname(int kind){
	switch(kind){
		case RifleKind:return "Rifle";
		case WandKind:return "Wand";
		case SwordKind:return "Sword";
		case ArmorKind:return "Armor";
		default:return "Unknown";
	}
}

weapon weaponpin[catalogCapacity];
void initWeapon(int id,const string &name,int kind,int star,int atk,int def,int res){
	assert(id >= 0 && id < catalogCapacity);
	assert(weaponpin[id].id == -1 || weaponpin[id].name == name);
	weaponpin[id] = weapon{atk,def,res,star,0,kind,id,kind == RifleKind,name};
}

character Nullchar;

character charapin[catalogCapacity];
void initCharacter(int id,const string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon *wea,
                   bool have,int firbullets/*=0*/,int combo/*=1*/){
	assert(id >= 0 && id < catalogCapacity);
	assert(charapin[id].id == -1 || charapin[id].name == name);
	charapin[id] = character{name,mode,hp,res,def,atk,star,kind,firbullets,combo,id,have,&sk,wea};
}

void initCharacter(int id,const string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int firbullets/*=0*/,int combo/*=1*/){
	initCharacter(id,name,kind,star,mode,atk,def,res,hp,sk,&wea,have,firbullets,combo);
}

shopthing shopweapin[catalogCapacity],shopcharpin[catalogCapacity];
void wea(int itemId,int price,int id){
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && weaponpin[itemId].id == itemId);
	assert((shopweapin[id].id == -1 || shopweapin[id].itemId == itemId) && shopcharpin[id].id == -1);
	shopweapin[id] = shopthing{itemId,false,price,id};
}

void cha(int itemId,int price,int id){
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && charapin[itemId].id == itemId);
	assert((shopcharpin[id].id == -1 || shopcharpin[id].itemId == itemId) && shopweapin[id].id == -1);
	shopcharpin[id] = shopthing{itemId,true,price,id};
}

funcvoid nullfunc = []{};
funcbool truefunc = []{return true;};
funcbool falsefunc = []{return false;};
vector<pair<funcbool,string> > nullreq;

void menu::add(const string &name,const funcvoid &func,const vector<pair<funcbool,string> > &req/*=nullreq*/,const funcbool &disabled/*=falsefunc*/){
	opts.push_back(menuoption{name,func,req,disabled});
}

void drawmenu(const menu &pmenu,int now,const char *marker/*="     \u2190"*/){
	int siz = (int)pmenu.opts.size();
	for(int i = 0;i < siz;i++){
		frameprintf("\n%s",pmenu.opts[i].name.c_str());
		if(now == i)frameprintf("%s",marker);
	}
	frameprintf("\n\n%s",pmenu.footer.c_str());
}

void showmenu(menu &pmenu,const funcbool &exitmenu/*=falsefunc*/){
	int now = 0;
    while(!exitmenu()){
        clearScreen();
        if(pmenu.pre)pmenu.pre();
        const int siz = (int)pmenu.opts.size();
        if(now >= siz || pmenu.opts[now].disabled()){
            now = 0;
            while(now < siz && pmenu.opts[now].disabled())now++;
        }
        if(now == siz)return;
        drawmenu(pmenu,now);
        drawframe();
        int intge = GetDirection();
		while(intge != 0 && intge != 6){
			if(intge == 2 || intge == 4){
				const int step = intge == 2 ? -1 : 1;
				int next = now + step;
				while(next >= 0 && next < siz && pmenu.opts[next].disabled())next += step;
				if(next >= 0 && next < siz){
					now = next;
					break;
				}
			}
			intge = GetDirection();
		}
		if(intge == 0)break;
		if(intge == 6){
			bool canex = true;
			for(int i = 0;i < pmenu.opts[now].openrequire.size();i++){
				if(!(pmenu.opts[now].openrequire[i].first())){
					linepreep("\n"+pmenu.opts[now].openrequire[i].second,2000);canex = false;break;
				}
			}
			if(canex && pmenu.opts[now].func)pmenu.opts[now].func();
		}
	}
}

void showinventory(menu &pmenu,const char *empty,const funcbool &exitmenu/*=falsefunc*/){
	if(pmenu.opts.empty()){
		clearScreen();
		if(pmenu.pre)pmenu.pre();
		frameprintf("%s",empty);
		waitforreturn();
		return;
	}
	showmenu(pmenu,exitmenu);
}

// Each entry is the EXP cost to reach the level at that index.
int lvneed[maxPlayerLevel + 1] = {
	0,0,20,30,45,60,80,100,125,155,190,
	230,275,325,380,440,505,575,650,730,815,
	905,1000,1100,1205,1315,1430,1550,1675,1805,1940
};

farm farmland[12];
resource resland[20];
portal portals[20];
gamemap world[mapcntCount];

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

play player;

void daypass(){
	player.day++,player.stamina = player.maxstamina;
	for(farm &x: farmland){
		if(x.days_to_harvest)x.days_to_harvest--;
	}
	for(resource &x: resland){
		if(x.days_to_revive)x.days_to_revive--;
	}
}
