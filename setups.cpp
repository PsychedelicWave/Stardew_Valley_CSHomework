#include<iostream>
#include<iomanip>
#include<cstdio>
#include<cstdlib>
#include<vector>
#include<string>
#include<cstring>
#include<algorithm>
#include<cassert>
#include<vector>
#include<functional>
#include<windows.h>
#include<conio.h>
using namespace std;
typedef function<void()> funcvoid;
typedef function<bool()> funcbool;
void hideCursor(bool hide);

int GetDirection(){
    hideCursor(true);
    while(_kbhit()){
        int ch = _getch();
        if(ch == 0 || ch == 224)_getch();
    }
    int ret = 7;
    while(ret == 7){
        int ch = _getch();
        if(ch == 0 || ch == 224){
            switch(_getch()){
                case 72: ret = 2; break; // 上
                case 75: ret = 1; break; // 左
                case 77: ret = 3; break; // 右
                case 80: ret = 4; break; // 下
            }
        }
		else if(ch == 'c' || ch == 'C')ret = 0;
		else if(ch == '\r')ret = 6;
    }
    hideCursor(false);
    return ret;
}

HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

void gotoxy(int x, int y) {
    COORD p = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, p);
}

void hideCursor(bool hide) {                    // 隐藏光标，避免闪
    CONSOLE_CURSOR_INFO ci{};
    GetConsoleCursorInfo(hOut, &ci);
    ci.bVisible = !hide;
    SetConsoleCursorInfo(hOut, &ci);
}

void clearScreen() {
    fflush(stdout);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;
    DWORD cells = csbi.dwSize.X * csbi.dwSize.Y, written;
    COORD home = { 0, 0 };
    FillConsoleOutputCharacterA(hOut, ' ', cells, home, &written);          // 填空格
    FillConsoleOutputAttribute(hOut, csbi.wAttributes, cells, home, &written); // 复位颜色
    gotoxy(0, 0);
}

int W_cos(int x){
	if(!x)return 0;
	return 1 + W_cos(x / 10);
}

int between(int le,int targ,int ri){
	return max(min(targ,ri),le);
}

void linepreep(const char st[],int minisec){
	printf("%s\n",st);
	Sleep(minisec);
}
void exprinp(const char st[],int minisec){
	printf("%s",st);
	Sleep(minisec);
}
void linepreep(string st,int minisec){linepreep(st.c_str(),minisec);}
void stprinp(string st,int minisec){exprinp(st.c_str(),minisec);}

struct skill{
	string name;
	bool open;//mode 0不攻击,1物理,2法术,3混伤,4治疗,open true手动开启,false自动开启; 
	int mode,needsp,last,atk = 0,atk_rate = 0,upatk_c = 0,upatk_rate = 0,updef_c = 0,updef_rate = 0;
	int firsp = 0,uphp = 0,upres_c = 0,anothermode = 0,anti_def_c = 0,anti_def_rate = 0;
	int anti_atk_rate = 0,anti_atk_c = 0,anti_res = 0,up_combo = 0,stunself = 0,anti_stun = 0,every_stun = 0;
	int silentime = 0,weak = 0,begin_upbullets = 0,done_upbullets = 0,up_tar = 0,selfweak = 0;
};//needsp为-1表示被动  last为-1表示永久 

void initSkill(skill &item,const string &name,int mode,bool open,int needsp,int last){
	item = skill{name,open,mode,needsp,last};
}

struct weapon{
	int atk,def,res,star,sumhave,kind;
	int id = -1;
	bool usebullets;
	string name;
};

constexpr int catalogCapacity = 110;
weapon weaponpin[catalogCapacity];
void initWeapon(int id,const string &name,int kind,int star,int atk,int def,int res){
	assert(id >= 0 && id < catalogCapacity);
	assert(weaponpin[id].id == -1 || weaponpin[id].name == name);
	weaponpin[id] = weapon{atk,def,res,star,0,kind,id,kind == 0,name};
}

struct character{
	string name;
	int mode,hp,res,def,atk,star,kind,firbullets,combo;
	int id = -1;
	bool have;
	skill sk;
	int weaponId = -1;
};

character charapin[catalogCapacity];
void initCharacter(int id,const string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,const skill &sk,int weaponId,
                   bool have,int firbullets = 0,int combo = 1){
	assert(id >= 0 && id < catalogCapacity);
	assert(charapin[id].id == -1 || charapin[id].name == name);
	charapin[id] = character{name,mode,hp,res,def,atk,star,kind,firbullets,combo,id,have,sk,weaponId};
}

struct char_bat{
	string name;
	int bullets,mode,hp,maxhp,sp,res,upres_c,def,updef_c,updef_rate;
	int atk,upatk_c,upatk_rate,stun,silent,combo,weaken,targ,inskill;//combo连击 insupply装弹 
	bool insupply,alive,acted;
	skill sk;
	weapon wea;
}Nullchar;

struct shopthing{
	int itemId = -1;
	bool tybuy; // true: character, false: weapon
	int sunning,nlv;
	int id = -1;
};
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

struct menuoption{
	string name;
	funcvoid func = nullptr;
	vector<pair<funcbool,string> > openrequire;
	funcbool disabled;
};

struct menu{
	funcvoid pre = nullptr;
	vector<menuoption>opts;
	string footer = "Press [c] to return";
	void add(const string &name,const funcvoid &func,const vector<pair<funcbool,string> > &req = nullreq,const funcbool &disabled = falsefunc){
		opts.push_back(menuoption{name,func,req,disabled});
	}
};

void drawmenu(const menu &pmenu,int now,const char *marker = "     \u2190"){
	int siz = (int)pmenu.opts.size();
	for(int i = 0;i < siz;i++){
		printf("\n%s",pmenu.opts[i].name.c_str());
		if(now == i)printf("%s",marker);
	}
	printf("\n\n%s",pmenu.footer.c_str());
}

void showmenu(menu &pmenu,const funcbool &exitmenu = falsefunc){
	int now = 0, intge, limrec;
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
        NOFRE:intge = GetDirection();
		if(intge == 0)break;
		else if(intge == 2 && now > 0){
			limrec = now;
			while(pmenu.opts[--now].disabled())if(!now){
				now = limrec;goto NOFRE;
			}
		}
		else if(intge == 4 && now < siz - 1){
			limrec = now;
			while(pmenu.opts[++now].disabled())if(now == siz - 1){
				now = limrec;goto NOFRE;
			}
		}
		else if(intge == 6 && now < siz){
			bool canex = true;
			for(int i = 0;i < pmenu.opts[now].openrequire.size();i++){
				if(!(pmenu.opts[now].openrequire[i].first())){
					linepreep("\n"+pmenu.opts[now].openrequire[i].second,2000);canex = false;break;
				}
			}
			if(canex && pmenu.opts[now].func)pmenu.opts[now].func();
		}
		else goto NOFRE;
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

struct play{
	string name,per_sig;
	int lv,exp,gold;
}player;

double cal_atk(char_bat subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);}
double cal_def(char_bat subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);}
int cal_res(char_bat subj){return between(0,subj.res + subj.wea.res + subj.upres_c,100);}
void skill_start(char_bat,char_bat[]);
void skill_done(char_bat);
vector<int>charatar[5],frisktar[5];

struct settle{
	int expextra,goldextra,exp,goldex;funcbool extraif;funcvoid extrado;
	settle(int x,int y,int z,int w,funcbool eif = falsefunc,funcvoid edo = nullfunc){goldex =x,exp=y,goldextra=z,expextra=w,extraif=eif,extrado=edo;}
};

struct Fight{
	private:
	int alsum,ensum;int alleft,enleft;
	char_bat chara[5],frisk[5];string fightname;settle done{0,0,0,0};
	bool endgame(){return !alleft || !enleft;};

	void skillmenu(int i){
		chara[i].acted = true;
		chara[i].sp = 0;chara[i].inskill = chara[i].sk.last;
		skill_start(chara[i],frisk);
	}

	void atkmenu(int i){
		menu pmenu;int atked = 0;bool att[5];memset(att,0,sizeof(att));
		pmenu.pre = [&]{
			printfightUI();
			printf("Choose an enemy to attack:");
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
				if(exct.mode == 1)printf("%s has done %d physical damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
				if(exct.mode == 2)printf("%s has done %d arts damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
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

	void changesupply(int i){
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

	void opt_menu(int i){
		menu pmenu;
		if(!chara[i].sk.open && chara[i].sp >= chara[i].sk.needsp && !chara[i].inskill && !chara[i].silent && !chara[i].insupply){
			skillmenu(i);return;
		}
		pmenu.pre = [&]{
			printfightUI();
			printf("%s",chara[i].name.c_str());
			if(chara[i].silent)printf("   Silenced   %d",chara[i].silent);
			if(chara[i].inskill)printf("   Skill Continuing   %d",chara[i].inskill);
			if(chara[i].sp >= chara[i].sk.needsp && !chara[i].inskill && !chara[i].silent)printf("'s skill \"%s\" is ready:",chara[i].sk.name.c_str());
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

	bool fightmain(){
		while(true){
			for(int i = 0;i < alsum;i++)chara[i].acted = false;
			menu pmenu;
			pmenu.pre = [&]{
				printfightUI();
				printf("Choose a character to act:");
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
			for(int i = 0;i < ensum;i++){
				if(frisk[i].stun || !frisk[i].alive)continue;
				if(!frisk[i].silent && frisk[i].sp >= frisk[i].sk.needsp && !frisk[i].inskill){
					frisk[i].sp = 0;frisk[i].inskill = frisk[i].sk.last;
					skill_start(frisk[i],chara);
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
						if(exct.mode == 1)printf("%s has done %d physical damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
						if(exct.mode == 2)printf("%s has done %d arts damage to %s",exct.name.c_str(),truedam,targ.name.c_str());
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

	void printfightUI(){
		int spcnt;
		cout << fightname;
		printf("\nAllies:");
		for(int i = 0;i < alsum;i++){
			printf("\n");
			cout << left << setw(15) << chara[i].name;
			if(!chara[i].alive){
				printf("Defeated\n");
				continue;
			}
			spcnt = (!chara[i].hp) ? 1 : W_cos(chara[i].hp);
			printf("HP:%d/%-6d",chara[i].hp,chara[i].maxhp);
			for(int i = 1;i <= 4 - spcnt;i++)printf(" ");
			printf("ATK:%-6d",(int)(cal_atk(chara[i])));
			printf("DEF:%-6d",(int)(cal_def(chara[i])));
			printf("RES:%-6d",cal_res(chara[i]));
			if(chara[i].sk.needsp != -1){
				spcnt = (!chara[i].sp) ? 1 : W_cos(chara[i].sp);
				printf("SP:%d/%-4d",chara[i].sp,chara[i].sk.needsp);
				for(int i = 1;i <= 4 - spcnt;i++)printf(" ");
			}
			if(chara[i].wea.usebullets)printf("Bullets:%d",chara[i].bullets);
			printf("\n");
			if(chara[i].combo > 1)printf("combo %-4d",chara[i].combo);
			if(chara[i].stun)printf("Stunned %d   ",chara[i].stun);
			if(chara[i].silent)printf("Silenced %d  ",chara[i].silent);
			if(chara[i].inskill)printf("Skill Continuing %d   ",chara[i].inskill);
			if(chara[i].weaken > 0)printf("Weak %d",chara[i].weaken);
			if(chara[i].weaken < 0)printf("Protection %d",-chara[i].weaken);
			if(chara[i].weaken){
				cout << "%";printf("   ");
			}
			if(chara[i].insupply)printf("Supplying   ");
			if(chara[i].acted)printf("Acted");
		}
		printf("\n\nEnemies:");
		for(int i = 0;i < ensum;i++){
			printf("\n");
			cout << left << setw(15) << frisk[i].name;
			if(!frisk[i].alive){
				printf("Defeated\n");
				continue;
			}
			spcnt = (!frisk[i].hp) ? 1 : W_cos(frisk[i].hp);
			printf("HP:%d/%-6d",frisk[i].hp,frisk[i].maxhp);
			for(int i = 1;i <= 4 - spcnt;i++)printf(" ");
			printf("ATK:%-6d",(int)(cal_atk(frisk[i])));
			printf("DEF:%-6d",(int)(cal_def(frisk[i])));
			printf("RES:%-6d",cal_res(frisk[i]));
			if(frisk[i].sk.needsp != -1){
				spcnt = (!frisk[i].sp) ? 1 : W_cos(frisk[i].sp);
				printf("SP:%d/%d",frisk[i].sp,frisk[i].sk.needsp);
			}
			printf("\n");
			if(frisk[i].combo > 1)printf("combo %-4d",frisk[i].combo);
			if(frisk[i].stun)printf("Stunned %d   ",frisk[i].stun);
			if(frisk[i].silent)printf("Silenced %d  ",frisk[i].silent);
			if(frisk[i].inskill)printf("Skill Continuing %d   ",frisk[i].inskill);
			if(frisk[i].weaken > 0)printf("Weak %d",frisk[i].weaken);
			if(frisk[i].weaken < 0)printf("Protection %d",-frisk[i].weaken);
			if(frisk[i].weaken){
				cout << "%";printf("   ");
			}
		}
		printf("\n\n");
	}

	int cal_dam(char_bat subj,char_bat obj){
		double subatk = cal_atk(subj);
		if(subj.mode == 1)return max(1,(int)(max(subatk / 20,subatk - cal_def(obj)) * max(0,100 + obj.weaken) / 100)) * subj.combo;
		else if(subj.mode == 2)return max(1,(int)(max(subatk / 20,subatk * (100 - cal_res(obj)) / 100) * max(0,100 + obj.weaken) / 100)) * subj.combo;
		else return subatk;//mode = 4
	}

	void settlement(){
		printf("You Win!\nYou earn ");
		if(done.extraif()){
			player.exp += done.expextra;
			player.gold += done.goldextra;
			printf("%d Exp,",done.expextra);
			linepreep(to_string(done.goldextra)+" gold.",2500);
			done.extrado();
		}
		else{
			player.exp += done.exp;
			player.gold += done.goldex;
			printf("%d Exp,",done.exp);
			linepreep(to_string(done.goldex)+" gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv < 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  \u2192  %d\n",forlv,player.lv);
	}
	public:
	void fight(int x,int y,char_bat al[],char_bat en[],string fightn,settle z){
		alsum = alleft = x,ensum = enleft = y,fightname = fightn,done = z;
		for(int i = 0;i < x;i++)chara[i]=al[i];
		for(int i = 0;i < y;i++)frisk[i]=en[i];
		if(fightmain())settlement();
		else linepreep("You Lose......",3000);
		printf("\nPress [c] to return.\n");
		int rrr = 1;
		while(rrr){
			rrr = GetDirection();
		}
	}
};

skill sk;
void skill_start(char_bat subj,char_bat obj[]){
	
}

void skill_done(char_bat subj){
	
}

string code(string str){
	for(int i = 0;i < str.size();i++)if(islower(str[i]))str[i] = toupper(str[i]);
	return str;
}

char_bat charcpy(const character &char2){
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
	char1.sk = char2.sk;
	char1.sp = char2.sk.firsp;
	if(char2.weaponId != -1){
		assert(char2.weaponId >= 0 && char2.weaponId < catalogCapacity);
		assert(weaponpin[char2.weaponId].id == char2.weaponId);
		char1.wea = weaponpin[char2.weaponId];
	}
	char1.insupply = false; 
	char1.alive = true;
	if(char2.sk.needsp == -1)char1.inskill = char2.sk.last;
	else char1.inskill = 0;
	return char1;
}

