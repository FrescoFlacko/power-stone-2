/* @unit 0c050df8-0c0517e0 @fill 00 -extra=a=400 */
typedef struct {
    signed char visible;
    char pad1[5];
    short flags;
    char pad8[100];
    float x, y;
} Sprite;

typedef struct {
    char pad0[20];
    signed char phase;
    char pad15[7];
    short timer;
    short toggle;
    char pad20[136];
    signed char visible;
    char pada9[51];
    Sprite *sprites[2];
} StatusTask;

typedef struct {
    char pad0[20];
    signed char phase;
    char pad15[7];
    short timer;
    short toggle;
    char pad20[136];
    signed char visible;
    char pada9[43];
    Sprite *sprites[2];
} StatusTask2;

typedef struct {
    char pad0[20];
    signed char phase;
    char pad15[7];
    short timer;
    short toggle;
    char pad20[136];
    signed char visible;
    char pada9[67];
    Sprite *sprites[4];
} StatusTask4;

typedef struct {
    char pad0[20];
    signed char phase;
    char pad15[7];
    short timer;
    short toggle;
    char pad20[136];
    signed char visible;
    char pada9[27];
    Sprite *sprite;
} StatusTask1;

typedef struct {
    char pad0;
    signed char flag1;
    char pad2[2];
    void (*update)(StatusTask1 *);
    char pad8[32];
    float sx, sy, depth;
    char pad34[12];
    float scale_y, scale_x, scale_z;
    char pad4c[93];
    signed char mode;
    char padaa[2];
    short flags;
    char padae[22];
    Sprite *sprite;
} StatusObj;

extern unsigned char vmu_slot_state[4];
extern signed char ui_vmu_indicator_frames[];
extern int common_model_bank;
extern int stage_opening_spinner_count;
extern int stage_opening_spinner_kinds[];
extern char stage_opening_world_position[];
extern signed char selection_team_rule;
extern signed char game_mode;
extern signed char data_0c5429cb;

extern void object_destroy_and_unlink();
extern void model_bank_bind_single_part();
extern StatusObj *object_create_with_initializer(int, int, int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern int round_mode_is_seven(void);
extern void effect_spawn_rising_spinner(int, int);
extern void overlay_fade_sprite_spawn(void);
extern void scene_timed_graphic_spawn(void);
extern void scene_spawn_fading_graphic(void);
extern void scene_spawn_route_motion_sprites(void);
extern void scene_spawn_route_growth_sprites(void);
extern void stage_store_world_position(void *);
extern unsigned char game_country_code;

void ui_vmu_tick_summary_sprite(StatusTask1 *e);

void ui_vmu_tick_outer_pair(StatusTask *e)
{
    Sprite *sp, *sq, *h;
    int frame;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->timer = 30;
        e->toggle = 0;
        e->phase++;
    case 1:
        if (--e->timer != 0)
            break;
        e->timer = 30;
        switch (e->toggle) {
        case 0:
            e->toggle = 1;
            h = e->sprites[0];
            h->visible = 0;
            h = e->sprites[1];
            h->visible = 0;
            break;
        case 1:
            e->toggle = 0;
            if (vmu_slot_state[0] >= 2) {
                switch (vmu_slot_state[0]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                sp = e->sprites[0];
                model_bank_bind_single_part(sp, 0, frame, common_model_bank);
                sp->visible = 1;
                sp->flags = 31;
                sp->x = -220.0f;
                sp->y = -180.0f;
            } else {
                h = e->sprites[0];
                h->visible = 0;
            }
            if (vmu_slot_state[2] >= 2) {
                switch (vmu_slot_state[2]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                sq = e->sprites[1];
                model_bank_bind_single_part(sq, 0, frame, common_model_bank);
                sq->visible = 1;
                sq->flags = 31;
                sq->x = 220.0f;
                sq->y = -180.0f;
            } else {
                h = e->sprites[1];
                h->visible = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_vmu_tick_center_pair(StatusTask2 *e)
{
    Sprite *sp, *sq, *h;
    int frame;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->timer = 30;
        e->toggle = 0;
        e->phase++;
    case 1:
        if (--e->timer != 0)
            break;
        e->timer = 30;
        switch (e->toggle) {
        case 0:
            e->toggle = 1;
            h = e->sprites[0];
            h->visible = 0;
            h = e->sprites[1];
            h->visible = 0;
            break;
        case 1:
            e->toggle = 0;
            if (vmu_slot_state[0] >= 2) {
                switch (vmu_slot_state[0]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                sp = e->sprites[0];
                model_bank_bind_single_part(sp, 0, frame, common_model_bank);
                sp->visible = 1;
                sp->flags = 31;
                sp->x = -220.0f;
                sp->y = -180.0f;
            } else {
                h = e->sprites[0];
                h->visible = 0;
            }
            if (vmu_slot_state[1] >= 2) {
                switch (vmu_slot_state[1]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                sq = e->sprites[1];
                model_bank_bind_single_part(sq, 0, frame, common_model_bank);
                sq->visible = 1;
                sq->flags = 31;
                sq->x = 220.0f;
                sq->y = -180.0f;
            } else {
                h = e->sprites[1];
                h->visible = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_vmu_tick_four_slots(StatusTask4 *e)
{
    Sprite *s0, *s1, *s2, *s3, *h;
    int frame;
    float right_column_x;
    unsigned char *p;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->timer = 30;
        e->toggle = 0;
        e->phase++;
    case 1:
        if (--e->timer != 0)
            break;
        e->timer = 30;
        switch (e->toggle) {
        case 0:
            e->toggle = 1;
            h = e->sprites[0];
            h->visible = 0;
            h = e->sprites[1];
            h->visible = 0;
            h = e->sprites[2];
            h->visible = 0;
            h = e->sprites[3];
            h->visible = 0;
            break;
        case 1:
            e->toggle = 0;
            if (vmu_slot_state[0] >= 2) {
                switch (vmu_slot_state[0]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                s0 = e->sprites[0];
                model_bank_bind_single_part(s0, 0, frame, common_model_bank);
                s0->visible = 1;
                s0->flags = 31;
                s0->x = -230.0f;
                s0->y = -160.0f;
            } else {
                h = e->sprites[0];
                h->visible = 0;
            }
            if (vmu_slot_state[1] >= 2) {
                switch (vmu_slot_state[1]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                s1 = e->sprites[1];
                model_bank_bind_single_part(s1, 0, frame, common_model_bank);
                s1->visible = 1;
                s1->flags = 31;
                s1->x = -230.0f;
                s1->y = -210.0f;
            } else {
                h = e->sprites[1];
                h->visible = 0;
            }
            p = &vmu_slot_state[2];
            if ((right_column_x = 230.0f), *p >= 2) {
                switch (*p) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                s2 = e->sprites[2];
                model_bank_bind_single_part(s2, 0, frame, common_model_bank);
                s2->visible = 1;
                s2->flags = 31;
                s2->x = right_column_x;
                s2->y = -160.0f;
            } else {
                h = e->sprites[2];
                h->visible = 0;
            }
            if (vmu_slot_state[3] >= 2) {
                switch (vmu_slot_state[3]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                s3 = e->sprites[3];
                model_bank_bind_single_part(s3, 0, frame, common_model_bank);
                s3->visible = 1;
                s3->flags = 31;
                s3->x = right_column_x;
                s3->y = -210.0f;
            } else {
                h = e->sprites[3];
                h->visible = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_vmu_tick_lower_pair(StatusTask *e)
{
    Sprite *sp, *sq, *h;
    int frame;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->timer = 30;
        e->toggle = 0;
        e->phase++;
    case 1:
        if (--e->timer != 0)
            break;
        e->timer = 30;
        switch (e->toggle) {
        case 0:
            e->toggle = 1;
            h = e->sprites[0];
            h->visible = 0;
            h = e->sprites[1];
            h->visible = 0;
            break;
        case 1:
            e->toggle = 0;
            if (vmu_slot_state[0] >= 2) {
                switch (vmu_slot_state[0]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                sp = e->sprites[0];
                model_bank_bind_single_part(sp, 0, frame, common_model_bank);
                sp->visible = 1;
                sp->flags = 31;
                sp->x = -230.0f;
                sp->y = -210.0f;
            } else {
                h = e->sprites[0];
                h->visible = 0;
            }
            if (vmu_slot_state[1] >= 2) {
                switch (vmu_slot_state[1]) {
                case 2:
                case 3:
                case 4:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 5:
                    frame = ui_vmu_indicator_frames[3];
                    break;
                case 6:
                    frame = ui_vmu_indicator_frames[4];
                    break;
                }
                sq = e->sprites[1];
                model_bank_bind_single_part(sq, 0, frame, common_model_bank);
                sq->visible = 1;
                sq->flags = 31;
                sq->x = 230.0f;
                sq->y = -210.0f;
            } else {
                h = e->sprites[1];
                h->visible = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_vmu_tick_summary_sprite(StatusTask1 *e)
{
    Sprite *sp, *h;
    int frame;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->timer = 30;
        e->toggle = 0;
        e->phase++;
    case 1:
        if (--e->timer != 0)
            break;
        e->timer = 30;
        switch (e->toggle) {
        case 0:
            e->toggle = 1;
            h = e->sprite;
            h->visible = 0;
            break;
        case 1:
            e->toggle = 0;
            if (vmu_slot_state[0] >= 2 || vmu_slot_state[1] >= 2 || vmu_slot_state[2] >= 2 ||
                vmu_slot_state[3] >= 2) {
                switch (game_country_code) {
                case 0:
                    frame = ui_vmu_indicator_frames[2];
                    break;
                case 1:
                    frame = ui_vmu_indicator_frames[7];
                    break;
                default:
                    frame = ui_vmu_indicator_frames[12];
                    break;
                }
                sp = e->sprite;
                model_bank_bind_single_part(sp, 0, frame, common_model_bank);
                sp->visible = 1;
                sp->flags = 31;
                sp->x = -234.0f;
                sp->y = -178.0f;
            } else {
                h = e->sprite;
                h->visible = 0;
            }
            break;
        default:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_vmu_spawn_summary_sprite(void)
{
    StatusObj *o;
    Sprite *sp;
    if ((o = object_create_with_initializer(8, 0, 1)) != 0) {
        o->update = ui_vmu_tick_summary_sprite;
        o->flag1 = -1;
        o->sx /= 320.0f;
        o->sy /= 320.0f;
        o->depth = -2.0f;
        o->scale_y = o->scale_x = 0.003125f;
        o->scale_z = 1.5625e-09f;
        o->flags = 31;
        o->mode = 33;
        sp = o->sprite;
        model_bank_bind_single_part(sp, 0, ui_vmu_indicator_frames[0], common_model_bank);
        sp->visible = 0;
        sp->flags = 31;
        sp->x = -234.0f;
        sp->y = -178.0f;
    }
}

void stage_spawn_opening_effects(void)
{
    register int i;
    register int *tbl;
    register int *cnt;
    int mode;
    stage_store_world_position(stage_opening_world_position);
    stage_light_fog_apply_scene_mode(4, 0);
    cnt = &stage_opening_spinner_count;
    tbl = stage_opening_spinner_kinds;
    i = 0;
    goto test;
body:
    effect_spawn_rising_spinner(i, tbl[i]);
    i++;
test:
    if (i >= *cnt)
        goto done;
    goto body;
done:
    if (!selection_team_rule) {
        overlay_fade_sprite_spawn();
        scene_timed_graphic_spawn();
        scene_spawn_fading_graphic();
        scene_spawn_route_motion_sprites();
        scene_spawn_route_growth_sprites();
    }
    mode = game_mode;
    if (mode == 0 || mode == 4 || mode == 2) {
        if (data_0c5429cb != 0 && round_mode_is_seven() == 0)
            ui_vmu_spawn_summary_sprite();
    }
}
