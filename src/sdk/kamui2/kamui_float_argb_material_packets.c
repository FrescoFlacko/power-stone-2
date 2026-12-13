/* @unit 0c2b8a40-0c2b8e68 @fill 00 @poolalign 32 -extra=a=800 */
typedef unsigned int u32;
typedef struct {
    u32 control;
    float x, y, z;
    union { u32 packed_uv; float u; } tex;
    float v;
    float diffuse, specular;
    float rgba[4], offset[4];
} InputVertex;
typedef struct {
    float x, y, z;
    union { u32 packed_uv; float u; } tex;
    float v;
    u32 color, offset;
} OutputVertex;
typedef struct { u32 header[4]; OutputVertex vertices[3]; } Triangle;
#define OUT(p, n) ((OutputVertex *)((char *)(p)->vertices + (n)))
extern int kamui_pack_background_polygon(void *parameters);
#define FLOAT_COLOR(c) ((((u32)((c)[0] * 255.0f) & 255) << 24) | \
                        (((u32)((c)[1] * 255.0f) & 255) << 16) | \
                        (((u32)((c)[2] * 255.0f) & 255) << 8) | \
                         ((u32)((c)[3] * 255.0f) & 255))
#define SHADE_COLOR(c, s) (((c) & 0xff000000) | \
    (((u32)(int)((float)(((c) >> 16) & 255) * (s)) & 255) << 16) | \
    (((u32)(int)((float)(((c) >> 8) & 255) * (s)) & 255) << 8) | \
     ((u32)(int)((float)((c) & 255) * (s)) & 255))

void kamui_submit_packed_uv_float_argb(const u32 *header, const InputVertex *a, const InputVertex *b, const InputVertex *c) {
    Triangle triangle;
    const InputVertex *vertices[3];
    unsigned int offset;
    const InputVertex **list, **vp;
    *(list = &vertices[0]) = a;
    vertices[1] = b;
    vertices[2] = c;
    triangle.header[0] = header[0];
    triangle.header[1] = header[1];
    triangle.header[2] = header[2];
    triangle.header[3] = header[3];
    vp = &list[0];
    for (offset = 0; offset < 84; offset += 28) {
        const float *in;
        OUT(&triangle, offset)->x = (*vp)->x;
        OUT(&triangle, offset)->y = (*vp)->y;
        OUT(&triangle, offset)->z = (*vp)->z;
        OUT(&triangle, offset)->tex.packed_uv = (*vp)->tex.packed_uv;
        in = (const float *)*vp;
        OUT(&triangle, offset)->color = ((((((u32) (in[8] * 255.0f)) & 255) << 24) | ((((u32) (in[9] * 255.0f)) & 255) << 16)) | ((((u32) (in[10] * 255.0f)) & 255) << 8)) | (((u32) (in[11] * 255.0f)) & 255);
        in = (const float *)*vp++;
        OUT(&triangle, offset)->offset = ((((((u32) (in[12] * 255.0f)) & 255) << 24) | ((((u32) (in[13] * 255.0f)) & 255) << 16)) | ((((u32) (in[14] * 255.0f)) & 255) << 8)) | (((u32) (in[15] * 255.0f)) & 255);
    }
    kamui_pack_background_polygon(&triangle);
}

typedef unsigned char u8;
typedef union { struct { u8 b, g, r, a; } bytes; u32 word; } KamuiColor;
extern const KamuiColor km_material_color[2];

void kamui_submit_full_uv_material_shading(const u32 *header, const InputVertex *a, const InputVertex *b, const InputVertex *c) {
    Triangle triangle;
    const InputVertex *vertices[3];
    unsigned int offset;
    KamuiColor words[2];
    KamuiColor *bc, *oc;
    const KamuiColor *m0, *m1;
    const InputVertex **list, **vp;
    *(list = &vertices[0]) = a;
    vertices[1] = b;
    vertices[2] = c;
    triangle.header[0] = header[0];
    triangle.header[1] = header[1];
    triangle.header[2] = header[2];
    triangle.header[3] = header[3];
    offset = 0;
    vp = &list[0];
    m0 = &km_material_color[0];
    m1 = m0 + 1;
    oc = &words[0];
    bc = &words[1];
    for (; offset < 84; offset += 28) {
        OUT(&triangle, offset)->x = (*vp)->x;
        OUT(&triangle, offset)->y = (*vp)->y;
        OUT(&triangle, offset)->z = (*vp)->z;
        OUT(&triangle, offset)->tex.u = (*vp)->tex.u;
        OUT(&triangle, offset)->v = (*vp)->v;
        bc->bytes.a = m0->bytes.a;
        bc->bytes.r = (u8)(m0->bytes.r * (*vp)->diffuse);
        bc->bytes.g = (u8)(m0->bytes.g * (*vp)->diffuse);
        bc->bytes.b = (u8)(m0->bytes.b * (*vp)->diffuse);
        oc->bytes.a = m1->bytes.a;
        oc->bytes.r = (u8)(m1->bytes.r * (*vp)->specular);
        oc->bytes.g = (u8)(m1->bytes.g * (*vp)->specular);
        oc->bytes.b = (u8)(m1->bytes.b * (*vp)->specular);
        ++vp;
        OUT(&triangle, offset)->color = bc->word;
        OUT(&triangle, offset)->offset = oc->word;
    }
    kamui_pack_background_polygon(&triangle);
}

void kamui_submit_packed_uv_material_shading(const u32 *header, const InputVertex *a, const InputVertex *b, const InputVertex *c) {
    Triangle triangle;
    const InputVertex *vertices[3];
    unsigned int offset;
    KamuiColor words[2];
    KamuiColor *bc, *oc;
    const KamuiColor *m0, *m1;
    const InputVertex **list, **vp;
    *(list = &vertices[0]) = a;
    vertices[1] = b;
    vertices[2] = c;
    triangle.header[0] = header[0];
    triangle.header[1] = header[1];
    triangle.header[2] = header[2];
    triangle.header[3] = header[3];
    vp = &list[0];
    m0 = &km_material_color[0];
    m1 = m0 + 1;
    offset = 0;
    oc = &words[0];
    bc = &words[1];
    for (; offset < 84; offset += 28) {
        OUT(&triangle, offset)->x = (*vp)->x;
        OUT(&triangle, offset)->y = (*vp)->y;
        OUT(&triangle, offset)->z = (*vp)->z;
        OUT(&triangle, offset)->tex.packed_uv = (*vp)->tex.packed_uv;
        bc->bytes.a = m0->bytes.a;
        bc->bytes.r = (u8)(m0->bytes.r * (*vp)->diffuse);
        bc->bytes.g = (u8)(m0->bytes.g * (*vp)->diffuse);
        bc->bytes.b = (u8)(m0->bytes.b * (*vp)->diffuse);
        oc->bytes.a = m1->bytes.a;
        oc->bytes.r = (u8)(m1->bytes.r * (*vp)->specular);
        oc->bytes.g = (u8)(m1->bytes.g * (*vp)->specular);
        oc->bytes.b = (u8)(m1->bytes.b * (*vp)->specular);
        ++vp;
        OUT(&triangle, offset)->color = bc->word;
        OUT(&triangle, offset)->offset = oc->word;
    }
    kamui_pack_background_polygon(&triangle);
}
