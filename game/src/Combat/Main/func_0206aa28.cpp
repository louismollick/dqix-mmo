#include <globaldefs.h>
#include <std_library_functions.h>

#if defined(jpn)
typedef unsigned short Type_0206aa28;
#else
typedef char Type_0206aa28;
#endif

#if defined(jpn)
enum { Enum_0206aa28_20 = 0x14, Enum_0206aa28_80 = 0x1c, Enum_0206aa28_84 = 0x20,
       Enum_0206aa28_36 = 0x24, Enum_0206aa28_52 = 0x34, Enum_0206aa28_108 = 0x38,
       Enum_0206aa28_112 = 0x3c, Enum_0206aa28_116 = 0x40, Enum_0206aa28_120 = 0x44 };
#else
enum { Enum_0206aa28_72 = 0x48, Enum_0206aa28_80 = 0x50, Enum_0206aa28_84 = 0x54,
       Enum_0206aa28_88 = 0x58, Enum_0206aa28_104 = 0x68, Enum_0206aa28_108 = 0x6c,
       Enum_0206aa28_112 = 0x70, Enum_0206aa28_116 = 0x74, Enum_0206aa28_120 = 0x78 };
#endif

struct Struct_02043124;
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void CloseMessageWindow_02043124(Struct_02043124*);

#if defined(jpn)
extern "C" int func_02069430(void*, unsigned short);
extern "C" int func_02069408(void*, unsigned short);
extern "C" unsigned short* func_0206c730(void*, unsigned short, unsigned short*);
extern "C" void func_0206c794(void*);
#else
struct FontGlyph_0204254c {
    int unknown_0_;
    signed char width_4_;
    signed char codeLength_5_0_ : 6;
    signed char unknown_5_6_ : 2;
    char unknown_6_[2];
};
extern "C" int IsControlCode_0206ac6c(void*, void*);
extern "C" int GetControlCodeParamCount_0206abf8(void*, void*);
extern "C" bool func_02067a9c(void*, void*);
extern "C" FontGlyph_0204254c* FindFontGlyph_0204254c(int, int);
extern "C" char* FindControlCode_0206ac94(void*, unsigned short, char*);
extern "C" void func_0206ad74(void*);
#endif

// USA: CopyMessagePage_0206aa28
extern "C" ARM void CopyMessagePage_0206aa28(char* window) {
#if !defined(jpn)
    *(int*)(window + 0x7c) = 0;
#endif
    (*(int*)(window + Enum_0206aa28_108)) = 0;
    (*(int*)(window + Enum_0206aa28_112)) = 0;
    (*(int*)(window + Enum_0206aa28_116)) = 0;
    (*(int*)(window + Enum_0206aa28_120)) = 0;
    Type_0206aa28* source = *(Type_0206aa28**)(window + Enum_0206aa28_84);
    Type_0206aa28* destination = *(Type_0206aa28**)(window + Enum_0206aa28_80);
    bool hasText = false;
#if defined(jpn)
    while (source != 0) {
        *destination = *source;
        ++destination;
        (*(int*)(window + Enum_0206aa28_112))++;
        if (*(unsigned int*)(window + Enum_0206aa28_52) < (unsigned int)(source - *(Type_0206aa28**)(window + Enum_0206aa28_20))) {
            *(int*)(window + 0x868) = 0;
            break;
        }
        if (func_02069430(window, *source)) {
            if (*source == 0xff1a || *source == 0xff1b) hasText = 1;
            if (func_02069408(window, *source)) {
                if (!hasText) {
                    (*(int*)(window + Enum_0206aa28_112))--;
                    *(Type_0206aa28**)(window + Enum_0206aa28_84) = ++source;
                    --destination;
                    continue;
                }
                *(Type_0206aa28**)(window + Enum_0206aa28_36) = source;
                break;
            }
            unsigned short controlCode = *source;
            if ((controlCode & 0xffe0) == 0xffe0) {
                controlCode = (unsigned short)(controlCode ^ 0xffe0) + 0xffd0;
                source = func_0206c730(window, controlCode, *(Type_0206aa28**)(window + Enum_0206aa28_20));
                if (!source) {
                    unsigned char isDrawnOnBG = *(unsigned char*)(window + 0x17fd);
                    ResetMessageWindow_02043204(window);
                    CloseMessageWindow_02043124((Struct_02043124*)(window));
                    window[0x17fd] = isDrawnOnBG;
                    break;
                }
            }
        } else {
            hasText = 1;
        }
        ++source;
    }
    func_0206c794(window);
#else
    for (;;) {
        if (!*source) break;
        int controlCodeSize = 0;
        if (IsControlCode_0206ac6c(window, source)) {
            int codeUnitCount = GetControlCodeParamCount_0206abf8(window, source) + 1;
            controlCodeSize = codeUnitCount * 2;
            memcpy(destination, source, controlCodeSize);
            destination += codeUnitCount * 2;
            (*(int*)(window + Enum_0206aa28_112)) += codeUnitCount * 2;
        }
        if (*(unsigned int*)(window + Enum_0206aa28_104) < (unsigned int)(source - *(Type_0206aa28**)(window + Enum_0206aa28_72))) {
            *(int*)(window + 0x998) = 0;
            break;
        }
        if (IsControlCode_0206ac6c(window, source)) {
            if (func_02067a9c(window, source)) {
                if (hasText) {
                    *(Type_0206aa28**)(window + Enum_0206aa28_88) = source;
                    break;
                }
                unsigned char isDrawnOnBG = *(unsigned char*)(window + 0x19cc);
                ResetMessageWindow_02043204(window);
                CloseMessageWindow_02043124((Struct_02043124*)(window));
                window[0x19cc] = isDrawnOnBG;
                break;
            }
            unsigned short controlCode;
            memcpy(&controlCode, source, 2);
            source += controlCodeSize;
            if ((controlCode & 0xffe0) == 0xffe0) {
                controlCode = (unsigned short)(controlCode ^ 0xffe0) + 0xffd0;
                source = FindControlCode_0206ac94(window, controlCode, *(Type_0206aa28**)(window + Enum_0206aa28_72));
                if (!source) {
                    unsigned char isDrawnOnBG = *(unsigned char*)(window + 0x19cc);
                    ResetMessageWindow_02043204(window);
                    CloseMessageWindow_02043124((Struct_02043124*)(window));
                    window[0x19cc] = isDrawnOnBG;
                    break;
                }
            }
        } else {
            hasText = 1;
            int codeLength = 1;
            FontGlyph_0204254c* glyph = FindFontGlyph_0204254c((int)(source), (unsigned char)(window[0x19dc]));
            if (glyph) codeLength = glyph->codeLength_5_0_;
            memcpy(destination, source, codeLength);
            destination += codeLength;
            (*(int*)(window + Enum_0206aa28_112))++;
            source += codeLength;
        }
    }
    func_0206ad74(window);
#endif
}
