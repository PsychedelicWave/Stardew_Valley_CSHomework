#include<sstream>

bool buy_prog(const shopthing &whatpro){
	if(whatpro.tybuy ? !whatpro.whatch : !whatpro.whatwea)return false;
	const string &name = whatpro.tybuy ? whatpro.whatch->name : whatpro.whatwea->name;
	menu pmenu;
	pmenu.pre = [&]{
		printf("Are you sure to buy \"%s\" in %d gold?\n",name.c_str(),whatpro.sunning);
	};
	bool answered = false,confirmed = false;
	pmenu.add("Yes",[&]{confirmed = true;answered = true;});
	pmenu.add("No",[&]{answered = true;});
	showmenu(pmenu,[&]{return answered;});
	if(confirmed){
		clearScreen();
		if(player.gold < whatpro.sunning){
			linepreep("Your gold isn't enough!",3000);
			return false;
		}
		player.gold -= whatpro.sunning;
		if(whatpro.tybuy)whatpro.whatch->have = true;
		else whatpro.whatwea->sumhave++;
		printf("You use %d gold to buy \"",whatpro.sunning);
		cout << name;
		printf("\".You left %d ",player.gold);
		linepreep("gold.",5000);
		return true;
	}
	return false;
}

void weaponshop(){
	menu pmenu;
	pmenu.pre = []{
		printf("Weapons Shop\n");
		printf("Gold:%d",player.gold);
	};
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	for(const shopthing *item : shopweapin){
		if(!item || player.lv < item->nlv)continue;
		ostringstream label;
		label << left << setw(20) << item->whatwea->name << item->sunning << "gold";
		pmenu.add(label.str(),[item]{buy_prog(*item);});
	}
	showmenu(pmenu);
}

