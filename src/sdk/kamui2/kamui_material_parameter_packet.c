/* @unit 0c2b7a20-0c2b7c00 @fill 00 -extra=a=800 */

typedef unsigned int Word;

extern int kamui_volume_shadow_mode;

typedef struct {
    Word control, mode1, mode2, mode3;
    Word colors[4], extended_colors[8];
} ParameterHeader;

typedef struct {
    Word list;
    Word length;
} PacketFormat;

typedef struct {
    void *work;
    ParameterHeader *header;
    PacketFormat *format;
} ParameterContext;

typedef union {
    Word words[4];
    struct {
        float alpha, red, green, blue;
    } channels;
} ColorVector;

typedef struct {
    Word reserved[28];
    ColorVector diffuse, offset;
    Word control, mode1, mode2, mode3;
} MaterialParameters;

#define PACK_COLOR(a, b, c, d) \
    (((Word)(int)((a) * 255.0f) << 24) | ((Word)(int)((b) * 255.0f) << 16) | \
     ((Word)(int)((c) * 255.0f) << 8) | (Word)(int)((d) * 255.0f))

int kamui_pack_material_parameters(ParameterContext *context, MaterialParameters *material)
{
    context->header->control = material->control;
    if (context->header->control & 0x80) {
        ParameterHeader *header = context->header;
        header->control = (header->control & ~0x40u) |
                          (((Word)-kamui_volume_shadow_mode + 1u) << 6);
    }
    context->header->mode1 = material->mode1;
    context->header->mode2 = material->mode2;
    context->header->mode3 = material->mode3;
    context->format->length = 32;
    context->format->list = (context->header->control & 0x07000000u) >> 24;

    if (material->control & 0x4900) {
        /* The parameter has no color extension. */
    } else if (material->control & 0x200) {
        Word *p = material->diffuse.words;
        context->header->colors[0] = *p++;
        context->header->colors[1] = *p++;
        context->header->colors[2] = *p++;
        context->header->colors[3] = *p;
    } else if (material->control & 0x400) {
        Word *p;
        context->format->length = 64;
        p = material->diffuse.words;
        context->header->extended_colors[0] = *p++;
        context->header->extended_colors[1] = *p++;
        context->header->extended_colors[2] = *p++;
        context->header->extended_colors[3] = *p;
        p = material->offset.words;
        context->header->extended_colors[4] = *p++;
        context->header->extended_colors[5] = *p++;
        context->header->extended_colors[6] = *p++;
        context->header->extended_colors[7] = *p;
    } else if (material->control & 0x1000) {
        Word *p;
        context->format->length = 64;
        p = material->diffuse.words;
        context->header->extended_colors[0] = *p++;
        context->header->extended_colors[1] = *p++;
        context->header->extended_colors[2] = *p++;
        context->header->extended_colors[3] = *p;
    } else if (material->control & 0x2000) {
        context->header->colors[0] = PACK_COLOR(material->diffuse.channels.alpha,
                                               material->diffuse.channels.red,
                                               material->diffuse.channels.green,
                                               material->diffuse.channels.blue);
        context->header->colors[1] = PACK_COLOR(material->offset.channels.alpha,
                                               material->offset.channels.red,
                                               material->offset.channels.green,
                                               material->offset.channels.blue);
    }
    return 0;
}
