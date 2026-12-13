/* @unit 0c0d9238-0c0d92a8 @fill 00 */
extern char effect_delayed_material_uv_scroll[];
typedef struct {
    char pad0[8];
    int material;
} Part;

typedef struct {
    char pad0[20];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[138];
    signed char active;
    char pad169[27];
    Part *part;
} Object;

extern signed char stage_area;
extern void object_destroy_and_unlink(Object *);
extern void mesh_shift_uv_with_wrap(int, const void *);

void effect_tick_delayed_material(Object *obj)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->timer = 900;
        obj->state++;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->active = 1;
            obj->state++;
        }
        break;
    default:
        mesh_shift_uv_with_wrap(obj->part->material,
                                (const void *)effect_delayed_material_uv_scroll);
        break;
    }
}
