/* @unit 0c13a044-0c13a36c @fill 00 */
typedef struct Obj Obj;
struct Obj {
    signed char active, player, variant, pad;
    void (*update)(Obj *);
};
extern int effect_barrage_fan_yaw_steps[];
extern int effect_barrage_fan_ring_pitches[];
extern float effect_barrage_fan_ring_radii[];
extern float effect_barrage_fan_ring_heights[];
extern int effect_barrage_fan_yaws[12];
extern float effect_barrage_fan_radii[12];
extern float effect_barrage_fan_heights[12];
extern int effect_barrage_fan_pitches[12];
extern Obj *object_create_with_initializer(int, int, int);
extern void effect_action26_barrage_controller_tick(Obj *);

#define ANGLE(d) ((int)((float)(d)*65536.0f / 360.0f + 0.5f) & 0xFFFF)

void effect_fan_tables_build_spawn(Obj *source)
{
    Obj *o;

    effect_barrage_fan_yaws[0] = ANGLE(-2 * effect_barrage_fan_yaw_steps[0]);
    effect_barrage_fan_yaws[1] = ANGLE(-effect_barrage_fan_yaw_steps[0]);
    effect_barrage_fan_yaws[2] = 0;
    effect_barrage_fan_yaws[3] = ANGLE(effect_barrage_fan_yaw_steps[0]);
    effect_barrage_fan_yaws[4] = ANGLE(2 * effect_barrage_fan_yaw_steps[0]);
    effect_barrage_fan_yaws[5] =
        ANGLE(effect_barrage_fan_yaw_steps[1] / 2 - 2 * effect_barrage_fan_yaw_steps[1]);
    effect_barrage_fan_yaws[6] =
        ANGLE(effect_barrage_fan_yaw_steps[1] / 2 - effect_barrage_fan_yaw_steps[1]);
    effect_barrage_fan_yaws[7] =
        ANGLE(effect_barrage_fan_yaw_steps[1] - effect_barrage_fan_yaw_steps[1] / 2);
    effect_barrage_fan_yaws[8] =
        ANGLE(2 * effect_barrage_fan_yaw_steps[1] - effect_barrage_fan_yaw_steps[1] / 2);
    effect_barrage_fan_yaws[9] = ANGLE(-effect_barrage_fan_yaw_steps[2]);
    effect_barrage_fan_yaws[10] = 0;
    effect_barrage_fan_yaws[11] = ANGLE(effect_barrage_fan_yaw_steps[2]);

    effect_barrage_fan_pitches[0] = ANGLE(effect_barrage_fan_ring_pitches[0]);
    effect_barrage_fan_pitches[1] = ANGLE(effect_barrage_fan_ring_pitches[0]);
    effect_barrage_fan_pitches[2] = ANGLE(effect_barrage_fan_ring_pitches[0]);
    effect_barrage_fan_pitches[3] = ANGLE(effect_barrage_fan_ring_pitches[0]);
    effect_barrage_fan_pitches[4] = ANGLE(effect_barrage_fan_ring_pitches[0]);
    effect_barrage_fan_pitches[5] = ANGLE(effect_barrage_fan_ring_pitches[1]);
    effect_barrage_fan_pitches[6] = ANGLE(effect_barrage_fan_ring_pitches[1]);
    effect_barrage_fan_pitches[7] = ANGLE(effect_barrage_fan_ring_pitches[1]);
    effect_barrage_fan_pitches[8] = ANGLE(effect_barrage_fan_ring_pitches[1]);
    effect_barrage_fan_pitches[9] = ANGLE(effect_barrage_fan_ring_pitches[2]);
    effect_barrage_fan_pitches[10] = ANGLE(effect_barrage_fan_ring_pitches[2]);
    effect_barrage_fan_pitches[11] = ANGLE(effect_barrage_fan_ring_pitches[2]);

    effect_barrage_fan_radii[0] = effect_barrage_fan_ring_radii[0];
    effect_barrage_fan_radii[1] = effect_barrage_fan_ring_radii[0];
    effect_barrage_fan_radii[2] = effect_barrage_fan_ring_radii[0];
    effect_barrage_fan_radii[3] = effect_barrage_fan_ring_radii[0];
    effect_barrage_fan_radii[4] = effect_barrage_fan_ring_radii[0];
    effect_barrage_fan_radii[5] = effect_barrage_fan_ring_radii[1];
    effect_barrage_fan_radii[6] = effect_barrage_fan_ring_radii[1];
    effect_barrage_fan_radii[7] = effect_barrage_fan_ring_radii[1];
    effect_barrage_fan_radii[8] = effect_barrage_fan_ring_radii[1];
    effect_barrage_fan_radii[9] = effect_barrage_fan_ring_radii[2];
    effect_barrage_fan_radii[10] = effect_barrage_fan_ring_radii[2];
    effect_barrage_fan_radii[11] = effect_barrage_fan_ring_radii[2];

    effect_barrage_fan_heights[0] = effect_barrage_fan_ring_heights[0];
    effect_barrage_fan_heights[1] = effect_barrage_fan_ring_heights[0];
    effect_barrage_fan_heights[2] = effect_barrage_fan_ring_heights[0];
    effect_barrage_fan_heights[3] = effect_barrage_fan_ring_heights[0];
    effect_barrage_fan_heights[4] = effect_barrage_fan_ring_heights[0];
    effect_barrage_fan_heights[5] = effect_barrage_fan_ring_heights[1];
    effect_barrage_fan_heights[6] = effect_barrage_fan_ring_heights[1];
    effect_barrage_fan_heights[7] = effect_barrage_fan_ring_heights[1];
    effect_barrage_fan_heights[8] = effect_barrage_fan_ring_heights[1];
    effect_barrage_fan_heights[9] = effect_barrage_fan_ring_heights[2];
    effect_barrage_fan_heights[10] = effect_barrage_fan_ring_heights[2];
    effect_barrage_fan_heights[11] = effect_barrage_fan_ring_heights[2];

    if ((o = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    o->player = source->player;
    o->update = effect_action26_barrage_controller_tick;
}
