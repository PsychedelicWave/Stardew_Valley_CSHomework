#include"Animeach.h"
#include"setups.h"

#include<cstdio>
#include<iostream>
#include<windows.h>

using namespace std;

void char_ac(character who){
	int intge;
	clearScreen();
	linepreep("Character Achieved!",1500);
	frameprintf("%s",who.name.c_str());
	frameprintf("   ");
	for(int i = 1;i <= who.star;i++){
		frameprintf("\u2605");
	}
	drawframe();
	Sleep(1000);
	frameprintf("\n\nPress [c] to return\n");
	drawframe();
	do{
		intge = GetDirection();	
	}while(intge != 0);
}

void wea_ac(weapon whatwea,string ownerj){
	int intge;
	clearScreen();
	linepreep("Weapon Get!",1500);
	switch(whatwea.kind){
		case 0:frameprintf("Gun:");break;
		case 1:frameprintf("Spear:");break;
		case 2:frameprintf("Wand:");break;
		case 3:frameprintf("Sword:");break;
		case 4:frameprintf("Shield:");break;
	}
	frameprintf("%s",whatwea.name.c_str());
	frameprintf("   ");
	for(int i = 1;i <= whatwea.star;i++){
		frameprintf("\u2605");
	}
	drawframe();
	Sleep(1000);
	if(ownerj != ""){
		frameprintf("\nNow has been equipped by ");
		frameprintf("%s",ownerj.c_str());
	}
	frameprintf("\n\nPress [c] to return\n");
	drawframe();
	do{
		intge = GetDirection();	
	}while(intge != 0);
}

