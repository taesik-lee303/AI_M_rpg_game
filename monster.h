#ifndef MONSTER_H
#define MONSTER_H
#include "item.h"
#include <string.h>

typedef struct {
	char name[100];
	char element;
	int level;
	int hp;
	int atk;
	


}monster;

void initMonster(monster* m);

int getMonsterDrop(monster* m, item* dropped_item);

#endif
