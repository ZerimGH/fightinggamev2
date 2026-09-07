#include "aabb.h"
#include "player.h"
#include <stdint.h>

int AABB_check_point(AABB *a, int16_t x, int16_t y) {
    if (!a->active) return 0;
    if (!a) return 0;
    return x >= a->x && y >= a->y && x <= a->x + a->w && y <= a->y + a->h;
}

int AABB_check_AABB(AABB *a, AABB *b) {
    if (!a->active || !b->active) return 0;
    if (AABB_check_point(a, b->x, b->y)
           || AABB_check_point(a, b->x + b->w, b->y)
           || AABB_check_point(a, b->x, b->y + b->h)
           || AABB_check_point(a, b->x + b->w, b->y + b->h)) return 1;

    /* Silly hack, check midway points */
    if (AABB_check_point(a, b->x + b->w / 2, b->y)
           || AABB_check_point(a, b->x, b->y + b->h / 2)
           || AABB_check_point(a, b->x + b->w / 2, b->y + b->h)
           || AABB_check_point(a, b->x + b->w, b->y + b->h / 2)) return 1;

    return 0;
}

AABB AABB_relative(AABB *a, Player *p) {
    AABB res = {0};
    if (!a || !p) return res;

    if (p->facing == 1) res.x = p->x + a->x;
    else res.x = p->x + PLAYER_RENDER_WIDTH - a->x - a->w;
    res.y      = p->y + a->y;
    res.w      = a->w;
    res.h      = a->h;
    res.active = a->active;
    return res;
}
