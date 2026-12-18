#include "input.h"
#include "player.h"
#include "player_private.h"

#define KNOCKBACK_SPEED 1

void player_dead_enter(Player *p) { p->animation = PLAYER_ANIMATION_DEAD; }

void player_dead_exit(Player *p) {}

void player_dead_apply_inputs(Player *p, Input inputs, Input linputs) {}

void player_dead_update(Player *p) {}

void player_dead_do_collisions(Player *p1, Player *p2) { return; }
