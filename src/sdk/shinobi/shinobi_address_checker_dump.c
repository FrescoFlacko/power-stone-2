/* @unit 0c2efdec-0c2f00b0 @fill 00 */
extern const char shinobi_trap_banner[];
extern const char shinobi_trap_newline[];
extern const char shinobi_trap_label_fr0_7[];
extern const char shinobi_trap_label_fr8_15[];
extern const char shinobi_trap_label_fr0_7_bank[];
extern const char shinobi_trap_label_fr8_15_bank[];
extern const char shinobi_trap_label_fpul[];
extern const char shinobi_trap_label_fpscr[];
extern const char shinobi_trap_label_r0_7[];
extern const char shinobi_trap_label_r8_15[];
extern const char shinobi_trap_label_r0_7_bank[];
extern const char shinobi_trap_label_macl[];
extern const char shinobi_trap_label_mach[];
extern const char shinobi_trap_label_vbr[];
extern const char shinobi_trap_label_gbr[];
extern const char shinobi_trap_label_dbr[];
extern const char shinobi_trap_label_pr[];
extern const char shinobi_trap_label_pc[];
extern const char shinobi_trap_label_sr[];
extern const char shinobi_trap_colon[];
extern const char shinobi_trap_space[];
extern const char shinobi_trap_cancel_prompt[];
extern const char shinobi_trap_cancel_message[];
enum serial_channel { CHANNEL_SCIF, CHANNEL_SCI };
enum serial_channel syintchk_serial_init(void);
char syintchk_serial_getchar(void);
void syintchk_serial_finish(void);
void syintchk_serial_print_string(const char *text);
void syintchk_serial_print_hex(unsigned int number);

/* the address checker's dump. it prints the frame of registers a master and
 * syIntBrkRteRte pushed, then hardware registers */

/* the words of shinobi_address_trap_dump's frame, by the names the dump prints them
 * under. syIntBrkRteRte pushes the words below FRAME_FR0. the rest are the
 * frame of the master that called it */
enum frame_word {
    FRAME_DBR = 0,
    FRAME_SGR = 1,
    FRAME_BANKED_R0 = 2,
    FRAME_FR0 = 10,
    FRAME_BANKED_FR0 = 26,
    /* These are the original dump offsets, including its register labels. */
    FRAME_FPUL = 42,
    FRAME_FPSCR = 43,
    FRAME_R0 = 45,
    FRAME_R8 = 53,
    FRAME_MACL = 60,
    FRAME_MACH = 61,
    FRAME_VBR = 62,
    FRAME_GBR = 63,
    FRAME_PR = 64,
    FRAME_PC = 65,
    FRAME_SR = 66
};

/* the SH-4's exception event register */
#define EXPEVT (*(volatile unsigned int *)0xff000024)

/* The shared table of registers to print after the saved frame. */
extern const volatile unsigned int *const shinobi_trap_register_addresses[69];
#define REGISTER_COUNT 69
/* how many of the frame's words a row of the dump prints, and how many
 * hardware registers */
#define WORDS_PER_ROW 8
#define REGISTERS_PER_ROW 4
/* the interrupt codes of IRL levels 7, 5, 3 and 1 */
#define IRL7 0x300
#define IRL5 0x340
#define IRL3 0x380
#define IRL1 0x3c0
extern unsigned int *shinobi_trap_frame;

void shinobi_address_trap_print_row(const char *title, int first, int count);

void shinobi_address_trap_dump(unsigned short event, unsigned int *frame)
{
    enum serial_channel channel;
    unsigned int saved_macl;
    int i;

    /* the codes the dump takes for an address checker trap */
    switch (event) {
    case IRL7:
    case IRL5:
    case IRL3:
    case IRL1:
        break;
    default:
        return;
    }
    shinobi_trap_frame = frame;
    channel = syintchk_serial_init();
    syintchk_serial_print_string(shinobi_trap_banner);
    /* Print the two floating-point banks in the original order. */
    shinobi_address_trap_print_row(shinobi_trap_label_fr0_7, FRAME_FR0, WORDS_PER_ROW);
    shinobi_address_trap_print_row(shinobi_trap_label_fr8_15, FRAME_FR0 + WORDS_PER_ROW,
                         WORDS_PER_ROW);
    shinobi_address_trap_print_row(shinobi_trap_label_fr0_7_bank, FRAME_BANKED_FR0, WORDS_PER_ROW);
    shinobi_address_trap_print_row(shinobi_trap_label_fr8_15_bank, FRAME_BANKED_FR0 + WORDS_PER_ROW,
                         WORDS_PER_ROW);
    syintchk_serial_print_string(shinobi_trap_label_fpul);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_FPUL]);
    syintchk_serial_print_string(shinobi_trap_label_fpscr);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_FPSCR]);
    shinobi_address_trap_print_row(shinobi_trap_label_r0_7, FRAME_R0, WORDS_PER_ROW);
    /* the frame holds no R15, and MACL's word follows R14's. the R8-15 row
     * borrows that word for SGR, which holds R15 as the exception found it */
    saved_macl = shinobi_trap_frame[FRAME_MACL];
    shinobi_trap_frame[FRAME_MACL] = shinobi_trap_frame[FRAME_SGR];
    shinobi_address_trap_print_row(shinobi_trap_label_r8_15, FRAME_R8, WORDS_PER_ROW);
    shinobi_trap_frame[FRAME_MACL] = saved_macl;
    shinobi_address_trap_print_row(shinobi_trap_label_r0_7_bank, FRAME_BANKED_R0, WORDS_PER_ROW);
    syintchk_serial_print_string(shinobi_trap_label_macl);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_MACL]);
    syintchk_serial_print_string(shinobi_trap_label_mach);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_MACH]);
    syintchk_serial_print_string(shinobi_trap_label_vbr);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_VBR]);
    syintchk_serial_print_string(shinobi_trap_label_gbr);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_GBR]);
    syintchk_serial_print_string(shinobi_trap_label_dbr);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_DBR]);
    syintchk_serial_print_string(shinobi_trap_label_pr);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_PR]);
    syintchk_serial_print_string(shinobi_trap_label_pc);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_PC]);
    syintchk_serial_print_string(shinobi_trap_label_sr);
    syintchk_serial_print_hex(shinobi_trap_frame[FRAME_SR]);
    for (i = 0; i < REGISTER_COUNT; i++) {
        if (i % REGISTERS_PER_ROW == 0) {
            syintchk_serial_print_string(shinobi_trap_newline);
        }
        syintchk_serial_print_hex((unsigned int)shinobi_trap_register_addresses[i]);
        syintchk_serial_print_string(shinobi_trap_colon);
        syintchk_serial_print_hex(*shinobi_trap_register_addresses[i]);
        syintchk_serial_print_string(shinobi_trap_space);
    }
    syintchk_serial_print_string(shinobi_trap_newline);
    switch (channel) {
    case CHANNEL_SCIF:
        syintchk_serial_print_string(shinobi_trap_cancel_prompt);
        break;
    case CHANNEL_SCI:
    default:
        syintchk_serial_print_string(shinobi_trap_cancel_message);
        break;
    }
    while (syintchk_serial_getchar() != '\r') {
    }
    EXPEVT = event;
    syintchk_serial_finish();
}

void shinobi_address_trap_print_row(const char *title, int first, int count)
{
    int i;

    syintchk_serial_print_string(title);
    for (i = first; i < first + count; i++) {
        syintchk_serial_print_hex(shinobi_trap_frame[i]);
        syintchk_serial_print_string(shinobi_trap_space);
    }
    syintchk_serial_print_string(shinobi_trap_newline);
}
