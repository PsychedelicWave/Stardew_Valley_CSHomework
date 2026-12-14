#pragma once

#include<string>

struct character;
struct weapon;
struct settle;

void char_ac(character who);
void wea_ac(weapon whatwea,std::string ownerj);
void reward_ac(const settle &reward);
