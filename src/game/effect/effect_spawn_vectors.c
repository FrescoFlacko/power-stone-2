/* @unit 0c16c1bc-0c16c210 @fill 00 */
#include "ps2_math.h"
typedef Vec3i Position;
typedef struct {
    signed char kind, subtype, mode, reserved;
    int callback;
    char pad8[32];
    Position first, second;
} Effect;
extern int object_create_with_initializer(int, int, int);
extern int effect_spark_launcher_alt_tick(int);
void effect_spark_launcher_alt_spawn(int kind, int first, int second, int mode)
{
    volatile struct {
        int second, mode, first, kind;
    } args;
    int e;
    args.kind = kind;
    args.first = first;
    args.second = second;
    args.mode = mode;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        ((Effect *)e)->subtype = *(signed char *)&args.kind;
        ((Effect *)e)->callback = (int)effect_spark_launcher_alt_tick;
        ((Effect *)e)->first = *(Position *)args.first;
        ((Effect *)e)->mode = *(signed char *)&args.mode;
        ((Effect *)e)->second = *(Position *)args.second;
    }
}
