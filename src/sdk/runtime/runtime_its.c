/* @unit 0c1a25a8-0c1a26d8 @fill 00 */
extern int _rsfts(unsigned char *bytes, int n, short bits);
extern int runtime_umemcmp(const unsigned char *s1, const unsigned char *s2, int n);
extern int _sub(int mode, unsigned char *to, const unsigned char *from, int n);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern const unsigned char runtime_its_powers_of_ten[17][8];
void _its(const unsigned char *value, char *digits, int n);

void _its(const unsigned char *value, char *digits, int n)
{
    int bit;
    int place;
    int digit;
    int remains;
    int weight;
    int skip;
    char *out;
    unsigned char rest[8];
    unsigned char step[8];
    remains = 1;
    out = digits + n;
    *out = '\0';
    memcpy(rest, value, 8);
    for (place = n - 1; place >= 0; place--) {
        skip = 8 - ((((place + 1) / 5) + 1) * 2);
        memcpy(step + skip, runtime_its_powers_of_ten[place] + skip, 8 - skip);
        digit = 0;
        weight = 8;
        for (bit = 0; bit < 4; bit++) {
            if (runtime_umemcmp(rest + skip, step + skip, 8 - skip) >= 0) {
                remains = _sub(0, rest + skip, step + skip, 8 - skip);
                digit += weight;
            }
            weight /= 2;
            if (weight == 0) {
                break;
            }
            _rsfts(step + skip, 8 - skip, 1);
        }
        if (remains == 0) {
            *--out = (char)(digit + '0');
            while (--out >= digits) {
                *out = '0';
            }
            return;
        }
        *--out = (char)(digit + '0');
    }
}
