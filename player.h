#ifndef PLAYER_H
#define PLAYER_H
#include "item.h"

typedef struct {
	char name[20];
	int hp;
	int max_hp;
	int atk;
	char element;
	int def;
	item inventory[5];
	int item_count;

}player;



void initPlayer(player *p);
void inputPlayerName(player *p);
void inputPlayerElement(player *p);
void showInventory(player* p);
void equipitem(player* p);
void unequipitem(player* p);

#endif