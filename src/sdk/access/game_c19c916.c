/* @unit 0c19c916-0c19c926 @fill 00 */
int net_get_be16(unsigned char *p)
{ unsigned int value=*p++; value<<=8; value|=*p; return value; }
