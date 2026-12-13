/* @unit 0c19c926-0c19c948 @fill 00 */
int net_get_be32(unsigned char *p)
{ unsigned int value=*p++; value=(value<<8)|*p++; value=(value<<8)|*p++; value<<=8; value|=*p; return value; }
