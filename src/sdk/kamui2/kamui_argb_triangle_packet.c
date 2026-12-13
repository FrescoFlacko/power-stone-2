/* @unit 0c2b8520-0c2b8640 @fill 00:0009 @poolalign 32 */
typedef unsigned int U32;
#define CHANNEL(v) (((U32)((v) * 255.0f)) & 255u)
#define ARGB(p) ((CHANNEL((p)[0]) << 24) | (CHANNEL((p)[1]) << 16) | \
                 (CHANNEL((p)[2]) << 8) | CHANNEL((p)[3]))
extern int kamui_pack_background_polygon(U32 *);
typedef struct { float x, y, z; U32 reserved[2]; U32 argb; U32 pad; } KamuiPacketVertex;
typedef struct { U32 header[4]; KamuiPacketVertex v[3]; } KamuiPacket;

/* Kamui: build a three-vertex polygon packet (header, then x/y/z and packed ARGB per vertex) and submit it. */
void kamui_submit_argb_triangle_packet(U32 *header, float *a, float *b, float *c)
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
        float *v;
        ((KamuiPacketVertex *)((char *)packet.v + offset))->x = (*vp)[1];
        ((KamuiPacketVertex *)((char *)packet.v + offset))->y = (*vp)[2];
        ((KamuiPacketVertex *)((char *)packet.v + offset))->z = (*vp)[3];
        v = *vp++;
        ((KamuiPacketVertex *)((char *)packet.v + offset))->argb = ARGB(v + 4);
    }
    kamui_pack_background_polygon((U32 *)&packet);
}
