/* @unit 0c2b8420-0c2b8510 @fill 00 @poolalign 32 */
typedef unsigned int U32;
typedef struct { float unused0,x,y,z; U32 unused[2], argb; } Vertex;
typedef struct { U32 flags, reserved, updates[2]; float depth; } BackgroundState;
typedef int (*PacketBuilder)(U32 *, const Vertex *, const Vertex *, const Vertex *);
extern PacketBuilder kamui_background_builders[];
extern BackgroundState km_pending_render_state;
extern U32 km_background_packet[];
extern int kamui_pack_background_polygon(U32 *);

int kmSetBackGroundPlane(const Vertex **vertices, int format)
{
    unsigned int i; int result;
    const Vertex **v;
    int flag = 1;
    km_pending_render_state.flags |= flag;
    v = vertices;
    km_pending_render_state.depth = v[0]->z;
    result = kamui_background_builders[format](km_background_packet, v[0], v[1], v[2]);
    for (i = 0; i < sizeof(km_pending_render_state.updates); i += 4)
        *(unsigned int *)((char *)km_pending_render_state.updates + i) |= flag;
    km_pending_render_state.flags &= ~flag;
    return result;
}

typedef struct { float x,y,z; U32 unused[2], argb, pad; } KamuiPacketVertex;
typedef struct { U32 header[4]; KamuiPacketVertex v[3]; } KamuiPacket;

void kamui_submit_packed_background(U32 *header, const Vertex *a, const Vertex *b, const Vertex *c)
{
    KamuiPacket packet;
    const Vertex *vertex[3];
    const Vertex **list;
    const Vertex **vp;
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
        ((KamuiPacketVertex *)((char *)packet.v + offset))->x = (*vp)->x;
        ((KamuiPacketVertex *)((char *)packet.v + offset))->y = (*vp)->y;
        ((KamuiPacketVertex *)((char *)packet.v + offset))->z = (*vp)->z;
        ((KamuiPacketVertex *)((char *)packet.v + offset))->argb = (*vp++)->argb;
    }
    kamui_pack_background_polygon((U32 *)&packet);
}
