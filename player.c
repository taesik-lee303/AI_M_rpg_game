#include <stdio.h>
#include "player.h"


void initPlayer(player* p) {
	(*p).max_hp = 100;
	(*p).hp = 100;
	(*p).atk = 15;

}

void inputPlayerName(player* p) {
	printf("플레이어의 이름을 입력하세요.\n");
	printf("> ");
	scanf("%s", (*p).name);
}
