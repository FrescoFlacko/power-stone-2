/* @unit 0c15dd90-0c15df9c @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[20];
    short timer, w30, start;
    char pad34[6];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[0xa9 - 76];
    unsigned char s169;
    char pad170[2];
    short fade;
};
typedef struct {
    int res;
    short delay;
    short pad6;
    Vec3 position;
} Piece;
extern const Piece effect_screen_sprite_group_pieces[];
extern const Piece effect_screen_sprite_lead_piece;
extern const Piece effect_screen_sprite_pieces[3];
extern const Vec3 effect_screen_sprite_group_scale;
extern signed char game_settings;
extern signed char screen_sprite_group_mode;
/* The two dead `if (0U)` stores to UI_RES below emit no code; they give the
   symbol's address node the colouring weight the original constant had. */
extern int screen_bar_resource_bank;
#define UI_RES screen_bar_resource_bank
#define TITLE_MODE screen_sprite_group_mode
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void effect_screen_sprite_stretch_tick(Obj *);
extern void effect_screen_sprite_bob_tick(Obj *);

void effect_screen_sprite_group_spawn(short start)
{
    Obj *o;
    int i;
    int res;
    int mode;
    int j;
    if (0U) {
        o->fade = 31;
        game_settings = 33;
        UI_RES = 0;
    }
    i = 0;
    do {
        res = effect_screen_sprite_group_pieces[i].res;
        mode = game_settings;
        if (mode) {
            if (mode == 1)
                res += 4;
            else
                res = res + 8;
        }
        if (res >= 10)
            res = res + 6;
        if ((o = object_create_with_initializer(8, 0, model_bank_get_part_count(res, UI_RES))) !=
            0) {
            if (0U)
                UI_RES = 0;
            model_bank_bind_object_parts(o, res, UI_RES);
            o->fade = 31;
            o->s169 = 33;
            o->id = 0xff;
            o->callback = effect_screen_sprite_stretch_tick;
            o->variant = i;
            o->start = start;
            o->timer = effect_screen_sprite_group_pieces[i].delay + start;
            o->position = effect_screen_sprite_group_pieces[i].position;
            o->scale = effect_screen_sprite_group_scale;
        }
    } while (++i < 4);
    switch (TITLE_MODE) {
    case 1:
    default:
        if ((o = object_create_with_initializer(8, 0, model_bank_get_part_count(18, UI_RES))) !=
            0) {
            model_bank_bind_object_parts(o, 18, UI_RES);
            o->fade = 31;
            o->s169 = 33;
            o->id = 0xff;
            o->callback = effect_screen_sprite_bob_tick;
            o->variant = 0;
            o->start = start;
            o->timer = effect_screen_sprite_lead_piece.delay + start;
            o->position = effect_screen_sprite_lead_piece.position;
            o->scale = effect_screen_sprite_group_scale;
        }
        break;
    case 2:
        if (0U)
            res = effect_screen_sprite_pieces[0].res;
        if (0U)
            game_settings = 3;
        j = 0;
        do {
            res = effect_screen_sprite_pieces[j].res;
            if ((o = object_create_with_initializer(8, 0,
                                                    model_bank_get_part_count(res, UI_RES))) == 0)
                goto next_piece;
            {
                model_bank_bind_object_parts(o, res, UI_RES);
                o->fade = 31;
                o->s169 = 33;
                o->id = 0xff;
                o->callback = effect_screen_sprite_bob_tick;
                o->variant = j + 1;
                o->start = start;
                o->timer = effect_screen_sprite_pieces[j].delay + start;
                o->position = effect_screen_sprite_pieces[j].position;
                o->scale = effect_screen_sprite_group_scale;
            }
        next_piece:
            ++j;
        } while ((unsigned int)j < 3u);
        break;
    }
    if (0U)
        game_settings = start;
}
