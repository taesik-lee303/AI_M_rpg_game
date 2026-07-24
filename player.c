#include <stdio.h>
#include "player.h"


void initPlayer(player* p) {
	(*p).max_hp = 100;
	(*p).hp = 100;
	(*p).atk = 15;
    (*p).def = 5;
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
            printf("[정보] 기존에 장착 중이던 [%s]을 해제했습니다.\n", (*p).inventory);

        }
    }
    (*selected).is_equipped = 1;
    printf("\n [%s]을 장착했습니다!\n", (selected)->name);
}

void unequipment(player* p) {
    printf("\n 현재 장착 중인 장비 목록\n");
    printf("-----------------------------\n");

    int equipped_count = 0;
    int equipped_indices[2];

    for (int i = 0; i < (*p).item_count; i++) {
        if (p->inventory[i].is_equipped == 1) {
            char* type_str = (p->inventory->type == 1) ? "무기" : "방어구";
            char* stat_str = (p->inventory->type == 1) ? "공격력" : "방어력";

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

