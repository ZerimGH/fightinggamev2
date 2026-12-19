#include "assets.h"
#include "game_frame.h"
#include "letterbox.h"
#include "player_renderer.h"
#include "raylib/raylib.h"
#include "sprite_sheet_manager.h"
#include "world.h"
#include <stdio.h>

static int background_sprite = -1;

int game_frame_renderer_init(void) {
    if (ssm_init()) return 1;

    background_sprite = ssm_load(
        ".png", background_png, sizeof(background_png), 1, 1);
    if (background_sprite == -1) {
        ssm_deinit();
        return 1;
    }

    if (player_renderer_init()) {
        ssm_deinit();
        return 1;
    }

    return 0;
}

void game_frame_render(GameFrame *gf) {
    if (!gf) { return; }
    ClearBackground(DARKGRAY);
    float sx, sy, sw, sh;
    letterbox_rect(0, 0, WORLD_WIDTH, WORLD_HEIGHT, &sx, &sy, &sw, &sh);
    // DrawRectangle((int)sx, (int)sy, (int)sw, (int)sh, BLACK);
    ssm_render(background_sprite, sx, sy, sw, sh, 0, 0, WHITE);
    for (int i = 0; i < gf->num_players; i++) { player_render(&gf->players[i]); }
}

void game_frame_renderer_deinit(void) { ssm_deinit(); }
