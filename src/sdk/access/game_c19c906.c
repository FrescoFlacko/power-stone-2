/* @unit 0c19c906-0c19c916 @fill 00 */
int net_put_be16(unsigned char *p,int value)
{ *p++=(unsigned short)value>>8; *p++=value; return (int)p; }
