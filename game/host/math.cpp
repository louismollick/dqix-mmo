// Matrix writes, and the DS's divider and square root registers.
#include "host.h"
#include "NitroSDK/Matrix.h"

#define ONE 0x1000
static inline void write(void* out, const int* from, int count) { __builtin_memcpy(out, from, count * 4); }
#define WRITE(...) const int m[] = { __VA_ARGS__ }; write(out, m, sizeof(m) / 4)

extern "C" void Mat3x3_WriteIdentity(Matrix3x3* out) { WRITE(ONE, 0, 0, 0, ONE, 0, 0, 0, ONE); }
extern "C" void Mat3x3_WriteRotationY(Matrix3x3* out, int s, int c) { WRITE(c, 0, -s, 0, ONE, 0, s, 0, c); }
extern "C" void Mat3x3_WriteRotationZ(Matrix3x3* out, int s, int c) { WRITE(c, s, 0, -s, c, 0, 0, 0, ONE); }
extern "C" void Mat4x3_WriteIdentity(Matrix4x3* out) { WRITE(ONE, 0, 0, 0, ONE, 0, 0, 0, ONE, 0, 0, 0); }
extern "C" void Mat4x3_WriteRotationX(Matrix4x3* out, int s, int c) { WRITE(ONE, 0, 0, 0, c, s, 0, -s, c, 0, 0, 0); }
extern "C" void Mat4x3_WriteRotationY(Matrix4x3* out, int s, int c) { WRITE(c, 0, -s, 0, ONE, 0, s, 0, c, 0, 0, 0); }
extern "C" void Mat4x3_WriteRotationZ(Matrix4x3* out, int s, int c) { WRITE(c, s, 0, -s, c, 0, 0, 0, ONE, 0, 0, 0); }
extern "C" void Mat4x4_WriteIdentity(Matrix4x4* out) { WRITE(ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE); }

extern "C" void Mat4x3_ConvertTo4x4(const Matrix4x3* in, Matrix4x4* out)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 3; j++) out->entries[i * 4 + j] = in->entries[i * 3 + j];
        out->entries[i * 4 + 3] = i == 3 ? ONE : 0;
    }
}

extern "C" void Mat4x4_ConvertTo4x3(const Matrix4x4* in, Matrix4x3* out)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++) out->entries[i * 3 + j] = in->entries[i * 4 + j];
}

extern "C" unsigned int CountLeadingZeros_020c9a4c(unsigned int value) { return value ? __builtin_clz(value) : 32; }

#define REGISTER(type, address) (*(volatile type*)(address))

/** Fills the divider's result registers. */
extern "C" void RunDivider()
{
    int mode = REGISTER(unsigned short, 0x04000280) & 3;
    long long numerator = mode == 0 ? REGISTER(int, 0x04000290) : REGISTER(long long, 0x04000290);
    long long denominator = mode == 2 ? REGISTER(long long, 0x04000298) : REGISTER(int, 0x04000298);
    long long quotient, remainder;
    if (denominator == 0)
    {
        quotient = numerator < 0 ? 1 : -1;
        if (mode == 0) quotient ^= 0xffffffff00000000LL;
        remainder = numerator;
    }
    else if (denominator == -1)
    {
        quotient = -(unsigned long long)numerator;
        remainder = 0;
    }
    else
    {
        quotient = numerator / denominator;
        remainder = numerator % denominator;
    }
    REGISTER(long long, 0x040002a0) = quotient;
    REGISTER(long long, 0x040002a8) = remainder;
}

/** Fills the square root's result register. */
extern "C" void RunSquareRoot()
{
    unsigned long long left = REGISTER(unsigned short, 0x040002b0) & 1
        ? REGISTER(unsigned long long, 0x040002b8) : REGISTER(unsigned int, 0x040002b8);
    unsigned long long root = 0;
    for (unsigned long long bit = 1ULL << 62; bit != 0; bit >>= 2)
    {
        if (left >= root + bit)
        {
            left -= root + bit;
            root = (root >> 1) + bit;
        }
        else root >>= 1;
    }
    REGISTER(unsigned int, 0x040002b4) = (unsigned int)root;
}

/** Vector3i's assignment, which the original has as a function of its own. */
extern "C" void _ZN8Vector3iaSERKS_(int* dst, const int* src)
{
    for (int i = 0; i < 3; i++) dst[i] = src[i];
}
