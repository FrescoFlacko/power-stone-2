/* @unit 0c1a0bb6-0c1a0c16 @fill 00 */
void decimal_apply_digit_carry(signed char *digits, int index) {
    register signed char *place;
    signed char *cursor;
    signed char *walk;
    place = digits + index;
    if ((*place) > '4') {
        index--;
        cursor = digits + index;
        *place = '0';
        {
            signed char *saved;
            saved = cursor;
            *cursor += 1;
            cursor = *((signed char **) ((unsigned int) (&saved)));
            walk = cursor;
        }
        if (walk > digits) {
            do
            {
                if ((*walk) > '9') {
                    *cursor -= 10;
                    cursor[-1] += 1;
                }
                cursor--;
                walk--;
            }
            while (walk > digits);
        }
        if (digits[1] > '9') {
            digits[1] -= 10;
            digits[0] += 1;
        }
    }
}
