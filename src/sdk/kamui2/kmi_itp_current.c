/* @unit 0c2f1ec0-0c2f1f20 @fill 00 @poolalign 32 */
typedef struct { int reserved[16]; int first; int second; } ItpState;
int kamui_read_register(int);
int kmiGetITPCurrent(int state)
{
    ((ItpState *)state)->first = kamui_read_register(0x138);
    return ((ItpState *)state)->second = kamui_read_register(0x134);
}
