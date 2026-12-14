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
	frameprintf("%s:%s",weaponkindname(whatwea.kind),whatwea.name.c_str());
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

static void upgradeExp(){
	const int previousLevel = player.lv;
	while(player.lv < maxPlayerLevel && player.exp >= lvneed[player.lv + 1]){
		player.exp -= lvneed[player.lv + 1];
		player.lv++;
	}
	player.maxstamina = 28 + player.lv * 2;
	if(player.lv == maxPlayerLevel)player.exp = 0;
	if(player.lv != previousLevel)frameprintf("Your Lv increases!    %d  \u2192  %d\n",previousLevel,player.lv);
}

void reward_ac(const settle &reward){
	const bool extra = reward.extraif && reward.extraif();
	const int exp = extra ? reward.expextra : reward.exp;
	const int gold = extra ? reward.goldextra : reward.goldex;
	player.exp += exp;
	player.gold += gold;

	string payout;
	if(exp != 0)payout = to_string(exp)+" Exp";
	if(gold != 0){
		if(!payout.empty())payout += ", ";
		payout += to_string(gold)+" gold";
	}
	if(!payout.empty())linepreep("You earn "+payout+".",2500);

	if(extra && reward.extrado)reward.extrado();
	if(reward.onwin)reward.onwin();
	upgradeExp();
	waitforreturn();
}

