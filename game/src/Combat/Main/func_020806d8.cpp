#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct StringList_02072a68_2;
struct Struct_020806d8_2 {
    unsigned int unknown_0_;
    short unknown_4_;
    short unknown_6_;
    char unknown_8_[6];
    short unknown_e_;
    char unknown_10_[2];
    unsigned char unknown_12_;
    unsigned char unknown_13_0_ : 4;
    unsigned char unknown_13_4_ : 4;
};
struct Struct_020806d8 {
    char unknown_0_[0xe];
    short unknown_e_;
};
struct MenuLayoutTextEntryList_0207f524 {
    Struct_020806d8_2* pEntries_0_;
    short count_4_;
};
struct MenuLayoutWindowEntryList_0207f0ac {
    Struct_020806d8* pEntries_0_;
    short count_4_;
};
struct Struct_020806d8_3 {
    StringList_02072a68_2* unknown_0_;
    MenuLayoutTextEntryList_0207f524 unknown_4_;
    MenuLayoutWindowEntryList_0207f0ac windowEntries_c_;
};

extern "C" void* FindMenuLayoutTextEntry_0207f6ac(MenuLayoutTextEntryList_0207f524*, int);
extern "C" Struct_020806d8* FindMenuLayoutWindowEntry_0207f0ac(MenuLayoutWindowEntryList_0207f0ac*, int);
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2*, int);
#if defined(jpn)
extern "C" int func_020d2ff0(const char*);
#else
extern "C" int GetFontForFontSize_02042190(int);
extern "C" int func_020420e8(char* arg0, int arg1);
#endif

// USA: func_020806d8
extern "C" ARM void func_020806d8(Struct_020806d8_3* arg0, int arg1, int arg2, int arg3, short arg4) {
    Struct_020806d8_2* var0 = (Struct_020806d8_2*)FindMenuLayoutTextEntry_0207f6ac(&arg0->unknown_4_, arg2);
    if (var0 == NULL) return;
    if (!arg3) {
        var0->unknown_6_ = arg4;
        return;
    }
    if (var0->unknown_12_ != 0) return;
    char* var1 = (char*)FindStringInList_02072a68(arg0->unknown_0_, var0->unknown_e_);
    if (var1 == NULL) return;
#if defined(jpn)
    int var2 = func_020d2ff0(var1) >> 1;
    int var4 = var2 * var0->unknown_13_0_;
#else
    int var3 = GetFontForFontSize_02042190(var0->unknown_13_0_);
    int var4 = func_020420e8(var1, var3);
#endif
    Struct_020806d8* var5 = FindMenuLayoutWindowEntry_0207f0ac(&arg0->windowEntries_c_, arg1);
    if (var5 == NULL) return;
    short var6 = var5->unknown_e_ << 3;
    var0->unknown_6_ = var6 - var4 - arg4;
}
