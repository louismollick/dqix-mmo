#include <globaldefs.h>

#define cpd ((unsigned char*)dst)
#define lpd ((unsigned int*)dst)

#define deref_auto_inc(p) *(p)++

// USA: FillMemory_02001b2c
extern "C" ARM void FillMemory_02001b2c(void* dst, int value, unsigned int length) {
    unsigned int fillWord = (unsigned char)value;
    unsigned int count;

    if (length >= 32) {
        count = (-(unsigned int)dst) & 3;

        if (count) {
            length -= count;
            do {
                deref_auto_inc(cpd) = fillWord;
            } while (--count);
        }

        if (fillWord) {
            fillWord |= fillWord << 24 | fillWord << 16 | fillWord << 8;
        }

        count = length >> 5;

        if (count) {
            do {
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
                deref_auto_inc(lpd) = fillWord;
            } while (--count);
        }

        count = (length & 31) >> 2;

        if (count) {
            do {
                deref_auto_inc(lpd) = fillWord;
            } while (--count);
        }

        length &= 3;
    }

    if (length) {
        do {
            deref_auto_inc(cpd) = fillWord;
        } while (--length);
    }
}
