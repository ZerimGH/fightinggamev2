#ifndef PLAYER_DEAD_H
#define PLAYER_DEAD_H

#include "input.h"
#include "player.h"

void player_dead_enter(Player *p);
void player_dead_exit(Player *p);
void player_dead_update(Player *p);
void player_dead_apply_inputs(Player *p, Input inputs, Input linputs);
void player_dead_do_collisions(Player *p1, Player *p2);

#endif /* PLAYER_DEAD_H */
