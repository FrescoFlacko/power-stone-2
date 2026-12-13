/* @unit 0c10489c-0c10491c @fill 00 -align16 -extra=a=400 */
union Tab {
    struct {
        unsigned int a[4];
        unsigned int b[4];
    } groups;
    unsigned int words[8];
};
#define g_grid (*(unsigned int(*)[2][4][18])0xC472DF8)

void menu_reset_button_repeat(void)
{
    unsigned int *p;
    unsigned int *e;
    int j;
    int i;
    union Tab *s = (union Tab *)0xC473038;
    union Tab *t = s;
    p = s->groups.a, e = t->groups.b;
    do {
        *p = 0;
        p++;
    } while (p < e);
    e = s->words;
    p = s->groups.b;
    do {
        *p = 0;
        p++;
    } while (p < e + 8);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 18; j += 2) {
            (*((unsigned int(*)[2][4][18])0xC472DF8))[0][i][j] = 0;
            (*((unsigned int(*)[2][4][18])0xC472DF8))[0][i][j + 1] = 0;
            (*((unsigned int(*)[2][4][18])0xC472DF8))[1][i][j] = 0;
            (*((unsigned int(*)[2][4][18])0xC472DF8))[1][i][j + 1] = 0;
        }
    }
}
