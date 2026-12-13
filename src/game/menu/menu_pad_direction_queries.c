/* @unit 0c115054-0c115120 @fill 00 */
#include "ps2_menu.h"
#include "ps2_math.h"
typedef struct Obj {
    signed char active, id, variant;
    char pad3[37];
    Vec3 position;
    Ang3 rotation;
} Obj;
typedef struct {
    int heading;
    char pad[756];
} Fighter;
extern MenuPad player_pad_inputs[4];
extern Fighter player_camera_headings[];

int menu_pad_direction_heading(Obj *o)
{
    MenuPad *pad = &player_pad_inputs[1];
    int dir = pad->held0 & 0x3c00;
    int angle;
    if (dir) {
        if (dir == 0x2000)
            angle = 0x8000;
        else if (dir == 0x2400)
            angle = 0x6000;
        else if (dir == 0x400)
            angle = 0x4000;
        else if (dir == 0x1400)
            angle = 0x2000;
        else if (dir == 0x1000)
            angle = 0;
        else if (dir == 0x1800)
            angle = 0xe000;
        else if (dir == 0x800)
            angle = 0xc000;
        else
            angle = 0xa000;
    } else {
        angle = -player_camera_headings[o->id].heading + o->rotation.y;
    }
    return angle;
}

int menu_pad_direction_held_unmodified(void)
{
    MenuPad *pad = &player_pad_inputs[1];
    if ((unsigned int)(pad->held0 & 0x3c00) != 0) {
        if ((pad->held0 & 0x200) == 0)
            return 1;
    }
    return 0;
}
