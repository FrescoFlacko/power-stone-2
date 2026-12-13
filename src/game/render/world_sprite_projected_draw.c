/* @unit 0c057de0-0c058204 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
/* World-space sprite drawing: the two projected draws (keeping the projected depth or at the fixed front depth),
   the queued-sprite flush that draws every queued entry by its mode, and the sprite animation frame setter. */
typedef struct DrawObject {
    int kind;
    float x, y, z;
    float width, height;
    float u0, v0, u1, v1;
    char pad28[48 - 40];
    int space;
    int pad34;
    int texture, flags;
    char pad40[80 - 64];
} DrawObject;
typedef struct SpriteFrame {
    short id;
    short pad2;
    float scale_x, scale_y;
    float u0, v0, u1, v1;
} SpriteFrame;
typedef struct SpriteEntry {
    char mode;
    char flip;
    short pad2;
    SpriteFrame *frame;
    DrawObject object;
} SpriteEntry;
typedef struct AnimFrame {
    short duration;
    short pad2;
    int value;
    short pad8;
    unsigned short flags;
    struct AnimFrame *loop;
} AnimFrame;
typedef struct SpriteAnim {
    short timer;
    short pad2;
    int pad4[2];
    int value;
    AnimFrame *frame;
} SpriteAnim;
extern SceneState scene_state;
extern int sprite_glyph_queue_count;
extern int sprite_glyph_queue_saved_count;
extern SpriteEntry sprite_glyph_queue[];
extern signed char debug_pause_active;
extern void matrix_push_and_load(int);
extern void matrix_select_stack(int);
extern void matrix_pop_and_reload(int);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void matrix_transform_point_homogeneous(Vec3 *, Vec4 *);
extern int sprite_submit_quad(DrawObject *);

void world_sprite_draw_projected(DrawObject *source)
{
    DrawObject object;
    Vec3 point, transformed, next;
    Vec4 projected, adjacent;
    float extent;
    matrix_push_and_load(0);
    object = *source;
    point = *(Vec3 *)&object.x;
    matrix_select_stack(2);
    matrix_transform_point_xyz(&point, &transformed);
    next = transformed;
    next.x += 1.0f;
    matrix_select_stack(3);
    matrix_transform_point_homogeneous(&transformed, &projected);
    matrix_transform_point_homogeneous(&next, &adjacent);
    matrix_select_stack(1);
    matrix_pop_and_reload(1);
    point.x = ((projected.x / projected.w + 1.0f) / 2.0f) * 640.0f;
    point.y = -((projected.y / projected.w + 1.0f) / 2.0f * 480.0f) + 480.0f;
    point.z = -(transformed.z * 1.0f);
    extent = ((adjacent.x / adjacent.w + 1.0f) / 2.0f) * 640.0f;
    extent -= point.x;
    *(Vec3 *)&object.x = point;
    object.width *= extent;
    object.height *= extent;
    object.space = 2;
    object.texture = -1;
    object.flags = 0;
    sprite_submit_quad(&object);
}

void world_sprite_draw_projected_front(DrawObject *source)
{
    DrawObject object;
    Vec3 point, transformed, next;
    Vec4 projected, adjacent;
    float extent;
    matrix_push_and_load(0);
    object = *source;
    point = *(Vec3 *)&object.x;
    matrix_select_stack(2);
    matrix_transform_point_xyz(&point, &transformed);
    next = transformed;
    next.x += 1.0f;
    matrix_select_stack(3);
    matrix_transform_point_homogeneous(&transformed, &projected);
    matrix_transform_point_homogeneous(&next, &adjacent);
    matrix_select_stack(1);
    matrix_pop_and_reload(1);
    point.x = ((projected.x / projected.w + 1.0f) / 2.0f) * 640.0f;
    point.y = -((projected.y / projected.w + 1.0f) / 2.0f * 480.0f) + 480.0f;
    point.z = -(transformed.z * 1.0f);
    extent = ((adjacent.x / adjacent.w + 1.0f) / 2.0f) * 640.0f;
    extent -= point.x;
    object.x = point.x;
    object.y = point.y;
    object.z = 0.1f;
    object.width *= extent;
    object.height *= extent;
    object.space = 2;
    object.texture = -1;
    object.flags = 0;
    sprite_submit_quad(&object);
}

void world_sprite_flush_queue(void)
{
    DrawObject object;
    SpriteFrame *frame;
    if (scene_state.saved || scene_state.flag || debug_pause_active)
        sprite_glyph_queue_count = sprite_glyph_queue_saved_count;
    sprite_glyph_queue_saved_count = sprite_glyph_queue_count;
    while (sprite_glyph_queue_count) {
        sprite_glyph_queue_count--;
        frame = sprite_glyph_queue[sprite_glyph_queue_count].frame;
        object = sprite_glyph_queue[sprite_glyph_queue_count].object;
        object.kind = frame->id;
        object.width *= frame->scale_x;
        object.height *= frame->scale_y;
        if (sprite_glyph_queue[sprite_glyph_queue_count].flip == 0) {
            object.u0 = frame->u0;
            object.u1 = frame->u1;
        } else {
            object.u0 = frame->u1;
            object.u1 = frame->u0;
        }
        object.v0 = frame->v0;
        object.v1 = frame->v1;
        switch (sprite_glyph_queue[sprite_glyph_queue_count].mode) {
        case 0:
            object.space = 2;
            object.texture = -1;
            object.flags = 0;
            sprite_submit_quad(&object);
            break;
        case 1:
            world_sprite_draw_projected(&object);
            break;
        case 2:
            world_sprite_draw_projected_front(&object);
            break;
        }
    }
}

void sprite_anim_set_frame(SpriteAnim *anim, AnimFrame *frame)
{
    anim->timer = frame->duration;
    anim->value = frame->value;
    anim->frame = frame;
}

int sprite_anim_tick(SpriteAnim *anim)
{
    AnimFrame *frame;
    int wrapped = 0;
    if (--anim->timer < 0) {
        frame = anim->frame;
        if ((frame->flags & 0xff00) == 0xff00) {
            frame = frame->loop;
            wrapped = 1;
        } else {
            frame++;
        }
        sprite_anim_set_frame(anim, frame);
    }
    return wrapped;
}
