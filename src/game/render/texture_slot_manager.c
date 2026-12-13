/* @unit 0c1769d0-0c1770f4 @fill 00:0009 -align16 -macsave=1 */
#include "ps2_render.h"
typedef TextureSurface TexSurface;

typedef TextureSlot TexSlot;

typedef struct TexContext {
    unsigned int head[2];
    unsigned int tsp;
    unsigned int tcw;
} TexContext;

typedef struct TexDefault {
    short width;
    short height;
    int type;
    void *data;
} TexDefault;

extern int tex_slot_base;
extern TexSlot *tex_slots;
extern TexSurface *tex_surfaces;
extern int tex_surface_count;
extern int tex_surface_cursor;
extern unsigned int *tex_slot_bits;
extern int tex_slot_bit_words;
extern void *(*tex_load_hook)(TexDefault *);
extern int tex_slot_count;
extern int tex_copy_wait_off;
extern int tex_copy_wait_mode;
extern TexSurface tex_default_surface;
extern TexDefault tex_default_desc;

extern int kamui_create_texture_surface(TexSurface *, int, int, int);
extern void kamui_garbage_collect_texture(void);
extern int kamui_get_free_texture_mem(int *, int *);
extern int kmFreeTexture(TexSurface *);
extern int kmLoadTexture(TexSurface *, void *);
extern void kmyEnableASyncCopy(int);
extern int kmQueryFinishLastTextureDMA(void);
extern int texture_upload_dispatch(TexSurface *, void *);

typedef struct TexRef {
    unsigned int pad[2];
    void *data;
    unsigned int pad2;
} TexRef;


int kmiConvertUVnum(int n);
void texture_surfaces_init(TexSurface *s, int count);
void texture_surfaces_free_all(void);
void texture_surface_build_words(TexSurface *s);

int texture_surface_create_and_load(TexDefault *desc, int index, void *data)
{
    TexSurface *s;
    void *(*hook)(TexDefault *);
    void *p;
    int r;

    s = &tex_surfaces[index];
    tex_surface_cursor++;
    r = kamui_create_texture_surface(s, desc->width, desc->height, desc->type);
    s->bound = r;
    if (!r) {
        hook = tex_load_hook;
        if (hook) {
            p = hook(desc);
            if (p)
                data = p;
        }
        if (!tex_copy_wait_off || tex_copy_wait_mode == 1) {
            kmyEnableASyncCopy(1);
            goto L1;
        L1:
            texture_upload_dispatch(&tex_surfaces[index], data);
            kmyEnableASyncCopy(0);
            do {
            } while (kmQueryFinishLastTextureDMA());
        } else {
            texture_upload_dispatch(&tex_surfaces[index], data);
        }
        return 0;
    }
    return 1;
}

void texture_manager_init(TexSurface *buf, int count, int nslots)
{
    int i;

    TexSlot *slots;

    count++;
    nslots++;
    texture_surfaces_init(buf, count);
    slots = (TexSlot *)&buf[count] + 1;
    tex_slots = slots;
    tex_slot_bits = (unsigned int *)(slots + nslots);
    tex_slot_bit_words = (nslots + 31) / 32;
    tex_slot_count = --nslots;
    for (i = -1; i < tex_slot_count; i++) {
        tex_slots[i].used = 0;
        tex_slots[i].surface = -1;
    }
    for (i = 0; i < tex_slot_bit_words; i++)
        tex_slot_bits[i] = 0;
    tex_slot_base = 0;
}

void texture_manager_reset(void)
{
    int i;

    texture_surfaces_free_all();
    if (tex_slot_count) {
        for (i = -1; i < tex_slot_count; i++) {
            tex_slots[i].used = 0;
            tex_slots[i].surface = -1;
        }
        for (i = 0; i < tex_slot_bit_words; i++)
            tex_slot_bits[i] = 0;
    }
}

void texture_set_slot_base(int base)
{
    tex_slot_base = base;
}

int texture_slot_load_data(int slot, void *data)
{
    TexSurface *s;

    if (slot >= 0)
        slot += tex_slot_base;
    if (!tex_slots[slot].used)
        return 0;
    slot = tex_slots[slot].surface;
    s = &tex_surfaces[slot];
    if (s->bound)
        return 0;
    slot = texture_upload_dispatch(s, data);
    if (slot)
        return 0;
    return 1;
}

void texture_slot_load_list_entry(int slot, TexRef *list, int index)
{
    texture_slot_load_data(slot, list[index].data);
}

int texture_slot_read_vram(int slot, unsigned int *dst)
{
    TexSurface *s;
    unsigned int *src;
    int n, i;

    if (slot >= 0)
        slot += tex_slot_base;
    if (!tex_slots[slot].used)
        return 0;
    slot = tex_slots[slot].surface;
    if (tex_surfaces[slot].bound)
        return 0;
    s = &tex_surfaces[slot];
    {
        unsigned int *d = dst;
        src = (unsigned int *)(s->addr + 0xa4000000);
        n = s->height * s->width;
        for (i = 0; i < n; i += 2)
            *d++ = *src++;
    }
    return 1;
}

int texture_free_memory_total(void)
{
    int size, block;

    kamui_get_free_texture_mem(&size, &block);
    return size;
}

int texture_free_memory_max_block(void)
{
    int size, block;

    kamui_get_free_texture_mem(&block, &size);
    return size;
}

int texture_slot_alloc(void)
{
    int i, j;
    unsigned int bit;
    int word;

    for (i = 0; i < tex_slot_bit_words; i++) {
        word = tex_slot_bits[i];
        if (word != 0xffffffff) {
            for (j = 0, bit = 1;; bit <<= 1, j++) {
                if (!(word & bit)) {
                    tex_slot_bits[i] |= bit;
                    return i * 32 + j;
                    break;
                }
            }
        }
    }
    return -1;
}

void texture_slot_free(int n)
{
    unsigned int bit;

    if (n >= 0) {
        bit = 1 << (n & 31);
        n >>= 5;
        tex_slot_bits[n] &= ~bit;
    }
}

void texture_context_bind_slot(TexContext *c, int slot)
{
    TexSurface *s;
    int index;
    unsigned int tsp, tcw;

    index = tex_slots[slot].surface;
    tsp = c->tsp;
    tsp &= ~63;
    tcw = 0;
    s = &tex_surfaces[index];
    tsp |= s->tsp;
    tcw |= s->tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}

void texture_surfaces_rebuild_words(void)
{
    TexSurface *s;
    int i;

    kamui_garbage_collect_texture();
    s = tex_surfaces;
    for (i = 0; i < tex_surface_count; i++, s++) {
        if (!s->bound)
            texture_surface_build_words(s);
    }
}

void texture_set_load_hook(void *(*hook)(TexDefault *))
{
    tex_load_hook = hook;
}

int kmiConvertUVnum(int n)
{
    if (n == 8)
        n = 0;
    else if (n == 16)
        n = 1;
    else if (n == 32)
        n = 2;
    else if (n == 64)
        n = 3;
    else if (n == 128)
        n = 4;
    else if (n == 256)
        n = 5;
    else if (n == 512)
        n = 6;
    else if (n == 1024)
        n = 7;
    return n;
}

void texture_context_bind_surface(TexContext *c, int index)
{
    TexSurface *s;
    unsigned int tsp, tcw;

    tsp = c->tsp;
    tsp &= ~63;
    tcw = 0;
    s = &tex_surfaces[index];
    tsp |= s->tsp;
    tcw |= s->tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}

void texture_surfaces_init(TexSurface *s, int count)
{
    int i;

    tex_surfaces = s;
    tex_surface_count = count;
    tex_surface_cursor = 0;
    tex_slot_base = 0;
    for (i = 0; i < count; i++, s++) {
        s->bound = -1;
        s->loaded = 0;
        s->link = -1;
    }
}

void texture_surface_build_words(TexSurface *s)
{
    TexSurface *d = s;
    unsigned int uv;

    uv = kmiConvertUVnum(d->width) << 3;
    uv = (uv & ~7) | kmiConvertUVnum(d->height);
    s->tsp = uv;
    uv = ((d->type | d->flags) & 0xff800000) | (d->addr >> 3);
    s->tcw = uv;
}

void texture_surface_refresh_words(int index)
{
    TexSurface *s = &tex_surfaces[index];

    if (!s->bound) {
        texture_surface_build_words(s);
    } else {
        s->tsp = tex_default_surface.tsp;
        s->tcw = tex_default_surface.tcw;
    }
}

void texture_surfaces_free_all(void)
{
    TexSurface *s;
    int i;

    s = tex_surfaces;
    for (i = 0; i < tex_surface_count; s++, i++) {
        if (s->loaded && !s->bound)
            kmFreeTexture(s);
    }
    s = tex_surfaces;
    for (i = 0; i < tex_surface_count; i++, s++) {
        s->bound = -1;
        s->loaded = 0;
        s->link = -1;
    }
    tex_slot_base = 0;
    tex_surface_cursor = 0;
}

void texture_default_surface_create(void)
{
    kamui_create_texture_surface(&tex_default_surface, tex_default_desc.width,
                                 tex_default_desc.height, tex_default_desc.type);
    kmLoadTexture(&tex_default_surface, tex_default_desc.data);
    texture_surface_build_words(&tex_default_surface);
}

void texture_context_bind_default(TexContext *c)
{
    unsigned int tsp, tcw;

    tsp = c->tsp;
    tsp &= ~63;
    tcw = c->tcw;
    tcw &= 0xf8000000;
    tsp |= tex_default_surface.tsp;
    tcw |= tex_default_surface.tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}
