/* @unit 0c2b69a0-0c2b6b40 @fill 00:0000 @poolalign 32 -extra=a=800 */
typedef unsigned long KMDWORD;
typedef unsigned int  KMUINT32;
typedef int           KMBOOLEAN;
typedef int           KMSTATUS;
typedef float         KMFLOAT;

typedef struct _tagKMCURRENTLISTSTATE {
    KMDWORD ListType;
    KMDWORD GlobalParamSize;
    KMDWORD VertexType;
    KMDWORD VertexBank;
    KMDWORD nCurrentPass;
    KMDWORD nMaxPass;
    KMDWORD flags;
} KMCURRENTLISTSTATE;

typedef struct _tagKMVERTEXBUFFERPOINTER {
    KMDWORD *pListBase[5];
} KMVERTEXBUFFERPOINTER;

typedef struct _tagKMPASSINFO {
    KMDWORD  dwRegionArrayFlag;
    KMDWORD *pVertexBuffer;
    KMUINT32 nVertexBufferSize;
    KMUINT32 nDirectTransferList;
    KMFLOAT  fBufferSize[5];
    KMDWORD  dwOPBSize[5];
} KMPASSINFO;

typedef struct _tagKMVERTEXBUFFDESC {
    KMVERTEXBUFFERPOINTER *pCurrentBank;
    KMDWORD *pGlobalParam;
    KMCURRENTLISTSTATE *pCurrentListState;
    KMVERTEXBUFFERPOINTER **ppBuffer;
    KMDWORD *pFirstPassPtr;
    KMDWORD nMaxBank;
    KMPASSINFO *pPassInfo;
    KMDWORD Reserved3;
} KMVERTEXBUFFDESC;

typedef struct _tagKMIEXTENSION {
    int Device;
    char *pszCopyrightString;
    char *pszVersionString;
    int nDisplayMode;
    KMBOOLEAN bDither;
    KMBOOLEAN bAntiAlias;
    int nBpp;
    KMDWORD UpdateFlag;
    int nVirticalFilter;
    int nVirticalFilterMode;
    KMBOOLEAN bFlickerFilter;
    KMBOOLEAN bStripBuffer;
    KMDWORD nMaxBank;
    KMCURRENTLISTSTATE ListState;
    KMDWORD GlobalParam[16 + 8];
    KMVERTEXBUFFERPOINTER CurrentBank[8];
    KMVERTEXBUFFERPOINTER *pBases[8];
    struct _tagKMIBUFFARRAY {
        KMVERTEXBUFFERPOINTER pass[8];
    } bank[8];
    KMDWORD *BaseAddressShadow[8][5];
    KMDWORD nDirectTransferList[8];
    KMDWORD nVertexBufferSize[8][5];
    KMBOOLEAN bSeparatedVBuf;
    KMDWORD Reserved2004;
    KMDWORD native[2];
    KMDWORD frame[4];
    KMDWORD nRenderPacketMode;
    KMDWORD Reserved2036[88];
    KMDWORD bAutoSort;
} KMIEXTENSION;

extern KMIEXTENSION gd_callback_state;

extern KMSTATUS kmQueryFinishLastTextureDMA(void);
extern KMSTATUS kmyEnableASyncCopy(KMBOOLEAN bEnable);
extern KMSTATUS kmiFLWCTRLStartPass(KMVERTEXBUFFDESC *pBufferDesc);
extern KMSTATUS kmyGetPassInfo(KMDWORD hNative, KMDWORD nPass, KMDWORD *pInfo);
extern KMSTATUS kamui_separate_pass_info(KMDWORD info, KMDWORD *pOpaque, KMDWORD *pOpaqueMod, KMDWORD *pTrans,
                             KMDWORD *pTransMod, KMDWORD *pPunchThrough);
extern void _builtin_prefetch(void *);

#define KM_MAX_DISPLAY_LIST 5
#define KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA 0x00000004

int kmBeginPass(KMVERTEXBUFFDESC *pBufferDesc)
{
    KMSTATUS status;
    KMDWORD nPass, i;
    KMDWORD info, lists[KM_MAX_DISPLAY_LIST];

    nPass = pBufferDesc->pCurrentListState->nCurrentPass;
    pBufferDesc->pCurrentBank = &gd_callback_state.CurrentBank[nPass];
    if (pBufferDesc->pCurrentListState->flags & KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA) {
        while (kmQueryFinishLastTextureDMA() != 0)
            ;
        kmyEnableASyncCopy(0);
    }
    for (i = 0; i < KM_MAX_DISPLAY_LIST; i++)
        gd_callback_state.CurrentBank[nPass].pListBase[i] =
            gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nPass].pListBase[i];
    status = kmiFLWCTRLStartPass(pBufferDesc);
    kmyGetPassInfo(gd_callback_state.native[0], pBufferDesc->pCurrentListState->nCurrentPass, &info);
    kamui_separate_pass_info(info, &lists[0], &lists[1], &lists[2], &lists[3], &lists[4]);
    for (i = 0; i < KM_MAX_DISPLAY_LIST; i++) {
        if (lists[i]) {
            KMDWORD **p = &pBufferDesc->pCurrentBank->pListBase[i];
            KMDWORD address;
            register KMDWORD *queue = (KMDWORD *)(((address = (KMDWORD)*p) & 0x03ffffff) | 0xe0000000);
            *(KMDWORD *)0xff000038 = *(KMDWORD *)0xff00003c = address >> 24;
            *queue++ = 0x808c0002 | (i << 24);
            *queue++ = 0x80000000;
            *queue++ = 0x20800000;
            _builtin_prefetch(queue);
            *p += 8;
        }
    }
    return status;
}
