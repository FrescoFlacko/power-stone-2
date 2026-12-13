/* @unit 0c191e30-0c191f2c @fill 00 */
extern void handshake_skip_nonnegative(int milliseconds);
extern long network_pp_get_time_low(void);
extern unsigned long network_pp_random_seed;
extern unsigned short network_pp_random_state;
long network_pp_clock(void);
long network_pp_secclock(void);
void network_pp_srandom(void);
short network_pp_random(void);
int network_pp_strnicmp(const unsigned char *left, const unsigned char *right,
                short count);
void network_pp_delay(unsigned short milliseconds);

long network_pp_clock(void)
{
    long now = network_pp_get_time_low();
    return now;
}

long network_pp_secclock(void)
{
    return network_pp_get_time_low();
}

void network_pp_srandom(void)
{
    network_pp_random_seed = network_pp_get_time_low();
    network_pp_random_seed =
        (network_pp_random_seed << 8) + (network_pp_random_seed << 16) + (network_pp_random_seed >> 4) + network_pp_random_seed;
    network_pp_random_state = (unsigned short)network_pp_random_seed;
    network_pp_random_state += 0x350b;
}

short network_pp_random(void)
{
    network_pp_random_state = (unsigned short)((network_pp_random_state << 4) + (network_pp_random_state << 8) +
                                   (network_pp_random_state >> 5) + network_pp_random_state + 0xd499);
    return (short)network_pp_random_state;
}

int network_pp_strnicmp(const unsigned char *left, const unsigned char *right,
                short count)
{
    unsigned char a;
    unsigned char b;
    while (count && *left && *right) {
        a = *left;
        b = *right;
        if (a >= 'a' && a <= 'z') {
            a -= 'a' - 'A';
        }
        if (b >= 'a' && b <= 'z') {
            b -= 'a' - 'A';
        }
        if (a != b) {
            return a - b;
        }
        left++;
        right++;
        count--;
    }
    if (count) {
        return 1;
    }
    return 0;
}

void network_pp_delay(unsigned short milliseconds)
{
    handshake_skip_nonnegative(milliseconds);
}
