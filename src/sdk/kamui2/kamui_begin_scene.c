/* @unit 0c2b6b40-0c2b6d50 @fill 00:0009 @poolalign 32 -extra=a=800 */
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

typedef struct _tagKMSYSTEMCONFIGSTRUCT {
    KMDWORD dwSize;
    KMDWORD flags;
    void *ppSurfaceDescArray;
    KMUINT32 nNumOfFrameBuffer;
    KMUINT32 nTextureMemorySize;
    KMUINT32 nNumOfTextureStruct;
    KMUINT32 nNumOfSmallVQStruct;
    void *pTextureWork;
    KMUINT32 Reserved32;
    KMVERTEXBUFFDESC *pBufferDesc;
    KMUINT32 nNumOfVertexBank;
    KMUINT32 Reserved44[2];
    KMUINT32 nPassDepth;
    KMPASSINFO Pass[8];
} KMSYSTEMCONFIGSTRUCT;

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
extern KMSTATUS kmiQueryFinishAllPacket(void);
extern void kamui_get_display_mode_scale_factors(int nDisplayMode, KMDWORD *pX, KMDWORD *pY, KMBOOLEAN bAntiAlias);
extern void kmySetPassDepth(KMDWORD hNative, KMDWORD x, KMDWORD y, KMUINT32 nPassDepth);
extern int kamui_init_region_array_layout(KMDWORD hNative);
extern void kmySetBGPlane(KMDWORD hNative);
extern void kamui_enable_horizontal_scaler(KMDWORD hNative, KMBOOLEAN bAntiAlias);
extern void kamui_set_vertical_scale_mode(KMDWORD hNative, int nVirticalFilter);
extern KMSTATUS kmiFLWCTRLGetRenderPacket(KMVERTEXBUFFDESC *pBufferDesc, KMDWORD nMode);
extern void _builtin_prefetch(void *);

#define KM_MAX_DISPLAY_LIST 5
#define KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA 0x00000004

KMSTATUS kmBeginScene(KMSYSTEMCONFIGSTRUCT *pSystemConfig)
{
    KMSTATUS status;
    KMDWORD i, x, y;

    if (pSystemConfig->flags & 0x10) {
        if (!gd_callback_state.bSeparatedVBuf) {
            for (i = 0; i < KM_MAX_DISPLAY_LIST; i++)
                gd_callback_state.bank[0].pass[0].pListBase[i] = gd_callback_state.BaseAddressShadow[0][i];
            gd_callback_state.bank[0].pass[1].pListBase[pSystemConfig->Pass[0].nDirectTransferList] =
                gd_callback_state.bank[0].pass[0].pListBase[pSystemConfig->Pass[0].nDirectTransferList];
            gd_callback_state.bank[0].pass[0].pListBase[pSystemConfig->Pass[0].nDirectTransferList] = (KMDWORD *)0x10000000;
        }
        while (kmQueryFinishLastTextureDMA() != 0)
            ;
    }
    if ((gd_callback_state.ListState.flags & 3) == 0) {
        gd_callback_state.ListState.flags &= ~3;
        gd_callback_state.ListState.flags |= 1;
        if (gd_callback_state.UpdateFlag) {
            while (kmiQueryFinishAllPacket() != 0)
                ;
            if (gd_callback_state.UpdateFlag & 1) {
                for (i = 0; i < 2; i++) {
                    kamui_get_display_mode_scale_factors(gd_callback_state.nDisplayMode, &x, &y, gd_callback_state.bAntiAlias);
                    kmySetPassDepth(gd_callback_state.native[i], x, y, pSystemConfig->nPassDepth);
                    kamui_init_region_array_layout(gd_callback_state.native[i]);
                    kmySetBGPlane(gd_callback_state.native[i]);
                }
            }
            if (gd_callback_state.UpdateFlag & 2) {
                for (i = 0; i < 2; i++) {
                    KMDWORD hNative = gd_callback_state.native[i];
                    kamui_enable_horizontal_scaler(hNative, gd_callback_state.bAntiAlias);
                    kamui_set_vertical_scale_mode(hNative, gd_callback_state.nVirticalFilter);
                }
            }
            gd_callback_state.UpdateFlag = 0;
        }
        gd_callback_state.ListState.ListType = 0;
        gd_callback_state.ListState.nCurrentPass = 0;
        pSystemConfig->pBufferDesc->pPassInfo = pSystemConfig->Pass;
        gd_callback_state.nRenderPacketMode = 0;
        if (pSystemConfig->flags & 0x10) {
            gd_callback_state.nRenderPacketMode = 1;
            if (pSystemConfig->flags & 0x100000)
                pSystemConfig->pBufferDesc->pCurrentListState->flags |= KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA;
        } else {
            pSystemConfig->pBufferDesc->pCurrentListState->flags &= ~KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA;
        }
        if (pSystemConfig) {
            if (!(pSystemConfig->flags & 0x20))
                gd_callback_state.bAutoSort = 1;
            else
                gd_callback_state.bAutoSort = 0;
        }
        status = kmiFLWCTRLGetRenderPacket(pSystemConfig->pBufferDesc, gd_callback_state.nRenderPacketMode);
    } else {
        status = 0xeeee;
    }
    return status;
}
