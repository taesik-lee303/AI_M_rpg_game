#include <stdio.h>
#include <string.h>
#include "player.h"


void initPlayer(player* p) {
	(*p).max_hp = 100;
	(*p).hp = 100;
	(*p).atk = 10;
    (*p).def = 0;
    (*p).level = 1;
    (*p).exp = 0;
    (*p).req_exp = 10;
    (*p).job = 0;
    (*p).item_count = 0;
    for (int i = 0; i < 10; i++) {
        (*p).inventory[i].is_equipped = 0;
        strcpy((*p).inventory[i].name, "");
        (*p).inventory[i].type = 0;
        (*p).inventory[i].value = 0;
    }

}



void inputPlayerName(player* p) {
	
	printf("플레이어의 이름을 입력하세요.\n");
	printf("> ");
	scanf("%s", (*p).name);

	
}

void inputPlayerElement(player *p) {
    int choice; 

    while (1) {
        printf("\n원하는 속성을 선택하세요 (1. 물, 2. 불, 3. 바람)\n");
        
        printf("> ");
        scanf("%d", &choice); 
        
        if (choice == 1) {
            (*p).element = 'W'; // 물 (Water)
            printf("성공! [%s]님의 속성이 '물(Water)'로 결정되었습니다.\n", (*p).name);
            break; 
        }
        else if (choice == 2) {
            (*p).element = 'F'; // 불 (Fire)
            printf("성공! [%s]님의 속성이 '불(Fire)'로 결정되었습니다.\n", (*p).name);
            break;
        }
        else if (choice == 3) {
            (*p).element = 'A'; //바람(Air)
            printf("성공! [%s]님의 속성이 '바람(Air)'로 결정되었습니다.\n", (*p).name);
            break;
        }
        else {
            
            printf("[오류] 잘못된 선택입니다. 1, 2, 3 중에 하나만 입력해 주세요.\n");
        }
    }
}

void showInventory(player* p) {
    printf("\n [%s]님의 인벤토리 목록\n",(*p).name);
    printf("---------------------------------\n");
    int display_num = 1;
    for (int i = 0; i < (*p).item_count; i++) {
        if ((*p).inventory[i].is_equipped == 0) {
            char* type_str = ((*p).inventory[i].type == 1) ? "무기" : "방어구";
            char* stat_str = ((*p).inventory[i].type == 1) ? "공격력" : "방어구";
            printf("%d. %s(%s | %s +%d)\n", display_num, (*p).inventory[i].name, type_str, stat_str, (*p).inventory[i].value);

            display_num++;
        }
    }
    if (display_num == 1) {
        printf("------------------------\n");
    }
}
void equipItem(player* p) {
    if ((*p).item_count == 0) {
        printf("\n[알림] 인벤토리에 장착 가능한 아이템이 없습니다.\n");
        return;
    }
    showInventory(p);
    
    int choice;
    printf("장착할 아이템의 번호를 선택하세요.\n");
    printf("> ");
    scanf("%d", &choice);

    int display_num = 1;
    int target_index = -1;

    for (int i = 0; i < (*p).item_count; i++) {
        if ((*p).inventory[i].is_equipped == 0) {
            if (display_num == choice) {
                target_index = i;
                break;
            }
            display_num++;
        }
    }
    if (target_index == -1) {
        printf("[오류] 올바르지 않은 번호입니다.\n");
        return;
    }
    item* selected = &((*p).inventory[target_index]);

    for (int i = 0; i < (*p).item_count; i++) {
        if ((*p).inventory[i].is_equipped == 1 && (*p).inventory[i].type == (*selected).type) {
            (*p).inventory[i].is_equipped = 0;
            printf("[정보] 기존에 장착 중이던 [%s]을 해제했습니다.\n", (*p).inventory[i].name);

        }
    }
    (*selected).is_equipped = 1;
    printf("\n [%s]을 장착했습니다!\n", (selected)->name);
}

void unequipItem(player* p) {
    printf("\n 현재 장착 중인 장비 목록\n");
    printf("-----------------------------\n");

    int equipped_count = 0;
    int equipped_indices[2];

    for (int i = 0; i < (*p).item_count; i++) {
        if (p->inventory[i].is_equipped == 1) {
            char* type_str = (p->inventory[i].type == 1) ? "무기" : "방어구";
            char* stat_str = (p->inventory[i].type == 1) ? "공격력" : "방어력";

            printf("%d. [%s] %s (능력치: +%d)\n", equipped_count + 1, type_str, p->inventory[i].name, p->inventory[i].value);

            equipped_indices[equipped_count] = i;
            equipped_count++;

        }
    }
    if (equipped_count == 0) {
        printf("현재 장착중인 장비가 없습니다\n");
        printf("-------------------------------\n");
        return;
    }
    printf("-------------------------------\n");

    int choice;
    printf("해제할 장비의 번호를 선택하세요.\n");
    printf("> ");
    scanf("%d", &choice);

    if (choice < 1 || choice > equipped_count) {
        printf("[오류] 올바르지 않은 번호입니다.\n");
        return;
    }

    
    int target_index = equipped_indices[choice - 1];
    (*p).inventory[target_index].is_equipped = 0;

    printf("\n[%s]의 장착을 해제하여 인벤토리로 돌려보냈습니다.\n",
        (*p).inventory[target_index].name);
}

void addExp(player* p, int exp_gain) {
    (*p).exp += exp_gain;
    printf("\n 경험치를 %d 획득했습니다! (%d/%d)\n", exp_gain, (*p).exp, (*p).req_exp);
    while ((*p).exp >= (*p).req_exp) {
        (*p).exp -= (*p).req_exp;
        (*p).level++;
        (*p).req_exp = (int)((*p).req_exp * 1.5);
        (*p).max_hp += 5;
        (*p).hp = (*p).max_hp;
        (*p).atk += 1;
        (*p).def += 1;
        printf("\n 레벨 업! 레벨 %d가 되었습니다!\n", (*p).level);
        printf("[스탯 증가] 최대 체력 +5, 공격력 +1, 방어력 +1 (체력 완전 회복)\n");
        checkJobChange(p);
    }
}

void checkJobChange(player* p) {
    if ((*p).level >= 3 && (*p).job == 0) {
        int choice;
        while (1) {
            printf("\n======================================\n");
            printf("        전직 시스템 해금! \n");
            printf("======================================\n");
            printf("레벨 3에 도달하여 새로운 힘을 얻을 수 있습니다.\n");
            printf("원하는 직업을 선택해 주세요.\n");
            printf("1. 전사 (스킬: 강격)\n");
            printf("2. 마법사 (스킬: 파이어볼)\n");
            printf("3. 도적 (스킬: 발목베기)\n");
            printf("======================================\n");
            printf("> ");
            scanf("%d", &choice);
            if (choice == 1) {
                (*p).job = 1;
                printf("\n 축하합니다! [전사]로 전직하셨습니다! 스킬 '강격'을 획득했습니다.\n");
                break;
            }
            else if (choice == 2) {
                (*p).job = 2;
                printf("\n 축하합니다! [마법사]로 전직하셨습니다! 스킬 '파이어볼'을 획득했습니다.\n");
                break;
            }
            else if (choice == 3) {
                (*p).job = 3;
                printf("\n 축하합니다! [도적]로 전직하셨습니다! 스킬 '발목베기'를 획득했습니다.\n");
                break;
            }
            else {
                printf("[오류] 잘못된 선택입니다. 1, 2, 3 중에 입력해 주세요.\n");
            }
        }
    }
}
