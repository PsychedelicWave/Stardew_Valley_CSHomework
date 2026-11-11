void _0_1(){
	char_bat chosens[5] = {charcpy(lvxingzhe),Nullchar,Nullchar,Nullchar,Nullchar};
	char_bat ene[5] = {Aoli[0],Nullchar,Nullchar,Nullchar,Nullchar};
	if(fight(1,1,chosens,ene,"0.1")){
		printf("You Win!\nYou earn ");
		if(progress[1] <= 1){
			player.exp += 20;
			player.gold += 10;
			printf("20 Exp,");
			linepreep("10 gold.",2500);
			progress[1]++;
		}
		else{
			player.exp += 10;
			player.gold += 5;
			printf("10 Exp,");
			linepreep("5 gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

void _0_2(){
	char_bat chosens[5] = {charcpy(lvxingzhe),Nullchar,Nullchar,Nullchar,Nullchar};
	char_bat ene[5] = {WTF[0],Nullchar,Nullchar,Nullchar,Nullchar};
	if(fight(1,1,chosens,ene,"0.2")){
		printf("You Win!\nYou earn ");
		if(progress[1] <= 2){
			player.exp += 20;
			player.gold += 10;
			printf("20 Exp,");
			linepreep("10 gold.",2500);
			progress[1]++;
		}
		else{
			player.exp += 10;
			player.gold += 5;
			printf("10 Exp,");
			linepreep("5 gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

void _0_3(){
	char_bat chosens[5] = {charcpy(lvxingzhe),Nullchar,Nullchar,Nullchar,Nullchar};
	char_bat ene[5] = {Aoli[0],WTF[0],Nullchar,Nullchar,Nullchar};
	if(fight(1,2,chosens,ene,"0.3")){
		printf("You Win!\nYou earn ");
		if(progress[1] <= 3){
			player.exp += 25;
			player.gold += 15;
			printf("25 Exp,");
			linepreep("15 gold.",2500);
			progress[1]++;
		}
		else{
			player.exp += 10;
			player.gold += 5;
			printf("10 Exp,");
			linepreep("5 gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

void _0_4(){
	char_bat chosens[5] = {charcpy(lvxingzhe),charcpy(Cesium),Nullchar,Nullchar,Nullchar};
	char_bat ene[5] = {HCLO4,Aoli[0],WTF[0],Greed[0],Violent[0]};
	if(fight(2,5,chosens,ene,"0.4")){
		printf("You Win!\nYou earn ");
		if(progress[1] <= 4){
			player.exp += 25;
			player.gold += 15;
			printf("25 Exp,");
			linepreep("15 gold.",2500);
			progress[1]++;
		}
		else{
			player.exp += 10;
			player.gold += 5;
			printf("10 Exp,");
			linepreep("5 gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

void _0_5(){
	char_bat chosens[5] = {charcpy(lvxingzhe),charcpy(Cesium),Nullchar,Nullchar,Nullchar};
	char_bat pizza1 = Pizza,pizza2 = Pizza;pizza1.name = "Pizza Hut1",pizza2.name = "Pizza Hut2";
	char_bat ene[5] = {Pizza,Pizza,Nullchar,Nullchar,Nullchar};
	if(fight(2,2,chosens,ene,"0.5")){
		printf("You Win!\nYou earn ");
		if(progress[1] <= 5){
			player.exp += 155;
			player.gold += 25;
			printf("155 Exp,");
			linepreep("25 gold.",2500);
			progress[1]++;
		}
		else{
			player.exp += 25;
			player.gold += 15;
			printf("20 Exp,");
			linepreep("15 gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

void Coupon1(){
	char_bat chosens[5] = {charcpy(lvxingzhe),Nullchar,Nullchar,Nullchar,Nullchar};
	char_bat ene[5] = {Greed[0],Nullchar,Nullchar,Nullchar,Nullchar};
	if(fight(1,1,chosens,ene,"Coupons\\Gold Getting 1")){
		printf("You Win!\nYou earn ");
		if(cougoldg <= 1){
			player.exp += 10;
			player.gold += 100;
			player.coupon += 20; 
			printf("10 Exp,");
			printf("100 gold,");
			linepreep("20 coupons.",2500);
			cougoldg++;
		}
		else{
			player.exp += 5;
			player.gold += 100;
			player.coupon += 20; 
			printf("5 Exp,");
			printf("100 gold,");
			linepreep("20 coupons.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

void Exp1(){
	char_bat chosens[5] = {charcpy(lvxingzhe),Nullchar,Nullchar,Nullchar,Nullchar};
	char_bat ene[5] = {Violent[0],Nullchar,Nullchar,Nullchar,Nullchar};
	if(fight(1,1,chosens,ene,"Exp Getting 1")){
		printf("You Win!\nYou earn ");
		if(cougoldg <= 1){
			player.exp += 100;
			player.gold += 10;
			player.diamond++;
			printf("100 Exp,");
			printf("10 gold,");
			linepreep("1 diamond.",2500);
			expg++;
		}
		else{
			player.exp += 50;
			player.gold += 5;
			printf("50 Exp,");
			linepreep("5 gold.",2500);
		}
		int forlv = player.lv;
		while(player.lv <= 100 && player.exp >= lvneed[player.lv + 1]){
			player.exp -= lvneed[player.lv + 1];
			player.lv++;
		}
		if(forlv != player.lv)printf("Your Lv increases!    %d  ¡ú  %d\n",forlv,player.lv);
	}
	else{
		linepreep("You Lose......",3000);
	}
	printf("\nPress [c] to return.\n");
	int rrr = 1;
	while(rrr){
		rrr = GetDirection();
	}
	return ;
}

