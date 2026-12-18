#ifndef PLAYER_H
#define PLAYER_H

#include "aabb.h"
#include "attack.h"
#include "input.h"
#include "player_animation.h"
#include <stdint.h>

#define PLAYER_RENDER_WIDTH (96 * 2)
#define PLAYER_RENDER_HEIGHT (63 * 2)

#define PLAYER_INIT_HEALTH 100
#define PLAYER_PUNCH_DAMAGE 5

/* Unfortunately, player states cannot be in player_private.h
 * as they need to be referenced for GameFrame.players */
typedef enum {
    PLAYER_STATE_IDLE,
    PLAYER_STATE_WALK,
    PLAYER_STATE_ATTACK,
    PLAYER_STATE_HURT,
    PLAYER_STATE_DEAD
} PlayerState;

typedef struct Player {
    AABB collision_box;
    AABB hit_box;
    int16_t x, y;
    uint16_t health;
    PlayerState state;
    PlayerAnimation animation;
    Attack attack;
    uint64_t frames;
    uint64_t anim_frame;
    int8_t facing;
    int8_t knockback_dir;
    int connected;
} Player;

void player_init(Player *p, int idx, int tot);
void player_update(Player *p);
void player_apply_inputs(Player *p, Input inputs, Input linputs);
void player_state_change(Player *p, PlayerState new);
void player_do_collisions(Player *p1, Player *p2);

#endif /* PLAYER_H */
