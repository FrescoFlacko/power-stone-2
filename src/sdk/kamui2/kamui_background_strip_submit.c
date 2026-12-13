/* @unit 0c2b80a0-0c2b82e0 @fill 00:0009 @poolalign 32 -extra=a=800 -noloop */
typedef unsigned int U32;
#define CHANNEL(v) (((U32)((v) * 255.0f)) & 255u)
#define ARGB(a, r, g, b) ((CHANNEL(a) << 24) | (CHANNEL(r) << 16) | (CHANNEL(g) << 8) | CHANNEL(b))
typedef int (*BackgroundBuilder)(U32 *, void *, void *, void *);
typedef struct { U32 head[4]; U32 base, offset; } StripHead;
extern U32 km_background_packet[];
typedef struct { U32 flags; U32 pad; U32 dirty[2]; float depth; } PendingState;
extern PendingState km_pending_render_state;
typedef struct { U32 head; float x, y, z; } Vertex;
extern BackgroundBuilder kamui_background_builders[];

/* Kamui: copies the strip head's words into the background packet, packs its float colours to ARGB
   for the colour vertex types and builds the three background vertices with the type's builder.
   The first parameter's register is reused as the colour pointer, so the strip head is copied first. */
int kamui_set_background_strip(float *color, unsigned int type, void *v1, void *v2, void *v3)
{
    StripHead *strip;
    int result;
    U32 i;
    km_background_packet[0] = (strip = (StripHead *)color, strip->head[0] & ~0xc0u);
    km_background_packet[1] = strip->head[1];
    km_background_packet[2] = strip->head[2];
    km_background_packet[3] = strip->head[3];
    if (type == 7 || type == 8 || type == 2 || type == 10 || type == 13 || type == 14) {
        if ((km_background_packet[0] & 0x30) == 0x20) {
            if ((km_background_packet[0] & 4) || type == 10) {
                color = (float *)((U32 *)strip + 8);
                km_background_packet[5] = ARGB(color[4], color[5], color[6], color[7]);
            } else {
                color = (float *)((U32 *)strip + 4);
            }
            km_background_packet[4] = ARGB(color[0], color[1], color[2], color[3]);
        } else {
            km_background_packet[4] = 0xffffffff;
            km_background_packet[5] = 0xffffffff;
        }
    }
    if (type == 15 || type == 16) {
        km_background_packet[4] = strip->base;
        km_background_packet[5] = strip->offset;
    }
    km_pending_render_state.flags |= 1;
    km_pending_render_state.depth = ((Vertex *)v1)->z;
    result = kamui_background_builders[type]((U32 *)strip, v1, v2, v3);
    for (i = 0; i < 8; i += 4)
        *(U32 *)((char *)km_pending_render_state.dirty + i) |= 1;
    km_pending_render_state.flags &= ~1u;
    return result;
}
