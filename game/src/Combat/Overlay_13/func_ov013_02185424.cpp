#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
extern "C" int AppendHorizontalLineTag_02041cc0(char*, int);
extern "C" int AppendVerticalLineSegmentTag_02041d48(char*, int, int, int, int);
#endif

struct Struct_ov013_021846a0_2 {
#if defined(jpn)
    char unknown_0_[0x5ac];
#else
    char unknown1_0_[0x620];
#endif
    char stringList_620_[0x18];
    unsigned char unknown_638_[4];
    unsigned char state_63c_;
    unsigned char unknown_63d_;
    unsigned char unknown_63e_;
    bool unknown_63f_;
    bool unknown_640_;
    unsigned int unknown_644_;
    int cursorChange_648_;
#if !defined(jpn)
    int unknown_64c_;
#endif
    int unknown_650_;
    void* unknown_654_;
    char* unknown_658_;
    int unknown_65c_;
    int yesNoCursorIndex_660_;
    unsigned char unknown_664_[4];
    int unknown_668_;
    int unknown_66c_;
    int unknown_670_;
    int unknown_674_[5];
    int unknown_688_[5];
    unsigned char unknown_69c_[5];
    char unknown_6a1_[8];
    unsigned char skills_6a9_[5];
};

struct Struct_0201099c_3;
extern "C" void* __clear(void* arg0, int arg1);
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int func_02041fac(char* arg0, int arg1, int arg2);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" int func_02041a5c(char* arg0, int arg1);
extern "C" int AppendHorizontalLineTag_02041cc0(char* buffer, int y);
extern "C" int AppendVerticalLineSegmentTag_02041d48(char* buffer, int colorIndex, int x, int top, int bottom);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

// USA: BuildSkillPointAllocationWindowText_ov013_02185424
extern "C" ARM void BuildSkillPointAllocationWindowText_ov013_02185424(Struct_ov013_021846a0_2* allocationWindows, char* buffer) {
    char lineText[0x100];
    __clear(lineText, 0x100);

#if defined(jpn)
    int var1 = 0x10;
    int var2 = 0x78 - (int)(((float)var1 / 4.0f) * 12.0f);
    int var3 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2718));
    sprintf(lineText, (const char*)var3, var2);
    AppendText_02042058(buffer, lineText);
#else
    char* title = (char*)((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2718));
    int titleWidth = func_020420e8(title, 0);
    AppendXPositionTag_02041a28(lineText, (0xf0 - titleWidth) >> 1);
    AppendText_02042058(lineText, title);
    func_02041fac(buffer, (int)lineText, 0x10);

#endif

    if (allocationWindows->cursorChange_648_ == 2) {
        AppendFrameTag_02041c08(buffer, allocationWindows->unknown_65c_, 8, 3, 6, 2);
    }
    AppendCursorTag_02041ea4(buffer, allocationWindows->unknown_65c_);

    for (unsigned char i = 0; i < 5; i++) {
        if (allocationWindows->unknown_69c_[i] == 0) {
            AppendTextColorTag_02041e70(buffer, 0xf);
        } else {
            AppendTextColorTag_02041e70(buffer, 3);
        }
        int skillNameId = (short)(allocationWindows->skills_6a9_[i] + 0x64);
        int skillName = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(skillNameId));
        int nameFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2711));
        sprintf(lineText, (const char*)nameFormat, i, skillName);
        AppendText_02042058(buffer, lineText);
        if (i != 4) {
            int newline = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0));
            sprintf(lineText, (const char*)newline);
        }
        AppendText_02042058(buffer, lineText);
    }

#if defined(jpn)
    func_020420e8(buffer, 0x15);
#else
    func_02041a5c(buffer, 0x15);
#endif

#if defined(jpn)
    for (int var11 = 0; var11 < 5; var11++) {
        int var12;
        if (allocationWindows->unknown_69c_[var11] == 1) {
            var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2712));
            sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, allocationWindows->unknown_688_[var11], allocationWindows->unknown_674_[var11]);
        } else if (var11 == allocationWindows->unknown_65c_) {
            if (allocationWindows->unknown_688_[var11] == 0x64) {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2713));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, var11 + 5, allocationWindows->unknown_688_[var11], var11 + 0xa, allocationWindows->unknown_674_[var11], allocationWindows->unknown_674_[var11] + allocationWindows->unknown_688_[var11]);
            }
            else if (allocationWindows->unknown_688_[var11] >= 0xa) {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2713));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, var11 + 5, allocationWindows->unknown_688_[var11], var11 + 0xa, allocationWindows->unknown_674_[var11], allocationWindows->unknown_674_[var11] + allocationWindows->unknown_688_[var11]);
            }
            else if (allocationWindows->unknown_688_[var11] != 0) {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2713));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, var11 + 5, allocationWindows->unknown_688_[var11], var11 + 0xa, allocationWindows->unknown_674_[var11], allocationWindows->unknown_674_[var11] + allocationWindows->unknown_688_[var11]);
            }
            else {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2714));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, var11 + 5, allocationWindows->unknown_688_[var11], var11 + 0xa, allocationWindows->unknown_674_[var11]);
            }
        } else {
            if (allocationWindows->unknown_688_[var11] == 0x64) {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2715));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, allocationWindows->unknown_688_[var11], allocationWindows->unknown_674_[var11], allocationWindows->unknown_674_[var11] + allocationWindows->unknown_688_[var11]);
            }
            else if (allocationWindows->unknown_688_[var11] >= 0xa) {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2715));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, allocationWindows->unknown_688_[var11], allocationWindows->unknown_674_[var11], allocationWindows->unknown_674_[var11] + allocationWindows->unknown_688_[var11]);
            }
            else if (allocationWindows->unknown_688_[var11] != 0) {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2715));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, allocationWindows->unknown_688_[var11], allocationWindows->unknown_674_[var11], allocationWindows->unknown_674_[var11] + allocationWindows->unknown_688_[var11]);
            }
            else {
                var12 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2716));
                sprintf(lineText, (const char*)var12, var11 * 0xd + 0x16, allocationWindows->unknown_688_[var11], allocationWindows->unknown_674_[var11]);
            }
        }
        AppendText_02042058(buffer, lineText);
        if (var11 != 4) {
            int var13 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0));
            AppendText_02042058(buffer, (const char*)var13);
        }
    }

#else
    int rowY, row;
    for (row = 0; row < 5; row++) {
        rowY = row * 0xd;
        int skillPoints = allocationWindows->unknown_674_[row];
        int addedPoints = allocationWindows->unknown_688_[row];
        int pointsFormat;
        if (allocationWindows->unknown_69c_[row] == 1) {
            pointsFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2712));
            sprintf(lineText, (const char*)pointsFormat, rowY + 0x16, addedPoints, skillPoints);
        } else if (row == allocationWindows->unknown_65c_) {
            if (addedPoints == 0) {
                pointsFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2714));
                sprintf(lineText, (const char*)pointsFormat, rowY + 0x16, 0xa, addedPoints, 0xb, skillPoints);
            } else {
                pointsFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2713));
                sprintf(lineText, (const char*)pointsFormat, rowY + 0x16, 0xa, addedPoints, 0xb, skillPoints, skillPoints + addedPoints);
            }
        } else {
            if (addedPoints == 0) {
                pointsFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2716));
                sprintf(lineText, (const char*)pointsFormat, rowY + 0x16, addedPoints, skillPoints);
            } else {
                pointsFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2715));
                sprintf(lineText, (const char*)pointsFormat, rowY + 0x16, addedPoints, skillPoints, skillPoints + addedPoints);
            }
        }
        AppendText_02042058(buffer, lineText);
        if (row != 4) {
            int newline = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0));
            AppendText_02042058(buffer, (const char*)newline);
        }
    }

#endif
#if defined(jpn)
    AppendHorizontalLineTag_02041cc0(buffer, 0x57);
    AppendVerticalLineSegmentTag_02041d48(buffer, 0x7fff, 0x4a, 0x10, 0x57);
#else
    AppendHorizontalLineTag_02041cc0(buffer, 0x57);
    AppendVerticalLineSegmentTag_02041d48(buffer, 0x7fff, 0x5a, 0x10, 0x57);
#endif

    int footerFormat = ((int)((StringList*)((struct Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0x2717));
    sprintf(lineText, (const char*)footerFormat, allocationWindows->unknown_66c_);
    AppendText_02042058(buffer, lineText);
}
