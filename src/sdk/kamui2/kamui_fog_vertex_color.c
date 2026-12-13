/* @unit 0c2b5b80-0c2b5bc0 @fill 00 @poolalign 32 */
typedef struct { unsigned int color; } PackedColor;
extern PackedColor km_fog_vertex_color;
extern volatile unsigned int km_fog_flags;
/* manual: Packed color and update flags preserve the original memory access order. */
int kmSetFogVertexColor(PackedColor color)
{
    km_fog_vertex_color = color;
    km_fog_flags |= 0;
    return 0;
}
