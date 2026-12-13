/* @unit 0c17ecc0-0c17ed00 @fill 00 */
extern int matrix_multiply_current(int);
extern float matrix_compose_packed_columns(int);
extern int matrix_push_and_load(int);
extern int matrix_multiply_by_previous_entry(void);
extern unsigned char matrix_saved_context[];
typedef struct {
    int reserved[2];
    int context;
} ABI_render_setup_second_View;
extern int render_setup_second[];
#define render_setup_second ((ABI_render_setup_second_View *)render_setup_second)
float matrix_compose_saved_context(void)
{
    matrix_push_and_load(0);
    return matrix_compose_packed_columns((int)matrix_saved_context);
}
int matrix_push_saved_view_context(void)
{
    matrix_push_and_load((int)matrix_saved_context);
    matrix_multiply_current(render_setup_second[0].context);
    return matrix_multiply_by_previous_entry();
}
