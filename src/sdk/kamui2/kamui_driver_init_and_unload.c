/* @unit 0c2cb7a4-0c2cb858 @fill 00 @poolalign 32 */

extern char driver_object;
#define DRIVER_OBJECT (&driver_object)
extern char kmy_driver_object_info[];
extern char km_display_driver[];
extern char kmy_pvr_driver[];
extern unsigned int km_display_mode;
extern char kamui_hardware_class[];
extern void (* volatile km_display_driver_init)(void *);
extern int (* volatile kmy_pvr_driver_init)(void *);
typedef union { unsigned int bits; int (*run)(void *); } UnloadSlot;
extern volatile UnloadSlot kamui_unload_slot;
extern int (* volatile driver_add)(void *, void *, void *);
extern void kmyiInitializeDriverObject(void *, void *);
extern void kmi_display_callbacks_init(void *);
extern int kmyiInitializePVR2Hardware(void *);
extern void *memset(void *, int, unsigned int);

int kmyInitializeDriver(void)
{
    kmyiInitializeDriverObject(DRIVER_OBJECT, kmy_driver_object_info);
    km_display_driver_init = kmi_display_callbacks_init;
    driver_add(DRIVER_OBJECT, km_display_driver, &km_display_mode);
    kmy_pvr_driver_init = kmyiInitializePVR2Hardware;
    driver_add(DRIVER_OBJECT, kmy_pvr_driver, kamui_hardware_class);
    return 0;
}

int kmyUnloadDevice(void)
{
    if (kamui_unload_slot.bits)
        kamui_unload_slot.run(DRIVER_OBJECT);
    memset(DRIVER_OBJECT, 0, 24);
    return 0;
}
