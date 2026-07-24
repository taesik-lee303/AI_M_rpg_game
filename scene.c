#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "scene.h"
#include "player.h" 
#include "battle.h"
#include "save.h"

void enterDungeon(player* p) {
	while (1) {
		
		printf("\n==================================================\n");
		printf(" 어스름한 어둠이 깔린 던전입니다...\n");
		printf("--------------------------------------------------\n");
		

		
			// [탐험] 임시 몬스터를 하나 생성하여 전투를 치릅니다.
			monster m;
			initMonster(&m); // 몬스터 스폰!

			// 전투 개시! (플레이어 원본과 몬스터 원본의 주소를 전달)
			startBattle(p, &m);

			// ★ 중요: 사망 처리
			if ((*p).hp <= 0) {
				printf("\n 용사님이 쓰러졌습니다! 체력을 회복한 상태로 마을로 강송됩니다...\n");
				(*p).hp = (*p).max_hp; // 체력 완전 회복
				return; // 던전 함수를 강제 즉시 종료(return)하여 마을 루프로 튕겨 보냅니다!
			}
			break;
		
		
	}
}


void enterTown(player* p) {
	while (1) {
		int button;
		char* job_name = "초보자";
		if ((*p).job == 1) job_name = "전사";
		else if ((*p).job == 2) job_name = "마법사";
		else if ((*p).job == 3) job_name = "도적";
		printf("\n==================================================\n");
		printf("마을에 오신걸 환영합니다. 용사님!(%s, Lv.%d) 마을에서는 아래와 같은 활동들이 가능해요!\n1.인벤토리 확인하기\n2.던전입장하기\n3.잠시 쉬었다 가기(저장)\n4.잠들기(종료)", job_name, (*p).level);
		printf("\n==================================================\n");
		printf("> ");
		scanf("%d", &button);
		if (button == 1) {
			// [1번] 인벤토리 열기 및 장착 메뉴로 진입
			while (1) {
				int inv_button;
				printf("\n[인벤토리 메뉴]\n1. 가방 보기\n2. 무기/방어구 장착하기\n3. 장비 해제하기\n4. 뒤로가기\n> ");
				scanf("%d", &inv_button);

				if (inv_button == 1) {
					showInventory(p);
				}
				else if (inv_button == 2) {
					equipItem(p);
				}
				else if (inv_button == 3) {
					unequipItem(p);
				}
				else {
					break;
				}
			}
		}
		else if (button == 2) {
			enterDungeon(p);
		}//던전
		else if (button == 3) {
			saveGame(p);
			printf("\n 진행 상황을 안전하게 저장했습니다. (save.txt)\n");
		}//save
		else if (button == 4) {
			printf("\n용사 [%s]님이 깊은 잠에 빠져듭니다... 게임을 종료합니다.\n", (*p).name);
			break;
		}
		else {
			printf("\n주민 A: 그런 행동은 마을에서 삼가해주게!\n");
		}
	}
	
}