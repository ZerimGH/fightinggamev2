#include "player_renderer.h"
#include "assets.h"
#include "letterbox.h"
#include "player.h"
#include "player_animation.h"
#include "raylib/raylib.h"
#include "sprite_sheet_manager.h"
#include "world.h"

#define DO_MAGIC                                                                 \
    X(PLAYER_ANIMATION_IDLE, player_idle, 1, 4)                                  \
    X(PLAYER_ANIMATION_WALK, player_walk, 1, 3)                                  \
    X(PLAYER_ANIMATION_PUNCH, player_punch, 1, 3)                                \
    X(PLAYER_ANIMATION_KICK, player_kick, 1, 5)                                  \
    X(PLAYER_ANIMATION_HURT, player_hurt, 1, 2)                                  \
    X(PLAYER_ANIMATION_DEAD, player_dead, 1, 1)

#define X(UNUSED, PREFIX, UNUSED2, UNUSED3) static int PREFIX##_sprite = -1;
DO_MAGIC
#undef X

int player_renderer_init(void) {
#define X(UNUSED, PREFIX, ROWS, COLS)                                            \
    PREFIX##_sprite = ssm_load(                                                  \
        ".png", PREFIX##_png, sizeof(PREFIX##_png), ROWS, COLS);                 \
    if (PREFIX##_sprite == -1) return 1;
    DO_MAGIC
#undef X
    return 0;
}

static int get_sprite(Player *p) {
#define X(ANIMATION, PREFIX, UNUSED2, UNUSED3)                                   \
    case (ANIMATION): return PREFIX##_sprite;
    switch (p->animation) {
        DO_MAGIC
    default: return -1;
    }
}

static void player_draw_hitboxes(Player *p) {
    float sx, sy, sw, sh;
    AABB aabb = AABB_relative(&p->collision_box, p);
    letterbox_rect(aabb.x, aabb.y, aabb.w, aabb.h, &sx, &sy, &sw, &sh);
    DrawRectangle((int)sx,
        (int)sy,
        (int)sw,
        (int)sh,
        (Color){255, 0, 0, 32 + 64 * aabb.active});
    aabb = AABB_relative(&p->hit_box, p);
    letterbox_rect(aabb.x, aabb.y, aabb.w, aabb.h, &sx, &sy, &sw, &sh);
    DrawRectangle((int)sx,
        (int)sy,
        (int)sw,
        (int)sh,
        (Color){0, 0, 255, 32 + 64 * aabb.active});
}

static void player_draw_health_bar(Player *p) {
    float sx, sy, sw, sh;

    float wx;
    switch (p->animation) {
    case PLAYER_ANIMATION_IDLE:
    case PLAYER_ANIMATION_HURT:
    case PLAYER_ANIMATION_KICK:
        wx = p->x + PLAYER_RENDER_WIDTH / 2 - PLAYER_RENDER_WIDTH * 0.125f
             - (PLAYER_RENDER_WIDTH * 0.06f) * p->facing;
        break;

    default:
        wx = p->x + PLAYER_RENDER_WIDTH / 2 - PLAYER_RENDER_WIDTH * 0.125f;
        break;
    }

    float wy;
    switch (p->animation) {
    case PLAYER_ANIMATION_DEAD: wy = p->y + PLAYER_RENDER_HEIGHT * 0.2f; break;

    default:                    wy = p->y + PLAYER_RENDER_HEIGHT * 0.8f; break;
    }

    letterbox_rect(wx, wy, PLAYER_RENDER_WIDTH * 0.25f, 5, &sx, &sy, &sw, &sh);

    float r = (float)p->health / PLAYER_INIT_HEALTH;
    if (r < 0.0f) r = 0.0f;
    if (r > 1.0f) r = 1.0f;

    DrawRectangle((int)sx, (int)sy, (int)sw, (int)sh, DARKGRAY);

    Color health_color = GREEN;
    if (r <= 0.25f) {
        health_color = RED;
    } else if (r <= 0.5f) {
        health_color = ORANGE;
    }

    DrawRectangle((int)sx, (int)sy, (int)(sw * r), (int)sh, health_color);

    DrawRectangleLines((int)sx, (int)sy, (int)sw, (int)sh, BLACK);
}

void player_render(Player *p) {
    if (!p) return;
    float sx, sy, sw, sh;
    letterbox_rect(p->x,
        p->y,
        PLAYER_RENDER_WIDTH,
        PLAYER_RENDER_HEIGHT,
        &sx,
        &sy,
        &sw,
        &sh);
    int sprite = get_sprite(p);
    Color col  = p->connected ? WHITE : (Color){150, 150, 150, 128};
    ssm_render(sprite, sx, sy, sw, sh, p->anim_frame, p->facing != 1, col);
    player_draw_health_bar(p);
    // player_draw_hitboxes(p);
}
