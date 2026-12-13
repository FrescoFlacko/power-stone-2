/* @unit 0c04846c-0c0497d8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_menu.h"
#include "ps2_effect.h"
#include "ps2_main_state.h"
#ifndef CANON_DEF_CanonVec1
#define CANON_DEF_CanonVec1
typedef union CanonVec1 CanonVec1;
union CanonVec1 {
    int full; /* +0x00 */
    short half; /* +0x00 */
};
#endif
typedef struct CanonEffect {
    unsigned char _l3p0[0x1];
    unsigned char player; /* +0x01 */
    unsigned char _l3p1[0x2];
    void (*update)(); /* +0x04 */
    unsigned char _l3p2[0xC];
    signed char phase; /* +0x14 */
    signed char subphase; /* +0x15 */
    unsigned char _l3p3[0x6];
    short timer; /* +0x1C */
    unsigned char _l3p4[0xA];
    Vec3 position; /* +0x28 */
    unsigned char _l3p5[0xC];
    Vec3 scale; /* +0x40 */
    unsigned char _l3p6[0x5C];
    signed char visible; /* +0xA8 */
    unsigned char kind; /* +0xA9 */
    unsigned char _l3p7[0x2];
    unsigned short flags; /* +0xAC */
    unsigned char _l3p8[0x16];
    char *models[16]; /* +0xC4 */
} CanonEffect;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    Vec3 position;
    char pad12[40];
} MenuLocation;
typedef ModelPart RevealedPart;
typedef struct {
    char pad0[0x14];
    signed char phase;
    char pad15[9];
    short timer;
    char pad20[0xc0 - 0x20];
    int count;
    RevealedPart *parts[1];
} RevealEffect;
typedef ModelPart PanelPart;
typedef struct {
    char pad0[0x14];
    signed char phase;
    char pad15[0x1b - 0x15];
    signed char hidden_mask;
    char pad1c[2];
    short timer;
    char pad20[0xc0 - 0x20];
    int count;
    PanelPart *parts[1];
} PanelFade;
typedef ModelPart GlyphModel;
typedef struct {
    char pad0;
    signed char player;
    char pad2[2];
    void (*tick)();
    char pad8[32];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible, priority;
    char pad170[2];
    short flags;
    char pad174[22];
    GlyphModel *glyphs[20];
} GlyphPanel;
typedef struct {
    char pad0[20];
    signed char phase, subphase;
    char pad22[5];
    signed char hidden_mask;
    char pad28[20];
    float depth;
    char pad52[116];
    signed char visible;
    char pad169[23];
    int count;
    PanelPart *parts[20];
} PanelMotion;
typedef struct {
    int w[4];
} Colour;
typedef struct Part {
    unsigned char visible;
    char pad1[5];
    short flags;
    char pad8[12];
    Colour colour;
    char pad24[0x6c - 0x24];
    Vec3 position;
    char pad78[0x84 - 0x78];
    Vec3 scale;
} Part;
typedef struct Object {
    signed char kind, player, index;
    char pad3;
    void (*update)();
    char pad8[8];
    struct Object *owner;
    signed char phase, step;
    char pad16[5];
    unsigned char blanks;
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char active;
    unsigned char mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Part *parts[1];
} Object;
typedef struct TextLine {
    Vec3 position;
    Vec3 scale;
    Colour colour;
    char text[12];
} TextLine;
typedef struct {
    Vec3 position;
    char pad[40];
} ResultRow;
typedef struct {
    char pad0[121];
    signed char initials_a[23][4];
    char pad[1];
    signed char initials_b[8][4];
} MatchState;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    void *shape;
    char pad12[8];
    Rgba colour;
    char pad24[4];
    float transform[16];
    void *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)();
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
typedef MenuBanner BannerLayout;
extern int resource_scene_bank_dispatch();
extern int model_bank_get_part_count();
extern int model_bank_bind_single_part(void *, int, int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern int stage_light_fog_apply_scene_mode();
extern void camera_all_slots_reset_defaults();
extern int screen_fade_in_start();
extern int screen_fade_out_start();
extern int adxt_play_track_from_index();
extern void anim_list_compose_model_channels(int);
extern void audio_reset_playback_state();
extern int mesh_shift_uv_with_wrap();
extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(void *);
extern void object_list_update_all(int);
extern int object_system_reset_all();
extern int strlen(const char *);
void ranking_tick_panel_fade();
void ranking_tick_symbol_reveal();
void ranking_spawn_score_symbols();
void ranking_tick_text_depth();
void result_screen_text_line_spawn();
void result_screen_initials_a_spawn();
void result_screen_initials_b_spawn();
void result_screen_symbol_reveal_tick();
void result_screen_symbol_sprite_spawn();
void result_screen_static_sprite_tick();
typedef Vec3 NumberVec3;
typedef struct NumberPart {
    unsigned char visible;
    char pad1[5];
    short flags;
    char pad8[16];
    float fade, alpha, gain;
    char pad24[0x6c - 0x24];
    NumberVec3 position;
    char pad78[0x84 - 0x78];
    float scale_x, scale_y, depth;
} NumberPart;
typedef struct NumberObject {
    signed char kind, player, index;
    char pad3;
    void (*update)();
    char pad8[8];
    struct NumberObject *owner;
    signed char phase, step;
    char pad16[6];
    short timer;
    char pad1e[10];
    NumberVec3 position;
    int pitch, heading, spin;
    NumberVec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char active;
    unsigned char mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    NumberPart *parts[2];
} NumberObject;


void result_screen_spawn_score_digits();
void result_screen_spawn_rank_glyph();
void ranking_panel_tick_banner_reveal(void *);
void ranking_panel_spawn_result_banner();
void ranking_panel_update_label_scale();
void ranking_panel_spawn_result_label();
void ranking_panel_update_static_glyph();
void result_screen_spawn_static_glyphs(void);
void result_screen_tick_ranking_reveal();
extern int result_screen_symbol_models[];
extern int result_screen_symbol_models_alt[];
extern BannerLayout ranking_result_banner_layout;
extern const MenuLocation result_screen_row_positions[];
extern TextLine result_screen_initials_lines[];
extern char ranking_static_glyph_uv_scroll[];
extern int common_model_bank;
extern unsigned char vmu_slot_state[4];
extern unsigned char game_country_code;
extern SceneState scene_state;
extern unsigned int screen_clear_colors[3];
extern int result_screen_static_glyph_models[];
extern MatchState game_state;
extern unsigned char game_settings;
#undef B
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#undef U
#define U(p, o) (*(u8 *)((char *)(p) + (o)))
#undef S
#define S(p, o) (*(short *)((char *)(p) + (o)))
#undef W
#define W(p, o) (*(u32 *)((char *)(p) + (o)))
#undef F
#define F(p, o) (*(float *)((char *)(p) + (o)))
#undef P
#define P(p, o) (*(char **)((char *)(p) + (o)))
#undef RESOURCE
#define RESOURCE common_model_bank
#undef PORTS
#define PORTS vmu_slot_state
#undef LABEL_MODE
#define LABEL_MODE game_country_code
void ranking_tick_panel_fade(PanelFade *o)
{
    int i;
    PanelPart *front, *back;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 0;
        /* fall through */
    case 1:
        o->timer++;
        for (i = 0; i < o->count / 2; i++) {
            front = o->parts[i];
            back = o->parts[o->count / 2 + i];
            if (o->hidden_mask & (1 << i))
                continue;
            if (!(back->scale.z > 0.0f)) {
                front->active = 1;
                front->alpha += 0.1f;
                if (1.0f > front->alpha)
                    continue;
                front->alpha = 1.0f;
            } else if (o->timer / 10 > i) {
                back->active = 1;
                back->scale.z -= 100.0f;
                if (!(back->scale.z > 0.0f)) {
                    back->scale.z = 0.0f;
                    back->active = 0;
                }
            }
        }
        break;
    default:
        object_destroy_and_unlink((char *)o);
    }
}
void ranking_tick_symbol_reveal(RevealEffect *effect)
{
    int i;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 0;
        /* fall through */
    case 1:
        ++effect->timer;
        for (i = 0; i < effect->count; ++i) {
            RevealedPart *part = effect->parts[i];
            if (effect->timer / 10 <= i)
                continue;
            {
                part->active = 1;
                part->scale.z -= 0.1f;
                if (!(part->scale.z > 0.3f))
                    part->scale.z = 0.3f;
                part->scale.x = part->scale.y = part->scale.z;
            }
        }
        break;
    default:
        object_destroy_and_unlink((char *)effect);
        break;
    }
}
void ranking_spawn_score_symbols(int unused, int position, int count)
{
    GlyphPanel *panel;
    const Vec3 *origin = (const Vec3 *)(position * 52 + (unsigned int)result_screen_row_positions);
    int odd = count % 2;
    int total = count / 2 + odd;
    int i;
    int last;
    if (total > 20) {
        total = 20;
        odd = 0;
    }
    if ((panel = (GlyphPanel *)object_create_with_initializer(8, 0, total)) == 0)
        return;
    last = total - 1;
    for (i = 0; i < total; ++i) {
        GlyphModel *glyph = panel->glyphs[i];
        int graphic;
        if (odd && i == last)
            graphic = 3;
        else
            graphic = 2;
        model_bank_bind_part_origin((char *)glyph, 0, graphic, RESOURCE);
        glyph->active = 0;
        glyph->flags = 31;
        glyph->position = *origin;
        glyph->position.x += (float)(240 + 15 * i);
        glyph->position.y -= 15.0f;
        glyph->position.z += (float)i;
        glyph->scale.x = glyph->scale.y = glyph->scale.z = 1.0f;
    }
    panel->player = -1;
    panel->flags = 31;
    panel->priority = 33;
    panel->visible = 1;
    panel->tick = (void (*)())ranking_tick_symbol_reveal;
    panel->position.x /= 128.0f;
    panel->position.y /= 128.0f;
    panel->position.z = -5.0f;
    panel->scale.x = panel->scale.y = 0.0078125f;
    panel->scale.z = 0.000015624999f;
}
void ranking_tick_text_depth(PanelMotion *obj)
{
    int i;
    switch (obj->phase) {
    case 0:
        ++obj->phase;
        obj->visible = 1;
        obj->depth += 5.0f;
        for (i = 0; i < obj->count; ++i) {
            PanelPart *part = obj->parts[i];
            if (!(obj->hidden_mask & (1 << i)))
                part->active = 1;
            else
                part->active = 0;
        }
        /* fall through */
    case 1:
        switch (obj->subphase) {
        case 0:
            obj->depth -= 0.1f;
            if (!(obj->depth > -5.01f))
                ++obj->subphase;
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)obj);
        break;
    }
}
#undef B
#undef U
#undef S
#undef W
#undef F
#undef P
#undef RESOURCE
#undef PORTS
#undef LABEL_MODE
void result_screen_text_line_spawn(unused, line) int unused;
TextLine *line;
{
    Object *e;
    Part *part;
    Vec3 scale;
    float spacing;
    int n;
    int i;
    int glyph;
    n = strlen(line->text);
    if ((e = object_create_with_initializer(8, 0, n)) == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        part = e->parts[i];
        switch (line->text[i]) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            glyph = line->text[i] - 22;
            break;
        case '!':
            glyph = 37;
            break;
        case '?':
            glyph = 36;
            break;
        case '.':
            glyph = 38;
            break;
        case ',':
            glyph = 39;
            break;
        case '}':
            glyph = 40;
            break;
        case '&':
            glyph = 41;
            break;
        case ' ':
            glyph = 39;
            break;
        default:
            if ((line->text[i] >= 'A') && (line->text[i] <= 'Z')) {
                glyph = line->text[i] - 65;
            } else {
                glyph = 39;
            }
            break;
        }
        if (line->text[i] == ' ') {
            e->blanks |= 1 << i;
        }
        model_bank_bind_part_origin(part, 0, glyph + 27, common_model_bank);
        part->visible = 1;
        part->flags = 31;
        scale = line->scale;
        part->scale = scale;
        part->scale.x /= 4.0f;
        part->scale.y /= 4.0f;
        part->position = line->position;
        spacing = scale.x * 10.0f;
        if (n & 1) {
            part->position.x =
                (line->position.x - (((float)(n - 1) * spacing) / 2.0f)) + (i * spacing);
        } else {
            part->position.x =
                ((line->position.x - (spacing / 2.0f)) - ((float)(n / 2 - 1) * spacing)) +
                (i * spacing);
        }
        part->colour = line->colour;
    }
    e->player = -1;
    e->flags = 31;
    e->mode = 33;
    e->active = 0;
    e->update = (void (*)())ranking_tick_text_depth;
    e->position.x /= 128.0f;
    e->position.y /= 128.0f;
    e->position.z = -5.0f;
    e->scale.x = (e->scale.y = 0.0078125f);
    e->scale.z = 0.000015624998923158273f;
}
void result_screen_initials_a_spawn(unused, row) int unused;
int row;
{
    TextLine line;
    int i;
    line = result_screen_initials_lines[row];
    for (i = 0; i < 3; i++) {
        line.text[i] = game_state.initials_a[row][i];
    }
    result_screen_text_line_spawn(0, &line);
}
void result_screen_initials_b_spawn(unused, row) int unused;
int row;
{
    TextLine line;
    int i;
    line = result_screen_initials_lines[row];
    for (i = 0; i < 3; i++) {
        line.text[i] = game_state.initials_b[row][i];
    }
    result_screen_text_line_spawn(0, &line);
}
void result_screen_symbol_reveal_tick(p) Object *p;
{
    Part *part;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->timer = 600;
    case 1:
        part = p->parts[0];
        part->scale.y += 0.05f;
        if (!(1.0f > part->scale.y)) {
            part->scale.y = 1.0f;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
void result_screen_symbol_sprite_spawn(unused, row, symbol) int unused;
int row;
int symbol;
{
    register Object *e;
    int glyph;
    Part *part;
    Vec3 *pos;
    pos = (Vec3 *)((char *)&result_screen_row_positions[0] + row * sizeof(ResultRow));
    if ((e = object_create_with_initializer(8, 0, 1)) != 0) {
        part = e->parts[0];
        if (game_settings) {
            glyph = result_screen_symbol_models_alt[symbol];
        } else {
            glyph = result_screen_symbol_models[symbol];
        }
        model_bank_bind_part_origin(part, 0, glyph, common_model_bank);
        part->visible = 1;
        part->flags = 31;
        part->position = *pos;
        part->position.x = 0.0f;
        part->position.y -= 20.0f;
        part->scale.x = part->scale.z = 1.0f;
        part->scale.y = 0.0f;
        e->player = -1;
        e->flags = 31;
        e->mode = 33;
        e->active = 1;
        e->update = (void (*)())result_screen_symbol_reveal_tick;
        e->position.x /= 128.0f;
        e->position.y /= 128.0f;
        e->position.z = -5.01f;
        e->scale.x = (e->scale.y = 0.0078125f);
        e->scale.z = 0.000015624998923158273f;
    }
}
void result_screen_static_sprite_tick(p) Object *p;
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->timer = 600;
    case 1:
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
#undef B
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#undef UB
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#undef H
#define H(p, o) (*(short *)((char *)(p) + (o)))
#undef I
#define I(p, o) (*(int *)((char *)(p) + (o)))
#undef U
#define U(p, o) (*(unsigned int *)((char *)(p) + (o)))
#undef F
#define F(p, o) (*(float *)((char *)(p) + (o)))
#undef P
#define P(p, o) (*(char **)((char *)(p) + (o)))
#undef RESOURCE
#define RESOURCE common_model_bank
void result_screen_spawn_score_digits(int unused, int row, unsigned int value)
{
    int digits[10];
    int i, count, n, d;
    NumberVec3 *pos;
    NumberObject *e;
    NumberPart *part;
    pos = (NumberVec3 *)(row * (int)sizeof(MenuLocation) + (char *)result_screen_row_positions);
    for (i = 0; i < 10; i++) {
        digits[i] = 0;
    }
    if (value > 99999999) {
        value = 99999999;
    }
    count = 0;
    d = value / 10000000 % 10;
    if (d || count) {
        if (++count == 1)
            n = 8;
        digits[7] = d;
    }
    d = value / 1000000 % 10;
    if (d || count) {
        if (++count == 1)
            n = 7;
        digits[6] = d;
    }
    d = value / 100000 % 10;
    if (d || count) {
        if (++count == 1)
            n = 6;
        digits[5] = d;
    }
    d = value / 10000 % 10;
    if (d || count) {
        if (++count == 1)
            n = 5;
        digits[4] = d;
    }
    d = value / 1000 % 10;
    if (d || count) {
        if (++count == 1)
            n = 4;
        digits[3] = d;
    }
    d = value / 100 % 10;
    if (d || count) {
        if (++count == 1)
            n = 3;
        digits[2] = d;
    }
    d = value / 10 % 10;
    if (d || count) {
        if (++count == 1)
            n = 2;
        digits[1] = d;
    }
    d = value % 10;
    if (d || 1) {
        count++;
        if (count == 1)
            n = 1;
        digits[0] = d;
    }
    if ((e = object_create_with_initializer(8, 0, n)) == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        part = e->parts[i];
        d = digits[i] + 69;
        model_bank_bind_part_origin(part, 0, d, common_model_bank);
        part->visible = 1;
        part->flags = 31;
        part->position = *pos;
        part->position.x += 520 - 20 * i;
        part->position.y -= 15.0f;
        part->position.z += 50 + i;
        part->fade = 0.0f;
        part->alpha = 1.0f;
        part->gain = 1.0f;
        part->scale_x = 2.0f;
        part->scale_y = 1.0f;
        part->depth = 6400.0f;
    }
    e->player = -1;
    e->flags = 31;
    e->mode = 33;
    e->active = 1;
    e->update = (void (*)())result_screen_static_sprite_tick;
    e->position.x /= 128.0f;
    e->position.y /= 128.0f;
    e->position.z = -5.0f;
    e->scale.x = e->scale.y = 0.0078125f;
    e->scale.z = 0.000015624998923158273f;
}
#undef B
#undef UB
#undef H
#undef I
#undef U
#undef F
#undef P
#undef RESOURCE
void result_screen_spawn_rank_glyph(int unused, int row)
{
    NumberObject *e;
    NumberPart *part;
    NumberVec3 *pos;
    pos = (NumberVec3 *)(row * (int)sizeof(MenuLocation) + (char *)result_screen_row_positions);
    if ((e = object_create_with_initializer(8, 0, 1)) != 0) {
        part = e->parts[0];
        model_bank_bind_part_origin(part, 0, row + 17, common_model_bank);
        part->visible = 1;
        part->flags = 31;
        part->position = *pos;
        part->position.x = 0.0f;
        part->position.y -= 20.0f;
        part->scale_x = part->depth = 1.0f;
        part->scale_y = 0.0f;
        e->player = -1;
        e->flags = 31;
        e->mode = 33;
        e->active = 1;
        e->update = (void (*)())result_screen_symbol_reveal_tick;
        e->position.x /= 128.0f;
        e->position.y /= 128.0f;
        e->position.z = -5.01f;
        e->scale.x = e->scale.y = 0.0078125f;
        e->scale.z = 0.000015624998923158273f;
    }
}
#undef B
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#undef UB
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#undef H
#define H(p, o) (*(short *)((char *)(p) + (o)))
#undef I
#define I(p, o) (*(int *)((char *)(p) + (o)))
#undef U
#define U(p, o) (*(unsigned int *)((char *)(p) + (o)))
#undef F
#define F(p, o) (*(float *)((char *)(p) + (o)))
#undef P
#define P(p, o) (*(char **)((char *)(p) + (o)))
#undef RESOURCE
#define RESOURCE common_model_bank
void ranking_panel_tick_banner_reveal(void *object)
{
    NumberObject *p = object;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->timer = 600;
        p->active = 1;
        p->parts[0]->visible = 1;
        p->parts[1]->visible = 1;
        p->position.z += 5.0f;
    case 1:
        switch (p->step) {
        case 0:
            p->position.z -= 0.1f;
            if (!(p->position.z > -5.01f)) {
                p->step++;
            }
            break;
        case 1:
            p->parts[1]->depth -= 64.0f;
            if (!(p->parts[1]->depth > 0.0f)) {
                p->step++;
                p->parts[1]->depth = 0.0f;
            }
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
#undef B
#undef UB
#undef H
#undef I
#undef U
#undef F
#undef P
#undef RESOURCE
void ranking_panel_spawn_result_banner(void)
{
    int count, i;
    Obj *banner;
    Model *part;
    BannerLayout *layout = &ranking_result_banner_layout;
    count = model_bank_get_part_count(81, common_model_bank);
    if ((banner = object_create_with_initializer(8, 0, count)) == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        part = banner->models[i];
        model_bank_bind_single_part(part, i, 81, common_model_bank);
        part->active = 1;
        part->flags = 31;
        part->position = layout->position;
        part->scale = layout->scale;
        part->scale.x /= 4.0f;
        part->scale.y /= 4.0f;
    }
    banner->id = -1;
    banner->flags = 31;
    banner->kind = 33;
    banner->callback = (void (*)())ranking_panel_tick_banner_reveal;
    banner->position.x /= 128.0f;
    banner->position.y /= 128.0f;
    banner->position.z = -5.01f;
    banner->scale.x = banner->scale.y = 0.0078125f;
    banner->scale.z = 1.56249989e-05f;
}
void ranking_panel_update_label_scale(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 60;
    case 1:
        switch (e->subphase) {
        case 0:
            if (--e->timer <= 0) {
                e->subphase++;
            }
            break;
        default:
            m = e->models[0];
            m->scale.y += 0.25f;
            if (!(1.0f > m->scale.y)) {
                m->scale.y = 1.0f;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void ranking_panel_spawn_result_label(int second)
{
    Obj *o;
    Model *m;
    if ((o = object_create_with_initializer(8, 0, 1)) != 0) {
        m = o->models[0];
        model_bank_bind_part_origin(m, 0, (second ? 1 : 0) + 82, common_model_bank);
        m->active = 1;
        m->flags = 31;
        m->position.x = 200.0f;
        m->position.y = 150.0f;
        m->position.z = 6400.0f;
        m->scale.x = m->scale.z = 1.0f;
        m->scale.y = 0.0f;
        o->id = -1;
        o->flags = 31;
        o->kind = 33;
        o->enabled = 1;
        o->callback = (void (*)())ranking_panel_update_label_scale;
        o->position.x /= 128.0f;
        o->position.y /= 128.0f;
        o->position.z = -5.01f;
        o->scale.x = o->scale.y = 0.0078125f;
        o->scale.z = 1.56249989e-05f;
    }
}
void ranking_panel_update_static_glyph(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
    }
    mesh_shift_uv_with_wrap(e->models[0]->shape, ranking_static_glyph_uv_scroll);
}
void result_screen_spawn_static_glyphs(void)
{
    CanonEffect *obj;
    unsigned int i;
    register int off;
    int *table, *resource;
    if ((obj = object_create_with_initializer(5, 0, 2)) != 0) {
        resource = &common_model_bank;
        for (i = 0, off = 0, table = result_screen_static_glyph_models; i < 2; i++, off += 4) {
            model_bank_bind_single_part(*(char **)((char *)obj->models + off), 0,
                                        *(int *)((char *)table + off), *resource);
        }
        obj->visible = 1;
        obj->flags = 15;
        obj->kind = 128;
        ((signed char *)obj)[1] = -1;
        obj->update = (void (*)())ranking_panel_update_static_glyph;
    }
}
#undef B
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#undef UB
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#undef H
#define H(p, o) (*(short *)((char *)(p) + (o)))
#undef I
#define I(p, o) (*(int *)((char *)(p) + (o)))
#undef U
#define U(p, o) (*(unsigned int *)((char *)(p) + (o)))
#undef F
#define F(p, o) (*(float *)((char *)(p) + (o)))
#undef P
#define P(p, o) (*(char **)((char *)(p) + (o)))
#undef RESOURCE
#define RESOURCE common_model_bank
struct RevealScore {
    char pad[111];
    signed char symbol;
};
void result_screen_tick_ranking_reveal(void)
{
    SceneState *screen = &scene_state;
    signed char *next = &screen->paused;
    short *delay;
    int interval;
    char *state;
    int row, score_offset;
    switch ((unsigned char)*next) {
    case 0:
        ++*next;
        screen->page = 0;
        screen->count = 600;
        screen_fade_in_start(-1, 0, 30);
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
        audio_reset_playback_state();
        object_system_reset_all();
        resource_scene_bank_dispatch(9);
        stage_light_fog_apply_scene_mode(6, 0);
        camera_all_slots_reset_defaults();
        result_screen_spawn_static_glyphs();
        adxt_play_track_from_index(5);
        break;
    }
    interval = 40;
    switch ((delay = &screen->timer, (unsigned char)screen->page)) {
    case 0:
        *delay = interval;
        ++screen->page;
        ranking_panel_spawn_result_banner();
        ranking_panel_spawn_result_label(1);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (--*delay <= 0) {
            screen->timer = interval;
            ++screen->page;
            row = -(int)(unsigned char)screen->page + 6;
            result_screen_spawn_rank_glyph(0, row);
            result_screen_initials_a_spawn(0, row);
            state = (char *)&game_state;
            ranking_spawn_score_symbols(
                0, row,
                *(unsigned int *)((char *)(unsigned int)(state + 164) + (score_offset = row * 4)) /
                    10000U);
            result_screen_symbol_sprite_spawn(
                0, row, *(signed char *)(&((struct RevealScore *)state)->symbol + row));
            result_screen_spawn_score_digits(
                0, row, *(unsigned int *)((char *)(unsigned int)(state + 164) + score_offset));
        }
        break;
    }
    if (screen->count == 33)
        screen_fade_out_start(-1, 0, 30);
    if (--screen->count == 0) {
        ++screen->stage;
        screen->paused = 0;
        goto draw;
    }
draw:
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}
struct ResultScore {
    char pad[204];
    signed char symbol;
};
void result_screen_tick_record_reveal(void)
{
    SceneState *screen = &scene_state;
    signed char *next = &screen->paused;
    short *delay;
    int interval;
    char *state;
    int row, score_offset;
    switch ((unsigned char)*next) {
    case 0:
        ++*next;
        screen->page = 0;
        screen->count = 600;
        screen_fade_in_start(-1, 0, 30);
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
        audio_reset_playback_state();
        object_system_reset_all();
        resource_scene_bank_dispatch(9);
        stage_light_fog_apply_scene_mode(6, 0);
        camera_all_slots_reset_defaults();
        result_screen_spawn_static_glyphs();
        adxt_play_track_from_index(5);
        break;
    }
    interval = 40;
    switch ((delay = &screen->timer, (unsigned char)screen->page)) {
    case 0:
        *delay = interval;
        ++screen->page;
        ranking_panel_spawn_result_banner();
        ranking_panel_spawn_result_label(0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (--*delay <= 0) {
            screen->timer = interval;
            ++screen->page;
            row = -(int)(unsigned char)screen->page + 6;
            result_screen_spawn_rank_glyph(0, row);
            result_screen_initials_b_spawn(0, row);
            state = (char *)&game_state;
            ranking_spawn_score_symbols(
                0, row,
                *(unsigned int *)((char *)(unsigned int)(state + 256) + (score_offset = row * 4)) /
                    10000U);
            result_screen_symbol_sprite_spawn(
                0, row, *(signed char *)(&((struct ResultScore *)state)->symbol + row));
            result_screen_spawn_score_digits(
                0, row, *(unsigned int *)((char *)(unsigned int)(state + 256) + score_offset));
        }
        break;
    }
    if (screen->count == 33)
        screen_fade_out_start(-1, 0, 30);
    if (--screen->count == 0) {
        ++screen->stage;
        screen->paused = 0;
        goto draw;
    }
draw:
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}
