/* @unit 0c0c224c-0c0c3a60 @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
#include "ps2_item.h"
#include "ps2_camera.h"
typedef struct {
    signed char alternate;
    char pad[14647];
} TimingPlayer;
typedef struct {
    signed char row;
    char pad[27];
} TimingModeRow;
typedef struct {
    signed char row;
    char pad[51];
} TimingItemRow;

extern TimingPlayer player_table_power_change[];
extern const TimingModeRow item_kind_owner_timing_rows[];
extern const TimingItemRow item_definition_timing_rows[];

typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[96];
    int i104;
    char pad108[24];
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3[0x15 - 3];
    signed char phase, b16, b17;
    char pad18;
    signed char b19;
    char pad1a;
    signed char b1b;
    short h1c, h1e;
    char pad20[4];
    short serial;
    char pad26[2];
    Vec3 position;
    int i34, i38, i3c;
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    void *matrix;
    signed char visible;
    char pada9;
    signed char baa, bab;
    short hac;
    char padae[6];
    Vec3 color;
    int nparts;
    Part *parts[8];
    char pade4[0x12a - 0xe4];
    short hm[3];
    char pad130;
    signed char b131, b132;
    char pad133[1052 - 0x133];
    unsigned char type;
    signed char b1053;
    char pad41e;
    signed char b41f;
    short h420;
    char pad422;
    signed char slot;
    signed char style;
    signed char b425;
};
extern char player_table_present[];
extern const signed char item_kind_pickup_timing_rows[];
extern float item_model_timing_rows[][16];
extern ItemInfo item_definitions[];
extern ItemStyle item_style_definitions[];
extern int actor_kind_column_lookup(Obj *, int);
extern void actor_apply_uniform_model_scale(Obj *, float);

void item_apply_owner_model_timing(Obj *self, Obj *owner)
{
    int v, k;
    float scale;
    if (!owner)
        return;
    k = v = self->variant;
    if (v == 8 && player_table_power_change[owner->id].alternate)
        k = 12;
    if (actor_kind_column_lookup(self, owner->type) != 0)
        scale = item_model_timing_rows[item_kind_owner_timing_rows[owner->type].row][k];
    else
        scale = item_model_timing_rows[item_definition_timing_rows[owner->type].row][k];
    actor_apply_uniform_model_scale(self, scale);
}

void item_apply_explicit_model_timing(Obj *self, unsigned char type)
{
    int v, k;
    float scale;
    k = v = self->variant;
    if (v == 8 && player_table_power_change[self->id].alternate)
        k = 12;
    if (actor_kind_column_lookup(self, (unsigned char)type) != 0)
        scale = item_model_timing_rows[(
            (const signed char *)
                item_kind_owner_timing_rows)[(unsigned short)type * (unsigned short)28]][k];
    else
        scale = item_model_timing_rows[(
            (const signed char *)
                item_definition_timing_rows)[(unsigned short)type * (unsigned short)52]][k];
    actor_apply_uniform_model_scale(self, scale);
}


void item_apply_pickup_timing(Obj *self, Obj *item)
{
    int v, k;
    float val;
    if (!item)
        return;
    k = v = self->variant;
    if (v == 8 && player_table_present[item->id * 14648 + 8])
        k = 12;
    if (actor_kind_column_lookup(self, item->type))
        val = item_model_timing_rows[item_kind_pickup_timing_rows[item->type * 28]][k];
    else
        val = item_model_timing_rows[item_definitions[item->type].row][k];
    actor_apply_uniform_model_scale(self, val);
}

void item_reset_parts_visibility(Obj *o)
{
    int i;
    if (o->type == 194 && o->variant)
        return;
    if (o->type == 198)
        return;
    for (i = 0; i < o->nparts; i++) {
        o->parts[i]->scale.x = o->parts[i]->scale.y = o->parts[i]->scale.z = 1.0f;
        switch (o->type) {
        case 195:
            if (i < item_style_definitions[o->style].parts)
                o->parts[i]->flag = 1;
            else
                o->parts[i]->flag = 0;
            break;
        case 76:
            if (i == 0)
                o->parts[i]->mask = 15;
            else
                o->parts[i]->mask = 47;
            if (i < item_definitions[o->type].parts)
                o->parts[i]->flag = 1;
            else
                o->parts[i]->flag = 0;
            break;
        case 102:
            if (i < item_definitions[o->type].parts)
                o->parts[i]->flag = 1;
            else
                o->parts[i]->flag = 0;
            if (o->b1053 == 4 || o->b1053 == 5 || o->b1053 == 7)
                o->parts[i]->flag = 1;
            break;
        default:
            if (i < item_definitions[o->type].parts)
                o->parts[i]->flag = 1;
            else
                o->parts[i]->flag = 0;
            break;
        }
    }
    if (o->type == 71) {
        o->parts[0]->i104 = 0;
        o->parts[1]->i104 = 0;
    }
    o->visible = 1;
}

typedef struct {
    signed char b0;
    signed char side;
    char pad2[10];
    float y;
    char pad16[4];
    float top;
    float bottom;
    char pad28[4];
} Contact;
extern ItemInfo item_definitions[];
extern ItemStyle item_style_definitions[];
extern ItemStylePicks item_style_anim_picks[];
extern char item_collision_configs[][12];
extern GamePlayer player_table[];
extern int collision_body_region_fetch(Obj *, Contact *);
extern int item_box_multipart_spawn(int, int, int, int, int, int, int);
extern int script_object_spawn(int, int, int, int, int);
extern int item_hand_attach_spawn(int, int, int, int, int);
extern int item_create_timed_variant(int, int, int, int, int);
extern int item_held_equip_spawn(int, int);
extern int item_variant_spawn(int, int, int, int, int);
extern int item_spawn_drop_actor(int, int, int, int, int);
extern int item_spawn_by_category(int, int, int, int, int);
extern int item_spawn_thrown(int, int, int, int, int, int);
extern void stage_slot_release_and_rotate_kind(Obj *, int);
extern void object_destroy_and_unlink(Obj *);
extern int item_spawn_from_definition(int, int, int, int, int);
extern void stage_slot_assign_actor(Obj *, int);
extern void collision_body_config_copy(Obj *, void *);
extern GameState game_state;
typedef struct Camera {
    char pad0[0x2ec];
    union {
        int full;
        unsigned short half;
    } angle;
    char pad2f0[760 - 0x2f0];
} Camera;
extern CameraSlot camera_slots[];
#define camera_slots ((Camera *)camera_slots) /* this unit's view */
extern void *collision_region_find_by_kind(Obj *, int);
extern int collision_body_rising(Obj *);
extern void player_sfx_play(int, int);
void item_apply_type_scale(Obj *o)
{
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    switch (o->type) {
    case 14:
        o->scale.y = 0.2f;
        break;
    case 38:
    case 39:
        o->scale.y = 0.33f;
        break;
    case 55:
        if (o->b1053 == 4 || o->b1053 == 5) {
            o->scale.x = o->scale.y = o->scale.z = 0.53f;
        }
        break;
    case 8:
        o->scale.x = o->scale.y = o->scale.z = 0.55f;
        break;
    case 9:
        o->scale.x = o->scale.y = o->scale.z = 0.75f;
        break;
    case 10:
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        break;
    case 201:
        if (o->b1053 == 4 || o->b1053 == 5 || o->b1053 == 6) {
            o->scale.x = o->scale.y = o->scale.z = 0.5f;
        }
        break;
    case 76:
        if (o->b1053 == 4 || o->b1053 == 5) {
            o->scale.x = o->scale.y = o->scale.z = 0.7f;
        }
        break;
    case 75:
        if (o->b1053 == 4 || o->b1053 == 5) {
            o->scale.x = o->scale.y = o->scale.z = 0.4f;
        } else {
            o->scale.x = o->scale.y = o->scale.z = 0.3f;
        }
        break;
    case 102:
        if (o->b1053 == 4 || o->b1053 == 5 || o->b1053 == 6 || o->b1053 == 7) {
            o->scale.x = o->scale.y = o->scale.z = 0.7f;
            o->parts[1]->mask = 31;
            o->parts[1]->scale.x = o->parts[1]->scale.z = 1.4f;
            o->parts[1]->scale.y = 1.2f;
        } else {
            o->parts[1]->mask = 15;
            o->parts[1]->scale.x = o->parts[1]->scale.z = 1.0f;
        }
        break;
    case 121:
        o->scale.x = o->scale.y = o->scale.z = 0.5f;
        break;
    case 100:
    case 115:
        if (o->b1053 == 4 || o->b1053 == 5) {
            o->scale.x = o->scale.y = o->scale.z = 0.6f;
        }
        break;
    case 7:
    case 45:
        if (o->b1053 == 7) {
            o->parts[0]->mask = 31;
            o->parts[0]->scale.y = 0.7f;
        } else {
            o->parts[0]->mask = 15;
            o->parts[0]->scale.y = 1.0f;
        }
        break;
    }
}

int item_owner_grip_lost(Obj *o)
{
    GamePlayer *pl = &player_table[o->id];
    if (pl->held_kind != o->type || pl->held_serial != o->serial || pl->action != 8)
        return 1;
    return 0;
}

int item_not_held_by_owner(Obj *o)
{
    GamePlayer *pl = &player_table[o->id];
    if (item_definitions[o->type].kind == 2)
        return 0;
    if (pl->held_kind != o->type || pl->held_serial != o->serial)
        return 1;
    return 0;
}

float contact_surface_height(Contact *c)
{
    float edge, h;
    switch (c->side) {
    case 0:
        edge = c->top;
        break;
    case 1:
        edge = c->bottom;
        break;
    case 2:
    default:
        edge = c->bottom;
        break;
    }
    h = c->y + edge;
    return h;
}

int item_query_ground_height(Obj *o, float *height)
{
    Contact c;
    if (collision_body_region_fetch(o, &c)) {
        *height = contact_surface_height(&c);
        return 1;
    }
    return 0;
}

int item_spawn_relay_seven_args(int a, int b, int c, int d, int e, int f, int g)
{
    return item_box_multipart_spawn(a, b, c, d, e, f, g);
}

int item_spawn_by_type(int id, int a, int b, int c, int d)
{
    ItemInfo *def = &item_definitions[id];
    if (def->model == -1)
        return 0;
    if (id == 78)
        return script_object_spawn(78, a, b, c, d);
    if (id == 54)
        return item_spawn_from_definition(54, a, b, c, d);
    if (id == 70)
        return item_hand_attach_spawn(70, a, b, c, d);
    if (id == 194)
        return item_spawn_relay_seven_args(198, 30, 7, 0, c, -1, 0);
    if (id == 8 || id == 9 || id == 10)
        return item_create_timed_variant(id, a, b, c, d);
    if (def->kind == 2)
        return item_held_equip_spawn(id, 0);
    if (def->kind == 3)
        return item_variant_spawn(id, a, b, c, d);
    if (def->kind == 4)
        return item_spawn_drop_actor(id, a, b, c, d);
    if (def->kind == 0 || def->kind == 1)
        return item_spawn_by_category(id, a, b, c, d);
    if (def->kind == 9)
        return item_spawn_thrown(id, a, 2, c, -1, 0);
    return 0;
}

void item_release_slot_and_free(Obj *o)
{
    if (o->slot != -1)
        stage_slot_release_and_rotate_kind(o, o->slot);
    object_destroy_and_unlink(o);
}

void item_assign_slot(Obj *o, int slot)
{
    o->slot = slot;
    if (o->slot != -1)
        stage_slot_assign_actor(o, slot);
}

int item_apply_model_and_clear_masks(Obj *o, signed char index)
{
    if (o->active == 9) {
        switch (o->type) {
        case 195:
            if (index == 0)
                index = item_style_definitions[o->style].pick[0];
            else if (o->b41f == 2 || o->b41f == 3)
                index = item_style_definitions[o->style].pick[2];
            else
                index = item_style_definitions[o->style].pick[1];
            break;
        case 200:
            if (index == 0)
                index = item_style_anim_picks[o->style].pick[0];
            else
                index = item_style_anim_picks[o->style].pick[1];
            break;
        }
        collision_body_config_copy(o, item_collision_configs[index]);
        o->hm[0] &= ~(1 << o->id);
        if (o->b1053 == 4 || o->b1053 == 5 || o->b1053 == 7 || o->b1053 == 8)
            o->hm[2] &= ~(1 << o->id);
    } else {
        collision_body_config_copy(o, item_collision_configs[index]);
        o->hm[0] &= ~(1 << o->id);
    }
    o->b131 = o->b132 = 0;
    return 0;
}

void item_refresh_interaction_flags(Obj *o)
{
    int b;
    if (o->type != 204) {
        b = o->b1053;
        if (b == 4 || b == 5 || b == 7)
            goto off;
        if ((b == 0 || b == 1) && o->b1b == 3)
            goto off;
    }
    if (o->type == 194 && o->variant) {
        o->baa = 1;
        o->bab = 1;
        return;
    }
    if (o->type == 198) {
        if (o->b19 & 1)
            o->baa = 2;
        else
            o->baa = 3;
        o->bab = 1;
        return;
    }
    if (item_definitions[o->type].layer != -1) {
        o->baa = 1;
        o->bab = item_definitions[o->type].layer;
    } else {
    off:
        o->baa = 0;
    }
}

int item_surface_contact_kind(Obj *o)
{
    if (game_state.stage == 0 && game_state.position_set == 1) {
        if (o->position.y <= 1000.0f) {
            o->position.y = 1000.0f;
            return 1;
        }
    } else {
        if (collision_region_find_by_kind(o, 2))
            return 2;
        if (collision_body_rising(o))
            return 1;
    }
    return 0;
}

void item_enter_state(Obj *o, signed char state, signed char owner)
{
    signed char prev;
    if (!o)
        return;
    o->phase = 0;
    o->b16 = 0;
    o->b17 = 0;
    o->b1053 = state;
    switch (o->type) {
    case 196:
        if (o->b1053 == 6)
            o->b1053 = 2;
        o->id = owner;
        return;
    case 12:
        player_sfx_play(o->id, 67);
        break;
    case 41:
        if (o->b1053 == 5) {
            o->hac = 543;
            o->color.x = o->color.y = o->color.z = 1.0f;
        } else
            o->hac = 31;
        break;
    }
    item_reset_parts_visibility(o);
    item_refresh_interaction_flags(o);
    switch (state) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        switch (o->type) {
        case 194:
            o->i3c = 0;
            o->i34 = 0;
            if (o->variant == 0)
                o->i38 = (camera_slots[0].angle.half + 0x8000) & 0xffff;
            else
                o->i38 = camera_slots[0].angle.full;
            break;
        default:
            o->i3c = 0;
            o->i34 = 0;
            break;
        }
        o->matrix = 0;
        break;
    case 4:
        o->id = owner;
        o->baa = 0;
        if (o->type == 195 || o->type == 200)
            o->h420 = item_definitions[o->type].life;
        break;
    case 5:
        o->id = owner;
        o->baa = 0;
        break;
    case 6:
        prev = o->id;
        if (prev != -1 && player_table[prev].held_kind == o->type &&
            player_table[prev].held_serial == o->serial) {
            player_table[o->id].b372e = 1;
            player_table[o->id].held_kind = 0;
        }
        o->matrix = 0;
        o->position = player_table[o->id].position;
        o->position.y += 180.0f;
        o->b425++;
        if (o->type == 41)
            player_sfx_play(o->id, 98);
        break;
    case 7:
    case 8:
        o->id = owner;
        break;
    case 9:
    case 10:
    case 11:
        prev = o->id;
        if (prev != -1 && player_table[prev].held_kind == o->type &&
            player_table[prev].held_serial == o->serial) {
            player_table[o->id].b372e = 1;
            player_table[o->id].held_kind = 0;
        }
        o->id = owner;
        o->hm[0] = 0;
        o->hm[1] = 0;
        o->hm[2] = 0;
        o->matrix = 0;
        if (o->type == 13)
            player_sfx_play(o->id, 70);
        break;
    }
}

void item_enter_state_seven(Obj *o, signed char owner, signed char variant)
{
    if (o && o->active == 9) {
        o->phase = 0;
        o->b16 = 0;
        o->h1c = 0;
        o->h1e = 0;
        o->b1053 = 7;
        o->b41f = variant;
        o->id = owner;
        item_reset_parts_visibility(o);
        item_refresh_interaction_flags(o);
    }
}

void item_enter_state_eight(Obj *o, signed char owner, signed char variant)
{
    if (o && o->active == 9) {
        o->phase = 0;
        o->b16 = 0;
        o->h1c = 0;
        o->h1e = 0;
        o->b1053 = 8;
        o->b41f = variant;
        o->id = owner;
        item_reset_parts_visibility(o);
        item_refresh_interaction_flags(o);
    }
}

typedef struct {
    char pad0[0x41c];
    unsigned char id;
    signed char state;
    char pad41e[4];
    signed char mask;
    char pad423[1];
    signed char sub;
} ItemObj;

typedef struct {
    char pad0[1];
    signed char slot;
    signed char team;
    char pad3[0x371e];
    unsigned char anim;
} PlayerObj;

extern ItemInfo item_definitions[];
extern ItemStyle item_style_definitions[];
extern short item_group_team_masks[];

int item_check_player_interaction(ItemObj *p, signed char mode, PlayerObj *player)
{
    if (!p)
        return 0;
    if (!((p->id != 195 && (item_definitions[p->id].flags & (1 << mode)) == (1 << mode)) ||
          (p->id == 195 && (item_style_definitions[p->sub].flags & (1 << mode)) == (1 << mode))))
        return 0;
    switch (mode) {
    case 0:
        if (p->state == 2) {
            if (p->mask & (1 << player->slot)) {
                if (item_group_team_masks[item_definitions[p->id].group] & (1 << player->team)) {
                    if (item_definitions[p->id].kind == 0 || item_definitions[p->id].kind == 1)
                        return 1;
                }
            }
        }
        break;
    case 1:
        if (p->state == 5) {
            if (!(player->anim == 15 || player->anim == 37))
                return 1;
        }
        break;
    case 2:
        if (p->state == 2) {
            if (p->mask & (1 << player->slot))
                return 1;
            if ((p->id != 195 &&
                 (item_group_team_masks[item_definitions[p->id].group] & (1 << player->team))) ||
                (p->id == 195 && (item_group_team_masks[item_style_definitions[p->sub].kind] &
                                  (1 << player->team))))
                return 1;
        }
        break;
    case 3:
        if (p->state == 2) {
            if (p->mask & (1 << player->slot))
                return 1;
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

typedef struct Node Node;
struct Node {
    char pad0;
    signed char id;
    signed char variant;
    char pad3[9];
    Node *next;
    char pad10[0x1a - 0x10];
    signed char b1a;
    char pad1b[0x28 - 0x1b];
    Vec3 position;
    char pad34[0xa4 - 0x34];
    void *matrix;
    char pada8[0x131 - 0xa8];
    signed char b131;
    char pad132[0x404 - 0x132];
    int i404;
    char pad408[0x41c - 0x408];
    unsigned char type;
    signed char state;
    char pad41e[4];
    signed char mask;
    char pad423;
    signed char style;
};
typedef struct {
    char pad0;
    signed char slot;
    signed char team;
    char pad3[17];
    signed char b20;
    char pad15[0x28 - 0x15];
    Vec3 position;
    char pad34[0x3715 - 0x34];
    signed char b3715;
    char pad3716[6];
    signed char b371c;
    signed char b371d;
    char pad371e[0x3768 - 0x371e];
    Node *target;
} Seeker;
extern GameObject *item_object_list_head[];
#define item_object_list_head ((Node **)item_object_list_head) /* this unit's view */
extern int collision_body_lower_extent_get(Node *, float *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, void *);
extern float vector3_length(Vec3 *);
extern float _builtin_sqrtf(float);
extern float _builtin_fabsf(float);
#define sqrtf _builtin_sqrtf
#define fabsf _builtin_fabsf

int item_check_state8_team_mask(Seeker *pl, Node *it)
{
    int t;
    unsigned char u;
    ItemInfo *defs = item_definitions;
    if (defs[it->type].kind == 0) {
        if (it->state == 8) {
            if ((t = it->type) == 195 &&
                (item_group_team_masks[item_style_definitions[it->style].f8] & (1 << pl->team)))
                return 1;
            if (t == 195 && pl->b371c)
                return 1;
            else if ((u = it->type) != 195) {
                defs += u;
                if (item_group_team_masks[defs->b14] & (1 << pl->team))
                    return 1;
            }
        }
    }
    return 0;
}

void item_select_player_pickup_target(Seeker *pl)
{
    Node *it, *found;
    int mode, kind;
    float best, d, len, x, z;
    float y0, y8, y12, y16, y20;
    Vec3 pos, v;
    mode = 0;
    if (pl->b20) {
        for (it = item_object_list_head[0]; it; it = it->next)
            it->mask &= ~(1 << pl->slot);
        pl->target = 0;
        return;
    }
    best = 99999.0f;
    found = 0;
    it = item_object_list_head[0];
    while (it) {
        if ((kind = item_definitions[it->type].kind) != 6 && kind != 4) {
            if (it->state == 2) {
                if (mode == 0) {
                    pos = it->position;
                    if (it->matrix) {
                        matrix_extract_translation_vec3(it->matrix, &pos);
                        v = it->position;
                        vec3_transform_point_with_matrix(&v, it->matrix);
                        pos.x += v.x;
                        pos.y += v.y;
                        pos.z += v.z;
                    }
                    v.x = pos.x - pl->position.x;
                    v.y = pos.y - pl->position.y;
                    v.z = pos.z - pl->position.z;
                    switch (it->type) {
                    default:
                        if (collision_body_rising((Obj *)pl)) {
                            if (collision_body_lower_extent_get(it, &y0)) {
                                if (fabsf(y0 - pl->position.y) < 90.0f) {
                                    d = sqrtf(v.x * v.x + v.z * v.z);
                                    if (d < 200.0f) {
                                        if (d < best) {
                                            best = d;
                                            found = it;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    case 194:
                        if (it->variant) {
                            if (!it->b1a) {
                                if (it->id != pl->slot)
                                    break;
                            } else if (it->id == 0 || it->id == 1) {
                                if (pl->slot == 2 || pl->slot == 3)
                                    break;
                            } else {
                                if (pl->slot == 0 || pl->slot == 1)
                                    break;
                            }
                        }
                        if (pl->b371d == 4) {
                            d = sqrtf(v.x * v.x + v.z * v.z);
                            if (d < 150.0f) {
                                if (fabsf(it->position.y - pl->position.y) < 100.0f) {
                                    if (d < best) {
                                        best = d;
                                        found = it;
                                    }
                                }
                            }
                        } else {
                            if (collision_body_rising((Obj *)pl)) {
                                if (collision_body_lower_extent_get(it, &y0)) {
                                    if (fabsf(y0 - pl->position.y) < 90.0f) {
                                        d = sqrtf(v.x * v.x + v.z * v.z);
                                        if (d < 200.0f) {
                                            d = 1.0f;
                                            if (d < best) {
                                                best = d;
                                                found = it;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    case 196:
                        if (pl->b3715 == 30)
                            break;
                        if (collision_body_rising((Obj *)pl)) {
                            len = sqrtf(v.x * v.x + v.z * v.z);
                            switch (it->variant) {
                            case 0:
                            case 1:
                            case 2:
                                if (len < 250.0f) {
                                    if (fabsf(pos.y - pl->position.y) < 90.0f) {
                                        best = len;
                                        found = it;
                                        mode = 1;
                                    }
                                }
                                break;
                            case 3:
                                if (len < 400.0f) {
                                    if (collision_body_lower_extent_get(it, &y0)) {
                                        if (fabsf(y0 - pl->position.y) < 200.0f) {
                                            best = len;
                                            found = it;
                                            mode = 1;
                                        }
                                    }
                                }
                                break;
                            case 4:
                                if (len < 250.0f) {
                                    if (fabsf(pos.y - pl->position.y) < 200.0f) {
                                        best = len;
                                        found = it;
                                        mode = 1;
                                    }
                                }
                                break;
                            }
                        }
                        break;
                    case 200:
                        if (pl->b3715 == 30)
                            break;
                        if (it->style != 4) {
                            if (collision_body_rising((Obj *)pl))
                                d = 120.0f;
                            else
                                d = 170.0f;
                        } else {
                            if (collision_body_rising((Obj *)pl))
                                d = 200.0f;
                            else
                                d = 250.0f;
                        }
                        len = sqrtf(v.x * v.x + v.z * v.z);
                        if (len < d) {
                            if (item_query_ground_height((Obj *)it, &y20)) {
                                if (collision_body_lower_extent_get(it, &y16)) {
                                    if (item_query_ground_height((Obj *)pl, &y12)) {
                                        y12 += -50.0f;
                                        if (collision_body_lower_extent_get((Node *)pl, &y8)) {
                                            y8 += 50.0f;
                                            if (!(y16 > y8)) {
                                                if (!(y20 < y12)) {
                                                    best = len;
                                                    found = it;
                                                    mode = 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    case 203:
                        d = sqrtf(v.x * v.x + v.z * v.z);
                        if (d < 250.0f) {
                            if (fabsf(pos.y - pl->position.y) < 280.0f) {
                                if (d < best) {
                                    best = d;
                                    found = it;
                                }
                            }
                        }
                        break;
                    case 199:
                    case 204:
                        if (pl->b3715 == 30)
                            break;
                        if (collision_body_rising((Obj *)pl)) {
                            len = sqrtf(v.x * v.x + v.z * v.z);
                            if (len < 300.0f) {
                                if (fabsf(pos.y - pl->position.y) < 120.0f) {
                                    best = len;
                                    found = it;
                                    mode = 1;
                                }
                            }
                        }
                        break;
                    case 202:
                        if (collision_body_rising((Obj *)pl)) {
                            if (fabsf(it->position.y - pl->position.y + -150.0f) < 90.0f) {
                                d = sqrtf(v.x * v.x + v.z * v.z);
                                if (d < 80.0f) {
                                    if (d < best) {
                                        best = d;
                                        found = it;
                                    }
                                }
                            }
                        }
                        break;
                    case 205:
                        if (collision_body_rising((Obj *)pl)) {
                            if (fabsf(it->position.y - pl->position.y) < 90.0f) {
                                d = sqrtf(v.x * v.x + v.z * v.z);
                                if (d < 100.0f) {
                                    if (d < best) {
                                        best = d;
                                        found = it;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            } else if (it->state == 8 && !it->b131 && !it->i404) {
                pos = it->position;
                if (it->matrix) {
                    matrix_extract_translation_vec3(it->matrix, &pos);
                    v = it->position;
                    vec3_transform_point_with_matrix(&v, it->matrix);
                    pos.x += v.x;
                    pos.y += v.y;
                    pos.z += v.z;
                }
                v.x = pos.x - pl->position.x;
                v.y = pos.y - pl->position.y;
                v.z = pos.z - pl->position.z;
                d = vector3_length(&v);
                if (d < 400.0f) {
                    best = d;
                    found = it;
                    mode = 2;
                }
            }
        }
        it->mask &= ~(1 << pl->slot);
        if (mode == 2)
            it = 0;
        else
            it = it->next;
    }
    if (found)
        found->mask |= 1 << pl->slot;
    pl->target = found;
}
