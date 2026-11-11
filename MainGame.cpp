#include"things.cpp" 
#include"module.cpp"

void mainmenu();

int main(){
	hideCursor(false);
	Loading();
	linepreep("Psychedelic_Wave Games",3000);
	string shorttime = "";
	bool fi = true;
	while(true){
		clearScreen();
		printf("Psychedelic_Wave Games\n");
		if(fi){
			fi = false;goto SKIP_ATT;
		}
		if(player.name.find(" ") != -1){
			printf("Please type no [Space]s.\n");
		}
		else if(shorttime == "METTACRIT" || shorttime == "MTC" || shorttime == "MIKE" || shorttime == "TRICK" || shorttime == "CORIN" || shorttime == "MART" || shorttime == "CART" || shorttime == "ALPHAS" || shorttime == "VOYAGER" || shorttime == "VOYAGER2" || shorttime == "VOYAGER_2" || shorttime == "VOYAGERII" || shorttime == "VOYAGER_II" || shorttime == ""){
			printf("The name has already been chosen.\n");
		}
		else break;
		SKIP_ATT:;
		printf("Your name:");
		hideCursor(true);
		getline(cin,player.name);
		hideCursor(false);
		shorttime = code(player.name);
	}
	clearScreen();
	exprinp("The Legend ",3000);
	stline("of " + player.name,1000);
	printf("\nPress [c] to start\n");
	int intge;
	do{
		intge = GetDirection();
	}while(intge != 0);
	/*linepreep("Hello," + player.name + ",Let me introduce myself first.",4500);
	linepreep("My name is Mettacrit,the aside of the game.You can call me \"MTC\".",5000);
	linepreep("Before the adventure,let me tell you something first," + player.name + ".",6000);
	linepreep("You are a citizen of a big empire,\"The First Empire of Rolling Sky\",\"The RS\".",6500);
	linepreep("There is a special army in the empire,\"Flames\".",4000);
	linepreep("It's target is to keep the \"Flames\" of The RS when it's in danger......",6000);
	linepreep("......And try to rebuild the country.",3000);
	linepreep("After two years making great efforts,you get the qualification to The Flames.",6250);
	linepreep("Next,you'll have to face a lot of challenges,and try to become a soldier of this special army.",7500);
	linepreep("Now,goto the recruitment place immediately,and start the assessment!",5500);
*/
	char_ac(lvxingzhe);
	Sword.sumhave++; 
	wea_ac(Sword,lvxingzhe.name);
	mainmenu(); 
	return 0;
}

void mainmenu(){
	funcvoid pre = []{
		printf("Welcome,%s!       Lv.%d     Exp:%d/%d",player.name.c_str(),player.lv,player.exp,lvneed[player.lv + 1]);
	};
	menu pmenu;
	pmenu.pre = pre;
	pmenu.add("Challenges",truefunc,"",fights);
	pmenu.add("Shop",[]{return player.lv >= 5;},"You must get Level 5!",shop);
	pmenu.add("Upgrade",truefunc,"",upgrade);
	pmenu.add("Events",truefunc,"",activity);
	pmenu.add("Others",truefunc,"",others);
	showmenu(pmenu);
	/*int intge,now = 0;
	while(true){
		clearScreen();
		
		printf("Challenges");
		if(now == 0)printf("     ��");
		printf("\nShop");
		if(now == 1)printf("     ��");
		printf("\nUpgrade");
		if(now == 2)printf("     ��");
		printf("\nEvents");
		if(now == 3)printf("     ��");
		printf("\nOthers");
		if(now == 4)printf("     ��");
		printf("\n\nPress [c] to exit the game\n");
		NOFRE:intge = GetDirection();
		if(intge == 0){
			stline("\nGoodbye," + player.name + ".",3000);
			return ;
		}
		else if(intge == 2 && now != 0)now--;
		else if(intge == 4 && now != 4)now++;
		else if(intge == 6){
			if(now == 0)fights();
			else if(now == 1){
				if(player.lv < 5)linepreep("\nYou must get Level 5!",3000);
				else shop();
			}
			else if(now == 2)upgrade();
			else if(now == 3)activity();
			else if(now == 4)others();
		}
		else goto NOFRE;
	} */
}

