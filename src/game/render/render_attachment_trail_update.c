/* @unit 0c158ed4-0c15a104 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Work {
    char pad0[8];
    char *model;
    char pad12[92];
    int bank;
    Vec3 anchor;
    char pad120[1744];
    Vec3 trail[12];
} Work;
typedef struct Effect {
    signed char flags, id;
    char pad2[2];
    void (*update)(struct Effect *);
    char pad8[12];
    signed char state, phase, mode;
    char pad23[7];
    short timer, tag;
    char pad34[6];
    Vec3 position;
    char pad52[116];
    signed char visible;
    char pad169[11];
    float color[3];
    char pad192[4];
    Work *work;
} Effect;
typedef struct Part {
    char pad0[130];
    unsigned char tag;
} Part;
typedef struct Player {
    char pad0[20];
    signed char mode;
    char pad21[175];
    Part *parts[21];
    Part *primary;
    char pad11c[13817];
    signed char action;
    char tail[546];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern float render_trail_blend_weights[6][3];
extern float attachment_trail_mode10_scales[5], attachment_trail_mode20_scales[6],
    attachment_trail_mode30_scales[3], attachment_trail_mode30_second_scales[3],
    attachment_trail_mode40_scales[6], attachment_trail_mode50_scales[6],
    attachment_trail_mode50_second_scales[6];
extern void object_destroy_and_unlink(Effect *);
extern void matrix_select_stack(int);
extern void matrix_load_scalar_bank(int);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern float vector3_length(Vec3 *);
void render_tick_attachment_trail_mesh(Effect *o);
void render_update_attachment_trail(Effect *o)
{
    Player *p = &player_table[o->id];
    int t;
    t = p->mode;
    if (t != 0 && t != 2) {
        object_destroy_and_unlink(o);
        return;
    }
    if (p->mode != 2) {
        t = p->action;
        if (t != 7 && t != 26 && t != 12 && t != 19 && t != 20) {
            object_destroy_and_unlink(o);
            return;
        }
    }
    if (o->tag != p->primary->tag) {
        if (o->timer > 8) {
            o->timer = 8;
            o->tag = p->primary->tag;
        }
    }
    render_tick_attachment_trail_mesh(o);
}
/* SHCMDL coloring proof:
 * 1) register Effect *o (w=65571, pri=65109 -> R13) and register Work *w
 *    (w=65704, pri=65237 -> R14) require C89 register (+65535); without
 *    register their raw weights (36 and 169) fall below callee/float temps
 *    (0.5f w=78, vec3_scale_components w=65, vector3_add w=60) and cost jumps to 1349.
 * 2) Splitting the x-row (*v = E; if (mx.x < *v)) triggers the FR3 cache-hit
 *    select before mx.x so mx.x picks ROM's FR2 instead of FR1, adding +4 to v
 *    (w 56->60) which pushes node 214 (deg 21, sum 131771->131775) from pri
 *    -6266 to -6267. Nine depth-1 loop-scoped copy-coalesced Work *work = w
 *    locals (+2 each = +18, w 65686->65704) push nodes 190..204 (deg 21, sum
 *    131715->131733 = 21*6273) from pri -6266 to -6267 to re-tie with node 214
 *    (sum 131793 < 21*6276, stays -6267) at zero extra instructions.
 */
void render_tick_attachment_trail_mesh(register Effect *o)
{
    register Work *w;
    signed char n[3];
    Vec3 pts[4];
    Vec3 mx, mn;
    float factor, second, fade, r1, r2;
    float *v;
    w = o->work;
    switch (o->state) {
    case 0:
        switch (o->phase) {
        case 0:
            o->visible = 0;
            matrix_select_stack(1);
            matrix_load_scalar_bank(w->bank);
            matrix_transform_point_xyz(&o->position, &pts[0]);
            matrix_transform_point_xyz(&w->anchor, &pts[1]);
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            *(int *)&pts[0].x |= 1;
            *(int *)&pts[1].x |= 1;
            o->phase++;
            break;
        default:
            matrix_select_stack(1);
            matrix_load_scalar_bank(w->bank);
            matrix_transform_point_xyz(&o->position, &pts[0]);
            matrix_transform_point_xyz(&w->anchor, &pts[1]);
            pts[2] = w->trail[0];
            pts[3] = w->trail[1];
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            vector3_subtract(&pts[2], &pts[2], &pts[0]);
            vector3_subtract(&pts[3], &pts[3], &pts[1]);
            vec3_scale_components(&pts[2], 0.2f, 0.2f, 0.2f);
            vec3_scale_components(&pts[3], 0.2f, 0.2f, 0.2f);
            for (n[0] = 1; n[0] < 6; n[0]++) {
                {
                    Work *work = w;
                    work->trail[n[0] * 2] = work->trail[(n[0] - 1) * 2];
                }
                w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
                vector3_add(&w->trail[n[0] * 2], &w->trail[n[0] * 2], &pts[2]);
                vector3_add(&w->trail[n[0] * 2 + 1], &w->trail[n[0] * 2 + 1], &pts[3]);
            }
            matrix_transform_point_xyz(&o->position, &pts[0]);
            matrix_transform_point_xyz(&w->anchor, &pts[1]);
            pts[2] = w->trail[0];
            pts[3] = w->trail[1];
            vector3_subtract(&pts[2], &pts[2], &pts[0]);
            vector3_subtract(&pts[3], &pts[3], &pts[1]);
            vec3_scale_components(&pts[2], 0.04347826f, 0.04347826f, 0.04347826f);
            vec3_scale_components(&pts[3], 0.04347826f, 0.04347826f, 0.04347826f);
            *(int *)&pts[0].x |= 1;
            *(int *)&pts[1].x |= 1;
            *(Vec3 *)(w->model + 112) = pts[0];
            *(Vec3 *)(w->model + 144) = pts[1];
            for (n[0] = 1; n[0] < 24; n[0]++) {
                {
                    char *m = w->model;
                    *(Vec3 *)((float *)m + 28 + n[0] * 2 * 8) =
                        *(Vec3 *)((float *)m + 28 + (n[0] - 1) * 2 * 8);
                }
                {
                    char *m = w->model;
                    *(Vec3 *)((float *)m + 28 + (n[0] * 2 + 1) * 8) =
                        *(Vec3 *)((float *)m + 28 + ((n[0] - 1) * 2 + 1) * 8);
                }
                {
                    Work *work = w;
                    vector3_add((Vec3 *)((float *)work->model + 28 + n[0] * 2 * 8),
                                (Vec3 *)((float *)work->model + 28 + n[0] * 2 * 8), &pts[2]);
                }
                vector3_add((Vec3 *)((float *)w->model + 28 + (n[0] * 2 + 1) * 8),
                            (Vec3 *)((float *)w->model + 28 + (n[0] * 2 + 1) * 8), &pts[3]);
                *(int *)((float *)w->model + 28 + n[0] * 2 * 8) |= 1;
                *(int *)((float *)w->model + 28 + (n[0] * 2 + 1) * 8) |= 1;
            }
            o->visible = 1;
            o->phase = 0;
            o->state++;
            break;
        }
        break;
    case 1:
        matrix_select_stack(1);
        matrix_load_scalar_bank(w->bank);
        matrix_transform_point_xyz(&o->position, &pts[0]);
        matrix_transform_point_xyz(&w->anchor, &pts[1]);
        if (pts[0].x == w->trail[0].x && pts[0].y == w->trail[0].y && pts[0].z == w->trail[0].z &&
            pts[1].x == w->trail[1].x && pts[1].y == w->trail[1].y && pts[1].z == w->trail[1].z)
            break;
        switch (o->mode & 0x70) {
        case 0x00:
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    Work *work = w;
                    work->trail[n[0] * 2] = work->trail[(n[0] - 1) * 2];
                }
                w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            break;
        case 0x10:
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    int k = n[0];
                    w->trail[k * 2] = w->trail[(k - 1) * 2];
                }
                {
                    Work *work = w;
                    work->trail[n[0] * 2 + 1] = work->trail[(n[0] - 1) * 2 + 1];
                }
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            factor = attachment_trail_mode10_scales[o->mode & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    Vec3 *p = &pts[0];
                    vector3_add(p, &w->trail[n[0] * 2], &w->trail[n[0] * 2 + 1]);
                }
                vec3_scale_components(&pts[0], 0.5f, 0.5f, 0.5f);
                {
                    Work *work = w;
                    vector3_subtract(&pts[1], &work->trail[n[0] * 2], &pts[0]);
                }
                vec3_scale_components(&pts[1], factor, factor, factor);
                vector3_add(&w->trail[n[0] * 2], &pts[0], &pts[1]);
                vec3_scale_components(&pts[1], -1.0f, -1.0f, -1.0f);
                vector3_add(&w->trail[n[0] * 2 + 1], &pts[0], &pts[1]);
            }
            break;
        case 0x20:
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    Work *work = w;
                    work->trail[n[0] * 2] = work->trail[(n[0] - 1) * 2];
                }
                w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            factor = attachment_trail_mode20_scales[o->mode & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    Work *work = w;
                    vector3_add(&pts[0], &work->trail[n[0] * 2], &work->trail[n[0] * 2 + 1]);
                }
                vec3_scale_components(&pts[0], 0.5f, 0.5f, 0.5f);
                vector3_subtract(&pts[1], &w->trail[n[0] * 2], &pts[0]);
                vec3_scale_components(&pts[1], factor, factor, factor);
                vector3_add(&w->trail[n[0] * 2], &pts[0], &pts[1]);
                vec3_scale_components(&pts[1], -1.0f, -1.0f, -1.0f);
                vector3_add(&w->trail[n[0] * 2 + 1], &pts[0], &pts[1]);
            }
            break;
        case 0x30:
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    Work *work = w;
                    work->trail[n[0] * 2] = work->trail[(n[0] - 1) * 2];
                }
                w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            factor = attachment_trail_mode30_scales[o->mode & 15];
            second = attachment_trail_mode30_second_scales[o->mode & 15];
            for (n[0] = 5; n[0] >= 0; n[0]--) {
                {
                    Work *work = w;
                    vector3_add(&pts[0], &work->trail[n[0] * 2], &work->trail[n[0] * 2 + 1]);
                }
                vec3_scale_components(&pts[0], 0.5f, 0.5f, 0.5f);
                vector3_subtract(&pts[1], &w->trail[n[0] * 2], &pts[0]);
                if (n[0] > 1)
                    vec3_scale_components(&pts[1], second, second, second);
                else
                    vec3_scale_components(&pts[1], factor, factor, factor);
                vector3_add(&w->trail[n[0] * 2], &pts[0], &pts[1]);
                vec3_scale_components(&pts[1], -1.0f, -1.0f, -1.0f);
                vector3_add(&w->trail[n[0] * 2 + 1], &pts[0], &pts[1]);
            }
            break;
        case 0x40:
            for (n[0] = 5; n[0] > 0; n[0]--) {
                w->trail[n[0] * 2] = *((n[0] - 1) * 2 + w->trail);
                w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            factor = attachment_trail_mode40_scales[o->mode & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                vector3_subtract(&pts[0], &w->trail[n[0] * 2], &w->trail[n[0] * 2 + 1]);
                vec3_scale_components(&pts[0], factor, factor, factor);
                vector3_add(&w->trail[n[0] * 2], &w->trail[n[0] * 2 + 1], &pts[0]);
            }
            break;
        case 0x50:
            for (n[0] = 5; n[0] > 0; n[0]--) {
                {
                    Vec3 *t = w->trail;
                    t[n[0] * 2] = t[(n[0] - 1) * 2];
                }
                w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            factor = attachment_trail_mode50_scales[o->mode & 15];
            second = attachment_trail_mode50_second_scales[o->mode & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                vector3_subtract(&pts[0], &w->trail[n[0] * 2], &w->trail[n[0] * 2 + 1]);
                pts[1] = pts[0];
                vec3_scale_components(&pts[0], factor, factor, factor);
                vec3_scale_components(&pts[1], second, second, second);
                vector3_add(&w->trail[n[0] * 2], &w->trail[n[0] * 2 + 1], &pts[0]);
                vector3_add(&w->trail[n[0] * 2 + 1], &w->trail[n[0] * 2 + 1], &pts[1]);
            }
            break;
        case 0x60:
            if (o->timer % (o->mode & 15) == 0) {
                for (n[0] = 5; n[0] > 0; n[0]--) {
                    w->trail[n[0] * 2] = w->trail[(n[0] - 1) * 2];
                    w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
                }
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            break;
        case 0x70:
            if (o->timer % (o->mode & 15) == 0) {
                factor = attachment_trail_mode20_scales[0];
                for (n[0] = 5; n[0] > 0; n[0]--) {
                    w->trail[n[0] * 2] = w->trail[(n[0] - 1) * 2];
                    w->trail[n[0] * 2 + 1] = w->trail[(n[0] - 1) * 2 + 1];
                }
                w->trail[0] = pts[0];
                w->trail[1] = pts[1];
                for (n[0] = 5; n[0] > 0; n[0]--) {
                    vector3_add(&pts[0], &w->trail[n[0] * 2], &w->trail[n[0] * 2 + 1]);
                    vec3_scale_components(&pts[0], 0.5f, 0.5f, 0.5f);
                    vector3_subtract(&pts[1], &w->trail[n[0] * 2], &pts[0]);
                    vec3_scale_components(&pts[1], factor, factor, factor);
                    vector3_add(&w->trail[n[0] * 2], &pts[0], &pts[1]);
                    vec3_scale_components(&pts[1], -1.0f, -1.0f, -1.0f);
                    vector3_add(&w->trail[n[0] * 2 + 1], &pts[0], &pts[1]);
                }
                break;
            }
            w->trail[0] = pts[0];
            w->trail[1] = pts[1];
            break;
        }
        mx.x = mx.y = mx.z = -999999.0f;
        mn.x = mn.y = mn.z = 999999.0f;
        for (n[0] = 0; n[0] < 4; n[0]++) {
            for (n[1] = 0; n[1] < 2; n[1]++) {
                if (n[0]) {
                    vector3_add(&pts[0], &w->trail[n[0] * 2 + n[1]],
                                &w->trail[(n[0] + 1) * 2 + n[1]]);
                    vec3_scale_components(&pts[0], 0.5f, 0.5f, 0.5f);
                } else {
                    pts[0] = w->trail[n[1]];
                }
                pts[1] = w->trail[(n[0] + 1) * 2 + n[1]];
                vector3_add(&pts[2], &w->trail[(n[0] + 1) * 2 + n[1]],
                            &w->trail[(n[0] + 2) * 2 + n[1]]);
                vec3_scale_components(&pts[2], 0.5f, 0.5f, 0.5f);
                for (n[2] = 0; n[2] < 6; n[2]++) {
                    v = ((float *)w->model + 28 + (46 + n[1] - n[0] * 12 - n[2] * 2) * 8);
                    *v = pts[0].x * render_trail_blend_weights[n[2]][0] +
                         pts[1].x * render_trail_blend_weights[n[2]][1] +
                         pts[2].x * render_trail_blend_weights[n[2]][2];
                    if (mx.x < *v)
                        mx.x = *v;
                    if (mn.x > *v)
                        mn.x = *v;
                    *(int *)v |= 1;
                    if ((*++v = pts[0].y * render_trail_blend_weights[n[2]][0] +
                                pts[1].y * render_trail_blend_weights[n[2]][1] +
                                pts[2].y * render_trail_blend_weights[n[2]][2]) > mx.y)
                        mx.y = *v;
                    if (mn.y > *v)
                        mn.y = *v;
                    if ((*++v = pts[0].z * render_trail_blend_weights[n[2]][0] +
                                pts[1].z * render_trail_blend_weights[n[2]][1] +
                                pts[2].z * render_trail_blend_weights[n[2]][2]) > mx.z)
                        mx.z = *v;
                    if (mn.z > *v)
                        mn.z = *v;
                }
            }
        }
        {
            Vec3 *p = &mx;
            r1 = vector3_length(p);
        }
        r2 = vector3_length(&mn);
        if (r2 < r1) {
            *(float *)(w->model + 20) = r1;
            *(float *)(w->model + 52) = r1;
        } else {
            *(float *)(w->model + 20) = r2;
            *(float *)(w->model + 52) = r2;
        }
        if (--o->timer <= 0)
            o->state++;
        if (o->timer < 8) {
            fade = (float)o->timer * 16.0f / 255.0f;
            o->color[0] -= fade;
            if (0.0f > o->color[0])
                o->color[0] = 0.0f;
            o->color[1] -= fade;
            if (0.0f > o->color[1])
                o->color[1] = 0.0f;
            o->color[2] -= fade;
            if (0.0f > o->color[2])
                o->color[2] = 0.0f;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
