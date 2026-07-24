#include <stdio.h>
#include "player.h"
#include "monster.h"
#include "battle.h"
#include <string.h>


int main() {
    player player;
    monster monster;

    initPlayer(&player);
    initMonster(&monster);

    inputPlayerName(&player);
    inputPlayerElement(&player);

    startBattle(&player, &monster);
    showInventory(&player);
    return 0;
}
    