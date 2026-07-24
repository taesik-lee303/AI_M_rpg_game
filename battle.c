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


void tryDropItem(player* p, monster* m);

void startBattle(player* p, monster* m) {
    printf("\n [%s(속성: %c)]과(와) 몬스터 [%s(속성: %c)]의 전투가 시작됐다!!\n",
        (*p).name, (*p).element, (*m).name, (*m).element);
    int turn = 1;
    while (1) {
        int action_choice;
        int is_turn_done = 0;
        while (is_turn_done == 0) {
            printf("\n---- [Turn %d] [%s HP: %d/%d] ----\n", turn, (*p).name, (*p).hp, (*p).max_hp);
            printf("행동을 선택해 주세요.\n");
            printf("1. 일반공격\n2. 스킬사용\n3. 후퇴\n4. 상태보기\n5. 인벤토리\n");
            printf("> ");
            scanf("%d", &action_choice);
            if (action_choice == 1) {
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
                printf("\n[%s]의 공격! [%s]에게 %d의 데미지를 입혔습니다. (상성 계수: %.1f배, 몬스터 HP: %d)\n",
                    (*p).name, (*m).name, final_player_atk, coeff, (*m).hp > 0 ? (*m).hp : 0);
                is_turn_done = 1;
            }
            else if (action_choice == 2) {
                if ((*p).job == 0) {
                    printf("\n[알림] 아직 전직하지 않아 사용할 수 있는 스킬이 없습니다!\n");
                }
                else {
                    int weapon_atk = 0;
                    for (int i = 0; i < (*p).item_count; i++) {
                        if ((*p).inventory[i].is_equipped == 1 && (*p).inventory[i].type == 1) {
                            weapon_atk = (*p).inventory[i].value;
                            break;
                        }
                    }
                    double coeff = getElementCoefficient((*p).element, (*m).element);
                    int final_player_atk = (int)(((*p).atk + weapon_atk) * coeff);
                    int skill_damage = 0;
                    if ((*p).job == 1) {
                        skill_damage = (int)(final_player_atk * 1.2);
                        printf("\n 전사 스킬 [강격] 시전!\n");
                    }
                    else if ((*p).job == 2) {
                        skill_damage = final_player_atk + 10;
                        printf("\n 마법사 스킬 [파이어볼] 시전!\n");
                    }
                    else if ((*p).job == 3) {
                        skill_damage = (int)((*p).atk * 1.5);
                        printf("\n 도적 스킬 [발목베기] 시전!\n");
                    }
                    (*m).hp -= skill_damage;
                    printf("[%s]의 스킬 공격! [%s]에게 %d의 데미지를 입혔습니다. (몬스터 HP: %d)\n",
                        (*p).name, (*m).name, skill_damage, (*m).hp > 0 ? (*m).hp : 0);
                    is_turn_done = 1;
                }
            }
            else if (action_choice == 3) {
                printf("\n 더 이상 싸울 수 없습니다! 던전 안으로 도망칩니다!\n");
                return;
            }
            else if (action_choice == 4) {
                char* job_name = "초보자";
                if ((*p).job == 1) job_name = "전사";
                else if ((*p).job == 2) job_name = "마법사";
                else if ((*p).job == 3) job_name = "도적";
                printf("\n======================================\n");
                printf(" 용사 정보 - 이름: %s | 직업: %s\n", (*p).name, job_name);
                printf(" 레벨: %d | 경험치: %d/%d\n", (*p).level, (*p).exp, (*p).req_exp);
                printf(" HP: %d/%d | 기본공격력: %d | 기본방어력: %d\n", (*p).hp, (*p).max_hp, (*p).atk, (*p).def);
                printf("======================================\n");
            }
            else if (action_choice == 5) {
                showInventory(p);
            }
            else {
                printf("\n[오류] 잘못된 선택입니다. 1~5번 중에 선택하세요.\n");
            }
        }
        if ((*m).hp <= 0) {
            printf("\n 축하합니다! 전투에서 승리하였습니다!\n");
            addExp(p, 5);
            tryDropItem(p, m);
            break;
        }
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
        printf("\n[%s]의 반격! [%s]에게 %d의 데미지를 입혔습니다. (내 방어력: %d, 남은 HP: %d)\n",
            (*m).name, (*p).name, final_damage, final_player_def, (*p).hp > 0 ? (*p).hp : 0);
        if ((*p).hp <= 0) {
            printf("\n 패배했습니다... 체력이 소진되어 게임에서 패배했습니다.\n");
            break;
        }
        turn++;
    }
}

void tryDropItem(player* p, monster* m) {
	if ((*p).item_count >= 10) {
		printf("[알림]인벤토리가 가득 차서 더 이상 아이템을 가질 수 없습니다...\n");
		return;
	}

	item temp_dropped_item; 

	
	if (getMonsterDrop(m, &temp_dropped_item)) {
		int current_idx = (*p).item_count;
		(*p).inventory[current_idx] = temp_dropped_item;
		(*p).item_count++;

		char* type_str = (temp_dropped_item.type == 1) ? "무기" : "방어구";
		char* stat_str = (temp_dropped_item.type == 1) ? "공격력" : "방어력";

		printf("\n [%s]을(를) 처치하고 %s [%s](%s +%d)을(를) 획득했습니다!\n",
			(*m).name, type_str, temp_dropped_item.name, stat_str, temp_dropped_item.value);
		printf("[알림] 인벤토리에 보관되었습니다. (소지 공간: %d/10)\n", (*p).item_count);
	}
	else {
		printf("\n[%s]은(는) 아무것도 남기지 않고 사라졌습니다...\n", (*m).name);
	}
}
