#include <stdio.h>
#include <string.h>
#include "battle.h"

void startBattle(player* p, monster* m) {
	printf("\n [%s]과(와) 몬스터[%s]의 전투가 시작됐다!!\n", (*p).name, (*m).name);
	int turn = 1;
	while (1) {
		(*m).hp -= (*p).atk;
		printf("[%s]의 공격! [%s]에게 %d의 데미지를 입혔습니다. (남은 체력, 몬스터, [%s]의 %d)\n", (*p).name, (*m).name, (*p).atk, (*m).name, (*m).hp>0?(*m).hp:0);
		if ((*m).hp <= 0) {
			printf("전투에서 승리하였습니다!");
			break;
		}
		
		(*p).hp -= (*m).atk;
		printf("[%s]의 공격! [%s]에게 %d의 데미지를 입혔습니다. (남은 체력, 플레이어, [%s]의 %d)\n", (*m).name, (*p).name, (*m).atk, (*p).name, (*p).hp > 0 ? (*p).hp : 0);
		if ((*p).hp <= 0) {
			printf("전투에서 패배하였습니다!!!");
			break;
		}
	}
}
