/* @unit 0c03dfe4-0c03e5f4 @data 0c1b729c-0c1b7368 @fill 00 -extra=a=400 */
/* Debug status text: formats the record, unlock, play-time and option values into one line buffer. */
typedef struct {
    char pad0[0x6f];
    signed char player_a[6];
    char pad75[0xa4 - 0x75];
    unsigned int score_a[6];
    char padbc[0xcc - 0xbc];
    signed char player_b[6];
    char padd2[0x100 - 0xd2];
    unsigned int score_b[6];
    char pad118[0x184 - 0x118];
    signed char valid_a[10];
    signed char valid_b[6];
} RecordTable;

typedef struct {
    char pad0[0x48];
    int unlocks;
    unsigned char shop_items[192];
    char pad10c[0x5d4 - 0x10c];
    unsigned char user_d[4];
    unsigned char user_i[5];
} OptionTable;

extern RecordTable game_state;
extern OptionTable game_save_data;
extern unsigned short shop_visit_count;
extern unsigned int save_play_time_frames;
extern unsigned int save_shc_counter;
extern signed char save_hpl_level;
extern signed char save_handicap_setting;
extern int syCfgGetIndividualID(unsigned char *id);
extern int runtime_sprintf(char *, const char *, ...);

int record_tables_have_round_high_score(void)
{
    int found = 0;
    int i;
    for (i = 0; i < 6; i++) {
        if (game_state.valid_a[i] && game_state.score_a[i] % 100 == 0 &&
            game_state.score_a[i] > 50000)
            break;
    }
    if (i < 5)
        found = 1;
    for (i = 0; i < 6; i++) {
        if (game_state.valid_b[i] && game_state.score_b[i] % 100 == 0 &&
            game_state.score_b[i] > 50000)
            break;
    }
    if (i < 5)
        found = 1;
    return found;
}

char *status_text_append(char *out, const char *in)
{
    while (*in != '\0') {
        *out++ = *in++;
    }
    return out;
}

char *status_text_append_unit_id(char *out)
{
    unsigned char id[8];
    char text[256];
    syCfgGetIndividualID(id);
    runtime_sprintf(text, "UID=%02x%02x%02x%02x%02x%02x,\n\0", id[0], id[1], id[2], id[3], id[4],
                    id[5]);
    return status_text_append(out, text);
}

char *status_text_append_record_scores(char *out)
{
    char text[256];
    int i;
    for (i = 0; i < 6; i++) {
        if (game_state.valid_a[i] && game_state.score_a[i] % 100 == 0)
            break;
    }
    if (i < 5) {
        runtime_sprintf(text, "AHS=%08d,APL=%01X,\0", game_state.score_a[i],
                        game_state.player_a[i]);
        out = status_text_append(out, text);
    } else {
        runtime_sprintf(text, "AHS=%08d,APL=%01X,\0", 0, 0);
        out = status_text_append(out, text);
    }
    for (i = 0; i < 6; i++) {
        if (game_state.valid_b[i] && game_state.score_b[i] % 100 == 0)
            break;
    }
    if (i < 5) {
        runtime_sprintf(text, "BHS=%08d,BPL=%01X,\0", game_state.score_b[i],
                        game_state.player_b[i]);
        out = status_text_append(out, text);
    } else {
        runtime_sprintf(text, "BHS=%08d,BPL=%01X,\0", 0, 0);
        out = status_text_append(out, text);
    }
    runtime_sprintf(text, "\n\0\0");
    return status_text_append(out, text);
}

char *status_text_append_unlock_bits(char *out)
{
    char text[256];
    int i;
    for (i = 0; i < 16; i++) {
        runtime_sprintf(text, "CP%01X=%01X,\0\0\0", i, (game_save_data.unlocks >> i) & 1);
        out = status_text_append(out, text);
    }
    runtime_sprintf(text, "\n\0\0");
    return status_text_append(out, text);
}

char *status_text_append_shp_count(char *out)
{
    char text[256];
    runtime_sprintf(text, "SHP=%02d,\n\0", shop_visit_count);
    return status_text_append(out, text);
}

char *status_text_append_play_time(char *out)
{
    char text[256];
    runtime_sprintf(text, "PLT=%02d'%02d\"%02d,\n\0\0\0", save_play_time_frames / 60 / 60 / 60,
                    save_play_time_frames / 60 / 60 % 60, save_play_time_frames / 60 % 60);
    return status_text_append(out, text);
}

char *status_text_append_user_i_bytes(char *out)
{
    char text[256];
    int i;
    for (i = 0; i < 5; i++) {
        runtime_sprintf(text, "UI%01d=%02X,\0\0\0", i, game_save_data.user_i[i]);
        out = status_text_append(out, text);
    }
    runtime_sprintf(text, "\n\0\0");
    return status_text_append(out, text);
}

char *status_text_append_user_d_bytes(char *out)
{
    char text[256];
    int i;
    for (i = 0; i < 4; i++) {
        runtime_sprintf(text, "UD%01d=%02X,\0\0\0", i, game_save_data.user_d[i]);
        out = status_text_append(out, text);
    }
    runtime_sprintf(text, "\n\0\0");
    return status_text_append(out, text);
}

char *status_text_append_hpl_hst(char *out)
{
    char text[256];
    runtime_sprintf(text, "HPL=%01X,HST=%01X,\n", save_hpl_level, save_handicap_setting);
    return status_text_append(out, text);
}

char *status_text_append_shc_count(char *out)
{
    char text[256];
    runtime_sprintf(text, "SHC=%08d,\n\0", save_shc_counter);
    return status_text_append(out, text);
}

extern char status_report_header_text[];
extern char status_report_userid_tag[];
extern char status_report_score_tag[];
extern char status_report_clear_tag[];
extern char status_report_shopin_tag[];
extern char status_report_playtime_tag[];
extern char status_report_useitem_tag[];
extern char status_report_usedeco_tag[];
extern char status_report_hidden_tag[];
extern char status_report_shojicoin_tag[];
extern char status_report_shojiitem_tag[];
extern char status_report_footer_text[];

char *status_text_append_shop_items(char *out)
{
    char text[256];
    int i;
    for (i = 0; i < 192; i++) {
        runtime_sprintf(text, "I%02X=%02d,", i, game_save_data.shop_items[i]);
        out = status_text_append(out, text);
    }
    runtime_sprintf(text, "\n\0\0");
    return status_text_append(out, text);
}

void status_text_build_report(char *out)
{
    out = status_text_append(out, status_report_header_text);
    out = status_text_append(out, status_report_userid_tag);
    out = status_text_append_unit_id(out);
    out = status_text_append(out, status_report_score_tag);
    out = status_text_append_record_scores(out);
    out = status_text_append(out, status_report_clear_tag);
    out = status_text_append_unlock_bits(out);
    out = status_text_append(out, status_report_shopin_tag);
    out = status_text_append_shp_count(out);
    out = status_text_append(out, status_report_playtime_tag);
    out = status_text_append_play_time(out);
    out = status_text_append(out, status_report_useitem_tag);
    out = status_text_append_user_i_bytes(out);
    out = status_text_append(out, status_report_usedeco_tag);
    out = status_text_append_user_d_bytes(out);
    out = status_text_append(out, status_report_hidden_tag);
    out = status_text_append_hpl_hst(out);
    out = status_text_append(out, status_report_shojicoin_tag);
    out = status_text_append_shc_count(out);
    out = status_text_append(out, status_report_shojiitem_tag);
    out = status_text_append_shop_items(out);
    out = status_text_append(out, status_report_footer_text);
}
