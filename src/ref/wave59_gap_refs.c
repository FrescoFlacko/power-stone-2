/* Behavior references for SH-4 entries recovered from Wave 59 inventory gaps. */

extern void _builtin_st_ext(float (*)[4]);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_ftrv(float *, float *);
extern float _builtin_fipr(float *, float *);
extern float _builtin_fsrra(float);
extern void network_buffer_zero_bytes(unsigned char *output, int count);

extern void matrix_invert_orthonormal_current_bank(void);

float *matrix_store_current_3x3(float *output)
{
    float matrix[4][4];
    int column;
    int row;

    if (output == 0)
        return 0;
    _builtin_st_ext(matrix);
    for (column = 0; column < 3; ++column)
        for (row = 0; row < 3; ++row)
            output[3 * column + row] = matrix[column][row];
    return output;
}

extern void matrix_load_upper_3x3_bank(const float (*basis)[3]);

extern void matrix_load_padded_3x3_bank(const float (*basis)[4]);

extern void matrix_load_affine_4x3_bank(const float (*input)[3]);

extern void matrix_invert_rigid_current_bank(void);

extern void matrix_rotate_yz_by_angle(int angle);

extern void matrix_compose_view_work_banks(void);

extern void render_viewport_pool_noop(void);

extern void render_dispatch_primary_noop(void);

extern void render_dispatch_secondary_noop(void);

extern void network_buffer_copy_or_zero_bits(unsigned char *output, const unsigned char *input, int bits);

extern void request_command_padding_noop(void);

extern int modem_dtmf_is_valid_digit(unsigned char character);

extern int ascii_is_upper_hex_digit(unsigned char character);
