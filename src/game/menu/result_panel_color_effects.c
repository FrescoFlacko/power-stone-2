/* @unit 0c0f804c-0c0f81a8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern char result_panel_child_shades[];
extern char result_panel_projection_offset[];

typedef struct {
    char pad[108];
    Vec3 at108;
    float at116;
} Child;


typedef struct Link {
    char pad[100];
    Vec3 position;
} Link;
typedef struct Panel {
    char pad0;
    signed char tag;
    char pad2[2];
    void (*tick)(void);
    char pad8[8];
    Link *link;
    signed char state;
    char pad21[19];
    Vec3 at40;
    char pad52[140];
    int count;
    int child[4];
} Panel;

extern int common_model_bank;
extern unsigned char scene_state_mode7;
int model_bank_get_part_count(int, int);
int object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(int, int, int);
void result_panel_tick_color_transition(void);
void vec3_transform_vector_with_matrix(Vec3 *, Vec3 *);
void vec3_scale_components(int, float, float, float);
void object_destroy_and_unlink(int);

void result_panel_color_transition_spawn(void)
{
    int obj;

    if ((obj = object_create_with_initializer(
             5, 0, model_bank_get_part_count(16, common_model_bank))) != 0) {
        int n = 1;
        model_bank_bind_object_parts(obj, 16, common_model_bank);
        *(signed char *)(obj + 0xa8) = n;
        *(short *)(obj + 0xac) = 527;
        *(unsigned char *)(obj + 0xa9) = n + 127;
        *(signed char *)(obj + 1) = -1;
        *(void (**)(void))(obj + 4) = result_panel_tick_color_transition;
    }
}

void result_panel_project_children_tick(Panel *obj)
{
    Vec3 tmp;
    int i;
    float *colors;
    void (*set_color)(int, float, float, float);

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    }
    tmp = *(Vec3 *)result_panel_projection_offset;
    vec3_transform_vector_with_matrix(&tmp, &obj->link->position);
    obj->at40.x = 650.0f * tmp.x / 7640.0f;
    obj->at40.y = 650.0f * tmp.y / 7640.0f;
    obj->at40.z = -10.0f;
    set_color = vec3_scale_components;
    colors = (float *)result_panel_child_shades;
    for (i = 0; i < obj->count; i++) {
        Child *child = (Child *)obj->child[i];
        float v;
        child->at108 = obj->at40;
        child->at108.z = 0;
        v = colors[i];
        set_color((int)&child->at108, v, v, v);
    }
    {
        const unsigned char *stage;
        if (*(stage = &scene_state_mode7) >= 12)
            object_destroy_and_unlink((int)obj);
    }
}
