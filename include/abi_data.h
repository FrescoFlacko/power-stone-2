#ifndef ABI_DATA_H
#define ABI_DATA_H
/* Address-shared SDK work areas, with the original layouts as union views. */
typedef struct {
    int reserved[6]; int framebuffer; int reserved2[503];
    unsigned int total, texture, available, frames;
} ABI_GDWorkState;
typedef struct {
    int reserved[3]; int work, mode, request[2];
    unsigned int flags; int output[3];
} ABI_GDRequestState;
typedef struct { char reserved[0x4c]; int flags; } ABI_GDSceneState;
extern union ABI_GDCallbackState {
    ABI_GDWorkState size;
    ABI_GDRequestState request;
    ABI_GDSceneState scene[1];
    struct { char pad[0x7f4]; int count; char pad2[0x34]; int limit; } count;
    struct { unsigned char pad[0x808]; int a,b,c,d,e,f,g,h; } callback;
} gd_callback_state;

typedef struct ABI_KamuiValues {
    unsigned int size, enabled;
    int reserved[2], value[2];
} ABI_KamuiValues;
extern ABI_KamuiValues kamui_values;
#endif
