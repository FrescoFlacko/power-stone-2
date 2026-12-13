/* @unit 0c05ffa4-0c065cb0 @fill 00 -extra=a=400 */
#include "ps2_stage_collision.h"
#include "ps2_effect_tables.h"
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_item.h"
#include "ps2_actor.h"
typedef Vec3 Vector;
typedef struct {
    signed char tag, kind, part, count;
    signed char side;
    char pad5[3];
    Vec3 centre;
    float radius, height, depth;
} Shape;
typedef struct {
    char pad0[0x28];
    Vec3 axis;
} Model;
typedef struct Object Object;
typedef struct Region Region;
struct Region {
    Region *next;
    Object *other;
    Shape *shape;
};
struct Object {
    signed char active, variant, part;
    char pad3;
    int work;
    char pad8[4];
    Object *next;
    char pad10[0x28 - 0x10];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    char pad4c[0x64 - 0x4c];
    float matrix[16];
    void *parent;
    char pada8[0xc4 - 0xa8];
    Model *models[24];
    signed char kind, group, fixed;
    char pad127;
    short state;
    short flags[3];
    char pad130[3];
    unsigned char landed;
    char pad134;
    signed char contact;
    char pad136[0x168 - 0x136];
    float floor;
    Vec3 previous;
    Vec3 move;
    Shape shapes[20];
    Region *regions;
    char pad408[0x41c - 0x408];
    unsigned char slot;
    char pad41d[0x375e - 0x41d];
    unsigned char pushed;
};
typedef struct {
    Vec3 centre;
    float x, y, z;
} Bounds;
/* unified declarations */
extern float collision_upper_extent();
extern float math_signed_sqrt(float);
extern float vector3_length();
extern float vector3_point_distance();
extern int collision_pair_is_immovable();
extern int collision_object_is_immovable_vs();
extern int collision_object_is_static();
extern int collision_body_region_add_other();
extern int actor_stick_heading();
extern int actor_stick_held();
extern int collision_body_region_fetch();
extern int collision_shape_push_heading_check();
extern int math_atan2_angle16(float, float);
extern void collision_object_and_shape_shift();
extern void collision_stage_cached_groups_copy();
extern void collision_world_sort_and_floor_pass();
extern void collision_players_floor_probe_all();
extern void collision_carry_rider_horizontal();
extern void collision_box_ledge_slide_a();
extern void collision_box_ledge_slide_b();
extern void collision_horizontal_push_separate();
extern void collision_quadrant_state_reset();
extern void collision_point_quadrant_bit_set();
extern void collision_shape_world_insert_depth();
extern void collision_world_groups_insertion_sort();
extern void collision_stage_cache_build();
extern void collision_region_pool_init();
extern void collision_body_floor_test_shape();
extern void matrix_select_stack();
extern void vector3_add_in_place();
extern void vector3_subtract_in_place();
extern void vector3_subtract();
extern void collision_apply_shape_response();
extern void collision_debug_draw_box();
extern void collision_debug_draw_cylinder(void *, float, float, void *);
extern void collision_debug_draw_sphere(void *, float, void *);
extern void collision_shape_push_axis_dispatch();
extern void collision_shape_scale_to_owner();
extern void debug_text_set_cursor();
extern void perf_profile_begin_sample();
extern void perf_profile_end_sample();
extern void qsort();
extern void render_draw_line_list0_second();
extern void render_set_line_subdivide_step(float);
extern void render_set_line_width(float);
extern void vec3_transform_point_with_matrix();
extern void vec3_transform_vector_with_matrix();
extern void vector3_horizontal_direction_coords();
extern void vector3_normalize_in_place();
/* ==== section 1: collision_shape_lookup_and_math.c ==== */
#define Box s1_Box
#define Cylinder s1_Cylinder
#define Shape s1_Shape
#define ShapeHeader s1_ShapeHeader
#define Sphere s1_Sphere
typedef CollisionShapeHeader ShapeHeader;
typedef CollisionSphere Sphere;
typedef CollisionBox Box;
typedef CollisionCylinder Cylinder;
typedef CollisionShape Shape;
extern Shape *player_collision_shape_banks[4];
extern Shape *stage_collision_shape_bank;
extern Shape *common_collision_shape_bank;

void *collision_shape_group_get(int kind, int player, int group)
{
    Shape *base;
    switch (kind) {
    case 1:
        base = &player_collision_shape_banks[player][group * 10];
        break;
    case 2:
        base = &stage_collision_shape_bank[group * 10];
        break;
    case 3:
    default:
        base = &common_collision_shape_bank[group * 10];
        break;
    }
    return base;
}

void *collision_shape_entry_get(int kind, int player, int group, int index)
{
    Shape *base;
    switch (kind) {
    case 1:
        base = &player_collision_shape_banks[player][group * 10 + index];
        break;
    case 2:
        base = &stage_collision_shape_bank[group * 10 + index];
        break;
    case 3:
    default:
        base = &common_collision_shape_bank[group * 10 + index];
        break;
    }
    return base;
}

void vector3_direction_between(Vec3 *from, Vec3 *to, Vec3 *out)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    if (vector3_length(out) != 0.0f) {
        vector3_normalize_in_place(out);
    } else {
        out->x = 1.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
}

void vector3_horizontal_direction(Vec3 *from, Vec3 *to, Vec3 *out)
{
    out->x = to->x - from->x;
    out->y = 0.0f;
    out->z = to->z - from->z;
    if (vector3_length(out) != 0.0f) {
        vector3_normalize_in_place(out);
    } else {
        out->x = 1.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
}

void vector3_horizontal_direction_coords(out, ax, az, bx, bz) Vec3 *out;
float ax;
float az;
float bx;
float bz;
{
    out->x = bx - ax;
    out->y = 0.0f;
    out->z = bz - az;
    if (vector3_length(out) != 0.0f) {
        vector3_normalize_in_place(out);
    } else {
        out->x = 1.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
}

float interval_overlap_signed_depth(float a0, float a1, float b0, float b1)
{
    float r, d1, d2, hi, lo;
    if (a0 > b0 && b1 > a1) {
        d1 = a0 - b0;
        d2 = b1 - a1;
        r = (d2 > d1 ? d1 : d2) + b0 - b1;
    } else if (b0 > a0 && a1 > b1) {
        d1 = b0 - a0;
        d2 = a1 - b1;
        r = (d2 > d1 ? d1 : d2) + a0 - a1;
    } else {
        hi = a0 >= b0 ? a0 : b0;
        lo = a1 <= b1 ? a1 : b1;
        r = a0 - a1 + b0 - b1 - hi + lo;
    }
    return r;
}
#undef Box
#undef Cylinder
#undef Shape
#undef ShapeHeader
#undef Sphere
/* ==== section 2: collision_shape_point_scale.c ==== */
#define Box s2_Box
#define Cylinder s2_Cylinder
#define Shape s2_Shape
#define ShapeHeader s2_ShapeHeader
#define Sphere s2_Sphere
typedef CollisionShapeHeader ShapeHeader;
typedef CollisionSphere Sphere;
typedef CollisionBox Box;
typedef CollisionCylinder Cylinder;
typedef CollisionShape Shape;

void collision_point_transform_by_part(Object *o, Vec3 *point, signed char part)
{
    if (part != -1) {
        vec3_transform_vector_with_matrix(point, &o->models[part]->axis);
    } else if (o->parent) {
        vec3_transform_vector_with_matrix(point, o->matrix);
    } else {
        vec3_transform_point_with_matrix(point, o->matrix);
        vector3_add_in_place(point, &o->position);
    }
}

void collision_shape_scale_by_vector(Vec3 *scale, Shape *s)
{
    switch (s->header.type) {
    case 0:
    default:
        if (scale->x >= scale->y && scale->x >= scale->z)
            s->sphere.radius *= scale->x;
        else if (scale->z >= scale->x && scale->z >= scale->y)
            s->sphere.radius *= scale->z;
        else
            s->sphere.radius *= scale->y;
        break;
    case 1:
        s->box.half.x *= scale->x;
        s->box.half.y *= scale->y;
        s->box.half.z *= scale->z;
        break;
    case 2:
        if (scale->x >= scale->z)
            s->cylinder.radius *= scale->x;
        else
            s->cylinder.radius *= scale->z;
        s->cylinder.height *= scale->y;
        break;
    }
}
#undef Box
#undef Cylinder
#undef Shape
#undef ShapeHeader
#undef Sphere
/* ==== section 3: collision_shape_scaling.c ==== */

/* Scale a shape's extents by the length of its part model's axis vector. */
void collision_shape_scale_by_part(Object *object, Shape *shape)
{
    Vec3 *v;
    float length;
    switch (shape->kind) {
    case 0:
    default:
        v = &object->models[shape->part]->axis;
        length = math_signed_sqrt(v->y * v->y + v->z * v->z + v->x * v->x);
        shape->radius *= length;
        break;
    case 1:
        v = &object->models[shape->part]->axis;
        length = math_signed_sqrt(v->y * v->y + v->z * v->z + v->x * v->x);
        shape->radius *= length;
        shape->height *= length;
        shape->depth *= length;
        break;
    case 2:
        v = &object->models[shape->part]->axis;
        length = math_signed_sqrt(v->y * v->y + v->z * v->z + v->x * v->x);
        shape->radius *= length;
        shape->height *= length;
        break;
    }
}

/* Scale a shape's extents by its object's scale (largest axis for round extents). */
void collision_shape_scale_by_object(Object *object, Shape *shape)
{
    switch (shape->kind) {
    case 0:
    default:
        if (object->scale.x >= object->scale.y && object->scale.x >= object->scale.z) {
            shape->radius *= object->scale.x;
        } else if (object->scale.z >= object->scale.x && object->scale.z >= object->scale.y) {
            shape->radius *= object->scale.z;
        } else {
            shape->radius *= object->scale.y;
        }
        break;
    case 1:
        shape->radius *= object->scale.x;
        shape->height *= object->scale.y;
        shape->depth *= object->scale.z;
        break;
    case 2:
        if (!(object->scale.x < object->scale.z)) {
            shape->radius *= object->scale.x;
        } else {
            shape->radius *= object->scale.z;
        }
        shape->height *= object->scale.y;
        break;
    }
}

void collision_shape_scale_to_owner(object, shape) Object *object;
Shape *shape;
{
    if (shape->part != -1) {
        collision_shape_scale_by_part(object, shape);
    } else if (object->scale.x != 1.0f || object->scale.y != 1.0f || object->scale.z != 1.0f) {
        collision_shape_scale_by_object(object, shape);
    }
}
/* ==== section 4: n1.c ==== */

int collision_shape_transform_to_owner(Object *object, Shape *shape)
{
    Vec3 *centre = &shape->centre;

    if (shape->part != -1) {
        vec3_transform_vector_with_matrix(centre, &object->models[shape->part]->axis);
        collision_shape_scale_by_part(object, shape);
    } else if (object->scale.x != 0.0f || object->scale.y != 0.0f || object->scale.z != 0.0f) {
        if (object->parent) {
            vec3_transform_vector_with_matrix(centre, object->matrix);
        } else {
            vec3_transform_point_with_matrix(centre, object->matrix);
            vector3_add_in_place(centre, &object->position);
        }
        if (object->scale.x != 1.0f || object->scale.y != 1.0f || object->scale.z != 1.0f)
            collision_shape_scale_by_object(object, shape);
    } else {
        return 0;
    }
    return 1;
}

int collision_shape_quadrant_mask_get(Shape *shape)
{
    Bounds *v = (Bounds *)&shape->centre;
    int cells = 0;

    switch (shape->kind) {
    case 0:
    case 2:
    default:
        collision_point_quadrant_bit_set(&cells, v->centre.x + v->x, v->centre.z + v->x);
        collision_point_quadrant_bit_set(&cells, v->centre.x - v->x, v->centre.z + v->x);
        collision_point_quadrant_bit_set(&cells, v->centre.x + v->x, v->centre.z - v->x);
        collision_point_quadrant_bit_set(&cells, v->centre.x - v->x, v->centre.z - v->x);
        break;
    case 1:
        collision_point_quadrant_bit_set(&cells, v->centre.x + v->x, v->centre.z + v->z);
        collision_point_quadrant_bit_set(&cells, v->centre.x - v->x, v->centre.z + v->z);
        collision_point_quadrant_bit_set(&cells, v->centre.x + v->x, v->centre.z - v->z);
        collision_point_quadrant_bit_set(&cells, v->centre.x - v->x, v->centre.z - v->z);
        break;
    }
    return cells;
}
/* ==== section 5: collision_shape_top_y.c ==== */
float collision_shape_top_y(Shape *s)
{
    Bounds *v = (Bounds *)&s->centre;
    float top;
    switch (s->kind) {
    case 0:
        top = v->centre.y + v->x;
        break;
    case 1:
        top = v->centre.y + v->y;
        break;
    case 2:
    default:
        top = v->centre.y + v->y;
        break;
    }
    return top;
}
/* ==== section 6: s612.c ==== */
void collision_group_add_noop(void)
{
}
/* ==== section 7: collision_group_entry_registration.c ==== */

extern CollisionGroupEntry collision_primary_groups[4][200];
extern CollisionGroupEntry collision_secondary_groups[4][200];
extern int collision_primary_group_counts[4];
extern int collision_secondary_group_counts[4];

void collision_primary_group_add(Object *object, Shape *shape, int mask)
{
    int group;
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_primary_groups[group][collision_primary_group_counts[group]].shape = shape;
            collision_primary_groups[group][collision_primary_group_counts[group]++].object =
                object;
        }
    }
}

void collision_secondary_group_add(Object *object, Shape *shape, int mask)
{
    int group;
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_secondary_groups[group][collision_secondary_group_counts[group]].shape =
                shape;
            collision_secondary_groups[group][collision_secondary_group_counts[group]++].object =
                object;
        }
    }
}

void collision_both_groups_add(Object *object, Shape *shape, int mask)
{
    int group;
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_secondary_groups[group][collision_secondary_group_counts[group]].shape =
                collision_primary_groups[group][collision_primary_group_counts[group]].shape =
                    shape;
            collision_secondary_groups[group][collision_secondary_group_counts[group]++].object =
                collision_primary_groups[group][collision_primary_group_counts[group]++].object =
                    object;
        }
    }
}
/* ==== section 8: n2.c ==== */
typedef void (*ShapeHandler)(Object *, Shape *, int);

extern Object *object_list_heads[];
extern int collision_group_counts[4];
extern CollisionGroupEntry collision_group_entries[4][200];
extern ShapeHandler collision_quadrant_register_handlers[];
extern signed char current_stage, stage_area;


void collision_world_group_add(Object *object, Shape *shape, int mask)
{
    int group;
    float top = collision_shape_top_y(shape);
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_group_entries[group][collision_group_counts[group]].top = top;
            collision_group_entries[group][collision_group_counts[group]].shape = shape;
            collision_group_entries[group][collision_group_counts[group]++].object = object;
        }
    }
}

void collision_primary_world_groups_add(Object *object, Shape *shape, int mask)
{
    int group;
    float top = collision_shape_top_y(shape);
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_primary_groups[group][collision_primary_group_counts[group]].shape =
                collision_group_entries[group][collision_group_counts[group]].shape = shape;
            collision_primary_groups[group][collision_primary_group_counts[group]].object =
                collision_group_entries[group][collision_group_counts[group]].object = object;
            collision_group_entries[group][collision_group_counts[group]].top = top;
            collision_primary_group_counts[group]++;
            collision_group_counts[group]++;
        }
    }
}

void collision_secondary_world_groups_add(Object *object, Shape *shape, int mask)
{
    int group;
    float top = collision_shape_top_y(shape);
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_secondary_groups[group][collision_secondary_group_counts[group]].shape =
                collision_group_entries[group][collision_group_counts[group]].shape = shape;
            collision_secondary_groups[group][collision_secondary_group_counts[group]].object =
                collision_group_entries[group][collision_group_counts[group]].object = object;
            collision_group_entries[group][collision_group_counts[group]].top = top;
            collision_secondary_group_counts[group]++;
            collision_group_counts[group]++;
        }
    }
}

void collision_all_three_groups_add(Object *object, Shape *shape, int mask)
{
    int group;
    float top = collision_shape_top_y(shape);
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_primary_groups[group][collision_primary_group_counts[group]].shape =
                collision_secondary_groups[group][collision_secondary_group_counts[group]].shape =
                    collision_group_entries[group][collision_group_counts[group]].shape = shape;
            collision_primary_groups[group][collision_primary_group_counts[group]].object =
                collision_secondary_groups[group][collision_secondary_group_counts[group]].object =
                    collision_group_entries[group][collision_group_counts[group]].object = object;
            collision_group_entries[group][collision_group_counts[group]].top = top;
            collision_primary_group_counts[group]++;
            collision_secondary_group_counts[group]++;
            collision_group_counts[group]++;
        }
    }
}

void collision_object_frame_reset(Object *object)
{
    object->floor = -50000.0f;
    object->regions = 0;
    object->landed = 0;
    object->contact = 0;
}

void collision_object_step_down_prepare(Object *object);

void collision_object_list_register(Object *object)
{
    int mask, i, count;
    Shape *def;

    while (object) {
        collision_object_frame_reset(object);
        mask = (object->flags[0] ? 1 : 0) | (object->flags[1] ? 2 : 0) | (object->flags[2] ? 4 : 0);
        if (mask && object->kind) {
            def = collision_shape_group_get(object->kind, object->variant, object->group);
            if (mask & 4) {
                collision_object_step_down_prepare(object);
            } else {
                object->move.z = 0.0f;
                object->move.y = 0.0f;
                object->move.x = 0.0f;
            }
            count = def->count;
            for (i = 0; i < count; i++) {
                if (def->tag & mask) {
                    object->shapes[i] = *def;
                    if (collision_shape_transform_to_owner(object, &object->shapes[i]))
                        collision_quadrant_register_handlers[def->tag & mask](
                            object, &object->shapes[i],
                            collision_shape_quadrant_mask_get(&object->shapes[i]));
                }
                def++;
            }
        }
        object = object->next;
    }
}

void collision_players_pushed_clear(void)
{
    Object *object = object_list_heads[0];
    while (object) {
        object->pushed = 0;
        object = object->next;
    }
}

void collision_stage_slot_groups_load(void)
{
    collision_stage_cached_groups_copy(current_stage, stage_area);
}

void collision_frame_groups_rebuild(void)
{
    collision_quadrant_state_reset(current_stage, stage_area);
    collision_stage_slot_groups_load();
    collision_object_list_register(object_list_heads[2]);
    collision_object_list_register(object_list_heads[1]);
    collision_object_list_register(object_list_heads[9]);
    collision_object_list_register(object_list_heads[0]);
    collision_players_pushed_clear();
}

void collision_pair_displace_shared(Object *a, Object *b, Shape *sa, Shape *sb, Vec3 *delta)
{
    vector3_add_in_place(&a->position, delta);
    vector3_add_in_place(&sa->centre, delta);
    vector3_add_in_place(&a->move, delta);
    vector3_subtract_in_place(&b->position, delta);
    vector3_subtract_in_place(&sb->centre, delta);
    vector3_subtract_in_place(&b->move, delta);
}

void collision_object_and_shape_shift(object, delta, shape) Object *object;
Vec3 *delta;
Shape *shape;
{
    vector3_add_in_place(&object->position, delta);
    vector3_add_in_place(&shape->centre, delta);
}

void collision_object_shift_and_move(Object *object, Vec3 *delta, Vec3 *extra, Shape *shape)
{
    vector3_add_in_place(&object->position, delta);
    vector3_add_in_place(&shape->centre, delta);
    object->move.x += delta->x + extra->x;
    object->move.y += delta->y + extra->y;
    object->move.z += delta->z + extra->z;
}

void collision_object_and_shape_offset(Object *object, Vec3 *delta, Shape *shape)
{
    vector3_add_in_place(&object->position, delta);
    vector3_add_in_place(&shape->centre, delta);
}

void collision_object_move_accumulate(Object *object, Vec3 *delta)
{
    object->move.x += delta->x;
    object->move.y += delta->y;
    object->move.z += delta->z;
}

void collision_object_step_down_prepare(Object *object)
{
    if (!object->fixed && object->move.y > 0.0f)
        object->position.y -= 9.0f;
    object->move = object->position;
}

void collision_object_world_shapes_add(Object *object, Shape *def)
{
    int count;
    int n = 0;
    int i = 0;
    float top;
    count = def->count;
    for (; i < count; i++, def++) {
        if (def->tag & 4) {
            object->shapes[n] = *def;
            collision_shape_transform_to_owner(object, &object->shapes[n]);
            switch (def->kind) {
            case 0:
                top = object->shapes[n].centre.y + object->shapes[n].radius;
                break;
            case 1:
                top = object->shapes[n].centre.y + object->shapes[n].height;
                break;
            case 2:
            default:
                top = object->shapes[n].centre.y + object->shapes[n].height;
                break;
            }
            collision_shape_world_insert_depth(object, &object->shapes[n], top);
            n++;
        }
    }
    object->shapes[0].count = n;
}
/* ==== section 9: stage_collision_shape_register.c ==== */
#define Box s9_Box
#define CollisionGroup s9_CollisionGroup
#define Cylinder s9_Cylinder
#define Shape s9_Shape
#define ShapeHeader s9_ShapeHeader
#define Sphere s9_Sphere
typedef struct {
    signed char tag, kind, part, count;
    char pad4[4];
    Vec3 centre;
} ShapeHeader;
typedef CollisionSphere Sphere;
typedef CollisionBox Box;
typedef CollisionCylinder Cylinder;
typedef union {
    ShapeHeader header;
    Sphere sphere;
    Box box;
    Cylinder cylinder;
    char size[32];
} Shape;
typedef struct {
    CollisionGroupEntry entries[200];
} CollisionGroup;

extern Shape *stage_dynamic_collision_shapes[][3];
extern Shape **stage_collision_shape_groups[][3];

void stage_collision_register_dynamic_shapes(int kind, int variant)
{
    int count = stage_dynamic_collision_shapes[kind][variant]->header.count;
    register int i = 0;
    register unsigned int offset = 0;
    Shape **list = stage_dynamic_collision_shapes[kind];
    list += variant;
    if (count <= 0)
        return;
loop : {
    register Shape *shape = (Shape *)(((char *)(*list)) + offset);
    register float extent;
    switch (shape->header.kind) {
    case 0:
        extent = shape->header.centre.y + shape->sphere.radius;
        break;
    case 1:
        extent = shape->header.centre.y + shape->box.half.y;
        break;
    case 2:
    default:
        extent = shape->header.centre.y + shape->cylinder.height;
        break;
    }
    collision_shape_world_insert_depth(0, shape, extent);
    i++;
    offset += sizeof(Shape);
}
    if (!(i < count))
        return;
    goto loop;
}
void stage_collision_register_grouped_shapes(int kind, int variant)
{
    Shape ***lists;
    int group;
    group = 0;
    lists = &stage_collision_shape_groups[kind][variant];
    for (; group < 4; group = group + 1) {
        int count = (*lists)[group]->header.count;
        int i;
        i = 0;
        while (i < count) {
            Shape *shape = &(*((*lists) + group))[i];
            float extent;
            switch (shape->header.kind) {
            case 0:
                extent = shape->header.centre.y + shape->sphere.radius;
                break;
            case 1:
                extent = shape->header.centre.y + shape->box.half.y;
                break;
            case 2:
            default:
                extent = shape->header.centre.y + shape->cylinder.height;
                break;
            }
            collision_group_entries[group][collision_group_counts[group]].top = extent;
            collision_group_entries[group][collision_group_counts[group]].shape = shape;
            collision_group_entries[group][collision_group_counts[group]++].object = 0;
            ++i;
        }
    }
}
#undef Box
#undef CollisionGroup
#undef Cylinder
#undef Shape
#undef ShapeHeader
#undef Sphere
/* ==== section 10: n3.c ==== */

extern int collision_stage_cached_counts[3][4];
extern CollisionGroupEntry collision_stage_cached_entries[3][4][100];
extern VecXZ collision_quadrant_center;

extern float _builtin_fabsf(float);

void collision_stage_cached_groups_copy(int mode, int slot)
{
    int group, i;
    for (group = 0; group < 4; group++) {
        int count = collision_stage_cached_counts[slot][group];
        CollisionGroupEntry *to = &collision_group_entries[group][collision_group_counts[group]];
        CollisionGroupEntry *from = &collision_stage_cached_entries[slot][group][0];
        for (i = 0; i < count; i++) {
            *to++ = *from++;
        }
        collision_group_counts[group] += count;
    }
}


void collision_world_sort_and_floor_pass(void)
{
    matrix_select_stack(1);
    perf_profile_begin_sample(2);
    collision_world_groups_insertion_sort();
    perf_profile_end_sample();
    collision_region_pool_init();
    collision_players_floor_probe_all();
}

void collision_object_list_floor_probe(Object *object, Object *other)
{
    int count = other->shapes[0].count;
    while (other) {
        if (object != other && other->fixed != 2) {
            int i;
            for (i = 0; i < count; i++)
                collision_body_floor_test_shape(object, other, &other->shapes[i]);
        }
        other = other->next;
    }
}

int collision_point_quadrant_index(Vec3 *point)
{
    int group = 0;
    if (point->x >= collision_quadrant_center.x && point->z >= collision_quadrant_center.z)
        group = 0;
    else if (point->x >= collision_quadrant_center.x && point->z < collision_quadrant_center.z)
        group = 1;
    else if (point->x < collision_quadrant_center.x && point->z >= collision_quadrant_center.z)
        group = 2;
    else if (point->x < collision_quadrant_center.x && point->z < collision_quadrant_center.z)
        group = 3;
    return group;
}

void collision_object_quadrant_floor_probe(Object *object)
{
    int group = collision_point_quadrant_index(&object->position);
    CollisionGroupEntry *entry = collision_group_entries[group];
    int i;
    for (i = 0; i < collision_group_counts[group]; entry++, i++) {
        if (entry->top > object->position.y)
            break;
        if (entry->object == 0)
            collision_body_floor_test_shape(object, 0, entry->shape);
        else if (((Object *)entry->object)->state & 0xf0)
            collision_body_floor_test_shape(object, entry->object, entry->shape);
    }
}

void collision_players_floor_probe_all(void)
{
    Object *object = object_list_heads[0];
    while (object) {
        object->position.y += 18.0f;
        collision_object_quadrant_floor_probe(object);
        object->position.y -= 18.0f;
        object = object->next;
    }
}

void collision_carry_rider_horizontal(source, target) Object *source;
Object *target;
{
    Vec3 delta;
    if (!target->landed) {
        delta.x = source->position.x - source->previous.x;
        delta.z = source->position.z - source->previous.z;
        if (50.0f > _builtin_fabsf(delta.x)) {
            target->position.x += delta.x;
            target->landed = 1;
        }
        if (50.0f > _builtin_fabsf(delta.z)) {
            target->position.z += delta.z;
            target->landed = 1;
        }
    }
}

int collision_pair_is_immovable(object, other)
Object *object;
Object *other;
{
    return (object->fixed == 2 || other->fixed == 2 || (object->fixed == 1 && other->fixed == 1))
               ? 1
               : 0;
}

int collision_object_is_immovable_vs(object, other)
Object *object;
Object *other;
{
    return (object->fixed == 1 || (object->fixed == 3 && other->active == 0)) ? 1 : 0;
}

int collision_object_is_static(object)
Object *object;
{
    return (object->fixed == 2 || object->fixed == 1) ? 1 : 0;
}
/* ==== section 11: n4.c ==== */

extern Vec3 collision_ledge_slide_a_zero_move, collision_ledge_slide_b_zero_move,
    collision_sphere_box_zero_move_b, collision_sphere_box_zero_move_a,
    collision_sphere_cylinder_zero_move_a, collision_sphere_cylinder_zero_move_b;
extern Vec3 collision_box_sphere_zero_move_a, collision_box_sphere_zero_move_b,
    collision_box_pair_contact_zero_move_a, collision_box_pair_contact_zero_move_b,
    collision_box_cylinder_zero_move_a, collision_box_cylinder_zero_move_b;
extern Vec3 collision_cylinder_sphere_zero_move_b, collision_cylinder_sphere_zero_move_a,
    collision_cylinder_box_zero_move_b, collision_cylinder_box_zero_move_a;

void collision_box_ledge_slide_a(object, shape, a, b) Object *object;
Shape *shape;
Bounds *a;
Bounds *b;
{
    Vec3 move;
    float ox, oz;
    move = collision_ledge_slide_a_zero_move;
    if (object->active)
        return;
    ox = b->x - ((0.0f > (b->centre.x - a->centre.x)) ? (-b->centre.x + a->centre.x)
                                                      : (b->centre.x - a->centre.x));
    oz = b->z - ((0.0f > (b->centre.z - a->centre.z)) ? (-b->centre.z + a->centre.z)
                                                      : (b->centre.z - a->centre.z));
    if (0.0f > ox && object->position.y - object->floor > 2000.0f) {
        move.x += (b->centre.x > a->centre.x) ? -ox : ox;
        collision_object_and_shape_shift(object, &move, shape);
        object->pushed = 1;
    }
    if (0.0f > oz && object->position.y - object->floor > 2000.0f) {
        move.z += (b->centre.z > a->centre.z) ? -oz : oz;
        collision_object_and_shape_shift(object, &move, shape);
        object->pushed = 1;
    }
}

void collision_box_ledge_slide_b(object, shape, a, b) Object *object;
Shape *shape;
Bounds *a;
Bounds *b;
{
    Vec3 move;
    float ox, oz;
    move = collision_ledge_slide_b_zero_move;
    if (object->active)
        return;
    ox = b->x - ((0.0f > (b->centre.x - a->centre.x)) ? (-b->centre.x + a->centre.x)
                                                      : (b->centre.x - a->centre.x));
    oz = b->x - ((0.0f > (b->centre.z - a->centre.z)) ? (-b->centre.z + a->centre.z)
                                                      : (b->centre.z - a->centre.z));
    if (0.0f > ox && object->position.y - object->floor > 1000.0f) {
        move.x += (b->centre.x > a->centre.x) ? -ox : ox;
        collision_object_and_shape_shift(object, &move, shape);
    }
    if (0.0f > oz && object->position.y - object->floor > 1000.0f) {
        move.z += (b->centre.z > a->centre.z) ? -oz : oz;
        collision_object_and_shape_shift(object, &move, shape);
    }
}

void collision_horizontal_push_separate(a, b, sa, sb, depth) Object *a;
Object *b;
Shape *sa;
Shape *sb;
float depth;
{
    Vec3 direction, move;
    Bounds *pa = (Bounds *)&sa->centre;
    Bounds *pb = (Bounds *)&sb->centre;
    vector3_horizontal_direction(&pb->centre, &pa->centre, &direction);
    if (collision_object_is_immovable_vs(a, b)) {
        move.x = -(direction.x * depth);
        move.z = -(direction.z * depth);
        move.y = 0.0f;
        collision_object_and_shape_shift(b, &move, sb);
    } else if (collision_object_is_immovable_vs(b, a)) {
        move.x = direction.x * depth;
        move.z = direction.z * depth;
        move.y = 0.0f;
        collision_object_and_shape_shift(a, &move, sa);
    } else {
        move.x = direction.x * depth / 2.0f;
        move.z = direction.z * depth / 2.0f;
        move.y = 0.0f;
        collision_object_and_shape_shift(a, &move, sa);
        move.x = -move.x;
        move.z = -move.z;
        collision_object_and_shape_shift(b, &move, sb);
    }
}

int collision_sphere_pair_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Bounds *va = (Bounds *)&sa->centre, *vb = (Bounds *)&sb->centre;
    float depth = va->x + vb->x - vector3_point_distance(&va->centre, &vb->centre);
    if (depth > 0.0f) {
        if (collision_pair_is_immovable(a, b)) {
            a->contact = sb->side;
            b->contact = sa->side;
            return 2;
        }
        collision_horizontal_push_separate(a, b, sa, sb, depth);
        return 1;
    }
    return 0;
}

int collision_sphere_box_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 overlap, direction, move_b, move_a;
    Bounds *vb, *va;
    move_b = collision_sphere_box_zero_move_b;
    move_a = collision_sphere_box_zero_move_a;
    vb = (Bounds *)&sb->centre;
    va = (Bounds *)&sa->centre;
    overlap.x =
        (vb->x + va->x) - ((0.0f > (vb->centre.x - va->centre.x)) ? (-vb->centre.x + va->centre.x)
                                                                  : (vb->centre.x - va->centre.x));
    overlap.z =
        (vb->z + va->x) - ((0.0f > (vb->centre.z - va->centre.z)) ? (-vb->centre.z + va->centre.z)
                                                                  : (vb->centre.z - va->centre.z));
    overlap.y =
        (vb->y + va->x) - ((0.0f > (vb->centre.y - va->centre.y)) ? (-vb->centre.y + va->centre.y)
                                                                  : (vb->centre.y - va->centre.y));
    if (overlap.x > 0.0f && overlap.z > 0.0f && !(overlap.y < 0.0f)) {
        if (collision_pair_is_immovable(b, a)) {
            b->contact = sa->side;
            a->contact = sb->side;
            return 2;
        }
        if (!(overlap.y > 9.0f) || (!(overlap.y > overlap.x) && !(overlap.y > overlap.z))) {
            if (vb->centre.y > va->centre.y) {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y -= overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    if (collision_object_is_immovable_vs(a, b)) {
                        vector3_horizontal_direction(&va->centre, &vb->centre, &direction);
                        move_b.x = direction.x * overlap.x;
                        move_b.z = direction.z * overlap.z;
                        collision_object_and_shape_shift(b, &move_b, sb);
                        b->contact = sa->side;
                    } else {
                        vector3_horizontal_direction(&va->centre, &vb->centre, &direction);
                        move_b.x = direction.x * overlap.x / 2.0f;
                        move_b.z = direction.z * overlap.z / 2.0f;
                        move_a.x = -move_b.x;
                        move_a.z = -move_b.z;
                        collision_object_and_shape_shift(b, &move_b, sb);
                        collision_object_and_shape_shift(a, &move_a, sa);
                        b->contact = sa->side;
                    }
                }
            } else {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.y -= overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    move_a.y += overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                    collision_carry_rider_horizontal(b, a);
                    a->contact = sb->side;
                    collision_box_ledge_slide_a(a, sa, va, vb);
                }
            }
        } else {
            if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.x -=
                        (vb->centre.x < va->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f);
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else if (collision_object_is_immovable_vs(a, b)) {
                    move_b.x += (vb->centre.x < va->centre.x ? -overlap.x : overlap.x);
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    move_b.x = (vb->centre.x < va->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f);
                    move_a.x = -move_b.x;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_object_and_shape_shift(a, &move_a, sa);
                }
            } else {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.z -= (vb->centre.z < va->centre.z ? -overlap.z : overlap.z);
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else if (collision_object_is_immovable_vs(a, b)) {
                    move_b.z += (vb->centre.z < va->centre.z ? -overlap.z : overlap.z);
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    move_b.z = (vb->centre.z < va->centre.z ? -overlap.z / 2.0f : overlap.z / 2.0f);
                    move_a.z = -move_b.z;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_object_and_shape_shift(a, &move_a, sa);
                }
            }
        }
        return 1;
    }
    return 0;
}

int collision_sphere_cylinder_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 direction, move_a, move_b;
    Bounds *pb, *pa;
    float depth, height;
    move_a = collision_sphere_cylinder_zero_move_a;
    move_b = collision_sphere_cylinder_zero_move_b;
    pa = (Bounds *)&sa->centre;
    pb = (Bounds *)&sb->centre;
    depth = pa->x + pb->x -
            math_signed_sqrt((pa->centre.x - pb->centre.x) * (pa->centre.x - pb->centre.x) +
                             (pa->centre.z - pb->centre.z) * (pa->centre.z - pb->centre.z));
    height = interval_overlap_signed_depth(pa->centre.y + pa->x, pa->centre.y - pa->x,
                                           pb->centre.y + pb->y, pb->centre.y - pb->y);
    if (depth > 0.0f && height > 0.0f) {
        if (collision_pair_is_immovable(a, b)) {
            a->contact = sb->side;
            b->contact = sa->side;
            return 2;
        }
        if (height > 9.0f && height > depth)
            goto horizontal;
        if (pa->centre.y > pb->centre.y) {
            if (b->active == 0 && a->fixed == 0)
                goto horizontal;
            if (collision_object_is_immovable_vs(a, b)) {
                move_b.y -= height;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else {
                move_a.y += height;
                collision_object_and_shape_shift(a, &move_a, sa);
                collision_carry_rider_horizontal(b, a);
                a->contact = sb->side;
                collision_box_ledge_slide_b(a, sa, pa, pb);
            }
        } else {
            vector3_direction_between(&pb->centre, &pa->centre, &direction);
            if (collision_object_is_immovable_vs(b, a)) {
                move_a.y -= height;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.x += -(direction.x * depth);
                    move_b.z += -(direction.z * depth);
                } else {
                    move_a.x += direction.x * depth / 2.0f;
                    move_a.z += direction.z * depth / 2.0f;
                    move_b.x = -move_a.x;
                    move_b.z = -move_a.z;
                    collision_object_and_shape_shift(a, &move_a, sa);
                }
                collision_object_and_shape_shift(b, &move_b, sb);
                b->contact = sa->side;
            }
        }
        return 1;
    horizontal:
        collision_horizontal_push_separate(a, b, sa, sb, depth);
        return 1;
    }
    return 0;
}

int collision_box_sphere_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 overlap, direction, move_a, move_b;
    Bounds *vb, *va;
    move_a = collision_box_sphere_zero_move_a;
    move_b = collision_box_sphere_zero_move_b;
    va = (Bounds *)&sa->centre;
    vb = (Bounds *)&sb->centre;
    overlap.x =
        (va->x + vb->x) - ((0.0f > (va->centre.x - vb->centre.x)) ? (-va->centre.x + vb->centre.x)
                                                                  : (va->centre.x - vb->centre.x));
    overlap.z =
        (va->z + vb->x) - ((0.0f > (va->centre.z - vb->centre.z)) ? (-va->centre.z + vb->centre.z)
                                                                  : (va->centre.z - vb->centre.z));
    overlap.y =
        (va->y + vb->x) - ((0.0f > (va->centre.y - vb->centre.y)) ? (-va->centre.y + vb->centre.y)
                                                                  : (va->centre.y - vb->centre.y));
    if (overlap.x > 0.0f && overlap.z > 0.0f && !(overlap.y < 0.0f)) {
        if (collision_pair_is_immovable(a, b)) {
            a->contact = sb->side;
            b->contact = sa->side;
            return 2;
        }
        if (!(overlap.y > 9.0f) || (!(overlap.y > overlap.x) && !(overlap.y > overlap.z))) {
            if (va->centre.y > vb->centre.y) {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.y -= overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    if (collision_object_is_immovable_vs(b, a)) {
                        vector3_horizontal_direction(&vb->centre, &va->centre, &direction);
                        move_a.x = direction.x * overlap.x;
                        move_a.z = direction.z * overlap.z;
                        collision_object_and_shape_shift(a, &move_a, sa);
                        a->contact = sb->side;
                    } else {
                        vector3_horizontal_direction(&vb->centre, &va->centre, &direction);
                        move_a.x = direction.x * overlap.x / 2.0f;
                        move_a.z = direction.z * overlap.z / 2.0f;
                        move_b.x = -move_a.x;
                        move_b.z = -move_a.z;
                        collision_object_and_shape_shift(a, &move_a, sa);
                        collision_object_and_shape_shift(b, &move_b, sb);
                        a->contact = sb->side;
                    }
                }
            } else {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y -= overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_b.y += overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_carry_rider_horizontal(a, b);
                    b->contact = sa->side;
                    collision_box_ledge_slide_a(b, sb, vb, va);
                }
            }
        } else {
            if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.x -=
                        (va->centre.x < vb->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f);
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else if (collision_object_is_immovable_vs(b, a)) {
                    move_a.x += (va->centre.x < vb->centre.x ? -overlap.x : overlap.x);
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_a.x = (va->centre.x < vb->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f);
                    move_b.x = -move_a.x;
                    collision_object_and_shape_shift(a, &move_a, sa);
                    collision_object_and_shape_shift(b, &move_b, sb);
                }
            } else {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.z -= (va->centre.z < vb->centre.z ? -overlap.z : overlap.z);
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else if (collision_object_is_immovable_vs(b, a)) {
                    move_a.z += (va->centre.z < vb->centre.z ? -overlap.z : overlap.z);
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_a.z = (va->centre.z < vb->centre.z ? -overlap.z / 2.0f : overlap.z / 2.0f);
                    move_b.z = -move_a.z;
                    collision_object_and_shape_shift(a, &move_a, sa);
                    collision_object_and_shape_shift(b, &move_b, sb);
                }
            }
        }
        return 1;
    }
    return 0;
}

int collision_box_pair_contact_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 overlap, move_a, move_b;
    Bounds *pb, *pa;
    move_a = collision_box_pair_contact_zero_move_a;
    move_b = collision_box_pair_contact_zero_move_b;
    pa = (Bounds *)&sa->centre;
    pb = (Bounds *)&sb->centre;
    overlap.x =
        (pa->x + pb->x) - ((0.0f > (pa->centre.x - pb->centre.x)) ? (-pa->centre.x + pb->centre.x)
                                                                  : (pa->centre.x - pb->centre.x));
    overlap.y =
        (pa->y + pb->y) - ((0.0f > (pa->centre.y - pb->centre.y)) ? (-pa->centre.y + pb->centre.y)
                                                                  : (pa->centre.y - pb->centre.y));
    overlap.z =
        (pa->z + pb->z) - ((0.0f > (pa->centre.z - pb->centre.z)) ? (-pa->centre.z + pb->centre.z)
                                                                  : (pa->centre.z - pb->centre.z));
    if (overlap.x > 0.0f && overlap.z > 0.0f && !(overlap.y < 0.0f)) {
        if (collision_pair_is_immovable(a, b)) {
            a->contact = sb->side;
            b->contact = sa->side;
            return 2;
        }
        if (!(overlap.y > 9.0f && (overlap.y > overlap.x || overlap.y > overlap.z))) {
            if (pa->centre.y > pb->centre.y) {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.y -= overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    move_a.y = overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                    collision_carry_rider_horizontal(b, a);
                    a->contact = sb->side;
                    collision_box_ledge_slide_a(a, sa, pa, pb);
                }
            } else {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y -= overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_b.y = overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_carry_rider_horizontal(a, b);
                    b->contact = sa->side;
                    collision_box_ledge_slide_a(b, sb, pb, pa);
                }
            }
        } else if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
            if (collision_object_is_immovable_vs(a, b)) {
                move_b.x = pa->centre.x > pb->centre.x ? -overlap.x : overlap.x;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else if (collision_object_is_immovable_vs(b, a)) {
                move_a.x = pa->centre.x <= pb->centre.x ? -overlap.x : overlap.x;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else {
                move_a.x = pa->centre.x < pb->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f;
                move_b.x = -move_a.x;
                collision_object_and_shape_shift(a, &move_a, sa);
                collision_object_and_shape_shift(b, &move_b, sb);
            }
        } else {
            if (collision_object_is_immovable_vs(a, b)) {
                move_b.z += pa->centre.z > pb->centre.z ? -overlap.z : overlap.z;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else if (collision_object_is_immovable_vs(b, a)) {
                move_a.z = pa->centre.z <= pb->centre.z ? -overlap.z : overlap.z;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else {
                move_a.z = pa->centre.z < pb->centre.z ? -overlap.z / 2.0f : overlap.z / 2.0f;
                move_b.z = -move_a.z;
                collision_object_and_shape_shift(a, &move_a, sa);
                collision_object_and_shape_shift(b, &move_b, sb);
            }
        }
        return 1;
    }
    return 0;
}

int collision_box_cylinder_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 overlap, move_a, move_b;
    Bounds *pb, *pa;
    move_a = collision_box_cylinder_zero_move_a;
    move_b = collision_box_cylinder_zero_move_b;
    pa = (Bounds *)&sa->centre;
    pb = (Bounds *)&sb->centre;
    overlap.x =
        (pa->x + pb->x) - ((0.0f > (pa->centre.x - pb->centre.x)) ? (-pa->centre.x + pb->centre.x)
                                                                  : (pa->centre.x - pb->centre.x));
    overlap.z =
        (pa->z + pb->x) - ((0.0f > (pa->centre.z - pb->centre.z)) ? (-pa->centre.z + pb->centre.z)
                                                                  : (pa->centre.z - pb->centre.z));
    overlap.y = interval_overlap_signed_depth(pa->centre.y + pa->y, pa->centre.y - pa->y,
                                              pb->centre.y + pb->y, pb->centre.y - pb->y);
    if (overlap.x > 0.0f && overlap.z > 0.0f && !(overlap.y < 0.0f)) {
        if (collision_pair_is_immovable(a, b)) {
            a->contact = sb->side;
            b->contact = sa->side;
            return 2;
        }
        if (!(overlap.y > 9.0f && (overlap.y > overlap.x || overlap.y > overlap.z))) {
            if (pa->centre.y > pb->centre.y) {
                if (b->active == 0 && a->fixed == 0) {
                    collision_horizontal_push_separate(
                        a, b, sa, sb,
                        math_signed_sqrt(overlap.x * overlap.x - overlap.z * overlap.z));
                } else if (collision_object_is_immovable_vs(a, b)) {
                    move_b.y = -overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    move_a.y = overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                    collision_carry_rider_horizontal(b, a);
                    a->contact = sb->side;
                    collision_box_ledge_slide_b(a, sa, pa, pb);
                }
            } else {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y = -overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_b.y = overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_carry_rider_horizontal(a, b);
                    b->contact = sa->side;
                    collision_box_ledge_slide_a(b, sb, pb, pa);
                }
            }
        } else if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
            if (collision_object_is_immovable_vs(a, b)) {
                move_b.x = pa->centre.x > pb->centre.x ? -overlap.x : overlap.x;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else if (collision_object_is_immovable_vs(b, a)) {
                move_a.x = pa->centre.x <= pb->centre.x ? -overlap.x : overlap.x;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else {
                move_a.x = pa->centre.x < pb->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f;
                move_b.x = -move_a.x;
                collision_object_and_shape_shift(a, &move_a, sa);
                collision_object_and_shape_shift(b, &move_b, sb);
            }
        } else {
            if (collision_object_is_immovable_vs(a, b)) {
                move_b.z = pa->centre.z > pb->centre.z ? -overlap.z : overlap.z;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else if (collision_object_is_immovable_vs(b, a)) {
                move_a.z = pa->centre.z <= pb->centre.z ? -overlap.z : overlap.z;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else {
                move_a.z = pa->centre.z < pb->centre.z ? -overlap.z / 2.0f : overlap.z / 2.0f;
                move_b.z = -move_a.z;
                collision_object_and_shape_shift(a, &move_a, sa);
                collision_object_and_shape_shift(b, &move_b, sb);
            }
        }
        return 1;
    }
    return 0;
}

int collision_cylinder_sphere_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 direction, move_b, move_a;
    Bounds *pb, *pa;
    float depth, height;
    move_b = collision_cylinder_sphere_zero_move_b;
    move_a = collision_cylinder_sphere_zero_move_a;
    pb = (Bounds *)&sb->centre;
    pa = (Bounds *)&sa->centre;
    depth = pb->x + pa->x -
            math_signed_sqrt((pb->centre.x - pa->centre.x) * (pb->centre.x - pa->centre.x) +
                             (pb->centre.z - pa->centre.z) * (pb->centre.z - pa->centre.z));
    height = interval_overlap_signed_depth(pb->centre.y + pb->x, pb->centre.y - pb->x,
                                           pa->centre.y + pa->y, pa->centre.y - pa->y);
    if (depth > 0.0f && height > 0.0f) {
        if (collision_pair_is_immovable(b, a)) {
            b->contact = sa->side;
            a->contact = sb->side;
            return 2;
        }
        if (!(height > 9.0f && height > depth)) {
            if (pb->centre.y > pa->centre.y) {
                if (a->active == 0 && b->fixed == 0) {
                    collision_horizontal_push_separate(b, a, sb, sa, depth);
                } else if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y -= height;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_b.y += height;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_carry_rider_horizontal(a, b);
                    b->contact = sa->side;
                    collision_box_ledge_slide_b(b, sb, pb, pa);
                }
            } else {
                vector3_direction_between(&pa->centre, &pb->centre, &direction);
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.y -= height;
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    if (collision_object_is_immovable_vs(b, a)) {
                        move_a.x += -(direction.x * depth);
                        move_a.z += -(direction.z * depth);
                    } else {
                        move_b.x += direction.x * depth / 2.0f;
                        move_b.z += direction.z * depth / 2.0f;
                        move_a.x = -move_b.x;
                        move_a.z = -move_b.z;
                        collision_object_and_shape_shift(b, &move_b, sb);
                    }
                    collision_object_and_shape_shift(a, &move_a, sa);
                    a->contact = sb->side;
                }
            }
        } else {
            collision_horizontal_push_separate(b, a, sb, sa, depth);
        }
        return 1;
    }
    return 0;
}

int collision_cylinder_box_resolve(Object *a, Object *b, Shape *sa, Shape *sb)
{
    Vec3 overlap, move_b, move_a;
    Bounds *pb, *pa;
    move_b = collision_cylinder_box_zero_move_b;
    move_a = collision_cylinder_box_zero_move_a;
    pb = (Bounds *)&sb->centre;
    pa = (Bounds *)&sa->centre;
    overlap.x =
        (pb->x + pa->x) - ((0.0f > (pb->centre.x - pa->centre.x)) ? (-pb->centre.x + pa->centre.x)
                                                                  : (pb->centre.x - pa->centre.x));
    overlap.z =
        (pb->z + pa->x) - ((0.0f > (pb->centre.z - pa->centre.z)) ? (-pb->centre.z + pa->centre.z)
                                                                  : (pb->centre.z - pa->centre.z));
    overlap.y = interval_overlap_signed_depth(pb->centre.y + pb->y, pb->centre.y - pb->y,
                                              pa->centre.y + pa->y, pa->centre.y - pa->y);
    if (overlap.x > 0.0f && overlap.z > 0.0f && !(overlap.y < 0.0f)) {
        if (collision_pair_is_immovable(b, a)) {
            b->contact = sa->side;
            a->contact = sb->side;
            return 2;
        }
        if (!(overlap.y > 9.0f && (overlap.y > overlap.x || overlap.y > overlap.z))) {
            if (pb->centre.y > pa->centre.y) {
                if (a->active == 0 && b->fixed == 0) {
                    collision_horizontal_push_separate(
                        b, a, sb, sa,
                        math_signed_sqrt(overlap.x * overlap.x - overlap.z * overlap.z));
                } else if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y = -overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_b.y = overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_carry_rider_horizontal(a, b);
                    b->contact = sa->side;
                    collision_box_ledge_slide_b(b, sb, pb, pa);
                }
            } else {
                if (collision_object_is_immovable_vs(a, b)) {
                    move_b.y = -overlap.y;
                    collision_object_and_shape_shift(b, &move_b, sb);
                } else {
                    move_a.y = overlap.y;
                    collision_object_and_shape_shift(a, &move_a, sa);
                    collision_carry_rider_horizontal(b, a);
                    a->contact = sb->side;
                    collision_box_ledge_slide_a(a, sa, pa, pb);
                }
            }
        } else if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
            if (collision_object_is_immovable_vs(b, a)) {
                move_a.x = pb->centre.x > pa->centre.x ? -overlap.x : overlap.x;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else if (collision_object_is_immovable_vs(a, b)) {
                move_b.x = pb->centre.x <= pa->centre.x ? -overlap.x : overlap.x;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else {
                move_b.x = pb->centre.x < pa->centre.x ? -overlap.x / 2.0f : overlap.x / 2.0f;
                move_a.x = -move_b.x;
                collision_object_and_shape_shift(b, &move_b, sb);
                collision_object_and_shape_shift(a, &move_a, sa);
            }
        } else {
            if (collision_object_is_immovable_vs(b, a)) {
                move_a.z = pb->centre.z > pa->centre.z ? -overlap.z : overlap.z;
                collision_object_and_shape_shift(a, &move_a, sa);
            } else if (collision_object_is_immovable_vs(a, b)) {
                move_b.z = pb->centre.z <= pa->centre.z ? -overlap.z : overlap.z;
                collision_object_and_shape_shift(b, &move_b, sb);
            } else {
                move_b.z = pb->centre.z < pa->centre.z ? -overlap.z / 2.0f : overlap.z / 2.0f;
                move_a.z = -move_b.z;
                collision_object_and_shape_shift(b, &move_b, sb);
                collision_object_and_shape_shift(a, &move_a, sa);
            }
        }
        return 1;
    }
    return 0;
}
/* ==== section 12: collision_cylinder_pair_response.c ==== */
#define CylinderShape s12_CylinderShape
#define CylinderVolume s12_CylinderVolume
#define Object s12_Object
typedef struct {
    Vec3 centre;
    float radius;
    float height;
} CylinderVolume;
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    CylinderVolume volume;
} CylinderShape;
typedef struct {
    char active;
    char pad1[0x125];
    char fixed;
    char pad127[0x135 - 0x127];
    signed char contact;
} Object;

extern const Vec3 collision_cylinder_pair_zero_move_a, collision_cylinder_pair_zero_move_b;

/* Resolve deep overlaps sideways and shallow overlaps as vertical contact. */
int collision_cylinder_pair_resolve(Object *a, Object *b, CylinderShape *sa, CylinderShape *sb)
{
    Vec3 move_a, move_b;
    CylinderVolume *pa, *pb;
    float depth;
    float height;
    move_a = collision_cylinder_pair_zero_move_a;
    move_b = collision_cylinder_pair_zero_move_b;
    pa = &sa->volume;
    pb = &sb->volume;
    depth = pa->radius + pb->radius -
            math_signed_sqrt((pa->centre.x - pb->centre.x) * (pa->centre.x - pb->centre.x) +
                             (pa->centre.z - pb->centre.z) * (pa->centre.z - pb->centre.z));
    height = interval_overlap_signed_depth(pa->centre.y + pa->height, pa->centre.y - pa->height,
                                           pb->centre.y + pb->height, pb->centre.y - pb->height);
    if (depth > 0.0f && height > 0.0f) {
        if (collision_pair_is_immovable(a, b)) {
            a->contact = sb->group;
            b->contact = sa->group;
            return 2;
        }
        if (!(height > 9.0f) || !(height > depth)) {
            if (a->active || pa->centre.y > pb->centre.y || b->fixed != 0) {
                if (b->active || pa->centre.y < pb->centre.y || a->fixed)
                    goto vertical;
            }
            collision_horizontal_push_separate(a, b, sa, sb, depth);
            goto end;
        vertical:
            if (pa->centre.y > pb->centre.y) {
                collision_object_is_immovable_vs(a, b)
                    ? (void)(move_b.y -= height, collision_object_and_shape_shift(b, &move_b, sb))
                    : (void)(move_a.y += height, collision_object_and_shape_shift(a, &move_a, sa),
                             collision_carry_rider_horizontal(b, a), a->contact = sb->group,
                             collision_box_ledge_slide_b(a, sa, pa, pb));
                goto end;
            } else {
                if (collision_object_is_immovable_vs(b, a)) {
                    move_a.y -= height;
                    collision_object_and_shape_shift(a, &move_a, sa);
                } else {
                    move_b.y += height;
                    collision_object_and_shape_shift(b, &move_b, sb);
                    collision_carry_rider_horizontal(a, b);
                    b->contact = sa->group;
                    collision_box_ledge_slide_b(b, sb, pb, pa);
                }
            }
        } else {
            collision_horizontal_push_separate(a, b, sa, sb, depth);
        }
    end:
        return 1;
    }
    return 0;
}
#undef CylinderShape
#undef CylinderVolume
#undef Object
/* ==== section 13: collision_box_contact_response.c ==== */
#define Body s13_Body
#define Bounds s13_Bounds
#define Shape s13_Shape
typedef struct {
    Vec3 center;
    float x, y, z;
} Bounds;
typedef struct {
    signed char active, kind, part, count, group;
    char pad5[3];
    Bounds volume;
} Shape;
typedef struct {
    char pad0[0x126];
    signed char shape_mode;
    char pad127[0x135 - 0x127];
    signed char contact_side;
} Body;
typedef int (*PairResponse)(Body *, Body *, Shape *, Shape *);
extern PairResponse const collision_shape_pair_responses[][3];
extern Vec3 collision_box_pair_zero_move;

void collision_apply_shape_response(a, b, as, bs) Body *a;
Body *b;
Shape *as;
Shape *bs;
{
    if (collision_shape_pair_responses[as->kind][bs->kind](a, b, as, bs)) {
        collision_body_region_add_other(a, b, bs);
        collision_body_region_add_other(b, a, as);
    }
    if (b->shape_mode != 2)
        collision_body_floor_test_shape(a, b, bs);
    if (a->shape_mode != 2)
        collision_body_floor_test_shape(b, a, as);
}

int collision_box_pair_resolve(Shape *sa, Body *object, Shape *sb)
{
    Vec3 overlap;
    Vec3 move;
    Bounds *b;
    Bounds *a;
    move = collision_box_pair_zero_move;
    a = &sa->volume;
    b = &sb->volume;
    overlap.x =
        (a->x + b->x) - ((0.0f > (a->center.x - b->center.x)) ? ((-a->center.x) + b->center.x)
                                                              : (a->center.x - b->center.x));
    overlap.y =
        (a->y + b->y) - ((0.0f > (a->center.y - b->center.y)) ? ((-a->center.y) + b->center.y)
                                                              : (a->center.y - b->center.y));
    overlap.z =
        (a->z + b->z) - ((0.0f > (a->center.z - b->center.z)) ? ((-a->center.z) + b->center.z)
                                                              : (a->center.z - b->center.z));
    if (overlap.x > 0.0f && overlap.z > 0.0f && overlap.y > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact_side = sa->group;
            return 2;
        }
        if ((!(overlap.y > 9.0f)) || ((!(overlap.y > overlap.x)) && (!(overlap.y > overlap.z)))) {
            move.y += (a->center.y > b->center.y) ? (-overlap.y) : (overlap.y);
            collision_object_and_shape_shift(object, &move, sb);
            if (a->center.y < b->center.y) {
                object->contact_side = sa->group;
            }
            collision_box_ledge_slide_a(object, sb, b, a);
        } else {
            if ((!(overlap.x > overlap.y)) && (!(overlap.x > overlap.z))) {
                move.x = (a->center.x > b->center.x) ? (-overlap.x) : (overlap.x);
            } else {
                move.z = (a->center.z > b->center.z) ? (-overlap.z) : (overlap.z);
            }
            collision_object_and_shape_shift(object, &move, sb);
        }
        return 1;
    }
    return 0;
}
#undef Body
#undef Bounds
#undef Shape
/* ==== section 14: collision_box_resolves.c ==== */
#define Body s14_Body
#define Bounds s14_Bounds
#define Shape s14_Shape
typedef struct {
    Vector center;
    float x, y, z;
} Bounds;
typedef struct {
    char pad0[4];
    signed char side;
    char pad5[3];
    Bounds bounds;
} Shape;
typedef struct {
    char pad0[309];
    signed char contact_side;
} Body;
extern Vector collision_box_interval_zero_move;
extern Vector collision_box_extent_zero_move;
extern Vector collision_box_radial_zero_move;
int collision_box_interval_resolve(Shape *sa, Body *object, Shape *sb);
int collision_box_extent_resolve(Shape *sa, Body *object, Shape *sb);
int collision_box_radial_resolve(Shape *sa, Body *object, Shape *sb);

int collision_box_interval_resolve(Shape *sa, Body *object, Shape *sb)
{
    Vector overlap;
    Vector move;
    Bounds *b;
    Bounds *a;
    float by, bh;
    move = collision_box_interval_zero_move;
    a = &sa->bounds;
    b = &sb->bounds;
    overlap.x =
        (a->x + b->x) - ((0.0f > (a->center.x - b->center.x)) ? ((-a->center.x) + b->center.x)
                                                              : (a->center.x - b->center.x));
    overlap.z =
        (a->z + b->x) - ((0.0f > (a->center.z - b->center.z)) ? ((-a->center.z) + b->center.z)
                                                              : (a->center.z - b->center.z));
    by = b->center.y;
    bh = b->y;
    overlap.y =
        interval_overlap_signed_depth(a->center.y + a->y, a->center.y - a->y, by + bh, by - bh);
    if (overlap.x > 0.0f && overlap.z > 0.0f && overlap.y > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact_side = sa->side;
            return 2;
        }
        if ((!(overlap.y > 9.0f)) || ((!(overlap.y > overlap.x)) && (!(overlap.y > overlap.z)))) {
            move.y = (a->center.y > b->center.y) ? (-overlap.y) : (overlap.y);
            collision_object_and_shape_shift(object, &move, sb);
            if (a->center.y < b->center.y) {
                object->contact_side = sa->side;
                collision_box_ledge_slide_a(object, sb, b, a);
            }
        } else {
            if ((!(overlap.x > overlap.y)) && (!(overlap.x > overlap.z))) {
                move.x = (a->center.x > b->center.x) ? (-overlap.x) : (overlap.x);
            } else {
                move.z = (a->center.z > b->center.z) ? (-overlap.z) : (overlap.z);
            }
            collision_object_and_shape_shift(object, &move, sb);
        }
        return 1;
    }
    return 0;
}

int collision_box_extent_resolve(Shape *sa, Body *object, Shape *sb)
{
    Vector overlap;
    Vector move;
    Bounds *b;
    Bounds *a;
    move = collision_box_extent_zero_move;
    a = &sa->bounds;
    b = &sb->bounds;
    overlap.x =
        (a->x + b->x) - ((0.0f > (a->center.x - b->center.x)) ? ((-a->center.x) + b->center.x)
                                                              : (a->center.x - b->center.x));
    overlap.z =
        (a->z + b->x) - ((0.0f > (a->center.z - b->center.z)) ? ((-a->center.z) + b->center.z)
                                                              : (a->center.z - b->center.z));
    overlap.y =
        (a->y + b->x) - ((0.0f > (a->center.y - b->center.y)) ? ((-a->center.y) + b->center.y)
                                                              : (a->center.y - b->center.y));
    if (overlap.x > 0.0f && overlap.z > 0.0f && overlap.y > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact_side = sa->side;
            return 2;
        }
        if ((!(overlap.y > 9.0f)) || ((!(overlap.y > overlap.x)) && (!(overlap.y > overlap.z)))) {
            move.y += (a->center.y > b->center.y) ? (-overlap.y) : (overlap.y);
            collision_object_and_shape_shift(object, &move, sb);
            if (a->center.y < b->center.y) {
                object->contact_side = sa->side;
                collision_box_ledge_slide_a(object, sb, b, a);
            }
        } else {
            if ((!(overlap.x > overlap.y)) && (!(overlap.x > overlap.z))) {
                move.x = (a->center.x > b->center.x) ? (-overlap.x) : (overlap.x);
            } else {
                move.z = (a->center.z > b->center.z) ? (-overlap.z) : (overlap.z);
            }
            collision_object_and_shape_shift(object, &move, sb);
        }
        return 1;
    }
    return 0;
}

int collision_box_radial_resolve(Shape *sa, Body *object, Shape *sb)
{
    Vector overlap;
    Vector direction;
    Vector move;
    Bounds *b;
    Bounds *a;
    move = collision_box_radial_zero_move;
    a = &sa->bounds;
    b = &sb->bounds;
    overlap.x =
        (b->x + a->x) - ((0.0f > (a->center.x - b->center.x)) ? ((-a->center.x) + b->center.x)
                                                              : (a->center.x - b->center.x));
    overlap.z =
        (b->z + a->x) - ((0.0f > (a->center.z - b->center.z)) ? ((-a->center.z) + b->center.z)
                                                              : (a->center.z - b->center.z));
    overlap.y = interval_overlap_signed_depth(b->center.y + b->y, b->center.y - b->y,
                                              a->center.y + a->y, a->center.y - a->y);
    if (overlap.x > 0.0f && overlap.z > 0.0f && overlap.y > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact_side = sa->side;
            return 2;
        }
        if ((!(overlap.y > 9.0f)) || ((!(overlap.y > overlap.x)) && (!(overlap.y > overlap.z)))) {
            move.y += (a->center.y > b->center.y) ? (-overlap.y) : (overlap.y);
            collision_object_and_shape_shift(object, &move, sb);
            if (a->center.y < b->center.y) {
                object->contact_side = sa->side;
                collision_box_ledge_slide_b(object, sb, b, a);
            }
        } else if ((!(overlap.x > overlap.y)) && (!(overlap.x > overlap.z))) {
            vector3_horizontal_direction_coords(a->center.x, a->center.z, b->center.x, b->center.z,
                                                &direction);
            move.x += direction.x * overlap.x;
            move.z += direction.z * overlap.x;
            collision_object_and_shape_shift(object, &move, sb);
        } else if ((overlap.x > overlap.z) && (overlap.y > overlap.z)) {
            vector3_horizontal_direction_coords(a->center.x, a->center.z, b->center.x, b->center.z,
                                                &direction);
            move.x += direction.x * overlap.z;
            move.z += direction.z * overlap.z;
            collision_object_and_shape_shift(object, &move, sb);
        }
        return 1;
    }
    return 0;
}
#undef Body
#undef Bounds
#undef Shape
/* ==== section 15: collision_round_shape_responses.c ==== */
#define Geom s15_Geom
#define Obj s15_Obj
#define Shape s15_Shape
typedef struct {
    Vec3 center;
    float r, h, d;
} Geom;
typedef struct {
    char pad0[4];
    signed char id;
    char pad5[3];
    Geom g;
} Shape;
typedef struct {
    char pad0[0x135];
    signed char contact;
} Obj;
extern Vec3 collision_round_volume_zero_move;
extern Vec3 collision_resolve_cylinder_sphere_zero_move;
extern Vec3 collision_resolve_sphere_box_zero_delta;

/* Resolve cylinder overlap by moving along the vertical or horizontal contact normal. */
int collision_resolve_round_volume_overlap(Shape *sa, Obj *object, Shape *sb)
{
    Vec3 direction, move;
    Geom *a, *b;
    float depth, h;
    move = collision_round_volume_zero_move;
    a = &sa->g;
    b = &sb->g;
    depth = a->r + b->r -
            math_signed_sqrt((a->center.x - b->center.x) * (a->center.x - b->center.x) +
                             (a->center.z - b->center.z) * (a->center.z - b->center.z));
    h = interval_overlap_signed_depth(a->center.y + a->h, a->center.y - a->h, b->center.y + b->h,
                                      b->center.y - b->h);
    if (depth > 0.0f && h > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact = sa->id;
            return 2;
        }
        if (!(h > 9.0f) || !(h > depth)) {
            move.y += a->center.y > b->center.y ? -h : h;
            collision_object_and_shape_shift(object, &move, sb);
            if (a->center.y < b->center.y) {
                object->contact = sa->id;
                collision_box_ledge_slide_b(object, sb, b, a);
            }
        } else {
            Vec3 *normal = &direction;
            vector3_horizontal_direction_coords(normal, b->center.x, b->center.z, a->center.x,
                                                a->center.z);
            move.x += -(direction.x * depth);
            move.z += -(direction.z * depth);
            collision_object_and_shape_shift(object, &move, sb);
        }
        return 1;
    }
    return 0;
}

/* The second shape is spherical, so its radius also bounds its vertical interval. */
int collision_resolve_cylinder_sphere(Shape *sa, Obj *o, Shape *sb)
{
    Vec3 direction;
    Vec3 move;
    Geom *a;
    Geom *b;
    float height;
    float depth;
    move = collision_resolve_cylinder_sphere_zero_move;
    a = &sa->g;
    b = &sb->g;
    depth = (a->r + b->r) -
            math_signed_sqrt(((a->center.x - b->center.x) * (a->center.x - b->center.x)) +
                             ((a->center.z - b->center.z) * (a->center.z - b->center.z)));
    height = interval_overlap_signed_depth(b->center.y + b->r, b->center.y - b->r,
                                           a->center.y + a->h, a->center.y - a->h);
    if ((depth > 0) && (height > 0)) {
        if (collision_object_is_static(o)) {
            o->contact = sa->id;
            return 2;
        }
        if ((!(height > 9.0f)) || (!(height > depth))) {
            move.y += (a->center.y > b->center.y) ? (-height) : (height);
            collision_object_and_shape_shift(o, &move, sb);
            if (a->center.y < b->center.y) {
                o->contact = sa->id;
                collision_box_ledge_slide_b(o, sb, b, a);
            }
            return 1;
        }
        goto horizontal;
    }
    goto miss;
horizontal : {
    Vec3 *normal_out = &direction;
    vector3_horizontal_direction_coords(normal_out, b->center.x, b->center.z, a->center.x,
                                        a->center.z);
}
    move.x += -(direction.x * depth);
    move.z += -(direction.z * depth);
    collision_object_and_shape_shift(o, &move, sb);
    return 1;
miss:
    return 0;
}

/* Use the sphere radius and all three box half-extents to choose a separating direction. */
int collision_resolve_sphere_box(Shape *a, Obj *o, Shape *b)
{
    Vec3 overlap, normal, delta;
    Geom *gb, *ga;

    delta = collision_resolve_sphere_box_zero_delta;
    ga = &a->g;
    gb = &b->g;
    overlap.x =
        (gb->r + ga->r) - ((gb->center.x - ga->center.x) < 0.0f ? -gb->center.x + ga->center.x
                                                                : (gb->center.x - ga->center.x));
    overlap.z =
        (gb->d + ga->r) - ((gb->center.z - ga->center.z) < 0.0f ? -gb->center.z + ga->center.z
                                                                : (gb->center.z - ga->center.z));
    overlap.y =
        (gb->h + ga->r) - ((gb->center.y - ga->center.y) < 0.0f ? -gb->center.y + ga->center.y
                                                                : (gb->center.y - ga->center.y));
    if (overlap.x > 0.0f) {
        if (overlap.z > 0.0f) {
            if (overlap.y > 0.0f) {
                if (collision_object_is_static(o)) {
                    o->contact = a->id;
                    return 2;
                }
                if (!(overlap.y > 9.0f && (overlap.y > overlap.x || overlap.y > overlap.z))) {
                    if (ga->center.y > gb->center.y) {
                        delta.y += ga->center.y > gb->center.y ? -overlap.y : overlap.y;
                    } else {
                        Vec3 *normal_out = &normal;
                        vector3_horizontal_direction_coords(normal_out, ga->center.x, ga->center.z,
                                                            gb->center.x, gb->center.z);
                        delta.x += normal.x * (overlap.z > overlap.x ? overlap.x : overlap.z);
                        delta.z += normal.z * (overlap.x < overlap.z ? overlap.x : overlap.z);
                    }
                } else {
                    if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
                        delta.x = ga->center.x > gb->center.x ? -overlap.x : overlap.x;
                    } else {
                        delta.z = ga->center.z > gb->center.z ? -overlap.z : overlap.z;
                    }
                }
                collision_object_and_shape_shift(o, &delta, b);
                return 1;
            }
        }
    }
    return 0;
}
#undef Geom
#undef Obj
#undef Shape
/* ==== section 16: collision_sphere_cylinder_response.c ==== */
#define CylinderShape s16_CylinderShape
#define CylinderVolume s16_CylinderVolume
#define Object s16_Object
#define SphereShape s16_SphereShape
#define SphereVolume s16_SphereVolume
typedef struct {
    Vec3 centre;
    float radius;
} SphereVolume;
typedef struct {
    Vec3 centre;
    float radius;
    float height;
} CylinderVolume;
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    SphereVolume volume;
} SphereShape;
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    CylinderVolume volume;
} CylinderShape;
typedef struct {
    char pad0[0x135];
    signed char contact;
} Object;

extern Vec3 collision_resolve_sphere_cylinder_zero_move;

/* Push an object's sphere out of a cylinder, vertically when it rests above it, else horizontally. */
int collision_resolve_sphere_cylinder(SphereShape *sa, Object *object, CylinderShape *sb)
{
    Vec3 direction, move;
    SphereVolume *a;
    CylinderVolume *b;
    float depth, height;
    move = collision_resolve_sphere_cylinder_zero_move;
    a = &sa->volume;
    b = &sb->volume;
    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = interval_overlap_signed_depth(a->centre.y + a->radius, a->centre.y - a->radius,
                                           b->centre.y + b->height, b->centre.y - b->height);
    if (depth > 0.0f && height > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact = sa->group;
            return 2;
        }
        vector3_horizontal_direction_coords(a->centre.x, a->centre.z, b->centre.x, b->centre.z,
                                            &direction);
        if ((!(height > 9.0f) || !(height > depth)) && a->centre.y > b->centre.y) {
            move.y += a->centre.y > b->centre.y ? -height : height;
            collision_object_and_shape_shift(object, &move, sb);
        } else {
            move.x += -(direction.x * depth);
            move.z += -(direction.z * depth);
            collision_object_and_shape_shift(object, &move, sb);
            return 1;
        }
        return 1;
    }
    return 0;
}
#undef CylinderShape
#undef CylinderVolume
#undef Object
#undef SphereShape
#undef SphereVolume
/* ==== section 17: n12.c ==== */
#define Body s17_Body
#define BodyTemplate s17_BodyTemplate
#define Clock s17_Clock
#define DrawShape s17_DrawShape
#define Region s17_Region
#define Shape s17_Shape
#define Volume s17_Volume
#define World s17_World
#define cylinder s17_cylinder
#define size s17_size
typedef struct {
    Vec3 centre;
    float radius, height, depth;
} Volume;
typedef struct {
    signed char colour, kind, part, count, group;
    char pad5[3];
    Volume volume;
} Shape;
typedef struct {
    signed char colour, kind, part, count, group;
    char pad5[3];
    Vec3 centre;
    union {
        float radius;
        Vec3 half;
        struct {
            float radius, height;
        } cylinder;
    } size;
} DrawShape;
typedef struct Region Region;
struct Region {
    Region *next;
    void *other;
    Shape *shape;
};
typedef struct Body Body;
struct Body {
    signed char active, player;
    char pad2[0xc - 2];
    Body *next;
    char pad10[0x28 - 0x10];
    Vec3 position;
    char pad34[0x124 - 0x34];
    signed char kind, group, mode;
    char pad127;
    short set;
    short hits[2];
    short mask;
    char pad130[0x135 - 0x130];
    signed char contact;
    signed char hit_count;
    char pad137[0x168 - 0x137];
    float floor;
    Vec3 previous;
    Vec3 velocity;
    char pad184[0x404 - 0x184];
    Region *regions;
    char pad408[0x40c - 0x408];
    void *floor_other;
    Shape *floor_shape;
};
typedef int (*ShapeTest)(Shape *, Object *, Shape *);

extern VecXZ collision_quadrant_centers[][3];
extern float collision_world_time;
extern ShapeTest const collision_stage_shape_tests[][3];
#define object_list_heads ((Body * (*)) object_list_heads)
typedef struct {
    char pad0[48];
    float time;
} Clock;
extern GamePlayer player_table[];
#define player_table ((Clock *)player_table) /* this unit's view */

extern int collision_body_region_add_stage();

int collision_resolve_sphere_pair_stage(Shape *sa, Body *object, Shape *sb)
{
    Vec3 direction, move;
    Volume *a, *b;
    float depth;
    a = &sa->volume;
    b = &sb->volume;
    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    if (depth > 0.0f) {
        if (collision_object_is_static(object)) {
            object->contact = sa->group;
            return 2;
        }
        vector3_horizontal_direction_coords(a->centre.x, a->centre.z, b->centre.x, b->centre.z,
                                            &direction);
        move.x = -(direction.x * depth);
        move.z = -(direction.z * depth);
        move.y = 0.0f;
        collision_object_and_shape_shift(object, &move, sb);
        return 1;
    }
    return 0;
}

void collision_stage_shape_response(Shape *shape, Object *body, Shape *other)
{
    if (collision_stage_shape_tests[shape->kind][other->kind](shape, body, other))
        collision_body_region_add_stage(body, shape);
    collision_body_floor_test_shape(body, 0, shape);
}

void collision_all_groups_pair_resolve(void)
{
    int group, i, j, count, last;
    CollisionGroupEntry *e, *f;
    Object *owner, *other;
    Shape *shape;
    for (group = 0; group < 4; group++) {
        e = &collision_group_entries[group][0];
        last = (count = collision_group_counts[group]) - 1;
        for (i = 0; i < last; i++) {
            owner = e->object;
            shape = e->shape;
            f = ++e;
            for (j = i + 1; j < count; j++, f++) {
                other = f->object;
                if (owner != other) {
                    if (!owner) {
                        if (other->flags[2] & 16)
                            collision_stage_shape_response(shape, other, f->shape);
                    } else if (!other) {
                        if (owner->flags[2] & 16)
                            collision_stage_shape_response(f->shape, owner, shape);
                    } else if ((owner->state & other->flags[2]) &&
                               (owner->flags[2] & other->state)) {
                        collision_apply_shape_response(owner, other, shape, f->shape);
                    }
                }
            }
        }
    }
}

void collision_body_list_velocity_commit(Body *o)
{
    while (o) {
        if (o->mask) {
            vector3_subtract(&o->velocity, &o->position, &o->velocity);
            if (o->velocity.y > 0.0f && o->velocity.y < 0.1f)
                o->velocity.y = 0.0f;
        }
        o->previous = o->position;
        o = o->next;
    }
}

void collision_all_lists_velocity_commit(void)
{
    collision_body_list_velocity_commit(object_list_heads[0]);
    collision_body_list_velocity_commit(object_list_heads[1]);
    collision_body_list_velocity_commit(object_list_heads[2]);
    collision_body_list_velocity_commit(object_list_heads[9]);
}

void collision_stage_cache_build_thunk(void)
{
    collision_stage_cache_build();
}

void collision_world_frame_update(void)
{
    collision_world_sort_and_floor_pass();
    collision_world_time = player_table[0].time;
    perf_profile_begin_sample(6);
    collision_all_groups_pair_resolve();
    collision_all_lists_velocity_commit();
    perf_profile_end_sample();
}

void collision_debug_draw_object_shapes(Object *object)
{
    Shape *group;
    Vec3 colour;
    DrawShape shape;
    int i, skip;
    if (!object->kind)
        return;
    group = collision_shape_group_get(object->kind, object->variant, object->group);
    for (i = 0; i < group->count; i++) {
        shape = *(DrawShape *)collision_shape_entry_get(object->kind, object->variant,
                                                        object->group, i);
        skip = 0;
        if (!shape.colour)
            continue;
        switch (shape.colour) {
        case 1:
            colour.x = 1.0f;
            colour.y = 0.0f;
            colour.z = 0.0f;
            break;
        case 2:
            colour.x = 0.0f;
            colour.y = 0.0f;
            colour.z = 1.0f;
            break;
        case 4:
            colour.x = 0.0f;
            colour.y = 1.0f;
            colour.z = 0.0f;
            break;
        case 3:
            colour.x = 1.0f;
            colour.y = 0.0f;
            colour.z = 1.0f;
            break;
        case 5:
            colour.x = 1.0f;
            colour.y = 1.0f;
            colour.z = 0.0f;
            break;
        case 6:
            colour.x = 0.0f;
            colour.y = 1.0f;
            colour.z = 1.0f;
            break;
        case 7:
            colour.x = 1.0f;
            colour.y = 1.0f;
            colour.z = 1.0f;
            break;
        case 0:
        default:
            skip = 1;
            break;
        }
        if (skip)
            continue;
        collision_point_transform_by_part(object, &shape.centre, shape.part);
        collision_shape_scale_to_owner(object, &shape);
        switch (shape.kind) {
        case 0:
            collision_debug_draw_sphere(&shape.centre, shape.size.radius, &colour);
            break;
        case 1:
            collision_debug_draw_box(&shape.centre, &shape.size.half, &colour);
            break;
        case 2:
            collision_debug_draw_cylinder(&shape.centre, shape.size.cylinder.height,
                                          shape.size.cylinder.radius, &colour);
            break;
        }
    }
}

void collision_debug_draw_object_list(Object *o)
{
    while (o) {
        collision_debug_draw_object_shapes(o);
        o = o->next;
    }
}

void collision_debug_draw_all_objects(void)
{
    collision_debug_draw_object_list((Object *)object_list_heads[0]);
    collision_debug_draw_object_list((Object *)object_list_heads[2]);
    collision_debug_draw_object_list((Object *)object_list_heads[1]);
    collision_debug_draw_object_list((Object *)object_list_heads[9]);
}

void collision_debug_grid_style_set(void)
{
    render_set_line_subdivide_step(32.0f);
    render_set_line_width(1.0f);
}

void collision_debug_draw_world_grid(void)
{
    Vec3 from, to;
    int i;
    unsigned int colour = 0x8888;
    for (i = 0; i < 100; i++) {
        from.x = -5000.0f;
        from.y = 0.0f;
        from.z = (float)i * 100.0f - 5000.0f;
        to.x = 5000.0f;
        to.y = 0.0f;
        to.z = (float)i * 100.0f - 5000.0f;
        render_draw_line_list0_second(&from, &to, colour);
    }
    for (i = 0; i < 100; i++) {
        from.x = (float)i * 100.0f - 5000.0f;
        from.y = 0.0f;
        from.z = -5000.0f;
        to.x = (float)i * 100.0f - 5000.0f;
        to.y = 0.0f;
        to.z = 5000.0f;
        render_draw_line_list0_second(&from, &to, colour);
    }
}

void collision_quadrant_state_reset(int mode, int pass)
{
    collision_quadrant_center = collision_quadrant_centers[mode][pass];
    collision_primary_group_counts[0] = collision_primary_group_counts[1] =
        collision_primary_group_counts[2] = collision_primary_group_counts[3] =
            collision_secondary_group_counts[0] = collision_secondary_group_counts[1] =
                collision_secondary_group_counts[2] = collision_secondary_group_counts[3] =
                    collision_group_counts[0] = collision_group_counts[1] =
                        collision_group_counts[2] = collision_group_counts[3] = 0;
}

void collision_point_quadrant_bit_set(mask, x, z) unsigned int *mask;
float x;
float z;
{
    if (x > collision_quadrant_center.x && z > collision_quadrant_center.z)
        *mask |= 1;
    else if (x > collision_quadrant_center.x && collision_quadrant_center.z > z)
        *mask |= 2;
    else if (collision_quadrant_center.x > x && z > collision_quadrant_center.z)
        *mask |= 4;
    else if (collision_quadrant_center.x > x && collision_quadrant_center.z > z)
        *mask |= 8;
}

void collision_point_quadrant_high_bit_set(unsigned int *mask, float x, float z)
{
    if (x > collision_quadrant_center.x && z > collision_quadrant_center.z)
        *mask |= 16;
    else if (x > collision_quadrant_center.x && collision_quadrant_center.z > z)
        *mask |= 32;
    else if (collision_quadrant_center.x > x && z > collision_quadrant_center.z)
        *mask |= 64;
    else if (collision_quadrant_center.x > x && collision_quadrant_center.z > z)
        *mask |= 128;
}

void collision_world_entries_append(Object *owner, Shape *shape, unsigned int mask, float depth)
{
    int group;
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            collision_group_entries[group][collision_group_counts[group]].top = depth;
            collision_group_entries[group][collision_group_counts[group]].shape = shape;
            collision_group_entries[group][collision_group_counts[group]++].object = owner;
        }
    }
}

void collision_world_entries_insert_sorted(Object *owner, Shape *shape, unsigned int mask,
                                           float depth)
{
    int group, i, found;
    for (group = 0; group < 4; group++) {
        if (mask & (1 << group)) {
            found = 0;
            for (i = 0; i < collision_group_counts[group]; i++)
                if (collision_group_entries[group][i].object == owner)
                    found = 1;
            if (!found) {
                collision_group_entries[group][collision_group_counts[group]].top = depth;
                collision_group_entries[group][collision_group_counts[group]].shape = shape;
                collision_group_entries[group][collision_group_counts[group]++].object = owner;
            }
        }
    }
}

void collision_shape_world_append(Object *owner, Shape *shape)
{
    unsigned int mask = 0;
    Volume *v = &shape->volume;
    switch (shape->kind) {
    case 0:
    case 2:
    default:
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z + v->radius);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z + v->radius);
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z - v->radius);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z - v->radius);
        break;
    case 1:
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z + v->depth);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z + v->depth);
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z - v->depth);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z - v->depth);
        break;
    }
    collision_world_entries_append(owner, shape, mask, 0.0f);
}

void collision_shape_world_high_append(Object *owner, Shape *shape)
{
    unsigned int mask = 0;
    Volume *v = &shape->volume;
    switch (shape->kind) {
    case 0:
    case 2:
    default:
        collision_point_quadrant_high_bit_set(&mask, v->centre.x + v->radius,
                                              v->centre.z + v->radius);
        collision_point_quadrant_high_bit_set(&mask, v->centre.x - v->radius,
                                              v->centre.z + v->radius);
        collision_point_quadrant_high_bit_set(&mask, v->centre.x + v->radius,
                                              v->centre.z - v->radius);
        collision_point_quadrant_high_bit_set(&mask, v->centre.x - v->radius,
                                              v->centre.z - v->radius);
        break;
    case 1:
        collision_point_quadrant_high_bit_set(&mask, v->centre.x + v->radius,
                                              v->centre.z + v->depth);
        collision_point_quadrant_high_bit_set(&mask, v->centre.x - v->radius,
                                              v->centre.z + v->depth);
        collision_point_quadrant_high_bit_set(&mask, v->centre.x + v->radius,
                                              v->centre.z - v->depth);
        collision_point_quadrant_high_bit_set(&mask, v->centre.x - v->radius,
                                              v->centre.z - v->depth);
        break;
    }
    collision_world_entries_append(owner, shape, mask, 0.0f);
}

void collision_shape_quadrant_mask_or(unsigned int *mask, Shape *shape)
{
    Volume *v = &shape->volume;
    switch (shape->kind) {
    case 0:
    case 2:
    default:
        collision_point_quadrant_bit_set(mask, v->centre.x + v->radius, v->centre.z + v->radius);
        collision_point_quadrant_bit_set(mask, v->centre.x - v->radius, v->centre.z + v->radius);
        collision_point_quadrant_bit_set(mask, v->centre.x + v->radius, v->centre.z - v->radius);
        collision_point_quadrant_bit_set(mask, v->centre.x - v->radius, v->centre.z - v->radius);
        break;
    case 1:
        collision_point_quadrant_bit_set(mask, v->centre.x + v->radius, v->centre.z + v->depth);
        collision_point_quadrant_bit_set(mask, v->centre.x - v->radius, v->centre.z + v->depth);
        collision_point_quadrant_bit_set(mask, v->centre.x + v->radius, v->centre.z - v->depth);
        collision_point_quadrant_bit_set(mask, v->centre.x - v->radius, v->centre.z - v->depth);
        break;
    }
}

void collision_shape_quadrant_high_mask_or(unsigned int *mask, Shape *shape)
{
    Volume *v = &shape->volume;
    switch (shape->kind) {
    case 0:
    case 2:
    default:
        collision_point_quadrant_high_bit_set(mask, v->centre.x + v->radius,
                                              v->centre.z + v->radius);
        collision_point_quadrant_high_bit_set(mask, v->centre.x - v->radius,
                                              v->centre.z + v->radius);
        collision_point_quadrant_high_bit_set(mask, v->centre.x + v->radius,
                                              v->centre.z - v->radius);
        collision_point_quadrant_high_bit_set(mask, v->centre.x - v->radius,
                                              v->centre.z - v->radius);
        break;
    case 1:
        collision_point_quadrant_high_bit_set(mask, v->centre.x + v->radius,
                                              v->centre.z + v->depth);
        collision_point_quadrant_high_bit_set(mask, v->centre.x - v->radius,
                                              v->centre.z + v->depth);
        collision_point_quadrant_high_bit_set(mask, v->centre.x + v->radius,
                                              v->centre.z - v->depth);
        collision_point_quadrant_high_bit_set(mask, v->centre.x - v->radius,
                                              v->centre.z - v->depth);
        break;
    }
}

void collision_shape_world_insert_depth(owner, shape, depth) Object *owner;
Shape *shape;
float depth;
{
    unsigned int mask = 0;
    Volume *v = &shape->volume;
    switch (shape->kind) {
    case 0:
    case 2:
    default:
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z + v->radius);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z + v->radius);
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z - v->radius);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z - v->radius);
        break;
    case 1:
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z + v->depth);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z + v->depth);
        collision_point_quadrant_bit_set(&mask, v->centre.x + v->radius, v->centre.z - v->depth);
        collision_point_quadrant_bit_set(&mask, v->centre.x - v->radius, v->centre.z - v->depth);
        break;
    }
    collision_world_entries_append(owner, shape, mask, depth);
}

int collision_compare_axis_z(Vec3 *a, Vec3 *b)
{
    if (a->z < b->z)
        return -1;
    if (a->z == b->z)
        return 0;
    return 1;
}

typedef struct {
    signed char kind, group, mode;
    char pad3;
    short set;
    short hits[2];
    short mask;
} BodyTemplate;
typedef struct {
    char pad0[0x3f];
    signed char mode;
} World;

extern World game_state;
extern Region *collision_region_free_list;
extern Region collision_region_pool[800];
extern int collision_region_free_count;


void collision_world_groups_qsort(void)
{
    int group;
    for (group = 0; group < 4; group++)
        qsort(collision_group_entries[group], collision_group_counts[group],
              sizeof(CollisionGroupEntry), collision_compare_axis_z);
}

void collision_entry_list_insertion_sort(CollisionGroupEntry *list, int count)
{
    CollisionGroupEntry entry;
    int i, j;
    for (i = 1; i < count; i++) {
        j = i - 1;
        entry = list[i];
        while (j >= 0 && entry.top < list[j].top) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = entry;
    }
}

void collision_world_groups_insertion_sort(void)
{
    int group;
    for (group = 0; group < 4; group++)
        collision_entry_list_insertion_sort(collision_group_entries[group],
                                            collision_group_counts[group]);
}

void collision_stage_cache_build(void)
{
    int pass, group, i, count;
    for (pass = 0; pass < 3; pass++) {
        collision_quadrant_state_reset(game_state.mode, pass);
        if (game_state.mode == 1 && pass == 0)
            stage_collision_register_dynamic_shapes(game_state.mode, pass);
        else
            stage_collision_register_grouped_shapes(game_state.mode, pass);
        collision_world_groups_qsort();
        for (group = 0; group < 4; group++) {
            count = collision_stage_cached_counts[pass][group] = collision_group_counts[group];
            for (i = 0; i < count; i++)
                collision_stage_cached_entries[pass][group][i] = collision_group_entries[group][i];
        }
    }
}

void collision_region_pool_init(void)
{
    Region *node;
    int i;
    collision_region_free_list = &collision_region_pool[0];
    for (i = 0, node = &collision_region_pool[0]; i < 800; i++) {
        if (i + 1 != 800)
            node->next = node + 1;
        node++;
    }
    collision_region_free_count = 800;
}

int collision_body_region_add_other(Body *body, void *other, Shape *shape)
{
    Region *node, *last, *fresh;
    if (collision_region_free_count <= 1)
        return -1;
    node = body->regions;
    fresh = collision_region_free_list;
    if (node) {
        last = node;
        while (node) {
            if (node->shape == shape)
                return 1;
            node = node->next;
            if (node)
                last = node;
        }
        collision_region_free_list = fresh->next;
        collision_region_free_count--;
        fresh->next = 0;
        fresh->other = other;
        fresh->shape = shape;
        last->next = fresh;
    } else {
        collision_region_free_list = fresh->next;
        collision_region_free_count--;
        fresh->next = 0;
        fresh->other = other;
        fresh->shape = shape;
        body->regions = fresh;
    }
    return 0;
}

int collision_body_region_add_stage(Body *body, Shape *shape)
{
    register Region *node;
    register int *count;
    Region *last, *fresh;
    count = &collision_region_free_count;
    if (*count <= 1)
        return -1;
    node = body->regions;
    if (fresh = collision_region_free_list, node) {
        last = node;
        while (node) {
            if (node->shape == shape)
                return 1;
            node = node->next;
            if (node)
                last = node;
        }
        collision_region_free_list = fresh->next;
        (*count)--;
        fresh->next = 0;
        fresh->other = 0;
        fresh->shape = shape;
        last->next = fresh;
    } else {
        collision_region_free_list = fresh->next;
        (*count)--;
        fresh->next = 0;
        fresh->other = 0;
        fresh->shape = shape;
        body->regions = fresh;
    }
    return 0;
}

int collision_floor_test_box(Body *body, Volume *v)
{
    float top = v->centre.y + v->height;
    if (!(top > body->position.y + 1.0f) && top > body->floor &&
        !(v->centre.x - v->radius > body->position.x) &&
        !(body->position.x > v->centre.x + v->radius) &&
        !(v->centre.z - v->depth > body->position.z) &&
        !(body->position.z > v->centre.z + v->depth)) {
        body->floor = top;
        return 1;
    }
    return 0;
}

int collision_floor_test_cylinder(Body *body, Volume *v)
{
    float top = v->centre.y + v->height;
    if (!(top > body->position.y + 1.0f) && top > body->floor) {
        if (!(0.0f > v->radius - math_signed_sqrt((v->centre.x - body->position.x) *
                                                      (v->centre.x - body->position.x) +
                                                  (v->centre.z - body->position.z) *
                                                      (v->centre.z - body->position.z)))) {
            body->floor = top;
            return 1;
        }
    }
    return 0;
}

int collision_floor_test_sphere(Body *body, Volume *v)
{
    float top = v->centre.y + v->radius;
    if (!(top > body->position.y + 1.0f) && top > body->floor) {
        if (!(0.0f > v->radius - math_signed_sqrt((v->centre.x - body->position.x) *
                                                      (v->centre.x - body->position.x) +
                                                  (v->centre.z - body->position.z) *
                                                      (v->centre.z - body->position.z)))) {
            body->floor = top;
            return 1;
        }
    }
    return 0;
}

void collision_body_floor_test_shape(Body *body, void *other, Shape *shape)
{
    switch (shape->kind) {
    case 0:
        if (collision_floor_test_sphere(body, &shape->volume)) {
            body->floor_other = other;
            body->floor_shape = shape;
        }
        break;
    case 1:
        if (collision_floor_test_box(body, &shape->volume)) {
            body->floor_other = other;
            body->floor_shape = shape;
        }
        break;
    case 2:
        if (collision_floor_test_cylinder(body, &shape->volume)) {
            body->floor_other = other;
            body->floor_shape = shape;
        }
        break;
    }
}

void collision_body_config_set(Body *body, signed char kind, signed char group, signed char mode,
                               short set, short hit0, short hit1, short mask)
{
    body->kind = kind;
    body->group = group;
    body->mode = mode;
    body->set = set;
    body->hits[0] = hit0;
    body->hits[1] = hit1;
    body->mask = mask;
    body->hit_count = 0;
    body->regions = 0;
}

void collision_body_config_copy(Body *body, BodyTemplate *t)
{
    body->kind = t->kind;
    body->group = t->group;
    body->mode = t->mode;
    body->set = t->set;
    body->hits[0] = t->hits[0];
    body->hits[1] = t->hits[1];
    body->mask = t->mask;
    body->hit_count = 0;
    body->regions = 0;
}
#undef Body
#undef BodyTemplate
#undef Clock
#undef DrawShape
#undef Region
#undef Shape
#undef Volume
#undef World
#undef cylinder
#undef object_list_heads
#undef size
/* ==== section 18: collision_upper_query.c ==== */
#define Extent s18_Extent
typedef struct {
    char pad0;
    signed char type;
    char pad2[10];
    float base, pad10, extent0, extent1;
} Extent;
float collision_upper_extent(p)
Extent *p;
{
    float result;
    switch (p->type) {
    case 0:
        result = p->base + p->extent0;
        break;
    case 1:
        result = p->base + p->extent1;
        break;
    case 2:
    default:
        result = p->base + p->extent1;
        break;
    }
    return result;
}
#undef Extent
/* ==== section 19: actor_form_scalar.c ==== */
#define FormActor s19_FormActor
typedef struct {
    char unused;
    signed char form;
    char padding[18];
    float scalar[2];
} FormActor;

float collision_shape_upper_extent_alt(FormActor *actor)
{
    float result;
    switch (actor->form) {
    case 0:
        result = actor->scalar[0];
        break;
    case 1:
        result = *(float *)((char *)actor + 24);
        break;
    case 2:
    default:
        result = actor->scalar[1];
        break;
    }
    return result;
}
#undef FormActor
/* ==== section 20: n3.c ==== */
#define Body s20_Body
#define Region s20_Region
typedef struct {
    char pad0[0x20];
} Region;
typedef struct Body Body;

int collision_body_upper_extent_get(Body *body, float *out)
{
    Region region;
    if (collision_body_region_fetch(body, &region)) {
        *out = collision_shape_upper_extent_alt((void *)&region);
        return 1;
    }
    return 0;
}

float collision_body_upper_extent_or_zero(Body *body)
{
    Region region;
    float result = 0.0f;
    if (collision_body_region_fetch(body, &region))
        result = collision_shape_upper_extent_alt((void *)&region);
    return result;
}
#undef Body
#undef Region
/* ==== section 21: collision_lower_query.c ==== */
#define Extent s21_Extent
typedef struct {
    char pad0;
    signed char type;
    char pad2[10];
    float base, pad10, extent0, extent1;
} Extent;
float collision_lower_extent(Extent *p)
{
    float result;
    switch (p->type) {
    case 0:
        result = p->base - p->extent0;
        break;
    case 1:
        result = p->base - p->extent1;
        break;
    case 2:
    default:
        result = p->base - p->extent1;
        break;
    }
    return result;
}
#undef Extent
/* ==== section 22: n4.c ==== */
#define Body s22_Body
#define Region s22_Region
typedef struct {
    char pad0[0x20];
} Region;
typedef struct Body Body;

int collision_body_lower_extent_get(Body *body, float *out)
{
    Region region;
    if (collision_body_region_fetch(body, &region)) {
        *out = collision_lower_extent((void *)&region);
        return 1;
    }
    return 0;
}
#undef Body
#undef Region
/* ==== section 23: collision_horizontal_query.c ==== */
#define Box s23_Box
#define Cylinder s23_Cylinder
#define Shape s23_Shape
#define ShapeHeader s23_ShapeHeader
#define Sphere s23_Sphere
typedef CollisionShapeHeader ShapeHeader;
typedef CollisionSphere Sphere;
typedef CollisionBox Box;
typedef CollisionCylinder Cylinder;
typedef CollisionShape Shape;
float collision_horizontal_extent(Shape *p)
{
    float result;
    switch (p->header.type) {
    case 0:
        result = p->sphere.radius;
        break;
    case 1:
        result = p->box.half.x;
        break;
    case 2:
    default:
        result = p->cylinder.radius;
        break;
    }
    return result;
}
#undef Box
#undef Cylinder
#undef Shape
#undef ShapeHeader
#undef Sphere
/* ==== section 24: n5.c ==== */
#define Body s24_Body
#define Region s24_Region
typedef struct {
    char pad0[0x20];
} Region;
typedef struct Body Body;

int collision_body_horizontal_extent_get(Body *body, float *out)
{
    Region region;
    if (collision_body_region_fetch(body, &region)) {
        *out = collision_horizontal_extent((void *)&region);
        return 1;
    }
    return 0;
}
#undef Body
#undef Region
/* ==== section 25: collision_region_list_queries.c ==== */
#define CollisionRegion s25_CollisionRegion
#define RegionNode s25_RegionNode
#define RegionOwner s25_RegionOwner

typedef struct {
    unsigned char padding[4];
    signed char kind;
} CollisionRegion;

typedef struct RegionNode {
    struct RegionNode *next;
    void *reserved;
    CollisionRegion *region;
} RegionNode;

typedef struct {
    unsigned char padding[0x404];
    RegionNode *regions;
} RegionOwner;

CollisionRegion *collision_region_find_by_kind(const RegionOwner *owner, int kind)
{
    RegionNode *node = owner->regions;
    CollisionRegion *region;

    while (node != 0) {
        region = node->region;
        if (region->kind == kind)
            return region;
        node = node->next;
    }
    return 0;
}

int collision_region_list_has_entries(const RegionOwner *owner)
{
    if (owner->regions != 0)
        return 1;
    return 0;
}
#undef CollisionRegion
#undef RegionNode
#undef RegionOwner
/* ==== section 26: collision_shape_push_axes.c ==== */
#define Body s26_Body
#define Bounds s26_Bounds
#define BoxShape s26_BoxShape
#define BoxVolume s26_BoxVolume
#define CollisionRegion s26_CollisionRegion
#define CylinderShape s26_CylinderShape
#define CylinderVolume s26_CylinderVolume
#define ObjectHeading s26_ObjectHeading
#define SphereShape s26_SphereShape
#define SphereVolume s26_SphereVolume
#define Vector s26_Vector
typedef struct {
    Vec3 centre;
    Vec3 half;
} BoxVolume;
typedef struct {
    Vec3 centre;
    float radius;
} SphereVolume;
typedef struct {
    Vec3 centre;
    float radius;
    float height;
} CylinderVolume;
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    BoxVolume volume;
} BoxShape;
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    SphereVolume volume;
} SphereShape;
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    CylinderVolume volume;
} CylinderShape;
typedef Vec3 Vector;
typedef struct {
    Vector center;
    float x, y, z;
} Bounds;
typedef struct {
    signed char flags;
    char pad1[3];
    int words[7];
} CollisionRegion;
typedef struct {
    char pad0[0x4c];
    float x, y, z;
} ObjectHeading;
typedef struct {
    char pad0[0x124];
    signed char solid;
    char pad125[0x178 - 0x125];
    Vec3 velocity;
    CollisionRegion region;
} Body;

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int collision_angle_within_tolerance(int facing, int angle, int tolerance);
int collision_sphere_pair_push_axis(SphereShape *, SphereShape *, Vec3 *);
int collision_sphere_box_push_axis(SphereShape *, BoxShape *, Vec3 *);
int collision_sphere_cylinder_push_axis(void *, void *, Vector *);
int collision_box_sphere_correction(void *, void *, Vector *);
int collision_box_pair_push_axis(BoxShape *, BoxShape *, Vec3 *);
int collision_box_cylinder_push_axis(BoxShape *, CylinderShape *, Vec3 *);
int collision_cylinder_sphere_push_axis(CylinderShape *, SphereShape *, Vec3 *);
int collision_cylinder_box_push_axis(CylinderShape *, BoxShape *, Vec3 *);
int collision_cylinder_pair_push_axis(CylinderShape *, CylinderShape *, Vec3 *);

int collision_body_moving_horizontally(Body *p)
{
    if (p->velocity.x != 0.0f || p->velocity.z != 0.0f)
        return 1;
    return 0;
}

void collision_velocity_heading_probe(Body *p, int facing, int tolerance)
{
    float x = p->velocity.x;
    float z = p->velocity.z;
    int angle;
    if (z == 0.0f)
        z = 0.00001f;
    angle = math_atan2_angle16(x, z);
    collision_angle_within_tolerance(facing, angle, tolerance);
}

void collision_object_heading_probe(ObjectHeading *p)
{
    float x = p->x;
    float z = p->z;
    if (z == 0.0f)
        z = 0.00001f;
    math_atan2_angle16(x, z);
}

int collision_body_rising(Body *p)
{
    return p->velocity.y > 0.0f ? 1 : 0;
}

int collision_body_region_fetch(p, out)
Body *p;
CollisionRegion *out;
{
    if (p->solid && (p->region.flags & 4)) {
        *out = p->region;
        return 1;
    }
    return 0;
}

int collision_sphere_pair_push_axis(SphereShape *sa, SphereShape *sb, Vec3 *out)
{
    SphereVolume *a = &sa->volume;
    SphereVolume *b = &sb->volume;
    out->x = a->centre.x - b->centre.x;
    out->z = a->centre.z - b->centre.z;
    return 1;
}

int collision_sphere_box_push_axis(SphereShape *sa, BoxShape *sb, Vec3 *out)
{
    Vec3 overlap;
    SphereVolume *a = &sa->volume;
    BoxVolume *b = &sb->volume;
    overlap.x = (a->radius + b->half.x) - (((a->centre.x - b->centre.x) < 0.0f)
                                               ? ((-a->centre.x) + b->centre.x)
                                               : (a->centre.x - b->centre.x));
    overlap.z = (a->radius + b->half.z) - (((a->centre.z - b->centre.z) < 0.0f)
                                               ? ((-a->centre.z) + b->centre.z)
                                               : (a->centre.z - b->centre.z));
    overlap.y = (a->radius + b->half.y) - (((a->centre.y - b->centre.y) < 0.0f)
                                               ? ((-a->centre.y) + b->centre.y)
                                               : (a->centre.y - b->centre.y));
    if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
        out->x = a->centre.x - b->centre.x;
    } else if (overlap.x > overlap.z && overlap.y > overlap.z) {
        out->z = a->centre.z - b->centre.z;
    } else {
        out->y = a->centre.y - b->centre.y;
    }
    return 1;
}

int collision_sphere_cylinder_push_axis(void *first, void *second, Vector *out)
{
    SphereVolume *a = (SphereVolume *)((char *)first + 8);
    CylinderVolume *b = (CylinderVolume *)((char *)second + 8);
    float radial = a->radius + b->radius -
                   math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                                    (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    float vertical =
        interval_overlap_signed_depth(a->centre.y + a->radius, a->centre.y - a->radius,
                                      b->centre.y + b->height, b->centre.y - b->height);
    if (vertical > radial) {
        out->y = a->centre.y - b->centre.y;
    } else {
        out->x = a->centre.x - b->centre.x;
        out->z = a->centre.z - b->centre.z;
    }
    return 1;
}

int collision_box_sphere_correction(void *first, void *second, Vector *out)
{
    Bounds *a = (Bounds *)(((char *)first) + 8);
    Bounds *b = (Bounds *)(((char *)second) + 8);
    Vector overlap;
    overlap.x =
        (a->x + b->x) - (((a->center.x - b->center.x) < 0.0f) ? ((-a->center.x) + b->center.x)
                                                              : (a->center.x - b->center.x));
    overlap.z =
        (a->z + b->x) - (((a->center.z - b->center.z) < 0.0f) ? ((-a->center.z) + b->center.z)
                                                              : (a->center.z - b->center.z));
    overlap.y =
        (a->y + b->x) - (((a->center.y - b->center.y) < 0.0f) ? ((-a->center.y) + b->center.y)
                                                              : (a->center.y - b->center.y));
    if (!((overlap.y > overlap.x) || (overlap.y > overlap.z)))
        out->y = a->center.y - b->center.y;
    else {
        out->x = a->center.x - b->center.x;
        out->z = a->center.z - b->center.z;
    }
    return 1;
}

int collision_box_pair_push_axis(BoxShape *sa, BoxShape *sb, Vec3 *out)
{
    Vec3 overlap;
    BoxVolume *a;
    BoxVolume *b;
    a = &sa->volume;
    b = &sb->volume;
    overlap.x = a->half.x + b->half.x - ABS(a->centre.x - b->centre.x);
    overlap.y = a->half.y + b->half.y - ABS(a->centre.y - b->centre.y);
    overlap.z = a->half.z + b->half.z - ABS(a->centre.z - b->centre.z);
    if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
        out->x = a->centre.x - b->centre.x;
    } else if (overlap.x > overlap.z && overlap.y > overlap.z) {
        out->z = a->centre.z - b->centre.z;
    } else {
        out->y = a->centre.y - b->centre.y;
    }
    return 1;
}

/* Separation direction of a box from a cylinder along the axis of least overlap. */
int collision_box_cylinder_push_axis(BoxShape *sa, CylinderShape *sb, Vec3 *out)
{
    Vec3 overlap;
    BoxVolume *a;
    CylinderVolume *b;
    a = &sa->volume;
    b = &sb->volume;
    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = interval_overlap_signed_depth(a->centre.y + a->half.y, a->centre.y - a->half.y,
                                              b->centre.y + b->height, b->centre.y - b->height);
    if (!(overlap.y > overlap.x) && !(overlap.y > overlap.z)) {
        out->y = a->centre.y - b->centre.y;
    } else {
        out->x = a->centre.x - b->centre.x;
        out->z = a->centre.z - b->centre.z;
    }
    return 1;
}

/* Separation direction of a cylinder from a sphere: sideways when the vertical overlap is larger. */
int collision_cylinder_sphere_push_axis(CylinderShape *sa, SphereShape *sb, Vec3 *out)
{
    CylinderVolume *a;
    SphereVolume *b;
    float depth, height;
    a = &sa->volume;
    b = &sb->volume;
    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = interval_overlap_signed_depth(b->centre.y + b->radius, b->centre.y - b->radius,
                                           a->centre.y + a->height, a->centre.y - a->height);
    if (height > depth) {
        out->x = a->centre.x - b->centre.x;
        out->z = a->centre.z - b->centre.z;
    } else {
        out->y = a->centre.y - b->centre.y;
    }
    return 1;
}

/* Separation direction of a cylinder from a box along the selected overlap axis. */
int collision_cylinder_box_push_axis(CylinderShape *sa, BoxShape *sb, Vec3 *out)
{
    Vec3 overlap;
    CylinderVolume *a;
    BoxVolume *b;
    a = &sa->volume;
    b = &sb->volume;
    overlap.x = b->half.x + a->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = b->half.z + a->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = interval_overlap_signed_depth(b->centre.y + b->half.y, b->centre.y - b->half.y,
                                              a->centre.y + a->height, a->centre.y - a->height);
    if (!(overlap.x > overlap.y) && !(overlap.x > overlap.z)) {
        out->x = a->centre.x - b->centre.x;
    } else if (overlap.x > overlap.z && overlap.y > overlap.z) {
        out->z = a->centre.z - b->centre.z;
    } else {
        out->y = a->centre.y - b->centre.y;
    }
    return 1;
}

/* Separation direction between two cylinders: sideways when the vertical overlap is larger. */
int collision_cylinder_pair_push_axis(CylinderShape *sa, CylinderShape *sb, Vec3 *out)
{
    CylinderVolume *a, *b;
    float depth, height;
    a = &sa->volume;
    b = &sb->volume;
    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = interval_overlap_signed_depth(a->centre.y + a->height, a->centre.y - a->height,
                                           b->centre.y + b->height, b->centre.y - b->height);
    if (height > depth) {
        out->x = a->centre.x - b->centre.x;
        out->z = a->centre.z - b->centre.z;
    } else {
        out->y = a->centre.y - b->centre.y;
    }
    return 1;
}

int collision_angle_within_tolerance(int facing, int angle, int tolerance)
{
    if ((unsigned short)(angle - facing + tolerance + 0x8000) < tolerance * 2)
        return 1;
    return 0;
}

int collision_shape_push_heading_check(facing, tolerance, a, b, angle)
int facing;
int tolerance;
SphereShape *a;
SphereShape *b;
int *angle;
{
    Vec3 delta;
    int result, heading;
    delta.x = delta.y = delta.z = 0.0f;
    switch (a->kind) {
    case 0:
        switch (b->kind) {
        case 0:
            collision_sphere_pair_push_axis(a, b, &delta);
            break;
        case 1:
            collision_sphere_box_push_axis(a, (BoxShape *)b, &delta);
            break;
        case 2:
            collision_sphere_cylinder_push_axis(a, b, &delta);
            break;
        }
        break;
    case 1:
        switch (b->kind) {
        case 0:
            collision_box_sphere_correction(a, b, &delta);
            break;
        case 1:
            collision_box_pair_push_axis((BoxShape *)a, (BoxShape *)b, &delta);
            break;
        case 2:
            collision_box_cylinder_push_axis((BoxShape *)a, (CylinderShape *)b, &delta);
            break;
        }
        break;
    case 2:
        switch (b->kind) {
        case 0:
            collision_cylinder_sphere_push_axis((CylinderShape *)a, b, &delta);
            break;
        case 1:
            collision_cylinder_box_push_axis((CylinderShape *)a, (BoxShape *)b, &delta);
            break;
        case 2:
            collision_cylinder_pair_push_axis((CylinderShape *)a, (CylinderShape *)b, &delta);
            break;
        }
        break;
    }
    if (delta.y) {
        *angle = result = 0;
    } else {
        if (delta.z == 0.0f)
            delta.z = 0.00001f;
        *angle = heading = math_atan2_angle16(delta.x, delta.z);
        result = collision_angle_within_tolerance(facing, heading, tolerance);
    }
    return result;
}

void collision_shape_push_axis_dispatch(a, b, out) SphereShape *a;
SphereShape *b;
Vec3 *out;
{
    switch (a->kind) {
    case 0:
        switch (b->kind) {
        case 0:
            collision_sphere_pair_push_axis(a, b, out);
            break;
        case 1:
            collision_sphere_box_push_axis(a, (BoxShape *)b, out);
            break;
        case 2:
            collision_sphere_cylinder_push_axis(a, b, out);
            break;
        }
        break;
    case 1:
        switch (b->kind) {
        case 0:
            collision_box_sphere_correction(a, b, out);
            break;
        case 1:
            collision_box_pair_push_axis((BoxShape *)a, (BoxShape *)b, out);
            break;
        case 2:
            collision_box_cylinder_push_axis((BoxShape *)a, (CylinderShape *)b, out);
            break;
        }
        break;
    case 2:
        switch (b->kind) {
        case 0:
            collision_cylinder_sphere_push_axis((CylinderShape *)a, b, out);
            break;
        case 1:
            collision_cylinder_box_push_axis((CylinderShape *)a, (BoxShape *)b, out);
            break;
        case 2:
            collision_cylinder_pair_push_axis((CylinderShape *)a, (CylinderShape *)b, out);
            break;
        }
        break;
    }
}
#undef ABS
#undef Body
#undef Bounds
#undef BoxShape
#undef BoxVolume
#undef CollisionRegion
#undef CylinderShape
#undef CylinderVolume
#undef ObjectHeading
#undef SphereShape
#undef SphereVolume
#undef Vector
/* ==== section 27: tail.c ==== */
#define PlayerInfo s27_PlayerInfo
#define SlotInfo s27_SlotInfo
typedef ItemInfo SlotInfo;
typedef struct {
    int heading;
    char pad4[756];
} PlayerInfo;

extern SlotInfo item_definitions[];
extern PlayerInfo player_camera_headings[];
extern Vec3 collision_regions_push_y_zero, collision_stick_wall_probe_zero_a,
    collision_stick_wall_probe_zero_b, collision_heading_wall_probe_zero_a,
    collision_heading_wall_probe_zero_b;
extern char collision_debug_region_format[];

extern void debug_text_printf(char *format, ...);

int collision_regions_max_top_y(Object *object, float *top)
{
    Shape region;
    Region *node = object->regions;
    int found = 0;
    float y;

    if (!collision_body_region_fetch(object, &region))
        return 0;
    for (; node; node = node->next) {
        y = collision_upper_extent(node->shape);
        if (y > *top) {
            found = 1;
            *top = y;
        }
    }
    return found;
}

int collision_regions_match_state_mask(Object *object, short mask)
{
    Region *node;

    for (node = object->regions; node; node = node->next) {
        if (node->other) {
            if (node->other->state & mask)
                return 1;
        } else if (mask & 0x10) {
            return 1;
        }
    }
    return 0;
}

int collision_regions_max_top_y_masked(Object *object, float *top, short mask)
{
    Region *node = object->regions;
    Shape *shape;
    int found = 0;
    int hit;
    float y;

    for (; node; node = node->next) {
        shape = node->shape;
        hit = 0;
        if (mask & 0x10) {
            if ((node->other && (node->other->state & mask)) || node->other == 0)
                hit = 1;
        } else if (node->other && (node->other->state & mask)) {
            hit = 1;
        }
        if (hit) {
            y = collision_upper_extent(shape);
            if (y > *top) {
                found = 1;
                *top = y;
            }
        }
    }
    return found;
}

int collision_regions_facing_max_top_y(Object *object, float *top, short mask, int facing,
                                       int tolerance)
{
    int angle;
    Shape region;
    Region *node = object->regions;
    Shape *shape;
    int found = 0;
    int hit;
    float y;

    if (!collision_body_region_fetch(object, &region))
        return 0;
    for (; node; node = node->next) {
        shape = node->shape;
        hit = 0;
        if (mask & 0x10) {
            if ((node->other && (node->other->state & mask)) || node->other == 0)
                hit = 1;
        } else if (node->other && (node->other->state & mask)) {
            hit = 1;
        }
        if (hit) {
            if (collision_shape_push_heading_check(facing, tolerance, &region, shape, &angle)) {
                y = collision_upper_extent(shape);
                if (y > *top) {
                    found = 1;
                    *top = y;
                }
            }
        }
    }
    return found;
}

int collision_regions_contains_object(Object *object, Object *other)
{
    Region *node;

    for (node = object->regions; node; node = node->next) {
        if (other == node->other)
            return -1;
    }
    return 0;
}

Object *collision_regions_find_active9_part1(Object *object)
{
    Region *node = object->regions;

    for (; node; node = node->next) {
        if (node->other) {
            if (node->other->active == 9 && node->other->part == 1) {
                if (item_definitions[node->other->slot].kind == 3)
                    return node->other;
            }
        }
    }
    return 0;
}

void collision_regions_push_movable_others(Object *object, Vec3 *move)
{
    Region *node = object->regions;
    Object *other;

    for (; node; node = node->next) {
        other = node->other;
        if (other && other->fixed == 0)
            vector3_add_in_place(&other->position, move);
    }
}

int collision_regions_query_kind_push_y(Object *object, signed char kind, int mode)
{
    Shape region;
    Vec3 push;
    Region *node;
    Shape *shape;

    push = collision_regions_push_y_zero;
    node = object->regions;

    if (!collision_body_region_fetch(object, &region))
        return 0;
    for (; node; node = node->next) {
        if (node->other) {
            if (kind != node->other->active)
                continue;
            if (mode == 99) {
                if (kind == 0)
                    return node->other->variant + 1;
                return 1;
            }
            shape = node->shape;
            collision_shape_push_axis_dispatch(&region, shape, &push);
            switch (mode) {
            case 0:
                if (push.y > 0.0f)
                    return 1;
                break;
            case 1:
                if (push.y < 0.0f)
                    return 1;
                break;
            case 2:
                if (push.y == 0.0f)
                    return 1;
                break;
            }
        }
    }
    return 0;
}

int collision_regions_player_bitmask(Object *object)
{
    Shape region;
    Region *node = object->regions;
    int bits = 0;

    if (!collision_body_region_fetch(object, &region))
        return 0;
    for (; node; node = node->next) {
        if (node->other) {
            if (node->other->active == 0)
                bits |= 1 << node->other->variant;
        }
    }
    return bits;
}

int collision_regions_stick_wall_probe(Object *object, float margin, int tolerance, int *angle)
{
    Shape region;
    Vec3 a, b;
    Region *node;
    Shape *shape;
    int heading;
    float y;

    a = collision_stick_wall_probe_zero_a;
    b = collision_stick_wall_probe_zero_b;
    node = object->regions;

    if (!collision_body_region_fetch(object, &region))
        return 0;
    if (!actor_stick_held(object))
        return 0;
    heading = player_camera_headings[object->variant].heading + actor_stick_heading(object);
    for (; node; node = node->next) {
        shape = node->shape;
        if (node->other == 0 || (node->other->active != 0 && node->other->state != 0x800)) {
            y = collision_upper_extent(shape);
            if (y - object->position.y > margin) {
                if (collision_shape_push_heading_check(heading, tolerance, &region, shape, angle))
                    return 1;
            }
        }
    }
    return 0;
}

int collision_regions_heading_wall_probe(Object *object, int heading, int tolerance, int *angle,
                                         float margin)
{
    Shape region;
    Vec3 a, b;
    Region *node;
    Shape *shape;
    float y;

    a = collision_heading_wall_probe_zero_a;
    b = collision_heading_wall_probe_zero_b;
    node = object->regions;

    if (!collision_body_region_fetch(object, &region))
        return 0;
    for (; node; node = node->next) {
        shape = node->shape;
        if (node->other == 0 || (node->other->active != 0 && node->other->state != 0x800)) {
            y = collision_upper_extent(shape);
            if (y - object->position.y > margin) {
                if (collision_shape_push_heading_check(heading, tolerance, &region, shape, angle))
                    return 1;
            }
        }
    }
    return 0;
}

void collision_debug_print_regions(Object *object)
{
    Region *node = object->regions;
    Object *other;

    debug_text_set_cursor(0, 15);
    for (; node; node = node->next) {
        other = node->other;
        debug_text_printf(collision_debug_region_format, other->active, other->part, other->work);
    }
}
#undef PlayerInfo
#undef SlotInfo
