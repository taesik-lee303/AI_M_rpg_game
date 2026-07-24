#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
	char name[20];
	int hp;
	int max_hp;
	int atk;
	char element;

}player;

void initPlayer(player *p);
void inputPlayerName(player *p);
void inputPlayerElement(player *p);

#endif