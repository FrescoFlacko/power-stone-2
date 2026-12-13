/* @unit 0c065cb0-0c065e80 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct {
    signed char flags;
    signed char type;
    signed char part;
    signed char count;
    char pad4[4];
    Vector center;
} ShapeHeader;
typedef struct {
    Vector center;
    float radius;
} Ball;
typedef struct {
    char tag[8];
    Ball ball;
} Sphere;
typedef struct {
    ShapeHeader header;
    Vector half;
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
} Shape;
typedef struct Obj Obj;
struct Obj {
    signed char active, id;
    char pad2[10];
    Obj *next;
    char pad16[48];
    Vector scale;
    char pad76[292 - 76];
    signed char kind, group;
    char pad294[4];
    short hits[2];
    char pad302[388 - 302];
    Shape shapes[2][10];
};
extern Shape *collision_shape_group_get(int, int, int);
extern void collision_point_transform_by_part(Obj *, Vector *, signed char);
extern void collision_shape_scale_by_vector(Vector *, Shape *);
extern void collision_shape_scale_to_owner(Obj *, Shape *);
extern void collision_shape_world_append(Obj *, Shape *);
extern void collision_shape_world_high_append(Obj *, Shape *);
extern float vector3_point_distance(Vector *, Vector *);

void collision_rebuild_scaled_shape_lists(Obj *o)
{
    Shape *def, *shp;
    int i, n, active;
    for (; o; o = o->next) {
        shp = &o->shapes[1][0];
        def = collision_shape_group_get(o->kind, o->id, o->group);
        n = def->header.count;
        active = 0;
        for (i = 0; i < n; i++, def++) {
            if (def->header.flags & 3) {
                *shp = *def;
                collision_point_transform_by_part(o, &shp->header.center, shp->header.part);
                collision_shape_scale_by_vector(&o->scale, shp);
                active++;
                shp++;
            }
        }
        o->shapes[1][0].header.count = active;
    }
}

void collision_update_hit_shape_lists(Obj *o)
{
    Shape *def, *shp;
    int i, n;
    for (; o; o = o->next) {
        if (o->hits[0] == 0 && o->hits[1] == 0)
            continue;
        if (!o->kind)
            continue;
        shp = &o->shapes[1][0];
        def = collision_shape_group_get(o->kind, o->id, o->group);
        n = def->header.count;
        for (i = 0; i < n; i++, def++) {
            if (def->header.flags & 3) {
                *shp = *def;
                collision_point_transform_by_part(o, &shp->header.center, shp->header.part);
                collision_shape_scale_to_owner(o, shp);
                if (def->header.flags & 1)
                    collision_shape_world_append(o, shp);
                if (def->header.flags & 2)
                    collision_shape_world_high_append(o, shp);
                shp++;
            }
        }
    }
}

int collision_spheres_overlap(Shape *a, Shape *b)
{
    Ball *p = &a->sphere.ball, *q = &b->sphere.ball;
    float overlap = p->radius + q->radius - vector3_point_distance(&p->center, &q->center);
    return !(overlap < 0.0f) ? 1 : 0;
}
