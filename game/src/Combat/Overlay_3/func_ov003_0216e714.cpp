#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include <globaldefs.h>
#include "Resource/FontGlyphTable.h"
#include "Graphics/BGLayer.h"
#include "NitroSDK/Cache.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

struct Struct_ov003_0216e714;
extern "C" struct Struct_ov003_0216e714 *GetZone3D_02012fe4(void);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
extern "C" void InitTextWindow_0204c684(void *textWindow);
extern "C" void __clear(void *arg0, int arg1);
extern "C" void func_02042764(void *arg0, void *arg1, int arg2);
extern "C" void func_0204f41c(void *arg0, short arg1, short arg2, void *arg3, int arg4, int arg5, short *arg6, short *arg7, int arg8);
struct Struct_0201099c_3;
extern "C" int func_020420e8(void *arg0, int arg1);
extern "C" void func_0204e038(void *arg0, char *arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_2;
struct BGLayer_02020cb8_3;

extern char gGuestListBGPath_ov003_0218028b[];
extern char gGuestListBGFileName_ov003_0218029b[];
extern char gHighlightedStringFormat_ov003_021802a7[];
extern char gStringFormat_ov003_021802b3[];
extern char gDecimalFormat_ov003_021802b6[];
extern char data_ov003_021802b9[];
extern char data_ov003_021802bc[];
extern char gPageSeparatorText_ov003_0217f5bc[];

struct Struct_01ff8b48_17 {
    unsigned char unknown_0_[0xb38];
    int unknown_b38_;
};

struct Struct_ov003_0216e714 {
    unsigned char unknown_0_[0x1840];
    struct Struct_01ff8b48_17 unknown_1840_;
};

static inline struct Struct_01ff8b48_17 *inline_ov003_0216e714_2(struct Struct_ov003_0216e714 *arg0) { return &arg0->unknown_1840_; }
static inline int inline_ov003_0216e714(struct Struct_01ff8b48_17 *arg0) { return arg0->unknown_b38_; }

struct Struct_ov003_0216e714_3 {
    int unknown_0_;
    int unknown_4_;
    unsigned char unknown_8_[3];
    unsigned char addedYear_b_0_ : 7;
    unsigned char unknown_b_7_ : 1;
    unsigned int vocation_c_0_ : 4;
    unsigned int suiteNumber_c_4_ : 4;
    unsigned int unknown_d_0_ : 7;
    unsigned int addedMonth_d_7_ : 4;
    unsigned int addedDay_e_3_ : 5;
    unsigned int unknown_f_0_ : 8;
};

struct Struct_ov003_0216e714_4 {
    char unknown_0_[8];
    char *pCharacterData_8_;
    char unknown_c_[0xa8 - 0xc];
    short width_a8_;
    short height_aa_;
    char unknown_ac_[0xb4 - 0xac];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    char unknown_b8_[0xe0 - 0xb8];
};

struct Struct_ov003_0216e714_5 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

struct Struct_ov003_0216e714_6 {
    char unknown_0_[0xc];
    unsigned int dataSize_c_;
    char unknown_10_[1];
};

struct Struct_ov003_0216e714_7 {
    unsigned char page_0_;
    unsigned char state_1_;
    signed char step_2_;
    unsigned char cursorPlacement_3_;
    unsigned char pageCount_4_;
    unsigned char rowCount_5_;
    signed char cursorRow_6_;
    signed char touchedRow_7_;
    char unknown_8_[0x1c - 0x8];
    int loadTaskId_1c_;
    unsigned short flags_20_;
    char unknown_22_[0xdc - 0x22];
    char stringList_dc_[0x18];
    Struct_ov003_0216e714_3 *pGuests_f4_[(0x3b0 - 0xf4) / 4];
    int rowVocations_3b0_[8];
};

// USA: DrawGuestListPage_ov003_0216e714
extern "C" ARM void DrawGuestListPage_ov003_0216e714(Struct_ov003_0216e714_7 *guestList) {
    int endGuestIndex;
    Struct_ov003_0216e714 *zone         = GetZone3D_02012fe4();
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    if (guestList->step_2_ == 0) {
        guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFileInGP2(gGuestListBGPath_ov003_0218028b, gGuestListBGFileName_ov003_0218029b, 0);
        if (!(guestList->flags_20_ & 0x20)) {
            ColorEffect_ConfigureAlphaBlend(0x04000050, 0x18, 1, 0, 0x10);
        }
        guestList->step_2_ = 1;
    } else if (guestList->step_2_ == 1) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            Struct_ov003_0216e714_4 textWindow;
            char textBuffer[0x80];
            Struct_ov003_0216e714_6 *innerFiles[7];
            int innerLengths[7];
            char guestName[0x30];
            Struct_ov003_0216e714_5 bgLayer;
            void *innerName;
            void *fileData;
            unsigned int fileSize;
            short textWidth;
            short textHeight;
            int row;
            int firstGuestIndex;
            int guestIndex;
            Struct_ov003_0216e714_3 *guest;
            int rowY;
            int drawnGuestCount;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &fileData, &fileSize);
            int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) fileData));
            for (int i = 0; i < numFiles; i++) {
                innerFiles[i] = (Struct_ov003_0216e714_6 *) GetFileInPACByIndex((void*)((PacEntry_02020aec *) fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
            }
            InitTextWindow_0204c684(&textWindow);
            textWindow.pCharacterData_8_   = (char *) innerFiles[0] + 0x10;
            textWindow.width_a8_  = 0x20;
            textWindow.height_aa_ = 0x18;
            textWindow.characterAdvance_b4_  = 10;
            textWindow.lineHeight_b6_  = 10;
            row           = 0;
            firstGuestIndex         = (guestList->page_0_ - 1) * 8;
            __clear(textBuffer, sizeof(textBuffer));
            drawnGuestCount = 0;
            memset(guestList->rowVocations_3b0_, -1, sizeof(guestList->rowVocations_3b0_));
            endGuestIndex = firstGuestIndex + 8;
            for (guestIndex = firstGuestIndex; guestIndex < endGuestIndex; row++, guestIndex++) {
                if (guestIndex >= inline_ov003_0216e714(inline_ov003_0216e714_2(zone))) break;
                guest          = guestList->pGuests_f4_[guestIndex];
                rowY            = row * 16 + 0x2f;
                textWindow.characterAdvance_b4_ = 10;
                textWindow.lineHeight_b6_ = 10;
                __clear(guestName, sizeof(guestName));
                func_02042764(guest, guestName, 1);
                if (guestIndex == guestList->touchedRow_7_ + (guestList->page_0_ - 1) * 8) {
                    sprintf(textBuffer, gHighlightedStringFormat_ov003_021802a7, guestName);
                } else {
                    sprintf(textBuffer, gStringFormat_ov003_021802b3, guestName);
                }
                func_0204f41c(&textWindow, 0x14, rowY, textBuffer, 10, 15, &textWidth, &textHeight, 0);
                guestList->rowVocations_3b0_[drawnGuestCount] = guest->vocation_c_0_;
                drawnGuestCount++;
                int locationStringId = 4;
                switch (guest->suiteNumber_c_4_) {
                    case 2: locationStringId = 0; break;
                    case 3:
                    case 4: locationStringId = 1; break;
                    case 5:
                    case 6: locationStringId = 2; break;
                    case 9:
                    case 10: locationStringId = 3; break;
                }
                sprintf(textBuffer, (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString(locationStringId)));
                func_0204f41c(&textWindow, 0xb0 - func_020420e8(textBuffer, 0), rowY, textBuffer, 10, 15, &textWidth, &textHeight, 0);
                textWindow.characterAdvance_b4_ = 8;
                textWindow.lineHeight_b6_ = 8;
                sprintf(textBuffer, gDecimalFormat_ov003_021802b6, guest->addedDay_e_3_);
                func_0204f41c(&textWindow, 0xc8 - func_020420e8(textBuffer, 0), rowY, textBuffer, 10, 15, &textWidth, &textHeight, 0);
                sprintf(textBuffer, gStringFormat_ov003_021802b3,
                        (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString((short) (guest->addedMonth_d_7_ + 0xe))));
                func_0204f41c(&textWindow, 0xce, rowY, textBuffer, 10, 15, &textWidth, &textHeight, 0);
                sprintf(textBuffer, gDecimalFormat_ov003_021802b6, guest->addedYear_b_0_ + 2000);
                func_0204f41c(&textWindow, 0xf4 - func_020420e8(textBuffer, 0), rowY, textBuffer, 10, 15, &textWidth, &textHeight, 0);
            }
            if (inline_ov003_0216e714(inline_ov003_0216e714_2(zone)) > 8) {
                char *arrowGlyph = FindGlyphForFontSize_02042a50(8, data_ov003_021802b9);
                if (arrowGlyph != 0) {
                    func_0204e038(&textWindow, arrowGlyph, 0xc, 0xb2, 8, 8, 0xf0, 0xf);
                }
                arrowGlyph = FindGlyphForFontSize_02042a50(8, data_ov003_021802bc);
                if (arrowGlyph != 0) {
                    func_0204e038(&textWindow, arrowGlyph, 0xee, 0xb2, 8, 8, 0xf0, 0xf);
                }
                func_0204f41c(&textWindow, 0x7e, 0xaf, gPageSeparatorText_ov003_0217f5bc, 8, 15, &textWidth, &textHeight, 0);
                sprintf(textBuffer, gDecimalFormat_ov003_021802b6, guestList->page_0_);
                func_0204f41c(&textWindow, 0x7d - func_020420e8(textBuffer, 0), 0xaf, textBuffer, 8, 15, &textWidth, &textHeight, 0);
                sprintf(textBuffer, gDecimalFormat_ov003_021802b6, guestList->pageCount_4_);
                func_0204f41c(&textWindow, 0x82, 0xaf, textBuffer, 8, 15, &textWidth, &textHeight, 0);
            }
            switch (guestList->cursorPlacement_3_) {
                case 1: guestList->cursorRow_6_ = guestList->rowCount_5_ - 1; break;
                case 2: guestList->cursorRow_6_ = 0; break;
            }
            guestList->cursorPlacement_3_ = 0;
            if (guestList->cursorRow_6_ >= guestList->rowCount_5_) {
                guestList->cursorRow_6_ = guestList->rowCount_5_ - 1;
            }
            ((BGLayer*)((struct BGLayer_02020cb8 *) &bgLayer))->Reset();
            bgLayer.isSubScreen_1c_0_ = 0;
            bgLayer.bgIndex_1c_4_ = 3;
            ((BGLayer*)((unsigned char *) &bgLayer))->ConfigureTextMode(0);
            ((BGLayer*)((struct BGLayer_02020cb8_5 *) &bgLayer))->SetOffset(0, 0);
            BG3CNT = (BG3CNT & 0x43) | 0xf00;
            for (int i = 0; i < numFiles; i++) {
                if (i == 2) {
                    Struct_ov003_0216e714_6 *screenFile  = innerFiles[i];
                    unsigned int screenDataSize = screenFile->dataSize_c_;
                    CleanInvalidateCacheRange((const void*)((char *) screenFile + 0x10), screenDataSize);
                    LoadToMainBG3ScreenData((const void*)((int) ((char *) screenFile + 0x10)), 0, screenDataSize);
                } else {
                    ((BGLayer*)(&bgLayer))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)0, innerLengths[i]);
                }
            }
            ((BGLayer*)((struct BGLayer_02020cb8_2 *) &bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)((struct BGLayer_02020cb8_3 *) &bgLayer))->MaybeDestroy();
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_ = -1;
            if (!(guestList->flags_20_ & 0x20)) {
                DISPCNT     = (DISPCNT & ~0x1f00) | 0xf00;
                BG0CNT      = (BG0CNT & ~3) | 3;
                BG1CNT      = BG1CNT & ~3;
                BG2CNT      = (BG2CNT & ~3) | 1;
                BG3CNT      = (BG3CNT & ~3) | 2;
                guestList->state_1_ = 3;
                guestList->step_2_  = 0;
            } else {
                DISPCNT     = (DISPCNT & ~0x1f00) | 0x1f00;
                BG0CNT      = BG0CNT & ~3;
                BG1CNT      = (BG1CNT & ~3) | 1;
                BG2CNT      = (BG2CNT & ~3) | 2;
                BG3CNT      = (BG3CNT & ~3) | 3;
                guestList->state_1_ = 4;
                guestList->step_2_  = 0;
            }
        }
    }
}
