#pragma once

struct shopthing;
struct team;

extern team playerteam;

bool buy_prog(const shopthing &whatpro);
void weaponshop();
void manageteam();
bool manageteam_beforegame();
void charactermenu();
void weaponmenu();
