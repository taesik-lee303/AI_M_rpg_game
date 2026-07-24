#include <stdio.h>
#include <string.h>
#include "battle.h"
#include <stdlib.h>
#include <time.h>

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

double getElementCoefficient(char atk_elem, char def_elem) {
	if ((atk_elem == 'W' && def_elem == 'F') ||
		(atk_elem == 'F' && def_elem == 'A') ||
		(atk_elem == 'A' && def_elem == 'W')) {
		return 1.5; // 우세 상성
	}
	else if ((atk_elem == 'F' && def_elem == 'W') ||
		(atk_elem == 'A' && def_elem == 'F') ||
		(atk_elem == 'W' && def_elem == 'A')) {
		return 0.8; // 열세 상성
	}
	return 1.0; // 무상성
}

void startBattle(player* p, monster* m) {
	printf("\n [%s(%c)]과(와) 몬스터[%s(%c)]의 전투가 시작됐다!!\n",
		(*p).name, (*p).element, (*m).name, (*m).element);
	int turn = 1;
	while (1) {
		int weapon_atk = 0;
		for (int i = 0; i < (*p).item_count; i++) {
			if ((*p).inventory[i].is_equipped == 1 && (*p).inventory[i].type == 1) {
				weapon_atk = (*p).inventory[i].value;
				break;
			}
		}

		double coeff = getElementCoefficient((*p).element, (*m).element);
		int final_player_atk = (int)(((*p).atk + weapon_atk) * coeff);

		
		(*m).hp -= final_player_atk;
		printf("[%s]의 공격! [%s]에게 %d의 데미지를 입혔습니다. (상성 계수: %.1f배, 몬스터 HP: %d)\n",
			(*p).name, (*m).name, final_player_atk, coeff, (*m).hp > 0 ? (*m).hp : 0);

		if ((*m).hp <= 0) {
			printf("\n 축하합니다! 전투에서 승리하였습니다!\n");
			break;
		
			int armor_def = 0;
			
			for (int i = 0; i < (*p).item_count; i++) {
				if ((*p).inventory[i].is_equipped == 1 && (*p).inventory[i].type == 2) {
					armor_def = (*p).inventory[i].value;
					break; 
				}
			}

			
			int final_player_def = (*p).def + armor_def;

			
			double m_coeff = getElementCoefficient((*m).element, (*p).element);
			int final_monster_atk = (int)((*m).atk * m_coeff);

			
			int final_damage = final_monster_atk - final_player_def;
			if (final_damage < 1) final_damage = 1; 

			(*p).hp -= final_damage;
			printf("[%s]의 반격! [%s]에게 %d의 데미지를 입혔습니다. (내 방어력: %d, 남은 HP: %d)\n",
				(*m).name, (*p).name, final_damage, final_player_def, (*p).hp > 0 ? (*p).hp : 0);

			if ((*p).hp <= 0) {
				printf("\n 패배했습니다... 체력이 소진되어 게임에서 패배했습니다.\n");
				break;
			}
		}
	}
}

void tryDropItem(player* p) {
	srand((unsigned int)time(NULL));
	int drop = rand() % 2;
	printf("%d", drop);
}
