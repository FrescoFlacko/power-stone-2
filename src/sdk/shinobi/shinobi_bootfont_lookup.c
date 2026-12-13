/* @unit 0c2b33ec-0c2b384e @fill 00 */
/* Shinobi boot-ROM font lookup (sg_btfnt.h): glyph offsets, glyph size and Shift-JIS classification. */

/* Boot ROM font offsets (sg_btfnt.h) */
#define ASCII_24_OFS   0
#define WEST_24_OFS    3456
#define JISX_24_OFS    6912
#define KANA_24_OFS    10368
#define LVL1_24_OFS    57744
#define LVL2_24_OFS    274320
#define GAIJ_24_OFS    0x7e900
#define VMSICON_OFS    0x7ef30
#define SIZE_HAN       36
#define SIZE_ZEN       72
#define ICON_SIZE      128
#define FIRSTINDEX_LVL1 1410
#define FIRSTINDEX_LVL2 4418
#define SJIS_GETA      ((short)0x81ac)

typedef struct {
    unsigned char width;
    unsigned char height;
} SYS_BT_FNT_INFO;

int syBtFntGetGaijAddr(int, short);
int syBtFntGetIconAddr(int, short);
int syBtFntGetFontAddr(int, short);
int syBtFntCheckCode(short);
int syBtFntSjis2Jis(short);

int syBtFntGetAddr(int set, short code)
{
    int addr;
    switch (set) {
    case 5:
        addr = syBtFntGetGaijAddr(set, code);
        break;
    case 6:
        addr = syBtFntGetIconAddr(set, code);
        break;
    default:
        addr = syBtFntGetFontAddr(set, code);
        break;
    }
    return addr;
}

int syBtFntGetGaijAddr(int set, short code)
{
    int addr = GAIJ_24_OFS;
    if ((code >= 0) && (21 >= code))
        addr += code * SIZE_ZEN;
    return addr;
}

int syBtFntGetIconAddr(int set, short code)
{
    int addr = VMSICON_OFS;
    if ((code >= 0) && (code <= 128))
        addr += code * ICON_SIZE;
    return addr;
}

int syBtFntGetFontAddr(int set, short code)
{
    int type;
    int addr;
    short jis, hi, lo;
    int index;

    type = syBtFntCheckCode(code);
    switch (type) {
    case -1:
        addr = KANA_24_OFS;
        break;
    case -2:
        switch (set) {
        case 0: case 1:
            addr = KANA_24_OFS;
            break;
        case 2: case 3: case 4:
            code = SJIS_GETA;
            jis = syBtFntSjis2Jis(code);
            hi = (unsigned char)(jis >> 8);
            lo = (unsigned char)jis;
            index = (hi - 0x21) * 94 + lo - 0x21;
            addr = KANA_24_OFS + index * SIZE_ZEN;
            break;
        case 8: case 9:
            addr = KANA_24_OFS;
            break;
        }
        break;
    case 0:
        switch (set) {
        case 0:
            if ((code & 0x80) == 0) {
                if (code == 0x20)
                    addr = KANA_24_OFS;
                else
                    addr = ASCII_24_OFS + (code - 0x20) * SIZE_HAN;
            } else {
                addr = WEST_24_OFS + (code - 0xa0) * SIZE_HAN;
            }
            break;
        case 1: case 2: case 3: case 4:
            if ((code & 0x80) == 0) {
                switch (code) {
                case 0x20:
                    addr = KANA_24_OFS;
                    break;
                case 0x5c:
                    addr = ASCII_24_OFS + (0x7f - 0x20) * SIZE_HAN;
                    break;
                case 0x7e:
                    code = 0x20;
                default:
                    addr = ASCII_24_OFS + (code - 0x20) * SIZE_HAN;
                    break;
                }
            } else {
                addr = JISX_24_OFS + (code - 0xa0) * SIZE_HAN;
            }
            break;
        case 8: case 9:
            addr = KANA_24_OFS;
            break;
        }
        break;
    case 1:
        switch (set) {
        case 0: case 1:
            addr = KANA_24_OFS;
            break;
        case 2: case 3: case 4:
            jis = syBtFntSjis2Jis(code);
            hi = (unsigned char)(jis >> 8);
            lo = (unsigned char)jis;
            index = (hi - 0x21) * 94 + lo - 0x21;
            addr = KANA_24_OFS + index * SIZE_ZEN;
            break;
        case 8: case 9:
            addr = KANA_24_OFS;
            break;
        }
        break;
    case 2:
        switch (set) {
        case 0: case 1:
            addr = KANA_24_OFS;
            break;
        case 2:
            code = SJIS_GETA;
            jis = syBtFntSjis2Jis(code);
            hi = (unsigned char)(jis >> 8);
            lo = (unsigned char)jis;
            index = (hi - 0x21) * 94 + lo - 0x21;
            addr = KANA_24_OFS + index * SIZE_ZEN;
            break;
        case 3: case 4:
            jis = syBtFntSjis2Jis(code);
            hi = (unsigned char)(jis >> 8);
            lo = (unsigned char)jis;
            index = (hi - 0x21) * 94 + lo - 0x21;
            addr = LVL1_24_OFS + (index - FIRSTINDEX_LVL1) * SIZE_ZEN;
            break;
        case 8: case 9:
            addr = KANA_24_OFS;
            break;
        }
        break;
    case 3:
        switch (set) {
        case 0: case 1:
            addr = KANA_24_OFS;
            break;
        case 2: case 3:
            code = SJIS_GETA;
            jis = syBtFntSjis2Jis(code);
            hi = (unsigned char)(jis >> 8);
            lo = (unsigned char)jis;
            index = (hi - 0x21) * 94 + lo - 0x21;
            addr = KANA_24_OFS + index * SIZE_ZEN;
            break;
        case 4:
            jis = syBtFntSjis2Jis(code);
            hi = (unsigned char)(jis >> 8);
            lo = (unsigned char)jis;
            index = (hi - 0x21) * 94 + lo - 0x21;
            addr = LVL2_24_OFS + (index - FIRSTINDEX_LVL2) * SIZE_ZEN;
            break;
        case 8: case 9:
            addr = KANA_24_OFS;
            break;
        }
        break;
    }
    return addr;
}

void syBtFntGetInfo(int set, short code, SYS_BT_FNT_INFO *info)
{
    int type;
    info->width = 0;
    info->height = 0;
    type = syBtFntCheckCode(code);
    switch (set) {
    case 0: case 1: info->width = 12; break;
    case 2: case 3: case 4:
        switch (type) {
        case 0: case -1: info->width = 12; break;
        case 1: case -2: default: info->width = 24; break;
        }
        break;
    case 8: case 9: return;
    case 5: info->width = 24; break;
    case 6: info->width = 32; info->height = 32; return;
    default: return;
    }
    info->height = 24;
}

int syBtFntCheckCode(short code)
{
    if ((code & 0xff00) == 0) {
        if ((code & 0x60) == 0 || code == 0x7f)
            return -1;
        else
            return 0;
    }
    if ((0x8397 <= (unsigned short)code && (unsigned short)code <= 0x889e)
        | ((code & 0xff) == 0x7f) | ((code & 0xff) >= 0xfd) | !((code & 0xff) > 0x3f)
        | ((code & 0x6000) == 0x2000) | ((code & 0x6000) == 0x4000)
        | ((code & 0xff00) == 0x8000) | ((code & 0x8000) == 0))
        return -2;
    if ((unsigned short)code <= 0x8396)
        return 1;
    if ((unsigned short)code <= 0x9872)
        return 2;
    if ((unsigned short)code <= 0xeaa4)
        return 3;
    return -2;
}

int syBtFntSjis2Jis(short code)
{
    unsigned int hi = (code >> 8) & 0xff;
    unsigned int lo = code & 0xff;
    if (!(hi & 0x80)) return 0x2121;
    if ((hi & 0x60) == 0) hi -= 0x70;
    else if ((hi & 0x60) == 0x60) hi -= 0xb0;
    else return 0x2121;
    hi += hi;
    if (lo >= 0x80) lo--;
    if (lo >= 0x9e) lo -= 0x5e;
    else hi--;
    lo -= 0x1f;
    return (hi << 8) | lo;
}
