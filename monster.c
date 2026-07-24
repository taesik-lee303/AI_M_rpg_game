#include "monster.h"
#include <string.h>

void initMonster(monster* m) {
	strcpy((*m).name, "슬라임");
	(*m).hp = 60;
	(*m).atk= 10;
	(*m).element = 'W';
	
}

int getMonsterDrop(monster* m, item* dropped_item) {
	// 1. 50% 확률로 드롭 여부 결정 (0이면 꽝, 1이면 드롭 성공)
	int drop_chance = rand() % 2;
	if (drop_chance == 0) return 0;

	int choice = rand() % 2;

	// 2. 괄호 위치 수정! (strcmp 함수의 인자를 먼저 닫아줌)
	if (strcmp(m->name, "슬라임") == 0) {
		if (choice == 0) { // 무기 드롭
			int weapon = rand() % 100;
			if (weapon < 60) {
				strcpy(dropped_item->name, "슬라임 끈쩌억 칼");
				dropped_item->type = 1;
				dropped_item->value = 5;
			}
			else if (weapon < 95) {
				strcpy(dropped_item->name, "끈적거리는 스태프");
				dropped_item->type = 1;
				dropped_item->value = 7;
			}
			else {
				strcpy(dropped_item->name, "스을라임왕의 한");
				dropped_item->type = 1;
				dropped_item->value = 0;
			}
		}
		else { // 방어구 드롭
			int armor = rand() % 100;
			if (armor < 60) {
				strcpy(dropped_item->name, "슬라임 끈쩌억 신발");
				dropped_item->type = 0;
				dropped_item->value = 5;
			}
			else if (armor < 95) {
				strcpy(dropped_item->name, "끈적거리는 셔츠");
				dropped_item->type = 0;
				dropped_item->value = 7;
			}
			else {
				strcpy(dropped_item->name, "스을라임왕의 갑옷");
				dropped_item->type = 0;
				dropped_item->value = 30;
			}
		}


		dropped_item->is_equipped = 0;
		return 1; // 아이템 생성 성공 시 1 반환
	
	}

	
	return 0;
}
