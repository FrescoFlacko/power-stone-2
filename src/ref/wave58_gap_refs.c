/* Behavior references for SH-4 entries recovered from the Wave 58 inventory gaps. */

typedef struct {
    unsigned char prefix[44];
    unsigned char enabled_rates;
    unsigned char reserved[27];
    unsigned char modem_class;
    unsigned char reserved2[35];
    unsigned char rate_status;
} ModemRateState;

#define PALETTE_RELEASE_DISABLED (*(const unsigned int *)0x0c2a6078)
#define PALETTE_COUNT (*(const short *)0x0c8b85c4)
#define NETWORK_CONFIG_ACTIVE (*(const unsigned int *)0x0c8a6f8c)
#define MODEM_RATE_STATE (*(const ModemRateState * const *)0x0c8d25f0)
#define MODEM_RATES ((const unsigned short *)0x0c8d262c)
#define MODEM_FLAGS (*(unsigned char *)0x0c8d67ba)
#define MODEM_STATUS (*(const unsigned char *)0x0c8d6793)
#define MODEM_LINE_FLAGS (*(const unsigned char *)0x0c8d6795)
#define MODEM_RX_PENDING (*(unsigned char *)0x0c8e00ba)
#define MODEM_TX_PENDING (*(unsigned char *)0x0c8e00bb)

extern float math_signed_sqrt(float value);
extern float math_cos_angle16(unsigned int angle);
extern void render_palette_release(int index);
extern int network_channel_table_close_all(void);
extern void modem_cmd_resp_to_host(int event);
extern void modem_session_reset(void);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_st_ext(float (*)[4]);

extern void settings_sync_noop(void);

extern float math_fraction(float value);

extern float math_inverse_signed_sqrt(float value);

extern float math_round_up_magnitude(float value);

extern float math_sec_angle16(unsigned int raw_angle);

extern void matrix_add_to_current_bank(const float (*increment)[4]);

extern void matrix_state_noop(void);

void vector3_scale(float *output, const float *vector, float scale)
{
    float x = vector[0];
    float y = vector[1];
    float z = vector[2];

    output[0] = x * scale;
    output[1] = y * scale;
    output[2] = z * scale;
}

extern void matrix_load_projected_basis_rows(const float (*input)[4]);

extern void render_palette_slot_release(int index);

extern void network_subsystem_shutdown(void);

extern void lcd_initialize_stub(void);

void shinobi_int_enable_int(unsigned int mask)
{
    _builtin_set_cr((_builtin_get_cr() & 0xefffff0fu) | (mask << 4));
}

extern void interrupt_chain_noop(void);

extern int modem_dp_test_tone_detector(unsigned short rate);

extern void modem_cmd_stop_link(void);
