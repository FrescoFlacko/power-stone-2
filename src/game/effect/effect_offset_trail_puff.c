/* @unit 0c14b644-0c14b7bc @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"

typedef EffectVector Vec;
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern char player_model_banks_b[];
extern char player_table_node18[];
extern char *object_create_with_initializer(int, int, int);
extern int rand(void);
extern int model_bank_bind_single_part(char *, int, int, int);
extern void effect_offset_trail_puff_tick(EffectObject *);
extern void vec3_transform_vector_with_matrix(void *, void *);
extern void matrix_extract_origin_thunk(void *, void *);
extern void vector3_subtract(void *, void *, void *);
extern void vec3_scale_components(void *, float, float, float);
extern int vector3_add_in_place(void *, void *);
extern void object_destroy_and_unlink(void *);

void effect_spawn_offset_trail_puff(char *parent)
{
    char *e;
    Vec v;
    int variant;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        variant = rand() % 2 + 2;
        model_bank_bind_single_part(P(e, 0xc4), variant, 9,
                                    *(int *)(player_model_banks_b + B(parent, 1) * 8));
        B(e, 1) = B(parent, 1);
        H(e, 0xac) = 15;
        B(e, 0xa9) = 33;
        W(e, 4) = (int)effect_offset_trail_puff_tick;
        v.x = -82.0f;
        v.y = -133.0f;
        v.z = 153.0f;
        vec3_transform_vector_with_matrix(&v, P(parent, 0xf4) + 40);
        ((EffectObject *)e)->position = v;
        matrix_extract_origin_thunk(*(char **)(player_table_node18 + B(parent, 1) * 0x3938) + 40,
                                    &v);
        vector3_subtract(&v, &v, &((EffectObject *)e)->position);
        vec3_scale_components(&v, 0.1f, 0.1f, 0.1f);
        ((EffectObject *)e)->velocity = v;
        H(e, 28) = 10;
    }
}

void effect_offset_trail_puff_tick(EffectObject *e)
{
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->phase++;
    case 1:
        vector3_add_in_place(&e->position, &e->velocity);
        if (--e->frame <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
