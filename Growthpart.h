#pragma once

struct shopthing;
struct skill;
struct team;
enum EnemyId : int;

extern team playerteam;

bool buy_prog(const shopthing &whatpro);
void charactershop();
void weaponshop();
void materialshop();
void sellshop();
void manageteam();
bool manageteam_beforegame();
void charactermenu();
void weaponmenu();
void enemyinfo(EnemyId id);
void enemymenu();
void printSkillHeader(const skill &sk);
void categorymenu();
void taskmenu();
