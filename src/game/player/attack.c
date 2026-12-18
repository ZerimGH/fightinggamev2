#include "attack.h"
#include "player_private.h"

AttackInfo attack_punch = {.animation = PLAYER_ANIMATION_PUNCH,
    .damage                           = 5,
    .hit_box = {PLAYER_RENDER_WIDTH * 19 / 24 - PLAYER_RENDER_WIDTH / 15 * 2,
        PLAYER_RENDER_HEIGHT * 15 / 32,
        PLAYER_RENDER_WIDTH / 15 * 3,
        PLAYER_RENDER_WIDTH / 15,
        0},
    .active_start_frame = 1,
    .active_end_frame   = 2,
    .total_frames       = 3};

AttackInfo attack_kick = {.animation = PLAYER_ANIMATION_KICK,
    .damage                          = 10,
    .hit_box = {PLAYER_RENDER_WIDTH * 19 / 24 - PLAYER_RENDER_WIDTH / 16 * 3,
        PLAYER_RENDER_HEIGHT * 15 / 32 - PLAYER_RENDER_HEIGHT / 15
            - PLAYER_RENDER_HEIGHT / 32,
        PLAYER_RENDER_WIDTH / 15 * 3,
        PLAYER_RENDER_WIDTH / 15,
        0},
    .active_start_frame = 3,
    .active_end_frame   = 4,
    .total_frames       = 5};

#define DO_MAGIC                                                                 \
    X(ATTACK_PUNCH, punch)                                                       \
    X(ATTACK_KICK, kick)

AttackInfo attack_get_info(Attack a) {
#define X(ATTACK, SUFFIX)                                                        \
    case ATTACK: return attack_##SUFFIX;
    switch (a) { DO_MAGIC }

    return (AttackInfo){0};
}

void player_start_attack(Player *p, Attack a) {
    if (!p) return;
    p->attack = a;
    player_state_change(p, PLAYER_STATE_ATTACK);
}
