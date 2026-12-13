/* @unit 0c043498-0c04434c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_select.h"

typedef SelectScreenModel Model;

typedef SelectScreenObject TaskObj;

typedef struct {
    char pad00[4];
    unsigned char sub[4];
    char pad08[10];
    short selected_variant;
    char pad14[0x26 - 0x14];
    signed char flag26;
} SelectState;

typedef struct {
    signed char mode;
    char pad01[2];
    signed char bits;
} ModeState;


typedef struct {
    char bytes[24];
} AnimRec;

typedef struct {
    char pad00[28];
    void **mesh;
} MeshEntry;
typedef struct {
    char pad00[16];
    MeshEntry entries[128];
} ModelBank;

extern SelectState scene_state;
extern unsigned char requested_player_mask;
extern unsigned char last_requesting_player_bit;
extern ModeState selection_team_rule;
extern signed char hidden_character_unlock_level;
extern GamePlayer player_table[];
extern ModelBank *common_model_bank;
extern int effect_model_bank;
#define effect_model_bank ((void *)effect_model_bank) /* this unit's view */
extern AnimRec select_pedestal_uv_scroll[];
extern TaskObj *select_portrait_card_slots[];
extern TaskObj *select_pedestal_slots[];
extern Vec3 select_pedestal_wave_vertices[];

extern int model_bank_get_part_count(int, void *);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, void *);
extern int model_bank_bind_object_parts(TaskObj *, int, void *);
extern void object_destroy_and_unlink(TaskObj *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern int mesh_stream_begin_edit(void *, void *);
extern int mesh_stream_next_record(void);
extern int mesh_stream_read_first_vector(Vec3 *);
extern int mesh_stream_write_first_vector(Vec3 *);
extern void mesh_shift_uv_with_wrap(void *, AnimRec *);
extern int rand(void);

void select_mode_banner_update(TaskObj *e)
{
    Model *m;
    int mode;
    float x2, z, z2;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->phase++;
    case 1:
        x2 = -237.81333923339844f;
        z = 10000.0f;
        z2 = z;
        switch (selection_team_rule.mode) {
        case 0:
            m = e->models[1];
            m->position.x = 0.0f;
            m->position.y = 142.18666076660156f;
            m->position.z = z2;
            m = e->models[2];
            m->position.x = x2;
            m->position.y = 143.21066284179688f;
            m->position.z = z2;
            break;
        case 1:
            m = e->models[1];
            m->position.x = 0.0f;
            m->position.y = 97.8133316040039f;
            m->position.z = z2;
            m = e->models[2];
            m->position.x = x2;
            m->position.y = 96.78933715820312f;
            m->position.z = z2;
            break;
        }
        mode = scene_state.sub[1];
        if (mode == 2 || mode == 9)
            break;
        e->timer = 60;
        e->phase++;
        break;
    case 2:
        if (--e->timer == 0) {
            e->flags = 1055;
            e->alpha = 1.0f;
            e->timer = 20;
            e->phase++;
        }
        if ((e->timer / 6) % 2) {
            m = e->models[1];
            m->active = 0;
        } else {
            m = e->models[1];
            m->active = 1;
        }
        break;
    case 3:
        e->alpha -= 0.05f;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_mode_banner_spawn(int value)
{
    TaskObj *e;
    Model *r;
    int i, last;
    if ((e = object_create_with_initializer(
             8, 0, model_bank_get_part_count(72, common_model_bank) + 1)) != 0) {
        e->update = select_mode_banner_update;
        e->player = -1;
        e->variant = value;
        e->position.x /= 320.0f;
        e->position.y /= 320.0f;
        e->position.z = -2.0f;
        e->scale.x = e->scale.y = 0.003125f;
        e->scale.z = 1.5625e-9f;
        e->flags = 31;
        e->priority = 33;
        r = e->models[0];
        if (scene_state.flag26 == 0)
            model_bank_bind_single_part(r, 0, 72, common_model_bank);
        else
            model_bank_bind_single_part(r, 0, 73, common_model_bank);
        r->active = 1;
        r->flags = 31;
        r->position.x = 0.0f;
        r->position.y = 120.0f;
        r->position.z = 0.0f;
        r->scale.x = 0.2275555580854416f;
        r->scale.y = 0.2275555580854416f;
        r->scale.z = 0.2275555580854416f;
        r = e->models[1];
        model_bank_bind_single_part(r, 1, 72, common_model_bank);
        r->active = 1;
        r->flags = 31;
        r->position.x = 0.0f;
        r->position.y = 142.18666076660156f;
        r->position.z = 10000.0f;
        r->scale.x = 0.2275555580854416f;
        r->scale.y = 0.2275555580854416f;
        r->scale.z = 0.2275555580854416f;
        for (i = 0; i < 4; i++) {
            if (last_requesting_player_bit & (1 << i))
                last = i;
        }
        r = e->models[2];
        model_bank_bind_single_part(r, 0, last + 55, common_model_bank);
        r->active = 1;
        r->flags = 31;
        r->position.x = -237.81333923339844f;
        r->position.y = 142.18666076660156f;
        r->position.z = 10000.0f;
        r->scale.x = 0.2275555580854416f;
        r->scale.y = 0.2275555580854416f;
        r->scale.z = 0.2275555580854416f;
    }
}

void select_pedestal_ring_update(TaskObj *e)
{
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->flags = 31;
        e->priority = 1;
        e->position.x = e->parent->position.x;
        e->position.z = e->parent->position.z;
        e->scale.x = 1.0f;
        e->scale.y = 0.0f;
        e->scale.z = 1.0f;
        e->phase++;
        break;
    case 1:
        if (scene_state.sub[1] == 3 && scene_state.sub[2] == 1 && scene_state.sub[3] == 1 &&
            scene_state.selected_variant == e->variant) {
            e->timer = 50;
            e->phase++;
        }
        break;
    case 2:
        e->scale.y += 0.02f;
        e->rot_y += 182;
        if (--e->timer == 0) {
            e->timer = 50;
            e->phase++;
        }
        break;
    case 3:
        e->scale.y -= 0.02f;
        e->rot_y += 182;
        if (--e->timer == 0) {
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_pedestal_wave_update(register TaskObj *e)
{
    Vec3 vertex;
    void **mesh;
    ModelBank *bank;
    MeshEntry *entries;
    int i, angle, idx;
    float x, z;
    switch (e->phase) {
    case 0: {
        signed char vis = 1;
        e->visible = vis;
    }
        e->flags = 543;
        {
            signed char pri = 1;
            e->priority = pri;
        }
        e->position.x = e->parent->position.x;
        e->position.z = e->parent->position.z;
        e->scale.x = 1.0f;
        e->scale.y = 1.0f;
        e->scale.z = 1.0f;
        e->color_r = e->color_g = e->color_b = 0.0f;
        entries = common_model_bank->entries;
        idx = 2 * e->variant + 88;
        entries += idx;
        mesh = entries->mesh;
        mesh_stream_begin_edit(*mesh, *mesh);
        for (i = 0; mesh_stream_next_record() == 0; i++) {
            mesh_stream_read_first_vector(&vertex);
            if (vertex.y > 1.0f)
                select_pedestal_wave_vertices[i] = vertex;
        }
        e->timer = 0;
        e->step = 0;
        e->phase++;
        break;
    case 1:
        e->timer += 546;
        e->step += 364;
        e->color_r = e->color_g = e->color_b = 0.5f + 0.3f * math_sin_angle16(e->step);
        idx = 2 * e->variant + 88;
        bank = common_model_bank;
        {
            MeshEntry *ep = &bank->entries[idx];
            mesh = ep->mesh;
        }
        mesh_stream_begin_edit(*mesh, *mesh);
        i = 0;
        for (; mesh_stream_next_record() == 0; i++) {
            mesh_stream_read_first_vector(&vertex);
            if (select_pedestal_wave_vertices[i].y > 10.0f) {
                x = select_pedestal_wave_vertices[i].x;
                z = select_pedestal_wave_vertices[i].z;
                if (x == 0.0f)
                    x = 0.000001f;
                if (z == 0.0f)
                    z = 0.000001f;
                {
                    unsigned short a = math_atan_angle16(x / z);
                    angle = a;
                }
                vertex.y =
                    select_pedestal_wave_vertices[i].y +
                    0.2f *
                        (select_pedestal_wave_vertices[i].y *
                         math_cos_angle16((int)((float)e->timer + (float)angle * 360.0f / 56.0f)));
                mesh_stream_write_first_vector(&vertex);
            }
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_pedestal_emblem_update(TaskObj *e)
{
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->flags = 31;
        e->priority = 1;
        e->models[0]->position.y += 200.0f;
        e->position.x = e->parent->position.x;
        e->position.y = e->parent->position.y + 500.0f;
        e->position.z = e->parent->position.z;
        e->scale.x = 1.0f;
        e->scale.y = 1.0f;
        e->scale.z = 1.0f;
        e->timer = 0;
        e->phase++;
        break;
    case 1:
        e->timer += 1092;
        e->position.y += 5.0f * math_sin_angle16(e->timer);
        if (scene_state.sub[1] == 3 && scene_state.sub[2] == 1 && scene_state.sub[3] == 1) {
            e->vel_y = 0.0f;
            e->accel_y = 1.0f;
            e->phase++;
        }
        break;
    case 2:
        e->position.y += e->vel_y;
        e->vel_y += e->accel_y;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_pedestal_controller_update(register TaskObj *e)
{
    TaskObj *child;
    switch (e->phase) {
    case 0:
        select_pedestal_slots[e->variant] = e;
        if ((child = object_create_with_initializer(
                 5, 0, model_bank_get_part_count(2 * e->variant + 87, common_model_bank))) != 0) {
            child->player = -1;
            child->update = select_pedestal_ring_update;
            child->parent = e;
            child->variant = e->variant;
            model_bank_bind_object_parts(child, 2 * e->variant + 87, common_model_bank);
        }
        if ((child = object_create_with_initializer(
                 5, 0, model_bank_get_part_count(2 * e->variant + 88, common_model_bank))) != 0) {
            child->player = -1;
            child->update = select_pedestal_wave_update;
            child->parent = e;
            child->variant = e->variant;
            model_bank_bind_object_parts(child, 2 * e->variant + 88, common_model_bank);
        }
        if ((child = object_create_with_initializer(
                 5, 0, model_bank_get_part_count(65, effect_model_bank))) != 0) {
            child->player = -1;
            child->update = select_pedestal_emblem_update;
            child->parent = e;
            child->variant = e->variant;
            model_bank_bind_object_parts(child, 65, effect_model_bank);
        }
        e->timer = 8;
        e->step = 0;
        e->phase++;
        break;
    case 1:
        if (--e->timer == 0) {
            e->timer = 8;
            switch (e->step) {
            case 0:
                e->step = 1;
                mesh_shift_uv_with_wrap(e->models[2]->anim, &select_pedestal_uv_scroll[0]);
                break;
            case 1:
                e->step = 2;
                mesh_shift_uv_with_wrap(e->models[2]->anim, &select_pedestal_uv_scroll[1]);
                break;
            case 2:
                e->step = 3;
                mesh_shift_uv_with_wrap(e->models[2]->anim, &select_pedestal_uv_scroll[2]);
                break;
            case 3:
                e->step = 0;
                mesh_shift_uv_with_wrap(e->models[2]->anim, &select_pedestal_uv_scroll[3]);
                break;
            }
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_portrait_frame_update(register TaskObj *e)
{
    int i, v;
    switch (e->phase) {
    case 0:
        e->visible = 0;
        if (scene_state.flag26 && e->variant == 0)
            model_bank_bind_object_parts(e, 86, common_model_bank);
        e->position.z += 2000.0f;
        e->models[0]->flags = 31;
        e->models[0]->scale.x = 1.0f;
        e->models[0]->scale.y = 1.0f;
        e->models[0]->scale.z = 1.0f;
        e->phase++;
        break;
    case 1:
        v = e->variant;
        if (v == 14 && hidden_character_unlock_level != 2)
            break;
        else if (v == 15 && hidden_character_unlock_level == 0)
            break;
        if (scene_state.sub[3] != 2)
            break;
        e->visible = 1;
        e->timer = 20;
        e->phase++;
        break;
    case 2:
        e->position.z -= 100.0f;
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 3:
        if (--e->timer == 0)
            e->phase++;
        break;
    case 4:
        e->timer = 0;
        e->step = 0;
        e->substate = 2;
        e->phase++;
        break;
    case 5: {
        switch (e->substate) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (requested_player_mask & (1 << i)) {
                    if (player_table[i].kind == e->variant) {
                        e->timer = 0;
                        e->step = 20;
                        e->substate = 1;
                    }
                }
            }
            break;
        case 1:
            e->timer += 1638;
            e->models[0]->scale.x = 1.0f + 0.5f * math_sin_angle16(e->timer);
            e->models[0]->scale.y = 1.0f + 0.5f * math_sin_angle16(e->timer);
            if (--e->step == 0)
                e->substate = 2;
            break;
        case 2:
            e->step = 1;
            for (i = 0; i < 4; i++) {
                if (requested_player_mask & (1 << i)) {
                    if (player_table[i].kind == e->variant)
                        e->step = 0;
                }
            }
            if (e->step)
                e->substate = 0;
            break;
        }
        if (scene_state.sub[3] != 2) {
            e->timer = 60;
            e->phase++;
        }
        break;
    }
    case 6:
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 7:
        e->position.z += 100.0f;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_idle_object_update(TaskObj *e)
{
    switch (e->phase) {
    case 0:
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void select_portrait_card_update(register TaskObj *e)
{
    Model *r;
    int i, v;
    switch (e->phase) {
    case 0:
        select_portrait_card_slots[e->variant] = e;
        e->visible = 0;
        e->position.z += 2000.0f;
        r = e->models[0];
        r->flags = 15;
        r = e->models[1];
        r->flags = 31;
        r->scale.x = 1.0f;
        r->scale.y = 1.0f;
        r->scale.z = 0.0f;
        r = e->models[2];
        r->flags = 527;
        r->active = 0;
        r->alpha = 0.0f;
        e->phase++;
        break;
    case 1:
        v = e->variant;
        if (v == 14 && hidden_character_unlock_level != 2)
            break;
        else if (v == 15 && hidden_character_unlock_level == 0)
            break;
        if (scene_state.sub[3] != 2)
            break;
        e->visible = 1;
        e->timer = 20;
        e->phase++;
        break;
    case 2:
        e->position.z -= 100.0f;
        r = e->models[1];
        r->scale.z -= 0.05f;
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 3:
        r = e->models[1];
        r->scale.z = r->scale.z + 0.05f;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 4:
        e->timer = 0;
        e->step = (int)((float)(rand() % 60) * 65536.0f / 360.0f);
        e->substate = (rand() % 1) + 5;
        e->phase++;
        break;
    case 5: {
        e->models[0]->rot_x = 0;
        for (i = 0; i < 4; i++) {
            if ((requested_player_mask & (1 << i)) || (selection_team_rule.bits & (1 << i))) {
                if (player_table[i].kind == e->variant)
                    e->models[0]->rot_x = 5461;
            }
        }
        e->timer += (int)((float)e->substate * 65536.0f / 360.0f);
        e->models[0]->position.y += 5.0f * math_sin_angle16(e->timer + e->step);
        if (scene_state.sub[1] == 1 && scene_state.sub[2] == 1 && scene_state.sub[3] == 2)
            break;
        else {
            e->counter = 60;
            e->phase++;
        }
        break;
    }
    case 6:
        e->timer += (int)((float)e->substate * 65536.0f / 360.0f);
        e->models[0]->position.y += 5.0f * math_sin_angle16(e->timer + e->step);
        if (--e->counter == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 7:
        e->position.z += 100.0f;
        r = e->models[1];
        r->scale.z += 0.2f;
        if (--e->timer == 0) {
            e->visible = 0;
            e->phase++;
        }
        break;
    case 8:
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
