// The checked build's loads and stores (tools/rewrite.ts). On a DS a misaligned
// load comes back rotated and a misaligned store goes to the address below.
#ifdef CHECKED
extern "C" {
unsigned CheckedLoad(unsigned address, unsigned offset, unsigned mask)
{
    if ((address + offset) & mask) __builtin_trap();
    return address;
}

#define CHECKED_STORE(name, Value, Stored)                                          \
    void name(unsigned address, Value value, unsigned offset, unsigned mask)        \
    {                                                                               \
        if ((address + offset) & mask) __builtin_trap();                            \
        *(Stored*)(address + offset) = (Stored)value;                               \
    }
CHECKED_STORE(CheckedStore16, unsigned, unsigned short)
CHECKED_STORE(CheckedStore32, unsigned, unsigned)
CHECKED_STORE(CheckedStore64, unsigned long long, unsigned long long)
CHECKED_STORE(CheckedStore64Low16, unsigned long long, unsigned short)
CHECKED_STORE(CheckedStore64Low32, unsigned long long, unsigned)
CHECKED_STORE(CheckedStoreF32, float, float)
CHECKED_STORE(CheckedStoreF64, double, double)
}
#endif
