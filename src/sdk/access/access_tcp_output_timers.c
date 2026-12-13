/* @unit 0c18ffa4-0c19106c @fill 00 */
/* Access TCP output and timers (tcp.c, 0c18ffa4-0c19106c): an older revision of
 * sonic-adventure-2/sdk/access/tcp.c, preprocessed against SA2's headers.
 * This revision has no loopback source-address test in TCP_SendDirect/TCP_Rawsend,
 * resumes a split send with sync_restore/pump/save instead of the PPP card test, and
 * compares the persist-path sequence advance unsigned. */
int AT_CardProbe(void);
int AT_GetCardType(void);
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef int Int;
typedef float Float;
typedef Sint32 Bool;
typedef Uint32 MDM;
typedef Uint32 MD_DEVICE;
typedef struct {
    char Dtr, Rts, CharLen, Parity, StopBit, SetBreak, LineSpeed;
    char Cts, Dsr, Ri, Dcd, Brk;
} MDS_DCB;
enum {
    MDD_MCR_DTR_OFF = 0,
    MDD_MCR_DTR_ON = 1,
    MDD_MCR_RTS_OFF = 0,
    MDD_MCR_RTS_ON = 2,
    MDD_LCR_CHARLEN_7 = 2,
    MDD_LCR_CHARLEN_8 = 3,
    MDD_LCR_PARITY_NONE = 0,
    MDD_LCR_PARITY_ODD = 8,
    MDD_LCR_PARITY_EVEN = 24,
    MDD_LCR_STOPBIT_1B = 0,
    MDD_LCR_STOPBIT_2B = 4
};
enum {
    MDD_LINESPEED_300 = 1,
    MDD_LINESPEED_1200 = 2,
    MDD_LINESPEED_2400 = 3,
    MDD_LINESPEED_4800 = 4,
    MDD_LINESPEED_9600 = 6,
    MDD_LINESPEED_14400 = 8,
    MDD_LINESPEED_19200 = 10,
    MDD_LINESPEED_38400 = 27,
    MDD_LINESPEED_57600 = 46,
    MDD_LINESPEED_115200 = 51,
    MDD_LINESPEED_230400 = 53,
    MDD_LINESPEED_460800 = 54
};
enum { MDD_DEVICE_SCIF, MDD_DEVICE_G2_MODEM, MDD_DEVICE_UART };
extern const Uint16 mdgMdmAPIVer[2];
extern const char *mdgMdmAPIBuild;
void mdmDropDtr(MDM handle);
void mdmEnableDtr(MDM handle);
int mdmRxAvailSize(MDM handle);
int mdmRxFreeSize(MDM handle);
int mdmTxAvailSize(MDM handle);
int mdmTxFreeSzie(MDM handle);
void mdmInit(char *tx, char *rx, int tx_size, int rx_size);
MDM mdmOpen(MD_DEVICE device);
int mdmRead(MDM handle, char *buffer, int size);
int mdmWrite(MDM handle, char *buffer, int size);
void mdmSetCommState(MDS_DCB state);
void mdmSetCommState2(MDM handle, MDS_DCB state);
void mdmGetCommState(MDS_DCB *state);
void mdmGetCommState2(MDM handle, MDS_DCB *state);
void mdmPurgeTxBuffer(MDM handle);
void mdmPurgeRxBuffer(MDM handle);
void mdmClose(MDM handle);
void mdmFinish(void);
void mdmSelectDevice(MD_DEVICE device);
typedef struct AvepppSerialParam {
    short speed, stop, parity, databit, flow;
    long reserved_1, reserved_2;
} AvepppSerialParam;
typedef struct AvepppTelephoneParam {
    short dialtype, outside_line, timeout, dial_retry, dial_interval;
    char *outside_number;
    long reserved_1, reserved_2;
} AvepppTelephoneParam;
typedef struct AvepppConnectionParam {
    unsigned long his_ip, my_ip;
    short recognize, mru;
    long magic_number;
    short acfcomp, protocomp, vjcomp;
    long reserved_1, reserved_2;
} AvepppConnectionParam;
typedef struct AvepppOpenParam {
    AvepppSerialParam *serial;
    AvepppTelephoneParam *telephone;
    AvepppConnectionParam *pppconection;
    char *login_script1, *login_script2, *telephone_number, *login, *password,
        *signup;
    long reserved_1, reserved_2;
} AvepppOpenParam;
enum {
    AvepppConnectUnused,
    AvepppConnectOpenStandby,
    AvepppConnectDialing,
    AvepppConnectAuthen,
    AvepppConnectEstablished,
    AvepppConnectDisconnected,
    AvepppConnectCloseStandby,
    AvepppConnectOnhooking,
    AvepppConnectFail
};
enum {
    AvepppErrorNon,
    AvepppErrorModem,
    AvepppErrorBusy,
    AvepppErrorNoDialTone,
    AvepppErrorScript,
    AvepppErrorLcp,
    AvepppErrorAuth,
    AvepppErrorIpcp,
    AvepppErrorTcp
};
typedef struct AvepppStatus {
    unsigned long his_ip, my_ip;
    short phase;
    long baud_rate;
    short port_inuse, last_error;
} AvepppStatus;
short AvepppInitialize2(char *tx, char *rx, int tx_size, int rx_size);
short AvepppInitialize(void);
void AvepppSetDisconnectScript(char *script);
void AvepppTerminate(void);
short AvepppOpen(const AvepppOpenParam *param);
short AvepppClose(short handle);
short AvepppGetStatus(AvepppStatus *status);
void AvepppSetDns(long myip, long hisip, long mydns1, long mydns2, long hisdns1,
                  long hisdns2);
void AvepppGetDns(long *myip, long *hisip, long *mydns1, long *mydns2,
                  long *hisdns1, long *hisdns2);
extern long PPP_ConnectionStatus, PPP_LastError, PPP_ComUsing;
extern long PP_ParamMyIp, PP_ParamHisIp;
extern long PP_ParamMyDns1, PP_ParamMyDns2, PP_ParamHisDns1, PP_ParamHisDns2;
extern char store_login_script3[512];
extern MD_DEVICE ppp_modem_device;
extern char ppp_rx_storage[3200];
extern char ppp_tx_storage[3200];
enum { PPP_RX_AVAILABLE, PPP_RX_FREE, PPP_TX_AVAILABLE, PPP_TX_FREE };
int ppp_modem_buffer_size(int query);
int ppp_set_modem_device(MD_DEVICE device);
void ppp_ini_recv_buff(void);
enum { PPPCALL_OPEN, PPPCALL_CLOSE, PPPCALL_STATUS, PPPCALL_COUNTERS };
int pppcall(int command, const AvepppOpenParam *parameters, void *result);
typedef struct _AT_Vptr {
    Uint32 buff;
    Uint8 type;
} AT_Vptr;
typedef struct {
    Sint16 len;
    AT_Vptr vptr;
} AT_VptrArray;
typedef struct _AT_MaxBuffs {
    Sint32 bufnum;
    Sint32 total_len;
    AT_VptrArray buffers[12];
} AT_MaxBuffs;
struct tcp_pseudo {
    Uint32 src;
    Uint32 dst;
    Uint8 zero;
    Uint8 proto;
    Uint16 len;
};
typedef struct tcp_route_entry {
    Uint32 dst;
    Uint32 mask;
    Uint32 gateway;
    Uint16 metric;
    Uint16 flags;
    Sint32 refcnt;
    Sint32 ifno;
    Uint8 redirect;
    Uint8 kind;
} RtEntry;
typedef struct tcp_route_cache {
    RtEntry *rt;
    Uint32 gateway;
} RtCache;
struct sock_addr {
    Uint32 addr;
    Uint16 local_port;
    Uint16 peer_port;
};
struct route_info {
    Uint32 gateway;
    Uint32 addr;
    Sint32 ifno;
    Uint32 mtu;
};
extern RtEntry route_table[32];
extern Uint32 icb_struct_size;
extern Sint32 tcpQueNotAvailCt;
int IP_Init(void);
int IP_ClearRoutingTable(void);
int IP_InitIfconfig(int unit);
int IP_IfDown(int unit);
int IP_CleanFragmentAll(void);
Sint32 IP_Recv(Uint8 *data, Sint32 size, Uint16 offset, Sint32 ifno);
Uint16 IP_Chksum(void *data, Sint32 count);
Sint32 IP_IsLocalloopback(Uint32 ip, Sint32 ifno);
extern Uint32 ucb_struct_size;
Sint32 UDP_Init(void);
Sint32 UDP_Recv(AT_MaxBuffs *packet, Uint16 ip_header_size, Uint32 src,
                Uint32 dst);
Sint32 UDP_ComeIcmpUnreach(Uint16 port, Uint32 address, Uint8 code);
int IP_ComeIcmpRedirect(Uint32 destination, Uint32 gateway, Uint16 flags,
                        Uint32 source);
RtEntry *IP_GetRouteEntry(Uint32 destination);
int IP_GetRouteAddr(Uint32 destination, RtCache *route,
                    struct route_info *info);
Sint32 net_ipv4_send_datagram(AT_MaxBuffs *buffers, Uint32 destination, Uint8 raw, Uint8 ttl,
               Uint8 service, Uint8 dont_fragment, Uint16 options_size,
               void *options, Uint8 protocol, Sint32 flags);
void access_ip_free_route(RtCache *route);
RtEntry *access_ip_route_search(Uint32 destination);
Uint32 access_ip_get_myaddr_route(RtEntry *route);
Sint32 IP_IsBroadcast(Uint32 address, Sint32 interface_number);
Uint16 access_udp_checksum(struct tcp_pseudo *pseudo, AT_MaxBuffs *buffers,
                  Sint32 reverse);
typedef union at_nint32 {
    Uint32 u32;
    Uint8 b[4];
} AT_NINT32;
typedef union at_nint16 {
    Uint16 u16;
    Uint8 b[2];
} AT_NINT16;
typedef struct _AT_config {
    AT_NINT32 ip_addr, netmask, broadcast;
} AT_config;
typedef void (*AT_asr)(Sint16 handle, Sint16 event);
typedef struct _AT_setasr {
    Sint16 nh;
    AT_asr asraddr;
} AT_setasr;
typedef struct _AT_configptr {
    void *config_ptr;
} AT_configptr;
typedef struct _AT_ifconfigparam {
    Sint16 if_num;
    AT_NINT32 ip_addr, netmask, broadcast;
} AT_ifconfigupparam;
typedef struct _AT_ifconfigdownparam {
    Sint16 if_num;
} AT_ifconfigdownparam;
typedef struct _AT_addrtparam {
    AT_NINT32 dstaddr, gtwayaddr;
    Sint16 reserve;
} AT_addrtparam;
typedef struct _AT_delrtparam {
    AT_NINT32 dstaddr, gtwayaddr;
} AT_delrtparam;
typedef struct _AT_UDPPRM {
    Sint16 handle;
    void *buf;
    Sint16 len;
    AT_NINT32 srcaddr;
    AT_NINT16 srcport;
    Uint8 *usrbuff;
} AT_UDPPRM;
typedef Sint16 (*AT_udp_receiver)(Sint16 status, AT_UDPPRM *packet);
typedef struct _AT_uopenparam {
    AT_NINT32 youraddr;
    AT_NINT16 yourport, myport;
    Uint8 reserve1, ttl, svctype, df_flag;
    Sint16 reserve2;
    void *reserve3;
    AT_asr asraddr;
    AT_udp_receiver receiver;
} AT_uopenparam;
typedef struct _AT_usendparam {
    Sint16 nh;
    AT_NINT32 youraddr;
    AT_NINT16 yourport;
    Uint8 bufnum;
    struct {
        Sint16 len;
        Uint8 *buf;
    } buffers[1];
} AT_usendparam;
typedef struct _AT_openparam {
    AT_NINT32 youraddr;
    AT_NINT16 yourport, myport;
    Uint8 reserve1, ttl, svctype, df_flag;
    Sint16 reserve2;
    void *reserve3;
    AT_asr asraddr;
} AT_openparam;
typedef struct _AT_popenparam {
    AT_NINT32 youraddr;
    AT_NINT16 yourport, myport;
    Uint8 reserve1, ttl, svctype, df_flag;
    Sint16 reserve2;
    void *reserve3;
} AT_popenparam;
typedef void (*AT_accept_notify)(Sint16, Sint16, Uint32, Uint16, Uint16);
typedef struct _AT_acceptparam {
    Sint16 nh;
    AT_accept_notify notifyaddr;
    AT_asr asraddr;
} AT_acceptparam;
typedef struct _AT_getaddr_r {
    AT_NINT32 ipaddr;
    AT_NINT16 myport, yourport;
} AT_getaddr_r;
typedef struct _AT_nhparam {
    Sint16 nh;
} AT_nhparam;
typedef struct _AT_stat_r {
    Uint16 stat, reserve, sendwin, recvwin;
} AT_stat_r;
typedef void (*AT_send_notify)(Sint16, Sint16);
typedef void (*AT_receive_notify)(Sint16, Sint16, Sint16);
typedef void (*AT_sendf_notify)(Sint16, Sint16, Uint8 *);
typedef struct _AT_sendparam {
    Sint16 nh;
    AT_send_notify notifyaddr;
    Uint8 reserve, bufnum;
    struct {
        Sint16 len;
        Uint8 *buf;
    } buffers[1];
} AT_sendparam;
typedef struct _AT_rcvparam {
    Sint16 nh, len;
    Uint8 *buf;
    AT_receive_notify notifyaddr;
} AT_rcvparam;
typedef struct _AT_sendfparam {
    Sint16 nh;
    AT_sendf_notify notifyaddr;
    Uint8 reserve;
    Sint16 len;
    Uint8 *buf;
} AT_sendfparam;
typedef struct _AT_cancelparam {
    Sint16 nh, what;
} AT_cancelparam;
typedef struct _AT_RouteEntry {
    AT_NINT32 dstaddr, gtwayaddr;
    Uint16 reserve1, reserve2, reserve3;
} AT_RouteEntry;
typedef struct _AT_lstrtparam {
    Sint16 len;
    AT_RouteEntry *buf;
} AT_lstrtparam;
Sint16 AT_apiCall(Uint16 code, void *inp, void *outp);
Sint16 AT_init(void *argument);
Sint16 AT_disp(void *argument);
struct queued_frame {
    int ready;
    int interface_number;
    int length;
    Uint8 frame[1536];
};
struct packet_queue {
    int reserved;
    unsigned int head;
    unsigned int tail;
    struct queued_frame slots[5];
};
extern struct packet_queue tcp_que_tbl;
void tcp_que_init(struct packet_queue *queue);
void tcp_que_regist(struct packet_queue *queue, int length,
                    int interface_number);
void tcp_que_release(struct packet_queue *queue);
int tcp_que_available(struct packet_queue *queue);
int tcp_que_empty(struct packet_queue *queue);
struct queued_frame *tcp_que_wptr(struct packet_queue *queue);
struct queued_frame *tcp_que_rptr(struct packet_queue *queue);
struct tcb;
struct ucb;
struct net_icb;
struct memory_pool;
extern Uint8 rt_size, arp_size;
extern Uint16 access_tcp_win_size;
extern AT_config *ConfigBlock;
extern Uint32 ip_addr, netmask, broadcast;
extern Uint8 access_channel_count, max_ucb_entry, max_icb_entry;
extern char my_username[16], my_hostname[32];
extern struct tcb *channel_data_0c8a73c0;
extern struct ucb *ucb_table;
extern struct net_icb *icb_table;
extern void *dphvec;
extern Uint8 *_streambuf;
extern struct memory_pool *mcb_table;
extern Uint8 max_mcb_entry;
extern Uint16 udp_port_num, access_tcp_port_num;
enum {
    TCPS_CLOSED,
    TCPS_LISTEN,
    TCPS_SYN_SENT,
    TCPS_SYN_RECEIVED,
    TCPS_ESTABLISHED,
    TCPS_CLOSE_WAIT,
    TCPS_FIN_WAIT_1,
    TCPS_CLOSING,
    TCPS_LAST_ACK,
    TCPS_FIN_WAIT_2,
    TCPS_TIME_WAIT
};
struct tcphdr {
    Uint16 th_sport;
    Uint16 th_dport;
    Uint32 th_seq;
    Uint32 th_ack;
    Uint8 th_off;
    Uint8 th_flags;
    Uint16 th_win;
    Uint16 th_sum;
    Uint16 th_urp;
};
struct tcb {
    AT_Vptr send_window;
    Sint32 send_count;
    Uint32 send_head;
    Uint32 send_tail;
    AT_MaxBuffs pending_send;
    AT_Vptr receive_window;
    Uint32 receive_count;
    Uint32 receive_head;
    Uint32 receive_tail;
    AT_Vptr receive_buffer;
    Uint32 receive_size;
    Sint32 receive_done;
    Sint32 write_request;
    Sint32 read_request;
    unsigned int external_send : 1;
    unsigned int receive_disabled : 1;
    Uint32 snd_una;
    Uint32 snd_nxt;
    Uint32 snd_up;
    Uint32 snd_wl1;
    Uint32 snd_wl2;
    Uint32 iss;
    Uint16 snd_wnd;
    Uint16 rcv_wnd;
    Uint32 rcv_nxt;
    Uint32 rcv_up;
    Uint32 irs;
    Uint32 rcv_adv;
    Uint32 snd_max;
    Uint16 snd_cwnd;
    Uint16 snd_ssthresh;
    Sint16 t_idle;
    Sint16 t_rtt;
    Uint32 t_rtseq;
    Sint16 t_srtt;
    Sint16 t_rttvar;
    Uint16 max_rcvd;
    Uint16 max_sndwnd;
    Sint16 t_rxtcur;
    Sint16 t_rxtshift;
    Sint16 t_timer[4];
    Uint16 t_maxseg;
    Uint8 pad_12e[2];
    RtCache route;
    Uint16 in_use;
    Uint16 state;
    Uint16 listener;
    Uint8 shut;
    Uint8 flags;
    Uint8 t_force;
    Uint8 t_dupacks;
    Uint8 errcode;
    Uint8 pad_143;
    struct tcphdr t_template;
    Uint32 faddr;
    Sint16 ip_optlen;
    Uint8 pad_15e[2];
    void *ip_options;
    Sint32 accept_req;
    Sint32 asr;
    Sint16 keepidle;
    Uint8 ip_tos;
    Uint8 ip_df;
    Uint8 ip_ttl;
    Uint8 read_end;
    Uint8 write_end;
    Uint8 pad_173;
};
typedef struct tcb *TcbRef;
struct tcp_stat {
    Uint16 pending;
    Uint16 snd_space;
    Uint16 rcv_cc;
};
extern struct tcb *access_tcp_last_tcb;
extern Sint32 access_tcp_maxidle;
extern Uint32 access_tcp_iss;
extern Uint8 access_tcp_initopt[4];
extern Uint16 access_tcp_window_size;
extern Sint32 access_tcp_dropsocket;
extern Uint32 tcb_struct_size;
extern Sint32 tcpnodelack;
extern Uint32 tcprexmtthresh;
Sint32 API_AcceptNotify(Sint32 socket, Sint32 request, Sint32 child,
                        Uint32 peer, Uint16 local_port, Uint16 peer_port);
void network_socket_event_notify(int socket, Sint32 asr, int protocol, int event);
Sint32 runtime_zero_query(void);
struct pool_fragment {
    Sint16 owner;
    Uint16 offset;
    Uint16 size;
};
struct memory_pool {
    Uint8 *base;
    Sint32 unowned_fragments;
    Sint32 free_size;
    struct pool_fragment fragments[8];
};
Sint32 OS_Init(void);
AT_MaxBuffs *access_os_alloc_buffs(void);
void access_os_free_buffs(AT_MaxBuffs *buffs);
Uint32 access_os_htonl(Uint32 value);
Uint16 access_os_htons(Uint16 value);
void OS_SetVptrExternal(AT_Vptr *pointer, void *address);
void *OS_GetVptrLocal(AT_Vptr *pointer);
Uint32 OS_ChksumBuffs(Uint32 seed, AT_MaxBuffs *buffs, Sint32 reverse);
Sint32 OS_FreeMempool(AT_Vptr *pointer);
void sum_cul(Uint32 *seed, void *address, Sint16 count);
void OS_Create(void);
void OS_Destroy(void);
void OS_Yield(void);
void OS_CriticalLock(void);
void OS_CriticalUnLock(void);
void OS_Wait(Sint32 delay);
void OS_RcvTskWakeup(void);
void OS_Pause(void);
Sint32 sync_get_scaled_count(void);
void OS_Vmemcpy(AT_Vptr *destination, AT_Vptr *source, Uint16 size);
void access_os_set_vptr_local(AT_Vptr *pointer, void *address);
void OS_IncVptr(AT_Vptr *pointer, Sint32 size);
extern Uint32 mcb_page_size;
extern Uint32 mcb_struct_size;
extern Uint8 *memplbuf;
Sint32 MP_Init(void);
Sint32 MP_Alloc(AT_Vptr *pointer, Sint32 size, Sint32 kind);
Sint32 MP_Free(AT_Vptr *pointer);
Sint32 net_service_complete_callback(Sint32 socket, Sint32 request, Uint32 result,
                      Sint32 available);
Sint32 net_channel_read_callback(Sint32 socket, Sint32 request, Sint32 result);
Sint32 API_SendfNotify(Sint32 socket, Sint32 request, Sint32 result,
                       AT_Vptr *buffer);
int TCP_PutSendWindow(AT_MaxBuffs *buffers, struct tcb *connection,
                      Sint32 request);
int TCP_PutSendfWindow(const Uint32 *address, Sint16 len,
                       struct tcb *connection, Sint32 request);
int access_tcp_get_send_window(int offset, int len, AT_MaxBuffs *buffs,
                      struct tcb *connection);
int TCP_FreeSendWindow(int len, struct tcb *connection);
int TCP_PutRecvWindow(AT_MaxBuffs *bufs, Uint16 offset, struct tcb *connection);
int TCP_FinNotify(struct tcb *connection);
int TCP_SetRecvReq(struct tcb *connection, AT_Vptr *buffer, Uint32 size,
                   Sint32 request);
Sint16 TCP_SetRecvReqEnt(struct tcb *connection, AT_Vptr *buffer, Uint32 size,
                         Sint32 request);
Uint32 TCP_SendWindowSpace(struct tcb *connection);
Uint32 stream_ring_available_space(struct tcb *connection);
int stream_get_total_queued_bytes(struct tcb *connection);
int TCP_RecvWindowCc(struct tcb *connection);
Uint32 stream_get_ring_capacity(struct tcb *connection);
int stream_ring_desc_alloc(struct tcb *connection);
int stream_alloc_ring_buffer(struct tcb *connection);
int stream_ring_desc_free(struct tcb *connection);
int stream_free_ring_buffer(struct tcb *connection);
void sync_restore_counter_value(void);
void sync_pump_every_sixteen(int);
void sync_save_counter_value(void);
int access_tcp_init(void);
int access_tcp_parse_options(struct tcb *connection, Uint8 *options, int length,
                  struct tcphdr *header);
TcbRef access_tcp_accept_syn_listen(struct tcb *listener, const Uint16 *peer_port,
                              unsigned int faddr);
unsigned short access_tcp_default_mss();
int access_tcp_tcb_delete(struct tcb *connection);
Uint16 access_tcp_generate_local_port(struct tcb *connection);
int tcp_send_control_segment(unsigned int dst, unsigned short sport, unsigned short dport, unsigned int seq,
                   unsigned int ack, unsigned char flags);
int access_tcp_output(struct tcb *connection);
void access_tcp_cancel_all_timers(struct tcb *connection);
void access_tcp_slow_timer(void);
int access_tcp_timer_expire(struct tcb *connection, int timer);
int access_tcp_get_errcode(int socket);
void access_tcp_drop(struct tcb *connection, int err);
Sint32 TCP_Recv(AT_MaxBuffs *packet, Uint16 ip_header_length, Uint32 src,
                Uint32 dst);
int access_tcp_socket(void);
int TCP_DelTimeWaitTcb(void);
int TCP_Bind(int socket, Uint16 local_port, Uint32 faddr, Uint16 peer_port);
int TCP_Accept(int socket, Sint32 request, Sint32 asr);
int TCP_AcceptNow(int socket);
int TCP_AcceptRetryNotify(int socket, Sint32 request, Sint32 asr);
int TCP_AcceptEndNotify(int socket, int close);
int TCP_Connect(int socket, Uint32 faddr, Uint16 peer_port);
int TCP_Listen(int socket, Uint32 faddr, Uint16 peer_port);
int TCP_InitSockopt(int socket, Uint8 ttl, Uint8 tos, Uint8 df,
                    Sint16 options_size, void *options, Sint32 asr);
int TCP_SetSockopt(int socket, int opt, void *value, int value_length);
int TCP_GetSockopt(int socket, int opt, void *value, int *value_length);
int TCP_Close(int socket);
int TCP_CloseSub(int socket);
int TCP_Shutdown(int socket, Uint8 how);
int TCP_Abort(int socket);
int TCP_ApiGetaddr(int socket, struct sock_addr *addr);
int TCP_SockStat(int socket, struct tcp_stat *stat);
int TCP_Write(int socket, AT_MaxBuffs *buffers, Sint32 request, Uint8 urgent);
int TCP_WriteRetryNotify(int socket, AT_MaxBuffs *buffers, Sint32 request,
                         Uint8 urgent);
Sint16 TCP_WriteEndNotify(int socket, Uint8 end);
int TCP_Writef(int socket, const Uint32 *data, Sint16 len, Sint32 request,
               Uint8 urgent);
int TCP_Read(int socket, AT_Vptr *buffer, Uint32 size, Sint32 request);
int TCP_ReadRetryNotify(int socket, AT_Vptr *buffer, Uint32 size,
                        Sint32 request);
Sint16 TCP_ReadEndNotify(int socket, Uint8 end);
int TCP_SetASR(int socket, Sint32 asr);
int TCP_Cancel(int socket, Uint16 what);
typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
char *strcpy(char *s1, const char *s2);
char *strncpy(char *s1, const char *s2, size_t n);
int strncmp(const char *s1, const char *s2, size_t n);
char *strcat(char *s1, const char *s2);
char *strncat(char *s1, const char *s2, size_t n);
char *strchr(const char *s, int c);
char *strpbrk(const char *string, const char *set);
size_t strlen(const char *s);
void *memmove(void *s1, const void *s2, size_t n);
int strcmp(const char *s1, const char *s2);
extern const Uint8 access_tcp_initopt_template[4];
extern Sint32 tcpnodelack;
extern Sint16 access_tcp_keepidle;
extern Sint16 access_tcp_keepintvl;
extern Uint32 tcb_struct_size;
extern Uint32 tcprexmtthresh;
extern Uint8 access_tcp_outflags[];
extern Sint32 access_tcp_backoff[];
extern struct tcb *access_tcp_last_tcb;
extern Sint32 access_tcp_maxidle;
extern Uint32 access_tcp_iss;
extern Uint8 access_tcp_initopt[4];
extern Uint16 access_tcp_window_size;
extern Sint32 access_tcp_dropsocket;
int access_tcp_port_in_use(struct tcb *connection, unsigned short port);
void access_tcp_set_persist(struct tcb *connection);
int access_tcp_init(void)
{
    int index;
    access_tcp_dropsocket = 0;
    memcpy(access_tcp_initopt, access_tcp_initopt_template, sizeof(access_tcp_initopt));
    for (index = 0; index < access_channel_count; index++) {
        channel_data_0c8a73c0[index].listener = 0xffff;
        channel_data_0c8a73c0[index].in_use = 0;
    }
    access_tcp_window_size = access_tcp_win_size;
    access_tcp_iss = sync_get_scaled_count();
    access_tcp_port_num = 0;
    return 0;
}
int access_tcp_parse_options(struct tcb *connection, Uint8 *options, int length,
                  struct tcphdr *header)
{
    register Uint8 *cursor;
    int opt;
    int option_length;
    int remaining;
    cursor = options;
    remaining = length;
    for (; remaining > 0; remaining -= option_length, cursor += option_length) {
        opt = cursor[0];
        if (opt == 0) {
            break;
        }
        if (opt == 1) {
            option_length = 1;
        } else {
            option_length = cursor[1];
            if (option_length <= 0) {
                break;
            }
        }
        switch (opt) {
        default:
            continue;
        case 2:
            if (option_length != 4) {
                continue;
            }
            if (!(header->th_flags & 0x02)) {
                continue;
            }
            connection->t_maxseg =
                ((access_os_htons(*(Uint16 *)(cursor + 2))) < (access_tcp_default_mss(connection)) ? (access_os_htons(*(Uint16 *)(cursor + 2))) : (access_tcp_default_mss(connection)));
            break;
        }
    }
    return 0;
}
TcbRef access_tcp_accept_syn_listen(struct tcb *listener, const Uint16 *peer_port,
                              unsigned int faddr)
{
    int socket;
    struct tcb *connection;
    int index;
    int found = 0;
    socket = access_tcp_socket();
    if (socket == -1) {
        return 0;
    }
    connection = &channel_data_0c8a73c0[socket];
    for (index = 0; index < access_channel_count; index++) {
        if (channel_data_0c8a73c0[socket].in_use == 0) {
            continue;
        }
        if (&channel_data_0c8a73c0[index] == listener) {
            connection->listener = index;
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    connection->t_template.th_sport = listener->t_template.th_sport;
    if (listener->t_template.th_dport == 0) {
        connection->t_template.th_dport = *peer_port;
    } else {
        connection->t_template.th_dport = listener->t_template.th_dport;
    }
    if (listener->faddr == 0) {
        connection->faddr = faddr;
    } else {
        connection->faddr = listener->faddr;
    }
    connection->ip_options = listener->ip_options;
    connection->ip_optlen = listener->ip_optlen;
    connection->ip_tos = listener->ip_tos;
    connection->ip_df = listener->ip_df;
    connection->ip_ttl = listener->ip_ttl;
    connection->asr = listener->asr;
    if (stream_ring_desc_alloc(connection) != 0) {
        return 0;
    }
    if (stream_alloc_ring_buffer(connection) != 0) {
        return 0;
    }
    return connection;
}
unsigned short access_tcp_default_mss()
{
    return 1500 - 20 - sizeof(struct tcphdr);
}
int access_tcp_tcb_delete(struct tcb *connection)
{
    if (connection) {
        access_ip_free_route(&connection->route);
        if (connection->flags & 0x80) {
            stream_ring_desc_free(connection);
            stream_free_ring_buffer(connection);
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        255);
            connection->in_use = 0;
            return 0;
        }
        connection->state = TCPS_CLOSED;
        access_tcp_cancel_all_timers(connection);
    }
    return 0;
}
Uint16 access_tcp_generate_local_port(struct tcb *connection)
{
    if (access_tcp_port_num == 0) {
        access_tcp_port_num =
            (sync_get_scaled_count() & (0x400 - 1)) | 0x400;
    }
    while (access_tcp_port_in_use(connection, access_os_htons(++access_tcp_port_num)) == 1) {
        if (access_tcp_port_num >= 0x7ff) {
            access_tcp_port_num = 0x400;
        }
    }
    return access_os_htons(access_tcp_port_num);
}
int access_tcp_port_in_use(struct tcb *connection, unsigned short port)
{
    int index;
    for (index = 0; index < access_channel_count; index++) {
        if (channel_data_0c8a73c0[index].in_use == 0) {
            continue;
        }
        if (&channel_data_0c8a73c0[index] == connection) {
            continue;
        }
        if (port == channel_data_0c8a73c0[index].t_template.th_sport) {
            return 1;
        }
    }
    return 0;
}
int tcp_send_control_segment(unsigned int dst, unsigned short sport, unsigned short dport, unsigned int seq,
                   unsigned int ack, unsigned char flags)
{
    struct tcp_pseudo pseudo;
    struct tcphdr header;
    Uint8 buf[sizeof(struct tcphdr)];
    RtEntry *route;
    AT_MaxBuffs *buffers;
    Uint8 *p;
    Uint16 sum;
    if ((route = access_ip_route_search(dst)) == 0) {
        return -1;
    }
    header.th_sport = sport;
    header.th_dport = dport;
    header.th_seq = seq;
    header.th_ack = ack;
    header.th_off = (((sizeof(struct tcphdr)) / 4) << 4);
    header.th_flags = flags;
    header.th_win = header.th_sum = header.th_urp = 0;
    if ((buffers = access_os_alloc_buffs()) == 0) {
        return -1;
    }
    buffers->bufnum = 1;
    buffers->total_len = sizeof(buf);
    buffers->buffers[0].len = sizeof(buf);
    memcpy(buf, &header.th_sport, 2);
    memcpy(buf + 2, &header.th_dport, 2);
    memcpy(buf + 4, &header.th_seq, 4);
    memcpy(buf + 8, &header.th_ack, 4);
    memcpy(buf + 12, &header.th_off, 1);
    memcpy(buf + 13, &header.th_flags, 1);
    memcpy(buf + 14, &header.th_win, 2);
    memcpy(buf + 16, &header.th_sum, 2);
    memcpy(buf + 18, &header.th_urp, 2);
    access_os_set_vptr_local(&buffers->buffers[0].vptr, buf);
    pseudo.src = access_ip_get_myaddr_route(route);
    pseudo.dst = dst;
    pseudo.zero = 0;
    pseudo.proto = 6;
    pseudo.len = access_os_htons(buffers->total_len);
    p = (Uint8 *)&header.th_sum;
    sum = access_udp_checksum(&pseudo, buffers, 1);
    *p = sum >> 8;
    p++;
    *p = sum;
    memcpy(buf + 16, &header.th_sum, 2);
    if (net_ipv4_send_datagram(buffers, dst, 0, 0, 0, 0, 0, 0, 6, 0)) {
        access_os_free_buffs(buffers);
        return -1;
    }
    access_os_free_buffs(buffers);
    return 0;
}
int access_tcp_output(struct tcb *connection)
{
    register long len;
    register Uint16 win;
    long off;
    int flags;
    int idle;
    int sendalot;
    struct tcphdr *header;
    Uint8 *opt;
    AT_MaxBuffs *buffers;
    RtEntry *route;
    struct tcp_pseudo pseudo;
    Uint8 *p;
    Uint16 sum;
    long send_count;
    header = &connection->t_template;
    idle = connection->snd_max == connection->snd_una;
again:
    if (runtime_zero_query() == -1) {
        access_tcp_last_tcb = connection;
        return -1;
    }
    access_tcp_last_tcb = 0;
    sendalot = 0;
    off = connection->snd_nxt - connection->snd_una;
    win = ((connection->snd_wnd) < (connection->snd_cwnd) ? (connection->snd_wnd) : (connection->snd_cwnd));
    if (connection->t_force) {
        if (win == 0) {
            win = 1;
        } else {
            connection->t_timer[1] = 0;
            connection->t_rxtshift = 0;
        }
    }
    len = (((Uint32)stream_get_total_queued_bytes(connection)) < (win) ? ((Uint32)stream_get_total_queued_bytes(connection)) : (win)) - off;
    flags = access_tcp_outflags[connection->state];
    if (len < 0) {
        len = 0;
        if (win == 0) {
            connection->t_timer[0] = 0;
            connection->snd_nxt = connection->snd_una;
        }
    }
    if ((Uint32)len > connection->t_maxseg) {
        len = connection->t_maxseg;
        sendalot = 1;
    }
    if (((int)((connection->snd_nxt + len - connection->snd_una) - (stream_get_total_queued_bytes(connection))) < 0)) {
        flags &= ~0x01;
    }
    win = stream_ring_available_space(connection);
    if ((flags & 0x01) && ((connection->flags & 0x10) == 0 ||
                             connection->snd_nxt == connection->snd_una)) {
        goto send;
    }
    if (connection->flags & 0x01) {
        goto send;
    }
    if (flags & (0x02 | 0x04)) {
        goto send;
    }
    if (((int)((connection->snd_up) - (connection->snd_una)) > 0)) {
        goto send;
    }
    if (len) {
        if (len == connection->t_maxseg) {
            goto send;
        }
        if (sendalot || len >= access_tcp_win_size) {
            goto send;
        }
        if (access_tcp_win_size == 0x800 && len >= 0x800 / 2) {
            goto send;
        }
        if (connection->external_send == 1) {
            send_count = stream_get_total_queued_bytes(connection);
        } else {
            send_count = ((stream_get_total_queued_bytes(connection)) < (access_tcp_window_size) ? (stream_get_total_queued_bytes(connection)) : (access_tcp_window_size));
        }
        if (idle && off + len >= send_count) {
            goto send;
        }
        if (connection->t_force) {
            goto send;
        }
        if ((Uint32)len >= connection->max_sndwnd / 2) {
            goto send;
        }
        if (connection->snd_nxt < connection->snd_max) {
            goto send;
        }
    }
    if (win > 0) {
        long adv = win - (long)(connection->rcv_adv - connection->rcv_nxt);
        if ((Uint32)adv >= 2 * connection->t_maxseg) {
            goto send;
        }
        if (2 * adv >= (long)stream_get_ring_capacity(connection)) {
            goto send;
        }
    }
    if (stream_get_total_queued_bytes(connection) && connection->t_timer[0] == 0 &&
        connection->t_timer[1] == 0) {
        connection->t_rxtshift = 0;
        access_tcp_set_persist(connection);
    }
    return 0;
send:
    if (len) {
        if (connection->t_force && len == 1) {
        } else if (connection->snd_nxt < connection->snd_max) {
        } else {
        }
    } else if (connection->flags & 0x01) {
    } else if (flags & (0x02 | 0x01 | 0x04)) {
    } else if (connection->snd_up > connection->snd_una) {
    } else {
    }
    if ((flags & 0x01) && (connection->flags & 0x10) &&
        connection->snd_nxt == connection->snd_max) {
        connection->snd_nxt--;
    }
    header->th_seq = access_os_htonl(connection->snd_nxt);
    header->th_ack = access_os_htonl(connection->rcv_nxt);
    opt = 0;
    if (flags & 0x02) {
        opt = access_tcp_initopt;
        *(Uint16 *)(opt + 2) =
            access_os_htons(((access_tcp_window_size) < (access_tcp_default_mss(connection)) ? (access_tcp_window_size) : (access_tcp_default_mss(connection))));
    }
    if (opt) {
    }
    header->th_flags = flags;
    if ((Uint32)win < stream_get_ring_capacity(connection) / 4 &&
        (Uint32)win < connection->t_maxseg) {
        win = 0;
    }
    if (win < (long)(connection->rcv_adv - connection->rcv_nxt)) {
        win = connection->rcv_adv - connection->rcv_nxt;
    }
    if (win > access_tcp_window_size) {
        win = access_tcp_window_size;
    }
    header->th_win = access_os_htons(win);
    if (((int)((connection->snd_up) - (connection->snd_nxt)) > 0)) {
        header->th_urp = access_os_htons(connection->snd_up - connection->snd_nxt);
        flags |= 0x20;
    } else {
        connection->snd_up = connection->snd_una;
    }
    if (len && off + len == stream_get_total_queued_bytes(connection)) {
        flags |= 0x08;
    }
    if ((route = access_ip_route_search(connection->faddr)) == 0) {
        network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                    12);
        return -1;
    }
    header->th_sum = 0;
    header->th_flags = flags;
    if (opt) {
        header->th_off = (((sizeof(struct tcphdr) + 4) / 4) << 4);
    } else {
        header->th_off = (((sizeof(struct tcphdr)) / 4) << 4);
    }
    if ((buffers = access_os_alloc_buffs()) == 0) {
        return -1;
    }
    buffers->bufnum = 0;
    buffers->total_len = 0;
    if (access_tcp_get_send_window(off, len, buffers, connection) == -1) {
        buffers->bufnum = 0;
        buffers->total_len = 0;
    }
    if (opt) {
        buffers->bufnum++;
        buffers->total_len += 4;
        buffers->buffers[buffers->bufnum - 1].len = 4;
        access_os_set_vptr_local(&buffers->buffers[buffers->bufnum - 1].vptr, opt);
    }
    buffers->bufnum++;
    buffers->total_len += sizeof(struct tcphdr);
    buffers->buffers[buffers->bufnum - 1].len = sizeof(struct tcphdr);
    access_os_set_vptr_local(&buffers->buffers[buffers->bufnum - 1].vptr, header);
    pseudo.src = access_ip_get_myaddr_route(route);
    pseudo.dst = connection->faddr;
    pseudo.zero = 0;
    pseudo.proto = 6;
    pseudo.len = access_os_htons(buffers->total_len);
    p = (Uint8 *)&header->th_sum;
    sum = access_udp_checksum(&pseudo, buffers, 1);
    *p = sum >> 8;
    p++;
    *p = sum;
    if (connection->t_force == 0 || connection->t_timer[1] == 0) {
        Uint32 startseq = connection->snd_nxt;
        if (flags & 0x02) {
            connection->snd_nxt++;
        }
        if (flags & 0x01) {
            connection->snd_nxt++;
            connection->flags |= 0x10;
        }
        connection->snd_nxt += len;
        if (connection->snd_nxt > connection->snd_max) {
            connection->snd_max = connection->snd_nxt;
            if (connection->t_rtt == 0) {
                connection->t_rtt = 1;
                connection->t_rtseq = startseq;
            }
        }
        if (connection->t_timer[0] == 0 &&
            connection->snd_nxt != connection->snd_una) {
            connection->t_timer[0] = connection->t_rxtcur;
            if (connection->t_timer[1]) {
                connection->t_timer[1] = 0;
                connection->t_rxtshift = 0;
            }
        }
    } else if ((Uint32)(connection->snd_nxt + len - connection->snd_max) > 0) {
        connection->snd_max = connection->snd_nxt + len;
    }
    if (net_ipv4_send_datagram(buffers, connection->faddr, 0, connection->ip_ttl,
                connection->ip_tos, connection->ip_df, connection->ip_optlen,
                connection->ip_options, 6, 0)) {
        access_os_free_buffs(buffers);
        return -1;
    }
    access_os_free_buffs(buffers);
    if (win > 0 && ((int)((connection->rcv_nxt + win) - (connection->rcv_adv)) > 0)) {
        connection->rcv_adv = connection->rcv_nxt + win;
    }
    connection->flags &= ~(0x01 | 0x02);
    if (sendalot) {
        sync_restore_counter_value();
        sync_pump_every_sixteen(1);
        sync_save_counter_value();
        goto again;
    }
    return 0;
}
void access_tcp_set_persist(struct tcb *connection)
{
    int rexmt = ((((connection)->t_srtt >> (3 - 2 + 1)) + (connection)->t_rttvar) >> (2 - 1));
    if (connection->t_timer[0]) {
    }
    connection->t_timer[1] =
        rexmt * access_tcp_backoff[connection->t_rxtshift];
    if (connection->t_timer[1] < 10) {
        connection->t_timer[1] = 10;
    } else if (connection->t_timer[1] > 120) {
        connection->t_timer[1] = 120;
    }
    if (connection->t_rxtshift < 12) {
        connection->t_rxtshift++;
    }
}
void access_tcp_cancel_all_timers(struct tcb *connection)
{
    int index;
    for (index = 0; index < 4; index++) {
        connection->t_timer[index] = 0;
    }
}
void access_tcp_slow_timer(void)
{
    register int index;
    register int j;
    access_tcp_maxidle = access_tcp_keepintvl * 8;
    for (index = 0; index < access_channel_count; index++) {
        if (channel_data_0c8a73c0[index].in_use == 0) {
            continue;
        }
        if (channel_data_0c8a73c0[index].in_use != 1) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (channel_data_0c8a73c0[index].t_timer[j] &&
                --channel_data_0c8a73c0[index].t_timer[j] == 0) {
                access_tcp_timer_expire(&channel_data_0c8a73c0[index], j);
            }
        }
        channel_data_0c8a73c0[index].t_idle++;
        if (channel_data_0c8a73c0[index].t_rtt) {
            channel_data_0c8a73c0[index].t_rtt++;
        }
    }
    access_tcp_iss += (125 * 1024) / 2;
}
int access_tcp_timer_expire(struct tcb *connection, int timer)
{
    register int rexmt;
    int win;
    switch (timer) {
    case 3:
        if (connection->state != TCPS_TIME_WAIT &&
            connection->t_idle <= access_tcp_maxidle) {
            connection->t_timer[3] = access_tcp_keepintvl;
        } else {
            access_tcp_tcb_delete(connection);
        }
        break;
    case 0:
        if (++connection->t_rxtshift > 12) {
            connection->t_rxtshift = 12;
            access_tcp_drop(connection, 4);
            break;
        }
        rexmt = ((((connection)->t_srtt >> (3 - 2 + 1)) + (connection)->t_rttvar) >> (2 - 1)) * access_tcp_backoff[connection->t_rxtshift];
        connection->t_rxtcur = rexmt;
        if (connection->t_rxtcur < 2) {
            connection->t_rxtcur = 2;
        } else if (connection->t_rxtcur > 128) {
            connection->t_rxtcur = 128;
        }
        connection->t_timer[0] = connection->t_rxtcur;
        if (connection->t_rxtshift > 12 / 4) {
            connection->t_rttvar += connection->t_srtt >> 2;
            connection->t_srtt = 0;
        }
        connection->snd_nxt = connection->snd_una;
        connection->t_rtt = 0;
        win = ((connection->snd_wnd) < (connection->snd_cwnd) ? (connection->snd_wnd) : (connection->snd_cwnd)) / 2 /
              connection->t_maxseg;
        if (win < 2) {
            win = 2;
        }
        connection->snd_cwnd = connection->t_maxseg;
        connection->snd_ssthresh = win * connection->t_maxseg;
        access_tcp_output(connection);
        break;
    case 1:
        access_tcp_set_persist(connection);
        connection->t_force = 1;
        access_tcp_output(connection);
        connection->t_force = 0;
        break;
    case 2:
        if (connection->state < TCPS_ESTABLISHED) {
            goto dropit;
        }
        if (connection->keepidle && connection->state <= TCPS_CLOSE_WAIT) {
            if (connection->t_idle >=
                connection->keepidle +
                    ((access_tcp_maxidle) < (connection->keepidle * 8) ? (access_tcp_maxidle) : (connection->keepidle * 8))) {
                goto dropit;
            }
            tcp_send_control_segment(connection->faddr, connection->t_template.th_sport,
                           connection->t_template.th_dport,
                           access_os_htonl(connection->snd_una - 1),
                           access_os_htonl(connection->rcv_nxt), 0x10);
            connection->t_timer[2] =
                ((access_tcp_keepintvl) < (connection->keepidle) ? (access_tcp_keepintvl) : (connection->keepidle));
        } else if (connection->keepidle) {
            connection->t_timer[2] = connection->keepidle;
        } else {
            connection->t_timer[2] = access_tcp_keepidle;
        }
        break;
    dropit:
        access_tcp_drop(connection, 4);
        break;
    }
    return 0;
}
int access_tcp_get_errcode(int socket)
{
    return channel_data_0c8a73c0[socket].errcode;
}
void access_tcp_drop(struct tcb *connection, int err)
{
    int socket = connection - channel_data_0c8a73c0;
    Sint32 len =
        connection->rcv_up - connection->rcv_nxt + connection->receive_done;
    if (connection->state >= TCPS_SYN_RECEIVED) {
        connection->state = TCPS_CLOSED;
        access_tcp_output(connection);
    }
    else {
    }
    connection->errcode = err;
    if (err == 4) {
        net_channel_read_callback(socket, connection->write_request, (-11));
        net_service_complete_callback(socket, connection->read_request, (-11), len);
        network_socket_event_notify(socket, connection->asr, 3, 11);
    } else {
        net_service_complete_callback(socket, connection->read_request, (-6), len);
    }
    connection->flags |= 0x80;
    access_tcp_tcb_delete(connection);
}
