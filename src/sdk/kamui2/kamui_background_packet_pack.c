/* @unit 0c2c9e40-0c2ca088 @fill 00 @poolalign 16 */
/* Kamui background polygon: pack the header and three vertices into the TA staging buffer. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD reserved, length, words[28];
} Background;
extern Background kamui_background[];

typedef struct {
    float x, y, z;
    KMDWORD uv[2], base, offset;
} BGVertex;
typedef struct {
    KMDWORD head[4];
    BGVertex vertex[3];
} BGParam;

int kamui_pack_background_polygon(const BGParam *pParam)
{
    KMDWORD control;
    unsigned int n;
    unsigned int bTexture, bUV16, bOffset;
    Background *pBG;

    n = 0;
    pBG = kamui_background;
    control = (pParam->head[1] & 0xffc30000) | ((pParam->head[0] & 15) << 22);
    pBG->words[n++] = control;
    pBG->words[n++] = pParam->head[2];
    pBG->words[n++] = pParam->head[3];
    bTexture = (control >> 25) & 1;
    bUV16 = (control >> 22) & 1;
    bOffset = (control >> 24) & 1;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[0].x;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[0].y;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[0].z;
    if (bTexture) {
        pBG->words[n++] = pParam->vertex[0].uv[0];
        if (!bUV16)
            pBG->words[n++] = pParam->vertex[0].uv[1];
        pBG->words[n++] = pParam->vertex[0].base;
        if (bOffset)
            pBG->words[n++] = pParam->vertex[0].offset;
    } else {
        pBG->words[n++] = pParam->vertex[0].base;
    }
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[1].x;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[1].y;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[1].z;
    if (bTexture) {
        pBG->words[n++] = pParam->vertex[1].uv[0];
        if (!bUV16)
            pBG->words[n++] = pParam->vertex[1].uv[1];
        pBG->words[n++] = pParam->vertex[1].base;
        if (bOffset)
            pBG->words[n++] = pParam->vertex[1].offset;
    } else {
        pBG->words[n++] = pParam->vertex[1].base;
    }
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[2].x;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[2].y;
    pBG->words[n++] = *(KMDWORD *)&pParam->vertex[2].z;
    if (bTexture) {
        pBG->words[n++] = pParam->vertex[2].uv[0];
        if (!bUV16)
            pBG->words[n++] = pParam->vertex[2].uv[1];
        pBG->words[n++] = pParam->vertex[2].base;
        if (bOffset)
            pBG->words[n++] = pParam->vertex[2].offset;
    } else {
        pBG->words[n++] = pParam->vertex[2].base;
    }
    pBG->length = n * 4;
    return 0;
}
