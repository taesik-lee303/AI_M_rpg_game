#include "monster.h"
#include <string.h>

void initMonster(monster* m) {
	strcpy((*m).name, "슬라임");
	(*m).hp = 60;
	(*m).atk= 10;
	(*m).element = 'W';
	strcpy((*m).name, "고블린");
	m->hp = 100;
	m->atk = 20;
	m->element = 'A';
	strcpy((*m).name, "샐러멘더");
	m->hp = 200;
	m->atk = 50;
	m->element = 'F';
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
	else if (strcmp(m->name, "고블린") == 0) {
		if (choice == 0) { // 무기 드롭
			int weapon = rand() % 100;
			if (weapon < 60) {
				strcpy(dropped_item->name, "고블린의 척추");
				dropped_item->type = 1;
				dropped_item->value = 7;
			}
			else if (weapon < 95) {
				strcpy(dropped_item->name, "헌 활");
				dropped_item->type = 1;
				dropped_item->value = 10;
			}
			else {
				strcpy(dropped_item->name, "고블린왕의 대검");
				dropped_item->type = 1;
				dropped_item->value = 30;
			}
		}
		else { // 방어구 드롭
			int armor = rand() % 100;
			if (armor < 60) {
				strcpy(dropped_item->name, "낡은 가죽 점퍼");
				dropped_item->type = 0;
				dropped_item->value = 10;
			}
			else if (armor < 95) {
				strcpy(dropped_item->name, "녹슨 쇠 투구");
				dropped_item->type = 0;
				dropped_item->value = 20;
			}
			else {
				strcpy(dropped_item->name, "고블린왕의 왕관");
				dropped_item->type = 0;
				dropped_item->value = 20;
			}
		}
		dropped_item->is_equipped = 0;
		return 1; // 아이템 생성 성공 시 1 반환
	}

	else if (strcmp(m->name, "샐러멘더") == 0) {
		if (choice == 0) { // 무기 드롭
			int weapon = rand() % 100;
			if (weapon < 60) {
				strcpy(dropped_item->name, "불타는 정수");
				dropped_item->type = 1;
				dropped_item->value = 15;
			}
			else if (weapon < 95) {
				strcpy(dropped_item->name, "불꽃 지팡이");
				dropped_item->type = 1;
				dropped_item->value = 30;
			}
			else {
				strcpy(dropped_item->name, "드래곤의 보주");
				dropped_item->type = 1;
				dropped_item->value = 60;
			}
		}
		else { // 방어구 드롭
			int armor = rand() % 100;
			if (armor < 60) {
				strcpy(dropped_item->name, "질긴 가죽");
				dropped_item->type = 0;
				dropped_item->value = 15;
			}
			else if (armor < 95) {
				strcpy(dropped_item->name, "불타는 장갑");
				dropped_item->type = 0;
				dropped_item->value = 25;
			}
			else {
				strcpy(dropped_item->name, "사라져버린 용의 비늘");
				dropped_item->type = 0;
				dropped_item->value = 1000;
			}
		}
		dropped_item->is_equipped = 0;
		return 1; // 아이템 생성 성공 시 1 반환
	}

	
	return 0;
}