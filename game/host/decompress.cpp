// The SDK's streaming decompressors: each takes the next piece of input and
// can stop anywhere, keeping its place in the context.
typedef unsigned char u8;

struct LZContext
{
    u8* dst;
    int left;
    int length;
    u8 unused[3];
    u8 flags, bits, state, extended;
};

extern "C" int DecompressA(LZContext* c, const u8* src, unsigned int size)
{
    while (c->left > 0)
    {
        if (c->bits == 0)
        {
            if (size == 0) break;
            c->flags = *src++;
            c->bits = 8;
            size--;
            continue;
        }
        if (size == 0) break;
        if (!(c->flags & 0x80))
        {
            *c->dst++ = *src++;
            c->left--;
            size--;
        }
        else
        {
            // the length: one to three bytes, state counts down to the distance's byte
            while (c->state != 0)
            {
                if (!c->extended)
                {
                    c->length = *src++ + 0x30;
                    c->state = 0;
                }
                else if (--c->state == 0) c->length += *src++;
                else if (c->state == 1) c->length += *src++ << 8;
                else
                {
                    c->length = *src++;
                    if (c->length & 0xe0)
                    {
                        c->length += 0x10;
                        c->state = 0;
                    }
                    else if (c->length & 0x10) c->length = 0x1110 + ((c->length & 15) << 16);
                    else
                    {
                        c->length = 0x110 + ((c->length & 15) << 8);
                        c->state = 1;
                    }
                }
                if (--size == 0) return c->left;
            }
            int distance = ((c->length & 15) << 8 | *src++) + 1;
            c->state = 3;
            size--;
            for (c->length >>= 4; c->length > 0; c->length--)
            {
                *c->dst = c->dst[-distance];
                c->dst++;
                c->left--;
            }
        }
        if (c->left == 0) break;
        c->flags <<= 1;
        c->bits--;
    }
    return c->left;
}

struct HuffmanContext
{
    unsigned int* dst;
    int left;
    u8* node;
    unsigned int source;
    unsigned int out;
    short treeLeft;
    u8 sourceBits, outBits, symbolBits;
    u8 unused[3];
    u8 tree[512];
};

extern "C" int DecompressB(HuffmanContext* c, const u8* src, unsigned int size)
{
    if (c->treeLeft < 0)
    {
        c->treeLeft = (*src + 1) * 2 - 1;
        *c->node++ = *src++;
        size--;
    }
    while (c->treeLeft > 0)
    {
        if (size == 0) return c->left;
        *c->node++ = *src++;
        size--;
        if (--c->treeLeft == 0) c->node = c->tree + 1;
    }
    while (c->left > 0)
    {
        while (c->sourceBits < 32)
        {
            if (size == 0) return c->left;
            c->source |= *src++ << c->sourceBits;
            size--;
            c->sourceBits += 8;
        }
        while (c->sourceBits > 0)
        {
            unsigned int bit = c->source >> 31;
            u8 node = *c->node;
            c->node = (u8*)((unsigned int)c->node & ~1) + (((node & 0x3f) + 1) << 1) + bit;
            c->source <<= 1;
            c->sourceBits--;
            if (!((node << bit) & 0x80)) continue;
            c->out = c->out >> c->symbolBits | *c->node << (32 - c->symbolBits);
            c->node = c->tree + 1;
            c->outBits += c->symbolBits;
            if (c->left <= c->outBits >> 3)
            {
                c->out = (int)c->out >> (32 - c->outBits);
                c->outBits = 32;
            }
            if (c->outBits != 32) continue;
            *c->dst++ = c->out;
            c->outBits = 0;
            c->left -= 4;
            if (c->left <= 0)
            {
                c->left = 0;
                return 0;
            }
        }
    }
    return c->left;
}

struct RunContext
{
    u8* dst;
    int left;
    u8 unused[3];
    u8 flags;
    unsigned short length;
};

extern "C" int DecompressC(RunContext* c, const u8* src, unsigned int size)
{
    while (c->left > 0)
    {
        if (c->length > 0 && !(c->flags & 0x80))
        {
            c->length--;
            *c->dst++ = *src++;
            c->left--;
        }
        else if (c->length > 0)
        {
            for (; c->length > 0; c->length--, c->left--) *c->dst++ = *src;
            src++;
        }
        else
        {
            c->flags = *src++;
            c->length = (c->flags & 0x7f) + (c->flags & 0x80 ? 3 : 1);
        }
        if (--size == 0) break;
    }
    return c->left;
}

/** Unpacks a program module over itself, from the end down. The sizes are the last words of the packed module. */
extern "C" void func_02000970(unsigned char* end)
{
    unsigned int sizes = ((unsigned int*)end)[-2];
    unsigned char* to = end + ((unsigned int*)end)[-1];
    const unsigned char* from = end - (sizes >> 24);
    const unsigned char* start = end - (sizes & 0xffffff);
    while (from > start)
    {
        unsigned int flags = *--from;
        for (int i = 0; i < 8 && from > start; i++, flags <<= 1)
        {
            if (!(flags & 0x80)) { *--to = *--from; continue; }
            unsigned int high = *--from, low = *--from;
            unsigned int distance = ((high << 8 | low) & 0xfff) + 2;
            for (int left = (high >> 4) + 3; left != 0; left--)
            {
                unsigned char copied = to[distance];
                *--to = copied;
            }
        }
    }
}
