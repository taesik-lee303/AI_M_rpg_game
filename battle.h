#ifndef BATTLE_H
#define BATTLE_H

#include "player.h"
#include "monster.h"

void startBattle(player* p, monster* m);
int calculateDamage(char atk_elem, char def_elem, int base_atk);
void tryDropItem(player* p, monster* m);
double getElementCoefficient(char atk_elem, char def_elem);

#endif