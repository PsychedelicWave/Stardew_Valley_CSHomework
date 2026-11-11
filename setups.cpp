#include<iostream>
#include<iomanip>
#include<cstdio>
#include<cstdlib>
#include<vector>
#include<string>
#include<cstring>
#include<algorithm>
#include<vector>
#include<functional>
#include<windows.h>
#include<conio.h>
using namespace std;
typedef function<void()> funcvoid;
void hideCursor(bool hide);

int GetDirection(){
    hideCursor(true);
    int ret = 7;char ch;
    do{
        while(kbhit())ch = getch();
        do{
        	ch = getch();	
		}while(ch == -32);
        switch(ch){
	        case 72:   
	            ret = 2; //上
	            break;
	        case 75:   
	            ret = 1; //左
	            break;
	        case 77:   
	            ret = 3; //右
	            break;
	        case 80:   
	            ret = 4; //下
	            break;
	        case 'c':   
	            ret = 0;
	            break;
	        case 'C':   
	            ret = 0;
	            break;
	        case 13:   
	            ret = 6;
	            break;
	        default:   
	            break;
        }
    }while (ret >= 7);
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
void stline(string st,int minisec){
	cout << st;
	printf("\n");
	Sleep(minisec);
}
void stprinp(string st,int minisec){
	cout << st;
	Sleep(minisec);
}

struct skill{
	string name;
	bool open;//mode 0不攻击,1物理,2法术,3混伤,4治疗,open true手动开启,false自动开启; 
	int mode,needsp,lv,last,atk = 0,atk_rate = 0,upatk_c = 0,upatk_rate = 0,updef_c = 0,updef_rate = 0;
	int firsp = 0,uphp = 0,upres_c = 0,anothermode = 0,anti_def_c = 0,anti_def_rate = 0;
	int anti_atk_rate = 0,anti_atk_c = 0,anti_res = 0,up_combo = 0,stunself = 0,anti_stun = 0,every_stun = 0;
	int silentime = 0,weak = 0,begin_upbullets = 0,done_upbullets = 0,up_tar = 0,selfweak = 0;
};//needsp为-1表示被动  last为-1表示永久 

struct weapon{
	int atk,lv,def,res,star,sumhave,kind;//usebullets是使用子弹个数，为零则不是枪 
	bool usebullets;
	string name;//kind0是枪1是矛2是法杖3是剑4是盾 
};

struct character{
	string name;
	int mode,hp,res,def,atk,lv,star,exp,elite,kind,firbullets,combo,targ;//atk_atatime为攻击目标数 
	bool have;
	skill sk;
	weapon wea;
};

struct char_bat{
	string name;
	int bullets,mode,hp,maxhp,sp,res,upres_c,def,updef_c,updef_rate;
	int atk,upatk_c,upatk_rate,stun,silent,combo,weaken,targ,inskill;//combo连击 insupply装弹 
	bool insupply,alive,acted;
	skill sk;
	weapon wea;
}Nullchar;

struct shopthing{
	character whatch;
	weapon whatwea;
	bool tybuy; //true表示人物,false表示武器
	int typay,sunning,matel;//typay1表示金币,2表示点券,3表示钻石 
};

function<bool()> truefunc = []{return true;};
function<bool()> falsefunc = []{return false;};

struct menuoption{
	string name,npnotice;
	function<bool()> openrequire = nullptr;
	funcvoid func = nullptr;
};

struct menu{
	funcvoid pre = nullptr;
	vector<menuoption>opts;
	string footer = "\n\nPress [c] to return\n";
	void add(string name,function<bool()> openrequire,string npnotice,funcvoid func){
		opts.push_back(menuoption{name,npnotice,openrequire,func});
	}
};

void drawmenu(const menu &pmenu,int now,const char *marker = "     ??"){
	if(pmenu.pre)pmenu.pre();
	for(int i = 0;i < (int)pmenu.opts.size();i++){
		printf("\n%s",pmenu.opts[i].name.c_str());
		if(now == i)printf("%s",marker);
	}
	printf("%s",pmenu.footer.c_str());
}

int selectmenu(const menu &pmenu,int &now,bool canReturn = true){
	while(true){
		clearScreen();
		drawmenu(pmenu,now);
		const int siz = (int)pmenu.opts.size();
		NOFRE:int intge = GetDirection();
		if(intge == 0 && canReturn)return -1;
		else if(intge == 2 && now > 0)now--;
		else if(intge == 4 && now < siz - 1)now++;
		else if(intge == 6 && now < siz)return now;
		else goto NOFRE;
	}
}

void showmenu(const menu &pmenu){
	int now = 0;
	while(selectmenu(pmenu,now) != -1){
		if(pmenu.opts[now].func)pmenu.opts[now].func();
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
/*				   90     91     93     94      95      96      97      98      99      100*/
				   600000,700000,850000,1000000,2000000,3000000,4000000,5000000,6500000,10000000};

struct play{
	string name,per_sig;
	int lv,exp,gold,coupon,diamond;//defense防御,resistance法抗,coupon点券 
	int low_expU,med_expU,high_expU;
}player;

void printfightUI(int,int,char_bat[],char_bat[],string);
double cal_atk(char_bat subj){return max(0.0,1.0 * (subj.atk + subj.wea.atk) * max(0,100 + subj.upatk_rate) / 100 + subj.upatk_c);}
double cal_def(char_bat subj){return max(0.0,1.0 * (subj.def + subj.wea.def) * max(0,100 + subj.updef_rate) / 100 + subj.updef_c);}
int cal_res(char_bat subj){return between(0,subj.res + subj.wea.res + subj.upres_c,100);}
int cal_dam(char_bat,char_bat);
void skill_start(char_bat,char_bat[]);
void skill_done(char_bat);
vector<int>charatar[5],frisktar[5];

bool fight(int alsum,int ensum,char_bat chara[],char_bat frisk[],string fightname){
	int intge,now,truedam,lim,chos,limrec,alleft = alsum,enleft = ensum;
	bool att[5]; 
	while(true){
		for(int i = 0;i < alsum;i++)chara[i].acted = false;
		while(true){
			AGAIN:;
			now = 0;
			while(!chara[now].alive)now++;
			while(true){
				menu pmenu;
				pmenu.pre = [&]{
					printfightUI(alsum,ensum,chara,frisk,fightname);
					printf("Choose a character to act:");
				};
				for(int i = 0;i < alsum;i++){
					string name = chara[i].name;
					if(!chara[i].alive)name += "   Defeated";
					else if(chara[i].sp == chara[i].sk.needsp && !chara[i].silent)name += " !";
					pmenu.add(name,truefunc,"",nullptr);
				}
				pmenu.footer = "\n\nPress [c] to end you turn in advance";
				drawmenu(pmenu,now,"     ←");
				NOFRE:intge = GetDirection();
				if(intge == 2 && now != 0){
					limrec = now;
					while(!chara[--now].alive)if(!now){
						now = limrec;goto NOFRE;
					}
				}
				else if(intge == 4 && now != alsum - 1){
					limrec = now;
					while(!chara[++now].alive)if(now == alsum - 1){
						now = limrec;goto NOFRE;
					}
				}
				else if(intge == 6){
					if(chara[now].stun){
						linepreep("\nThis character has been stunned.",1500);
						continue;
					}
					if(chara[now].acted){
						linepreep("\nThis character has taken action this round.",1500);
						continue;
					}
					lim = now;
					break;
				}
				else if(!intge)goto ENDTURNCHARA;
				else goto NOFRE;
			}
			if(chara[lim].sk.open || chara[lim].sp < chara[lim].sk.needsp || chara[lim].inskill || chara[lim].silent){
				now = 0;chos = 0;limrec = 0;
				while(true){
					menu pmenu;
					pmenu.pre = [&]{
						printfightUI(alsum,ensum,chara,frisk,fightname);
						cout << chara[lim].name;
						if(chara[lim].silent){
							printf("   Silenced   %d");
						}
						if(chara[lim].inskill){
							printf("   Skill Continuing   %d");
						}
						if(chara[lim].sp >= chara[lim].sk.needsp && !chara[lim].inskill && !chara[lim].silent){
							printf("'s skill \"");
							cout << chara[lim].sk.name;
							printf("\" is ready:");
						}
					};
					int selected = -1;
					if((chara[lim].wea.usebullets && chara[lim].bullets >= chara[lim].combo && !chara[lim].insupply) || !chara[lim].wea.usebullets){
						if(now == 0)selected = (int)pmenu.opts.size();
						pmenu.add("Normal Attack",truefunc,"",nullptr);
					}
					else limrec = now = 1;
					if(chara[lim].wea.usebullets){
						if(now == 1)selected = (int)pmenu.opts.size();
						pmenu.add(chara[lim].insupply ? "End Supply Mode" : "Enter Supply Mode",truefunc,"",nullptr);
						chos = 1;
					}
					if(chara[lim].sp >= chara[lim].sk.needsp && !chara[lim].inskill && !chara[lim].silent && !chara[lim].insupply){
						if(now == 2)selected = (int)pmenu.opts.size();
						pmenu.add("Use the skill",truefunc,"",nullptr);
						chos = 2;
					}
					pmenu.footer = "\n\nPress [c] to return";
					drawmenu(pmenu,selected,"     ←");
					NOFRE2:intge = GetDirection();
					if(intge == 2 && now > limrec){
						now--;
						if(!chara[lim].wea.usebullets)now--;
					}
					else if(intge == 4 && now < chos){
						now++;
						if(!chara[lim].wea.usebullets)now++;
					}
					else if(intge == 6){
						limrec = now;
						break;
					}
					else if(!intge)goto AGAIN;
					else goto NOFRE2;
				}
			}
			else limrec = 2;
			if(limrec == 2){
				chara[lim].acted = true;
				chara[lim].sp = 0;chara[lim].inskill = chara[lim].sk.last;
				skill_start(chara[lim],frisk);
			}
			else if(limrec == 1){
				if(chara[lim].insupply){
					chara[lim].insupply = false;
					chara[lim].weaken -= 50;
					chara[lim].upres_c += 20;
					chara[lim].updef_rate += 50;
				}
				else{
					chara[lim].insupply = true;
					chara[lim].acted = true;
					chara[lim].weaken += 50;
					chara[lim].upres_c -= 20;
					chara[lim].updef_rate -= 50;
				}
			}	
			else{
				memset(att,0,sizeof(att));
				for(int i = 1;i <= chara[lim].targ;i++){
					now = 0,chos = 0;
					while(!frisk[now].alive)now++;
					while(true){
						menu pmenu;
						pmenu.pre = [&]{
							printfightUI(alsum,ensum,chara,frisk,fightname);
							printf("Choose an enemy to attack:");
						};
						for(int j = 0;j < ensum;j++){
							string name = frisk[j].name;
							if(!frisk[j].alive)name += "   Defeated";
							pmenu.add(name,truefunc,"",nullptr);
						}
						pmenu.footer = "\n\nPress [c] to return";
						drawmenu(pmenu,now,"     ←");
						NOFRE3:intge = GetDirection();
						if(intge == 2 && now){
							limrec = now;
							while(!frisk[--now].alive)if(!now){
								now = limrec;goto NOFRE3;
							}
						}
						else if(intge == 4 && now != ensum - 1){
							limrec = now;
							while(!frisk[++now].alive)if(now == ensum - 1){
								now = limrec;goto NOFRE3;
							}
						}
						else if(intge == 6){
							if(att[now]){
								linepreep("\nThis enemy has been attacked by the same character previously.",1500);
								continue;
							}
							chara[lim].acted = true;
							chos = now;att[now] = true;
							break;
						}
						else if(!intge)goto AGAIN;
						else goto NOFRE3;
					}
					truedam = cal_dam(chara[lim],frisk[chos]); 
					if(chara[lim].wea.usebullets)chara[lim].bullets -= chara[lim].combo;
					frisk[chos].hp -= truedam;
					frisk[chos].hp = max(0,frisk[chos].hp);
					printfightUI(alsum,ensum,chara,frisk,fightname);
					cout << chara[lim].name;
					if(chara[lim].mode == 1)printf(" has done %d physical damage to ",truedam);
					if(chara[lim].mode == 2)printf(" has done %d arts damage to ",truedam);
					cout << frisk[chos].name;
					linepreep("!",1500);
					if(frisk[chos].hp == 0){
						cout << frisk[chos].name;
						frisk[chos].alive = false;
						linepreep(" has been defeated!",2000);
						if(!--enleft)goto ENDBATTLE;
					}
					if(chara[lim].wea.usebullets && chara[lim].bullets < chara[lim].combo)break;
				}
			}
		}
		ENDTURNCHARA:;
		for(int i = 0;i < ensum;i++){
			if(frisk[i].stun || !frisk[i].alive)continue;
			if(!frisk[i].silent && frisk[i].sp >= frisk[i].sk.needsp && !frisk[i].inskill){
				frisk[i].sp = 0;frisk[i].inskill = frisk[i].sk.last;
				skill_start(frisk[i],chara);
			}
			else{
				memset(att,0,sizeof(att));limrec = 0;
				for(int j = 1;j <= frisk[i].targ;j++){
					lim = rand() % (alleft - limrec),chos = 0;
					for(int k = 0;k < alsum;k++){
						if(chos == lim && chara[k].alive && !att[k]){
							chos = k;att[k] = true;break;
						}
						if(chara[k].alive && !att[k])chos++;
					}
					truedam = cal_dam(frisk[i],chara[chos]); 
					chara[chos].hp -= truedam;
					chara[chos].hp = max(0,chara[chos].hp);
					printfightUI(alsum,ensum,chara,frisk,fightname);
					cout << frisk[i].name;
					if(frisk[i].mode == 1)printf(" has done %d physical damage to ",truedam);
					if(frisk[i].mode == 2)printf(" has done %d arts damage to ",truedam);
					cout << chara[chos].name;
					linepreep("!",1500);
					if(chara[chos].hp == 0){
						cout << chara[chos].name;
						chara[chos].alive = false;
						linepreep(" has been defeated!",2000);
						if(!--alleft)goto ENDBATTLE;
						limrec--;
					}
					if(alleft == ++limrec)break;
				}
			}
		}
		printfightUI(alsum,ensum,chara,frisk,fightname);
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
	ENDBATTLE:;
	printfightUI(alsum,ensum,chara,frisk,fightname);
	if(!enleft)return true;
	else return false;
}

void printfightUI(int alsum,int ensum,char_bat chara[],char_bat frisk[],string fightname){
	clearScreen();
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
skill sk;
void skill_start(char_bat subj,char_bat obj[]){
	
}

void skill_done(char_bat subj){
	
}

string code(string str){
	for(int i = 0;i < str.size();i++)if(islower(str[i]))str[i] = toupper(str[i]);
	return str;
}

char_bat charcpy(character char2){
	char_bat char1;
	char1.atk = char2.atk;
	char1.upatk_c = 0;
	char1.upatk_rate = 0;
	char1.targ = char2.targ;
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
	char1.wea = char2.wea;
	char1.insupply = false; 
	char1.alive = true;
	if(char2.sk.needsp == -1)char1.inskill = char2.sk.last;
	else char1.inskill = 0;
	return char1;
}

int expcal(int lv,int star){
	int base = 12 + 2 * star;
	for(int i = 1;i < lv;i++){
		base *= 11;
		base /= 10;
	}
	return base;
}

