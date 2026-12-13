/* @unit 0c2b8860-0c2b8a40 @fill 00:0009 @poolalign 32 -extra=a=800 */
typedef struct {
    float unused, x, y, z, u, v;
    float spare[2];
    float diffuse[4];
    float offset_a, offset_r, offset_g, offset_b;
} BackgroundVertex;

typedef struct {
    float x, y, z, u, v;
    unsigned int diffuse, offset;
} PackedBackgroundVertex;

typedef struct {
    unsigned int header[4];
    PackedBackgroundVertex vertices[3];
} BackgroundPacket;

extern int kamui_pack_background_polygon(BackgroundPacket *);

#define CHANNEL(v) (((unsigned int)((v) * 255.0f)) & 255u)

void kamui_submit_float_argb_triangle(unsigned int *header, BackgroundVertex *a,
                 BackgroundVertex *b, BackgroundVertex *c)
{
    BackgroundPacket packet;
    BackgroundVertex *vertices[3];
    BackgroundVertex **list;
    BackgroundVertex **source;
    int i;
    *(list = &vertices[0]) = a;
    vertices[1] = b;
    vertices[2] = c;
    packet.header[0] = header[0];
    packet.header[1] = header[1];
    packet.header[2] = header[2];
    packet.header[3] = header[3];

    source = &(list)[0];
    i = 0;
    for (; i < 3; ++i) {
        packet.vertices[i].x = (*source)->x;
        packet.vertices[i].y = (*source)->y;
        packet.vertices[i].z = (*source)->z;
        packet.vertices[i].u = (*source)->u;
        packet.vertices[i].v = (*source)->v;
        {
            const float *v = (const float *)*source;
            packet.vertices[i].diffuse = (CHANNEL(v[8]) << 24) |
                (CHANNEL(v[9]) << 16) | (CHANNEL(v[10]) << 8) | CHANNEL(v[11]);
        }
        {
            BackgroundVertex *v = *source++;
            packet.vertices[i].offset = (CHANNEL(v->offset_a) << 24) |
                (CHANNEL(v->offset_r) << 16) |
                (CHANNEL(v->offset_g) << 8) | CHANNEL(v->offset_b);
        }
    }
    kamui_pack_background_polygon(&packet);
}
