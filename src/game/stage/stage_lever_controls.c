/* @unit 0c0d9b1c-0c0d9ebc @fill 00 -extra=a=400 */
#include "ps2_actor.h"
typedef struct SwitchObject {
    char type, player, identifier;
    char pad_03;
    void (*tick)(struct SwitchObject *);
    char pad_08[8];
    struct SwitchObject *parent;
    signed char state;
    char pad_15[0x28 - 0x15];
    struct {
        float x, y, z;
    } position, rotation, scale;
    char pad_4c[0xa8 - 0x4c];
    signed char animation;
    char pad_a9[3];
    short flags;
    char pad_ae[0x12a - 0xae];
    short include, exclude, mask;
    char pad_130[2];
    signed char pending;
} SwitchObject;

extern signed char stage_area;
void stage_lever_trigger_tick(SwitchObject *object)
{
    void object_destroy_and_unlink(void *);

    if (stage_area != 2) {
        object_destroy_and_unlink(object);
        return;
    }
    switch (object->state) {
    case 0:
        object->pending = 0;
        object->state++;
    case 1:
        if (object->pending) {
            object->pending = 0;
            object->parent->pending = object->identifier + 1;
        }
        break;
    }
}

SwitchObject *object_create_with_initializer(int, int, int);
void stage_lever_spawn_trigger(SwitchObject *parent, int identifier)
{
    SwitchObject *object;
    void collision_body_config_set(int, int, int, int, int, int, int, int);
    if ((object = object_create_with_initializer(2, 0, 1)) != 0) {
        object->tick = stage_lever_trigger_tick;
        object->player = -1;
        object->identifier = identifier;
        object->parent = parent;
        object->flags = 15;
        object->position = parent->position;
        object->rotation = parent->rotation;
        object->scale = parent->scale;
        object->animation = 0;
        switch (identifier) {
        case 0:
            collision_body_config_set((int)object, 2, 12, 1, 16, 0, 0, 0);
            break;
        case 1:
            collision_body_config_set((int)object, 2, 13, 1, 16, 0, 0, 0);
            break;
        }
        object->mask = -1;
        object->exclude = 0xc00;
        object->include = 0;
    }
}

int stage_lever_detect_nearby_player(void)
{
    typedef struct {
        char pad_00[0x28];
        float x, y, z;
        char pad_34[0x3714 - 0x34];
        signed char active;
        char pad_3715[0x3938 - 0x3715];
    } Player;
    extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
    Player *start = player_table;
    Player *active = start;
    register Player *position = start;
    Player *end = start + 4;
    int stride = sizeof(Player);
    register float left = -700.0f;
    for (; active < end; active = (Player *)((char *)active + stride),
                         position = (Player *)((char *)position + stride)) {
        if (active->active) {
            float x = position->x;
            if (x > left && x < -200.0f && position->z > -800.0f && position->z < -400.0f)
                return 1;
        }
    }
    return 0;
}

extern void audio_send_indexed_command_pair(int, void *);
extern void actor_select_stage_animation(char *, int);
extern float math_sin_angle16(int);
typedef struct {
    char pad[128];
    int angle;
} LeverNode;
typedef struct {
    char pad0[20];
    signed char phase;
    char pad21[7];
    short angle;
    char pad30[30];
    int rotation;
    char pad64[20];
    float amplitude;
    char pad88[80];
    signed char active;
    char pad169[3];
    short flags;
    char pad174[2];
    float fade;
    char pad180[16];
    LeverNode *models[2];
    char pad204[94];
    short first, middle, last;
    char pad304[2];
    signed char trigger;
} LeverEffect;
void stage_lever_tick(char *obj)
{
    void object_destroy_and_unlink(void *);
    void stage_lever_spawn_trigger(SwitchObject *, int);
    extern int stage_lever_detect_nearby_player(void);

    LeverEffect *e = (LeverEffect *)obj;
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->active = 1;
        e->flags = 1039;
        e->fade = 1.0f;
        stage_lever_spawn_trigger((SwitchObject *)e, 0);
        stage_lever_spawn_trigger((SwitchObject *)e, 1);
        e->last = -1;
        e->middle = 0;
        e->first = 0;
        e->phase++;
        /* fall through */
    case 1:
        e->trigger = 0;
        e->phase++;
        /* fall through */
    case 2:
        if (e->trigger) {
            audio_send_indexed_command_pair(71, 0);
            actor_select_stage_animation((char *)e, 2);
            e->first = -1;
            e->angle = 0;
            e->amplitude = 30.0f;
            e->phase++;
        }
        break;
    case 3:
        e->rotation = (int)(math_sin_angle16(e->angle) * e->amplitude * 65536.0f / 360.0f);
        e->models[0]->angle = -(int)(math_sin_angle16(e->angle) * e->amplitude * 65536.0f / 360.0f);
        e->models[1]->angle = (int)(math_sin_angle16(e->angle) * e->amplitude * 65536.0f / 360.0f);
        switch (e->trigger) {
        case 1:
            e->angle -= 512;
            break;
        case 2:
            e->angle += 512;
            break;
        }
        e->amplitude -= 0.1f;
        if (e->amplitude < 10.0f)
            e->first = 0;
        if (e->amplitude < 0.0f) {
            audio_send_indexed_command_pair(72, 0);
            e->trigger = 0;
            e->phase = 1;
        }
        break;
    }
    if (stage_lever_detect_nearby_player()) {
        e->fade -= 0.02f;
        if (e->fade < 0.5f)
            e->fade = 0.5f;
    } else {
        e->fade += 0.02f;
        if (e->fade > 1.0f)
            e->fade = 1.0f;
    }
}
