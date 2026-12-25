#include <globaldefs.h>

struct Struct_ov004_0215883c;
extern "C" int GetMenuDownloadBuffer_ov011_02184540(struct Struct_ov004_0215883c* menu);
struct Struct_ov004_0215883c_2;
extern "C" int GetMenuDownloadBufferSize_ov011_02184548(struct Struct_ov004_0215883c_2* menu);

struct Struct_ov023_021f7688;
struct PacEntry_02020aec;
extern "C" void func_ov023_021f7aac(struct Struct_ov023_021f7688* arg0, void* arg1, struct PacEntry_02020aec* arg2, unsigned int arg3);
extern "C" void ProcessBackgroundMenuObjectPAC_ov023_021f7b98(struct Struct_ov023_021f7688* object, void* menu, int isMetadataOnly, struct PacEntry_02020aec* pac, unsigned int pacSize);

struct Struct_ov023_021f7688_3 {
    char unknown_0_[0xc];
    unsigned char flags_c_;
};

// USA: func_ov023_021f7ca0
extern "C" ARM void func_ov023_021f7ca0(struct Struct_ov023_021f7688_3* arg0, void* arg1) {
    struct PacEntry_02020aec* var0 = (struct PacEntry_02020aec*)GetMenuDownloadBuffer_ov011_02184540((struct Struct_ov004_0215883c*)arg1);
    unsigned int var1 = GetMenuDownloadBufferSize_ov011_02184548((struct Struct_ov004_0215883c_2*)arg1);
    if (var0 != 0 && var1 != 0) {
        if (arg0->flags_c_ & 0x2) {
            ProcessBackgroundMenuObjectPAC_ov023_021f7b98((struct Struct_ov023_021f7688*)arg0, arg1, 1, var0, var1);
        } else {
            func_ov023_021f7aac((struct Struct_ov023_021f7688*)arg0, arg1, var0, var1);
        }
    }
}
