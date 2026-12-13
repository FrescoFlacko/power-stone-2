/* @unit 0c030dd0-0c030eec @fill 00 -extra=a=400 */
#include "ps2_menu.h"
typedef CreditCountLine ScoreLine;
typedef CreditBoard ScoreBoard;
extern ScoreBoard credit_board;
extern char *credit_counter_glyph_strings[];

void text_glyph_queue_string(int, char *);

void credit_counter_queue_glyph_row(int *layouts, int n)
{
    ScoreBoard *sb = &credit_board;
    int sel, v, tens, ones;
    char *dst;
    ScoreLine *e;
    if (sb->split == 0)
        sel = 0;
    else
        sel = n;
    v = sb->lines[sel].value;
    tens = v / 10;
    ones = v % 10;

    if (tens == 0) {
        dst = credit_counter_glyph_strings[n];
        dst = dst + 10;
        *dst = ones + 16;
        dst = credit_counter_glyph_strings[n];
        dst += 11;
        *dst = 32;
    } else {
        dst = credit_counter_glyph_strings[n];
        dst = dst + 10;
        *dst = tens + 16;
        dst = credit_counter_glyph_strings[n];
        dst += 11;
        *dst = ones + 16;
    }
    e = &sb->lines[sel];
    if (e->major == 0 || e->major == 1 || (e->value != 0 && e->minor == 0)) {
        dst = credit_counter_glyph_strings[n];
        dst += 13;
        *dst = 32;
        dst = credit_counter_glyph_strings[n];
        dst += 14;
        *dst = 32;
        dst = credit_counter_glyph_strings[n];
        dst += 15;
        *dst = 32;
    } else {
        dst = credit_counter_glyph_strings[n];
        dst += 13;
        *dst = sb->lines[sel].minor + 16;
        dst = credit_counter_glyph_strings[n];
        dst += 14;
        *dst = 26;
        dst = credit_counter_glyph_strings[n];
        dst = dst + 15;
        *dst = sb->lines[sel].major + 16;
    }
    text_glyph_queue_string(layouts[n], credit_counter_glyph_strings[n]);
}
