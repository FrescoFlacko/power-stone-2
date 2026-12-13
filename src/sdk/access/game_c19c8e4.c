/* @unit 0c19c8e4-0c19c906 @fill 00 */
int net_put_be32(unsigned char *p,unsigned int value)
{ *p++=value>>24; *p++=value>>16; *p++=value>>8; *p++=value; return (int)p; }
