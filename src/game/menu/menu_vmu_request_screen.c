/* @unit 0c03d5e0-0c03dfe4 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_math.h"
#include "ps2_menu.h"
extern int menu_vmu_request_model_ids[];
extern int *menu_vmu_request_bank_ptrs[];

#define B(a) (*(signed char *)(a))
#define U(a) (*(unsigned char *)(a))
#define W(a) (*(int *)(a))
#define U16(a) (*(unsigned short *)(a))
#define S16(a) (*(short *)(a))
#define F32(a) (*(float *)(a))
/* Menu number glyphs and banner object spawners built on the shared object pool
   (object_create_with_initializer), plus the menu-object lock flag and a record-flag scan. */
typedef struct Glyph {
    unsigned char visible;
    char pad1[107];
    Vec3 pos;
} Glyph;
typedef struct Object {
    unsigned char flags;
    signed char player;
    signed char kind;
    char pad3;
    void (*update)(struct Object *);
    char pad8[12];
    signed char phase, step;
    char pad16[6];
    short number;
    char pad1e[10];
    float x, y, z;
    int vx, vy, vz;
    char pad40[104];
    unsigned char visible, attr;
    char padaa[2];
    short mask;
    char padae[2];
    float fade;
    char padb4[16];
    Glyph *part[13];
} Object;
typedef struct MenuEntry {
    Vec3 pos;
    int model;
} MenuEntry;

#define MENU (menu_vmu_flow[0])

extern int common_model_bank;
extern signed char game_settings;
extern MenuPad player_pad_inputs[];
extern MenuEntry menu_banner_entries[];

int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Object *, int, int);
int model_bank_bind_single_part(Glyph *, int, int, int);
void object_destroy_and_unlink(Object *);
void object_list_update_all(int);
void menu_banner_fade_tick(Object *);
void menu_glyph_release_when_locked(Object *);
int menu_record_flags_any(int);
typedef struct {
    signed char pad[2], mode, phase;
    int ready, free_mask, save_mask, net_mask, capacity, flags, slot;
    short timer;
} MenuRequest;

typedef struct MenuPhase {
    signed char reserved, state, operation, progress;
    char data[32];
    unsigned char locked, active;
} MenuPhase;

typedef struct {
    char pad[2];
    unsigned char phase, progress;
    char pad4[32];
    unsigned char locked, active;
} MenuStatus;
extern MenuStatus menu_vmu_flow[];
#define STATUS menu_vmu_flow[0]
#define SCREEN menu_vmu_page
extern unsigned char menu_vmu_page, menu_objects_locked, menu_objects_visible;
extern unsigned int screen_clear_colors[3];
extern unsigned char scene_state_mode4[];
extern unsigned char scene_state_mode5[];
extern void *memset(void *, int, unsigned int);
extern void render_refresh_background_geometry(unsigned int, unsigned int, unsigned int);
extern void object_system_reset_all(void);
extern void screen_fade_clear(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_all_slots_reset_defaults(void);
extern void audio_reset_playback_state(void);
extern void vmu_reset_all_save_data(void);
extern void resource_scene_bank_dispatch(int);
extern void anim_list_compose_model_channels(int);
extern int vmu_ready_slot_mask(void);
extern int vmu_save_slot_mask(void);
extern int vmu_five_free_blocks_mask(void);
extern int vmu_net_slot_mask(void);
extern int vmu_slot_flag36_mask(void);
extern int vmu_ready_save_capacity_mask(void);
extern int vmu_delete_save_tick(int);
extern int vmu_load_game_data_step(int);
extern int vmu_load_minigame_step(int);
void menu_vmu_screen_enter_tick(void);
void menu_vmu_screen_phase_tick(void);
void menu_vmu_request_dispatch(MenuRequest *request);
int menu_vmu_route_ready_slots(MenuRequest *p);
void menu_vmu_poll_flagged_slots(MenuRequest *s);
void menu_request_find_first_slot(MenuRequest *request);
void menu_banner_object_spawn(int kind);
void menu_number_glyphs_spawn(char kind, short number);
void menu_objects_locked_flush(void);
int menu_record_flag_8000_any(void);
void menu_vmu_ready_prompt_tick(MenuRequest *p);
void menu_vmu_slot_transfer_tick(u8 *obj);
void menu_vmu_probe_slot_flags(MenuRequest *s);
void menu_object_copy_visibility(Object *p);
void menu_visibility_object_spawn(void);
void menu_vmu_single_banner_tick(MenuRequest *p);
void menu_vmu_status_banner_tick(MenuRequest *p);
void menu_record_banner_delay_tick(MenuRequest *s);
void menu_timed_banner_delay_tick(MenuRequest *s);

void menu_vmu_screen_enter_tick(void)
{
    switch (scene_state_mode5[0]) {
    case 0:
        scene_state_mode5[0]++;
        memset((void *)menu_vmu_flow, 0, 40);
        render_refresh_background_geometry(0xff000000, 0xff000000, 0xff000000);
        object_system_reset_all();
        screen_fade_clear();
        stage_light_fog_apply_scene_mode(3, 0);
        camera_all_slots_reset_defaults();
        audio_reset_playback_state();
        vmu_reset_all_save_data();
    case 1:
        menu_vmu_screen_phase_tick();
        return;
    }
}

void menu_vmu_screen_phase_tick(void)
{
    MenuPhase *menu = (MenuPhase *)menu_vmu_flow;
    int pending;
    int zero = 0;
    switch (menu->state) {
    case 0:
        object_system_reset_all();
        audio_reset_playback_state();
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
        resource_scene_bank_dispatch(19);
        pending = game_settings;
        if (pending == 2) {
            menu->state = 3;
            menu->operation = 10;
            goto initial_progress;
        }
        if (!pending) {
            menu->state = 1;
            menu->operation = 9;
        initial_progress:
            menu->progress = zero;
            if (0U)
                menu->operation = zero;
            goto done;
        }
        menu->state = 5;
        menu->operation = zero;
        goto clear_progress;
    case 1:
        goto redraw;
    case 2:
        goto flush;
    case 3:
    redraw:
        menu_vmu_request_dispatch((MenuRequest *)&menu_vmu_flow);
        menu->active = zero;
        break;
    case 4:
    flush:
        menu->active = zero;
        object_list_update_all(5);
        menu->state = 5;
        menu->operation = zero;
    flush_progress:
        menu->progress = zero;
        goto done;
    clear_progress:
        menu->progress = zero;
        break;
    case 5:
        menu_vmu_request_dispatch((MenuRequest *)&menu_vmu_flow);
        return;
    case 6:
        menu->state = 7;
        menu->active = zero;
        menu->locked = 1;
        object_list_update_all(5);
        return;
    case 7:
        menu->active = zero;
        ++scene_state_mode4[0];
        break;
    }
    return;
done:
    return;
}

void menu_vmu_request_dispatch(MenuRequest *request)
{
    switch (request->mode) {
    case 0:
        request->mode++;
        request->phase = 0;
        menu_visibility_object_spawn();
    case 1:
        menu_vmu_probe_slot_flags(request);
        break;
    case 2:
        menu_vmu_poll_flagged_slots(request);
        break;
    case 3:
        menu_vmu_route_ready_slots(request);
        break;
    case 4:
        menu_vmu_ready_prompt_tick(request);
        break;
    case 6:
        menu_vmu_slot_transfer_tick((u8 *)request);
        break;
    case 7:
        menu_vmu_single_banner_tick(request);
        break;
    case 8:
        menu_vmu_status_banner_tick(request);
        break;
    case 9:
        menu_record_banner_delay_tick(request);
        break;
    case 10:
        menu_timed_banner_delay_tick(request);
        break;
    }
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
}

void menu_vmu_ready_prompt_tick(MenuRequest *p)
{
    if (!(((signed char)menu_vmu_route_ready_slots(p)) == 0))
        return;
    switch (p->phase) {
    case 0:
        ++p->phase;
        menu_objects_locked_flush();
        menu_banner_object_spawn(0);
        menu_banner_object_spawn(1);
        menu_number_glyphs_spawn(0, 5);
        ((struct {
            char pad[32];
            short t[1];
        } *)p)
            ->t[0] = 600;
    case 1:
        if (--((struct {
                  char pad[32];
                  short t[1];
              } *)p)
                    ->t[0] == 0 ||
            (menu_record_flag_8000_any() ? 1 : 0)) {
            if (0U)
                p->phase = 1;
            vmu_reset_all_save_data();
            menu_objects_locked_flush();
            ((unsigned char(*)[1]) & menu_vmu_page)[0][0] = 6;
        }
        break;
    }
}

void menu_vmu_slot_transfer_tick(u8 *obj)
{
    MenuRequest *p = (MenuRequest *)obj;
    int result;
    switch (p->phase) {
    case 0:
        ++p->phase;
        menu_objects_locked_flush();
    case 1:
        result = vmu_load_game_data_step(p->slot);
        switch (result) {
        case 0:
            goto advance;
        case -1:
            break;
        default:
            p->mode = 8;
            goto mode_set;
        }
        break;
    case 2:
        if ((p->net_mask = vmu_net_slot_mask()) < 0)
            break;
        if ((1 << p->slot) & p->net_mask) {
        advance:
            ++p->phase;
            break;
        }
        p->mode = 7;
    mode_set:
        goto reset;
    case 3:
        result = vmu_load_minigame_step(p->slot);
        if ((-1) != result) {
            p->mode = 7;
        reset:
            p->phase = 0;
        }
        break;
    }
}

void menu_vmu_single_banner_tick(MenuRequest *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        menu_objects_locked_flush();
        menu_banner_object_spawn(3);
        ((struct {
            char pad[32];
            short t[1];
        } *)p)
            ->t[0] = 120;
        break;
    case 1:
        if (--((struct {
                  char pad[32];
                  short t[1];
              } *)p)
                    ->t[0] == 0 ||
            (menu_record_flags_any(0x141) ? 1 : 0)) {
            menu_objects_locked_flush();
            menu_vmu_page = 6;
        }
        break;
    }
}

void menu_vmu_status_banner_tick(MenuRequest *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        menu_objects_locked_flush();
        menu_banner_object_spawn(2);
        vmu_reset_all_save_data();
        ((struct {
            char pad[32];
            short t[1];
        } *)p)
            ->t[0] = 120;
        break;
    case 1:
        if (--((struct {
                  char pad[32];
                  short t[1];
              } *)p)
                    ->t[0] == 0 ||
            (menu_record_flags_any(0x141) ? 1 : 0)) {
            menu_objects_locked_flush();
            menu_vmu_page = 6;
        }
        break;
    }
}

extern void object_destroy_and_unlink(Object *);
extern void object_list_update_all(int);

void menu_record_banner_delay_tick(MenuRequest *s)
{
    switch (s->phase) {
    case 0:
        ++s->phase;
        menu_objects_locked_flush();
        menu_banner_object_spawn(4);
        vmu_reset_all_save_data();
        ((struct {
            char pad[32];
            short t[1];
        } *)s)
            ->t[0] = 420;
        break;
    case 1:
        if (--((struct {
                  char pad[32];
                  short t[1];
              } *)s)
                    ->t[0] == 0 ||
            (menu_record_flags_any(0x8141) ? 1 : 0)) {
            menu_objects_locked_flush();
            SCREEN = 2;
        }
        break;
    }
}
void menu_timed_banner_delay_tick(MenuRequest *s)
{
    switch (s->phase) {
    case 0:
        ++s->phase;
        menu_objects_locked_flush();
        menu_banner_object_spawn(5);
        vmu_reset_all_save_data();
        ((struct {
            char pad[32];
            short t[1];
        } *)s)
            ->t[0] = 120;
        break;
    case 1:
        if (--((struct {
                  char pad[32];
                  short t[1];
              } *)s)
                  ->t[0] != 0)
            break;
        menu_objects_locked_flush();
        if (0U)
            s->phase = 1;
        SCREEN = 4;
        break;
    }
}
void menu_request_find_first_slot(MenuRequest *request)
{
    int bit;
    request->slot = 0;
    for (bit = 0; bit < 8; ++bit) {
        if ((1 << bit) & request->save_mask) {
            request->slot = bit;
            break;
        }
    }
}

int menu_vmu_route_ready_slots(MenuRequest *s)
{
    MenuStatus *status = menu_vmu_flow;
    if ((s->ready = vmu_ready_slot_mask()) < 0)
        return -1;
    if (!s->ready)
        goto no_slot;
    {
        s->save_mask = vmu_save_slot_mask();
        s->free_mask = vmu_five_free_blocks_mask();
        s->net_mask = vmu_net_slot_mask();
        s->flags = vmu_slot_flag36_mask();
        s->capacity = vmu_ready_save_capacity_mask();
        if (s->save_mask != 0) {
            menu_request_find_first_slot(s);
            status->phase = 6;
            if (0U)
                goto done; /* Keep the two phase writes separate. */
            goto done;
        }
        if (0U)
            s->phase = 1;
        if (s->free_mask) {
            status->phase = 8;
            goto done;
        }
    }
no_slot : {
    if (s->mode == 4)
        return 0;
    status->phase = 4;
}
done:
    status->progress = 0;
    return 1;
}

void menu_vmu_probe_slot_flags(MenuRequest *s)
{
    MenuStatus *status;
    unsigned char *phase;
    if ((s->ready = vmu_ready_slot_mask()) < 0)
        return;
    if ((status = &STATUS, !s->ready)) {
        if (s->mode == 4)
            return;
        status->phase = 4;
    } else {
        s->flags = vmu_slot_flag36_mask();
        phase = &status->phase;
        if (!s->flags)
            goto empty_mask;
        if (0U)
            s->phase = 1;
        *phase = 2;
        goto done;
    empty_mask:
        if (s->mode == 4)
            return;
        *(signed char *)phase = 3;
    }
done:
    status->progress = 0;
}

void menu_vmu_poll_flagged_slots(MenuRequest *s)
{
    int index, found;
    switch (s->phase) {
    case 0:
        ++s->phase;
        menu_objects_locked_flush();
        ((struct {
            char pad[32];
            short t[1];
        } *)s)
            ->t[0] = 0;
        s->slot = 0;
    case 1:
        if ((s->flags = vmu_slot_flag36_mask()) < 0)
            return;
        found = -1;
        for (index = s->slot; index < 8; ++index) {
            if (((1 << index) & s->flags) != 0) {
                found = index;
                break;
            }
        }
        if (found < 0) {
            STATUS.phase = 3;
            STATUS.progress = 0;
            return;
        }
        s->slot = found;
        ++s->phase;
    case 2:
        switch (vmu_delete_save_tick(s->slot)) {
        case 0:
            break;
        case -1:
            return;
        }
        s->phase = 1;
        ++s->slot;
        break;
    }
}

void menu_object_copy_visibility(Object *p)
{
    p->visible = menu_objects_visible;
}

void menu_visibility_object_spawn(void)
{
    Object *p;
    if ((p = object_create_with_initializer(
             5, 0,
             model_bank_get_part_count(menu_vmu_request_model_ids[0],
                                       *menu_vmu_request_bank_ptrs[0]))) != 0) {
        model_bank_bind_object_parts(p, menu_vmu_request_model_ids[0],
                                     *menu_vmu_request_bank_ptrs[0]);
        p->visible = 0;
        p->mask = 15;
        p->attr = 128;
        p->player = -1;
        p->update = menu_object_copy_visibility;
        p->x = p->y = p->z = 0.0f;
        p->vx = p->vy = p->vz = 0;
    }
}

void menu_banner_fade_tick(Object *p)
{
    if (menu_objects_locked) {
        object_destroy_and_unlink(p);
        return;
    }
    if (p->kind == 1) {
        switch (p->phase) {
        case 0:
            p->mask |= 0x400;
            p->fade = 0.0f;
            p->phase++;
            p->step = 0;
        case 1:
            switch (p->step) {
            case 0:
                p->fade += 0.05f;
                if (p->fade >= 1.0f) {
                    p->fade = 1.0f;
                    p->number = 20;
                    p->step++;
                }
                break;
            case 1:
                if (--p->number <= 0)
                    p->step++;
                break;
            default:
                p->fade -= 0.05f;
                if (p->fade <= 0.0f) {
                    p->fade = 0.0f;
                    p->step = 0;
                }
                break;
            }
            break;
        }
    }
}
void menu_banner_object_spawn(int kind)
{
    Object *p;
    menu_vmu_flow[0].locked = 0;
    menu_vmu_flow[0].active = 1;
    if ((p = object_create_with_initializer(
             5, 0,
             model_bank_get_part_count(menu_banner_entries[(signed char)kind].model,
                                       common_model_bank))) != 0) {
        model_bank_bind_object_parts(p, menu_banner_entries[(signed char)kind].model,
                                     common_model_bank);
        p->part[0]->pos = menu_banner_entries[(signed char)kind].pos;
        p->visible = 1;
        p->mask = 15;
        p->attr = 128;
        p->player = -1;
        p->update = menu_banner_fade_tick;
        p->kind = kind;
        p->x = p->y = p->z = 0.0f;
        p->vx = p->vy = p->vz = 0;
    }
}

void menu_glyph_release_when_locked(Object *p)
{
    if (menu_objects_locked)
        object_destroy_and_unlink(p);
}

void menu_number_glyphs_spawn(char kind, short number)
{
    int digits[4];
    int i, count;
    Object *p;
    Glyph *g;
    i = 0;
    while (1) {
        digits[i] = number % 10;
        if (digits[i] == 0)
            break;
        number /= 10;
        i++;
    }
    count = i;
    if ((p = object_create_with_initializer(5, 0, count)) == 0)
        return;
    p->visible = 1;
    p->mask = 15;
    p->attr = 128;
    p->player = -1;
    p->update = menu_glyph_release_when_locked;
    p->x = -40.0f;
    p->y = game_settings == 0 ? 31.0f : 32.0f;
    p->z = 0.0f;
    p->vz = 0;
    p->vx = p->vy = 0;
    p->kind = kind;
    p->number = number;
    for (i = 0; i < count; i++) {
        g = p->part[i];
        model_bank_bind_single_part(g, 0, digits[i], common_model_bank);
        if (digits[i] < 0 || digits[i] > 9)
            g->visible = 0;
        g->pos.x = -((float)i * 20.0f);
    }
}

void menu_objects_locked_flush(void)
{
    menu_objects_locked = 1;
    object_list_update_all(5);
    menu_objects_locked = 0;
}

int menu_record_flags_any(int mask)
{
    MenuPad *r;
    for (r = player_pad_inputs; r < player_pad_inputs + 4; r++)
        if (r->press0 & mask)
            return 1;
    return 0;
}

int menu_record_flag_8000_any(void)
{
    if (menu_record_flags_any(0x8000))
        return 1;
    return 0;
}
