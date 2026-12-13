/* @unit 0c2c7260-0c2c7808 @data 0c300074-0c300084 @fill 00:0009 -extra=a=800 -noloop -speed */
typedef unsigned int u32;

typedef struct {
    u32 flag;
    u32 offset;
} Layer;

typedef struct {
    u32 base;
    u32 size;
    u32 reserved8;
    u32 destination;
    u32 texture;
    u32 command_end;
    u32 command;
    u32 texture_end;
    u32 reserved32;
    u32 limit;
    u32 reserved40[2];
    Layer layer[8];
} Region;

typedef struct {
    u32 tile;
    u32 x;
    u32 y;
    u32 width;
    u32 height;
    u32 mode;
    u32 flags;
    u32 reserved28;
} TileInfo;

typedef struct {
    u32 reserved0;
    u32 reserved4;
    u32 control;
} Header;

typedef struct {
    u32 reserved0;
    u32 width;
    u32 height;
    u32 count;
    u32 reserved16;
    void (*callback)(TileInfo *);
    Region region;
    Header *header;
} Context;

typedef struct {
    u32 control;
    u32 address[5];
} Command;

typedef struct {
    u32 bit;
    u32 address;
    u32 stride;
} Channel;

typedef struct {
    u32 control;
    u32 reserved[5];
    Channel channel[5];
} Template;

extern int kamui_is_native_buffer_desc(void *);
extern int kamui_copy_to_vram(u32, const void *, u32);
extern volatile u32 kmy_sysbus_feature_mask;

static const u32 sizes[4] = { 0, 8, 16, 32 };

int kamui_write_region_end_entry(int destination)
{
    Command end;
    end.control = 0x10000000;
    end.address[0] = 0x80000000;
    end.address[1] = 0x80000000;
    end.address[2] = 0x80000000;
    end.address[3] = 0x80000000;
    end.address[4] = 0x80000000;
    kamui_copy_to_vram(destination, &end, sizeof(end));
    return sizeof(end);
}

void kamui_build_region_array_entries(Context *context)
{
    Template templates[8];
    Command commands[8];
    TileInfo info;
    Region *region = &context->region;
    u32 area = context->width * context->height;
    u32 destination, last, coords, pixel, offset, flag, format, bit, shift;
    u32 tile, layer;
    Template *t, *t0;
    Context *ctx;
    Channel *ch;
    u32 *out;
    int i, channel;

    for (layer = 0; layer < context->count; layer++) {
        flag = ((u32 *)region->layer)[layer * 2];
        shift = 0;
        t0 = &templates[layer];
        t = t0;
        out = &t->control;
        *out = flag & 0x7f000000;
        ch = templates[layer].channel;
        offset = 0;
        do {
            Channel *c = ch;
            format = (flag >> shift) & 3;
            c->address = region->layer[layer].offset + offset;
            c->stride = sizes[format] << 2;
            offset += c->stride * area;
            if (!format) c->bit = 0x80000000;
            else c->bit = 0;
            ch = ch + 1;
            shift = shift + 4;
        } while (ch < &t->channel[5]);
    }
    destination = region->destination;
    if (kmy_sysbus_feature_mask & 0x80) destination += kamui_write_region_end_entry(region->destination);
    info.width = context->width;
    info.height = context->height;
    last = area - 1;
    for (tile = 0; tile < area; tile++) {
        info.tile = tile;
        info.mode = 0;
        info.flags = 0;
        if (tile == last) info.flags |= 1;
        context->callback(&info);
        coords = ((info.y & 63) << 8) | ((info.x & 63) << 2);
        pixel = info.width * info.y + info.x;
        for (i = 0; i < context->count; i++) {
            t = &templates[i];
            commands[i].control = t->control | coords;
            for (channel = 0, out = commands[i].address, ch = templates[i].channel; channel < 5; channel++, out = out + 1, ch = ch + 1) {
                Channel *c = ch;
                if (info.mode != 1) bit = c->bit;
                else bit = 0x80000000;
                *out = (c->address + pixel * c->stride) | bit;
            }
            if (context->region.layer[i].flag & 0x40) commands[i].address[1] = commands[i].address[3];
            if (context->region.layer[i].flag & 0x4000) commands[i].address[3] = commands[i].address[1];
            if (context->region.layer[i].flag & 0x40000) commands[i].address[4] = commands[i].address[2];
            if (i > 0) {
                if (context->region.layer[i].flag & 0x80) commands[i].address[1] = commands[i - 1].address[1];
                if (context->region.layer[i].flag & 0x8000) commands[i].address[3] = commands[i - 1].address[3];
            }
        }
        if (info.flags & 1) break;
        kamui_copy_to_vram(destination + tile * context->count * 24, commands, context->count * 24);
    }
    ctx = context;
    commands[ctx->count - 1].control |= 0x80000000;
    kamui_copy_to_vram(destination + info.tile * ctx->count * 24, commands, ctx->count * 24);
}

int kamui_init_region_array_layout(void *handle)
{
    Context *context;
    Region *region;
    u32 texture_bytes[8];
    u32 area, size, command_bytes, total, flag, bytes, offset, i, free_bytes;
    if (!kamui_is_native_buffer_desc(handle)) return 0xeeee;
    context = handle;
    region = &context->region;
    if (!context->count || context->count > 8) return 0xeeee;
    total = 0;
    i = 0;
    area = context->width * context->height;
    command_bytes = area * context->count * 24;
    size = area * 4;
    for (; i < context->count; ++i) {
        flag = context->region.layer[i].flag;
        bytes = sizes[(flag >> 4) & 3] + sizes[(flag >> 8) & 3]
              + sizes[(flag >> 12) & 3] + sizes[(flag >> 16) & 3]
              + sizes[flag & 3];
        bytes *= size;
        texture_bytes[i] = bytes;
        total += bytes;
    }
    if ((+total) + command_bytes > region->size) return 0xeeee;
    free_bytes = ((region->size - total - command_bytes) >> 2) * 3;
    region->texture = (region->destination - total - 256) & ~127U;
    region->command = (region->base + free_bytes) & ~31U;
    region->texture_end = region->texture;
    region->command_end = region->command - 256;
    context->header->control = (context->header->control & 0xff000000) | ((region->limit - region->reserved8) << 1);
    offset = 0;
    for (i = 0; i < context->count; ++i) {
        region->layer[i].offset = region->texture + offset;
        offset += texture_bytes[i];
    }
    kamui_build_region_array_entries(handle);
    return 0;
}
