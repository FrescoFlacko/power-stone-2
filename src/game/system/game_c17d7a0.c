/* @unit 0c17d7a0-0c17d8b0 @fill 00:nop -align16 */
#include "ps2_types.h"
extern int sys_interrupt_status;
extern void *sys_interrupt_handlers[13];
extern void *sys_interrupt_vblank_handler[];
extern void *sys_interrupt_hblank_handler[];
extern void *sys_interrupt_gdrom_dma_handler[];
extern void *sys_interrupt_gdrom_ext_handler[];
extern void *sys_interrupt_tex_overflow_handler[];
#define interrupt_ack (*(volatile unsigned int *)0xa05f6900)
#define interrupt_mask (*(volatile unsigned int *)0xa05f705c)


int sys_interrupt_on_end_of_render(void)
{
    void (*handler)(void);
    sys_interrupt_status = 0;
    handler = sys_interrupt_handlers[0];
    if (handler)
        handler();

    return 0;
}
int sys_interrupt_on_vblank(void)
{
    void (*handler)(void);
    sys_interrupt_status = 1;
    handler = sys_interrupt_vblank_handler[0];
    if (handler)
        handler();

    return 0;
}
int sys_interrupt_on_hblank(void)
{
    void (*handler)(void);
    sys_interrupt_status = 2;
    handler = sys_interrupt_hblank_handler[0];
    if (handler)
        handler();

    return 0;
}
int sys_interrupt_on_gdrom_dma_end(void)
{
    void (*handler)(void);
    sys_interrupt_status = 3;
    handler = sys_interrupt_gdrom_dma_handler[0];
    if (handler)
        handler();
    interrupt_ack = 0x4000;
    return 0;
}
int sys_interrupt_on_gdrom_external(void)
{
    void (*handler)(void);
    sys_interrupt_status = 5;
    handler = sys_interrupt_gdrom_ext_handler[0];
    if (handler)
        handler();
    interrupt_mask = 3;
    return 0;
}
int sys_interrupt_on_texture_overflow(void)
{
    void (*handler)(void);
    sys_interrupt_status = 4;
    handler = sys_interrupt_tex_overflow_handler[0];
    if (handler)
        handler();

    return 0;
}
