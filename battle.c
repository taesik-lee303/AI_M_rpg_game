#include <stdio.h>
#include <string.h>
#include "battle.h"

int calculateDamage(char atk_elem, char def_elem, int base_atk) {
	if ((atk_elem == 'W' && def_elem == 'F') ||  // 물이 불을 공격
		(atk_elem == 'F' && def_elem == 'A') ||  // 불이 바람을 공격
		(atk_elem == 'A' && def_elem == 'W')) {  // 바람이 물을 공격
		return (int)(base_atk * 1.5); 
	}

	// 2. 공격 대상이 공격자보다 우등 상성일 때 (공격력의 0.8배) [1]
	else if ((atk_elem == 'F' && def_elem == 'W') ||  // 불이 물을 공격 
		(atk_elem == 'A' && def_elem == 'F') ||  // 바람이 불을 공격
		(atk_elem == 'W' && def_elem == 'A')) {  // 물이 바람을 공격
		return (int)(base_atk * 0.8); 
	}
	return base_atk;
}


void startBattle(player* p, monster* m) {
	printf("\n [%s(%c)]과(와) 몬스터[%s(%c)]의 전투가 시작됐다!!\n",
		(*p).name, (*p).element, (*m).name, (*m).element);
	int turn = 1;
	while (1) {
		int p_dmg = calculateDamage((*p).element, (*m).element, (*p).atk);
		(*m).hp -= p_dmg;

		printf("[%s]의 공격! [%s]에게 %d의 데미지를 입혔습니다. (남은 체력, 몬스터, [%s]의 %d)\n", (*p).name, (*m).name, p_dmg, (*m).name, (*m).hp>0?(*m).hp:0);
		if ((*m).hp <= 0) {
			printf("전투에서 승리하였습니다!");
			break;
		}
		
		int m_dmg = calculateDamage((*m).element, (*p).element, (*m).atk);
		(*p).hp -= m_dmg;

		printf("[%s]의 공격! [%s]에게 %d의 데미지를 입혔습니다. (남은 체력, 플레이어, [%s]의 %d)\n", (*m).name, (*p).name, m_dmg, (*p).name, (*p).hp > 0 ? (*p).hp : 0);
		if ((*p).hp <= 0) {
			printf("전투에서 패배하였습니다!!!");
			break;
		}
	}
}
