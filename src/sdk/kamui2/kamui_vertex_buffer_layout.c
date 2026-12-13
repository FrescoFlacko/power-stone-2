/* @unit 0c2cdee0-0c2ce4bc @fill 00:0009 -extra=a=800 -noloop -speed */
typedef unsigned long KMDWORD;
typedef float KMFLOAT;

#define KMI_LISTS 5
#define KMI_PASSES 8
#define KMI_BANKS 8

typedef struct {
    KMDWORD flags;
    KMDWORD address;
    KMDWORD size;
    KMDWORD direct_list;
    KMFLOAT fBufferSize[KMI_LISTS];
    KMDWORD reserved[5];
} KMPASSINFO;

typedef struct {
    KMDWORD reserved[5];
    KMDWORD nBank;
} KMVERTEXBUFFDESC;

typedef struct {
    KMDWORD dwSize;
    KMDWORD flags;
    KMDWORD reserved[7];
    KMVERTEXBUFFDESC *pBufferDesc;
    KMDWORD nNumOfVertexBank;
    KMDWORD pVertexBuffer;
    KMDWORD nVertexBufferSize;
    KMDWORD nPassDepth;
    KMPASSINFO Pass[KMI_PASSES];
} KMSYSTEMCONFIG;

typedef struct {
    KMDWORD list[KMI_LISTS];
} KMLISTS;

typedef struct {
    KMLISTS pass[KMI_PASSES];
} KMBANK;

typedef struct {
    KMDWORD reserved0[5];
    KMDWORD interlace;
    KMDWORD reserved24[6];
    KMDWORD bank_count;
    KMDWORD reserved52[5];
    KMDWORD pass_count;
    KMDWORD reserved76[25];
    KMLISTS current[KMI_PASSES];
    KMDWORD *bank[KMI_BANKS];
    KMBANK lists[KMI_BANKS];
    KMLISTS bank_base[KMI_BANKS];
    KMDWORD direct_list[KMI_PASSES];
    KMLISTS list_size[KMI_PASSES];
    KMDWORD multipass;
    KMDWORD reserved7d4[13];
    KMDWORD clip_x, clip_y;
    KMDWORD width, height;
} KamuiState;

extern KamuiState gd_callback_state;
extern int kamui_query_display_surface_metric(int, void *, void *);

int kmiSetVertexBufferBase(KMSYSTEMCONFIG *config)
{
    KMFLOAT fractions[KMI_LISTS];
    KMVERTEXBUFFDESC *desc;
    KMPASSINFO *info;
    KMDWORD addr, base, size, address, bytes;
    KMDWORD bank, k, pass;

    desc = config->pBufferDesc;
    gd_callback_state.pass_count = config->nPassDepth;
    addr = config->pVertexBuffer;
    size = config->nVertexBufferSize;
    base = (addr + 31) & ~31;
    size -= base & 31;
    if (config->flags & 16) {
        gd_callback_state.bank_count = desc->nBank = 1;
    } else {
        gd_callback_state.bank_count = desc->nBank = config->nNumOfVertexBank;
        size = (size / config->nNumOfVertexBank) & ~31;
    }
    for (bank = 0; bank < gd_callback_state.bank_count; bank++) {
        gd_callback_state.bank[bank] = gd_callback_state.lists[bank].pass[0].list;
        for (pass = 0; pass < config->nPassDepth; pass++)
            for (k = 0; k < KMI_LISTS; k++)
                gd_callback_state.lists[bank].pass[pass].list[k] = 0;
    }
    if (config->flags & 64) {
        gd_callback_state.multipass = 1;
        for (pass = 0; pass < config->nPassDepth; pass++) {
            gd_callback_state.direct_list[pass] = config->Pass[pass].direct_list;
            for (k = 0; k < KMI_LISTS; k++)
                fractions[k] = 0.0f;
            for (k = 0; k < KMI_LISTS; k++) {
                if (config->flags & 16) {
                    if (config->Pass[pass].direct_list != k)
                        fractions[k] = config->Pass[pass].fBufferSize[k];
                } else {
                    fractions[k] = config->Pass[pass].fBufferSize[k];
                }
            }
            info = &config->Pass[pass];
            address = info->address;
            bytes = info->size;
            if (!(config->flags & 16))
                bytes = bytes / config->nNumOfVertexBank;
            bytes &= ~31;
            for (k = 0; k < KMI_LISTS; k++)
                gd_callback_state.list_size[pass].list[k] = (KMDWORD)(fractions[k] * (KMFLOAT)bytes / 100.0f) & ~31;
            for (bank = 0; bank < gd_callback_state.bank_count; bank++)
                for (k = 0; k < KMI_LISTS; k++) {
                    if ((config->flags & 16) && k == config->Pass[pass].direct_list) {
                        gd_callback_state.lists[bank].pass[pass].list[k] = 0x10000000;
                    } else {
                        gd_callback_state.lists[bank].pass[pass].list[k] = address;
                        address += gd_callback_state.list_size[pass].list[k];
                    }
                }
            for (k = 0; k < KMI_LISTS; k++)
                gd_callback_state.current[pass].list[k] = gd_callback_state.lists[0].pass[pass].list[k];
        }
    } else {
        gd_callback_state.multipass = 0;
        for (k = 0; k < KMI_LISTS; k++)
            fractions[k] = 0.0f;
        for (pass = 0; pass < config->nPassDepth; pass++) {
            gd_callback_state.direct_list[pass] = config->Pass[pass].direct_list;
            for (k = 0; k < KMI_LISTS; k++) {
                if (config->flags & 16) {
                    if (config->Pass[pass].direct_list != k)
                        fractions[k] += config->Pass[pass].fBufferSize[k];
                } else {
                    fractions[k] += config->Pass[pass].fBufferSize[k];
                }
            }
        }
        for (k = 0; k < KMI_LISTS; k++)
            fractions[k] /= (KMFLOAT)config->nPassDepth;
        for (bank = 0; bank < gd_callback_state.bank_count; bank++)
            for (k = 0; k < KMI_LISTS; k++) {
                if ((config->flags & 16) && config->Pass[0].direct_list == k) {
                    gd_callback_state.lists[bank].pass[0].list[k] = 0x10000000;
                    gd_callback_state.lists[bank].pass[1].list[k] = base;
                    gd_callback_state.bank_base[bank].list[k] = base;
                    bytes = (KMDWORD)(fractions[k] * (KMFLOAT)size / 100.0f) & ~31;
                    gd_callback_state.list_size[0].list[k] = bytes;
                    base += bytes;
                } else {
                    gd_callback_state.lists[bank].pass[0].list[k] = base;
                    gd_callback_state.bank_base[bank].list[k] = base;
                    bytes = (KMDWORD)(fractions[k] * (KMFLOAT)size / 100.0f) & ~31;
                    gd_callback_state.list_size[0].list[k] = bytes;
                    base += bytes;
                }
            }
        for (k = 0; k < KMI_LISTS; k++)
            gd_callback_state.current[0].list[k] = gd_callback_state.lists[0].pass[0].list[k];
    }
    return 0;
}

int kmiSetDisplayClipSize(void)
{
    gd_callback_state.clip_x = 0;
    gd_callback_state.clip_y = 0;
    kamui_query_display_surface_metric(7, 0, &gd_callback_state.width);
    kamui_query_display_surface_metric(8, 0, &gd_callback_state.height);
    if (gd_callback_state.interlace)
        gd_callback_state.height--;
    return 0;
}
