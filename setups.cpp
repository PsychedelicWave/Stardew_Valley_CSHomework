#include"setups.h"
#include"platform.h"

#include<algorithm>
#include<cassert>
#include<cctype>
#include<cstring>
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

void initSkill(skill &item,const string &name,int mode,int needsp,int last){
	item = skill{name,mode,needsp,last};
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
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int firbullets/*=0*/,int combo/*=1*/){
	assert(id >= 0 && id < catalogCapacity);
	assert(charapin[id].id == -1 || charapin[id].name == name);
	charapin[id] = character{name,mode,hp,res,def,atk,star,kind,firbullets,combo,id,have,&sk,&wea};
}

shopthing shopweapin[catalogCapacity],shopcharpin[catalogCapacity];
void wea(int itemId,int price,int level,int id){
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && weaponpin[itemId].id == itemId);
	assert((shopweapin[id].id == -1 || shopweapin[id].itemId == itemId) && shopcharpin[id].id == -1);
	shopweapin[id] = shopthing{itemId,false,price,level,id};
}

void cha(int itemId,int price,int level,int id){
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && charapin[itemId].id == itemId);
	assert((shopcharpin[id].id == -1 || shopcharpin[id].itemId == itemId) && shopweapin[id].id == -1);
	shopcharpin[id] = shopthing{itemId,true,price,level,id};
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

/*                   1 2  3  4  5  6  7   8   9   10*/
int lvneed[101] = {0,5,10,20,30,50,80,120,170,230,310,
/*  			   11  12  13  14  15  16   17   18   19   20   21   22   23   24   25   26   27   28   29*/
				   400,500,610,730,860,1000,1150,1300,1500,1750,2000,2250,2500,2750,3000,3250,3500,3750,4000,
/*				   30   31   32   33   34   35   36   37   38   39   40   41   42   43   44   45   46   47   48   49    50*/
				   4300,4600,4900,5200,5500,5800,6100,6400,6700,7000,7300,7600,7900,8200,8500,8800,9100,9400,9700,10000,10400,
/*				   51    52    53    54    55    56    57    58    59    60    61    62    63    64    65    66    67    68    69*/
				   10800,11200,11600,12000,12400,12800,13200,13600,14000,14500,16000,17500,19000,20000,22000,24000,25000,26000,28000,
/*				   70    71    72    73    74    75    76    77     78     79     80     81     82     83     84     85     86     87     88     89*/ 
				   30000,35000,40000,50000,60000,70000,85000,100000,120000,150000,175000,200000,230000,270000,300000,340000,380000,420000,460000,500000,
/*				   90     91     92     93     94      95      96      97      98      99      100*/
				   550000,610000,700000,850000,1000000,2000000,3000000,4000000,5000000,6500000,10000000};

play player;

team playerteam = team{{&Nullchar,&Nullchar,&Nullchar,&Nullchar,&Nullchar},"Your Team"};

double cal_atk(char_bat subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);}
double cal_def(char_bat subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);}
int cal_res(char_bat subj){return between(0,subj.res + subj.wea.res + subj.upres_c,100);}

bool Fight::endgame(){return !alleft || !enleft;}

static int updatealive(char_bat side[],int size){
	int living = 0;
	for(int i = 0;i < size;i++){
		if(side[i].hp <= 0){
			side[i].hp = 0;
			side[i].alive = false;
		}
		if(side[i].alive)living++;
	}
	return living;
}

void Fight::skill_start(char_bat &self,char_bat allies[],int allyCount,char_bat enemies[],int enemyCount){
	self.sp = 0;
	self.inskill = self.sk.last;
	if(!self.sk.effect)return;

	self.sk.effect(self,allies,allyCount,enemies,enemyCount);
	alleft = updatealive(chara,alsum);
	enleft = updatealive(frisk,ensum);
}

void Fight::skillmenu(int i){
	chara[i].acted = true;
	skill_start(chara[i],chara,alsum,frisk,ensum);
}

void Fight::atkmenu(int i){
	menu pmenu;int atked = 0;bool att[5];memset(att,0,sizeof(att));
	pmenu.pre = [&]{
		printfightUI();
		frameprintf("Choose an enemy to attack:");
	};
	for(int j = 0;j < ensum;j++){
		char_bat &exct=chara[i],&targ=frisk[j];
		string name = targ.name;funcbool disabled = [&]{return !targ.alive;};
		if(!targ.alive)name += "   Defeated";
		pmenu.add(name,[&,j]{
			int truedam = cal_dam(exct,targ);
			if(exct.wea.usebullets)exct.bullets -= exct.combo;
			targ.hp = max(0,targ.hp-truedam);
			atked++;
			clearScreen();
			printfightUI();
			if(exct.mode == 1)frameprintf("%s has done %d physical damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
			if(exct.mode == 2)frameprintf("%s has done %d arts damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
			linepreep("!",1500);
			if(targ.hp == 0){
				targ.alive = false,enleft--;
				linepreep(targ.name+" has been defeated!",2000);
			}
			att[j]=exct.acted=true;
		},{make_pair([&,j]{return !att[j];},"This enemy has been attacked by the same character previously."),
		make_pair([&,j]{return !exct.wea.usebullets || exct.bullets >= exct.combo;},"Not enough bullets!")},disabled);
	}
	showmenu(pmenu,[&]{return endgame() || atked >= chara[i].targ;});
}

void Fight::changesupply(int i){
	if(chara[i].insupply){
		chara[i].insupply = false;
		chara[i].weaken -= 50;
		chara[i].upres_c += 20;
		chara[i].updef_rate += 50;
	}
	else{
		chara[i].insupply = true;
		chara[i].weaken += 50;
		chara[i].upres_c -= 20;
		chara[i].updef_rate -= 50;
	}
}

void Fight::opt_menu(int i){
	menu pmenu;
	pmenu.pre = [&]{
		printfightUI();
		frameprintf("%s",chara[i].name.c_str());
		if(chara[i].silent)frameprintf("   Silenced   %d",chara[i].silent);
		if(chara[i].inskill)frameprintf("   Skill Continuing   %d",chara[i].inskill);
		if(chara[i].sp >= chara[i].sk.needsp && !chara[i].inskill && !chara[i].silent)frameprintf("'s skill \"%s\" is ready:",chara[i].sk.name.c_str());
		pmenu.opts.clear();
		string skilname = "Use the skill";
		funcbool disabled = [&]{return chara[i].sp >= chara[i].sk.needsp && !chara[i].inskill && chara[i].silent;};
		if(chara[i].sp >= chara[i].sk.needsp && !chara[i].inskill && chara[i].silent)skilname += "   Silenced";
		pmenu.add("Normal Attack",[&]{atkmenu(i);},{make_pair([&]{return !chara[i].insupply;},"Supplying...")});
		if(chara[i].sp >= chara[i].sk.needsp && !chara[i].inskill)pmenu.add(skilname,[&]{skillmenu(i);},{make_pair([&]{return !chara[i].insupply;},"Supplying...")},disabled);
		if(chara[i].wea.usebullets)pmenu.add(chara[i].insupply ? "End Supply Mode" : "Enter Supply Mode",[&]{changesupply(i);});
	};
	showmenu(pmenu,[&]{return endgame() || chara[i].acted;});
}

bool Fight::fightmain(){
	while(true){
		for(int i = 0;i < alsum;i++)chara[i].acted = false;
		menu pmenu;
		pmenu.pre = [&]{
			printfightUI();
			frameprintf("Choose a character to act:");
			pmenu.opts.clear();
			for(int i = 0;i < alsum;i++){
				string name = chara[i].name;funcbool disabled = [&,i]{return !chara[i].alive;};
				if(!chara[i].alive)name += "   Defeated";
				else if(chara[i].sp == chara[i].sk.needsp && !chara[i].silent)name += " !";
				pmenu.add(name,[&,i]{opt_menu(i);},{make_pair([&,i]{return !chara[i].stun;},"This character has been stunned."),
				make_pair([&,i]{return !chara[i].acted;},"This character has taken action this round.")},disabled);
			}
		};
		pmenu.footer = "Press [c] to end you turn in advance";
		showmenu(pmenu,[&]{for(int i = 0;i < alsum;i++)if(!chara[i].acted && chara[i].alive && !chara[i].stun)return endgame();return true;});
		if(endgame())break;
		bool autoskip = true;
		for(int i = 0;i < alsum;i++)autoskip = autoskip && !(!chara[i].acted && chara[i].alive && !chara[i].stun);
		if(autoskip){
			clearScreen();
			printfightUI();
			linepreep("All available operations done, automatically switching to your enemy to take action.",3000);
		}
		for(int i = 0;i < ensum && !endgame();i++){
			if(frisk[i].stun || !frisk[i].alive)continue;
			if(!frisk[i].silent && frisk[i].sp >= frisk[i].sk.needsp && !frisk[i].inskill){
				skill_start(frisk[i],frisk,ensum,chara,alsum);
			}
			else{
				vector<int> atkord;for(int j = 0;j < alsum;j++)if(chara[j].alive)atkord.push_back(j);
				random_shuffle(atkord.begin(),atkord.end());int siz = atkord.size();
				for(int j = 0;j < min(frisk[i].targ,siz);j++){
					char_bat &exct=frisk[i],&targ = chara[atkord[j]];
					int truedam = cal_dam(exct,targ);
					targ.hp = max(0,targ.hp-truedam);
					clearScreen();
					printfightUI();
					if(exct.mode == 1)frameprintf("%s has done %d physical damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
					if(exct.mode == 2)frameprintf("%s has done %d arts damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
					linepreep("!",1500);
					if(targ.hp == 0){
						targ.alive = false;--alleft;
						linepreep(targ.name+" has been defeated!",2000);
					}
				}
			}
		}
		if(endgame())break;
		clearScreen();
		printfightUI();
		exprinp("Going to the next round...",1500);
		for(int i = 0;i < alsum;i++)if(chara[i].alive){
			if(chara[i].sp < chara[i].sk.needsp && !chara[i].inskill)chara[i].sp++;
			if(chara[i].inskill){
				if(chara[i].sk.last != -1)if(!--chara[i].inskill)skill_done(chara[i]);
			}
			if(chara[i].stun)chara[i].stun--;
			if(chara[i].silent)chara[i].silent--;
			if(chara[i].insupply)chara[i].bullets += 3;
		}
		for(int i = 0;i < ensum;i++)if(frisk[i].alive){
			if(frisk[i].sp < frisk[i].sk.needsp && !frisk[i].inskill)frisk[i].sp++;
			if(frisk[i].inskill){
				if(frisk[i].sk.last != -1)if(!--frisk[i].inskill)skill_done(frisk[i]);
			}
			if(frisk[i].stun)frisk[i].stun--;
			if(frisk[i].silent)frisk[i].silent--;
		}
	}
	clearScreen();
	printfightUI();
	if(!enleft)return true;
	else return false;
}

void Fight::printfightUI(){
	int spcnt;
	frameprintf("%s",fightname.c_str());
	frameprintf("\nAllies:");
	for(int i = 0;i < alsum;i++){
		frameprintf("\n");
		frameprintf("%-15s",chara[i].name.c_str());
		if(!chara[i].alive){
			frameprintf("Defeated\n");
			continue;
		}
		spcnt = (!chara[i].hp) ? 1 : W_cos(chara[i].hp);
		frameprintf("HP:%d/%-6d",chara[i].hp,chara[i].maxhp);
		for(int i = 1;i <= 4 - spcnt;i++)frameprintf(" ");
		frameprintf("ATK:%-6d",(int)(cal_atk(chara[i])));
		frameprintf("DEF:%-6d",(int)(cal_def(chara[i])));
		frameprintf("RES:%-6d",cal_res(chara[i]));
		if(chara[i].sk.needsp != -1){
			spcnt = (!chara[i].sp) ? 1 : W_cos(chara[i].sp);
			frameprintf("SP:%d/%-4d",chara[i].sp,chara[i].sk.needsp);
			for(int i = 1;i <= 4 - spcnt;i++)frameprintf(" ");
		}
		if(chara[i].wea.usebullets)frameprintf("Bullets:%d",chara[i].bullets);
		frameprintf("\n");
		if(chara[i].combo > 1)frameprintf("combo %-4d",chara[i].combo);
		if(chara[i].stun)frameprintf("Stunned %d   ",chara[i].stun);
		if(chara[i].silent)frameprintf("Silenced %d  ",chara[i].silent);
		if(chara[i].inskill)frameprintf("Skill Continuing %d   ",chara[i].inskill);
		if(chara[i].weaken > 0)frameprintf("Weak %d",chara[i].weaken);
		if(chara[i].weaken < 0)frameprintf("Protection %d",-chara[i].weaken);
		if(chara[i].weaken){
			frameprintf("%%   ");
		}
		if(chara[i].insupply)frameprintf("Supplying   ");
		if(chara[i].acted)frameprintf("Acted");
	}
	frameprintf("\n\nEnemies:");
	for(int i = 0;i < ensum;i++){
		frameprintf("\n");
		frameprintf("%-15s",frisk[i].name.c_str());
		if(!frisk[i].alive){
			frameprintf("Defeated\n");
			continue;
		}
		spcnt = (!frisk[i].hp) ? 1 : W_cos(frisk[i].hp);
		frameprintf("HP:%d/%-6d",frisk[i].hp,frisk[i].maxhp);
		for(int i = 1;i <= 4 - spcnt;i++)frameprintf(" ");
		frameprintf("ATK:%-6d",(int)(cal_atk(frisk[i])));
		frameprintf("DEF:%-6d",(int)(cal_def(frisk[i])));
		frameprintf("RES:%-6d",cal_res(frisk[i]));
		if(frisk[i].sk.needsp != -1){
			spcnt = (!frisk[i].sp) ? 1 : W_cos(frisk[i].sp);
			frameprintf("SP:%d/%d",frisk[i].sp,frisk[i].sk.needsp);
		}
		frameprintf("\n");
		if(frisk[i].combo > 1)frameprintf("combo %-4d",frisk[i].combo);
		if(frisk[i].stun)frameprintf("Stunned %d   ",frisk[i].stun);
		if(frisk[i].silent)frameprintf("Silenced %d  ",frisk[i].silent);
		if(frisk[i].inskill)frameprintf("Skill Continuing %d   ",frisk[i].inskill);
		if(frisk[i].weaken > 0)frameprintf("Weak %d",frisk[i].weaken);
		if(frisk[i].weaken < 0)frameprintf("Protection %d",-frisk[i].weaken);
		if(frisk[i].weaken){
			frameprintf("%%   ");
		}
	}
	frameprintf("\n\n");
}

int Fight::cal_dam(char_bat subj,char_bat obj){
	double subatk = cal_atk(subj);
	if(subj.mode == 1)return max(1,(int)(max(subatk / 20,subatk - cal_def(obj)) * max(0,100 + obj.weaken) / 100)) * subj.combo;
	else if(subj.mode == 2)return max(1,(int)(max(subatk / 20,subatk * (100 - cal_res(obj)) / 100) * max(0,100 + obj.weaken) / 100)) * subj.combo;
	else return subatk;//mode = 4
}

void Fight::settlement(){
	frameprintf("You Win!\nYou earn ");
	if(done.extraif()){
		player.exp += done.expextra;
		player.gold += done.goldextra;
		frameprintf("%d Exp,",done.expextra);
		linepreep(to_string(done.goldextra)+" gold.",2500);
		done.extrado();
	}
	else{
		player.exp += done.exp;
		player.gold += done.goldex;
		frameprintf("%d Exp,",done.exp);
		linepreep(to_string(done.goldex)+" gold.",2500);
	}
	int forlv = player.lv;
	while(player.lv < 100 && player.exp >= lvneed[player.lv + 1]){
		player.exp -= lvneed[player.lv + 1];
		player.lv++;
	}
	if(forlv != player.lv)frameprintf("Your Lv increases!    %d  \u2192  %d\n",forlv,player.lv);
}

void Fight::fight(int y,char_bat en[],string fightn,settle z){
	alsum = 0;
	for(const character *who : playerteam.ch){
		if(who && who != &Nullchar)chara[alsum++] = charcpy(*who);
	}
	alleft = alsum,ensum = enleft = y,fightname = fightn,done = z;
	for(int i = 0;i < y;i++)frisk[i]=en[i];
	if(fightmain())settlement();
	else linepreep("You Lose......",3000);
	frameprintf("\nPress [c] to return.\n");
	drawframe();
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
}

skill sk;
void skill_done(char_bat subj){
	
}

string code(string str){
	for(int i = 0;i < str.size();i++)if(islower(str[i]))str[i] = toupper(str[i]);
	return str;
}

char_bat charcpy(const character &char2){
	if(!char2.sk || !char2.wea)return char_bat{};
	char_bat char1{};
	char1.atk = char2.atk;
	char1.upatk_c = 0;
	char1.upatk_rate = 0;
	char1.targ = 1;
	char1.combo = char2.combo;
	char1.bullets = char2.firbullets;
	char1.def = char2.def;
	char1.updef_c = 0;
	char1.updef_rate = 0;
	char1.hp = char2.hp;
	char1.maxhp = char2.hp;
	char1.mode = char2.mode;
	char1.name = char2.name;
	char1.res = char2.res;
	char1.upres_c = 0;
	char1.silent = 0;
	char1.stun = 0;
	char1.weaken = 0;
	char1.sk = *(char2.sk);
	char1.sp = char2.sk -> firsp;
	char1.wea = *(char2.wea);
	char1.insupply = false;
	char1.alive = true;
	if(char2.sk->needsp == -1)char1.inskill = char2.sk->last;
	else char1.inskill = 0;
	return char1;
}
