/* Graphics configuration, debug text packets, and matrix construction. */
#define W(a) (*(unsigned int *)(a))
#define I(a) (*(int *)(a))
#define H(a) (*(short *)(a))
#define F(a) (*(float *)(a))

extern void _builtin_prefetch(void *);
extern float _builtin_fabsf(float);
int kamui_display_pass_buffer_layout(unsigned int, unsigned int, unsigned int, unsigned int,
                  unsigned int, unsigned int);
int kmSetSystemConfiguration(void *);
void texture_default_surface_create(void);
void render_init_background_context(void *);
void render_init_scene_context(void *);
void render_viewport_set_rect(float, float, float, float);
int kamui_stage_culling_value(float);
void kamui_set_wait_vsync_count(unsigned int);
void kamui_set_region_clipping(int, int, int, int);
void render_scissor_flush_pending(void);
int kamui_render_rect(int);
int kamui_render(int);
float *matrix_store_current(float *);
void matrix_load_scalar_bank(float *);
float vector3_cross_product(float *, float *, float *);
float vector3_normalize_and_get_length(float *);
void matrix_multiply_current(float *);
void matrix_translate_by_negated_vector(float *);
float vector3_dot_product(float *, float *);
float matrix_lu_decompose_pivoted(float *, signed char *);

/* manual: retain the six configuration arguments, deferred setup, and assertion trap. */
extern int kamui_display_pass_budget_commit(unsigned int index, unsigned int a, unsigned int b,
                 unsigned int c, unsigned int d, unsigned int e);

/* manual: tile bounds depend on video scan mode and the pending clip state. */
extern int kamui_display_render_flip(int mode);

/* manual: two sprite orientations use signed glyph indices and distinct packed UV words. */
extern unsigned int *debug_text_emit_glyph_packet(int x, int y, signed char glyph, unsigned int *packet);

/* manual: spaces and line controls advance the cursor without emitting glyph packets. */
extern void debug_text_draw_string(signed char *text);

/* manual: cross products and normalizations fill local basis vectors before matrix upload. */
extern void matrix_build_reverse_view_basis(float *eye, float *target, float *up);

/* manual: scaled partial pivoting records row order while factoring the matrix in place. */
float matrix_lu_decompose_pivoted(float *matrix, signed char *order)
{
    float *supplied = matrix;
    float scale[4], determinant = 0.0f;
    int row, col, k, best;
    if (!matrix) matrix = matrix_store_current(0);
    for (row = 0; row < 4; ++row) {
        float largest = 0.0f;
        order[row] = row;
        for (col = 0; col < 4; ++col) {
            float value = _builtin_fabsf(matrix[row * 4 + col]);
            if (value > largest) largest = value;
        }
        if (largest == 0.0f) return determinant;
        scale[row] = 1.0f / largest;
    }
    determinant = 1.0f;
    for (col = 0; col < 4; ++col) {
        float largest = -1.0f, pivot;
        for (row = col; row < 4; ++row) {
            float value = _builtin_fabsf(matrix[order[row] * 4 + col]) * scale[order[row]];
            if (value > largest) { best = row; largest = value; }
        }
        row = order[best];
        if (best != col) {
            order[best] = order[col]; order[col] = row;
            determinant = -determinant;
        }
        pivot = matrix[row * 4 + col];
        determinant *= pivot;
        if (pivot == 0.0f) return determinant;
        for (k = col + 1; k < 4; ++k) {
            float multiplier = matrix[order[k] * 4 + col] / pivot;
            matrix[order[k] * 4 + col] = multiplier;
            for (best = col + 1; best < 4; ++best)
                matrix[order[k] * 4 + best] -= multiplier * matrix[row * 4 + best];
        }
    }
    if (!supplied) matrix_load_scalar_bank(matrix);
    return determinant;
}

/* manual: construct the reflection matrix with the original multiply and negate order. */
void matrix_mirror_about_plane(float *plane)
{
    float matrix[16], value, twice_dot;
    value = -(plane[3] * plane[3] * 2.0f); matrix[0] = value + 1.0f;
    value = -(plane[4] * plane[4] * 2.0f); matrix[5] = value + 1.0f;
    value = -(plane[5] * plane[5] * 2.0f); matrix[10] = value + 1.0f;
    value = -(plane[3] * plane[4] * 2.0f); matrix[4] = value; matrix[1] = value;
    value = -(plane[3] * plane[5] * 2.0f); matrix[8] = value; matrix[2] = value;
    value = -(plane[4] * plane[5] * 2.0f); matrix[9] = value; matrix[6] = value;
    twice_dot = vector3_dot_product(plane, plane + 3);
    twice_dot += twice_dot;
    matrix[12] = twice_dot * plane[3];
    matrix[13] = twice_dot * plane[4];
    matrix[14] = twice_dot * plane[5];
    matrix[3] = 0.0f; matrix[7] = 0.0f; matrix[11] = 0.0f; matrix[15] = 1.0f;
    matrix_multiply_current(matrix);
}
