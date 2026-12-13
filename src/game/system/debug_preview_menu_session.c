/* @unit 0c1717bc-0c17594c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_menu.h"
typedef struct {
    char pad0[144];
    float speed;
} PlayerAnim;
typedef struct {
    signed char value;
    char pad1[3];
    int timer;
} PlayerEffect;
typedef struct {
    char pad0[2];
    signed char state;
    char pad3[25];
    unsigned short field1c;
    char pad1e[10];
    float position[3];
    char pad34[4];
    int heading;
    char pad3c[4];
    float scale, scale_y, scale_z;
    char pad4c[0xa8 - 0x4c];
    signed char active_a8;
    char pada9[0x100 - 0xa9];
    signed char *shadow;
    char pad104[0x10c - 0x104];
    signed char *outline;
    char pad110[0x118 - 0x110];
    PlayerAnim *anim, *anim2;
    char pad120[0x124 - 0x120];
    signed char active_124;
    char pad125[0x160 - 0x125];
    float view_distance;
    char pad164[0x445 - 0x164];
    signed char option[3];
    char pad448[0x450 - 0x448];
    int limit0[2], limit1[2], limit2[2];
    char pad468[0x2bc8 - 0x468];
    signed char body[2][5][144];
    signed char face[2][5][144];
    char pad3708[0x3714 - 0x3708];
    signed char present;
    char pad3715[0x371a - 0x3715];
    signed char form;
    char pad371b[0x371e - 0x371b];
    signed char slot;
    char pad371f[0x386c - 0x371f];
    PlayerEffect effects[6];
    char pad389c[0x3938 - 0x389c];
} PlayerEntry;

typedef struct {
    signed char state18, state19, state20, state21, state22, state23;
} PlayerExtras;

typedef struct {
    signed char state0, state1, state2, state3, state4, state5;
    signed char state6, state7, state8, state9, state10, state11;
    char pad0c[5];
    signed char state17;
    PlayerExtras extras;
    float scale_x, scale_y, position[3];
    char pad2c[12];
    int field38;
    signed char flag0;
    signed char flag1;
    char pad3e[6];
    signed char flag8, flag9;
    char pad46[14];
    unsigned short field54;
    char pad56[2];
} PlayerDisplay;
extern PlayerEntry player_table[];
extern PlayerDisplay debug_player_records[];
typedef struct {
    unsigned char view, option1;
    signed char option2, option3, option4, option5, option6, option7, option8, option9;
    char pad0a[0x2e46 - 10];
    signed char b2e46;
} DebugSettings;
extern DebugSettings debug_menu_settings;
extern void anim_channel_start_animation(void *, int, int, int, int);
extern int anim_channels_update_playback(void *);
/* ---- debug menu voice-bank reload and stage resource loading (new) ---- */
#define VoiceSettings VoiceSettings_s0
typedef struct {
    char pad0[0x3f];
    signed char stage;
} VoiceSettings;
extern signed char current_stage;
extern VoiceSettings game_state;
extern void player_resource_release_all_char(void);
extern void player_character_archives_sync_all(void);
extern void sound_load_primary_voice_banks(int stage, int p1, int p2, int p3, int p4);
extern void resource_release_stage_model_bank(void);
extern void resource_load_stage_model_bank(int voice);
extern void resource_load_bank_by_id(int voice);
extern void resource_release_transient_banks(void);
extern void resource_scene_bank_dispatch(int voice);
void debug_view_apply_preset(void);

void debug_menu_reload_voice_banks(void)
{
    player_resource_release_all_char();
    player_character_archives_sync_all();
    sound_load_primary_voice_banks(current_stage, player_table[0].state, player_table[1].state,
                                   player_table[2].state, player_table[3].state);
}

void debug_menu_load_stage_voices(void)
{
    DebugSettings *sequence = &debug_menu_settings;
    VoiceSettings *settings;

    switch (sequence->option7) {
    case 0:
        resource_release_stage_model_bank();
        resource_release_transient_banks();
        settings = &game_state;
        switch (settings->stage) {
        default:
            sequence->view = 0;
            debug_view_apply_preset();
            if (settings->stage <= 9)
                resource_load_stage_model_bank(settings->stage);
            break;
        case 10:
            resource_load_bank_by_id(2);
            break;
        case 11:
            resource_load_bank_by_id(20);
            break;
        case 12:
            sequence->view = 6;
            debug_view_apply_preset();
            resource_load_bank_by_id(37);
            break;
        case 13:
            sequence->view = 6;
            debug_view_apply_preset();
            resource_load_bank_by_id(38);
            break;
        case 14:
            sequence->view = 6;
            debug_view_apply_preset();
            resource_load_bank_by_id(7);
            break;
        }
        break;
    case 1:
        resource_scene_bank_dispatch(21);
        break;
    }
}
#undef VoiceSettings
/* ---- debug_preview_object_setup ---- */
#define PositionSet PositionSet_s1
#define HeadingSet HeadingSet_s1
#define Part Part_s1
#define Attachment Attachment_s1
#define Obj Obj_s1
#define EditorRecord EditorRecord_s1
typedef struct {
    Vec3 p[4];
} PositionSet;
typedef struct {
    int angle[4];
} HeadingSet;
typedef struct {
    signed char visible;
    char pad1[107];
    Vec3 position;
    Ang3 angle;
    char pad132[4];
    float alpha;
} Part;
typedef struct {
    char pad0[136];
    float weight;
} Attachment;
typedef struct Obj Obj;
struct Obj {
    char pad0[2];
    signed char mode;
    char pad3;
    void (*callback)(Obj *);
    char pad8[32];
    Vec3 position;
    Ang3 angle;
    char pad64[104];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[20];
    int attachment_count;
    Attachment *attachments[8];
    char pad312[740];
    signed char model;
};
typedef struct {
    char pad0;
    signed char kind;
    char pad2[3];
    signed char anim;
    char pad6;
    unsigned char anim_frame;
    char pad8[6];
    short model;
    signed char part;
    char pad17[39];
    Obj *object;
    char pad60[28];
} EditorRecord;
#define debug_player_records ((EditorRecord_s1 *)debug_player_records)
extern PositionSet debug_preview_normal_positions;
extern PositionSet debug_preview_special_positions;
extern HeadingSet debug_preview_headings;
extern signed char debug_preview_offset_clear;
extern int effect_model_bank, banner_model_bank, hud_model_bank, aux_model_bank, common_model_bank,
    pause_menu_model_bank;
extern int player_model_banks_b[][2];
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern Obj *object_create_with_attachment(int kind, int flags, int count, int animations);
void debug_preview_apply_position(Obj *o, signed char index);
void debug_preview_apply_heading(Obj *o, signed char index);
void debug_preview_object_tick(Obj *obj);
Obj *debug_preview_object_spawn(signed char index, signed char mode);
void debug_preview_request_release(signed char index);

void debug_preview_apply_position(Obj *o, signed char index)
{
    PositionSet normal;
    PositionSet special;
    EditorRecord *record = &debug_player_records[index];
    normal = debug_preview_normal_positions;
    special = debug_preview_special_positions;
    switch (record->kind) {
    default:
        o->position = normal.p[index];
        break;
    case 6:
    case 7:
    case 8:
        o->position = special.p[index];
        break;
    }
}

void debug_preview_apply_heading(Obj *o, signed char index)
{
    HeadingSet heading;
    int *angle = (int *)(&heading);
    heading = debug_preview_headings;
    o->angle.y = angle[index];
    o->angle.x = 0;
    o->angle.z = 0;
}

void debug_preview_object_tick(Obj *obj)
{
    switch (obj->mode) {
    case 0:
        break;
    case 1:
        anim_channels_update_playback(obj);
        break;
    case 2:
        object_destroy_and_unlink(obj);
        break;
    }
}

Obj *debug_preview_object_spawn(signed char index, signed char mode)
{
    EditorRecord *record = &debug_player_records[index];
    int model = record->model;
    int bank;
    int player_bank;
    int count;
    int i;
    int off;
    Obj *object;
    Part *first;
    switch (bank = aux_model_bank, mode) {
    case 0:
        switch (record->kind) {
        case 0:
            count = model_bank_get_part_count(model, bank);
            if ((object = object_create_with_initializer(9, 0, count)) == 0)
                return 0;
            model_bank_bind_object_parts(object, model, aux_model_bank);
            object->callback = debug_preview_object_tick;
            object->mask = 31;
            object->priority = 33;
            object->visible = 1;
            object->mode = mode;
            if (record->part != (-1)) {
                for (i = 0, off = 0; i < count; ++i, off += 4)
                    (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                object->parts[record->part]->visible = 1;
            }
            if (debug_preview_offset_clear) {
                first = object->parts[0];
                first->position.x = (first->position.y = (first->position.z = 0.0f));
                first = object->parts[0];
                first->angle.z = 0;
                first->angle.y = 0;
                first->angle.x = 0;
            }
            object->model = model;
            return object;
            break;
        case 1:
            count = model_bank_get_part_count(model, effect_model_bank);
            if ((object = object_create_with_initializer(5, 0, count)) == 0)
                return (Obj *)0;
            model_bank_bind_object_parts(object, model, effect_model_bank);
            object->callback = debug_preview_object_tick;
            object->mask = 31;
            object->priority = 33;
            object->visible = 1;
            object->mode = mode;
            if (record->part != (-1)) {
                for (i = 0, off = 0; i < count; ++i, off = off + 4)
                    (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                object->parts[record->part]->visible = 1;
            }
            return object;
        case 2:
            if ((player_table[index].state == 12) || (player_table[index].state == 13))
                player_bank = player_model_banks_b[index][0];
            else
                player_bank = player_effect_model_banks[index];
            count = model_bank_get_part_count(model, player_bank);
            if ((object = object_create_with_initializer(5, 0, count)) == 0)
                return 0;
            model_bank_bind_object_parts(object, model, player_bank);
            object->callback = debug_preview_object_tick;
            object->mask = 31;
            object->priority = 33;
            object->visible = 1;
            object->mode = mode;
            if (record->part != (-1)) {
                for (i = 0, off = 0; i < count; ++i, off = off + 4)
                    (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                object->parts[record->part]->visible = 1;
            }
            return object;
            break;
        case 3:
            count = model_bank_get_part_count(model, banner_model_bank);
            if ((object = object_create_with_initializer(5, 0, count)) == 0)
                return 0;
            model_bank_bind_object_parts(object, model, banner_model_bank);
            object->callback = debug_preview_object_tick;
            object->mask = 31;
            object->priority = 33;
            object->visible = 1;
            object->mode = mode;
            if (record->part != (-1)) {
                i = 0;
                for (off = 0; i < count; ++i, off = off + 4)
                    (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                goto show_part_4;
            }
            goto return_preview;
        case 4:
        case 6:
        case 7:
            count = model_bank_get_part_count(model, common_model_bank);
            if ((object = object_create_with_initializer(5, 0, count)) != 0) {
                model_bank_bind_object_parts(object, model, common_model_bank);
                object->callback = debug_preview_object_tick;
                object->mask = 31;
                object->priority = 33;
                object->visible = 1;
                object->mode = mode;
                if (record->part != (-1)) {
                    i = 0;
                    for (off = 0; i < count; ++i, off = off + 4)
                        (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                show_part_4:
                    object->parts[record->part]->visible = 1;
                }
                return object;
                break;
            }
            return 0;
        case 5:
            count = model_bank_get_part_count(model, hud_model_bank);
            if ((object = object_create_with_initializer(5, 0, count)) == 0)
                return 0;
            model_bank_bind_object_parts(object, model, hud_model_bank);
            object->callback = debug_preview_object_tick;
            object->mask = 31;
            object->priority = 33;
            object->visible = 1;
            object->mode = mode;
            if (record->part != (-1)) {
                i = 0;
                for (off = 0; i < count; ++i, off = off + 4)
                    (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                goto show_part_8;
            }
            goto return_preview;
        case 8:
            count = model_bank_get_part_count(model, pause_menu_model_bank);
            if ((object = object_create_with_initializer(5, 0, count)) != 0) {
                model_bank_bind_object_parts(object, model, pause_menu_model_bank);
                object->callback = debug_preview_object_tick;
                object->mask = 31;
                object->priority = 33;
                object->visible = 1;
                object->mode = mode;
                if (record->part != (-1)) {
                    i = 0;
                    for (off = 0; i < count; ++i, off = off + 4)
                        (*((Part **)(((char *)(&object->parts[0])) + off)))->visible = 0;
                show_part_8:
                    object->parts[record->part]->visible = 1;
                }
            return_preview:
                return object;
            }
            return (Obj *)0;
        default:
            return 0;
        }

    case 1:
        count = model_bank_get_part_count(model, bank);
        if ((object = object_create_with_attachment(5, 0, count, 1)) == 0)
            return 0;
        model_bank_bind_object_parts(object, model, aux_model_bank);
        object->callback = debug_preview_object_tick;
        object->mask = 31;
        object->priority = 33;
        for (i = 0; i < object->attachment_count; ++i)
            object->attachments[i]->weight = 1.0f;
        object->visible = 1;
        object->mode = mode;
        anim_channel_start_animation(object, 0, record->anim, 7, record->anim_frame);
        return object;
    }
    return (Obj *)0;
}

void debug_preview_request_release(signed char index)
{
    EditorRecord *record = &debug_player_records[index];
    if (record->object) {
        record->object->mode = 2;
        record->object = 0;
    }
}
#undef debug_player_records
#undef PositionSet
#undef HeadingSet
#undef Part
#undef Attachment
#undef Obj
#undef EditorRecord
/* ---- game_c171f0c: preview object joint attach ---- */
#define Rotation Rotation_s2
#define Object Object_s2
#define Player Player_s2
#define Record Record_s2
typedef Ang3 Rotation;
typedef struct Object {
    char pad0[40];
    Vec3 pos;
    Rotation angle;
    Vec3 scale;
    char pad76[88];
    Vec3 *joint;
} Object;
typedef struct {
    char pad0[168];
    signed char active;
    char pad169[27];
    Object *parts[16];
    char pad260[14388];
} Player;
typedef struct {
    char pad0[11];
    signed char part, player;
    char pad13[11];
    float scale;
    char pad28[4];
    Vec3 pos;
    Rotation angle;
    Object *object;
    char pad60[28];
} Record;
#define debug_player_records ((Record_s2 *)debug_player_records)
#define player_table ((Player *)player_table)
extern signed char debug_preview_part_joints[];
void debug_preview_attach_object_joint(signed char index)
{
    Record *p = &debug_player_records[index];
    if (p->object) {
        if (p->part) {
            if (player_table[p->player].active) {
                if (debug_preview_part_joints[p->part] == 4)
                    p->object->joint = &player_table[p->player].parts[4]->pos;
                else if (debug_preview_part_joints[p->part] == 8)
                    p->object->joint = &player_table[p->player].parts[8]->pos;
                else if (debug_preview_part_joints[p->part] == 12)
                    p->object->joint = &player_table[p->player].parts[12]->pos;
                else
                    p->object->joint =
                        &player_table[p->player].parts[debug_preview_part_joints[p->part]]->pos;
            }
        } else
            p->object->joint = 0;
        p->object->pos.x = p->pos.x;
        p->object->pos.y = p->pos.y;
        p->object->pos.z = p->pos.z;
        p->object->angle.x = p->angle.x;
        p->object->angle.y = p->angle.y;
        p->object->angle.z = p->angle.z;
        p->object->scale.x = p->scale;
        p->object->scale.y = p->scale;
        p->object->scale.z = p->scale;
    }
}
#undef player_table
#undef debug_player_records
#undef Rotation
#undef Object
#undef Player
#undef Record
/* ---- game_c172030: preview player animations ---- */
#define Model Model_s3
#define Player Player_s3
#define Record Record_s3
typedef struct Model {
    signed char active;
    char pad01[0x94 - 1];
    float first, second, third, fourth;
} Model;

typedef struct Player {
    char pad00[0xc4];
    Model *models[23];
    char pad120[0x445 - 0x120];
    signed char dirty0, dirty1, dirty2;
    char pad448[0x3753 - 0x448];
    signed char group0, group1;
    char pad3755[0x3818 - 0x3755];
    short action0, action1;
    char pad381c[0x3938 - 0x381c];
} Player;

typedef struct Record {
    char pad00[5];
    signed char index0, variant0;
    unsigned char flags0;
    signed char index1, variant1;
    unsigned char flags1;
    char pad0b[69 - 11];
    signed char changed;
    short pad46;
    int value;
    float blend;
    char pad50[8];
} Record;

#define player_table ((Player_s3 *)player_table)
#define debug_player_records ((Record_s3 *)debug_player_records)
extern signed char debug_preview_sound_enabled;
extern void actor_select_sound_timeline(Player *, int, int, int);

/* manual: initialize both player animation slots and editor state, then optionally apply the requested animations. */
void debug_player_start_preview_animations(signed char index, int a, int b, int c, int d, int e,
                                           int f)
{
    Player *p = &player_table[index];
    Record *r = &debug_player_records[index];
    Model *m;

    anim_channel_start_animation(p, 0, r->index0, r->variant0, r->flags0);
    m = p->models[21];
    m->second = 1.0f;
    m->first = 1.0f;
    m->fourth = 1.0f;
    m->third = 1.0f;
    anim_channel_start_animation(p, 1, r->index1, r->variant1, r->flags1);
    m = p->models[22];
    m->second = 1.0f;
    m->first = 1.0f;
    m->fourth = 1.0f;
    m->third = 1.0f;
    r->changed = 0;
    r->value = 0;
    r->blend = 0.0f;
    p->group0 = a;
    p->action0 = (b << 8) | (c & 255);
    p->group1 = d;
    p->action1 = (e << 8) | (f & 255);
    {
        Model **models = p->models;
        models[15]->active = models[18]->active = models[14]->active = models[17]->active = 1;
    }
    if (debug_preview_sound_enabled) {
        p->dirty1 = 0;
        p->dirty2 = 0;
        p->dirty0 = 0;
        {
            int z = c;
            actor_select_sound_timeline(p, a, b, z);
        }
    }
}
#undef debug_player_records
#undef player_table
#undef Model
#undef Player
#undef Record
/* ---- collision_debug_overlay_and_hud ---- */
#define Player Player_s4
#define DebugAnim DebugAnim_s4
#define DebugObject DebugObject_s4
#define DebugSlot DebugSlot_s4
#define DebugPlayer DebugPlayer_s4
#define DebugRecord DebugRecord_s4
#define DebugCamera DebugCamera_s4
#define DebugInput DebugInput_s4
#define DebugPreview DebugPreview_s4
#define DebugActor DebugActor_s4
/* Collision debug overlay: a 21-line floor grid and a 16x16 swatch of the player's RGB565 palette. */
typedef struct {
    char pad0[28];
    short side;
    char pad1e[0x371a - 0x1e];
    signed char palette_bank;
    char pad371b[3];
    signed char palette_entry;
    char pad371f[0x3938 - 0x371f];
} Player;
#define player_table ((Player_s4 *)player_table)
extern unsigned short *player_palette_tables[][2][11];
extern void matrix_load_extension_identity(void);
extern void render_set_line_width(float size);
extern int player_palette_resolve_set(Player *player);
extern void render_draw_line_list0_second(Vec3 *position, Vec3 *end, unsigned int color);

#define B(a) (*(signed char *)(a))
#define U8(a) (*(unsigned char *)(a))
#define W(a) (*(short *)(a))
#define L(a) (*(int *)(a))
#define F(a) (*(float *)(a))
#define CUR(y) debug_text_set_cursor(index * 19 + 4, (y))
#define ROW(n, y)                                                    \
    collision_debug_set_row_highlight_color(record->selection, (n)); \
    CUR(y)
typedef struct {
    char pad0[120];
    short frame[1];
    char pad7a[140 - 122];
    float f140;
    char pad90[152 - 144];
    float f152;
} DebugAnim;
typedef struct {
    char pad0[64];
    Vec3 f64;
    char pad4c[170 - 76];
    signed char b170, b171;
} DebugObject;
typedef struct {
    signed char b;
    char pad[7];
} DebugSlot;
typedef struct {
    char pad0[28];
    short side;
    char pad1e[56 - 30];
    int rot_y;
    char pad3c[64 - 60];
    float f64;
    char pad44[0x100 - 0x44];
    signed char *p100;
    char pad104[0x10c - 0x104];
    signed char *p10c;
    char pad110[0x118 - 0x110];
    DebugAnim *anim;
    char pad11c[0x445 - 0x11c];
    signed char b445, b446, b447;
    char pad448[0x450 - 0x448];
    int a450[2], a458[2], a460[2];
    char pad468[0x2bc8 - 0x468];
    signed char t2bc8[2][5][144];
    signed char t3168[2][5][144];
    char pad3708[0x371a - 0x3708];
    signed char bank;
    char pad371b[0x371e - 0x371b];
    signed char entry;
    char pad371f[0x386c - 0x371f];
    DebugSlot s386c[6];
    char pad389c[0x3938 - 0x389c];
} DebugPlayer;
typedef struct {
    signed char page, sub, b2, b3, b4, b5, b6;
    unsigned char u7;
    signed char b8, b9;
    unsigned char u10;
    signed char b11, b12;
    char pad0d;
    short h14;
    unsigned char u16;
    char pad11[24 - 17];
    float f24, f28;
    float f32[3];
    int l44[3];
    DebugObject *obj;
    signed char selection;
    char pad3d[76 - 61];
    float f76;
    char pad50[84 - 80];
    short h84;
} DebugRecord;
typedef struct {
    char pad0[0x260];
    float f260;
    int rot[2];
    char pad26c[0x2f8 - 0x26c];
} DebugCamera;
typedef struct {
    char pad0[2];
    short h2;
    char pad4;
    unsigned char u5;
    signed char b6;
    unsigned char u7;
    char pad8[4];
} DebugInput;
extern signed char debug_collision_status_toggle[];
extern DebugCamera camera_slots[];
extern struct {
    signed char u0;
    char pad[0x279];
    signed char selected;
} game_country_code;
extern DebugInput vib_player_slots[];
extern void anim_apply_root_motion_delta(void *);
extern void actor_counter_38d4_update_thunk(void *);
extern void debug_text_set_color(int);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
extern const char collision_debug_player_title_label[];
extern const char collision_debug_anim_key_format[];
extern const char collision_debug_anim_hokan_format[];
extern const char collision_debug_anim_total_format[];
extern const char collision_debug_anim_total_hex_format[];
extern const char collision_debug_data_title_label[];
extern const char collision_debug_pl_no_format[];
extern const char collision_debug_metamor_format[];
extern const char collision_debug_single_label[];
extern const char collision_debug_multi_label[];
extern const char collision_debug_m0_id_format[];
extern const char collision_debug_m0_kind_format[];
extern const char collision_debug_m0_no_format[];
extern const char collision_debug_m1_id_format[];
extern const char collision_debug_m1_kind_format[];
extern const char collision_debug_m1_no_format[];
extern const char collision_debug_head_bank_format[];
extern const char collision_debug_right_hand_bank_format[];
extern const char collision_debug_left_hand_bank_format[];
extern const char collision_debug_slow_format[];
extern const char collision_debug_player_scale_format[];
extern const char collision_debug_pos_title_label[];
extern const char collision_debug_player_pos_x_format[];
extern const char collision_debug_player_pos_y_format[];
extern const char collision_debug_player_pos_z_format[];
extern const char collision_debug_player_angle_format[];
extern const char collision_debug_view_title_label[];
extern const char collision_debug_view_no_format[];
extern const char collision_debug_view_length_format[];
extern const char collision_debug_view_angle_format[];
extern const char collision_debug_view_height_angle_format[];
extern const char collision_debug_parts_title_label[];
extern const char collision_debug_parts_right_hand_format[];
extern const char collision_debug_parts_left_hand_format[];
extern const char collision_debug_parts_right_leg_format[];
extern const char collision_debug_parts_left_leg_format[];
extern const char collision_debug_dress0_format[];
extern const char collision_debug_dress1_format[];
extern const char collision_debug_dress2_format[];
extern const char collision_debug_dress3_format[];
extern const char collision_debug_dress4_format[];
extern const char collision_debug_dress5_format[];
extern const char collision_debug_dress_set_label[];
extern const char collision_debug_parts_reset_label[];
extern const char collision_debug_palette_title_label[];
extern const char collision_debug_color_no_format[];
extern const char collision_debug_disp_pri_format[];
extern const char collision_debug_set_title_label[];
extern const char collision_debug_set_label[];
extern const char collision_debug_common_effect_label[];
extern const char collision_debug_player_effect_label[];
extern const char collision_debug_font_label[];
extern const char collision_debug_stage_label[];
extern const char collision_debug_shop_label[];
extern const char collision_debug_cockpit_label[];
extern const char collision_debug_net1_label[];
extern const char collision_debug_net2_label[];
extern const char collision_debug_pause_label[];
extern const char collision_debug_set_no_format[];
extern const char collision_debug_set_parts_format[];
extern const char collision_debug_set_scale_format[];
extern const char collision_debug_motion_id_format[];
extern const char collision_debug_motion_no_format[];
extern const char collision_debug_target_null_label[];
extern const char collision_debug_target_right_hand_label[];
extern const char collision_debug_target_right_arm2_label[];
extern const char collision_debug_target_right_arm_label[];
extern const char collision_debug_target_left_hand_label[];
extern const char collision_debug_target_left_arm2_label[];
extern const char collision_debug_target_left_arm_label[];
extern const char collision_debug_target_head_label[];
extern const char collision_debug_target_right_foot_label[];
extern const char collision_debug_target_left_foot_label[];
extern const char collision_debug_target_waist_label[];
extern const char collision_debug_target_chest_label[];
extern const char collision_debug_target_player_format[];
extern const char collision_debug_set_angle_x_format[];
extern const char collision_debug_set_angle_y_format[];
extern const char collision_debug_set_angle_z_format[];
extern const char collision_debug_set_pos_x_format[];
extern const char collision_debug_set_pos_y_format[];
extern const char collision_debug_set_pos_z_format[];
extern const char collision_debug_shadow_type_format[];
extern const char collision_debug_shadow_no_format[];
extern const char collision_debug_set_scale_x_format[];
extern const char collision_debug_set_scale_y_format[];
extern const char collision_debug_set_scale_z_format[];
extern const char collision_debug_stage_title_label[];
extern const char collision_debug_stage_no_format[];
extern const char collision_debug_stage6_select_label[];
extern const char collision_debug_stage7_item_roll_label[];
extern const char collision_debug_stage_load_label[];
extern const char collision_debug_shop_load_label[];
extern const char collision_debug_config_title_label[];
extern const char collision_debug_back_color_format[];
extern const char collision_debug_line_off_label[];
extern const char collision_debug_line_on_label[];
extern const char collision_debug_key_repeat_format[];
extern const char collision_debug_hit_off_label[];
extern const char collision_debug_hit_on_label[];
extern const char collision_debug_model_sync_off_label[];
extern const char collision_debug_model_sync_on_label[];
extern const char collision_debug_country_japan_label[];
extern const char collision_debug_country_usa_label[];
extern const char collision_debug_country_asia_label[];
extern const char collision_debug_country_oceania_label[];
extern const char collision_debug_country_europe_label[];
extern const char collision_debug_country_hispanic_label[];
extern const char collision_debug_country_brazil_label[];
extern const char collision_debug_offset_clear_off_label[];
extern const char collision_debug_offset_clear_on_label[];
extern const char collision_debug_purupuru_title_label[];
extern const char collision_debug_vib_continuous_label[];
extern const char collision_debug_vib_exhalation_label[];
extern const char collision_debug_vib_convergence_label[];
extern const char collision_debug_vib_power_format[];
extern const char collision_debug_vib_freq_format[];
extern const char collision_debug_vib_time_format[];
extern const char collision_debug_vib_value_format[];

void collision_debug_draw_floor_grid(void)
{
    Vec3 b, a;
    int i;
    float v;
    unsigned int color = 0x880000;
    matrix_load_extension_identity();
    render_set_line_width(1.0f);
    for (i = 0; i <= 20; i++) {
        v = 1000.0f - (float)i * 100.0f;
        b.x = v;
        b.y = 0.0f;
        b.z = 1000.0f;
        a.x = v;
        a.y = 0.0f;
        a.z = -1000.0f;
        render_draw_line_list0_second(&b, &a, color);
        b.x = 1000.0f;
        b.y = 0.0f;
        b.z = v;
        a.x = -1000.0f;
        a.y = 0.0f;
        a.z = v;
        render_draw_line_list0_second(&b, &a, color);
    }
}

void collision_debug_draw_player_palette(signed char index)
{
    Player *player = &player_table[index];
    unsigned short *pixels;
    Vec3 pos, end;
    int row, col;
    unsigned int pixel;
    matrix_load_extension_identity();
    render_set_line_width(10.0f);
    pos.z = player->side == 0 ? 100.0f : -100.0f;
    if (index == 0)
        pos.x = -180.0f;
    else
        pos.x = 20.0f;
    pos.y = 200.0f;
    pixels = player_palette_tables[player_palette_resolve_set(player)][player->palette_bank]
                                  [player->palette_entry];
    for (row = 0; row < 16; row++) {
        for (col = 0; col < 16; col++) {
            end.x = pos.x + 3.0f;
            end.y = pos.y;
            end.z = pos.z;
            pixel = *pixels;
            pixels++;
            pixel =
                0xff000000 | ((pixel & 0xf800) << 8) | ((pixel & 0x7e0) << 5) | ((pixel & 31) << 3);
            render_draw_line_list0_second(&pos, &end, pixel);
            pos.x += player->side == 0 ? 9.0f : 12.0f;
        }
        if (index == 0)
            pos.x = -180.0f;
        else
            pos.x = 20.0f;
        pos.y -= player->side == 0 ? 6.8f : 10.0f;
    }
}

typedef struct {
    char pad0[69];
    signed char done;
    char pad46[2];
    int frames;
    float peak;
} DebugPreview;
typedef struct {
    char pad0[0x118];
    struct {
        char pad0[132];
        unsigned char state;
        char pad85[140 - 133];
        float frame;
    } * anim;
} DebugActor;

void collision_debug_step_animation_preview(DebugActor *obj, DebugPreview *state)
{
    if (state->done == 0) {
        ++state->frames;
        if ((unsigned char)anim_channels_update_playback(obj) == 128)
            state->frames = 0;
        anim_apply_root_motion_delta(obj);
        if (obj->anim->state == 64) {
            state->frames = 0;
            state->done = 1;
        }
        if (state->peak < obj->anim->frame)
            state->peak = obj->anim->frame;
        actor_counter_38d4_update_thunk(obj);
    }
}

void collision_debug_set_row_highlight_color(signed char selection, signed char row)
{
    if (selection == row)
        debug_text_set_color(0xffff7f00);
    else
        debug_text_set_color(-1);
}

void collision_debug_draw_status_pages(DebugRecord *record, signed char index)
{
    DebugPlayer *player = (DebugPlayer *)&player_table[index];
    int value;
    float fvalue;
    debug_text_set_color(-1);
    switch (record->page) {
    case 0:
        CUR(1);
        debug_text_printf(collision_debug_player_title_label);
        CUR(2);
        debug_text_printf(collision_debug_anim_key_format, player->anim->frame[0] - 1);
        CUR(3);
        debug_text_printf(collision_debug_anim_hokan_format, player->anim->f152);
        CUR(4);
        debug_text_printf(collision_debug_anim_total_format, player->anim->f140, record->f76);
        CUR(5);
        debug_text_printf(collision_debug_anim_total_hex_format, (unsigned char)player->anim->f140,
                          (unsigned char)record->f76);
        switch (record->sub) {
        case 0:
            ROW(0, 6);
            debug_text_printf(collision_debug_data_title_label);
            ROW(1, 7);
            debug_text_printf(collision_debug_pl_no_format, record->b2);
            ROW(2, 8);
            debug_text_printf(collision_debug_metamor_format, record->b3);
            ROW(3, 9);
            if (!record->b4)
                debug_text_printf(collision_debug_single_label);
            else
                debug_text_printf(collision_debug_multi_label);
            ROW(4, 10);
            debug_text_printf(collision_debug_m0_id_format, record->b5);
            ROW(5, 11);
            debug_text_printf(collision_debug_m0_kind_format, record->b6);
            ROW(6, 12);
            debug_text_printf(collision_debug_m0_no_format, record->u7);
            ROW(7, 13);
            debug_text_printf(collision_debug_m1_id_format, record->b8);
            ROW(8, 14);
            debug_text_printf(collision_debug_m1_kind_format, record->b9);
            ROW(9, 15);
            debug_text_printf(collision_debug_m1_no_format, record->u10);
            ROW(10, 16);
            value = player->a450[record->b3];
            if (player->a450[record->b3] > 0)
                value--;
            debug_text_printf(collision_debug_head_bank_format, player->b445, value);
            ROW(11, 17);
            value = player->a458[record->b3];
            if (player->a458[record->b3] > 0)
                value--;
            debug_text_printf(collision_debug_right_hand_bank_format, player->b446, value);
            ROW(12, 18);
            value = player->a460[record->b3];
            if (player->a460[record->b3] > 0)
                value--;
            debug_text_printf(collision_debug_left_hand_bank_format, player->b447, value);
            ROW(13, 19);
            debug_text_printf(collision_debug_slow_format, record->f28);
            ROW(14, 20);
            debug_text_printf(collision_debug_player_scale_format, player->f64);
            break;
        case 1:
            ROW(0, 6);
            debug_text_printf(collision_debug_pos_title_label);
            ROW(1, 7);
            debug_text_printf(collision_debug_player_pos_x_format, (int)record->f32[0]);
            ROW(2, 8);
            debug_text_printf(collision_debug_player_pos_y_format, (int)record->f32[1]);
            ROW(3, 9);
            debug_text_printf(collision_debug_player_pos_z_format, (int)record->f32[2]);
            ROW(4, 10);
            debug_text_printf(collision_debug_player_angle_format, (unsigned short)player->rot_y);
            break;
        case 2:
            ROW(0, 6);
            debug_text_printf(collision_debug_view_title_label);
            ROW(1, 7);
            debug_text_printf(collision_debug_view_no_format, debug_menu_settings.view);
            ROW(2, 8);
            debug_text_printf(collision_debug_view_length_format,
                              (int)camera_slots[game_country_code.selected].f260);
            ROW(3, 9);
            debug_text_printf(collision_debug_view_angle_format,
                              (unsigned short)camera_slots[game_country_code.selected].rot[1]);
            ROW(4, 10);
            debug_text_printf(collision_debug_view_height_angle_format,
                              (unsigned short)camera_slots[game_country_code.selected].rot[0]);
            break;
        case 3:
            ROW(0, 6);
            debug_text_printf(collision_debug_parts_title_label);
            ROW(1, 7);
            debug_text_printf(collision_debug_parts_right_hand_format,
                              player->t2bc8[player->bank][player->b446][0]);
            ROW(2, 8);
            debug_text_printf(collision_debug_parts_left_hand_format,
                              player->t3168[player->bank][player->b447][0]);
            ROW(3, 9);
            debug_text_printf(collision_debug_parts_right_leg_format, *player->p100);
            ROW(4, 10);
            debug_text_printf(collision_debug_parts_left_leg_format, *player->p10c);
            ROW(5, 11);
            debug_text_printf(collision_debug_dress0_format, player->s386c[0].b);
            ROW(6, 12);
            debug_text_printf(collision_debug_dress1_format, player->s386c[1].b);
            ROW(7, 13);
            debug_text_printf(collision_debug_dress2_format, player->s386c[2].b);
            ROW(8, 14);
            debug_text_printf(collision_debug_dress3_format, player->s386c[3].b);
            ROW(9, 15);
            debug_text_printf(collision_debug_dress4_format, player->s386c[4].b);
            ROW(10, 16);
            debug_text_printf(collision_debug_dress5_format, player->s386c[5].b);
            ROW(11, 17);
            debug_text_printf(collision_debug_dress_set_label);
            ROW(12, 18);
            debug_text_printf(collision_debug_parts_reset_label);
            break;
        case 4:
            ROW(0, 6);
            debug_text_printf(collision_debug_palette_title_label);
            ROW(1, 7);
            debug_text_printf(collision_debug_color_no_format, player->entry);
            ROW(2, 8);
            debug_text_printf(collision_debug_disp_pri_format, player->side);
            collision_debug_draw_player_palette(index);
            break;
        }
        break;
    case 1:
        CUR(1);
        debug_text_printf(collision_debug_set_title_label);
        switch (record->sub) {
        case 0:
            ROW(0, 6);
            debug_text_printf(collision_debug_set_label);
            break;
        case 1:
            ROW(0, 6);
            debug_text_printf(collision_debug_common_effect_label);
            break;
        case 2:
            ROW(0, 6);
            debug_text_printf(collision_debug_player_effect_label);
            break;
        case 3:
            ROW(0, 6);
            debug_text_printf(collision_debug_font_label);
            break;
        case 4:
            ROW(0, 6);
            switch (debug_menu_settings.option7) {
            case 0:
                debug_text_printf(collision_debug_stage_label);
                break;
            case 1:
                debug_text_printf(collision_debug_shop_label);
                break;
            }
            break;
        case 5:
            ROW(0, 6);
            debug_text_printf(collision_debug_cockpit_label);
            break;
        case 6:
            ROW(0, 6);
            debug_text_printf(collision_debug_net1_label);
            break;
        case 7:
            ROW(0, 6);
            debug_text_printf(collision_debug_net2_label);
            break;
        case 8:
            ROW(0, 6);
            debug_text_printf(collision_debug_pause_label);
            break;
        }
        ROW(1, 7);
        debug_text_printf(collision_debug_set_no_format, record->h14);
        ROW(2, 8);
        debug_text_printf(collision_debug_set_parts_format, record->u16);
        ROW(3, 9);
        if (record->obj)
            fvalue = record->f24;
        else
            fvalue = 0.0f;
        debug_text_printf(collision_debug_set_scale_format, fvalue);
        ROW(4, 10);
        debug_text_printf(collision_debug_motion_id_format, record->b5);
        ROW(5, 11);
        debug_text_printf(collision_debug_motion_no_format, record->u7);
        ROW(6, 12);
        switch (record->b11) {
        case 0:
            debug_text_printf(collision_debug_target_null_label);
            break;
        case 1:
            debug_text_printf(collision_debug_target_right_hand_label);
            break;
        case 2:
            debug_text_printf(collision_debug_target_right_arm2_label);
            break;
        case 3:
            debug_text_printf(collision_debug_target_right_arm_label);
            break;
        case 4:
            debug_text_printf(collision_debug_target_left_hand_label);
            break;
        case 5:
            debug_text_printf(collision_debug_target_left_arm2_label);
            break;
        case 6:
            debug_text_printf(collision_debug_target_left_arm_label);
            break;
        case 7:
            debug_text_printf(collision_debug_target_head_label);
            break;
        case 8:
            debug_text_printf(collision_debug_target_right_foot_label);
            break;
        case 9:
            debug_text_printf(collision_debug_target_left_foot_label);
            break;
        case 10:
            debug_text_printf(collision_debug_target_waist_label);
            break;
        case 11:
            debug_text_printf(collision_debug_target_chest_label);
            break;
        }
        ROW(7, 13);
        debug_text_printf(collision_debug_target_player_format, record->b12);
        ROW(8, 14);
        debug_text_printf(collision_debug_set_angle_x_format, (unsigned short)record->l44[0]);
        ROW(9, 15);
        debug_text_printf(collision_debug_set_angle_y_format, (unsigned short)record->l44[1]);
        ROW(10, 16);
        debug_text_printf(collision_debug_set_angle_z_format, (unsigned short)record->l44[2]);
        ROW(11, 17);
        debug_text_printf(collision_debug_set_pos_x_format, (int)record->f32[0]);
        ROW(12, 18);
        debug_text_printf(collision_debug_set_pos_y_format, (int)record->f32[1]);
        ROW(13, 19);
        debug_text_printf(collision_debug_set_pos_z_format, (int)record->f32[2]);
        ROW(14, 20);
        value = 0;
        if (record->obj)
            value = record->obj->b170;
        debug_text_printf(collision_debug_shadow_type_format, value);
        ROW(15, 21);
        value = 0;
        if (record->obj)
            value = record->obj->b171;
        debug_text_printf(collision_debug_shadow_no_format, value);
        ROW(16, 22);
        if (record->obj)
            fvalue = record->obj->f64.x;
        else
            fvalue = 0.0f;
        debug_text_printf(collision_debug_set_scale_x_format, fvalue);
        ROW(17, 23);
        if (record->obj)
            fvalue = record->obj->f64.y;
        else
            fvalue = 0.0f;
        debug_text_printf(collision_debug_set_scale_y_format, fvalue);
        ROW(18, 24);
        if (record->obj)
            fvalue = record->obj->f64.z;
        else
            fvalue = 0.0f;
        debug_text_printf(collision_debug_set_scale_z_format, fvalue);
        break;
    case 2:
        CUR(1);
        debug_text_printf(collision_debug_stage_title_label);
        ROW(0, 2);
        switch (value = current_stage) {
        default:
            debug_text_printf(collision_debug_stage_no_format, value);
            break;
        case 10:
            debug_text_printf(collision_debug_stage6_select_label);
            break;
        case 11:
            debug_text_printf(collision_debug_stage7_item_roll_label);
            break;
        case 12:
            debug_text_printf(collision_debug_net1_label);
            break;
        case 13:
            debug_text_printf(collision_debug_net2_label);
            break;
        case 14:
            debug_text_printf(collision_debug_pause_label);
            break;
        }
        ROW(1, 3);
        switch (debug_menu_settings.option7) {
        case 0:
            debug_text_printf(collision_debug_stage_load_label);
            break;
        case 1:
            debug_text_printf(collision_debug_shop_load_label);
            break;
        }
        break;
    case 3:
        CUR(1);
        debug_text_printf(collision_debug_config_title_label);
        ROW(0, 2);
        debug_text_printf(collision_debug_back_color_format, debug_menu_settings.option1);
        ROW(1, 3);
        if (!debug_menu_settings.option2)
            debug_text_printf(collision_debug_line_off_label);
        else
            debug_text_printf(collision_debug_line_on_label);
        ROW(2, 4);
        debug_text_printf(collision_debug_key_repeat_format, debug_menu_settings.option6);
        ROW(3, 5);
        if (!debug_collision_status_toggle[0])
            debug_text_printf(collision_debug_hit_off_label);
        else
            debug_text_printf(collision_debug_hit_on_label);
        ROW(4, 6);
        if (!debug_menu_settings.option8)
            debug_text_printf(collision_debug_model_sync_off_label);
        else
            debug_text_printf(collision_debug_model_sync_on_label);
        ROW(5, 7);
        switch ((unsigned char)game_country_code.u0) {
        case 0:
            debug_text_printf(collision_debug_country_japan_label);
            break;
        case 1:
            debug_text_printf(collision_debug_country_usa_label);
            break;
        case 3:
            debug_text_printf(collision_debug_country_asia_label);
            break;
        case 4:
            debug_text_printf(collision_debug_country_oceania_label);
            break;
        case 2:
            debug_text_printf(collision_debug_country_europe_label);
            break;
        case 5:
            debug_text_printf(collision_debug_country_hispanic_label);
            break;
        case 6:
            debug_text_printf(collision_debug_country_brazil_label);
            break;
        }
        ROW(6, 8);
        if (!debug_menu_settings.option9)
            debug_text_printf(collision_debug_offset_clear_off_label);
        else
            debug_text_printf(collision_debug_offset_clear_on_label);
        break;
    case 4:
        CUR(1);
        debug_text_printf(collision_debug_purupuru_title_label);
        ROW(1, 3);
        switch (vib_player_slots[index].u5) {
        case 1:
        default:
            debug_text_printf(collision_debug_vib_continuous_label);
            break;
        case 8:
            debug_text_printf(collision_debug_vib_exhalation_label);
            break;
        case 128:
            debug_text_printf(collision_debug_vib_convergence_label);
            break;
        }
        ROW(2, 4);
        debug_text_printf(collision_debug_vib_power_format, vib_player_slots[index].b6);
        ROW(3, 5);
        debug_text_printf(collision_debug_vib_freq_format, vib_player_slots[index].u7);
        ROW(4, 6);
        debug_text_printf(collision_debug_vib_time_format, record->h84);
        ROW(4, 7);
        debug_text_printf(collision_debug_vib_value_format, vib_player_slots[index].h2);
        break;
    }
}
#undef ROW
#undef CUR
#undef F
#undef L
#undef W
#undef U8
#undef B
#undef player_table
#undef Player
#undef DebugAnim
#undef DebugObject
#undef DebugSlot
#undef DebugPlayer
#undef DebugRecord
#undef DebugCamera
#undef DebugInput
#undef DebugPreview
#undef DebugActor
/* ---- debug_menu_input_and_view_presets ---- */
#define MenuInput MenuInput_s5
#define InputSlot InputSlot_s5
#define PresetObject PresetObject_s5

typedef struct {
    char pad0[0x3d];
    signed char repeat_timer;
    char pad3e[0x12];
    unsigned int buttons;
} MenuInput;

typedef struct {
    char pad0[0x10];
    unsigned short held;
    char pad12[2];
    unsigned short pressed;
    char pad16[0x12];
} InputSlot;

typedef struct {
    char pad0[608];
    float scale;
    char pad264[4];
    int angle;
    char pad26c[140];
} PresetObject;


extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((InputSlot *)player_pad_inputs) /* this unit's view */
extern signed char debug_menu_key_repeat_rate;
extern int camera_request_presets[];
extern struct {
    char pad0[672];
    signed char preset;
} scene_state;
#define camera_slots ((PresetObject_s5 *)camera_slots)
extern void camera_all_slots_apply_request(int);
extern void player_init_slot(signed char);
#define debug_preview_apply_position(o, i) debug_preview_apply_position((void *)(o), i)
#define debug_preview_apply_heading(o, i) debug_preview_apply_heading((void *)(o), i)

void debug_menu_poll_pad_repeat(MenuInput *input, int index)
{
    InputSlot *slot = &player_pad_inputs[(signed char)index];

    input->buttons = slot->pressed;
    if (slot->held & 0x3fcf) {
        if (input->repeat_timer > 30) {
            input->repeat_timer = -debug_menu_key_repeat_rate + 30U;
        } else if (*(unsigned char *)&input->repeat_timer != 0)
            goto increment;
        input->buttons =
            ((InputSlot *)((char *)player_pad_inputs + (signed char)index * (int)sizeof(InputSlot)))
                ->held;
    increment:
        input->repeat_timer++;
    } else {
        input->repeat_timer = 0;
    }
}

void debug_view_apply_preset(void)
{
    int *tbl;
    PresetObject *object;
    int off;
    float zoom = 500.0f;
    object = &camera_slots[(tbl = camera_request_presets, scene_state.preset)];

    switch (debug_menu_settings.view) {
    case 0:
    default:
        camera_all_slots_apply_request(tbl[1]);
        return;
    case 1:
        object->scale = 1000.0f;
        camera_slots[scene_state.preset].angle = 0;
        break;
    case 2:
        object->scale = 640.0f;
        camera_slots[scene_state.preset].angle = 0;
        break;
    case 3:
        object->scale = zoom;
        camera_slots[scene_state.preset].angle = 8192;
        break;
    case 4:
        object->scale = zoom;
        camera_slots[scene_state.preset].angle = -8192;
        break;
    case 5:
        object->scale = 2000.0f;
        camera_slots[scene_state.preset].angle = 0;
        break;
    case 6:
        camera_all_slots_apply_request(tbl[0]);
        return;
    }
}

void debug_player_reset_display_state(signed char index)
{
    PlayerEntry *player = &player_table[index];
    PlayerDisplay *display = &debug_player_records[index];

    PlayerExtras *extras;
    float initial_scale;

    player_init_slot(index);
    debug_preview_apply_position(player, index);
    debug_preview_apply_heading(player, index);
    display->flag1 = 0;
    display->flag9 = 0;
    display->state3 = display->state1 = 0;
    display->flag8 = 0;
    display->state4 = display->state6 = display->state7 = display->state9 = display->state10 = 0;
    display->state5 = display->state8 = index;
    display->field38 = 0;
    display->state11 = 0;
    initial_scale = 1.0f;
    display->scale_y = display->scale_x = initial_scale;
    display->state17 = 0;
    extras = &display->extras;
    extras->state18 = extras->state19 = extras->state20 = extras->state21 = extras->state22 =
        extras->state23 = 0;
    display->position[0] = player->position[0];
    display->position[1] = player->position[1];
    display->position[2] = player->position[2];
    display->field54 = 0;
    player->field1c = 0;
    debug_player_start_preview_animations(index, display->state5, display->state6,
                                          (unsigned char)display->state7, display->state8,
                                          display->state9, (unsigned char)display->state10);
}

extern struct {
    char pad0[0x740];
    Vec3 light_direction;
} stage_control;
extern unsigned char scene_state_mode8[];
extern const Vec3 debug_session_reset_eye, debug_session_reset_target;
extern void object_system_reset_all(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void deform_collect_player_records(void);

void debug_menu_session_reset(void)
{
    Vec3 eye;
    Vec3 target;

    eye = debug_session_reset_eye;
    target = debug_session_reset_target;
    object_system_reset_all();
    current_stage = 0;
    player_table[0].present = 1;
    player_table[1].present = 1;
    player_table[2].present = 1;
    player_table[3].present = 1;
    debug_menu_settings.option1 = 0;
    debug_menu_settings.option2 = 1;
    debug_menu_settings.option6 = 0;
    debug_menu_settings.option3 = 0;
    debug_menu_settings.option4 = 0;
    debug_menu_settings.option5 = 0;
    debug_menu_settings.option8 = 1;
    debug_menu_settings.option9 = 0;
    debug_menu_settings.option7 = 0;
    debug_menu_settings.view = 0;
    debug_view_apply_preset();
    debug_menu_reload_voice_banks();
    debug_menu_load_stage_voices();
    stage_light_fog_apply_scene_mode(0, 0);
    stage_control.light_direction.x = stage_control.light_direction.z = 0.0f;
    stage_control.light_direction.y = -1.0f;
    player_table[0].slot = 0;
    player_table[1].slot = 1;
    player_table[2].slot = 2;
    player_table[3].slot = 3;
    player_table[0].view_distance = 1000.0f;
    player_table[1].view_distance = 1000.0f;
    player_table[2].view_distance = 1000.0f;
    player_table[3].view_distance = 1000.0f;
    debug_player_records[0].state0 = 0;
    debug_player_records[1].state0 = 0;
    debug_player_records[2].state0 = 3;
    debug_player_records[3].state0 = 3;
    debug_player_reset_display_state(0);
    debug_player_reset_display_state(1);
    debug_player_reset_display_state(2);
    debug_player_reset_display_state(3);
    deform_collect_player_records();
    debug_player_records[0].flag0 = 0;
    debug_player_records[1].flag0 = 0;
    debug_player_records[2].flag0 = 0;
    debug_player_records[3].flag0 = 0;
    player_table[0].active_a8 = 1;
    player_table[0].active_124 = 1;
    player_table[1].active_a8 = 1;
    player_table[1].active_124 = 1;
    player_table[2].active_a8 = 0;
    player_table[3].active_a8 = 0;
    scene_state_mode8[0]++;
}
#undef debug_preview_apply_heading
#undef debug_preview_apply_position
#undef camera_slots
#undef MenuInput
#undef InputSlot
#undef PresetObject
#undef debug_preview_apply_position
#undef debug_preview_apply_heading
/* ---- debug_player_editor_update: per-player debug editor pages ---- */
#define Preview Preview_s6
#define Record Record_s6
#define Pad Pad_s6
#define Resource Resource_s6

typedef struct {
    char pad0[64];
    float scale_x, scale_y, scale_z;
    char pad4c[170 - 76];
    signed char joint, mode;
} Preview;
typedef struct {
    signed char page, sub, character, form, linked, motion0, motion1;
    unsigned char motion2;
    signed char link0, link1;
    unsigned char link2;
    signed char joint, rotation;
    char pad0d;
    short model;
    signed char part;
    char pad11;
    signed char effect[6];
    float scale;
    float speed;
    float position[3];
    int angle[3];
    Preview *object;
    signed char cursor;
    char pad3d[68 - 61];
    signed char paused;
    char pad45[80 - 69];
    int buttons;
    short rumble;
    char pad56[2];
} Record;
typedef struct {
    unsigned short pressed;
    char pad2[38];
} Pad;
typedef struct {
    char pad0[12];
    int count;
} Resource;

#define debug_player_records ((Record_s6 *)debug_player_records)
extern Pad result_pad_states[];
extern signed char debug_camera_selected;
extern const signed char equipment_slot_item_choices[4][8];
extern unsigned int screen_clear_colors[3];
extern int debug_clear_color_presets[][3];
extern void vib_actor_tick_secondary_port(PlayerEntry *);
extern void vib_actor_start_secondary_port(PlayerEntry *);
extern void vib_actor_stop(PlayerEntry *);
extern void player_reload_form_model(PlayerEntry *);
extern void player_palette_apply(signed char);
extern void item_refresh_player_slots(signed char);

#define debug_menu_poll_pad_repeat(a, b) debug_menu_poll_pad_repeat((void *)(a), b)
#define collision_debug_draw_status_pages(a, b) collision_debug_draw_status_pages((void *)(a), b)
#define debug_preview_apply_position(a, b) debug_preview_apply_position((void *)(a), b)
#define debug_preview_apply_heading(a, b) debug_preview_apply_heading((void *)(a), b)
#define collision_debug_step_animation_preview(a, b) \
    collision_debug_step_animation_preview((void *)(a), (void *)(b))
#define debug_preview_object_spawn(a, b) ((Preview *)debug_preview_object_spawn(a, b))

#define START_ANIMATION()                                                                \
    debug_player_start_preview_animations(index, record->motion0, record->motion1,       \
                                          record->motion2, record->link0, record->link1, \
                                          record->link2)
#define APPLY_SPEED() (player->anim2->speed = player->anim->speed = record->speed)
#define RESET_PLACEMENT()                        \
    debug_preview_apply_position(player, index); \
    debug_preview_apply_heading(player, index)
#define COPY_LINK()                  \
    record->link2 = record->motion2; \
    record->link0 = record->motion0; \
    record->link1 = record->motion1
#define WRAP_CURSOR()                   \
    if (record->buttons & 0x2000) {     \
        if (record->cursor)             \
            record->cursor--;           \
        else                            \
            record->cursor = count - 1; \
    }                                   \
    if (record->buttons & 0x1000) {     \
        if (record->cursor < count - 1) \
            record->cursor++;           \
        else                            \
            record->cursor = 0;         \
    }

#define SPAWN_PREVIEW(mode)                                       \
    if (!record->object) {                                        \
        record->object = debug_preview_object_spawn(index, mode); \
        debug_preview_attach_object_joint(index);                 \
    }
#define MODEL_WRAP(bank)                   \
    if (record->model >= (bank)->count)    \
        record->model = 0;                 \
    if (record->model < 0)                 \
        record->model = (bank)->count - 1; \
    debug_preview_request_release(index);  \
    record->motion1 = record->motion2 = 0; \
    record->part = -1;                     \
    SPAWN_PREVIEW(0)
#define PART_WRAP(bank)                                            \
    parts = model_bank_get_part_count(record->model, (int)(bank)); \
    record->part = record->part + step;                            \
    if (record->part >= parts)                                     \
        record->part = 0;                                          \
    if (record->part < -1)                                         \
        record->part = parts - 1;                                  \
    debug_preview_request_release(index);                          \
    record->motion1 = record->motion2 = 0;                         \
    SPAWN_PREVIEW(0)
#define BANK_ROWS(bank)                       \
    switch (record->cursor) {                 \
    case 1:                                   \
        record->model = record->model + step; \
        MODEL_WRAP(bank);                     \
        break;                                \
    case 2:                                   \
        PART_WRAP(bank);                      \
        break;                                \
    }                                         \
    break
#define BANK(x) ((Resource_s6 *)(x))
#define PLAYER_BANK()                                                       \
    if (player_table[index].state == 12 || player_table[index].state == 13) \
        resource = BANK(player_model_banks_b[index][0]);                    \
    else                                                                    \
        resource = BANK(player_effect_model_banks[index])

void debug_player_editor_update(signed char index)
{
    PlayerEntry *player = &player_table[index];
    Record *record = &debug_player_records[index];
    int step;
    int count;
    int i;
    int limit;
    int parts;
    Resource *resource;

    vib_actor_tick_secondary_port(player);
    debug_menu_poll_pad_repeat(record, index);
    if (result_pad_states[index].pressed & 0x8000) {
        record->page++;
        if (record->page >= 5)
            record->page = 0;
        if (record->page == 0) {
            player->active_a8 = 1;
            player->active_124 = 1;
        } else {
            player->active_a8 = 0;
            player->active_124 = 0;
        }
        record->sub = record->cursor = 0;
        record->model = 0;
        record->link1 = record->motion1 = 0;
        record->motion2 = record->link2 = 0;
        record->motion0 = record->link0 = index;
        record->part = -1;
        debug_preview_request_release(index);
        debug_preview_apply_position(player, index);
        record->position[0] = player->position[0];
        record->position[1] = player->position[1];
        record->position[2] = player->position[2];
    }
    collision_debug_draw_status_pages(record, index);
    switch (record->page) {
    case 0:
        switch (record->sub) {
        case 0:
            count = 15;
            break;
        case 1:
            count = 5;
            break;
        case 2:
            count = 5;
            break;
        case 3:
            count = 13;
            break;
        case 4:
            count = 3;
            break;
        }
        WRAP_CURSOR();
        if (record->buttons & 0xc00) {
            if (record->buttons & 0x800)
                step = -1;
            else
                step = 1;
            if (!record->cursor) {
                record->sub += step;
                if (record->sub < 0)
                    record->sub = 4;
                if (record->sub > 4)
                    record->sub = 0;
            }
            switch (record->sub) {
            case 0:
                switch (record->cursor) {
                case 1:
                    record->character += step;
                    if (record->character < 0)
                        record->character = 15;
                    if (record->character > 15)
                        record->character = 0;
                    break;
                case 2:
                    record->form = (record->form + step) & 1;
                    player->form = record->form;
                    player_reload_form_model(player);
                    RESET_PLACEMENT();
                    player_palette_apply(index);
                    break;
                case 3:
                    record->linked ^= 1;
                    break;
                case 4:
                    record->motion0 += step;
                    if (record->motion0 < -1)
                        record->motion0 = 3;
                    if (record->motion0 > 3)
                        record->motion0 = -1;
                    if (!record->linked) {
                        COPY_LINK();
                    }
                    break;
                case 5:
                    record->motion1 += step;
                    if (record->motion1 < 0)
                        record->motion1 = 6;
                    if (record->motion1 > 6)
                        record->motion1 = 0;
                    if (!record->linked) {
                        COPY_LINK();
                    }
                    START_ANIMATION();
                    APPLY_SPEED();
                    RESET_PLACEMENT();
                    break;
                case 6:
                    record->motion2 += step;
                    if (!record->linked) {
                        COPY_LINK();
                    }
                    START_ANIMATION();
                    APPLY_SPEED();
                    RESET_PLACEMENT();
                    break;
                case 7:
                    if (record->linked) {
                        record->link0 += step;
                        if (record->link0 < -1)
                            record->link0 = 3;
                        if (record->link0 > 3)
                            record->link0 = -1;
                    }
                    break;
                case 8:
                    if (record->linked) {
                        record->link1 += step;
                        if (record->link1 < 0)
                            record->link1 = 6;
                        if (record->link1 > 6)
                            record->link1 = 0;
                        START_ANIMATION();
                        APPLY_SPEED();
                        RESET_PLACEMENT();
                    }
                    break;
                case 9:
                    if (record->linked) {
                        record->link2 += step;
                        START_ANIMATION();
                        APPLY_SPEED();
                        RESET_PLACEMENT();
                    }
                    break;
                case 10:
                    player->option[0] += step;
                    limit = player->limit0[record->form];
                    if (player->limit0[record->form] > 0)
                        limit--;
                    if (player->option[0] < 0)
                        player->option[0] = limit;
                    if (player->option[0] > limit)
                        player->option[0] = 0;
                    break;
                case 11:
                    player->option[1] += step;
                    limit = player->limit1[record->form];
                    if (player->limit1[record->form] > 0)
                        limit--;
                    if (player->option[1] < 0)
                        player->option[1] = limit;
                    if (player->option[1] > limit)
                        player->option[1] = 0;
                    break;
                case 12:
                    player->option[2] += step;
                    limit = player->limit2[record->form];
                    if (player->limit2[record->form] > 0)
                        limit--;
                    if (player->option[2] < 0)
                        player->option[2] = limit;
                    if (player->option[2] > limit)
                        player->option[2] = 0;
                    break;
                case 13:
                    record->speed += (float)step * 0.01f;
                    if (record->speed < 0.0f)
                        record->speed = 0.0f;
                    APPLY_SPEED();
                    break;
                case 14:
                    player->scale += (float)step * 0.01f;
                    if (player->scale < 0.0f)
                        player->scale = 0.0f;
                    player->scale_y = player->scale_z = player->scale;
                    break;
                }
                break;
            case 1:
                switch (record->cursor) {
                case 1:
                    record->position[0] += (float)step;
                    player->position[0] = record->position[0];
                    break;
                case 2:
                    record->position[1] += (float)step;
                    player->position[1] = record->position[1];
                    break;
                case 3:
                    record->position[2] += (float)step;
                    player->position[2] = record->position[2];
                    break;
                case 4:
                    if (step > 0)
                        player->heading += 256;
                    else
                        player->heading -= 256;
                    break;
                }
                break;
            case 2:
                switch (record->cursor) {
                case 1:
                    debug_menu_settings.view += step;
                    debug_menu_settings.view &= 7;
                    debug_view_apply_preset();
                    break;
                case 2:
                    camera_slots[debug_camera_selected].f260 += (float)(step * 100);
                    break;
                case 3:
                    camera_slots[debug_camera_selected].rot[1] += step << 8;
                    break;
                case 4:
                    camera_slots[debug_camera_selected].rot[0] += step << 8;
                    break;
                }
                break;
            case 3:
                switch (record->cursor) {
                case 1:
                    player->body[player->form][player->option[1]][0] ^= 1;
                    break;
                case 2:
                    player->face[player->form][player->option[2]][0] ^= 1;
                    break;
                case 3:
                    *player->shadow ^= 1;
                    break;
                case 4:
                    *player->outline ^= 1;
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    record->effect[record->cursor - 5] += step;
                    record->effect[record->cursor - 5] &= 7;
                    player->effects[record->cursor - 5].value = equipment_slot_item_choices
                        [record->cursor - 5][(unsigned char)record->effect[record->cursor - 5]];
                    break;
                case 12:
                    player->body[player->form][player->option[1]][0] = 1;
                    player->face[player->form][player->option[2]][0] = 1;
                    *player->shadow = 1;
                    *player->outline = 1;
                    for (i = 0; i < 6; i++) {
                        player->effects[i].value = 0;
                        player->effects[i].timer = 0;
                    }
                    break;
                }
                break;
            case 4:
                switch (record->cursor) {
                case 1:
                    player->slot += step;
                    if (player->slot < 0)
                        player->slot = 10;
                    if (player->slot > 10)
                        player->slot = 0;
                    player_palette_apply(index);
                    break;
                case 2:
                    player->field1c = (player->field1c + step) & 1;
                    break;
                }
                break;
            }
        }
        if (record->sub == 3 && record->cursor >= 5 && record->cursor <= 10 &&
            (result_pad_states[index].pressed & 0x200))
            item_refresh_player_slots(index);
        if (record->sub == 0 && record->cursor == 1 && (result_pad_states[index].pressed & 0x200)) {
            player_table[index].state = record->character;
            debug_menu_reload_voice_banks();
            player_init_slot(index);
            deform_collect_player_records();
            RESET_PLACEMENT();
        }
        if (result_pad_states[index].pressed & 0x200) {
            START_ANIMATION();
            APPLY_SPEED();
            player->position[0] = record->position[0];
            player->position[1] = record->position[1];
            player->position[2] = record->position[2];
        }
        if (record->paused) {
            if (result_pad_states[index].pressed & 0x100)
                collision_debug_step_animation_preview(player, record);
        } else {
            collision_debug_step_animation_preview(player, record);
        }
        if (result_pad_states[index].pressed & 0x80)
            record->paused ^= 1;
        break;
    case 1:
        switch (record->sub) {
        case 0:
            count = 19;
            break;
        case 1:
            count = 19;
            break;
        case 2:
            count = 19;
            break;
        case 3:
            count = 14;
            break;
        case 4:
            count = 14;
            break;
        case 5:
            count = 14;
            break;
        case 6:
            count = 14;
            break;
        case 7:
            count = 14;
            break;
        case 8:
            count = 14;
            break;
        }
        WRAP_CURSOR();
        if (record->buttons & 0xc00) {
            if (record->buttons & 0x800)
                step = -1;
            else
                step = 1;
            if (!record->cursor) {
                record->sub += step;
                if (record->sub < 0)
                    record->sub = 8;
                if (record->sub > 8)
                    record->sub = 0;
                debug_preview_request_release(index);
                record->model = 0;
                record->part = -1;
                record->scale = 1.0f;
                if (record->sub == 3)
                    record->scale = 5.0f;
            }
            switch (record->sub) {
            case 0:
                BANK_ROWS(BANK(aux_model_bank));
            case 1:
                BANK_ROWS(BANK(effect_model_bank));
            case 2:
                switch (record->cursor) {
                case 1:
                    record->model = record->model + step;
                    PLAYER_BANK();
                    MODEL_WRAP(resource);
                    break;
                case 2:
                    PLAYER_BANK();
                    PART_WRAP(resource);
                    break;
                }
                break;
            case 3:
                BANK_ROWS(BANK(banner_model_bank));
            case 4:
            case 6:
            case 7:
                BANK_ROWS(BANK(common_model_bank));
            case 5:
                BANK_ROWS(BANK(hud_model_bank));
            case 8:
                BANK_ROWS(BANK(pause_menu_model_bank));
            }
            switch (record->cursor) {
            case 8:
                if (step > 0)
                    record->angle[0] += 256;
                else
                    record->angle[0] -= 256;
                debug_preview_attach_object_joint(index);
                break;
            case 9:
                if (step > 0)
                    record->angle[1] += 256;
                else
                    record->angle[1] -= 256;
                debug_preview_attach_object_joint(index);
                break;
            case 10:
                if (step > 0)
                    record->angle[2] += 256;
                else
                    record->angle[2] -= 256;
                debug_preview_attach_object_joint(index);
                break;
            case 11:
                record->position[0] += (float)step;
                debug_preview_attach_object_joint(index);
                break;
            case 12:
                record->position[1] += (float)step;
                debug_preview_attach_object_joint(index);
                break;
            case 13:
                record->position[2] += (float)step;
                debug_preview_attach_object_joint(index);
                break;
            case 3:
                if (record->object) {
                    record->scale += (float)step * 0.01f;
                    if (record->scale < 0.0f)
                        record->scale = 0.0f;
                }
                debug_preview_attach_object_joint(index);
                break;
            case 4:
                record->motion0 += step;
                if (record->motion0 < -1)
                    record->motion0 = 3;
                if (record->motion0 > 3)
                    record->motion0 = -1;
                debug_preview_request_release(index);
                SPAWN_PREVIEW(1);
                break;
            case 5:
                record->motion2 += step;
                debug_preview_request_release(index);
                SPAWN_PREVIEW(1);
                break;
            case 6:
                if (record->object) {
                    record->joint += step;
                    i = 11;
                    if (record->joint > i)
                        record->joint = 0;
                    if (record->joint < 0)
                        record->joint = i;
                    debug_preview_attach_object_joint(index);
                }
                break;
            case 7:
                record->rotation = (record->rotation + step) & 3;
                break;
            case 14:
                if (record->object) {
                    record->object->joint += step;
                    if (record->object->joint < 0)
                        record->object->joint = 3;
                    if (record->object->joint >= 4)
                        record->object->joint = 0;
                }
                break;
            case 15:
                if (record->object) {
                    record->object->mode += step;
                    if (record->object->mode < 0)
                        record->object->mode = 8;
                    if (record->object->mode >= 9)
                        record->object->mode = 0;
                }
                break;
            case 16:
                if (record->object) {
                    record->object->scale_x += (float)step * 0.01f;
                    if (record->object->scale_x < 0.0f)
                        record->object->scale_x = 0.0f;
                }
                break;
            case 17:
                if (record->object) {
                    record->object->scale_y += (float)step * 0.01f;
                    if (record->object->scale_y < 0.0f)
                        record->object->scale_y = 0.0f;
                }
                break;
            case 18:
                if (record->object) {
                    record->object->scale_z += (float)step * 0.01f;
                    if (record->object->scale_z < 0.0f)
                        record->object->scale_z = 0.0f;
                }
                break;
            }
        }
        if ((result_pad_states[index].pressed & 0x200) && record->sub == 0 &&
            (record->cursor == 4 || record->cursor == 5)) {
            debug_preview_request_release(index);
            SPAWN_PREVIEW(1);
        }
        break;
    case 2:
        count = 2;
        WRAP_CURSOR();
        if (record->buttons & 0xc00) {
            if (record->buttons & 0x800)
                step = -1;
            else
                step = 1;
            switch (record->cursor) {
            case 0:
                game_state.stage = (game_state.stage + step) & 15;
                break;
            case 1:
                debug_menu_settings.option7 = (debug_menu_settings.option7 + step) & 1;
                game_state.stage = 0;
                break;
            }
        }
        if ((record->cursor == 0 || record->cursor == 1) &&
            (result_pad_states[index].pressed & 0x200)) {
            if (debug_player_records[0].page == 1 && debug_player_records[0].sub == 4)
                debug_preview_request_release(0);
            if (debug_player_records[1].page == 1 && debug_player_records[1].sub == 4)
                debug_preview_request_release(1);
            if (debug_player_records[2].page == 1 && debug_player_records[2].sub == 4)
                debug_preview_request_release(2);
            if (debug_player_records[3].page == 1 && debug_player_records[3].sub == 4)
                debug_preview_request_release(3);
            debug_menu_load_stage_voices();
        }
        break;
    case 3:
        count = 7;
        WRAP_CURSOR();
        if (record->buttons & 0xc00) {
            if (record->buttons & 0x800)
                step = -1;
            else
                step = 1;
            switch (record->cursor) {
            case 0:
                debug_menu_settings.option1 = (debug_menu_settings.option1 + step) & 7;
                screen_clear_colors[0] = debug_clear_color_presets[debug_menu_settings.option1][0];
                screen_clear_colors[1] = debug_clear_color_presets[debug_menu_settings.option1][1];
                screen_clear_colors[2] = debug_clear_color_presets[debug_menu_settings.option1][2];
                break;
            case 1:
                debug_menu_settings.option2 ^= 1;
                break;
            case 2:
                debug_menu_settings.option6 += step;
                if (debug_menu_settings.option6 < 0)
                    debug_menu_settings.option6 = 0;
                if (debug_menu_settings.option6 > 10)
                    debug_menu_settings.option6 = 10;
                break;
            case 3:
                debug_collision_status_toggle[0] ^= 1;
                break;
            case 4:
                debug_menu_settings.option8 ^= 1;
                break;
            case 5:
                game_country_code.u0 += step;
                if (game_country_code.u0 < 0)
                    game_country_code.u0 = 0;
                if (game_country_code.u0 > 6)
                    game_country_code.u0 = 6;
                break;
            case 6:
                debug_menu_settings.option9 ^= 1;
                break;
            }
        }
        break;
    case 4:
        count = 5;
        WRAP_CURSOR();
        if (record->buttons & 0xc00) {
            if (record->buttons & 0x800)
                step = -1;
            else
                step = 1;
            switch (record->cursor) {
            case 1:
                if (step > 0) {
                    switch (vib_player_slots[index].u5) {
                    case 1:
                    default:
                        vib_player_slots[index].u5 = 8;
                        break;
                    case 8:
                        vib_player_slots[index].u5 = 128;
                        break;
                    case 128:
                        vib_player_slots[index].u5 = 1;
                        break;
                    }
                } else {
                    switch (vib_player_slots[index].u5) {
                    case 1:
                    default:
                        vib_player_slots[index].u5 = 128;
                        break;
                    case 8:
                        vib_player_slots[index].u5 = 1;
                        break;
                    case 128:
                        vib_player_slots[index].u5 = 8;
                        break;
                    }
                }
                break;
            case 2:
                vib_player_slots[index].b6 += step;
                if (vib_player_slots[index].b6 < 0)
                    vib_player_slots[index].b6 = 0;
                break;
            case 3:
                vib_player_slots[index].u7 += step;
                if (vib_player_slots[index].u7 < 0)
                    vib_player_slots[index].u7 = 0;
                break;
            case 4:
                record->rumble += step;
                if (record->rumble < 0)
                    record->rumble = 0;
                break;
            }
        }
        if (result_pad_states[index].pressed & 0x200) {
            vib_player_slots[index].h2 = record->rumble;
            vib_actor_start_secondary_port(player);
        }
        if (result_pad_states[index].pressed & 0x100) {
            vib_actor_stop(player);
            vib_player_slots[index].h2 = 0;
        }
        break;
    }
}

void debug_player_editors_update_all(void)
{
    debug_player_editor_update(0);
    debug_player_editor_update(1);
    debug_player_editor_update(2);
    debug_player_editor_update(3);
}

extern struct {
    int frame;
} game_frame_counter;
extern const Vec3 debug_session_tick_eye, debug_session_tick_target;

void debug_menu_session_tick(void)
{
    Vec3 eye;
    Vec3 target;

    eye = debug_session_tick_eye;
    target = debug_session_tick_target;
    game_frame_counter.frame++;
    switch ((unsigned char)scene_state_mode8[0]) {
    case 0:
        debug_menu_session_reset();
        break;
    case 1:
        debug_player_editors_update_all();
        break;
    }
    if (debug_menu_settings.option2) {
        collision_debug_draw_floor_grid();
    }
}
