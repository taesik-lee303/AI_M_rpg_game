#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "player.h"
#include "scene.h"  
#include "item.h"
#include "save.h"

int main() {
    
    srand((unsigned int)time(NULL));

    player player;
    int start_menu;
    printf("1. 새로 시작하기\n");
    printf("2. 이어 하기 (저장 데이터 불러오기)\n");
    scanf("%d", &start_menu);
    if (start_menu == 2) {
        if (loadGame(&player)) {
            printf("반가운 얼굴이네요! 어서 빨리 몬스터를 물리쳐 주세요!");
            enterTown(&player);
            return 0;

        }
        else { printf("이 마을에는 처음인거 같아요. 환영합니다!");
        }
    }

   
    initPlayer(&player);
    inputPlayerName(&player);
    inputPlayerElement(&player);

    
    enterTown(&player);

    
    printf("\n 게임을 완전히 종료합니다. 방문해 주셔서 감사합니다!\n");
    return 0;
}