/* @unit 0c2cdb80-0c2cdee0 @fill 00:0009 -extra=a=800 -noloop -speed */
typedef unsigned long KMDWORD;
typedef float KMFLOAT;

typedef struct {
    KMDWORD flags;
    KMDWORD reserved[2];
    KMDWORD direct_list;
    KMFLOAT fBufferSize[5];
    KMDWORD reserved2[5];
} KMPASSINFO;

typedef struct {
    KMDWORD dwSize;
    KMDWORD flags;
    KMDWORD reserved[11];
    KMDWORD nPassDepth;
    KMPASSINFO Pass[1];
} KMSYSTEMCONFIG;

typedef struct {
    KMDWORD reserved0[3];
    KMDWORD display_mode;
    KMDWORD reserved16;
    KMDWORD display_info;
    KMDWORD reserved24[5];
    KMDWORD vertical_scale;
    KMDWORD reserved48[(0x7d4 - 48) / 4];
    KMDWORD native_pool;
    KMDWORD native_buffer[2];
    KMDWORD reserved7e0[8];
    KMDWORD native_size;
} KamuiState;

extern KamuiState gd_callback_state;

extern int kamui_allocate_native_buffer(KMDWORD size, KMDWORD *first, KMDWORD *second);
extern int kmyRegisterNativeBuffer(KMDWORD pool, KMDWORD *handle, KMDWORD buffer, KMDWORD size, KMDWORD info);
extern void gd_update_position_bounds(KMDWORD *);
extern void kamui_tile_set_reversed_coordinates(KMDWORD *);
extern int kamui_set_render_packet_callback(KMDWORD packet, void (*callback)(KMDWORD *));
extern int kamui_get_display_mode_scale_factors(KMDWORD mode, KMDWORD *w, KMDWORD *h, KMDWORD info);
extern int kmySetPassDepth(KMDWORD packet, KMDWORD w, KMDWORD h, KMDWORD depth);
extern int kamui_generate_pass_info(KMDWORD *info, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
extern void kamui_disable_pass_info_zclear(KMDWORD *info);
extern void kamui_enable_pass_info_zclear(KMDWORD *info);
extern void kamui_enable_pass_info_presort(KMDWORD *info);
extern void kamui_disable_pass_info_presort(KMDWORD *info);
extern int kmyUseAnotherList(KMDWORD *info, KMDWORD list);
extern int kmySetPassInfo(KMDWORD packet, KMDWORD pass, KMDWORD info);
extern int kamui_init_region_array_layout(KMDWORD packet);
extern int kamui_initialize_bg_plane(KMDWORD packet);
extern int kamui_set_vertical_scale_mode(KMDWORD packet, KMDWORD mode);

int kmiSetNativeBufferInfo(KMSYSTEMCONFIG *config)
{
    KMDWORD info;
    KMDWORD w, h;
    KMDWORD native[2];
    KMDWORD list[5];
    KMDWORD i, pass, k;
    int result;

    for (i = 0; i < 2; i++)
        gd_callback_state.native_buffer[i] = 0;
    result = kamui_allocate_native_buffer(gd_callback_state.native_size >> 1, &native[0], &native[1]);
    if (result)
        return result;
    for (i = 0; i < 2; i++) {
        kmyRegisterNativeBuffer(gd_callback_state.native_pool, &gd_callback_state.native_buffer[i],
                                native[i], gd_callback_state.native_size >> 1, gd_callback_state.display_info);
        if (!(config->flags & 2))
            kamui_set_render_packet_callback(gd_callback_state.native_buffer[i], kamui_tile_set_reversed_coordinates);
        else
            kamui_set_render_packet_callback(gd_callback_state.native_buffer[i], gd_update_position_bounds);
        kamui_get_display_mode_scale_factors(gd_callback_state.display_mode, &w, &h, gd_callback_state.display_info);
        kmySetPassDepth(gd_callback_state.native_buffer[i], w, h, config->nPassDepth);
        for (pass = 0; pass < config->nPassDepth; pass++) {
            for (k = 0; k < 5; k++) {
                if (config->Pass[pass].fBufferSize[k] == 0.0f) {
                    if ((config->flags & 16) && config->Pass[pass].direct_list == k)
                        list[k] = 3;
                    else
                        list[k] = 0;
                } else {
                    switch (k) {
                    case 0:
                    case 4:
                    case 2:
                        if (config->Pass[pass].fBufferSize[k] > 50.0f)
                            list[k] = 3;
                        else
                            list[k] = 2;
                        break;
                    default:
                        list[k] = 1;
                        break;
                    }
                }
            }
            kamui_generate_pass_info(&info, list[0], list[1], list[2], list[3], list[4]);
            if (pass)
                kamui_disable_pass_info_zclear(&info);
            else
                kamui_enable_pass_info_zclear(&info);
            if (config->Pass[pass].flags & 1)
                kamui_enable_pass_info_presort(&info);
            else
                kamui_disable_pass_info_presort(&info);
            if (config->Pass[pass].flags & 128) {
                if (config->Pass[pass].flags & 16) {
                    if (list[3])
                        kmyUseAnotherList(&info, 1);
                } else if (config->Pass[pass].flags & 32) {
                    if (list[1])
                        kmyUseAnotherList(&info, 3);
                }
                if (config->Pass[pass].flags & 64) {
                    if (list[4])
                        kmyUseAnotherList(&info, 4);
                }
            }
            kmySetPassInfo(gd_callback_state.native_buffer[i], pass, info);
        }
        kamui_init_region_array_layout(gd_callback_state.native_buffer[i]);
        kamui_initialize_bg_plane(gd_callback_state.native_buffer[i]);
    }
    if (gd_callback_state.vertical_scale) {
        for (i = 0; i < 2; i++)
            kamui_set_vertical_scale_mode(gd_callback_state.native_buffer[i], 0);
    }
    return 0;
}
