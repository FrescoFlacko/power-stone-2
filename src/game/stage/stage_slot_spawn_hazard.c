/* @unit 0c0dbe00-0c0dc188 @fill 00 -extra=a=400 */

typedef struct {
    char pad0[2];
    signed char part; /* 0x02 */
    char pad3[17];
    signed char phase; /* 0x14 */
    signed char subphase; /* 0x15 */
    signed char substate; /* 0x16 */
    char pad17[5];
    short timer; /* 0x1c */
    char pad1e[10];
    float x; /* 0x28 */
    float y; /* 0x2c */
    float z; /* 0x30 */
    char pad34[4];
    int angle_y; /* 0x38 */
    char pad3c[108];
    signed char visible; /* 0xa8 */
    char pada9[125];
    signed char anim_flag; /* 0x126 */
    char pad127[3];
    short s12a; /* 0x12a */
    short s12c; /* 0x12c */
    short s12e; /* 0x12e */
    char pad130[748];
    unsigned char type_id; /* 0x41c */
    signed char mode; /* 0x41d */
} Obj;

extern int rand(void);
extern int stage_slot_is_unclaimed(int);
extern int stage_slot_try_claim(int);
extern void actor_set_action(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void item_animation_flags_clear(Obj *);

void stage_slot_pick_spawn_position(Obj *obj)
{
    int selected = -1;
    int n;

    while (selected == -1) {
        n = rand() % 8;
        if (stage_slot_is_unclaimed(n)) {
            selected = n;
        }
    }

    {
        float c;
        switch ((c = 600.0f, selected)) {
        case 0:
            obj->x = 75.0f;
            obj->y = 0.0f;
            obj->z = 700.0f;
            obj->angle_y = 0x4000;
            actor_set_action(obj, 23, 5);
            stage_slot_try_claim(0);
            break;
        case 1:
            obj->x = -600.0f;
            obj->y = 0.0f;
            obj->z = 500.0f;
            obj->angle_y = 0x4000;
            actor_set_action(obj, 23, 5);
            stage_slot_try_claim(1);
            break;
        case 2:
            obj->x = c;
            obj->y = 0.0f;
            obj->z = -100.0f;
            obj->angle_y = 0x4000;
            actor_set_action(obj, 23, 5);
            stage_slot_try_claim(2);
            break;
        case 3:
            obj->x = 470.0f;
            obj->y = 0.0f;
            obj->z = -770.0f;
            obj->angle_y = 0x8000;
            actor_set_action(obj, 23, 2);
            stage_slot_try_claim(3);
            break;
        case 4:
            obj->x = -470.0f;
            obj->y = 0.0f;
            obj->z = -770.0f;
            obj->angle_y = 0x8000;
            actor_set_action(obj, 23, 2);
            stage_slot_try_claim(4);
            break;
        case 5:
            obj->x = -1000.0f;
            obj->y = 0.0f;
            obj->z = -50.0f;
            obj->angle_y = 0x4000;
            actor_set_action(obj, 23, 3);
            stage_slot_try_claim(5);
            break;
        case 6:
            obj->x = -1000.0f;
            obj->y = 0.0f;
            obj->z = -50.0f;
            obj->angle_y = 0x4000;
            actor_set_action(obj, 23, 3);
            stage_slot_try_claim(6);
            break;
        case 7:
            obj->x = -1000.0f;
            obj->y = 0.0f;
            obj->z = c;
            obj->angle_y = 0x4000;
            actor_set_action(obj, 23, 4);
            stage_slot_try_claim(7);
            break;
        }
    }
}

void stage_slot_mode0_enter_wait(Obj *obj)
{
    obj->mode = 1;
    obj->subphase = 0;
    obj->substate = 0;
}

void stage_slot_mode1_claim_slot(Obj *obj)
{
    if (stage_slot_is_unclaimed(obj->part) != 0) {
        obj->mode = 2;
        obj->subphase = 0;
        obj->substate = 0;
    }
}

void stage_slot_mode2_clear_flag(Obj *obj)
{
    obj->s12e = 0;
}

void stage_slot_mode4_release_slot(Obj *obj)
{
    stage_slot_try_claim(obj->part);
    obj->s12e = 0;
    obj->mode = 5;
    obj->subphase = 0;
    obj->substate = 0;
}

void stage_slot_mode5_reenter_wait(Obj *obj)
{
    obj->mode = 1;
    obj->subphase = 0;
    obj->substate = 0;
}

void stage_slot_hazard_update(Obj *obj)
{
    switch (obj->phase) {
    case 0:
        switch (obj->subphase) {
        case 0:
            obj->type_id = 205;
            obj->mode = 2;
            item_animation_flags_clear(obj);
            obj->anim_flag = 1;
            {
                short *p = &obj->s12a;
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
            }
            obj->timer = 1;
            obj->subphase++;
        case 1:
            if (--obj->timer != 0) {
                break;
            }
            obj->s12e = 0;
            obj->visible = 0;
            obj->y = 20.0f;
            obj->z += 30.0f;
            obj->phase++;
            obj->subphase = 0;
            break;
        }
        break;
    case 1:
        switch (obj->mode) {
        case 0:
            stage_slot_mode0_enter_wait(obj);
            break;
        case 1:
            stage_slot_mode1_claim_slot(obj);
            break;
        case 2:
            stage_slot_mode2_clear_flag(obj);
            break;
        case 4:
            stage_slot_mode4_release_slot(obj);
            break;
        case 5:
            stage_slot_mode5_reenter_wait(obj);
            break;
        case 7:
        case 3:
        case 6:
        case 9:
        case 10:
        case 11:
            obj->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(obj);
        break;
    }
}
