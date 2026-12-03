#include"ChallengeMenu.h"
#include"Challenges.h"
#include"Growthpart.h"
#include"things.h"

#include<cstdio>
#include<string>

using namespace std;

void Chap1(){
	menu pmenu;
	pmenu.pre = [&]{
		frameprintf("Prologue - %s",ChapName[0].c_str());
		pmenu.opts.clear();
		for(int i = 0;i < progress[1] && i < 5;i++){
			pmenu.add("0." + to_string(i + 1),[i]{
				if(manageteam_beforegame()){
					if(i == 0)_0_1();
					if(i == 1)_0_2();
					if(i == 2)_0_3();
					if(i == 3)_0_4();
					if(i == 4)_0_5();
				}
			});
		}
	};
	pmenu.footer = "Coming Soon......\n\n" + pmenu.footer;
	showmenu(pmenu);
}

void Chap2(){
}

void Shift(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Main Story");};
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
	pmenu.pre = []{frameprintf("Gold Getting");};
	pmenu.add("Gold Getting 1",[]{if(manageteam_beforegame())Gold1();});
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	showmenu(pmenu);
}

void Sans(){
	menu pmenu;
	pmenu.pre = []{frameprintf("Exp Getting");};
	pmenu.add("Exp Getting 1",[]{if(manageteam_beforegame())Exp1();});
	pmenu.footer = "Coming Soon......\n\nPress [c] to return";
	showmenu(pmenu);
}

