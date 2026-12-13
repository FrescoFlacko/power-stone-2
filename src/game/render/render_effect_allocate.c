/* @unit 0c15a104-0c15a260 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Color {
    unsigned int x, y, z, w;
} Color;
typedef struct Render {
    char pad0[8];
    Vec3 position;
    char pad20[20];
    Vec3 direction;
    char pad52[8];
    int tag;
    char pad64[4];
    Color color0, color1;
    int command;
    char pad104[4];
    int width;
    char pad112[1536];
    int offset, width2;
} Render;
typedef struct Work {
    signed char active;
    char pad1[5];
    short kind;
    Render *render;
    int next, previous;
    char pad20[20];
    float matrix[16];
    Vec3 *anchor;
    Vec3 velocity;
    char pad120[24];
    unsigned char storage[1660];
} Work;
typedef struct Effect {
    signed char pad0, player;
    char pad2[20];
    signed char mode;
    char pad23[7];
    short flags;
    char pad32[8];
    Vec3 position;
    char pad52[48];
    float matrix[16];
    char pad164[4];
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[2];
    Color color;
    char pad192[4];
    Work *work;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern void *memcpy(void *, const void *, unsigned int);
extern void matrix_select_stack(int);
extern void matrix_load_extension_identity(void);
extern void matrix_store_current(void *);
extern const Vec3 render_effect_zero_vector;
Effect *render_effect_allocate(signed char player, Vec3 *anchor, Render *render, Color *color,
                               short flags, signed char mode, Vec3 *position, Vec3 *velocity)
{
    Effect *effect;
    Work *work;
    if ((effect = object_create_with_initializer(5, 2, 1)) != 0) {
        work = effect->work;
        work->render = render;
        work->next = 0;
        work->previous = 0;
        work->anchor = anchor;
        memcpy((void *)((unsigned int)(work->storage + 4) & ~7U), work->render, 0x678);
        work->render = (Render *)((unsigned int)(work->storage + 4) & ~7U);
        work->active = 1;
        work->kind = 0;
        effect->active = 0;
        effect->kind = 0x200;
        effect->type = 0;
        effect->color = *color;
        effect->player = player;
        effect->flags = flags;
        effect->mode = mode;
        effect->position = *position;
        work->velocity = *velocity;
        matrix_select_stack(1);
        matrix_load_extension_identity();
        matrix_store_current(work->matrix);
        matrix_store_current(effect->matrix);
        work->render->command = 0x608;
        work->render->width = 48;
        work->render->offset = 0;
        work->render->width2 = 48;
        work->render->position = render_effect_zero_vector;
        work->render->direction = render_effect_zero_vector;
        work->render->tag = -1;
        work->render->color0 = effect->color;
        work->render->color1 = effect->color;
        return effect;
    }
    return 0;
}
