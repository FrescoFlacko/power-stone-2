typedef struct { unsigned int color; } RenderColor;
typedef struct { int x0, y0, x1, y1; } KMRECT;
typedef struct {
    unsigned char pad[0x94];
    unsigned int flags;
} RenderCtx;

extern int kmSetFogVertexColor(RenderColor);
extern int kmSetFogTable(void *);
extern int kamui_stage_culling_value(int);
extern int kmSetBorderColor(RenderColor);
extern int kmSetUserClipping(void *, int, int, KMRECT *);

extern RenderCtx *render_strip_context;
extern unsigned int render_fog_mode_bits[];
extern int *render_list_counters;
extern int render_list_counter_snapshot[];
extern int display_render_list;
extern unsigned int *render_user_clip_word;

extern void render_set_fog_vertex_color(unsigned int color);

void render_set_fog_table(void *table)
{
    kmSetFogTable(table);
}

void render_set_fog_mode(int index)
{
    unsigned int f = render_strip_context->flags;
    render_strip_context->flags = render_fog_mode_bits[index] | (f & 0xE7FFFFFF);
}

void render_set_culling_value(int value)
{
    kamui_stage_culling_value(value);
}

extern void render_set_border_color(int color);

extern void render_snapshot_list_counters(void);

extern void render_diff_list_counters(int *delta);

extern void render_apply_user_clipping(int x0, int y0, int x1, int y1, register int mask);
