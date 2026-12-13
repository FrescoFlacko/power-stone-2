/* @unit 0c2b7360-0c2b7a1c @data 0c2ff6b4-0c2ff800 @fill 00:0009 @poolalign 32 -extra=a=800 -speed */

typedef unsigned long KMDWORD;
typedef int KMINT32;
typedef float KMFLOAT;

typedef struct {
    KMDWORD reserved[2];
    KMDWORD format;
    KMDWORD reserved2[3];
    KMDWORD flags;
    KMDWORD surface;
} KMSURFACEDESC;

typedef struct {
    KMDWORD RenderState;
    KMDWORD ParamType;
    KMDWORD ListType;
    KMDWORD ColorType;
    KMDWORD UVFormat;
    KMDWORD DepthMode;
    KMDWORD CullingMode;
    KMDWORD reserved00;
    KMDWORD ShadingMode;
    KMDWORD SelectModifier;
    KMDWORD bZWriteDisable;
    KMINT32 SRCBlendingMode;
    KMINT32 DSTBlendingMode;
    KMDWORD bSRCSel;
    KMDWORD bDSTSel;
    KMDWORD FogMode;
    KMDWORD bUseSpecular;
    KMDWORD bUseAlpha;
    KMDWORD bIgnoreTextureAlpha;
    KMDWORD ClampUV;
    KMDWORD FlipUV;
    KMDWORD FilterMode;
    KMDWORD bSuperSample;
    KMDWORD MipMapAdjust;
    KMDWORD TextureShadingMode;
    KMDWORD bColorClamp;
    KMDWORD PaletteBank;
    KMSURFACEDESC *pTextureSurfaceDesc;
    KMFLOAT colors[8];
    KMDWORD GLOBALPARAMBUFFER;
    KMDWORD ISPPARAMBUFFER;
    KMDWORD TSPPARAMBUFFER;
    KMDWORD TexturePARAMBUFFER;
    KMDWORD ModifierInstruction;
    KMFLOAT reserved01[4];
    KMDWORD bDCalcExact;
    KMDWORD StripLength;
    KMDWORD UserClipMode;
} KMVERTEXCONTEXT;

int kamui_process_vertex_render_state(KMVERTEXCONTEXT *ctx)
{
    KMDWORD param_codes[3] = {4, 4, 5};
    KMDWORD blend_codes[12] = {255, 255, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0};
    KMDWORD shading_codes[4] = {0, 2, 8, 10};
    KMDWORD header_sizes[64] = {
        0, 0, 0, 0, 1, 2, 0, 0, 3, 3, 255, 255, 4, 4, 3, 3,
        6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
        5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};
    {
        KMDWORD state;
        KMDWORD isp;
        KMDWORD tsp;
        KMDWORD tex;
        KMDWORD global;
        KMDWORD value;
        KMDWORD format;
        KMSURFACEDESC *desc;
        KMDWORD work;

        state = ctx->RenderState;
    isp = ctx->ISPPARAMBUFFER;
    tsp = ctx->TSPPARAMBUFFER;
    tex = ctx->TexturePARAMBUFFER;
    global = ctx->GLOBALPARAMBUFFER;

    if (state & 0x2) {
        work = (ctx->CullingMode & 3) << 27;
        isp = (isp & 0xe7ffffff) | work;
    }
    if (ctx->ParamType != 1) {
        if (state & 0x1) {
            value = (ctx->DepthMode & 7) << 29;
            isp = (isp & 0x1fffffff) | value;
        }
        if (state & 0x20) {
            value = (ctx->bZWriteDisable & 1) << 26;
            isp = (isp & 0xfbffffff) | value;
        }
        if (state & 0x04000000) {
            value = (ctx->bDCalcExact & 1) << 20;
            isp = (isp & 0xffefffff) | value;
        }
    } else {
        value = ctx->ModifierInstruction & 0xe0000000;
        isp = (isp & 0x1fffffff) | value;
    }

    if (state & 0x40) {
        if (ctx->SRCBlendingMode > 1) {
            value = blend_codes[ctx->SRCBlendingMode] << 29;
            tsp = (tsp & 0x1fffffff) | value;
        } else if (ctx->SRCBlendingMode == 0) {
            value = 0xb0000000;
            tsp = value | (tsp & 0x03ffffff);
        } else {
            value = 0x94000000;
            tsp = value | (tsp & 0x03ffffff);
        }
    }
    if (state & 0x80) {
        if (ctx->DSTBlendingMode > 1) {
            value = blend_codes[ctx->DSTBlendingMode] << 26;
            tsp = (tsp & 0xe3ffffff) | value;
        } else if (ctx->DSTBlendingMode == 0) {
            value = 0xb0000000;
            tsp = value | (tsp & 0x03ffffff);
        } else {
            value = 0x94000000;
            tsp = value | (tsp & 0x03ffffff);
        }
    }
    if (state & 0x01000000) {
        value = (ctx->bSRCSel & 1) << 25;
        tsp = (tsp & 0xfdffffff) | value;
    }
    if (state & 0x02000000) {
        value = (ctx->bDSTSel & 1) << 24;
        tsp = (tsp & 0xfeffffff) | value;
    }
    if (state & 0x100) {
        value = (ctx->FogMode & 3) << 22;
        tsp = (tsp & 0xff3fffff) | value;
    }
    if (state & 0x40000) {
        value = (ctx->bColorClamp & 1) << 21;
        tsp = (tsp & 0xffdfffff) | value;
    }
    if (state & 0x400) {
        value = (ctx->bUseAlpha & 1) << 20;
        tsp = (tsp & 0xffefffff) | value;
    }
    if (state & 0x800) {
        value = (ctx->bIgnoreTextureAlpha & 1) << 19;
        tsp = (tsp & 0xfff7ffff) | value;
    }
    if (state & 0x2000) {
        value = (ctx->FlipUV & 3) << 17;
        tsp = (tsp & 0xfff9ffff) | value;
    }
    if (state & 0x1000) {
        value = (ctx->ClampUV & 3) << 15;
        tsp = (tsp & 0xfffe7fff) | value;
    }
    if (state & 0x4000) {
        value = (ctx->FilterMode & 3) << 13;
        tsp = (tsp & 0xffff9fff) | value;
    }
    if (state & 0x8000) {
        value = (ctx->bSuperSample & 1) << 12;
        tsp = (tsp & 0xffffefff) | value;
    }
    if (state & 0x10000) {
        value = (ctx->MipMapAdjust & 15) << 8;
        if (value == 0) {
            value = 0x400;
        }
        tsp = (tsp & 0xfffff0ff) | value;
    }
    if (state & 0x20000) {
        value = (ctx->TextureShadingMode & 3) << 6;
        tsp = (tsp & 0xffffff3f) | value;
    }
    if ((ctx->ShadingMode & 2) && ctx->pTextureSurfaceDesc) {
        value = ctx->pTextureSurfaceDesc->flags & 63;
        tsp = (tsp & 0xffffffc0) | value;
    }
    if ((ctx->ShadingMode & 2) && ctx->pTextureSurfaceDesc) {
        value = ((format = (desc = ctx->pTextureSurfaceDesc)->flags) | desc->format) & 0xffe00000;
        tex = (tex & 0x001fffff) | value;
        if (format == 0x8000) {
            value = (ctx->PaletteBank & 63) << 21;
            tex = (tex & 0xf81fffff) | value;
        }
        value = (ctx->pTextureSurfaceDesc->surface >> 3) & 0x001fffff;
        tex = (tex & 0xffe00000) | value;
    }

    if (state & 0x100000) {
        value = param_codes[ctx->ParamType & 3] << 29;
        global = (global & 0x1fffffff) | value;
    }
    if (state & 0x200000) {
        value = (ctx->ListType & 7) << 24;
        global = (global & 0xf8ffffff) | value;
    }
    global = global | 0x008c0000;
    if (state & 0x10000000) {
        value = (ctx->UserClipMode & 3) << 16;
        global = (global & 0xff7cffff) | value | 0x00800000;
    }
    if ((ctx->ModifierInstruction & 0x60000000) && (ctx->ListType & 1)) {
        global = (global & 0xffffff3f) | 0x40;
    } else {
        global = global & 0xffffff3f;
    }
    if (state & 0x10) {
        if (ctx->SelectModifier & 1) {
            value = ((ctx->SelectModifier & 1) << 7) | 0x40;
            global = (global & 0xffffff3f) | value;
        } else {
            global = global & 0xffffff3f;
        }
    }
    if (state & 0x400000) {
        value = (ctx->ColorType & 3) << 4;
        global = (global & 0xffffffcf) | value;
    }
    if (state & 0x8) {
        value = shading_codes[ctx->ShadingMode & 3];
        global = (global & 0xfffffff5) | value;
    }
    if (state & 0x200) {
        value = (ctx->bUseSpecular & 1) << 2;
        global = (global & 0xfffffffb) | value;
    }
    if (state & 0x00800000) {
        work = ctx->UVFormat;
        work &= 1;
        global = (global & 0xfffffffe) | work;
    }

    work = ((global & 0x20000000) >> 24) | ((global & 0x01000000) >> 20) |
           ((global & 0x70) >> 3) | ((global & 0x4) >> 2);
    work = header_sizes[work];
    work += 8;
    global &= 0xffff80ff;
    work = (1 << work) | global;
    ctx->ISPPARAMBUFFER = isp;
    ctx->TSPPARAMBUFFER = tsp;
    ctx->TexturePARAMBUFFER = tex;
    ctx->GLOBALPARAMBUFFER = work;
    }
    return 0;
}
