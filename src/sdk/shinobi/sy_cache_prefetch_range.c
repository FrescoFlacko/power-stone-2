/* @unit 0c2ba848-0c2ba85c */
extern void _builtin_prefetch(void *);

void syCachePREF(void *address, unsigned long size)
{
    size += 31;
    size >>= 5;
    do {
        _builtin_prefetch(address);
        address = (char *)address + 32;
    } while (--size);
}
