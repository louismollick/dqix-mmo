#include <globaldefs.h>

#if defined(jpn)
#define data_020ee278 data_020ee384
#endif

extern const unsigned long data_020ee278[256];

extern "C"
{
    unsigned long func_01ff85f0(unsigned char arg0, unsigned long arg1);

    unsigned long ComputeCRC32_01ff85b8(const unsigned char* bytes, unsigned long length)
    {
        unsigned long crc = 0xffffffff;
        if (bytes != NULL)
        {
            for (; length != 0; length--)
                crc = func_01ff85f0(*bytes++, crc);
        }
        return ~crc;
    }

    unsigned long func_01ff85f0(unsigned char arg0, unsigned long arg1)
    {
        return data_020ee278[(arg1 ^ arg0) & 0xff] ^ (arg1 >> 8);
    }

    unsigned long func_01ff860c(const unsigned char* arg0)
    {
        unsigned long var0 = 0xffffffff;
        if (arg0 != NULL)
        {
            for (; *arg0 != '\0'; arg0++)
                var0 = func_01ff85f0(*arg0, var0);
        }
        return ~var0;
    }
}
