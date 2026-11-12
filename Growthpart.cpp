#include<sstream>

bool buy_prog(shopthing whatpro){
	menu pmenu;
	pmenu.pre = [&]{
		printf("Are you sure to buy \"%s\" in %d %s?\n",
		       (whatpro.tybuy ? whatpro.whatch.name : whatpro.whatwea.name).c_str(),
		       whatpro.sunning,typayname[whatpro.typay].c_str());
	};
	bool answered = false,confirmed = false;
	pmenu.add("Yes",[&]{confirmed = true;answered = true;});
	pmenu.add("No",[&]{answered = true;});
	showmenu(pmenu,[&]{return answered;});
	if(confirmed){
		clearScreen();
		if(whatpro.typay == 1){
			if(player.gold < whatpro.sunning){
				linepreep("Your gold isn't enough!",3000);
				return false;
			}
			player.gold -= whatpro.sunning;
			printf("You use %d gold to buy \"",whatpro.sunning);
			cout << whatpro.whatwea.name;
			printf("\".You left %d ",player.gold);
			linepreep("gold.",5000);
			return true;
		}
		else if(whatpro.typay == 2){
			if(player.coupon < whatpro.sunning){
				linepreep("Your coupons aren't enough!",3000);
				return false;
			}
			player.coupon -= whatpro.sunning;
			printf("You use %d coupons to buy \"",whatpro.sunning);
			cout << whatpro.whatwea.name;
			printf("\".You left %d ",player.coupon);
			linepreep("coupons.",5000);
			return true;
		}
		else{
			if(player.diamond < whatpro.sunning){
				linepreep("Your diamonds aren't enough!",3000);
				return false;
			}
			player.diamond -= whatpro.sunning;
			printf("You use %d diamonds to buy \"",whatpro.sunning);
			cout << whatpro.whatwea.name;
			printf("\".You left %d ",player.diamond);
			linepreep("diamonds.",5000);
			return true;
		}
	}
	return false;
}

void weaponshop(){
	menu pmenu;
	pmenu.pre = []{
		printf("Weapons Shop\n");
		printf("Gold:%d    Coupon:%d    Diamond:%d",player.gold,player.coupon,player.diamond);
	};
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	auto add = [&pmenu](int level,shopthing &item,weapon &owned){
		if(player.lv < level)return;
		ostringstream label;
		label << left << setw(20) << item.whatwea.name << item.sunning << typayname[item.typay];
		pmenu.add(label.str(),[&item,&owned]{
			if(buy_prog(item))owned.sumhave++;
		});
	};
	add(5,_gun,Gun);
	add(5,_wood,Wood);
	add(5,_old,Old);
	add(5,_sword,Sword);
	add(5,_worn,Worn);
	add(7,_sharp,Sharp);
	add(7,_plocie,Plocie);
	add(8,_good,Good);
	add(8,_new,New);
	add(10,_metal,Metal);
	add(10,_wizard,Wizard);
	add(10,_king,King);
	add(10,_military,Military);
	add(14,_steel,Steel);
	add(15,_sniper,Sniper);
	add(15,_armor,Armor);
	add(20,_fire,Fire);
	add(20,_storm,Storm);
	add(20,_hero,Hero);
	add(20,_future,Future);
	showmenu(pmenu);
}

void upchar(){
	menu pmenu;
	pmenu.pre = []{
		printf("Level:%d    Exp:%d/%d\n",player.lv,player.exp,lvneed[player.lv + 1]);
	};
	pmenu.add("Characters",upchar);
	pmenu.add("Weapons",[]{linepreep("\nStill Developing......",3000);},
	          {make_pair([]{return player.lv >= 5;},"You must get Level 5!")});
	showmenu(pmenu);
}

