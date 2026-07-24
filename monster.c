#include "monster.h"
#include <string.h>

void initMonster(monster* m) {
	strcpy((*m).name, "ΩΩ∂Û¿”");
	(*m).hp = 60;
	(*m).atk= 10;
	(*m).element = 'W';
}