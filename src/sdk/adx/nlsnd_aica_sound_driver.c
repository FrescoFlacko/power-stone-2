/* @unit 0c17fd90-0c181ba0 @fill 00 @shc 5.1r01 -extra=a=400 -nosize */
/* AICA sound driver: G2 FIFO register access, sound RAM bank slots, DSP program
   upload state machine, sound CPU reset/boot and command queue writers. */

#define G2_FIFO (*(unsigned int *)0xa05f688c)
#define SND_RAM 0xa0800000
#define ARM_RESET 0xa0702c00

/* The program image header: "DTPK", the slot id and its byte size. */
typedef struct {
    char magic[4];
    int id;
    int size;
} SndImage;

/* One sound RAM bank slot: 12 bytes in nlsnd_bank_slots, indexed with a byte offset. */
typedef struct {
    int id;
    int start;
    int size;
} SndSlot;
extern char nlsnd_bank_slots[];
#define SLOT(i) ((SndSlot *)(nlsnd_bank_slots + (signed char)((i) * 12)))

/* One stream channel: 24 bytes in sound_stream_channels, indexed with a byte offset. */
typedef struct {
    signed char state;
    signed char busy;
    short bits;
    unsigned int buffer[2];
    int rate;
    int status;
    int control;
} SndChannel;
extern SndChannel sound_stream_channels[8];
#define CHANNEL(i) ((SndChannel *)((char *)sound_stream_channels + (unsigned char)((i) * 24)))

/* The upload in progress. */
typedef struct {
    unsigned int state;
    unsigned int chunk;
    unsigned int value;
    unsigned int remaining;
    int length;
    unsigned int src;
    union { unsigned int dst; int move_src; } addr;
    unsigned int reg;
} SndUpload;

extern volatile int nlsnd_command_lock;
extern unsigned int nlsnd_command_queue;
extern unsigned int nlsnd_voice_table;
extern unsigned int nlsnd_bank_base;
extern unsigned int nlsnd_mixer_register;
extern unsigned int nlsnd_ram_size;
extern unsigned int nlsnd_bank_used;
extern int nlsnd_stream_buffer_size;
extern SndUpload nlsnd_upload_work;
extern SndUpload *nlsnd_upload;
extern int nlsnd_dma_mode;
extern unsigned int nlsnd_driver_version;
typedef struct {
    int active;
    int pad[3];
} SndDmaHandle;
extern SndDmaHandle nlsnd_dma_handles[16];
#define snd_lock nlsnd_command_lock
#define snd_queue nlsnd_command_queue
#define snd_voices nlsnd_voice_table
#define snd_bank_base nlsnd_bank_base
#define snd_mixer nlsnd_mixer_register
#define snd_ram_size nlsnd_ram_size
#define snd_bank_used nlsnd_bank_used
#define snd_stream_buf_size nlsnd_stream_buffer_size
#define snd_upload_work nlsnd_upload_work
#define snd_upload nlsnd_upload
#define snd_dma_mode nlsnd_dma_mode
#define snd_version nlsnd_driver_version

extern char nlsnd_version_string[];
extern char nlsnd_pack_magic[];
extern char nlsnd_stream_header_template[];
extern signed char nlsnd_pan_value_table[];

int nlsnd_g2_write_u32(int value, unsigned int reg);
unsigned int nlsnd_g2_read_u32(unsigned int reg);
int nlsnd_g2_copy_words(volatile unsigned int *src, unsigned int dst, int words);
int nlsnd_wait_pause_command(void);
int nlsnd_wait_arm_ack_set(void);
int nlsnd_wait_memmove_idle(void);
int nlsnd_release_arm_pause(void);
int nlsnd_start_aica_memmove(unsigned int src, unsigned int dst, unsigned int bytes);
int nlsnd_is_aica_memmove_busy(void);
int nlsnd_validate_pack_load(SndImage *image, int slot, unsigned int size);
int nlsnd_validate_pack_replace(SndImage *image, int slot);
unsigned int nlsnd_alloc_pack_slot(int slot, int id, unsigned int size, unsigned int *following);
int nlsnd_validate_pack_unload(int slot);
unsigned int nlsnd_free_pack_slot(int slot, unsigned int size, unsigned int *following);
int nlsnd_send_port_command(unsigned short ch, int reg, int value);
int nlsnd_enqueue_command(unsigned int command);

int nlsnd_g2_write_u32(int value, unsigned int reg)
{
    while ((G2_FIFO & 0x31) != 0) {
    }
    *(unsigned int *)reg = value;
    return 0;
}

unsigned int nlsnd_g2_read_u32(unsigned int reg)
{
    while ((G2_FIFO & 0x31) != 0) {
    }
    return *(unsigned int *)reg;
}

int nlsnd_g2_copy_words(volatile unsigned int *src, unsigned int dst, int words)
{
    int i;

    for (i = 0; i < words; i++) {
        nlsnd_g2_write_u32(*src, dst);
        src = src + 1;
        dst = dst + 4;
    }
    return 0;
}

int nlsnd_wait_pause_command(void)
{
    int i;

    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_enqueue_command(0x18a0) == 0) {
            return 0;
        }
    }
    return -256;
}

int nlsnd_wait_arm_ack_set(void)
{
    int i;

    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_g2_read_u32(0xa08000b4) != 0) {
            return 0;
        }
    }
    return -256;
}

int nlsnd_wait_memmove_idle(void)
{
    int i;

    for (i = 0; i < 0x1000000; i++) {
        if (nlsnd_is_aica_memmove_busy() == 0) {
            return 0;
        }
    }
    return -256;
}

int nlsnd_release_arm_pause(void)
{
    int i;

    nlsnd_g2_write_u32(1, 0xa08000b0);
    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_g2_read_u32(0xa08000b4) == 0) {
            goto done;
        }
    }
    return -256;
done:
    nlsnd_g2_write_u32(0, 0xa08000b0);
    return 0;
}

int nlsnd_start_aica_memmove(unsigned int src, unsigned int dst, unsigned int bytes)
{
    int i;
    int j;

    nlsnd_g2_write_u32(src + 0x5f800000, 0xa0800090);
    nlsnd_g2_write_u32(dst + 0x5f800000, 0xa0800094);
    nlsnd_g2_write_u32(bytes, 0xa0800098);
    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_g2_read_u32(0xa0800098) != 0) {
            goto ready;
        }
    }
    return -256;
ready:
    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_enqueue_command(0x2000a0) == 0) {
            goto done;
        }
    }
    return -256;
done:
    return 0;
}

int nlsnd_is_aica_memmove_busy(void)
{
    if (nlsnd_g2_read_u32(0xa0800098) != 0) {
        return 1;
    }
    return 0;
}

int nlsnd_validate_pack_load(SndImage *image, int slot, unsigned int size)
{
    char *s;
    char *p;
    int i;
    unsigned int need;
    unsigned int avail;

    if (slot < 0 || slot >= 8) {
        return -1;
    }
    p = image->magic;
    s = nlsnd_pack_magic;
    for (i = 0; i < 4; i++) {
        if (*p++ != *s++) {
            return -2;
        }
    }
    if (SLOT(slot)->id != -1) {
        return -3;
    }
    need = image->size;
    avail = nlsnd_g2_read_u32(0xa0800088);
    if (size != 0) {
        if ((size & 3) != 0 || (int)size < (int)need) {
            return -6;
        }
        need = size;
    }
    if ((int)(need + snd_bank_used) > (int)avail) {
        return -4;
    }
    if (snd_upload->state != 0) {
        return -5;
    }
    return 0;
}

int nlsnd_validate_pack_replace(SndImage *image, int slot)
{
    char *s;
    char *p;
    int i;
    int size;

    if (slot < 0 || slot >= 8) {
        return -1;
    }
    p = image->magic;
    s = nlsnd_pack_magic;
    for (i = 0; i < 4; i++) {
        if (*p++ != *s++) {
            return -2;
        }
    }
    if (SLOT(slot)->id == -1) {
        return -3;
    }
    size = image->size;
    if ((int)SLOT(slot)->size < size) {
        return -4;
    }
    if (snd_upload->state != 0) {
        return -5;
    }
    return 0;
}

unsigned int nlsnd_alloc_pack_slot(int slot, int id, unsigned int size, unsigned int *following)
{
    unsigned int start;
    unsigned int total;
    int i;

    snd_bank_used += size;
    SLOT(slot)->id = id;
    SLOT(slot)->size = size;
    nlsnd_g2_write_u32(id, 0xa0800060 + slot * 4);
    start = total = 0;
    for (i = slot - 1; i >= 0; i--) {
        if (SLOT(i)->id != -1) {
            start = SLOT(i)->start + SLOT(i)->size;
            break;
        }
    }
    if (start == 0) {
        start = snd_bank_base;
    }
    SLOT(slot)->start = start;
    for (i = slot + 1; i < 8; i++) {
        if (SLOT(i)->id != -1) {
            total += SLOT(i)->size;
            SLOT(i)->start += size;
        }
    }
    *following = total;
    return start;
}

int nlsnd_validate_pack_unload(int slot)
{
    if (slot < 0 || slot >= 8) {
        return -1;
    }
    if (SLOT(slot)->id == -1) {
        return -2;
    }
    if (snd_upload->state != 0) {
        return -3;
    }
    return 0;
}

unsigned int nlsnd_free_pack_slot(int slot, unsigned int size, unsigned int *following)
{
    unsigned int start;
    unsigned int total;
    int i;

    snd_bank_used -= size;
    SLOT(slot)->id = -1;
    nlsnd_g2_write_u32(-1, 0xa0800060 + slot * 4);
    start = total = 0;
    for (i = slot + 1; i < 8; i++) {
        if (SLOT(i)->id != -1) {
            if (start == 0) {
                start = SLOT(i)->start;
            }
            total += SLOT(i)->size;
            SLOT(i)->start -= size;
        }
    }
    *following = total;
    return start;
}

int nlsnd_init_driver(unsigned char *image, int mode)
{
    unsigned int size;
    unsigned int reg;
    int val;
    int i;
    int n;

    snd_version = nlsnd_g2_read_u32((unsigned int)(image + 196));
    if (snd_version < 1760) {
        return -1;
    }
    if (mode == 0) {
        snd_ram_size = 0x200000;
    } else if (mode == 512) {
        snd_ram_size = 0x800000;
    } else {
        return -2;
    }
    val = nlsnd_g2_read_u32(ARM_RESET);
    val = (val & 0xfffe) | 1;
    nlsnd_g2_write_u32(val, ARM_RESET);
    nlsnd_g2_write_u32(mode, 0xa0702800);
    val = nlsnd_g2_read_u32(ARM_RESET);
    val = (val & 0xfffe) | 1;
    nlsnd_g2_write_u32(val, ARM_RESET);
    size = nlsnd_g2_read_u32((unsigned int)(image + 84));
    nlsnd_g2_copy_words((unsigned int *)image, SND_RAM, size >> 2);
    nlsnd_g2_write_u32(mode, 0xa0800050);
    for (n = 8, reg = 0xa0800060; n != 0; n--) {
        nlsnd_g2_write_u32(-1, reg);
        reg += 4;
    }
    val = nlsnd_g2_read_u32(ARM_RESET);
    val = val & 0xfffe;
    nlsnd_g2_write_u32(val, ARM_RESET);
    for (i = 0; i < 8; i++) {
        SLOT(i)->id = -1;
        SLOT(i)->start = 0;
        SLOT(i)->size = 0;
    }
    for (i = 0; i < 8; i++) {
        CHANNEL(i)->state = -1;
        CHANNEL(i)->busy = 0;
        CHANNEL(i)->buffer[0] = CHANNEL(i)->buffer[1] = -1;
    }
    snd_bank_base = SND_RAM + *(unsigned int *)(image + 0x84);
    snd_mixer = *(unsigned int *)(image + 0x80) + 0xa0800010;
    snd_voices = SND_RAM + *(unsigned int *)(image + 0xc8);
    snd_queue = 0xa0800400;
    snd_bank_used = 0;
    snd_lock = 0;
    snd_upload = &snd_upload_work;
    snd_upload->state = 0;
    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_g2_read_u32(0xa080005c) != 0) {
            goto booted;
        }
    }
    return -256;
booted:
    val = nlsnd_g2_read_u32(0xa070289c);
    val &= 0x7f7;
    nlsnd_g2_write_u32(val, 0xa070289c);
    return 0;
}

int nlsnd_pack_load_sync(SndImage *image, int slot)
{
    int result;
    unsigned int size;
    int start;
    unsigned int following;

    if ((result = nlsnd_validate_pack_load(image, slot, 0)) != 0) {
        return result;
    }
    size = image->size;
    start = nlsnd_alloc_pack_slot(slot, image->id, size, &following);
    if ((result = nlsnd_wait_pause_command()) != 0) {
        return result;
    }
    if ((result = nlsnd_wait_arm_ack_set()) != 0) {
        return result;
    }
    if (following != 0) {
        if ((result = nlsnd_start_aica_memmove(start, start + size, following)) != 0) {
            return result;
        }
        if ((result = nlsnd_wait_memmove_idle()) != 0) {
            return result;
        }
    }
    nlsnd_g2_copy_words((unsigned int *)image, start, size >> 2);
    if ((result = nlsnd_release_arm_pause()) != 0) {
        return result;
    }
    return 0;
}

int nlsnd_pack_load_sized_sync(SndImage *image, int slot, unsigned int size)
{
    int result;
    unsigned int bytes;
    unsigned int start;
    unsigned int following;

    if (size == 0) {
        return -6;
    }
    if ((result = nlsnd_validate_pack_load(image, slot, size)) != 0) {
        return result;
    }
    bytes = image->size;
    start = nlsnd_alloc_pack_slot(slot, image->id, size, &following);
    if ((result = nlsnd_wait_pause_command()) != 0) {
        return result;
    }
    if ((result = nlsnd_wait_arm_ack_set()) != 0) {
        return result;
    }
    if (following != 0) {
        if ((result = nlsnd_start_aica_memmove(start, start + size, following)) != 0) {
            return result;
        }
        if ((result = nlsnd_wait_memmove_idle()) != 0) {
            return result;
        }
    }
    nlsnd_g2_copy_words((unsigned int *)image, start, bytes >> 2);
    nlsnd_g2_write_u32(size, start + 8);
    if ((result = nlsnd_release_arm_pause()) != 0) {
        return result;
    }
    return 0;
}

int nlsnd_pack_replace_sync(SndImage *image, int slot)
{
    int result;
    int i;
    unsigned int size;
    SndSlot *e;
    int id;

    if ((result = nlsnd_validate_pack_replace(image, slot)) != 0) {
        return result;
    }
    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_send_port_command(slot, 0x1100a0, 0) == 0) {
            goto stopped;
        }
    }
    return -256;
stopped:
    size = image->size;
    id = image->id;
    SLOT(slot)->id = id;
    *(unsigned int *)(0xa0800060 + slot * 4) = id;
    if ((result = nlsnd_wait_pause_command()) != 0) {
        return result;
    }
    if ((result = nlsnd_wait_arm_ack_set()) != 0) {
        return result;
    }
    nlsnd_g2_copy_words((unsigned int *)image, SLOT(slot)->start, size >> 2);
    nlsnd_g2_write_u32(SLOT(slot)->size, SLOT(slot)->start + 8);
    if ((result = nlsnd_release_arm_pause()) != 0) {
        return result;
    }
    return 0;
}

int nlsnd_pack_load_async(SndImage *image, int slot, unsigned int chunk)
{
    int result;
    unsigned int size;
    unsigned int following;

    if ((result = nlsnd_validate_pack_load(image, slot, 0)) != 0) {
        return result;
    }
    size = image->size;
    snd_upload->addr.dst = nlsnd_alloc_pack_slot(slot, image->id, size, &following);
    snd_upload->src = (unsigned int)image;
    snd_upload->state = 1;
    snd_upload->chunk = chunk;
    snd_upload->value = snd_upload->remaining = size;
    snd_upload->length = following;
    return 0;
}

int nlsnd_pack_load_sized_async(SndImage *image, int slot, unsigned int chunk, unsigned int size)
{
    int result;
    unsigned int following;
    int id;

    if (size == 0) {
        return -6;
    }
    if ((result = nlsnd_validate_pack_load(image, slot, size)) != 0) {
        return result;
    }
    id = image->id;
    snd_upload->addr.dst = snd_upload->reg = nlsnd_alloc_pack_slot(slot, id, size, &following);
    snd_upload->src = (unsigned int)image;
    snd_upload->state = 0x8001;
    snd_upload->chunk = chunk;
    snd_upload->value = size;
    snd_upload->remaining = image->size;
    snd_upload->length = following;
    return 0;
}

int nlsnd_pack_replace_async(SndImage *image, int slot, unsigned int chunk)
{
    int result;
    int i;
    int id;

    if ((result = nlsnd_validate_pack_replace(image, slot)) != 0) {
        return result;
    }
    for (i = 0; i < 0x400000; i++) {
        if (nlsnd_send_port_command(slot, 0x1100a0, 0) == 0) {
            goto stopped;
        }
    }
    return -256;
stopped:
    id = image->id;
    SLOT(slot)->id = id;
    nlsnd_g2_write_u32(id, 0xa0800060 + slot * 4);
    snd_upload->addr.dst = snd_upload->reg = SLOT(slot)->start;
    snd_upload->src = (unsigned int)image;
    snd_upload->state = 0x8001;
    snd_upload->chunk = chunk;
    snd_upload->value = SLOT(slot)->size;
    snd_upload->remaining = image->size;
    snd_upload->length = 0;
    return 0;
}

int nlsnd_pack_load_streamed_async(SndImage *image, int slot, unsigned int chunk)
{
    int result;
    unsigned int size;
    unsigned int following;
    int id;

    if ((result = nlsnd_validate_pack_load(image, slot, 0)) != 0) {
        return result;
    }
    size = image->size;
    id = image->id;
    snd_upload->addr.dst = nlsnd_alloc_pack_slot(slot, id, size, &following);
    snd_upload->state = 0x1001;
    snd_upload->chunk = chunk;
    snd_upload->value = snd_upload->remaining = size;
    snd_upload->length = following;
    return 0;
}

int nlsnd_pack_feed_chunk(unsigned int *src)
{
    SndUpload *u;
    unsigned int n;

    u = snd_upload;
    if (u->state != 0x1004) {
        return -1;
    }
    if (u->remaining < u->chunk * 4) {
        n = u->remaining >> 2;
    } else {
        n = u->chunk;
    }
    nlsnd_g2_copy_words(src, u->addr.dst, n);
    if ((snd_upload->remaining -= n * 4) == 0) {
        nlsnd_g2_write_u32(1, 0xa08000b0);
        snd_upload->state++;
        return 0;
    }
    snd_upload->addr.dst += n * 4;
    return 1;
}

int nlsnd_pack_async_step(void)
{
    SndUpload *u;
    unsigned int n;
    unsigned int bytes;
    unsigned int mode;

    switch ((unsigned char)snd_upload->state) {
    case 0:
        return -1;
    case 1:
        if (nlsnd_wait_pause_command() == 0) {
            snd_upload->state++;
        }
        return 1;
    case 2:
        if (nlsnd_g2_read_u32(0xa08000b4) == 0) {
            return 1;
        }
        if (snd_upload->length != 0) {
            nlsnd_start_aica_memmove(snd_upload->addr.move_src, snd_upload->addr.dst + snd_upload->value, snd_upload->length);
        }
        snd_upload->state++;
        return 1;
    case 3:
        if (nlsnd_is_aica_memmove_busy() != 0) {
            return 1;
        }
        snd_upload->state++;
    case 4:
        u = snd_upload;
        mode = u->state & 0x7f00;
        if (mode == 0) {
            if (u->remaining < u->chunk * 4) {
                n = u->remaining >> 2;
            } else {
                n = u->chunk;
            }
            nlsnd_g2_copy_words((unsigned int *)u->src, u->addr.dst, n);
            if ((snd_upload->remaining -= n * 4) == 0) {
                if (snd_upload->state & 0x8000) {
                    nlsnd_g2_write_u32(snd_upload->value, snd_upload->reg + 8);
                }
                nlsnd_g2_write_u32(1, 0xa08000b0);
                snd_upload->state++;
                return 1;
            }
            snd_upload->addr.dst += n * 4;
            snd_upload->src += n * 4;
        } else if (mode == 0x100) {
            nlsnd_g2_write_u32(1, 0xa08000b0);
            snd_upload->state++;
        } else {
            return 0;
        }
        return 1;
    case 5:
        if (nlsnd_g2_read_u32(0xa08000b4) != 0) {
            return 1;
        }
        nlsnd_g2_write_u32(0, 0xa08000b0);
        snd_upload->state = 0;
        return 0;
    }
}

int nlsnd_pack_unload_sync(int slot)
{
    int result;
    unsigned int size;
    unsigned int start;
    unsigned int following;

    if ((result = nlsnd_validate_pack_unload(slot)) != 0) {
        return result;
    }
    size = SLOT(slot)->size;
    start = nlsnd_free_pack_slot(slot, size, &following);
    if ((result = nlsnd_wait_pause_command()) != 0) {
        return result;
    }
    if ((result = nlsnd_wait_arm_ack_set()) != 0) {
        return result;
    }
    if (start != 0) {
        if ((result = nlsnd_start_aica_memmove(start, start - size, following)) != 0) {
            return result;
        }
        if ((result = nlsnd_wait_memmove_idle()) != 0) {
            return result;
        }
    }
    if ((result = nlsnd_release_arm_pause()) != 0) {
        return result;
    }
    return 0;
}

int nlsnd_pack_unload_async(int slot)
{
    int result;
    unsigned int size;
    unsigned int following;

    if ((result = nlsnd_validate_pack_unload(slot)) != 0) {
        return result;
    }
    size = SLOT(slot)->size;
    snd_upload->addr.dst = nlsnd_free_pack_slot(slot, size, &following);
    snd_upload->state = 0x101;
    snd_upload->value = -size;
    snd_upload->length = following;
    return 0;
}

int nlsnd_send_port_command(unsigned short ch, int reg, int value)
{
    unsigned int command;

    command = ((ch & 15) << 24) + reg;
    if ((reg & 0xff00) != 0) {
        switch (reg) {
        case 0x1a0:
        case 0x4a0:
        case 0x9a0:
        case 0xaa0:
        case 0x10a0:
        case 0x19a0:
        case 0x1ca0:
            command += (value & 127) << 16;
            break;
        case 0x2a0:
        case 0x3a0:
            break;
        case 0x5a0:
        case 0x6a0:
        case 0x7a0:
        case 0x11a0:
            command += ((value + 64) & 127) << 16;
            break;
        case 0x1ba0:
            command += (value & 15) << 16;
            break;
        case 0x28a0:
        case 0x29a0:
        case 0x30a0:
            command += ((value - 1) & 15) << 16;
            break;
        default:
            return -2;
        }
    }
    return nlsnd_enqueue_command(command);
}

int nlsnd_send_track_command(int ch, int slot, int reg, int value)
{
    unsigned int command;

    command = ((ch & 15) << 24) + ((slot - 1) & 15) + reg;
    switch (reg) {
    case 0x1b0:
    case 0x2b0:
    case 0x7b0:
    case 0x27b0:
    case 0x40b0:
    case 0x41b0:
        command += (value & 127) << 16;
        break;
    case 0xab0:
    case 0x2ab0:
        command += ((value + 64) & 127) << 16;
        break;
    case 0xcb0:
    case 0xdb0:
    case 0x2cb0:
    case 0x2db0:
        command += (value & 15) << 16;
        break;
    case 0x78b0:
    case 0x7bb0:
        break;
    default:
        return -2;
    }
    return nlsnd_enqueue_command(command);
}

int nlsnd_send_stream_command(int ch, int reg, int value)
{
    unsigned int base;
    unsigned int v;
    unsigned int command;
    unsigned int tmp;
    int res;

    base = ch & 15;
    base <<= 8;
    command = base;
    command += reg;
    v = (value & 127) << 16;
    switch (reg) {
    case 0xa5:
        tmp = base + ((value & 0x7f00) << 8) + 0x70a5;
        if ((res = nlsnd_enqueue_command(tmp)) != 0) {
            return res;
        }
        command = base + v + 0xa5;
        break;
    case 0xa7:
        command += ((value + 64) & 127) << 16;
        break;
    case 0x10a7:
    case 0x20a5:
    case 0x30a5:
    case 0x40a5:
        command += ((value + 64) & 127) << 16;
        break;
    case 0x50a5:
        command += (value & 15) << 16;
        break;
    case 0xa6:
        v += (value & 128) << 5;
        /* fall through */
    case 0x10a5:
        command += v;
        break;
    default:
        return -2;
    }
    return nlsnd_enqueue_command(command);
}

int nlsnd_send_mixer_command(int ch, int reg, int value)
{
    unsigned int command;

    command = ((ch & 15) << 8) + reg;
    switch (reg) {
    case 0xa4:
        if ((reg = nlsnd_enqueue_command(((value & 0x7f00) << 8) + 0x70a4)) != 0) {
            return reg;
        }
        command = ((value & 127) << 16) + 0xa4;
        break;
    case 0x10a4:
        command += (value & 15) << 16;
        break;
    case 0x20a4:
        command += ((value + 64) & 127) << 16;
        break;
    default:
        return -2;
    }
    return nlsnd_enqueue_command(command);
}

int nlsnd_send_system_command(int reg, int value)
{
    unsigned int command;
    int result;

    command = reg;
    switch (reg) {
    case 0xa3:
        command += (value & 15) << 16;
        if ((result = nlsnd_enqueue_command(command)) != 0) {
            return result;
        }
        command += 0x100;
        return nlsnd_enqueue_command(command);
    }
    return -2;
}

int nlsnd_enqueue_command(unsigned int command)
{
    int result;

    result = 0;
    if (snd_lock != 0) {
        return -3;
    }
    snd_lock = -1;
    if (!(command & 0x80)) {
        result = -2;
        goto unlock;
    }
    if (nlsnd_g2_read_u32(snd_queue) != 0) {
        result = -1;
        goto unlock;
    }
    nlsnd_g2_write_u32(command, snd_queue);
    snd_queue += 4;
    if (snd_queue == 0xa0800500) {
        snd_queue = 0xa0800400;
    }
unlock:
    snd_lock = 0;
    return result;
}

int nlsnd_get_port_status(unsigned int bank, int reg)
{
    unsigned int voice;

    if (bank >= 8) {
        return -128;
    }
    voice = SND_RAM + nlsnd_g2_read_u32(snd_voices);
    voice += (bank * 8 + 5) * 4;
    switch (reg) {
    case 0x4a0:
        return nlsnd_g2_read_u32(voice) & 127;
    case 0x10a0:
        return (int)(nlsnd_g2_read_u32(voice) & 0x7f00) >> 8;
    }
    return -128;
}

int nlsnd_get_track_status(unsigned int bank, int index, int reg)
{
    int i;
    unsigned int voice;

    if (bank >= 8) {
        return -128;
    }
    i = index - 1;
    if (i < 0 || i >= 16) {
        return -128;
    }
    voice = SND_RAM + nlsnd_g2_read_u32(snd_voices + 4);
    voice += (bank * 16 + i) * 4;
    if ((bank = (unsigned char)nlsnd_g2_read_u32(voice)) == 255) {
        return -129;
    }
    voice = SND_RAM + nlsnd_g2_read_u32(snd_voices + 8);
    voice += (bank & 63) * 64;
    switch (reg) {
    case 0x1b0:
        return nlsnd_g2_read_u32(voice + 20) & 127;
    case 0x2b0:
        return (int)(nlsnd_g2_read_u32(voice + 20) & 0x7f00) >> 8;
    case 0x27b0:
        return (short)((nlsnd_g2_read_u32(voice + 8) & 0x7f0000) >> 16);
    case 0x2ab0:
        { signed char v = (nlsnd_g2_read_u32(voice + 8) & 0x1f000000) >> 24; return nlsnd_pan_value_table[v]; }
    }
    return -128;
}

int nlsnd_consume_irq_status(void)
{
    unsigned int reg;
    int result;

    reg = snd_voices + 16;
    if ((result = nlsnd_g2_read_u32(reg)) != 0) {
        nlsnd_g2_write_u32(0, reg);
    }
    return result;
}


int nlsnd_get_sequence_status(int id)
{
    unsigned int addr;
    unsigned int flags;
    int i;
    int res;

    addr = SND_RAM + nlsnd_g2_read_u32(snd_voices + 12);
    for (i = 0; i < 16; i++, addr += 48) {
        flags = (unsigned char)nlsnd_g2_read_u32(addr);
        if (flags & 0x80) {
            if ((short)((nlsnd_g2_read_u32(addr) & 0x00ff0000) >> 16) == id) {
                res = 0x100;
                if (flags & 1) {
                    res = 0x101;
                }
                return res;
            }
        }
    }
    return 0;
}

void nlsnd_read_aica_reg_ec(void)
{
    nlsnd_g2_read_u32(0xa08000ec);
}

void nlsnd_read_aica_reg_e8(void)
{
    nlsnd_g2_read_u32(0xa08000e8);
}

unsigned int nlsnd_get_free_bank_ram(void)
{
    return nlsnd_g2_read_u32(0xa0800088) - snd_bank_used;
}

char *nlsnd_get_version_string(void)
{
    return nlsnd_version_string;
}

int nlsnd_stream_configure_channels(short mono, short stereo, short flags)
{
    short count;
    short i;
    int size;
    unsigned int avail;
    unsigned int base;
    unsigned int offset;
    unsigned int reg;

    if (flags != 0) {
        return -2;
    }
    if ((count = stereo * 2 + mono) > 8) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (CHANNEL(i)->state == 1) {
            return -3;
        }
    }
    nlsnd_g2_write_u32(mono, 0xa08000a0);
    nlsnd_g2_write_u32(stereo, 0xa08000a4);
    avail = nlsnd_g2_read_u32(0xa080008c);
    if (count != 0) {
        { int lim = 0x4000; if ((snd_stream_buf_size = ((avail - count * 64) / (unsigned int)count) & 0x7fffffe0) > lim) snd_stream_buf_size = lim; }
        size = snd_stream_buf_size + 64;
        reg = nlsnd_g2_read_u32(snd_mixer);
        if (reg & 31) {
            reg = (reg & ~31) + 32;
        }
        offset = snd_ram_size - size - reg;
        base = 0xa0800100;
    } else {
        size = 0;
        snd_stream_buf_size = 0;
    }
    nlsnd_g2_write_u32(size, 0xa08000a8);
    for (i = 0; i < mono; i++, base += 96) {
        CHANNEL(i)->state = CHANNEL(i)->busy = 0;
        CHANNEL(i)->buffer[0] = offset + SND_RAM;
        nlsnd_g2_write_u32(offset, base + 12);
        offset -= size;
        CHANNEL(i)->buffer[1] = 0;
        nlsnd_g2_write_u32(0, base + 16);
        CHANNEL(i)->status = base + 20;
        CHANNEL(i)->control = base + 4;
    }
    while (i < mono + stereo) {
        CHANNEL(i)->state = CHANNEL(i)->busy = 0;
        CHANNEL(i)->buffer[1] = offset + SND_RAM;
        nlsnd_g2_write_u32(offset, base + 16);
        offset -= size;
        CHANNEL(i)->buffer[0] = offset + SND_RAM;
        nlsnd_g2_write_u32(offset, base + 12);
        offset -= size;
        CHANNEL(i)->status = base + 20;
        CHANNEL(i)->control = base + 4;
        i++;
        base += 96;
    }
    for (; i < 8; i++) {
        CHANNEL(i)->state = -1;
        CHANNEL(i)->busy = 0;
        CHANNEL(i)->buffer[0] = CHANNEL(i)->buffer[1] = -1;
    }
    nlsnd_enqueue_command(0xa1);
    return 0;
}

unsigned char *nlsndStreamGetHdInfo(unsigned char *header, unsigned int *size)
{
    *size = (unsigned int)header[7] << 4;
    return header;
}


typedef struct {
    char pad00[8];
    unsigned char format;
    char pad09[0x2a - 9];
    unsigned short rate;
} StreamHeader;

void sound_stream_set_channel_header(short ch, StreamHeader *h)
{
    short format;
    unsigned int dst;
    unsigned int src;

    if (sound_stream_channels[ch].state != 1) {
        return;
    }
    if (sound_stream_channels[ch].busy != 0) {
        return;
    }
    dst = 0xa0800100 + ch * 96;
    dst += 32;
    src = (unsigned int)h;
    nlsnd_g2_copy_words((volatile unsigned int *)src, dst, 16);
    sound_stream_channels[ch].rate = h->rate;
    format = h->format;
    switch (format) {
    case 0:
        sound_stream_channels[ch].bits = 16;
        break;
    case 1:
        sound_stream_channels[ch].bits = 8;
        break;
    case 2:
    case 3:
        sound_stream_channels[ch].bits = 4;
        break;
    }
}

int sound_stream_get_channel_word(short ch, short k, int *time)
{
    if (sound_stream_channels[ch].state != 1) {
        return 0;
    }
    *time = snd_stream_buf_size;
    return sound_stream_channels[ch].buffer[k];
}

int sound_stream_get_channel_rate(short ch)
{
    if (CHANNEL(ch)->state != 1) {
        return 0;
    }
    return CHANNEL(ch)->rate;
}

int sound_stream_get_channel_bits(short ch)
{
    if (CHANNEL(ch)->state != 1) {
        return 0;
    }
    return CHANNEL(ch)->bits;
}

int sound_stream_get_play_position(short ch)
{
    if (CHANNEL(ch)->state != 1 || !CHANNEL(ch)->busy) {
        return 0;
    }
    return nlsnd_g2_read_u32(CHANNEL(ch)->status);
}

short sound_stream_allocate_channel(short kind)
{
    short i;
    short found = 0;

    if (kind == 1) {
        for (i = 0; i < 8; i++) {
            if (CHANNEL(i)->state == 0 && CHANNEL(i)->buffer[1] == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            goto reserve;
        }
    } else if (kind == 2) {
        for (i = 0; i < 8; i++) {
            if (CHANNEL(i)->state == 0 && CHANNEL(i)->buffer[1] != 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            goto reserve;
        }
    }
    return -1;
reserve:
    CHANNEL(i)->state = 1;
    return i;
}

void sound_stream_release_channel(short ch)
{
    if (CHANNEL(ch)->state != 1) {
        return;
    }
    if (!CHANNEL(ch)->busy) {
        CHANNEL(ch)->state = 0;
    }
}

void nlsnd_stream_start_channel(short ch)
{
    unsigned int cmd;

    if (CHANNEL(ch)->state != 1) {
        return;
    }
    if (CHANNEL(ch)->busy) {
        return;
    }
    cmd = 0x1a1 + (ch << 12);
    nlsnd_enqueue_command(cmd);
    CHANNEL(ch)->busy = 1;
}

void nlsnd_stream_stop_channel(short ch)
{
    unsigned int command;
    unsigned int status;
    /* SHCMDL proof (5.1r01): without register (4x weight), 0x40000 (w=8) and
       ch*24 (w=6) outrank n/key (w=5) and reg (w=4..5), preventing ROM order
       r14=n/key, r13=reg, r12=0x40000, r11=n2, r10=reg2, r9=ch*24, r8=base. */
    register unsigned int key;
    register unsigned int reg;
    unsigned int reg2;
    register unsigned int n;
    unsigned int n2;
    register unsigned int limit;

    if (sound_stream_channels[ch].state != 1) {
        return;
    }
    if (!sound_stream_channels[ch].busy) {
        return;
    }
    status = 0xa0800128 + ch * 96;
    command = 0x2a1 + (ch << 12);
    reg = sound_stream_channels[ch].control;
    limit = 0x40000;
    for (n = 0; n < limit; n++) {
        if (nlsnd_g2_read_u32(reg) != 0) {
            goto ready1;
        }
    }
    goto done;
ready1:
    reg = nlsnd_g2_read_u32(reg);
    reg |= 0xa0000000;
    key = nlsnd_g2_read_u32(reg);
    key &= 0x7ff;
    nlsnd_g2_write_u32(key, reg);
    if ((nlsnd_g2_read_u32(status) & 0x300) == 0x100) {
        reg2 = sound_stream_channels[ch].control + 4;
        for (n2 = 0; n2 < limit; n2++) {
            if (nlsnd_g2_read_u32(reg2) != 0) {
                goto ready2;
            }
        }
        goto done;
    ready2:
        {
            /* SHCMDL proof: register raises val neighbor weight on #0/key/reg_after */
            register int val;
            reg2 = nlsnd_g2_read_u32(reg2);
            reg2 |= 0xa0000000;
            val = nlsnd_g2_read_u32(reg2);
            val &= 0x7ff;
            nlsnd_g2_write_u32(val, reg2);
        }
    }
    {
        /* SHCMDL proof: register key_on balances command vs status spill slots (@r15/@(4,r15)) */
        register unsigned int key_on = key | 0x8000;
        nlsnd_g2_write_u32(key_on, reg);
    }
done:
    nlsnd_enqueue_command(command);
    sound_stream_channels[ch].busy = 0;
}

void nlsnd_stream_noop_stub_a(void)
{
}

void nlsnd_stream_noop_stub_b(void)
{
}

void nlsnd_stream_init_header(char *dst)
{
    char *src = nlsnd_stream_header_template;
    char *p = dst;
    int i;

    for (i = 0; i < 64; i++) {
        *p++ = *src++;
    }
}

void nlsnd_header_set_packed_bits(char *header, short a, short b)
{
    *(unsigned short *)(header + 34) = (a << 11) | b;
}

void sound_format_set_selector_bits(void *object, short value)
{
    char *p = (char *)object + 9;

    switch (value) {
    case 1:
        *p &= 128;
        break;
    case 2:
        *p = (*p & 128) | 1;
        break;
    case 4:
        *p = (*p & 128) | 2;
        break;
    default:
        return;
    }
}

void nlsnd_stream_set_channel_volume(char *header, short ch, int vol)
{
    header[ch * 4 + 49] = vol;
}

void sound_sample_set_channel_pan(char *header, short ch, int pan)
{
    header[ch * 4 + 50] = pan;
}

void format_selector_set_mode_byte(void *object, short value)
{
    char *p = (char *)object;

    switch (value) {
    case 4:
        p[8] = 3;
        break;
    case 8:
        p[8] = 1;
        break;
    case 16:
        p[8] = 0;
        break;
    default:
        break;
    }
    return;
}

void format_selector_write_mode_quartet(char *p, int format, int mode)
{
    int packed = (short)format;

    packed <<= 4;
    p += 0x33;
    packed |= (short)mode;
    format = 4;
    do {
        *p = packed;
        p += 4;
    } while (--format);
}

void nlsnd_header_fill_channel_flags(char *p, int val)
{
    char *q = p + 48;
    int i;

    for (i = 0; i < 4; i++) {
        *q = val;
        q += 4;
    }
}

int nlsnd_header_query_field(void *arg, int what, short channel, int unused_r7)
{
    char *s = (char *)arg;
    int rate;
    int bytes = *(int *)(s + 12);
    int width;
    int bits;

    switch (s[9] & 3) {
    case 0:
        width = 1;
        break;
    case 1:
        width = 2;
        break;
    case 2:
        width = 4;
        break;
    }
    switch (s[8]) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 8;
        break;
    case 2:
    case 3:
        bits = 4;
        break;
    }
    switch (what) {
    case 0:
        return *(unsigned short *)(s + 42);
    case 1:
        return bits;
    case 2:
        return bytes * 8 / bits / width;
    case 3:
        return bytes;
    case 4:
        return width;
    case 5:
        return (unsigned char)s[channel * 4 + 49];
    case 6:
        return (unsigned char)s[channel * 4 + 50];
    case 7:
        return (unsigned char)s[51] & 15;
    case 8:
        return ((unsigned char)s[51] & 0xf0) >> 4;
    case 9:
        if ((unsigned char)s[31]) {
            return 0;
        }
        if ((rate = *(unsigned short *)(s + 22) >> 6) == 0) {
            return 1;
        }
        return rate;
    case 10:
        return (unsigned char)s[30];
    }
    return -1;
}

void nlsnd_stream_set_subchannel_volume(short ch, short sub, short val)
{
    unsigned int cmd;

    if (CHANNEL(ch)->state != 1) {
        return;
    }
    cmd = (((ch << 12) | (val << 16)) | 0xa2) + (sub << 11);
    nlsnd_enqueue_command(cmd);
}

void nlsnd_stream_set_channel_pitch(short ch, short val)
{
    unsigned int cmd;

    if (CHANNEL(ch)->state != 1) {
        return;
    }
    cmd = (((val + 64) << 16) | (ch << 12)) | 0xca1;
    nlsnd_enqueue_command(cmd);
}

void nlsnd_stream_set_subchannel_pan(short ch, short sub, short val)
{
    unsigned int cmd;

    if (CHANNEL(ch)->state != 1) {
        return;
    }
    cmd = (((ch << 12) | (val << 16)) | 0x1a2) + (sub << 11);
    nlsnd_enqueue_command(cmd);
}

void nlsnd_stream_set_channel_filter(short ch, short val)
{
    unsigned int cmd;

    if (CHANNEL(ch)->state != 1) {
        return;
    }
    cmd = (((val + 64) << 16) | (ch << 12)) | 0x8a1;
    nlsnd_enqueue_command(cmd);
}

void nlsnd_stream_set_channel_resonance(short ch, short val)
{
    unsigned int cmd;

    if (CHANNEL(ch)->state != 1) {
        return;
    }
    cmd = (((val + 64) << 16) | (ch << 12)) | 0x9a1;
    nlsnd_enqueue_command(cmd);
}

void nlsnd_stream_set_effect_params(short ch, short a, short b)
{
    unsigned int cmd1;
    unsigned int cmd2;

    if (sound_stream_channels[ch].state != 1) {
        return;
    }
    cmd1 = ((ch << 12) | (b << 16)) | 0x2a2;
    nlsnd_enqueue_command(cmd1);
    cmd2 = ((a << 16) | (ch << 12)) | 0x3a2;
    nlsnd_enqueue_command(cmd2);
    if (sound_stream_channels[ch].buffer[1] != 0) {
        cmd1 += 0x800;
        nlsnd_enqueue_command(cmd1);
        cmd2 += 0x800;
        nlsnd_enqueue_command(cmd2);
    }
}

void nlsnd_stream_set_channel_lfo(short ch, short a, short b)
{
    unsigned int cmd;

    if (sound_stream_channels[ch].state != 1) {
        return;
    }
    cmd = ((ch << 12) | (a << 16)) | 0xaa1;
    nlsnd_enqueue_command(cmd);
    cmd = ((b << 16) | (ch << 12)) | 0xba1;
    nlsnd_enqueue_command(cmd);
}

void nlsnd_dma_init_handles(void)
{
    int i;
    SndDmaHandle *p = nlsnd_dma_handles;

    for (i = 0; i < 16; i++) {
        p->active = 0;
        p++;
    }
    snd_dma_mode = 0;
}

void nlsnd_g2_dma_set_mode(int mode)
{
    if (mode == 0) {
        snd_dma_mode = mode;
    }
}

int nlsnd_g2_dma_get_mode(void)
{
    return snd_dma_mode;
}

SndDmaHandle *nlsnd_g2_dma_alloc_handle(void)
{
    /* SHCMDL proof (5.1r01): complete 4-clique {p,i,#1,#16} has w(p)=9 > w(i)=5;
       without register (4x weight -> 20 > 9), p always wins r4 over i. */
    register int i;
    SndDmaHandle *p = nlsnd_dma_handles;

    for (i = 0; i < 16; i++) {
        if (p->active == 0) {
            p->active = 1;
            return p;
        }
        p++;
    }
    return 0;
}

int nlsnd_g2_dma_free_handle(int *p)
{
    if (*p == 1) {
        unsigned int zero = 0;
        *p = zero;
        return zero;
    }
    return -1;
}

int nlsnd_g2_dma_transfer_data(SndDmaHandle *h, volatile unsigned int *src, unsigned int dst, unsigned int bytes)
{
    if (h->active != 1) {
        return -1;
    }
    if ((unsigned int)src & 31) {
        return -2;
    }
    if (dst & 31) {
        return -3;
    }
    if (bytes & 31) {
        return -4;
    }
    if (snd_dma_mode == 0) {
        nlsnd_g2_copy_words(src, dst, bytes >> 2);
    } else if (snd_dma_mode != 1) {
        return -5;
    }
    return 0;
}

int nlsnd_g2_dma_get_status(SndDmaHandle *h)
{
    if (h->active != 1) {
        return -1;
    }
    if (snd_dma_mode == 0) {
        return 0x100;
    }
    if (snd_dma_mode != 1) {
        return -5;
    }
    return 0;
}
