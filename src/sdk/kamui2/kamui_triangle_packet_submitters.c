/* @unit 0c2b8640-0c2b8848 @fill EE @poolalign 16 */
typedef unsigned int U32;
typedef unsigned char U8;
extern int kamui_pack_background_polygon(U32 *);
typedef struct { float x, y, z, u, v; U32 base, offset; } KamuiPacketVertex;
typedef struct { U32 header[4]; KamuiPacketVertex v[3]; } KamuiPacket;
typedef struct { float x, y, z; U32 uv, reserved, base, offset; } KamuiPackedUVVertex;
typedef struct { U32 header[4]; KamuiPackedUVVertex v[3]; } KamuiPackedUVPacket;
typedef struct { U8 b, g, r, a; } KamuiColor;
extern KamuiColor km_material_color;
#define PACKED(p, o) ((KamuiPackedUVVertex *)((char *)(p)->v + (o)))
#define VERTEX(p, o) ((KamuiPacketVertex *)((char *)(p)->v + (o)))

typedef struct { U32 flag; float x, y, z, u, v, i; } InVert;
void kamui_submit_shaded_triangle_packet(U32 *header, float *a, float *b, float *c)
{
    KamuiPacket packet;
    InVert *vertex[3];
    KamuiColor color;
    InVert **list;
    InVert **vp;
    int i;
    KamuiColor *cp;

    *(list = &vertex[0]) = (InVert *)a;
    vertex[1] = (InVert *)b;
    vertex[2] = (InVert *)c;
    i = 0;
    cp = &color;
    packet.header[0] = header[0];
    packet.header[1] = header[1];
    packet.header[2] = header[2];
    packet.header[3] = header[3];
    vp = &list[0];
    for (; i < 3; i++) {
        packet.v[i].x = (*vp)->x;
        packet.v[i].y = (*vp)->y;
        packet.v[i].z = (*vp)->z;
        cp->a = km_material_color.a;
        cp->r = (U8)(km_material_color.r * (*vp)->i);
        cp->g = (U8)(km_material_color.g * (*vp)->i);
        cp->b = (U8)(km_material_color.b * (*vp)->i);
        vp++;
        packet.v[i].base = *(U32 *)cp;
    }
    kamui_pack_background_polygon((U32 *)&packet);
}

/* Kamui: three-vertex packet with x/y/z/u/v and both colour words copied. */
void kamui_submit_textured_triangle_packet(U32 *header, float *a, float *b, float *c)
{
    KamuiPacket packet;
    float *vertex[3];
    float **list;
    float **vp;
    unsigned int offset;

    *(list = &vertex[0]) = a;
    vertex[1] = b;
    vertex[2] = c;
    packet.header[0] = header[0];
    packet.header[1] = header[1];
    packet.header[2] = header[2];
    packet.header[3] = header[3];
    vp = &list[0];
    for (offset = 0; offset < 84; offset += 28) {
        VERTEX(&packet, offset)->x = (*vp)[1];
        VERTEX(&packet, offset)->y = (*vp)[2];
        VERTEX(&packet, offset)->z = (*vp)[3];
        VERTEX(&packet, offset)->u = (*vp)[4];
        VERTEX(&packet, offset)->v = (*vp)[5];
        VERTEX(&packet, offset)->base = ((U32 *)*vp)[6];
        VERTEX(&packet, offset)->offset = ((U32 *)*vp++)[7];
    }
    kamui_pack_background_polygon((U32 *)&packet);
}

/* Kamui: three-vertex packet with x/y/z, a packed UV word and both colour words copied. */
void kamui_submit_packed_uv_triangle_packet(U32 *header, float *a, float *b, float *c)
{
    KamuiPackedUVPacket packet;
    float *vertex[3];
    float **list;
    float **vp;
    unsigned int offset;

    *(list = &vertex[0]) = a;
    vertex[1] = b;
    vertex[2] = c;
    packet.header[0] = header[0];
    packet.header[1] = header[1];
    packet.header[2] = header[2];
    packet.header[3] = header[3];
    vp = &list[0];
    for (offset = 0; offset < 84; offset += 28) {
        PACKED(&packet, offset)->x = (*vp)[1];
        PACKED(&packet, offset)->y = (*vp)[2];
        PACKED(&packet, offset)->z = (*vp)[3];
        PACKED(&packet, offset)->uv = ((U32 *)*vp)[4];
        PACKED(&packet, offset)->base = ((U32 *)*vp)[6];
        PACKED(&packet, offset)->offset = ((U32 *)*vp++)[7];
    }
    kamui_pack_background_polygon((U32 *)&packet);
}
