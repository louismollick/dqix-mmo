// Each console owns a table outside the checkpoint ranges. A byte per
// 64 KiB page tells the encoder which large display banks need comparing.
// Restoring a checkpoint invalidates the table (server/src/console.ts).
static unsigned char* const pages = (unsigned char*)0x04010000;
static const unsigned start = 0x06000000, end = 0x068a4000;

extern "C" {
unsigned char* DisplayPages() { return pages; }

static inline void changed(unsigned address, unsigned size)
{
    if (size && address < end && address + size > start)
        __builtin_memset(pages + (address >> 16), 1, ((address + size - 1) >> 16) - (address >> 16) + 1);
}

void MoveBytes(void* to, const void* from, unsigned size)
{
    __builtin_memmove(to, from, size);
    changed((unsigned)to, size);
}

void FillBytes(void* to, unsigned value, unsigned size)
{
    __builtin_memset(to, value, size);
    changed((unsigned)to, size);
}

// On a DS a misaligned load comes back rotated and a misaligned store goes
// to the address below. LLVM also emits intentionally unaligned byte copies.
unsigned CheckedLoad(unsigned address, unsigned offset, unsigned mask)
{
#ifdef CHECKED
    if ((address + offset) & mask) __builtin_trap();
#endif
    return address;
}

// A Wasm offset cannot wrap. Copy the exact low bytes, including unaligned
// values. An eight-byte write can straddle at most two pages.
#define STORE(name, Value, Stored)                                                  \
    void name(unsigned base, Value value, unsigned offset, unsigned mask)            \
    {                                                                               \
        unsigned address = CheckedLoad(base, offset, mask) + offset;                 \
        if (address < base) __builtin_trap();                                       \
        Stored v = (Stored)value;                                                   \
        __builtin_memcpy((void*)address, &v, sizeof(v));                            \
        if (address - (start - 7) < end - (start - 7))                              \
            __builtin_memset(pages + (address >> 16), 1, 2);                        \
    }

STORE(Store8, unsigned, unsigned char)
STORE(Store16, unsigned, unsigned short)
STORE(Store32, unsigned, unsigned)
STORE(Store64, unsigned long long, unsigned long long)
STORE(Store64Low8, unsigned long long, unsigned char)
STORE(Store64Low16, unsigned long long, unsigned short)
STORE(Store64Low32, unsigned long long, unsigned)
STORE(StoreF32, float, float)
STORE(StoreF64, double, double)
}
