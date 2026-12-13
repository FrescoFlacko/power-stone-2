/* @unit 0c0f29a8-0c0f2ad4 @fill 00 */
#include "ps2_math.h"
typedef float UV[2];
typedef struct {
    char pad0[8];
    void *buf;
} Part;
typedef struct {
    signed char active, id, variant;
    char pad3[17];
    signed char state;
    char pad21[7];
    short frame;
    short timer;
    char pad32[8];
    Vec3 position;
    char pad52[168 - 52];
    signed char visible;
    char pad169[196 - 169];
    Part *parts[8];
} Obj;
extern Vec3 stage_sprite_uv_anim_positions[];
extern void stage_fill_pairs_until_done(void *, float *);

void stage_sprite_uv_anim_tick(Obj *o)
{
    UV uv[8];
    int row;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->position = stage_sprite_uv_anim_positions[o->variant];
        o->timer = 2;
        o->frame = o->variant * 4;
    case 1: {
        int frame = o->frame;
        int col = frame & 3;
        row = (frame & 12) >> 2;
        uv[0][0] = uv[2][0] = uv[4][0] = uv[6][0] = (float)col * 0.125f;
        uv[1][0] = uv[3][0] = uv[5][0] = uv[7][0] = uv[0][0] + 0.125f;
        uv[0][1] = uv[1][1] = uv[4][1] = uv[5][1] = 1.0f - (float)row * 0.125f;
        uv[2][1] = uv[3][1] = uv[6][1] = uv[7][1] = uv[0][1] - 0.125f;
    }
        stage_fill_pairs_until_done(o->parts[0]->buf, uv[0]);
        o->timer--;
        if (o->timer <= 0) {
            o->frame++;
            o->timer = 2;
            if (o->frame >= 16)
                o->frame = 0;
        }
    }
}
