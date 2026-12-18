#include"setups.h"
#include"platform.h"

#include<algorithm>
#include<cassert>
#include<cctype>
#include<windows.h>
#include<conio.h>

using namespace std;

ostringstream framecontent;

void clearScreen(){
	// Clear the off-screen frame buffer before composing the next screen.
	framecontent.str("");
	framecontent.clear();
}

void drawframe(){
	// Flush the composed frame buffer to the terminal via drawScreen.
	drawScreen(framecontent.str().c_str());
}

int GetDirection(){
    // Drain queued keys and wait for one navigation key (0=c, 1=Left, 2=Up, 3=Right, 4=Down, 5=b, 6=Enter).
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
		else if(ch == 'b' || ch == 'B')ret = 5;
		else if(ch == '\r')ret = 6;
    }
    return ret;
}

string direct_to_name(int x){
	// Convert a GetDirection() arrow code (1-4) into its display direction arrow.
	switch(x){
		case 2: return "\u2191";
		case 1: return "\u2190";
		case 3: return "\u2192";
		case 4: return "\u2193";
		default: return "";
	}
}

string colorizeIntFormat(const char *format){
	// Rewrite printf %...d specifiers (and an immediately following %%) to wrap output numbers in CLR_BLUE.
	string out;
	for(size_t i = 0;format[i];){
		if(format[i] != '%'){
			out += format[i++];
			continue;
		}
		if(format[i + 1] == '%'){
			out += "%%";
			i += 2;
			continue;
		}
		size_t j = i + 1;
		while(format[j] == '-' || format[j] == '+' || format[j] == ' ' || format[j] == '#' || format[j] == '0')j++;
		while(format[j] >= '0' && format[j] <= '9')j++;
		if(format[j] == '.'){
			j++;
			while(format[j] >= '0' && format[j] <= '9')j++;
		}
		if(format[j] == 'h' || format[j] == 'l'){
			char m = format[j++];
			if(format[j] == m)j++;
		}
		else if(format[j] == 'z' || format[j] == 'j' || format[j] == 't')j++;
		if(format[j] == 'd'){
			j++;
			if(format[j] == '%' && format[j + 1] == '%')j += 2;
			out += CLR_BLUE;
			out.append(format + i,j - i);
			out += CLR_RESET;
			i = j;
			continue;
		}
		if(format[j])j++;
		out.append(format + i,j - i);
		i = j;
	}
	return out;
}

string colorizeValues(const string &text){
	// Highlight standalone numeric values ([+-]?\d+%?) in CLR_BLUE, preserving ANSI spans and embedded digits (e.g. 2000VOLT).
	string out;
	out.reserve(text.size() + 32);
	bool inColor = false;
	for(size_t i = 0;i < text.size();i++){
		if(text[i] == '\033' && i + 1 < text.size() && text[i + 1] == '['){
			size_t j = i + 2;
			while(j < text.size() && !((text[j] >= 'A' && text[j] <= 'Z') || (text[j] >= 'a' && text[j] <= 'z')))j++;
			if(j < text.size())j++;
			const string seq = text.substr(i,j - i);
			inColor = (seq != CLR_RESET);
			out += seq;
			i = j - 1;
			continue;
		}
		if(inColor){
			out += text[i];
			continue;
		}
		const bool prevBoundary = (i == 0 || !isalnum(static_cast<unsigned char>(text[i - 1])));
		if(prevBoundary){
			const bool hasSign = (text[i] == '+' || text[i] == '-') && i + 1 < text.size()
				&& isdigit(static_cast<unsigned char>(text[i + 1]));
			if(hasSign || isdigit(static_cast<unsigned char>(text[i]))){
				size_t j = hasSign ? i + 1 : i;
				while(j < text.size() && isdigit(static_cast<unsigned char>(text[j])))j++;
				if(j < text.size() && text[j] == '%')j++;
				if(j == text.size() || !isalnum(static_cast<unsigned char>(text[j]))){
					out += CLR_BLUE;
					out.append(text,i,j - i);
					out += CLR_RESET;
					i = j - 1;
					continue;
				}
			}
		}
		out += text[i];
	}
	return out;
}

void waitforreturn(string footer){
	// Append footer, draw the current frame, and block until the user presses [c] or [Enter].
	frameprintf("%s",footer.c_str());
	drawframe();
	int key;
	do{
		key = GetDirection();
	}while(key != 0 && key != 6);
}

size_t visibleWidth(const string &text){
	// Return the visible terminal column width of text, ignoring ANSI CSI escape sequences.
	size_t width = 0;
	for(size_t i = 0;i < text.size();i++){
		unsigned char ch = static_cast<unsigned char>(text[i]);
		if(ch == '\033' && i + 1 < text.size() && text[i + 1] == '['){
			i += 2;
			while(i < text.size() && !((text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= 'a' && text[i] <= 'z')))i++;
			continue;
		}
		if((ch & 0xC0) == 0x80)continue;
		width += ch >= 0x80 ? 2 : 1;
	}
	return width;
}

string weapon::displayName() const{
	// Return name colored by weapon rarity (5-star light gold, 6-star deep gold; 4-star uncolored).
	if(name.empty())return "";
	if(star == 5)return string(CLR_GOLD5) + name + CLR_RESET;
	if(star == 6)return string(CLR_GOLD6) + name + CLR_RESET;
	return name;
}

string character::displayName() const{
	// Return name colored by character rarity (5-star light gold, 6-star deep gold).
	if(name.empty())return "";
	if(star == 5)return string(CLR_GOLD5) + name + CLR_RESET;
	if(star == 6)return string(CLR_GOLD6) + name + CLR_RESET;
	return name;
}

string char_bat::displayName() const{
	// Return name colored by character rarity (5/6-star gold) or enemy role (red [BOSS] + orange).
	if(name.empty())return "";
	if(star == 5)return string(CLR_GOLD5) + name + CLR_RESET;
	if(star == 6)return string(CLR_GOLD6) + name + CLR_RESET;
	if(name.compare(0,6,"[BOSS]") == 0){
		return string(CLR_RED) + "[BOSS]" + CLR_ORANGE + name.substr(6) + CLR_RESET;
	}
	return string(CLR_ORANGE) + name + CLR_RESET;
}

vector<int> char_bat::shuffledTargets(const char_bat targets[],int size,bool useMockery/*=true*/,bool checkHidden/*=true*/) const{
	// Return valid target indices from targets[0..size-1], sorted by descending mockery with equal-mockery tiers shuffled.
	// Uses selectTargets override when set (and useMockery/checkHidden are active).
	if(selectTargets && useMockery && checkHidden)return selectTargets(*this,targets,size);
	vector<int> order;
	for(int i = 0;i < size;i++){
		if(!targets[i].alive)continue;
		if(checkHidden && targets[i].hidden > 0 && anti_hide <= 0)continue;
		order.push_back(i);
	}
	if(!useMockery){
		random_shuffle(order.begin(),order.end());
		return order;
	}
	sort(order.begin(),order.end(),[&](int a,int b){return targets[a].mockery > targets[b].mockery;});
	for(size_t i = 0;i < order.size();){
		size_t j = i + 1;
		while(j < order.size() && targets[order[j]].mockery == targets[order[i]].mockery)j++;
		random_shuffle(order.begin() + i,order.begin() + j);
		i = j;
	}
	return order;
}

int W_cos(int x){
	// Return the decimal digit count of non-negative integer x (0 for 0), used for column padding.
	if(!x)return 0;
	return 1 + W_cos(x / 10);
}

int between(int le,int targ,int ri){
	// Clamp targ to the inclusive range [le, ri].
	return max(min(targ,ri),le);
}

void linepreep(const char st[],int minisec){
	// Append st with a trailing newline, draw the frame, and pause for minisec milliseconds.
	frameprintf("%s\n",st);
	drawframe();
	Sleep(minisec);
}
void exprinp(const char st[],int minisec){
	// Append st without a trailing newline, draw the frame, and pause for minisec milliseconds.
	frameprintf("%s",st);
	drawframe();
	Sleep(minisec);
}
void linepreep(string st,int minisec){linepreep(st.c_str(),minisec);} // std::string overload of linepreep.
void exprinp(string st,int minisec){exprinp(st.c_str(),minisec);} // std::string overload of exprinp.

int skill::actualAmmo(){
	// Compute total ammo required to cast this skill (combo * ammoCost).
	return combo*ammoCost;
}

void initSkill(skill &item,const string &name,int mode,int needsp,int last,int firsp/* = 0*/,bool consumeact/*=false*/){
	// Reset and populate core metadata for a skill template.
	// mode: 0=none/1=phys/2=arts/3=mixed/4=heal; needsp: -1=passive; last: duration (0=instant, -1=permanent); firsp: initial SP; consumeact: uses action on cast.
	item = skill{name,mode,needsp,last,firsp};
	item.consumeact = consumeact;
	item.hindertick = last > 0;
}

const char *weaponkindname(int kind){
	// Map a WeaponKind enum value to its display weapon-type name.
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
	// Register a weapon template into weaponpin[id] (RifleKind sets usebullets and star-based extraFirstAmmo: 4*->0, 5*->1, 6*->2).
	// kind: WeaponKind enum; star: rarity tier.
	assert(id >= 0 && id < catalogCapacity);
	assert(weaponpin[id].id == -1 || weaponpin[id].name == name);
	const int extraFirstAmmo = kind == RifleKind ? (star == 6 ? 2 : (star == 5 ? 1 : 0)) : 0;
	weaponpin[id] = weapon{atk,def,res,star,0,kind,id,kind == RifleKind,extraFirstAmmo,name};
}

character Nullchar;

character charapin[catalogCapacity];
void initCharacter(int id,const string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon *wea,
                   bool have,int combo/*=1*/){
	// Register a playable character template into charapin[id] (RifleKind auto-sets firbullets: 5*->4, 6*->5).
	// kind: WeaponKind; mode: normal-attack type (1=phys/2=arts); have: owned at start; combo: normal-attack hits.
	assert(id >= 0 && id < catalogCapacity);
	assert(charapin[id].id == -1 || charapin[id].name == name);
	const int firbullets = kind == RifleKind ? (star == 6 ? 5 : (star == 5 ? 4 : 0)) : 0;
	charapin[id] = character{name,mode,hp,res,def,atk,star,kind,firbullets,combo,id,have,&sk,wea};
}

void initCharacter(int id,const string &name,int kind,int star,int mode,
                   int atk,int def,int res,int hp,skill &sk,weapon &wea,
                   bool have,int combo/*=1*/){
	// Reference overload of initCharacter forwarding &wea as the equipped weapon pointer.
	initCharacter(id,name,kind,star,mode,atk,def,res,hp,sk,&wea,have,combo);
}

shopthing shopweapin[catalogCapacity],shopcharpin[catalogCapacity];
shopthing shopitempin[gameItemCount];
void wea(int itemId,int price,int id){
	// Register a weapon shop listing at shopweapin[id] referencing weaponpin[itemId] for price gold.
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && weaponpin[itemId].id == itemId);
	assert((shopweapin[id].id == -1 || shopweapin[id].itemId == itemId) && shopcharpin[id].id == -1);
	shopweapin[id] = shopthing{itemId,shopWeapon,price,id};
}

void cha(int itemId,int price,int id){
	// Register a character shop listing at shopcharpin[id] referencing charapin[itemId] for price gold.
	assert(id >= 0 && id < catalogCapacity);
	assert(itemId >= 0 && itemId < catalogCapacity && charapin[itemId].id == itemId);
	assert((shopcharpin[id].id == -1 || shopcharpin[id].itemId == itemId) && shopweapin[id].id == -1);
	shopcharpin[id] = shopthing{itemId,shopCharacter,price,id};
}

funcvoid nullfunc = []{};
funcbool truefunc = []{return true;};
funcbool falsefunc = []{return false;};
vector<pair<funcbool,string> > nullreq;

void menu::add(const string &name,const funcvoid &func,const vector<pair<funcbool,string> > &req/*=nullreq*/,const funcbool &disabled/*=falsefunc*/){
	// Append an option to this menu.
	// req: {predicate, errorMsg} checks run on Enter; disabled: predicate skipping this option during navigation.
	opts.push_back(menuoption{name,func,req,disabled});
}

void drawmenu(const menu &pmenu,int now,const char *marker/*="     \u2190"*/){
	// Render all menu options and footer into the frame buffer, marking index now with marker.
	int siz = (int)pmenu.opts.size();
	for(int i = 0;i < siz;i++){
		frameprintf("\n%s",pmenu.opts[i].name.c_str());
		if(now == i)frameprintf("%s",marker);
	}
	frameprintf("\n\n%s",pmenu.footer.c_str());
}

void showmenu(menu &pmenu,const funcbool &exitmenu/*=falsefunc*/){
	// Run an interactive arrow-key menu loop until [c] is pressed or exitmenu() returns true.
	// exitmenu: predicate evaluated before each redraw to close the menu automatically.
	int now = 0;
    while(!exitmenu()){
        clearScreen();
        if(pmenu.pre)pmenu.pre();
        const int siz = (int)pmenu.opts.size();
        if(now >= siz || pmenu.opts[now].disabled()){
            now = 0;
            while(now < siz && pmenu.opts[now].disabled())now++;
        }
        drawmenu(pmenu,now);
        drawframe();
        if(now == siz){
            while(GetDirection() != 0){}
            return;
        }
        int intge = GetDirection();
		while(intge != 0 && intge != 6){
			if(intge == 5 && (pmenu.onB || pmenu.onBIndex)){
				if(pmenu.onBIndex)pmenu.onBIndex(now);
				else pmenu.onB();
				break;
			}
			if(intge == 2 || intge == 4){
				const int step = intge == 2 ? -1 : 1;
				int next = (now + step + siz) % siz;
				while(next != now && pmenu.opts[next].disabled())next = (next + step + siz) % siz;
				if(next != now){
					now = next;
					break;
				}
			}
			intge = GetDirection();
		}
		if(intge == 0 && (!pmenu.allowCancel || pmenu.allowCancel()))break;
		if(intge == 6){
			bool canex = true;
			for(int i = 0;i < pmenu.opts[now].openrequire.size();i++){
				if(!(pmenu.opts[now].openrequire[i].first())){
					linepreep("\n"+pmenu.opts[now].openrequire[i].second,1500);canex = false;break;
				}
			}
			if(canex && pmenu.opts[now].func)pmenu.opts[now].func();
		}
	}
}

bool confirmmenu(funcvoid pre){
	// Draw a single-option Yes confirmation prompt using pre() and return true on Enter or false on [c].
	menu pmenu;int lim;
	if(pre)pre();
	pmenu.add("Yes",nullfunc);
	drawmenu(pmenu,0);
	drawframe();
	lim = GetDirection();
	while(lim != 0 && lim != 6){lim = GetDirection();}
	return lim == 6;
}

void showinventory(menu &pmenu,const char *empty,const funcbool &exitmenu/*=falsefunc*/){
	// Show pmenu like showmenu, or display empty with waitforreturn if pmenu has no options.
	// empty: fallback text when opts is empty; exitmenu: early-exit predicate forwarded to showmenu.
	if(pmenu.opts.empty()){
		clearScreen();
		if(pmenu.pre)pmenu.pre();
		frameprintf("%s",empty);
		waitforreturn();
		return;
	}
	showmenu(pmenu,exitmenu);
}

gameitem categoryThings[gameItemCount];

// Each entry is the EXP cost to reach the level at that index.
int lvneed[maxPlayerLevel + 1] = {
	0,0,20,30,45,60,80,100,125,155,190,
	230,275,325,380,440,505,575,650,730,815,
	905,1000,1100,1205,1315,1430,1550,1675,1805,1940
};

play player;

bool task::judgeAccompolished() const{
	// Return true if every completion requirement predicate in req currently holds.
	return all_of(req.begin(),req.end(),[](const funcbool &condition){return condition();});
}
task alltasks[tasktot];
