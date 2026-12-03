#include "Challenges.h"
#include "things.h"
void _0_1(){
	char_bat ene[5] = {Aoli[0]};
	Fight{}.fight(1,ene,"0.1",
	              settle(5,10,10,20,[]{return progress[1] <= 1;},[]{progress[1]++;}));
}

void _0_2(){
	char_bat ene[5] = {WTF[0]};
	Fight{}.fight(1,ene,"0.2",
	              settle(5,10,10,20,[]{return progress[1] <= 2;},[]{progress[1]++;}));
}

void _0_3(){
	char_bat ene[5] = {Aoli[0],WTF[0]};
	Fight{}.fight(2,ene,"0.3",
	              settle(5,10,15,25,[]{return progress[1] <= 3;},[]{progress[1]++;}));
}

void _0_4(){
	char_bat ene[5] = {HCLO4,Aoli[0],WTF[0],Greed[0],Violent[0]};
	Fight{}.fight(5,ene,"0.4",
	              settle(5,10,15,25,[]{return progress[1] <= 4;},[]{progress[1]++;}));
}

void _0_5(){
	char_bat pizza1 = Pizza,pizza2 = Pizza;pizza1.name = "Pizza Hut1",pizza2.name = "Pizza Hut2";
	char_bat ene[5] = {Pizza,Pizza};
	Fight{}.fight(2,ene,"0.5",
	              settle(15,25,25,155,[]{return progress[1] <= 5;},[]{progress[1]++;}));
}

void Gold1(){
	char_bat ene[5] = {Greed[0]};
	Fight{}.fight(1,ene,"Gold Getting 1",
	              settle(100,5,100,10,[]{return cougoldg <= 1;},[]{cougoldg++;}));
}

void Exp1(){
	char_bat ene[5] = {Violent[0]};
	Fight{}.fight(1,ene,"Exp Getting 1",
	              settle(5,50,10,100,[]{return expg <= 1;},[]{expg++;}));
}
