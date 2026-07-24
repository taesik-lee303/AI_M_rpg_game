#include "monster.h"
#include <string.h>
#include <stdlib.h>

void initMonster(monster* m) {
	int choice = rand() % 100;

	if (choice < 50) {
		strcpy(m->name, "슬라임");
		m->hp = 60;
		m->atk = 10;
		m->element = 'W';
	}
	else if (choice < 90) {
		strcpy(m->name, "고블린");
		m->hp = 100;
		m->atk = 20;
		m->element = 'A';
	}
	else {
		strcpy(m->name, "샐러멘더");
		m->hp = 200;
		m->atk = 50;
		m->element = 'F';
	}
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
				strcpy(dropped_item->name, "슬라임끈쩌억칼");
				dropped_item->type = 1;
				dropped_item->value = 5;
			}
			else if (weapon < 95) {
				strcpy(dropped_item->name, "끈적거리는스태프");
				dropped_item->type = 1;
				dropped_item->value = 7;
			}
			else {
				strcpy(dropped_item->name, "스을라임왕의한");
				dropped_item->type = 1;
				dropped_item->value = 0;
			}
		}
		else { // 방어구 드롭
			int armor = rand() % 100;
			if (armor < 60) {
				strcpy(dropped_item->name, "슬라임끈쩌억신발");
				dropped_item->type = 0;
				dropped_item->value = 5;
			}
			else if (armor < 95) {
				strcpy(dropped_item->name, "끈적거리는셔츠");
				dropped_item->type = 0;
				dropped_item->value = 7;
			}
			else {
				strcpy(dropped_item->name, "스을라임왕의갑옷");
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
				strcpy(dropped_item->name, "고블린의척추");
				dropped_item->type = 1;
				dropped_item->value = 7;
			}
			else if (weapon < 95) {
				strcpy(dropped_item->name, "헌활");
				dropped_item->type = 1;
				dropped_item->value = 10;
			}
			else {
				strcpy(dropped_item->name, "고블린왕의대검");
				dropped_item->type = 1;
				dropped_item->value = 30;
			}
		}
		else { // 방어구 드롭
			int armor = rand() % 100;
			if (armor < 60) {
				strcpy(dropped_item->name, "낡은가죽점퍼");
				dropped_item->type = 0;
				dropped_item->value = 10;
			}
			else if (armor < 95) {
				strcpy(dropped_item->name, "녹슨쇠투구");
				dropped_item->type = 0;
				dropped_item->value = 20;
			}
			else {
				strcpy(dropped_item->name, "고블린왕의왕관");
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
				strcpy(dropped_item->name, "불타는정수");
				dropped_item->type = 1;
				dropped_item->value = 15;
			}
			else if (weapon < 95) {
				strcpy(dropped_item->name, "불꽃지팡이");
				dropped_item->type = 1;
				dropped_item->value = 30;
			}
			else {
				strcpy(dropped_item->name, "드래곤의보주");
				dropped_item->type = 1;
				dropped_item->value = 60;
			}
		}
		else { // 방어구 드롭
			int armor = rand() % 100;
			if (armor < 60) {
				strcpy(dropped_item->name, "질긴가죽");
				dropped_item->type = 0;
				dropped_item->value = 15;
			}
			else if (armor < 95) {
				strcpy(dropped_item->name, "불타는장갑");
				dropped_item->type = 0;
				dropped_item->value = 25;
			}
			else {
				strcpy(dropped_item->name, "사라져버린용의비늘");
				dropped_item->type = 0;
				dropped_item->value = 1000;
			}
		}
		dropped_item->is_equipped = 0;
		return 1; // 아이템 생성 성공 시 1 반환
	}

	
	return 0;
}
