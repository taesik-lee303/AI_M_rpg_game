#include <stdio.h>
#include "player.h"


void initPlayer(player* p) {
	(*p).max_hp = 100;
	(*p).hp = 100;
	(*p).atk = 15;

}



void inputPlayerName(player* p) {
	int a;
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
            printf("성공! [%s]님의 속성이 '물(Water)'로 결정되었습니다.\n", (*p).element);
            break; 
        }
        else if (choice == 2) {
            (*p).element = 'F'; // 불 (Fire)
            printf("성공! [%s]님의 속성이 '불(Fire)'로 결정되었습니다.\n", (*p).element);
            break;
        }
        else if (choice == 3) {
            (*p).element = 'A'; //바람(Air)
            printf("성공! [%s]님의 속성이 '바람(Air)'로 결정되었습니다.\n", (*p).element);
            break;
        }
        else {
            
            printf("[오류] 잘못된 선택입니다. 1, 2, 3 중에 하나만 입력해 주세요.\n");
        }
    }
}
