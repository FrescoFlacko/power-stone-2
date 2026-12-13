/* @unit 0c0e25ac-0c0e2700 @fill 00 */
typedef struct {
    char pad0[108];
    float f108;
    char pad112[4];
    float f116;
    int a120, a124, a128;
} Part;
typedef struct {
    Part *parts[8];
} PartList;
typedef struct {
    signed char active, id, variant;
    char pad3[17];
    signed char state, phase;
    char pad22[6];
    short timer;
    short owner;
    short kind;
    char pad34[10];
    float y;
    char pad48[32];
    float vy;
    char pad84[84];
    signed char visible;
    char pad169[27];
    PartList pl;
} Obj;
typedef struct {
    float accel, pad;
} Fall;
extern signed char stage_area;
extern Fall stage_shatter_part_falls[];
extern int stage_shatter_part_matrix_ids[];
extern float stage_shatter_part_matrices[][16];
extern void object_destroy_and_unlink(Obj *);

void stage_shatter_parts_tick(Obj *o)
{
    float *m;
    int i;
    if ((o->owner >= 0) && (stage_area != o->owner)) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        o->visible = 1;
        o->timer = 20;
    case 1:
        o->vy += stage_shatter_part_falls[o->kind].accel;
        o->y += o->vy;
        m = stage_shatter_part_matrices[stage_shatter_part_matrix_ids[o->kind]];
        switch (o->phase) {
        case 0:
            for (i = 0; i < 8; i++) {
                Part *part = o->pl.parts[i];
                part->f116 += *m;
                m++;
                part->f108 += *m;
                m++;
            }
            o->timer--;
            if (o->timer <= 0) {
                o->phase++;
                o->timer = 40;
            }
            break;
        case 1:
            for (i = 0; i < 8; i++) {
                Part *part = o->pl.parts[i];
                part->f116 += *m;
                m++;
                part->f108 += *m;
                m++;
                part->a120 += 1456;
                part->a124 += 1092;
                part->a128 += 1820;
            }
            o->timer--;
            if (o->timer <= 0) {
                object_destroy_and_unlink(o);
            }
            break;
        }
        break;
    }
}
