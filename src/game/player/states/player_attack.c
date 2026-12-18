#include "attack.h"
#include "input.h"
#include "player.h"
#include "player_private.h"

void player_attack_enter(Player *p) {
    AttackInfo info   = attack_get_info(p->attack);
    p->animation      = info.animation;
    p->hit_box        = info.hit_box;
    p->hit_box.active = 0;
}

void player_attack_exit(Player *p) { p->hit_box.active = 0; }

void player_attack_apply_inputs(Player *p, Input inputs, Input linputs) {
    /*
       if (p->anim_frame >= 2) {
       if (inputs.fields.attack && !linputs.fields.attack) {
       player_state_change(p, PLAYER_STATE_attack);
       }
       }
       */
}

void player_attack_update(Player *p) {
    AttackInfo info   = attack_get_info(p->attack);
    p->hit_box.active = p->anim_frame >= info.active_start_frame
                        && p->anim_frame < info.active_end_frame;
    if (p->anim_frame >= info.total_frames)
        player_state_change(p, PLAYER_STATE_IDLE);
}

void player_attack_do_collisions(Player *p1, Player *p2) { return; }
