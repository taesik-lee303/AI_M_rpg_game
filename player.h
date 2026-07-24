#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
	char name[20];
	int hp;
	int max_hp;
	int atk;


}player;

void initPlayer(player *p);
void inputPlayerName(player *p);

#endif