/* @unit 0c2eb414-0c2eb974 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern void *modem_dsp_db_init_data_base(void);
extern void modem_dsp_db_release(void);
struct ram_module {
    Uint16 id;
    Uint16 tag;
    Uint8 checksum;
    Uint8 reserved[3];
    Uint32 address;
    Uint32 end_address;
    Uint32 size;
    Uint32 offset;
};
struct modem_dsp_database {
    struct ram_module modules[7 + 6];
    Uint8 payload[28276];
};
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
struct k56_flags {
    Uint8 auto_conf : 1;
    Uint8 keep_v34_rate_limits : 1;
    Uint8 v90_download : 1;
    Uint8 unk_0_4 : 1;
    Uint8 v34_download : 1;
    Uint8 fallback_limits_set : 1;
    Uint8 unk_0_1 : 1;
    Uint8 unk_0_0 : 1;
    Uint8 unk_1_7 : 1;
    Uint8 k56_as_v34 : 1;
    Uint8 v90_as_v34 : 1;
    Uint8 v90_modulation_checked : 1;
    Uint8 in_k56_training_window : 1;
    Uint8 k56_equalizer_checked : 1;
    Uint8 post_v8_download : 1;
    Uint8 unk_1_0 : 1;
    Uint8 training_control_cleared : 1;
    Uint8 receive_limit_adjusted : 1;
    Uint8 v34_retrain_counted : 1;
    Uint8 measure_eqm : 1;
    Uint8 fallback_requested : 1;
    Uint8 training_rate_programmed : 1;
    Uint8 : 2;
    Uint8 unk_3_7 : 1;
    Uint8 v90_state72_adjusted : 1;
    Uint8 b11_timing : 1;
    Uint8 k56_capabilities_checked : 1;
    Uint8 v8_parameter_checked : 1;
    Uint8 v8_workaround_enabled : 1;
    Uint8 renegotiation_timer_set : 1;
    Uint8 v34_progress_timer_set : 1;
    Uint8 v34_stall_recovery_started : 1;
    Uint8 v34_stall_command_sent : 1;
    Uint8 : 6;
};
extern volatile struct dp_registers *modem_dp_registers;
extern struct k56_flags modem_k56_flags;
extern Uint8 modem_dp_max_v34_transmit_speed;
extern Uint8 modem_dp_max_v34_receive_speed;
extern Uint8 modem_dp_max_v90_receive_speed;
extern void modem_write_dp_ram(Uint16 address, Uint16 value, Uint8 width);
extern void newc(void);
extern void modem_data_pump_error(Uint32 code);
extern struct modem_dsp_database *modem_dsp_database;
char modem_initial_download_ram_module(void);
int modem_post_v8_download_ram_module(void);
char modem_download_v90(void);
char modem_ram_download(unsigned char bank, unsigned char id, char wait, unsigned char custom, char request);
void modem_init_ram_downl_cc_f(void);

char modem_initial_download_ram_module(void)
{
    modem_dsp_database = modem_dsp_db_init_data_base();
    if (!modem_dsp_database) {
        modem_data_pump_error(20240);
        return 0;
    }
    if (!modem_ram_download((1), (0xeb), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((1), (0xee), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((1), (0xec), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((1), (0x41), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((1), (0xea), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((0), (0xf2), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((0), (0xfd), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((0), (0xf7), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((0), (0xf8), (0), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((0), (0x01), (1), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    if (!modem_ram_download((0), (0xf0), (1), 0, 1)) { (modem_dsp_db_release(), modem_dsp_database = 0); return 0; };
    (modem_dsp_db_release(), modem_dsp_database = 0);
    return 1;
}

int modem_post_v8_download_ram_module(void)
{
    if (modem_k56_flags.v90_download && modem_dp_registers->abcode.byte == 67) {
        modem_k56_flags.v90_download = 0;
        if (!modem_download_v90()) {
            return 2;
        } else {
            modem_write_dp_ram(0x604, modem_dp_max_v90_receive_speed, 1);
            return 1;
        }
    } else if (modem_k56_flags.v34_download && modem_dp_registers->abcode.byte == 67) {
        modem_k56_flags.v34_download = 0;
        modem_dsp_database = modem_dsp_db_init_data_base();
        if (!modem_dsp_database) {
            modem_data_pump_error(20260);
            return 2;
        }
        if (!modem_ram_download(1, 67, 1, 0, 0)) {
            (modem_dsp_db_release(), modem_dsp_database = 0);
            return 2;
        } else {
            (modem_dsp_db_release(), modem_dsp_database = 0);
            modem_write_dp_ram(0x604, modem_dp_max_v34_receive_speed, 1);
            modem_write_dp_ram(0x605, modem_dp_max_v34_transmit_speed, 1);
            return 1;
        }
    }
    return 0;
}

char modem_download_v90(void)
{
    Uint32 deadline;
    modem_dsp_database = modem_dsp_db_init_data_base();
    if (!modem_dsp_database) {
        modem_data_pump_error(20300);
        return 0;
    }
    if (!modem_ram_download(1, 67, 1, 0, 0)) {
        (modem_dsp_db_release(), modem_dsp_database = 0);
        return 0;
    }
    modem_setup_timer(&deadline, 50);
    while (modem_dp_registers->abcode.byte != 0x4a) {
        if (modem_timer_expired(deadline)) {
            modem_data_pump_error(20120);
            return 0;
        }
    }
    if (!modem_ram_download(1, 0x4a, 1, 0, 0)) {
        (modem_dsp_db_release(), modem_dsp_database = 0);
        return 0;
    }
    (modem_dsp_db_release(), modem_dsp_database = 0);
    return 1;
}

char modem_ram_download(unsigned char bank, unsigned char id, char wait, unsigned char custom, char request)
{
    Uint8 opened = 0;
    char success;
    Uint16 count;
    Uint16 index;
    Uint32 sent;
    Uint32 deadline;
    struct ram_module *table;
    struct ram_module *module;
    Uint16 address;
    Uint8 request_code;
    if (!modem_dsp_database) {
        opened = 1;
        modem_dsp_database = modem_dsp_db_init_data_base();
        if (!modem_dsp_database) {
            modem_data_pump_error(20240);
            return 0;
        }
    }
    success = 1;
    if (bank == 1) {
        request_code = 0x4f;
        if (!custom) {
            count = 7;
            table = &modem_dsp_database->modules[0];
        }
    } else {
        request_code = 0x5f;
        if (!custom) {
            count = 6;
            table = &modem_dsp_database->modules[7];
        }
    }
    for (index = 0; index < count; index++) {
        if (id == table[index].id) {
            module = &table[index];
            break;
        }
    }
    if (index == count) {
        if (opened == 1) {
            (modem_dsp_db_release(), modem_dsp_database = 0);
            opened = 0;
        }
        modem_data_pump_error(20140);
        success = 0;
    } else {
        if (request) {
            modem_dp_registers->abcode.byte = request_code;
            modem_setup_timer(&deadline, 50);
            while (request_code != modem_dp_registers->dtmf.byte) {
                if (modem_timer_expired(deadline)) {
                    if (opened == 1) {
                        (modem_dsp_db_release(), modem_dsp_database = 0);
                    }
                    modem_data_pump_error(20160);
                    return 0;
                }
            }
        } else {
            modem_setup_timer(&deadline, 2);
            while (!modem_timer_expired(deadline)) {
            }
            if (modem_dp_registers->abcode.byte != id) {
                if (opened == 1) {
                    (modem_dsp_db_release(), modem_dsp_database = 0);
                }
                modem_data_pump_error(20180);
                return 0;
            }
        }
        address = module->address;
        modem_dp_registers->r16.byte = address;
        modem_dp_registers->r17.byte = address >> 8;
        for (sent = 0; sent < module->size;) {
            if (modem_dp_registers->r0d.bit.tx_room) {
                modem_dp_registers->tx_data.byte =
                    modem_dsp_database->payload[module->offset + sent];
                sent++;
            }
        }
        modem_setup_timer(&deadline, 2);
        while (!modem_timer_expired(deadline)) {
        }
        if (wait) {
            modem_dp_registers->abcode.byte = 0;
        } else {
            modem_dp_registers->abcode.byte = 0;
        }
        modem_setup_timer(&deadline, 50);
        while (modem_dp_registers->r17.byte != 0xff) {
        }
        if (modem_timer_expired(deadline)) {
            if (opened == 1) {
                (modem_dsp_db_release(), modem_dsp_database = 0);
            }
            modem_data_pump_error(20200);
            return 0;
        }
        if (modem_dp_registers->r16.byte != module->checksum) {
            modem_data_pump_error(20220);
            success = 0;
        }
    }
    if (opened == 1) {
        (modem_dsp_db_release(), modem_dsp_database = 0);
    }
    return success;
}

void modem_init_ram_downl_cc_f(void)
{
    modem_dsp_database = 0;
}
