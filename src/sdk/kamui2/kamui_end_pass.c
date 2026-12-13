/* @unit 0c2b6d60-0c2b6ee8 @fill 00 @shc 5.1r13 -extra=a=800 */

typedef unsigned long KMDWORD;
typedef unsigned int  KMUINT32;
typedef int           KMINT32;
typedef int           KMBOOLEAN;
typedef int           KMSTATUS;
typedef int           KMDEVICE;
typedef int           KMLATENCYMODEL;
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
    KMDWORD *pCurrentPtr;
    KMDWORD *pGlobalParam;
    KMCURRENTLISTSTATE *pCurrentListState;
    KMVERTEXBUFFERPOINTER **ppBuffer;
    KMDWORD *pFirstPassPtr;
    KMDWORD nMaxBank;
    KMPASSINFO *pPassInfo;
    KMDWORD Reserved3;
} KMVERTEXBUFFDESC;

typedef struct _tagKMIEXTENSION {
    KMDEVICE Device;
    char *pszCopyrightString;
    char *pszVersionString;
    int nDisplayMode;
    KMBOOLEAN bDither;
    KMBOOLEAN bAntiAlias;
    int nBpp;
    KMDWORD UpdateFlag;
    int nVirticalFilter;
    KMINT32 nVirticalFilterMode;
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
} KMIEXTENSION;

extern KMIEXTENSION gd_callback_state;
typedef struct _tagKMFLOWCTRLEXTENSION {
    KMDWORD dwLatencyModel;
} KMFLOWCTRLEXTENSION;

extern volatile KMFLOWCTRLEXTENSION kmi_flowctrl_extension;

KMSTATUS kmiFLWCTRLFinalizePass(KMVERTEXBUFFDESC *pBufferDesc);
KMSTATUS kmyEnableASyncCopy(KMBOOLEAN bEnable);

#define KM_MAX_DISPLAY_LIST      5
#define KM_MAX_DISPLAY_LIST_PASS 8
#define KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA 0x00000004
#define KM_LATENCYMODEL_2V       1

KMSTATUS kmEndPass(KMVERTEXBUFFDESC *pVertexBuffDesc)
{
    KMSTATUS status;
    KMDWORD nPreviousPass, nCurrentPass, ListType;

    status = kmiFLWCTRLFinalizePass(pVertexBuffDesc);

    nPreviousPass = pVertexBuffDesc->pCurrentListState->nCurrentPass;

    pVertexBuffDesc->pCurrentListState->nCurrentPass++;

    pVertexBuffDesc->pPassInfo++;

    nCurrentPass = pVertexBuffDesc->pCurrentListState->nCurrentPass;

    if (!gd_callback_state.bSeparatedVBuf) {
        if (nCurrentPass < pVertexBuffDesc->pCurrentListState->nMaxPass) {
            for (ListType = 0; ListType < KM_MAX_DISPLAY_LIST; ListType++) {
                if (kmi_flowctrl_extension.dwLatencyModel == KM_LATENCYMODEL_2V) {
                    if (ListType == gd_callback_state.nDirectTransferList[nCurrentPass]) {
                        if (nCurrentPass < (KM_MAX_DISPLAY_LIST_PASS - 1)) {
                            if (ListType != gd_callback_state.nDirectTransferList[nPreviousPass]) {
                                gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nCurrentPass + 1].pListBase[ListType]
                                    = gd_callback_state.CurrentBank[nPreviousPass].pListBase[ListType];
                            } else {
                                gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nCurrentPass + 1].pListBase[ListType]
                                    = gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nCurrentPass].pListBase[ListType];
                            }
                        }
                        gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nCurrentPass].pListBase[ListType]
                            = (KMDWORD *)0x10000000;
                    } else {
                        if (ListType != gd_callback_state.nDirectTransferList[nPreviousPass]) {
                            gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nCurrentPass].pListBase[ListType]
                                = gd_callback_state.CurrentBank[nPreviousPass].pListBase[ListType];
                        }
                    }
                } else {
                    gd_callback_state.bank[gd_callback_state.ListState.VertexBank].pass[nCurrentPass].pListBase[ListType]
                        = gd_callback_state.CurrentBank[nPreviousPass].pListBase[ListType];
                }
            }
        }
    }

    if (pVertexBuffDesc->pCurrentListState->flags & KM_VERTEX_LIST_SUPRESS_TEXTURE_DMA) {
        kmyEnableASyncCopy(1);
    }
    return status;
}
