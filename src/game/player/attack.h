#ifndef ATTACK_H
#define ATTACK_H

#include "aabb.h"
#include "player_animation.h"
#include <stdint.h>

typedef enum { ATTACK_PUNCH, ATTACK_KICK } Attack;

typedef struct {
    PlayerAnimation animation;
    uint16_t damage;
    AABB hit_box;
    uint64_t active_start_frame;
    uint64_t active_end_frame;
    uint64_t total_frames;
    /* TODO:
     * Attacks that this cancels into
     * Hurt box*/
} AttackInfo;

AttackInfo attack_get_info(Attack a);
void player_start_attack(Player *p, Attack a);

#endif /* ATTACK_H */
