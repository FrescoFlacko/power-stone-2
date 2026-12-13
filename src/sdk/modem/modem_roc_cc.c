/* @unit 0c2eadd8-0c2eb414 @fill 00 @shc 5.0r26 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
union dp_byte {
    Uint8 byte;
    Uint8 stride[4];
};
union dp_volume {
    Uint8 byte;
    struct {
        Uint8 level : 2;
        Uint8 : 6;
    } bit;
    Uint8 stride[4];
};
union dp_r02 {
    Uint8 byte;
    struct {
        Uint8 : 1;
        Uint8 tone_c : 1;
        Uint8 self_test : 1;
        Uint8 : 2;
        Uint8 rdl_far_looped : 1;
        Uint8 rdl_asked : 1;
        Uint8 v54pe : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r03 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 : 3;
        Uint8 unk_bit3 : 1;
        Uint8 : 1;
        Uint8 guard : 1;
        Uint8 guard_select : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r04 {
    Uint8 byte;
    struct {
        Uint8 : 3;
        Uint8 fifo : 1;
        Uint8 : 3;
        Uint8 short_train : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r05 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 : 2;
        Uint8 unk_bit4 : 1;
        Uint8 ceq : 1;
        Uint8 : 3;
    } bit;
    Uint8 stride[4];
};
union dp_format {
    Uint8 byte;
    struct {
        Uint8 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 unk_low : 2;
    } bit;
    Uint8 stride[4];
};
union dp_r07 {
    Uint8 byte;
    struct {
        Uint8 rdl_enable : 1;
        Uint8 rdl : 1;
        Uint8 digital_loop : 1;
        Uint8 : 1;
        Uint8 analog_loop : 1;
        Uint8 : 1;
        Uint8 off_hook : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r08 {
    Uint8 byte;
    struct {
        Uint8 async : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 rdl_release : 1;
        Uint8 rdl_grant : 1;
        Uint8 rdl_request : 1;
        Uint8 retrain : 1;
        Uint8 rts : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r09 {
    Uint8 byte;
    struct {
        Uint8 no_answer_tone : 1;
        Uint8 : 1;
        Uint8 dtmf : 1;
        Uint8 originate : 1;
        Uint8 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r0a {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 flag : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 : 2;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_tones {
    Uint8 byte;
    struct {
        Uint8 tone_a : 1;
        Uint8 tone_b : 1;
        Uint8 tone_c : 1;
        Uint8 answer_2100 : 1;
        Uint8 answer_2225 : 1;
        Uint8 : 1;
        Uint8 unk_bit1 : 1;
        Uint8 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r0c {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 rx_waiting : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r0d {
    Uint8 byte;
    struct {
        Uint8 : 2;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 : 1;
        Uint8 tx_room : 1;
        Uint8 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_speed {
    Uint8 byte;
    struct {
        Uint8 retrain : 1;
        Uint8 : 1;
        Uint8 renegotiation : 1;
        Uint8 rate : 5;
    } bit;
    struct {
        Uint8 : 4;
        Uint8 rate : 4;
    } old;
    Uint8 stride[4];
};
union dp_status {
    Uint8 byte;
    struct {
        Uint8 dcd : 1;
        Uint8 unk_bit6 : 1;
        Uint8 cts : 1;
        Uint8 dsr : 1;
        Uint8 ring : 1;
        Uint8 looping : 1;
        Uint8 : 1;
        Uint8 rdl_signal : 1;
    } bit;
    Uint8 stride[4];
};
union dp_tx_level {
    Uint8 byte;
    struct {
        Uint8 attenuation : 4;
        Uint8 : 2;
        Uint8 clock : 2;
    } bit;
    Uint8 stride[4];
};
union dp_r15 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 auto_mode : 1;
        Uint8 renegotiate : 1;
        Uint8 unk_bit1 : 1;
        Uint8 rate_range : 1;
    } bit;
    Uint8 stride[4];
};
union dp_dtmf {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 tone_on : 1;
        Uint8 : 1;
        Uint8 digit_ready : 1;
        Uint8 digit : 4;
    } bit;
    Uint8 stride[4];
};
union dp_ram_control {
    Uint8 byte;
    struct {
        Uint8 busy : 1;
        Uint8 high : 1;
        Uint8 write : 1;
        Uint8 : 1;
        Uint8 address : 4;
    } bit;
    Uint8 stride[4];
};
union dp_irq {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 tx_irq : 1;
        Uint8 : 1;
        Uint8 tx_empty : 1;
        Uint8 rx_irq : 1;
        Uint8 : 1;
        Uint8 rx_full : 1;
    } bit;
    Uint8 stride[4];
};
union dp_control {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 status_irq : 1;
        Uint8 new_status : 1;
        Uint8 unk_bit2 : 1;
        Uint8 : 1;
        Uint8 newc : 1;
    } bit;
    Uint8 stride[4];
};
struct dp_registers {
    union dp_byte rx_data;
    union dp_volume volume;
    union dp_r02 r02;
    union dp_r03 r03;
    union dp_r04 r04;
    union dp_r05 r05;
    union dp_format format;
    union dp_r07 r07;
    union dp_r08 r08;
    union dp_r09 r09;
    union dp_r0a r0a;
    union dp_tones tones;
    union dp_r0c r0c;
    union dp_r0d r0d;
    union dp_speed speed;
    union dp_status status;
    union dp_byte tx_data;
    union dp_byte r11;
    union dp_byte conf;
    union dp_tx_level tx_level;
    union dp_byte abcode;
    union dp_r15 r15;
    union dp_byte r16;
    union dp_byte r17;
    union dp_byte ram_data;
    union dp_byte ram_data_high;
    union dp_byte r1a;
    union dp_dtmf dtmf;
    union dp_byte ram_addr;
    union dp_ram_control ram_control;
    union dp_irq irq;
    union dp_control control;
};
extern volatile struct dp_registers *modem_dp_registers;
extern void modem_init_biquad_cc(Uint16 base, Uint16 b0, Uint16 b1, Uint16 b2, Uint16 a1,
                    Uint16 a2);
extern void modem_init_biquad_parameter_cc(Uint16 detector, Uint16 at_ba0, Uint16 at_aa0,
                              Uint16 at_ab8, Uint16 at_bb8);
extern void modem_init_tonec_cc(void);
extern void newc(void);
extern void modem_target_dp_needs_hook_control(Uint8 on);
struct biquad {
    Uint16 b0, b1, b2, a1, a2;
};
struct tone_filter {
    struct biquad first, second;
    Uint16 scale, gain, threshold;
    Uint16 on_ticks, off_ticks;
};
struct cadence_tracker {
    char tone, measuring;
    Uint32 on_ticks, off_ticks, changed_at;
};
extern const Uint16 modem_cc_gain_steps[];
extern const struct tone_filter modem_tone_filters[];
extern struct cadence_tracker modem_cadence_tracker;
extern const struct tone_filter *modem_active_tone_filter;
void modem_dp_set_handshake_tone_detector(unsigned short profile, unsigned char handshake);
unsigned char modem_dp_filter_test(void);
void modem_reset_cadence(void);
char modem_track_cadence(char tone, char timed);
const struct tone_filter *modem_select_filter(unsigned short profile, unsigned char handshake);

void modem_dp_set_handshake_tone_detector(unsigned short profile, unsigned char handshake)
{
    modem_active_tone_filter = modem_select_filter(profile, handshake);
    modem_target_dp_needs_hook_control(0);
    modem_init_biquad_cc((0x0aa1), (modem_active_tone_filter->first).b0, (modem_active_tone_filter->first).b1, (modem_active_tone_filter->first).b2, (modem_active_tone_filter->first).a1, (modem_active_tone_filter->first).a2);
    modem_init_biquad_cc((0x0aa1 + 0x0100), (modem_active_tone_filter->second).b0, (modem_active_tone_filter->second).b1, (modem_active_tone_filter->second).b2, (modem_active_tone_filter->second).a1, (modem_active_tone_filter->second).a2);
    modem_init_biquad_parameter_cc(0, modem_active_tone_filter->gain, modem_active_tone_filter->threshold,
                             modem_active_tone_filter->scale * modem_cc_gain_steps[0] / 10000,
                             modem_active_tone_filter->scale * modem_cc_gain_steps[0] / 10000);
    modem_init_biquad_cc(0x0aa7, 0x0205, 0xfbf9, 0x0206, 0xc147, 0xd22d);
    modem_init_biquad_cc(0x0aa7 + 0x0100, 0x0205, 0x0380, 0x0206,
                   0xc147, 0xd1f8);
    modem_init_biquad_parameter_cc(1, 0x7e67, 0x02df, 0x2a00, 0x1c00);
    modem_dp_registers->r02.bit.tone_c = 1;
    modem_init_biquad_cc(0x0ab2, 0, 0, 0x7fff, 0, 0);
    modem_init_biquad_cc(0x0ab2 + 0x0100, 0, 0, 0x7fff, 0, 0);
    modem_init_biquad_cc(0x0aad, 0x0244, 0xfb7b, 0x0245, 0xc147, 0x35a7);
    modem_init_biquad_cc(0x0aad + 0x0100, 0x0244, 0x00ca, 0x0245,
                   0xc147, 0x3574);
    modem_init_biquad_parameter_cc(2, 0x7e67, 0x02df, 0x2a00, 0x1c00);
    modem_reset_cadence();
    modem_init_tonec_cc();
}

unsigned char modem_dp_filter_test(void)
{
    return modem_track_cadence(modem_dp_registers->tones.bit.tone_a,
                         modem_dp_registers->conf.byte == 0x80);
}

void modem_reset_cadence(void)
{
    modem_cadence_tracker.tone = 0;
    modem_cadence_tracker.measuring = 1;
    modem_cadence_tracker.changed_at = 0;
    modem_cadence_tracker.on_ticks = modem_active_tone_filter->on_ticks;
    modem_cadence_tracker.off_ticks = modem_active_tone_filter->off_ticks;
}

char modem_track_cadence(char tone, char timed)
{
    if (modem_active_tone_filter->on_ticks == 0) {
        return tone;
    }
    if (!timed) {
        if (tone != modem_cadence_tracker.tone) {
            if (modem_cadence_tracker.measuring) {
                if (modem_cadence_tracker.tone) {
                    modem_setup_timer(&modem_cadence_tracker.on_ticks, 0);
                    modem_cadence_tracker.on_ticks =
                        modem_cadence_tracker.on_ticks - modem_cadence_tracker.changed_at + 3;
                } else {
                    modem_setup_timer(&modem_cadence_tracker.off_ticks, 0);
                    modem_cadence_tracker.off_ticks =
                        modem_cadence_tracker.off_ticks - modem_cadence_tracker.changed_at + 3;
                }
            }
            modem_setup_timer(&modem_cadence_tracker.changed_at, 0);
            modem_cadence_tracker.measuring = 1;
            modem_cadence_tracker.tone = tone;
        }
        return tone;
    } else {
        Uint32 start = modem_cadence_tracker.changed_at;
        if (modem_cadence_tracker.tone) {
            if (modem_timer_expired(modem_cadence_tracker.on_ticks + start)) {
                modem_cadence_tracker.tone = 0;
                modem_setup_timer(&modem_cadence_tracker.changed_at, 0);
            }
        } else {
            if (modem_timer_expired(modem_cadence_tracker.off_ticks + start)) {
                modem_cadence_tracker.tone = 1;
                modem_setup_timer(&modem_cadence_tracker.changed_at, 0);
            }
        }
        modem_cadence_tracker.measuring = 0;
        return modem_cadence_tracker.tone;
    }
}

const struct tone_filter *modem_select_filter(unsigned short profile, unsigned char handshake)
{
    switch (profile) {
    case 0:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 1:
        if (!handshake) { return &modem_tone_filters[2 * (1)]; } else { return &modem_tone_filters[(2 * (1)) + 1]; };
    case 2:
        if (!handshake) { return &modem_tone_filters[2 * (2)]; } else { return &modem_tone_filters[(2 * (2)) + 1]; };
    case 3:
        if (!handshake) { return &modem_tone_filters[2 * (3)]; } else { return &modem_tone_filters[(2 * (3)) + 1]; };
    case 4:
        if (!handshake) { return &modem_tone_filters[2 * (4)]; } else { return &modem_tone_filters[(2 * (4)) + 1]; };
    case 5:
        if (!handshake) { return &modem_tone_filters[2 * (5)]; } else { return &modem_tone_filters[(2 * (5)) + 1]; };
    case 6:
        if (!handshake) { return &modem_tone_filters[2 * (6)]; } else { return &modem_tone_filters[(2 * (6)) + 1]; };
    case 7:
        if (!handshake) { return &modem_tone_filters[2 * (11)]; } else { return &modem_tone_filters[(2 * (11)) + 1]; };
    case 8:
        if (!handshake) { return &modem_tone_filters[2 * (10)]; } else { return &modem_tone_filters[(2 * (10)) + 1]; };
    case 9:
        if (!handshake) { return &modem_tone_filters[2 * (12)]; } else { return &modem_tone_filters[(2 * (12)) + 1]; };
    case 10:
        if (!handshake) { return &modem_tone_filters[2 * (9)]; } else { return &modem_tone_filters[(2 * (9)) + 1]; };
    case 11:
        if (!handshake) { return &modem_tone_filters[2 * (8)]; } else { return &modem_tone_filters[(2 * (8)) + 1]; };
    case 12:
        if (!handshake) { return &modem_tone_filters[2 * (7)]; } else { return &modem_tone_filters[(2 * (7)) + 1]; };
    case 13:
        if (!handshake) { return &modem_tone_filters[2 * (15)]; } else { return &modem_tone_filters[(2 * (15)) + 1]; };
    case 14:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 15:
        if (!handshake) { return &modem_tone_filters[2 * (13)]; } else { return &modem_tone_filters[(2 * (13)) + 1]; };
    case 16:
        if (!handshake) { return &modem_tone_filters[2 * (14)]; } else { return &modem_tone_filters[(2 * (14)) + 1]; };
    case 17:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 18:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 19:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 20:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 21:
        if (!handshake) { return &modem_tone_filters[2 * (16)]; } else { return &modem_tone_filters[(2 * (16)) + 1]; };
    case 22:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 23:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 24:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 25:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 26:
        if (!handshake) { return &modem_tone_filters[2 * (17)]; } else { return &modem_tone_filters[(2 * (17)) + 1]; };
    case 27:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 28:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 29:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 30:
        if (!handshake) { return &modem_tone_filters[2 * (18)]; } else { return &modem_tone_filters[(2 * (18)) + 1]; };
    case 31:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 32:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 33:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 34:
        if (!handshake) { return &modem_tone_filters[2 * (19)]; } else { return &modem_tone_filters[(2 * (19)) + 1]; };
    case 35:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 36:
        if (!handshake) { return &modem_tone_filters[2 * (20)]; } else { return &modem_tone_filters[(2 * (20)) + 1]; };
    case 37:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 38:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 39:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 40:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    case 41:
        if (!handshake) { return &modem_tone_filters[2 * (0)]; } else { return &modem_tone_filters[(2 * (0)) + 1]; };
    default:
        return &modem_tone_filters[0];
    }
}
