#include "Animeach.h"
#include "setups.h"

#include <cstdio>
#include <iostream>
#include <windows.h>

using namespace std;

void char_ac(character who){
	int intge;
	clearScreen();
	linepreep("Character Achieved!",1500);
	cout << who.name;
	printf("   ");
	for(int i = 1;i <= who.star;i++){
		printf("\u2605");
	}
	Sleep(1000);
	printf("\n\nPress [c] to return\n");
	do{
		intge = GetDirection();	
	}while(intge != 0);
}

void wea_ac(weapon whatwea,string ownerj){
	int intge;
	clearScreen();
	linepreep("Weapon Get!",1500);
	switch(whatwea.kind){
		case 0:printf("Gun:");break;
		case 1:printf("Spear:");break;
		case 2:printf("Wand:");break;
		case 3:printf("Sword:");break;
		case 4:printf("Shield:");break;
	}
	cout << whatwea.name;
	printf("   ");
	for(int i = 1;i <= whatwea.star;i++){
		printf("\u2605");
	}
	Sleep(1000);
	if(ownerj != ""){
		printf("\nNow has been equipped by ");
		cout << ownerj;
	}
	printf("\n\nPress [c] to return\n");
	do{
		intge = GetDirection();	
	}while(intge != 0);
}

