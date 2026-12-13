/* @unit 0c05fa74-0c05ffa4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
/* Stage scene loader: stepwise fade out, stop the display, load the requested scene (unless already
   current), rebuild the render state, then fade back in and report completion. */
extern SceneState scene_state;
extern ScreenRenderState screen_render_state;
extern void object_system_reset_all(void);
extern void resource_scene_bank_dispatch(int);
extern void texture_manager_reset(void);
extern void system_vblank_callbacks_clear(void);
extern void kamui_display_mode_configure(int, int, int);
extern void render_palette_bank_reload(void);
extern void texture_set_slot_base(int);
extern void debug_text_init(void);
extern void debug_text_enable_margin_wrap(void);
extern void material_texture_state_reset(void);
extern void render_light_build_falloff_table(void);
extern void screen_fade_render_init(void);
extern void perf_profile_reset(void);
extern void display_transition_noop(void);
extern void system_register_vblank_callbacks(void);

int scene_stage_load_step(int scene)
{
    ScreenRenderState *r = &screen_render_state;
    SceneState *f = &scene_state;
    unsigned char *step = &f->style;
    switch (*step) {
    case 0:
        object_system_reset_all();
        resource_scene_bank_dispatch(35);
        texture_manager_reset();
        system_vblank_callbacks_clear();
    case 1:
    case 2:
        if (f->style != 0)
            r->busy = 1;
        f->style++;
        break;
    case 3:
        if (f->selector != scene) {
            r->busy = 1;
            f->selector = scene;
            kamui_display_mode_configure(scene, 0x80, 1);
            render_palette_bank_reload();
            texture_manager_reset();
            texture_set_slot_base(0);
            texture_set_slot_base(0);
            debug_text_init();
            debug_text_enable_margin_wrap();
            material_texture_state_reset();
            render_light_build_falloff_table();
            screen_fade_render_init();
            perf_profile_reset();
            display_transition_noop();
            f->style++;
            break;
        }
        *step = 99;
        break;
    case 4:
    case 5:
        r->busy = 0;
        f->style++;
        break;
    case 6:
        system_register_vblank_callbacks();
    default:
        resource_scene_bank_dispatch(34);
        f->style = 0;
        return 1;
    }
    return 0;
}

/* manual: retain the menu sequence base across its state updates. */
typedef struct {
    char pad0[4];
    signed char mode, phase, page, state, substate;
    char pad9[9];
    short selection, timer, timeout;
    char pad18[0x294 - 24];
    int enabled;
} MenuSequence;
extern void audio_reset_playback_state(void);
extern void object_list_update_all(int);
extern void screen_fade_clear(void);
extern int mode_menu_find_pad_pressed(int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_all_slots_reset_defaults(void);
extern void continue_menu_spawn_markers(void);
extern void audio_play_player_sound(int, int);
extern void anim_list_compose_model_channels(int);
extern unsigned int screen_clear_colors[3];
void continue_menu_update_sequence(void)
{
    int button;
    MenuSequence *seq = (MenuSequence *)&scene_state;

    signed char *phase = &seq->phase;
    switch ((unsigned char)*phase) {
    case 0:
        (*phase)++;
        seq->page = 0;
        seq->state = 0;
        seq->selection = 0;
        seq->timer = 0;
        seq->timeout = 1800;
        object_system_reset_all();
        screen_fade_clear();
        stage_light_fog_apply_scene_mode(3, 0);
        resource_scene_bank_dispatch(35);
        camera_all_slots_reset_defaults();
        audio_reset_playback_state();
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff000000;
        if (!seq->enabled) {
            seq->mode++;
            seq->phase = 0;
            seq->page = 0;
            seq->state = 0;
            seq->substate = 0;
            seq->selection = 0;
            seq->timer = 0;
            seq->timeout = 0;
            object_system_reset_all();
            return;
        }
    case 1:
        break;
    default:
        return;
    }
    seq->timeout--;
    if (seq->timeout <= 0 && seq->page == 0 && (unsigned char)seq->state == 1) {
        seq->state = 2;
        seq->selection = 1;
        seq->timer = 60;
    }
    switch ((unsigned char)seq->page) {
    case 0:
        switch ((unsigned char)seq->state) {
        case 0:
            if (scene_stage_load_step(19)) {
                continue_menu_spawn_markers();
                seq->state++;
            }
            break;
        case 1:
            button = mode_menu_find_pad_pressed(0x2000);
            if (button) {
                seq->selection--;
                if (seq->selection < 0)
                    seq->selection = 2;
                audio_play_player_sound(button, 6);
            } else {
                button = mode_menu_find_pad_pressed(0x1000);
                if (button) {
                    seq->selection++;
                    if (seq->selection > 2)
                        seq->selection = 0;
                    audio_play_player_sound(button, 6);
                }
            }
            button = mode_menu_find_pad_pressed(0x8101);
            if (button) {
                audio_play_player_sound(button, 2);
                switch (seq->selection) {
                case 0:
                    seq->page = 1;
                    seq->state = 0;
                    seq->substate = 0;
                    object_system_reset_all();
                    break;
                case 1:
                case 2:
                    seq->state++;
                    seq->timer = 60;
                    break;
                }
            }
            break;
        case 2:
            seq->timer--;
            if (seq->timer <= 0)
                seq->state++;
            break;
        case 3:
            switch (seq->selection) {
            case 1:
                if (scene_stage_load_step(19))
                    seq->state++;
                break;
            case 2:
                if (scene_stage_load_step(9))
                    seq->state++;
                break;
            }
            break;
        default:
            seq->mode++;
            seq->phase = 0;
            seq->page = 0;
            seq->state = 0;
            seq->substate = 0;
            seq->selection = 0;
            seq->timer = 0;
            seq->timeout = 0;
            return;
        }
        break;
    default:
        switch ((unsigned char)seq->state) {
        case 0:
            if (scene_stage_load_step(9)) {
                continue_menu_spawn_markers();
                seq->state++;
                seq->timer = 300;
            }
            break;
        case 1:
            seq->timer--;
            if (seq->timer <= 0) {
                seq->page = 0;
                seq->state = 0;
                seq->substate = 0;
                object_system_reset_all();
            }
        }
    }
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
}

extern const float continue_marker_stage_heights[];
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[18];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
};
extern int common_model_bank;
#define STAGE_HEIGHT (continue_marker_stage_heights)
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void continue_menu_tick_resource_marker(Obj *);

void ui_spawn_resource_marker(int, int);
void ui_spawn_stage_marker(void);

void continue_menu_spawn_markers(void)
{
    ui_spawn_resource_marker(0, 0);
    ui_spawn_resource_marker(1, 0);
    ui_spawn_resource_marker(2, 0);
    ui_spawn_resource_marker(3, 0);
    ui_spawn_resource_marker(5, 1);
    ui_spawn_stage_marker();
}

void continue_menu_tick_resource_marker(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
    case 1:
        /* The continue menu reads the byte at SceneState.paused as an unsigned page. */
        if (o->variant == *(unsigned char *)((signed char *)&scene_state + 6))
            o->visible = 1;
        else
            o->visible = 0;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void ui_spawn_resource_marker(int res, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(res, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, res, common_model_bank);
        o->id = -1;
        o->callback = continue_menu_tick_resource_marker;
        o->fade = 15;
        o->s169 = 33;
        o->variant = variant;
    }
}

void ui_stage_marker_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
    case 1:
        e->position.y = STAGE_HEIGHT[scene_state.count];
        if (!scene_state.paused && (scene_state.page != 2 || (scene_state.timer & 6)))
            e->visible = 1;
        else
            e->visible = 0;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_spawn_stage_marker(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(4, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 4, common_model_bank);
        o->id = -1;
        o->callback = ui_stage_marker_tick;
        o->position.x = -215.0f;
        o->position.z = 2.0f;
        o->fade = 15;
        o->s169 = 33;
    }
}
