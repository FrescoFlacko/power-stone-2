/* @unit 0c1a14c0-0c1a2184 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned int Uint32;
typedef unsigned long size_t;
extern size_t strlen(const char *s);
typedef struct {
    Uint32 state[4];
    Uint32 count[2];
    Uint8 buffer[64];
} MD5_CTX;
extern Uint8 network_md5_padding[64];
extern Uint8 network_md_string_digest[64];
void network_md5_init(MD5_CTX *context);
void network_md5_update(MD5_CTX *context, const unsigned char *input, unsigned int length);
void network_md5_final(unsigned char digest[16], MD5_CTX *context);
void network_transform(unsigned int state[4], const unsigned char block[64]);
void network_encode(unsigned char *bytes, const unsigned int *words, unsigned int length);
void network_decode(unsigned int *words, const unsigned char *bytes, unsigned int length);
void network_copy_bytes(unsigned char *destination, const unsigned char *source,
                       unsigned int length);
void network_fill_bytes(unsigned char *destination, int value, unsigned int length);
unsigned char *network_md_string(const char *text);

void network_md5_init(MD5_CTX *context)
{
    context->count[0] = context->count[1] = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}

void network_md5_update(MD5_CTX *context, const unsigned char *input, unsigned int length)
{
    unsigned int consumed;
    unsigned int used;
    unsigned int remaining;
    used = (context->count[0] >> 3) & (64 - 1);
    if ((context->count[0] += (Uint32)length << 3) < ((Uint32)length << 3)) {
        context->count[1]++;
    }
    context->count[1] += (Uint32)length >> 29;
    remaining = 64 - used;
    if (length >= remaining) {
        network_copy_bytes(&context->buffer[used], input, remaining);
        network_transform(context->state, context->buffer);
        for (consumed = remaining; consumed + (64 - 1) < length;
             consumed += 64) {
            network_transform(context->state, &input[consumed]);
        }
        used = 0;
    } else {
        consumed = 0;
    }
    network_copy_bytes(&context->buffer[used], &input[consumed], length - consumed);
}

void network_md5_final(unsigned char digest[16], MD5_CTX *context)
{
    Uint8 encoded_count[8];
    unsigned int used;
    unsigned int padding;
    network_encode(encoded_count, context->count, sizeof(encoded_count));
    used = (context->count[0] >> 3) & (64 - 1);
    padding = used < 56
                  ? 56 - used
                  : 56 + 64 - used;
    network_md5_update(context, network_md5_padding, padding);
    network_md5_update(context, encoded_count, sizeof(encoded_count));
    network_encode(digest, context->state, 16);
    network_fill_bytes((Uint8 *)context, 0, sizeof(*context));
}

void network_transform(unsigned int state[4], const unsigned char block[64])
{
    Uint32 a = state[0];
    Uint32 b = state[1];
    Uint32 c = state[2];
    Uint32 d = state[3];
    Uint32 words[16];
    network_decode(words, block, 64);
    { (a) += ((((b) & (c)) | (~(b) & (d)))) + words[0] + (Uint32)(0xd76aa478); (a) = ((a) << (7)) | ((a) >> (32 - (7))); (a) += (b); };
    { (d) += ((((a) & (b)) | (~(a) & (c)))) + words[1] + (Uint32)(0xe8c7b756); (d) = ((d) << (12)) | ((d) >> (32 - (12))); (d) += (a); };
    { (c) += ((((d) & (a)) | (~(d) & (b)))) + words[2] + (Uint32)(0x242070db); (c) = ((c) << (17)) | ((c) >> (32 - (17))); (c) += (d); };
    { (b) += ((((c) & (d)) | (~(c) & (a)))) + words[3] + (Uint32)(0xc1bdceee); (b) = ((b) << (22)) | ((b) >> (32 - (22))); (b) += (c); };
    { (a) += ((((b) & (c)) | (~(b) & (d)))) + words[4] + (Uint32)(0xf57c0faf); (a) = ((a) << (7)) | ((a) >> (32 - (7))); (a) += (b); };
    { (d) += ((((a) & (b)) | (~(a) & (c)))) + words[5] + (Uint32)(0x4787c62a); (d) = ((d) << (12)) | ((d) >> (32 - (12))); (d) += (a); };
    { (c) += ((((d) & (a)) | (~(d) & (b)))) + words[6] + (Uint32)(0xa8304613); (c) = ((c) << (17)) | ((c) >> (32 - (17))); (c) += (d); };
    { (b) += ((((c) & (d)) | (~(c) & (a)))) + words[7] + (Uint32)(0xfd469501); (b) = ((b) << (22)) | ((b) >> (32 - (22))); (b) += (c); };
    { (a) += ((((b) & (c)) | (~(b) & (d)))) + words[8] + (Uint32)(0x698098d8); (a) = ((a) << (7)) | ((a) >> (32 - (7))); (a) += (b); };
    { (d) += ((((a) & (b)) | (~(a) & (c)))) + words[9] + (Uint32)(0x8b44f7af); (d) = ((d) << (12)) | ((d) >> (32 - (12))); (d) += (a); };
    { (c) += ((((d) & (a)) | (~(d) & (b)))) + words[10] + (Uint32)(0xffff5bb1); (c) = ((c) << (17)) | ((c) >> (32 - (17))); (c) += (d); };
    { (b) += ((((c) & (d)) | (~(c) & (a)))) + words[11] + (Uint32)(0x895cd7be); (b) = ((b) << (22)) | ((b) >> (32 - (22))); (b) += (c); };
    { (a) += ((((b) & (c)) | (~(b) & (d)))) + words[12] + (Uint32)(0x6b901122); (a) = ((a) << (7)) | ((a) >> (32 - (7))); (a) += (b); };
    { (d) += ((((a) & (b)) | (~(a) & (c)))) + words[13] + (Uint32)(0xfd987193); (d) = ((d) << (12)) | ((d) >> (32 - (12))); (d) += (a); };
    { (c) += ((((d) & (a)) | (~(d) & (b)))) + words[14] + (Uint32)(0xa679438e); (c) = ((c) << (17)) | ((c) >> (32 - (17))); (c) += (d); };
    { (b) += ((((c) & (d)) | (~(c) & (a)))) + words[15] + (Uint32)(0x49b40821); (b) = ((b) << (22)) | ((b) >> (32 - (22))); (b) += (c); };
    { (a) += ((((b) & (d)) | ((c) & ~(d)))) + words[1] + (Uint32)(0xf61e2562); (a) = ((a) << (5)) | ((a) >> (32 - (5))); (a) += (b); };
    { (d) += ((((a) & (c)) | ((b) & ~(c)))) + words[6] + (Uint32)(0xc040b340); (d) = ((d) << (9)) | ((d) >> (32 - (9))); (d) += (a); };
    { (c) += ((((d) & (b)) | ((a) & ~(b)))) + words[11] + (Uint32)(0x265e5a51); (c) = ((c) << (14)) | ((c) >> (32 - (14))); (c) += (d); };
    { (b) += ((((c) & (a)) | ((d) & ~(a)))) + words[0] + (Uint32)(0xe9b6c7aa); (b) = ((b) << (20)) | ((b) >> (32 - (20))); (b) += (c); };
    { (a) += ((((b) & (d)) | ((c) & ~(d)))) + words[5] + (Uint32)(0xd62f105d); (a) = ((a) << (5)) | ((a) >> (32 - (5))); (a) += (b); };
    { (d) += ((((a) & (c)) | ((b) & ~(c)))) + words[10] + (Uint32)(0x02441453); (d) = ((d) << (9)) | ((d) >> (32 - (9))); (d) += (a); };
    { (c) += ((((d) & (b)) | ((a) & ~(b)))) + words[15] + (Uint32)(0xd8a1e681); (c) = ((c) << (14)) | ((c) >> (32 - (14))); (c) += (d); };
    { (b) += ((((c) & (a)) | ((d) & ~(a)))) + words[4] + (Uint32)(0xe7d3fbc8); (b) = ((b) << (20)) | ((b) >> (32 - (20))); (b) += (c); };
    { (a) += ((((b) & (d)) | ((c) & ~(d)))) + words[9] + (Uint32)(0x21e1cde6); (a) = ((a) << (5)) | ((a) >> (32 - (5))); (a) += (b); };
    { (d) += ((((a) & (c)) | ((b) & ~(c)))) + words[14] + (Uint32)(0xc33707d6); (d) = ((d) << (9)) | ((d) >> (32 - (9))); (d) += (a); };
    { (c) += ((((d) & (b)) | ((a) & ~(b)))) + words[3] + (Uint32)(0xf4d50d87); (c) = ((c) << (14)) | ((c) >> (32 - (14))); (c) += (d); };
    { (b) += ((((c) & (a)) | ((d) & ~(a)))) + words[8] + (Uint32)(0x455a14ed); (b) = ((b) << (20)) | ((b) >> (32 - (20))); (b) += (c); };
    { (a) += ((((b) & (d)) | ((c) & ~(d)))) + words[13] + (Uint32)(0xa9e3e905); (a) = ((a) << (5)) | ((a) >> (32 - (5))); (a) += (b); };
    { (d) += ((((a) & (c)) | ((b) & ~(c)))) + words[2] + (Uint32)(0xfcefa3f8); (d) = ((d) << (9)) | ((d) >> (32 - (9))); (d) += (a); };
    { (c) += ((((d) & (b)) | ((a) & ~(b)))) + words[7] + (Uint32)(0x676f02d9); (c) = ((c) << (14)) | ((c) >> (32 - (14))); (c) += (d); };
    { (b) += ((((c) & (a)) | ((d) & ~(a)))) + words[12] + (Uint32)(0x8d2a4c8a); (b) = ((b) << (20)) | ((b) >> (32 - (20))); (b) += (c); };
    { (a) += (((b) ^ (c) ^ (d))) + words[5] + (Uint32)(0xfffa3942); (a) = ((a) << (4)) | ((a) >> (32 - (4))); (a) += (b); };
    { (d) += (((a) ^ (b) ^ (c))) + words[8] + (Uint32)(0x8771f681); (d) = ((d) << (11)) | ((d) >> (32 - (11))); (d) += (a); };
    { (c) += (((d) ^ (a) ^ (b))) + words[11] + (Uint32)(0x6d9d6122); (c) = ((c) << (16)) | ((c) >> (32 - (16))); (c) += (d); };
    { (b) += (((c) ^ (d) ^ (a))) + words[14] + (Uint32)(0xfde5380c); (b) = ((b) << (23)) | ((b) >> (32 - (23))); (b) += (c); };
    { (a) += (((b) ^ (c) ^ (d))) + words[1] + (Uint32)(0xa4beea44); (a) = ((a) << (4)) | ((a) >> (32 - (4))); (a) += (b); };
    { (d) += (((a) ^ (b) ^ (c))) + words[4] + (Uint32)(0x4bdecfa9); (d) = ((d) << (11)) | ((d) >> (32 - (11))); (d) += (a); };
    { (c) += (((d) ^ (a) ^ (b))) + words[7] + (Uint32)(0xf6bb4b60); (c) = ((c) << (16)) | ((c) >> (32 - (16))); (c) += (d); };
    { (b) += (((c) ^ (d) ^ (a))) + words[10] + (Uint32)(0xbebfbc70); (b) = ((b) << (23)) | ((b) >> (32 - (23))); (b) += (c); };
    { (a) += (((b) ^ (c) ^ (d))) + words[13] + (Uint32)(0x289b7ec6); (a) = ((a) << (4)) | ((a) >> (32 - (4))); (a) += (b); };
    { (d) += (((a) ^ (b) ^ (c))) + words[0] + (Uint32)(0xeaa127fa); (d) = ((d) << (11)) | ((d) >> (32 - (11))); (d) += (a); };
    { (c) += (((d) ^ (a) ^ (b))) + words[3] + (Uint32)(0xd4ef3085); (c) = ((c) << (16)) | ((c) >> (32 - (16))); (c) += (d); };
    { (b) += (((c) ^ (d) ^ (a))) + words[6] + (Uint32)(0x04881d05); (b) = ((b) << (23)) | ((b) >> (32 - (23))); (b) += (c); };
    { (a) += (((b) ^ (c) ^ (d))) + words[9] + (Uint32)(0xd9d4d039); (a) = ((a) << (4)) | ((a) >> (32 - (4))); (a) += (b); };
    { (d) += (((a) ^ (b) ^ (c))) + words[12] + (Uint32)(0xe6db99e5); (d) = ((d) << (11)) | ((d) >> (32 - (11))); (d) += (a); };
    { (c) += (((d) ^ (a) ^ (b))) + words[15] + (Uint32)(0x1fa27cf8); (c) = ((c) << (16)) | ((c) >> (32 - (16))); (c) += (d); };
    { (b) += (((c) ^ (d) ^ (a))) + words[2] + (Uint32)(0xc4ac5665); (b) = ((b) << (23)) | ((b) >> (32 - (23))); (b) += (c); };
    { (a) += (((c) ^ ((b) | ~(d)))) + words[0] + (Uint32)(0xf4292244); (a) = ((a) << (6)) | ((a) >> (32 - (6))); (a) += (b); };
    { (d) += (((b) ^ ((a) | ~(c)))) + words[7] + (Uint32)(0x432aff97); (d) = ((d) << (10)) | ((d) >> (32 - (10))); (d) += (a); };
    { (c) += (((a) ^ ((d) | ~(b)))) + words[14] + (Uint32)(0xab9423a7); (c) = ((c) << (15)) | ((c) >> (32 - (15))); (c) += (d); };
    { (b) += (((d) ^ ((c) | ~(a)))) + words[5] + (Uint32)(0xfc93a039); (b) = ((b) << (21)) | ((b) >> (32 - (21))); (b) += (c); };
    { (a) += (((c) ^ ((b) | ~(d)))) + words[12] + (Uint32)(0x655b59c3); (a) = ((a) << (6)) | ((a) >> (32 - (6))); (a) += (b); };
    { (d) += (((b) ^ ((a) | ~(c)))) + words[3] + (Uint32)(0x8f0ccc92); (d) = ((d) << (10)) | ((d) >> (32 - (10))); (d) += (a); };
    { (c) += (((a) ^ ((d) | ~(b)))) + words[10] + (Uint32)(0xffeff47d); (c) = ((c) << (15)) | ((c) >> (32 - (15))); (c) += (d); };
    { (b) += (((d) ^ ((c) | ~(a)))) + words[1] + (Uint32)(0x85845dd1); (b) = ((b) << (21)) | ((b) >> (32 - (21))); (b) += (c); };
    { (a) += (((c) ^ ((b) | ~(d)))) + words[8] + (Uint32)(0x6fa87e4f); (a) = ((a) << (6)) | ((a) >> (32 - (6))); (a) += (b); };
    { (d) += (((b) ^ ((a) | ~(c)))) + words[15] + (Uint32)(0xfe2ce6e0); (d) = ((d) << (10)) | ((d) >> (32 - (10))); (d) += (a); };
    { (c) += (((a) ^ ((d) | ~(b)))) + words[6] + (Uint32)(0xa3014314); (c) = ((c) << (15)) | ((c) >> (32 - (15))); (c) += (d); };
    { (b) += (((d) ^ ((c) | ~(a)))) + words[13] + (Uint32)(0x4e0811a1); (b) = ((b) << (21)) | ((b) >> (32 - (21))); (b) += (c); };
    { (a) += (((c) ^ ((b) | ~(d)))) + words[4] + (Uint32)(0xf7537e82); (a) = ((a) << (6)) | ((a) >> (32 - (6))); (a) += (b); };
    { (d) += (((b) ^ ((a) | ~(c)))) + words[11] + (Uint32)(0xbd3af235); (d) = ((d) << (10)) | ((d) >> (32 - (10))); (d) += (a); };
    { (c) += (((a) ^ ((d) | ~(b)))) + words[2] + (Uint32)(0x2ad7d2bb); (c) = ((c) << (15)) | ((c) >> (32 - (15))); (c) += (d); };
    { (b) += (((d) ^ ((c) | ~(a)))) + words[9] + (Uint32)(0xeb86d391); (b) = ((b) << (21)) | ((b) >> (32 - (21))); (b) += (c); };
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    network_fill_bytes((Uint8 *)words, 0, sizeof(words));
}

void network_encode(unsigned char *bytes, const unsigned int *words, unsigned int length)
{
    unsigned int word;
    unsigned int byte;
    for (word = 0, byte = 0; byte < length; word++, byte += 4) {
        bytes[byte] = (Uint8)words[word];
        bytes[byte + 1] = (Uint8)(words[word] >> 8);
        bytes[byte + 2] = (Uint8)(words[word] >> 16);
        bytes[byte + 3] = (Uint8)(words[word] >> 24);
    }
}

void network_decode(unsigned int *words, const unsigned char *bytes, unsigned int length)
{
    unsigned int word;
    unsigned int byte;
    for (word = 0, byte = 0; byte < length; word++, byte += 4) {
        words[word] = (Uint32)bytes[byte] | ((Uint32)bytes[byte + 1] << 8) |
                      ((Uint32)bytes[byte + 2] << 16) |
                      ((Uint32)bytes[byte + 3] << 24);
    }
}

void network_copy_bytes(unsigned char *destination, const unsigned char *source,
                       unsigned int length)
{
    unsigned int i;
    for (i = 0; i < length; i++) {
        destination[i] = source[i];
    }
}

void network_fill_bytes(unsigned char *destination, int value, unsigned int length)
{
    unsigned int i;
    for (i = 0; i < length; i++) {
        destination[i] = (Uint8)value;
    }
}

unsigned char *network_md_string(const char *text)
{
    MD5_CTX context;
    unsigned int length = strlen(text);
    network_md5_init(&context);
    network_md5_update(&context, (const Uint8 *)text, length);
    network_md5_final(network_md_string_digest, &context);
    return network_md_string_digest;
}
