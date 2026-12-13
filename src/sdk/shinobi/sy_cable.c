/* @unit 0c2bd6dc-0c2bd700 */
/* Low-level cable detection: PCTRA cable bits and their decoded value. */
int syCblCheckCableType(void);

int syCblCheckCable(void)
{
    unsigned int cable;

    cable = 3 & ((unsigned int)syCblCheckCableType() >> 8);
    return cable;
}

int syCblCheckCableType(void)
{
    unsigned short cable;

    cable = *(unsigned short *)0xFF800030;
    return cable & 0x300;
}

