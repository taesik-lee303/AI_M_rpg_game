#ifndef MONSTER_H
#define MONSTER_H

typedef struct {
	char name[20];
	char element;
	int level;
	int hp;
	int atk;
	


}monster;

void initMonster(monster* m);

#endif