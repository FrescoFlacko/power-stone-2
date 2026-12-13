/* @unit 0c2ce7e0-0c2cee90 @fill 00 @shc 5.1r11 -extra=a=800 */
extern const unsigned int texture_split_second_stride[];
extern const unsigned int texture_split_first_stride[];

typedef struct {
    unsigned int mode;
    unsigned int depth;
    unsigned int format;
    unsigned int width;
    unsigned int height;
    unsigned int bytes;
    unsigned int flags;
} TextureFormat;

void kamui_texture_calc_byte_count(TextureFormat *);
int kamui_texture_linear_byte_count(TextureFormat *);
int kamui_texture_vq_byte_count(TextureFormat *);
int kamui_texture_rect_byte_count(TextureFormat *);
int kamui_texture_small_vq_byte_count(TextureFormat *);

int kmtex_CheckTextureFormat(TextureFormat *s, unsigned int width, unsigned int height, unsigned int format) {
    int zero = 0;
    int error = zero;
    unsigned int size = zero;
    unsigned int kind = format & 0xff00;
    unsigned int pixel = format & 255;
    unsigned int one;
    if ((kind == 0x1000) || (kind == 0x1100))
        s->mode = 3;
    else
        s->mode = 2;
    one = 1;
    if ((kind == 0x500) || (kind == 0x600)) {
        s->depth = one;
        s->format = 0x28000000;
    }
    else
        if ((kind == 0x700) || (kind == 0x800)) {
        s->depth = one;
        s->format = 0x30000000;
    }
    else
    {
        s->depth = one;
        switch (pixel) {
            case 0:
                s->format = zero;
                break;
            case 1:
                s->format = 0x08000000;
                break;
            case 2:
                s->format = 0x10000000;
                break;
            case 3:
                s->format = 0x18000000;
                break;
            case 4:
                s->format = 0x20000000;
                break;
            default:
                error = 4;
                break;
        }
    }
    s->width = width;
    s->height = height;
    switch (width) {
        case 8:
            break;
        case 16:
            size = 8;
            break;
        case 32:
            size = 16;
            break;
        case 64:
            size = 24;
            break;
        case 128:
            size = 32;
            break;
        case 256:
            size = 40;
            break;
        case 512:
            size = 48;
            break;
        case 1024:
            size = 56;
            break;
        default:
            error = 4;
    }
    switch (height) {
        case 8:
            break;
        case 16:
            goto set_height_bit;
set_height_bit:
            size |= one;
            break;
        case 32:
            size |= 2;
            break;
        case 64:
            size |= 3;
            break;
        case 128:
            size |= 4;
            break;
        case 256:
            size |= 5;
            break;
        case 512:
            size |= 6;
            break;
        case 1024:
            size |= 7;
            break;
        default:
            error = 4;
            break;
    }
    if ((((((kind != 0x900) && (kind != 0xb00)) && (kind != 0xd00)) && (kind != 0x500)) && (kind != 0x700)) && (width != height))
        error = 4;
    s->flags = zero;
    if ((((((kind == 0xf00) || (kind == 0x200)) || (kind == 0x400)) || (kind == 0x1100)) || (kind == 0x600)) || (kind == 0x800))
        s->flags |= 0x80000000;
    if ((kind == 0xb00) || (kind == 0x900))
        s->flags |= 0x04000000;
    if ((((kind == 0x300) || (kind == 0x400)) || (kind == 0x1000)) || (kind == 0x1100))
        s->flags |= 0x40000000;
    if (kind == 0xb00)
        s->flags |= 0x02000000;
    if ((((kind == 0x500) || (kind == 0x600)) || (kind == 0x700)) || (kind == 0x800))
        s->flags |= 0x8000;
    s->flags |= size;
    kamui_texture_calc_byte_count(s);
    return error;
}

int kmtex_GetTextureLevel(int width, int height) {
    if (width >= height)
        width = height;
    switch (width) {
        case 1:
            return 0;
        case 2:
            return 1;
        case 4:
            return 2;
        case 8:
            return 3;
        case 16:
            return 4;
        case 32:
            return 5;
        case 64:
            return 6;
        case 128:
            return 7;
        case 256:
            return 8;
        case 512:
            return 9;
        case 1024:
            return 10;
        default:
            return 3;
    }
}

int kmtex_ConfirmSmallVQ(int a4) {
    TextureFormat *s = (TextureFormat *) a4;
    const unsigned long mip = 0x80000000;
    switch (s->width) {
        case 8:
            if (s->flags & mip)
            return 2;
            return 1;
        case 16:
            if (s->flags & mip)
            return 4;
            return 3;
        case 32:
            if (s->flags & mip)
            return 6;
            else return 5;
        case 64:
            if (s->flags & mip)
            return 8;
            return 7;
        default:
            return 5;
    }
}

void kamui_texture_calc_byte_count(TextureFormat *s) {
    unsigned int bytes;
    if (((unsigned short) s->mode) == 3)
        bytes = kamui_texture_small_vq_byte_count(s);
    else
        if (s->flags & 0x40000000)
        bytes = kamui_texture_vq_byte_count(s);
    else
        if ((s->flags & 0x8000) != 0)
        bytes = kamui_texture_rect_byte_count(s);
    else
        bytes = kamui_texture_linear_byte_count(s);
    s->bytes = bytes;
}

int kamui_texture_linear_byte_count(TextureFormat *s) {
    unsigned int width = s->width;
    unsigned int height = s->height;
    unsigned int count = width * height;
    if (s->flags & 0x80000000) {
        unsigned int min_dimension;
        width >>= 1;
        height >>= 1;
        min_dimension = (width < height) ? (width) : (height);
        while (min_dimension > 1) {
            count += width * height;
            width >>= 1;
            height >>= 1;
            min_dimension >>= 1;
        }
        if (width == height)
            count += 4;
        else
            count += width * height;
    }
    if (s->depth == 1)
        count <<= 1;
    else
        count <<= 2;
    return count;
}

int kamui_texture_vq_byte_count(TextureFormat *s) {
    unsigned int width = s->width;
    unsigned int height = s->height;
    unsigned int count;
    width >>= 1;
    height >>= 1;
    count = width * height;
    if (s->flags & 0x80000000) {
        unsigned int min_dimension;
        width >>= 1;
        height >>= 1;
        min_dimension = (width < height) ? (width) : (height);
        while (min_dimension > 1) {
            count += width * height;
            width >>= 1;
            height >>= 1;
            min_dimension >>= 1;
        }
        if (width == height)
            count += 2;
        else
            count += width * height;
        count += 10;
    }
    else
        if ((s->width == 8) && (s->height == 8)) {
        count += 16;
    }
    count += 2048;
    return count;
}

int kamui_texture_rect_byte_count(TextureFormat *s) {
    unsigned int width = s->width;
    unsigned int height = s->height;
    unsigned int count = width * height;
    if (s->flags & 0x80000000) {
        unsigned int min_dimension;
        width >>= 1;
        height >>= 1;
        min_dimension = (width < height) ? (width) : (height);
        while (min_dimension > 1) {
            count += width * height;
            width >>= 1;
            height >>= 1;
            min_dimension >>= 1;
        }
        if (width == height)
            count += 1;
        else
            count += width * height;
        if (s->format == 0x28000000)
            count += 43;
        else
            count += 11;
    }
    if (s->format == 0x28000000) {
        if (count == 1)
            count = 1;
        else
            count >>= 1;
    }
    return count;
}

int kamui_texture_small_vq_byte_count(TextureFormat *s) {
    unsigned int width = s->width;
    unsigned int original_width = width;
    unsigned int height = s->height;
    unsigned int original_height;
    unsigned int count;
    int level;
    original_height = height;
    width >>= 1;
    height >>= 1;
    count = width * height;
    level = kmtex_GetTextureLevel(original_width, original_height);
    if ((s->flags & 0x80000000) != 0) {
        unsigned int min_dimension;
        width >>= 1;
        height = height >> 1;
        min_dimension = (width < height) ? (width) : (height);
        while (min_dimension > 1) {
            count += width * height;
            width >>= 1;
            height >>= 1;
            min_dimension >>= 1;
        }
        if (width == height)
            count += 2;
        else
            count += width * height;
        count += 10;
        count += texture_split_first_stride[level];
    }
    else
    {
        count += texture_split_second_stride[level];
    }
    return count;
}
