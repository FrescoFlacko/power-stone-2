/* @unit 0c04f358-0c04f420 @fill 00 */
typedef struct {
    char pad[20];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[138];
    signed char visible;
    char pad169[11];
    float x, y, z;
} Object;
extern void object_destroy_and_unlink(Object *);

void scene_timed_graphic_tint_tick(Object *p)
{
    switch (p->state) {
    case 0:
        p->visible = 1;
        p->x = 0.0f;
        p->y = 0.0f;
        p->z = 0.0f;
        p->timer = 180;
        p->state++;
    case 1:
        if (--p->timer == 0) {
            p->timer = 20;
            p->state++;
        }
        break;
    case 2:
        p->x += 0.05f;
        p->y += 0.05f;
        p->z += 0.05f;
        if (--p->timer == 0) {
            p->timer = 120;
            p->state++;
        }
        break;
    case 3:
        if (--p->timer == 0) {
            p->timer = 20;
            p->state++;
        }
        break;
    case 4:
        p->x -= 0.05f;
        p->y -= 0.05f;
        p->z -= 0.05f;
        if (--p->timer == 0) {
            p->timer = 60;
            p->state++;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
