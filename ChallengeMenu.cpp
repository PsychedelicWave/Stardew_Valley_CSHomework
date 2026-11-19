#include "ChallengeMenu.h"
#include "Challenges.h"
#include "things.h"

#include <cstdio>
#include <string>

using namespace std;

void Chap1(){
	menu pmenu;
	pmenu.pre = [&]{
		printf("Prologue - %s",ChapName[0].c_str());
		pmenu.opts.clear();
		for(int i = 0;i < progress[1];i++){
			pmenu.add("0." + to_string(i + 1),[i]{
				if(i == 0)_0_1();
				if(i == 1)_0_2();
				if(i == 2)_0_3();
				if(i == 3)_0_4();
				if(i == 4)_0_5();
				if(i == 5)linepreep("\nComing Soon......",1700);
			});
		}
	};
	showmenu(pmenu);
}

void Chap2(){
}

void Shift(){
	menu pmenu;
	pmenu.pre = []{printf("Main Story");};
	for(int i = 0;i < progress[0];i++){
		string title = i == 0 ? "Prologue - " : "Chapter " + to_string(i) + ":";
		pmenu.add(title + ChapName[i],[i]{
			if(i == 0)Chap1();
			if(i == 1)Chap2();
		});
	}
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	showmenu(pmenu);
}

void Skadi(){
	menu pmenu;
	pmenu.pre = [&]{
		printf("Gold Getting");
		pmenu.opts.clear();
		for(int i = 0;i < cougoldg;i++){
			pmenu.add("Gold Getting " + to_string(i + 1),[i]{
				if(i == 0)Gold1();
				if(i == 1)linepreep("\nComing Soon......",3000);
			});
		}
	};
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	showmenu(pmenu);
}

void Sans(){
	menu pmenu;
	pmenu.pre = [&]{
		printf("Exp Getting");
		pmenu.opts.clear();
		for(int i = 0;i < expg;i++){
			pmenu.add("Exp Getting " + to_string(i + 1),[i]{
				if(i == 0)Exp1();
				if(i == 1)linepreep("\nComing Soon......",3000);
			});
		}
	};
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	showmenu(pmenu);
}

