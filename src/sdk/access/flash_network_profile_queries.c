/* @unit 0c1828e0-0c182ffc @fill 00 */
extern char *strncpy(char *dest, const char *src, unsigned int size);
extern int fmMngExecServer(void);
extern int fmMngRead(int sector, void *buf);
extern int fmMngWrite(int sector, void *buf);
extern void *malloc(unsigned int size);
extern void free(void *ptr);
extern int runtime_memory_compare(void *a, void *b, int size);

int wait_done(void)
{
    int status;
    do {
        status = fmMngExecServer();
    } while (status != 1 && status != 3);
    return status;
}

int load_net_info(register void *buf)
{
    int sector;
    int status;
    char *p = (char *)buf;
    for (sector = 192; sector <= 203; sector++) {
        status = fmMngRead(sector, p + (sector - 192) * 60);
        if (status != 0)
            return status;
        status = wait_done();
        if (status != 1)
            return status;
    }
    return 0;
}

int save_net_info(void *buf)
{
    char *old_buf;
    int i;
    int status;

    old_buf = (char *)malloc(720);
    if (old_buf != 0) {
        load_net_info(old_buf);
        for (i = 0; i < 12; i++) {
            if (runtime_memory_compare(old_buf + i * 60, (char *)buf + i * 60, 60) != 0) {
                status = fmMngWrite(i + 192, (char *)buf + i * 60);
                if (status == 0) {
                    status = wait_done();
                    if (status != 1)
                        return status;
                } else {
                    return status;
                }
            }
        }
        free(old_buf);
        return status;
    }
    return -2;
}

typedef struct {
    unsigned int signature;
    char login_id[28];
    char login_password[16];
    char access_point_number[120];
    unsigned int dns_primary;
    unsigned int dns_secondary;
    char mail_address[48];
    char mail_server[32];
    char pop_server[32];
    char pop_id[16];
    char pop_password[16];
    char proxy_server[32];
    unsigned short proxy_port;
    unsigned short reserved;
} NetworkAccessInfo;

typedef struct {
    unsigned int flags;
    NetworkAccessInfo first;
    NetworkAccessInfo second;
    unsigned int reserved;
} NetworkInfo;

extern void *flash_network_work;
extern NetworkInfo *flash_network_info;
extern unsigned int flash_network_owned_flags;
extern int fmMngInit(int partition, void *work);
extern int fmMngFormat(int version);
extern void shinobi_fm_mng_finish(void);
extern void *memset(void *dest, int byte, unsigned int bytes);

int check_valid(int kind)
{
    NetworkInfo *info = flash_network_info;
    if (info != 0) {
        const unsigned int signature = 0x41474553;
        if (kind == 0 || kind == 1) {
            if (info->first.signature == signature)
                return 0;
            return -3;
        }
        if (kind == 2) {
            if (info->second.signature == signature)
                return 0;
            return -3;
        }
        return -2;
    }
    return -1;
}

int init_fm(void *work)
{
    int status = fmMngInit(2, work);
    if (status == -8)
        status = fmMngFormat(0);
    return status;
}

int ntInfInit(NetworkInfo *info, void *work)
{
    if (flash_network_info == 0) {
        if (work == 0) {
            flash_network_work = malloc(16384);
            if (flash_network_work == 0)
                return -2;
        } else {
            flash_network_work = work;
            flash_network_owned_flags |= 1;
        }
        if (init_fm(flash_network_work) != 0)
            return -1;
        if (info == 0) {
            flash_network_info = (NetworkInfo *)malloc(720);
            if (flash_network_info == 0)
                return -2;
        } else {
            flash_network_info = info;
            flash_network_owned_flags |= 2;
        }
        memset(flash_network_info, 0, 720);
        {
            int status = load_net_info(flash_network_info);
            if (status != 0)
                return -1;
        }
    }
    return 0;
}

int ntInfExit(void)
{
    if (flash_network_work != 0) {
        shinobi_fm_mng_finish();
        if (!(flash_network_owned_flags & 1))
            free(flash_network_work);
        flash_network_work = 0;
    }
    if (flash_network_info != 0) {
        if (!(flash_network_owned_flags & 2))
            free(flash_network_info);
        flash_network_info = 0;
    }
    flash_network_owned_flags = 0;
    return 0;
}

int ntInfIsNetworkInfo(void)
{
    int status;
    ntInfInit(0, 0);
    status = check_valid(0);
    ntInfExit();
    return status;
}

int ntInfGetNetworkInfo(NetworkInfo **out)
{
    int status = check_valid(0);
    if (status == 0)
        *out = flash_network_info;
    return status;
}

int ntInfGetNetworkAccessInfo(int kind, NetworkAccessInfo **out)
{
    int selected = kind;
    int status = check_valid(kind);
    if (status == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            *out = &info->first;
        else
            *out = &info->second;
    }
    return status;
}

int ntInfGetFlag(unsigned int *flags)
{
    int result = check_valid(0);
    if (result == 0)
        *flags = flash_network_info->flags;
    return result;
}

int ntInfGetLoginId(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.login_id, sizeof(info->first.login_id));
        else
            strncpy(out, info->second.login_id, sizeof(info->first.login_id));
    }
    return result;
}

int ntInfGetLoginPasswd(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.login_password, sizeof(info->first.login_password));
        else
            strncpy(out, info->second.login_password, sizeof(info->first.login_password));
    }
    return result;
}

int ntInfGetAccessPointNumber(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            memcpy(out, info->first.access_point_number, sizeof(info->first.access_point_number));
        else
            memcpy(out, info->second.access_point_number, sizeof(info->first.access_point_number));
    }
    return result;
}

int ntInfGetDnsServerAddress(int mode, void *primary, void *secondary)
{
    register int selected = mode;
    int status = check_valid(mode);
    if (status == 0) {
        register NetworkInfo *info = flash_network_info;
        if (selected == 0) selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1) {
            memcpy(primary, &info->first.dns_primary, 4);
            memcpy(secondary, &flash_network_info->first.dns_secondary, 4);
        } else {
            memcpy(primary, &info->second.dns_primary, 4);
            memcpy(secondary, &flash_network_info->second.dns_secondary, 4);
        }
    }
    return status;
}

int ntInfGetMailAddress(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.mail_address, sizeof(info->first.mail_address));
        else
            strncpy(out, info->second.mail_address, sizeof(info->first.mail_address));
    }
    return result;
}

int ntInfGetMailServer(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.mail_server, sizeof(info->first.mail_server));
        else
            strncpy(out, info->second.mail_server, sizeof(info->first.mail_server));
    }
    return result;
}

int ntInfGetPopServer(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.pop_server, sizeof(info->first.pop_server));
        else
            strncpy(out, info->second.pop_server, sizeof(info->first.pop_server));
    }
    return result;
}

int ntInfGetPopId(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.pop_id, sizeof(info->first.pop_id));
        else
            strncpy(out, info->second.pop_id, sizeof(info->first.pop_id));
    }
    return result;
}

int ntInfGetPopPasswd(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.pop_password, sizeof(info->first.pop_password));
        else
            strncpy(out, info->second.pop_password, sizeof(info->first.pop_password));
    }
    return result;
}

int ntInfGetProxyServer(int kind, char *out)
{
    register int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            strncpy(out, info->first.proxy_server, sizeof(info->first.proxy_server));
        else
            strncpy(out, info->second.proxy_server, sizeof(info->first.proxy_server));
    }
    return result;
}

int ntInfGetProxyPortNum(int kind, unsigned short *port)
{
    int selected = kind;
    int result = check_valid(kind);
    if (result == 0) {
        NetworkInfo *info = flash_network_info;
        if (selected == 0)
            selected = (info->flags & 1) ? 2 : 1;
        if (selected == 1)
            *port = info->first.proxy_port;
        else
            *port = info->second.proxy_port;
    }
    return result;
}
