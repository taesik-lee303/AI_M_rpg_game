#ifndef PLAYER_H
#define PLAYER_H
#include "item.h"

typedef struct {
	char name[100];
	int hp;
	int max_hp;
	int atk;
	char element;
	int def;
	item inventory[5];
	int item_count;
	int level;
	int exp;
	int req_exp;
	int job;

}player;



void initPlayer(player *p);
void inputPlayerName(player *p);
void inputPlayerElement(player *p);
void showInventory(player* p);
void equipItem(player* p);
void unequipItem(player* p);
void addExp(player* p, int exp_gain);
void checkJobChange(player* p);

#endif
