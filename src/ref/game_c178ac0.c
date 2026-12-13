/* Matrix and display setup helpers. Addresses retained pending global naming. */
#define F(a) (*(float *)(a))
#define I(a) (*(int *)(a))
#define S(a) (*(short *)(a))
float vector3_dot_product(float *, float *);
void matrix_multiply_current(float *);
void matrix_translate_by_vector(float *);

/* manual: constructs the homogeneous orthogonal projection matrix from a plane. */
void matrix_project_onto_plane(float *plane)
{
    float m[16], dot;
    m[0] = 1.0f - plane[3] * plane[3];
    m[5] = 1.0f - plane[4] * plane[4];
    m[10] = 1.0f - plane[5] * plane[5];
    m[4] = m[1] = -(plane[3] * plane[4]);
    m[8] = m[2] = -(plane[3] * plane[5]);
    m[9] = m[6] = -(plane[4] * plane[5]);
    dot = vector3_dot_product(plane, plane + 3);
    m[12] = dot * plane[3];
    m[13] = dot * plane[4];
    m[14] = dot * plane[5];
    m[3] = m[7] = m[11] = 0.0f;
    m[15] = 1.0f;
    matrix_multiply_current(m);
}

/* manual: projects along the displacement between two points onto a plane. */
void matrix_project_plane_along_ray(float *plane, float *from, float *to)
{
    float d[3], m[16], inverse, scale, dot;
    d[0] = to[0] - from[0];
    d[1] = to[1] - from[1];
    d[2] = to[2] - from[2];
    dot = plane[4] * d[1];
    dot += d[0] * plane[3];
    dot += d[2] * plane[5];
    inverse = 1.0f / dot;
    scale = plane[3] * inverse;
    m[0] = 1.0f - d[0] * scale;
    m[1] = -(d[1] * scale);
    m[2] = -(d[2] * scale);
    scale = plane[4] * inverse;
    m[4] = -(d[0] * scale);
    m[5] = 1.0f - d[1] * scale;
    m[6] = -(d[2] * scale);
    scale = plane[5] * inverse;
    m[8] = -(d[0] * scale);
    m[9] = -(d[1] * scale);
    m[10] = 1.0f - d[2] * scale;
    scale = vector3_dot_product(plane, plane + 3) * inverse;
    m[12] = d[0] * scale;
    m[13] = d[1] * scale;
    m[14] = d[2] * scale;
    m[3] = m[7] = m[11] = 0.0f;
    m[15] = 1.0f;
    matrix_multiply_current(m);
    matrix_translate_by_vector(from);
}
float math_tan_angle16(int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int math_atan_angle16(float);
void render_projection_load_matrix(void);

/* The scale and depth state shared by the four perspective constructors. */
#define SAVE_SCALES(x,y) \
    F(0x0c2a6138) = 0.0f; F(0x0c2a613c) = 0.0f; \
    F(0x0c2a6108) = (x) * sx * 0.5f; \
    F(0x0c2a610c) = (y) * sy * 0.5f; \
    F(0x0c868a28) = F(0x0c2a6140) * F(0x0c2a6108); \
    F(0x0c868a2c) = F(0x0c2a6144) * F(0x0c2a610c); \
    F(0x0c2a6110) = F(0x0c868a28) > F(0x0c868a2c) ? F(0x0c868a28) : F(0x0c868a2c)
#define SAVE_DEPTH \
    F(0x0c8b85dc) = near_z; F(0x0c8b85e0) = far_z; F(0x0c8b85e4) = 1.0f / near_z; \
    F(0x0c8a6c8c) = near_z; F(0x0c8a6c74) = -near_z; \
    F(0x0c8a6c90) = far_z; F(0x0c8a6c88) = 1.0f / near_z

/* manual: aspect-scaled perspective matrix and the four frustum planes. */
extern void render_projection_set_fov_y_rh(int angle, float aspect, float near_z, float far_z);

/* manual: reciprocal-aspect perspective matrix exchanges the frustum axes. */
extern void render_projection_set_fov_x_rh(int angle, float aspect, float near_z, float far_z);

/* manual: positive-W perspective variant keeps the original depth sign. */
extern void render_projection_set_fov_y_lh(int angle, float aspect, float near_z, float far_z);

/* manual: positive-W perspective with reciprocal aspect and both scale overrides. */
extern void render_projection_set_perspective(int angle, float aspect, float near_z, float far_z);
int kamui_display_pass_end(void);
int kamui_display_render_flip(int);
int kamui_display_scene_end(void);
int kamui_display_scene_begin(void);
int kamui_display_pass_begin(void);
int kamui_set_palext_callback(void *);
int kmSetDisplayMode(int, int, int, int);
int kmSetSystemConfiguration(void *);
void texture_default_surface_create(void);
void render_refresh_background_geometry(int, int, int);
void render_viewport_set_rect(float, float, float, float);

/* manual: display-mode selection preserves scan flags and deferred scene setup. */
extern int kamui_display_mode_configure(int mode, unsigned int flags);

/* manual: lays out a 56-byte graphics list and normalizes its five budgets. */
extern int kamui_display_pass_buffer_layout(unsigned int index, unsigned int a, unsigned int b,
                  unsigned int c, unsigned int d, unsigned int e);
