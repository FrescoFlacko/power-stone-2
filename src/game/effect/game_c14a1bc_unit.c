/* @unit 0c14a1bc-0c14a314 @fill 00 */
typedef struct {
    int words[3];
} Vector;
typedef struct Object Object;
struct Object {
    char first;
    signed char id;
    char pad0[2];
    void (*update)(Object *);
    char pad1[8];
    Object *parent;
    signed char state, substate;
    char pad2[5];
    signed char active;
    char pad3[12];
    Vector position;
    char pad4[12];
    float sx, sy, sz;
    char pad5[88];
    void *link;
    signed char visible, kind;
    short pad6;
    short flags;
    char pad7[2];
    float fade;
    char pad8[48];
    Object *source;
};
typedef struct {
    int value, other;
} Resource;
extern Resource player_model_banks_b[];
extern Vector boss_linked_model_offsets;
int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Object *, int, int);
void object_destroy_and_unlink(Object *);
void effect_tick_boss_linked_fade_model(Object *);
void effect_spawn_boss_linked_fade_model(Object *owner)
{
    Object *obj;
    int size = model_bank_get_part_count(2, player_model_banks_b[owner->id].value);
    if ((obj = object_create_with_initializer(5, 0, size)) != 0) {
        model_bank_bind_object_parts(obj, 2, player_model_banks_b[owner->id].value);
        obj->update = effect_tick_boss_linked_fade_model;
        obj->id = owner->id;
        obj->flags = 1055;
        obj->kind = owner->kind;
        obj->parent = owner;
        obj->link = &owner->source->position;
        obj->position = boss_linked_model_offsets;
        obj->sx = obj->sy = obj->sz = 1.0f;
    }
}
void effect_tick_boss_linked_fade_model(Object *obj)
{
    switch (obj->state) {
    case 0:
        ++obj->state;
        obj->substate = 0;
        obj->visible = 1;
    case 1:
        if (!obj->parent->active) {
            object_destroy_and_unlink(obj);
            return;
        }
        switch (obj->substate) {
        case 0:
            obj->fade = 0.0f;
            ++obj->substate;
        case 1:
            obj->fade += 0.016666667f;
            if (!(1.0f > obj->fade)) {
                obj->fade = 1.0f;
                ++obj->substate;
            }
            break;
        case 2:
            if (obj->parent->active > 1)
                ++obj->substate;
            break;
        case 3:
            obj->fade -= 0.05f;
            if (!(obj->fade > 0.0f))
                object_destroy_and_unlink(obj);
            break;
        }
    }
}
