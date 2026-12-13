/* @unit 0c185d00-0c185dac @fill 00:00:0900 @poolalign 32 */
typedef union { unsigned char bytes[4]; unsigned int word; } Swap32;
typedef union { unsigned char bytes[2]; short word; } Swap16;

unsigned int network_reverse_word_bytes(unsigned int value)
{
    Swap32 result;
    unsigned char *bytes = (void *)&result;
    bytes[0] = (value & 0xff000000U) >> 24;
    bytes[1] = (value & 0x00ff0000U) >> 16;
    bytes[2] = (value & 0x0000ff00U) >> 8;
    bytes[3] = value;
    return result.word;
}

unsigned int network_reverse_word_bytes_dup(unsigned int value)
{
    Swap32 result;
    unsigned char *bytes = (void *)&result;
    bytes[0] = (value & 0xff000000U) >> 24;
    bytes[1] = (value & 0x00ff0000U) >> 16;
    bytes[2] = (value & 0x0000ff00U) >> 8;
    bytes[3] = value;
    return result.word;
}

short network_reverse_halfword_bytes(unsigned int value)
{
    Swap16 result;
    unsigned char *bytes = (void *)&result;
    int word;
    bytes[0] = ((word = (unsigned short)value) & 0xff00) >> 8;
    bytes[1] = word;
    return result.word;
}

short network_reverse_halfword_bytes_dup(unsigned int value)
{
    Swap16 result;
    unsigned char *bytes = (void *)&result;
    int word;
    bytes[0] = ((word = (unsigned short)value) & 0xff00) >> 8;
    bytes[1] = word;
    return result.word;
}
