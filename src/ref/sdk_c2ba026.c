/* SDK command wrappers, timer callbacks, VMU conversion and frame services. */
extern int gdrom_gdc_request_command(int, int *);
extern int gdrom_gdc_get_drive_status(int, int);
extern int modem_first_queue_delta(void);
extern int memset(void *, int, unsigned int);
extern int vmsfb_init(void);
extern int vmsfb_create(void (*)(void), void *, int);
extern void vmsfs_c_fiber0(void);
extern void vmsfs_c_fiber1(void);
extern void vmsfs_c_fiber2(void);
extern void vmsfs_c_fiber3(void);
extern void vmsfs_c_fiber4(void);
extern void vmsfs_c_fiber5(void);
extern void vmsfs_c_fiber6(void);
extern void vmsfs_c_fiber7(void);
extern void modem_escape_code(void);
extern void modem_dte_stop_escape(void);
extern void modem_dte_invoke_rx_callback(void);

extern int kdGetDevice(int);
extern int kdGetDeviceInfo(int);
extern int kdGetStatus(int, int);
extern int mpdrv_frame_send(void);
extern int mpdrv_frame_recv_pre(void);
extern int mpdrv_frame_recv_main(void);
extern int mpdrv_frame_recv_post(void);
extern int maple_driver_get_scan_port_mask(void);
extern void maple_refresh_device_cache(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int kdRecvFrame(void);
int maple_scan_gun_triggers(void);

#define B(a) (*(volatile unsigned char *)(a))
#define W(a) (*(volatile unsigned short *)(a))
#define L(a) (*(volatile unsigned int *)(a))

/* manual: command 28 packs its two arguments in a stack parameter block. */
extern int gdrom_request_command_28(int a, int b);

/* manual: command 27 supplies a zero second parameter. */
extern int gdrom_request_command_27(int a);

/* manual: invert the firmware result's exact success code. */
extern int gdrom_check_drive_status(int a, int b);

/* manual: command 23 supplies a zero second parameter. */
extern int gdrom_request_command_23(int a);

/* manual: command 19 packs its two arguments in a stack parameter block. */
extern int gdrom_request_command_19(int a, int b);

/* manual: command 40 supplies a zero second parameter. */
extern int gdrom_request_command_40(int a);

/* manual: acknowledge timer channel 1 before dispatching its registered handler. */
extern void shinobi_timer_one_shot_handler(void);

/* manual: acknowledge timer channel 2 before dispatching its registered handler. */
extern void shinobi_timer_gen_handler(void);

/* manual: submit a Maple frame, account for hardware errors and update gun latch state. */
extern int kdSendFrame(void);

/* manual: scan enabled controller ports for the first bit-2 falling transition. */


/* manual: receive a Maple frame under an interrupt mask, invoke completion handlers and restore the mask. */


/* manual: pack bit 3 of 1536 source pixels into 192 destination bytes in reverse order. */
void pd_vms_lcd_blt_flip_hv(unsigned char *dest, const unsigned char *source)
{
    int row, column, bit;
    unsigned char value;
    dest += 192;
    for (row = 0; row < 32; ++row) {
        for (column = 0; column < 6; ++column) {
            value = 0;
            for (bit = 0; bit < 8; ++bit) {
                if (*source++ & 8)
                    value |= 1 << bit;
            }
            *--dest = value;
        }
    }
}

/* manual: clear VMU state and allocate selected fibers after the fiber subsystem initializes. */
extern int vmsfs_c_init(unsigned int mask);

/* manual: compare the low sixteen bits of the queue distance with four. */
extern int modem_first_queue_within_threshold(void);

/* manual: process one rotating modem buffer and reconcile its status flags. */
extern void modem_update_pc_rx_cnt(void);
