/* @unit 0c2b4014-0c2b4110 @fill 00 */

void ADXERR_Finish(void);
int ADXF_Init(void);
int adx_reset_lock_depth(void);
void adxsjd_init_pool(void);
int adxstm_init_pool(void);
void SJMEM_Init(void);
void SJRBF_Init(void);
void SJUNI_Init(void);
extern void *memset(void *, int, unsigned int);
extern const char adx_rna_error_message[];
extern unsigned char adx_player_table[1120];
extern void mwRnaErrEntryFunc_thunk(void (*)(int, int), int);
int mwRnaInit_thunk(void);
extern void ADXERR_CallErrFunc(const char *, ...);
int ADXF_Finish(void);
void adx_error_init_callback_state(void);
void adxsjd_finish_pool(void);
void adxstm_finish(void);
void SJMEM_Finish(void);
void SJRBF_Finish(void);
void SJUNI_Finish(void);
int mwRnaFinish_thunk(void);

void adxini_rnaerr_cbfn(int unused, int error)
{
    ADXERR_CallErrFunc(adx_rna_error_message, error);
}

void adx_subsystem_init(void)
{
    ADXF_Init();
    SJUNI_Init();
    SJRBF_Init();
    SJMEM_Init();
    adx_reset_lock_depth();
    mwRnaInit_thunk();
    adxstm_init_pool();
    adxsjd_init_pool();
    ADXERR_Finish();
    mwRnaErrEntryFunc_thunk(adxini_rnaerr_cbfn, 0);
    memset(adx_player_table, 0, sizeof(adx_player_table));
}

void adx_subsystem_init_alias(void)
{
    adx_subsystem_init();
}

void adx_subsystem_finish(void)
{
    adx_error_init_callback_state();
    adxsjd_finish_pool();
    adxstm_finish();
    mwRnaFinish_thunk();
    SJMEM_Finish();
    SJRBF_Finish();
    SJUNI_Finish();
    ADXF_Finish();
}
