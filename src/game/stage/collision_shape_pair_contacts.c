/* @unit 0c066108-0c066c94 @fill 00 */
#include "ps2_stage_collision.h"
#include "ps2_math.h"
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
typedef struct {
    char active;
    signed char kind;
    signed char part;
    char pad3;
    signed char group;
    char pad5[3];
    union {
        SphereVolume sphere;
        BoxVolume box;
        CylinderVolume cylinder;
    } volume;
} Shape;
typedef struct {
    Shape shapes[10];
} ShapeSet;
typedef struct Body Body;
struct Body {
    char pad0[12];
    Body *next;
    char pad16[20];
    short tag;
    char pad38[0x128 - 38];
    short kind_mask, target_mask, accept_mask;
    char pad12e[3];
    signed char hits_dealt, hits_taken;
    char pad133[3];
    signed char hit_count;
    char pad137;
    short hit_tags[20];
    char pad160[0x184 - 0x160];
    ShapeSet sets[2];
    char pad404[0x414 - 0x404];
    struct ImpactCommand_ *command;
};
typedef struct {
    char active;
    signed char kind;
    char pad2[6];
    Vec3 centre;
} ShapeHeader;
typedef struct {
    ShapeHeader header;
    float radius;
} Sphere;
typedef struct {
    ShapeHeader header;
    Vec3 half;
} Box;
typedef struct {
    ShapeHeader header;
    float radius, height;
} Cylinder;
typedef union {
    ShapeHeader header;
    Sphere sphere;
    Box box;
    Cylinder cylinder;
} F1_Shape;
extern int vector3_add_in_place();
extern int actor_attack_hit_feedback();
extern int actor_hit_dispatch_or_damage();
extern float interval_overlap_signed_depth();
extern float math_signed_sqrt();
extern float vector3_length();
extern int vector3_normalize_in_place();
extern float vector3_point_distance();
int collision_box_cylinder_overlap();
int collision_cylinder_sphere_overlap();
int collision_cylinder_pair_overlap();
int collision_cylinder_box_overlap();
int collision_box_volume_overlap();
int collision_cylinder_pair_touching();
int collision_box_cylinder_touching();
int collision_sphere_pair_touching();
int collision_box_sphere_touching();
int collision_sphere_cylinder_touching();
int collision_shape_pair_touching();
int collision_scan_shape_pairs();
void collision_process_body_pair();
int collision_body_masks_match();
void collision_record_shape_contact();
int collision_can_record_hit();
void collision_scan_body_lists();
void collision_shape_surface_point();
void collision_oriented_contact_point();
void collision_scan_attack_groups();
void collision_scan_attack_entry();
extern Vec3 collision_surface_point_zero_offset;
#undef ABS
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
int collision_box_cylinder_overlap(sa, sb)
BoxShape *sa;
CylinderShape *sb;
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
    if (!(overlap.x < 0.0f || overlap.z < 0.0f || overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}
int collision_cylinder_sphere_overlap(sa, sb)
CylinderShape *sa;
SphereShape *sb;
{
    CylinderVolume *a;
    SphereVolume *b;
    float depth, height;
    b = &sb->volume;
    a = &sa->volume;
    depth = b->radius + a->radius -
            math_signed_sqrt((b->centre.x - a->centre.x) * (b->centre.x - a->centre.x) +
                             (b->centre.z - a->centre.z) * (b->centre.z - a->centre.z));
    height = interval_overlap_signed_depth(b->centre.y + b->radius, b->centre.y - b->radius,
                                           a->centre.y + a->height, a->centre.y - a->height);
    if (!(depth < 0.0f || height < 0.0f)) {
        return 1;
    }
    return 0;
}
int collision_cylinder_pair_overlap(sa, sb)
CylinderShape *sa;
CylinderShape *sb;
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
    if (!(depth < 0.0f || height < 0.0f)) {
        return 1;
    }
    return 0;
}
int collision_cylinder_box_overlap(sa, sb)
CylinderShape *sa;
BoxShape *sb;
{
    Vec3 overlap;
    CylinderVolume *a;
    BoxVolume *b;
    b = &sb->volume;
    a = &sa->volume;
    overlap.x = b->half.x + a->radius - ABS(b->centre.x - a->centre.x);
    overlap.z = b->half.z + a->radius - ABS(b->centre.z - a->centre.z);
    overlap.y = interval_overlap_signed_depth(b->centre.y + b->half.y, b->centre.y - b->half.y,
                                              a->centre.y + a->height, a->centre.y - a->height);
    if (!(overlap.x < 0.0f || overlap.z < 0.0f || overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}
int collision_box_volume_overlap(a, b)
BoxVolume *a;
BoxVolume *b;
{
    Vec3 overlap;
    overlap.x = a->half.x + b->half.x - ABS(a->centre.x - b->centre.x);
    overlap.y = a->half.y + b->half.y - ABS(a->centre.y - b->centre.y);
    overlap.z = a->half.z + b->half.z - ABS(a->centre.z - b->centre.z);
    return !(overlap.x < 0.0f || overlap.z < 0.0f || overlap.y < 0.0f);
}
int collision_cylinder_pair_touching(a, b)
CylinderVolume *a;
CylinderVolume *b;
{
    float depth, height;
    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = interval_overlap_signed_depth(a->centre.y + a->height, a->centre.y - a->height,
                                           b->centre.y + b->height, b->centre.y - b->height);
    if (!(0.0f > depth) && !(0.0f > height)) {
        return 1;
    }
    return 0;
}
int collision_box_cylinder_touching(a, b)
BoxVolume *a;
CylinderVolume *b;
{
    Vec3 overlap;
    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = interval_overlap_signed_depth(a->centre.y + a->half.y, a->centre.y - a->half.y,
                                              b->centre.y + b->height, b->centre.y - b->height);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}
int collision_sphere_pair_touching(a, b)
SphereVolume *a;
SphereVolume *b;
{
    float depth;
    (void)&a;
    (void)&b;
    depth = a->radius + b->radius - vector3_point_distance(a, b);
    if (!(0.0f > depth)) {
        return 1;
    }
    return 0;
}
int collision_box_sphere_touching(a, b)
BoxVolume *a;
SphereVolume *b;
{
    Vec3 overlap;
    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = a->half.y + b->radius - ABS(a->centre.y - b->centre.y);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}
int collision_sphere_cylinder_touching(a, b)
SphereVolume *a;
CylinderVolume *b;
{
    float depth, height;
    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = interval_overlap_signed_depth(a->centre.y + a->radius, a->centre.y - a->radius,
                                           b->centre.y + b->height, b->centre.y - b->height);
    if (!(0.0f > depth) && !(0.0f > height)) {
        return 1;
    }
    return 0;
}
int collision_shape_pair_touching(a, b)
Shape *a;
Shape *b;
{
    switch (a->kind) {
    case 0:
        switch (b->kind) {
        case 0:
            if (collision_sphere_pair_touching(&a->volume.sphere, &b->volume.sphere))
                return 1;
            break;
        case 1:
            if (collision_box_sphere_touching(&b->volume.box, &a->volume.sphere))
                return 1;
            break;
        case 2:
            if (collision_sphere_cylinder_touching(&a->volume.sphere, &b->volume.cylinder))
                return 1;
            break;
        }
        break;
    case 1:
        switch (b->kind) {
        case 0:
            if (collision_box_sphere_touching(&a->volume.box, &b->volume.sphere))
                return 1;
            break;
        case 1:
            if (collision_box_volume_overlap(&a->volume.box, &b->volume.box))
                return 1;
            break;
        case 2:
            if (collision_box_cylinder_touching(&a->volume.box, &b->volume.cylinder))
                return 1;
            break;
        }
        break;
    case 2:
        switch (b->kind) {
        case 0:
            if (collision_sphere_cylinder_touching(&b->volume.sphere, &a->volume.cylinder))
                return 1;
            break;
        case 1:
            if (collision_box_cylinder_touching(&b->volume.box, &a->volume.cylinder))
                return 1;
            break;
        case 2:
            if (collision_cylinder_pair_touching(&b->volume.cylinder, &a->volume.cylinder))
                return 1;
            break;
        }
        break;
    }
    return 0;
}
int collision_scan_shape_pairs(a, b)
Body *a;
Body *b;
{
    Vec3 point;
    register Shape *sa, *sb;
    Shape *s;
    int i, j;

    sa = a->sets[1].shapes;
    sb = b->sets[1].shapes;
    for (i = 0; i < sa[0].pad3; i++) {
        s = &sa[i];
        if (s->active & 1) {
            for (j = 0; j < sb[0].pad3; j++) {
                register Shape *target = &sb[j];
                if (target->active & 2) {
                    if (collision_shape_pair_touching(s, target)) {
                        collision_record_shape_contact(a, b, &point);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
void collision_process_body_pair(a, b) Body *a;
Body *b;
{
    if ((a->kind_mask & b->accept_mask) && (a->target_mask & b->kind_mask) &&
        collision_can_record_hit(a, b))
        collision_scan_shape_pairs(a, b);
    if ((b->kind_mask & a->accept_mask) && (b->target_mask & a->kind_mask) &&
        collision_can_record_hit(b, a))
        collision_scan_shape_pairs(b, a);
}
int collision_body_masks_match(a, b)
Body *a;
Body *b;
{
    return a != b && (a->kind_mask & b->accept_mask) && (a->target_mask & b->kind_mask);
}
int collision_unreferenced_true_first(void)
{
    return 1;
}
int collision_unreferenced_true_second(void)
{
    return 1;
}
void collision_record_shape_contact(a, b, point) Body *a;
Body *b;
Vec3 *point;
{
    a->hits_dealt++;
    b->hits_taken++;
    actor_hit_dispatch_or_damage(a, b);
    actor_attack_hit_feedback(a, b, point);
    if (a->hit_count < 20)
        a->hit_tags[a->hit_count++] = b->tag;
}
int collision_can_record_hit(a, b)
Body *a;
Body *b;
{
    int i;
    if (a->hit_count >= 19)
        return 0;
    for (i = 0; i < a->hit_count; i++)
        if (a->hit_tags[i] == b->tag)
            return 0;
    return 1;
}
void collision_scan_body_lists(a, b) Body *a;
Body *b;
{
    Body *q, *head = b;
    for (; a; a = a->next)
        for (q = head; q; q = q->next)
            if (a != q)
                collision_process_body_pair(a, q);
}
#undef ABS
#undef B
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#undef UB
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#undef S
#define S(p, o) (*(short *)((char *)(p) + (o)))
#undef US
#define US(p, o) (*(unsigned short *)((char *)(p) + (o)))
#undef I
#define I(p, o) (*(int *)((char *)(p) + (o)))
#undef F
#define F(p, o) (*(float *)((char *)(p) + (o)))
#undef P
#define P(p, o) (*(char **)((char *)(p) + (o)))
void collision_shape_surface_point(out, shape, other) Vec3 *out;
F1_Shape *shape;
F1_Shape *other;
{
    Vec3 offset, delta;
    Vec3 *to, *from;
    offset = collision_surface_point_zero_offset;
    *out = shape->header.centre;
    from = &shape->header.centre;
    to = &other->header.centre;
    delta.x = to->x - from->x;
    delta.z = to->z - from->z;
    delta.y = to->y - from->y;
    switch (shape->header.kind) {
    case 0:
        if (vector3_length(&delta) != 0.0f) {
            vector3_normalize_in_place(&delta);
            offset.x = delta.x * shape->sphere.radius;
            offset.z = delta.z * shape->sphere.radius;
            offset.y = delta.y * shape->sphere.radius;
        }
        break;
    case 1:
        if (vector3_length(&delta) != 0.0f) {
            vector3_normalize_in_place(&delta);
            offset.x = delta.x * shape->box.half.x;
            offset.z = delta.z * shape->box.half.z;
            offset.y = delta.y * shape->box.half.y;
        }
        break;
    case 2:
        if (vector3_length(&delta) != 0.0f) {
            vector3_normalize_in_place(&delta);
            offset.x = delta.x * shape->cylinder.radius;
            offset.z = delta.z * shape->cylinder.radius;
            offset.y = delta.y * shape->cylinder.height;
        }
        break;
    default:
        return;
    }
    vector3_add_in_place(out, &offset);
}
#undef B
#undef UB
#undef S
#undef US
#undef I
#undef F
#undef P
typedef struct ImpactCommand_ {
    char pad0[13];
    unsigned char flags;
} ImpactCommand;
extern CollisionGroupEntry collision_primary_groups[4][200];
extern CollisionGroupEntry collision_secondary_groups[4][200];
extern int collision_primary_group_counts[4];
extern int collision_secondary_group_counts[4];

void collision_oriented_contact_point(Body *a, Body *b, Vec3 *out, F1_Shape *mine, F1_Shape *theirs)
{
    ImpactCommand *cmd;
    if ((cmd = a->command) != 0 && (cmd->flags & 0x80))
        collision_shape_surface_point(out, theirs, mine);
    else
        collision_shape_surface_point(out, mine, theirs);
}

void collision_scan_attack_groups(void)
{
    int group, a, b;
    Body *attacker, *target;
    F1_Shape *attack, *hurt;
    Vec3 contact;
    for (group = 0; group < 4; group++) {
        for (a = 0; a < collision_primary_group_counts[group]; a++) {
            attacker = collision_primary_groups[group][a].object;
            attack = collision_primary_groups[group][a].shape;
            for (b = 0; b < collision_secondary_group_counts[group]; b++) {
                target = collision_secondary_groups[group][b].object;
                hurt = collision_secondary_groups[group][b].shape;
                if (attacker != target && (attacker->kind_mask & target->accept_mask) &&
                    (attacker->target_mask & target->kind_mask) &&
                    collision_can_record_hit(attacker, target) &&
                    collision_shape_pair_touching(attack, hurt)) {
                    collision_oriented_contact_point(attacker, target, &contact, attack, hurt);
                    collision_record_shape_contact(attacker, target, &contact);
                }
            }
        }
    }
}

void collision_scan_attack_entry(void)
{
    collision_scan_attack_groups();
}
