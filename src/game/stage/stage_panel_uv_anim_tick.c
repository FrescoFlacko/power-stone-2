/* @unit 0c0df9b0-0c0dfb68 @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    char pad0[6];
    short flags;
    void *shape;
    char pad12[120 - 12];
    Ang3 rotation;
} Part;
typedef struct StageObj StageObj;
struct StageObj {
    char pad0[2];
    signed char variant; /* 0x02 */
    char pad3[0x14 - 3];
    signed char phase; /* 0x14 */
    char pad15[0x1b - 0x15];
    signed char root; /* 0x1b */
    short frame; /* 0x1c */
    short delay; /* 0x1e */
    char pad20[0x28 - 0x20];
    Vec3 position; /* 0x28 */
    Ang3 rotation; /* 0x34 */
    char pad40[0x4c - 0x40];
    Vec3 velocity; /* 0x4c */
    char pad58[0x64 - 0x58];
    float matrix[16]; /* 0x64 */
    float *anchor; /* 0xa4 */
    signed char enabled; /* 0xa8 */
    char padA9[3];
    short flags; /* 0xac */
    char padAE[0xc0 - 0xae];
    int part_count; /* 0xc0 */
    Part *parts[16]; /* 0xc4 */
    char pad104[0x128 - 0x104];
    short glow; /* 0x128 */
};
extern signed char stage_area;
extern Vec3 stage_panel_positions[16], stage_panel_positions_upper[];
extern void object_destroy_and_unlink(StageObj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern void stage_fill_pairs_until_done(void *, float *);

void stage_panel_uv_anim_tick(StageObj *e)
{
    float uv[8][2];
    int i, row;
    if (stage_area != 1) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        if (e->variant < 16) {
            e->position = stage_panel_positions[e->variant];
            e->frame = 0;
        } else {
            e->position = stage_panel_positions_upper[e->variant - 16];
            e->frame = 8;
        }
        e->delay = 2;
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            actor_build_axis_flags(&e->parts[i]->flags, &e->parts[i]->rotation);
        }
    case 1: {
        int frame = e->frame;
        int col = frame & 3;
        row = (frame & 12) >> 2;
        uv[0][0] = uv[2][0] = uv[4][0] = uv[6][0] = (float)col * 0.125f;
        uv[1][0] = uv[3][0] = uv[5][0] = uv[7][0] = uv[0][0] + 0.125f;
        uv[0][1] = uv[1][1] = uv[4][1] = uv[5][1] = 1.0f - (float)row * 0.125f;
        uv[2][1] = uv[3][1] = uv[6][1] = uv[7][1] = uv[0][1] - 0.125f;
    }
        stage_fill_pairs_until_done(e->parts[0]->shape, uv[0]);
        e->delay--;
        if (e->delay <= 0) {
            e->frame++;
            e->delay = 2;
            if (e->frame >= 16) {
                e->frame = 0;
            }
        }
        break;
    }
}
