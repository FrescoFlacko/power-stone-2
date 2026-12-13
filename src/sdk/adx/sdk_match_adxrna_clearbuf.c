/* @unit 0c2c3100-0c2c3224 @fill 00 */
int rna_discard_data_stub(void);
int mwRnaCreate(int a, int b);
int mwRnaGetNumData(int a);
int mwRnaGetSfreq(int a);
void mwRnaDestroy(int a);
void mwRnaExecServer(void);
void mwRnaFinish(void);
long mwRnaGetBitPerSmpl(int a);
long mwRnaGetOutPan(int a, int b);
long mwRnaGetOutVol(int a);
long mwRnaGetStat(int a);
void mwRnaGetTime(int a, int b, int c);
void mwRnaInit(void);
void mwRnaSetBitPerSmpl(int a, int b);
void mwRnaSetNumChan(int a, int b);
void mwRnaSetOutPan(int a, int b, int c);
void mwRnaSetOutVol(int a, int b);
void mwRnaSetPlaySw(int a, int b);
void mwRnaSetSfreq(int a, int b);
void mwRnaSetStartSmpl(int a, int b);
void mwRnaSetStmHdInfo(int a, int b, int *c);
void mwRnaSetTransSw(int a, int b);
void mwRnaStart(int a);
void mwRnaStop(int a);

void mwRnaInit_thunk(void)
{
    mwRnaInit();
}

void mwRnaFinish_thunk(void)
{
    mwRnaFinish();
}

int mwRnaCreate_thunk(int a, int b)
{
    return mwRnaCreate(a, b);
}

void ADXRNA_Destroy(int a)
{
    mwRnaStop(a);
    mwRnaDestroy(a);
}

void ADXRNA_Start(int a)
{
    mwRnaStart(a);
}

void ADXRNA_Stop(int a)
{
    mwRnaStop(a);
}

void ADXRNA_SetTransSw(int a, int b)
{
    mwRnaSetTransSw(a, b);
}

void ADXRNA_SetPlaySw(int a, int b)
{
    mwRnaSetPlaySw(a, b);
}

void ADXRNA_GetTime(int a, int b, int c)
{
    mwRnaGetTime(a, b, c);
}

int ADXRNA_GetNumData(int a)
{
    return mwRnaGetNumData(a);
}

int ADXRNA_GetNumRoom(void)
{
    return 0x7fffffff;
}

void ADXRNA_GetStat(int a)
{
    mwRnaGetStat(a);
}

void ADXRNA_ExecServer(void)
{
    mwRnaExecServer();
}

void ADXRNA_SetStartSmpl(int a, int b)
{
    mwRnaSetStartSmpl(a, b);
}

void ADXRNA_SetNumChan(int a, int b)
{
    mwRnaSetNumChan(a, b);
}

void ADXRNA_SetSfreq(int a, int b)
{
    mwRnaSetSfreq(a, b);
}

void ADXRNA_SetOutVol(int a, int b)
{
    mwRnaSetOutVol(a, b);
}

void ADXRNA_SetOutPan(int a, int b, int c)
{
    mwRnaSetOutPan(a, b, c);
}

void ADXRNA_SetBitPerSmpl(int a, int b)
{
    mwRnaSetBitPerSmpl(a, b);
}

void ADXRNA_GetSfreq(int a)
{
    mwRnaGetSfreq(a);
}

void ADXRNA_GetOutVol(int a)
{
    mwRnaGetOutVol(a);
}

void ADXRNA_GetOutPan(int a, int b)
{
    mwRnaGetOutPan(a, b);
}

void ADXRNA_GetBitPerSmpl(int a)
{
    mwRnaGetBitPerSmpl(a);
}

int ADXRNA_DiscardData(void)
{
    return rna_discard_data_stub();
}

void ADXRNA_ClearBuf(void)
{
}

void ADXRNA_SetPcmType(void)
{
}

void ADXRNA_SetTotalNumSmpl(void)
{
}

void ADXRNA_SetWavFname(void)
{
}

int ADXRNA_SetStmHdInfo(int a, int b)
{
    int r;
    mwRnaSetStmHdInfo(a, b, &r);
    return r;
}
