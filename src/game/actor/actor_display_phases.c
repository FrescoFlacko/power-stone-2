/* @unit 0c15bd90-0c15bebc @fill 00 */
#include "ps2_object.h"
#include "ps2_effect.h"

/* The owner this effect follows: its animation id and its mode byte. */
struct Entity {
    char pad0[36];
    short animation; /* +0x024 */
    char pad38[1015];
    signed char mode; /* +0x41d */
};

int object_destroy_and_unlink(int);
int actor_tick_display_phase(int a4, int a5, int a6, int a7);
int model_bank_bind_part_origin(int, int, int, int);
int actor_tick_frame_phase(int a4, int a5, int a6, int a7);

/* models[0] is the display part, models[1] the owner's flag byte cleared on timeout. */
int actor_tick_display_phase(int a4, int a5, int a6, int a7)
{
    ((ObjectHead *)a4)->position = *((Vec3 *)(0xC5324C0 + ((ObjectHead *)a4)->player * 0x3938));
    if (((ObjectHead *)a4)->timer) {
        if (--((ObjectHead *)a4)->timer <= 0)
            ((ObjectHead *)a4)->models[1]->active = 0;
    }
    switch (((ObjectHead *)a4)->phase) {
    case 0:
        if (--((ObjectHead *)a4)->frame <= 0) {
            ((ObjectHead *)a4)->models[0]->active = 1;
            ((ObjectHead *)a4)->frame = 10;
            ++((ObjectHead *)a4)->phase;
        }
        break;
    case 1:
        ((ObjectHead *)a4)->models[0]->scale.y += 0.1f;
        if (--((ObjectHead *)a4)->frame <= 0)
            return object_destroy_and_unlink(a4);
        break;
    }
}

/* frame steps through timer frames, one every three ticks (delay), while the owner keeps
   playing animation index. */
int actor_tick_frame_phase(int a4, int a5, int a6, int a7)
{
    switch (((ObjectHead *)a4)->phase) {
    case 0:
        a5 = (int)((ObjectHead *)a4)->owner;
        if (((struct Entity *)a5)->mode >= 9 ||
            ((struct Entity *)a5)->animation != ((ObjectHead *)a4)->index) {
            ++((ObjectHead *)a4)->phase;
            return 20;
        }
        if (--((ObjectHead *)a4)->delay <= 0) {
            ((ObjectHead *)a4)->delay = 3;
            ++((ObjectHead *)a4)->frame;
            if (((ObjectHead *)a4)->frame >= ((ObjectHead *)a4)->timer)
                ((ObjectHead *)a4)->frame = 0;
            {
                int frame_index = ((ObjectHead *)a4)->frame;
                a6 = 24;
                a4 = (int)((ObjectHead *)a4)->models[0];
                a7 = *((int *)0xC4B40CC);
                return model_bank_bind_part_origin(a4, frame_index, a6, a7);
            }
        }
        break;
    case 1:
        return object_destroy_and_unlink(a4);
    }
}
