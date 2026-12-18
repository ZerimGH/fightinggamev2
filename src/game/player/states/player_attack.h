#ifndef PLAYER_ATTACK_H
#define PLAYER_ATTACK_H

#include "input.h"
#include "player.h"

void player_attack_enter(Player *p);
void player_attack_exit(Player *p);
void player_attack_update(Player *p);
void player_attack_apply_inputs(Player *p, Input inputs, Input linputs);
void player_attack_do_collisions(Player *p1, Player *p2);

#endif /* PLAYER_ATTACK_H */
