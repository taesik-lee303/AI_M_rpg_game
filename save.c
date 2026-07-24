#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "save.h"

void saveGame(player* p) {
    FILE* fp = fopen("save.txt", "w");
    if (fp == NULL) {
        printf("\n[오류] 세이브 파일을 생성할 수 없습니다.\n");
        return;
    }
    fprintf(fp, "%s %d %d %d %d %c %d %d %d %d %d\n",
        (*p).name, (*p).hp, (*p).max_hp, (*p).atk, (*p).def, (*p).element, (*p).item_count,
        (*p).level, (*p).exp, (*p).req_exp, (*p).job);
    for (int i = 0; i < (*p).item_count; i++) {
        fprintf(fp, "%s %d %d %d\n",
            (*p).inventory[i].name,
            (*p).inventory[i].type,
            (*p).inventory[i].value,
            (*p).inventory[i].is_equipped);
    }
    fclose(fp);
    printf("\n 게임 진행 상황이 안전하게 저장되었습니다! (save.txt)\n");
}

int loadGame(player* p) {
    FILE* fp = fopen("save.txt", "r");
    if (fp == NULL) {
        return 0;
    }
    fscanf(fp, "%s %d %d %d %d %c %d %d %d %d %d",
        (*p).name, &(*p).hp, &(*p).max_hp, &(*p).atk, &(*p).def, &(*p).element, &(*p).item_count,
        &(*p).level, &(*p).exp, &(*p).req_exp, &(*p).job);
    for (int i = 0; i < (*p).item_count; i++) {
        fscanf(fp, "%s %d %d %d",
            (*p).inventory[i].name,
            &(*p).inventory[i].type,
            &(*p).inventory[i].value,
            &(*p).inventory[i].is_equipped);
    }
    fclose(fp);
    return 1;
}