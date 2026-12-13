/* @unit 0c14c350-0c14c5c8 @fill 00 */
#include "ps2_math.h"
int model_bank_bind_part_origin(int a4, int a5, int a6, int a7);

void effect_orb_set_part_frame(int a4, int a5, int a6, int a7);

int model_bank_bind_part_origin(int a4, int a5, int a6, int a7);

extern char player_model_banks_b[];

void effect_orb_set_part_frame(int owner, int model, int first_frame, int frame_offset)
{
    model_bank_bind_part_origin(model, first_frame + frame_offset, 10,
                                *((int *)(((owner << 2) << 1) + player_model_banks_b)));
}

void object_destroy_and_unlink(int);

void vec3_scale_components(int, float, float, float);

void vector3_add(int, int, int);
void vector3_subtract(int, int, int);
float vector3_length(int);
float vector3_normalize_and_get_length(int);

void effect_spawn_scatter_particle(int);

void effect_spawn_spinning_attachment(int, int, int, int, int);

void effect_spawn_orb_impact_burst(int);

typedef struct {
    char pad[136];
    float scale;
} OrbPart;
typedef struct {
    Vec3 point;
    float distance;
} OrbTarget;
typedef struct {
    char pad0[1];
    signed char owner, kind;
    char pad3[17];
    signed char phase, state;
    char pad22[6];
    short timer, initial_timer, frame, frame_timer;
    char pad36[4];
    Vec3 position;
    char pad52[36];
    Vec3 origin;
    char pad100[72];
    short flags;
    char pad174[6];
    float alpha, alpha_y, alpha_z;
    char pad192[4];
    OrbPart *parts[2];
    char pad204[848];
    OrbTarget target;
} Orb;

void effect_orb_travel_tick(int obj)
{
    register Orb *orb = (Orb *)obj;
    register OrbTarget *target = &orb->target;
    register unsigned int part_bytes = sizeof(orb->parts);
    unsigned int i;
    float d, s;
    Vec3 v;
    switch (orb->phase) {
    case 0:
        ++orb->phase;
        orb->state = 0;
        orb->timer = orb->initial_timer;
        orb->frame_timer = 3;
    case 1:
        if (--orb->frame_timer <= 0) {
            register unsigned int i;
            orb->frame_timer = 3;
            ++orb->frame;
            orb->frame &= 3;
            i = 0;
            goto check_frame_part;
        update_frame_part:
            effect_orb_set_part_frame(orb->owner, (int)(*(OrbPart **)((char *)orb->parts + i)), 4,
                                      orb->frame);
            i += sizeof(orb->parts[0]);
        check_frame_part:
            if (i < part_bytes)
                goto update_frame_part;
        }
        switch (orb->state) {
        case 0:
            if (--orb->timer <= 0)
                ++orb->state;
            break;
        case 1:
            ++orb->timer;
            switch (orb->kind) {
            case 0:
                if (orb->timer & 3)
                    effect_spawn_scatter_particle((int)orb);
                break;
            case 16:
                if ((orb->timer & 7) == 7)
                    effect_spawn_scatter_particle((int)orb);
                break;
            default:
                break;
            }
            vector3_subtract((int)&v, (int)target, (int)&orb->origin);
            vector3_normalize_and_get_length((int)&v);
            vec3_scale_components((int)&v, 80.0f, 80.0f, 80.0f);
            vector3_add((int)&orb->position, (int)&orb->position, (int)&v);
            vector3_subtract((int)&v, (int)&orb->position, (int)&orb->origin);
            d = vector3_length((int)&v);
            if (!(target->distance > d)) {
                s = target->distance / d;
                vec3_scale_components((int)&v, s, s, s);
                vector3_add((int)&orb->position, (int)&orb->origin, (int)&v);
                d = target->distance;
                orb->timer = 10;
                switch (orb->kind) {
                case 0:
                case 16:
                    effect_spawn_spinning_attachment((int)orb, -1, 30, 0, (int)target);
                    effect_spawn_orb_impact_burst((int)orb);
                    break;
                default:
                    break;
                }
                ++orb->state;
            }
            i = 0;
            s = d / 3000.0f;
            goto check_scale_part;
        update_scale_part:
            (*(OrbPart **)((char *)orb->parts + i))->scale = s;
            i += sizeof(orb->parts[0]);
        check_scale_part:
            if (i < part_bytes)
                goto update_scale_part;
            break;
        case 2:
            if (--orb->timer <= 0) {
                orb->flags |= 0x200;
                orb->alpha = orb->alpha_y = orb->alpha_z = 1.0f;
                ++orb->state;
            }
            break;
        default:
            orb->alpha -= 0.1f;
            if (orb->alpha <= 0.0f) {
                object_destroy_and_unlink((int)orb);
                break;
            }
            orb->alpha_y = orb->alpha_z = orb->alpha;
            break;
        }
        break;
    }
}
