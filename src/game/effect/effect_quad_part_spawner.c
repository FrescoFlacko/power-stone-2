/* @unit 0c0d5c10-0c0d5ce8 @fill 00 -extra=a=400 */

int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
struct Obj;
struct Obj *object_create_with_initializer(int, int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
void actor_select_stage_animation(int, int);

extern int common_model_bank;
extern int stage_launched_item_tick(int);

typedef struct Part {
    char pad[0x80];
    int angle;
} Part;
typedef struct Effect {
    char pad[0x14];
    signed char phase;
    char pad15[0x33 - 0x15];
    char origin[0x79 - 0x33];
    char pad79[0xa8 - 0x79];
    unsigned char visible;
    char pada9[3];
    char vector[0xc0 - 0xac];
    int count;
    Part *parts[2];
} Effect;

typedef struct Obj {
    char p0;
    signed char b1;
    char b2;
    char p3;
    int (*fn)(int);
    char pad[8];
    struct Obj *owner;
    char pad2[8];
    short s1c;
    char pad3[0x20];
    float f40;
    float f44;
    float f48;
    char pad4[0x58];
    char *a4v;
    char pad5[1];
    char b_a9;
    char pad6[2];
    short s_ac;
    char pad7[26];
    char *c8;
} Obj;

void effect_spawn_quad_part_children(char *a4, int a5)
{
    int i, res;
    for (i = 0; i < 4; i++) {
        Obj *o;
        res = model_bank_get_part_count(0x63, common_model_bank);
        if ((o = object_create_with_initializer(0x1, 0x0, res)) != 0) {
            model_bank_bind_object_parts((int)o, 0x63, common_model_bank);
            o->fn = stage_launched_item_tick;
            o->b1 = -1;
            o->b2 = i;
            o->s_ac = 0xF;
            o->b_a9 = 0x21;
            o->owner = (Obj *)a4;
            o->a4v = ((Effect *)a4)->parts[1]->pad + 0x28;
            o->s1c = a5;
            actor_select_stage_animation((int)o, 0x2);
            o->f40 = o->f44 = o->f48 = 1.0f;
            collision_body_config_set((int)o, 0x2, 0xA, 0x0, 0x100, 0x0, 0x0, 0x0);
        }
    }
}
