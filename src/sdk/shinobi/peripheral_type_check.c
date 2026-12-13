/* @unit 0c2d66d4-0c2d673c @fill 00 */
/* manual: the sparse type switch reproduces the original ordered comparison chain. */
int modem_target_is_valid_country(int value)
{
    unsigned char type = value;
    switch (type) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 21: case 26: case 30: case 31: case 34:
    case 42: case 43: case 44:
        return 1;
    default:
        return 0;
    }
}
