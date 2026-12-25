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
#if !defined(jpn)
extern "C" struct Struct_ov003_0216e714 *GetZone3D_02012fe4(void);
#endif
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

#if defined(jpn)
struct Struct_ov003_0216e714 {
    unsigned char unknown_0_[0x1000];
    struct Struct_01ff8b48_17 unknown_1840_;
};

struct Struct_ov003_0216e714_2 {
    unsigned char unknown_0_[0x860];
    struct Struct_ov003_0216e714 questersRest_860_;
};
extern "C" struct Struct_ov003_0216e714_2 *GetZone3D_02012fe4(void);
#else
struct Struct_ov003_0216e714 {
    unsigned char unknown_0_[0x1840];
    struct Struct_01ff8b48_17 unknown_1840_;
};
#endif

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

#if defined(jpn)
extern char gGuestListBGPath_ov003_jpn_0217e264[];
extern char gHighlightedStringFormat_ov003_jpn_0217ea1f[];
extern char gStringFormat_ov003_jpn_0217ea2b[];
extern char data_ov003_0217ea2e[];
extern char data_ov003_0217ea33[];
extern char data_ov003_0217ea38[];
extern char data_ov003_0217ea3d[];
extern char data_ov003_0217ea42[];
extern char data_ov003_0217ea47[];
extern char data_ov003_0217ea4c[];
extern char data_ov003_0217ea51[];
extern char data_ov003_0217ea56[];
extern char data_ov003_0217ea5b[];
extern char data_ov003_0217ea60[];
extern char data_ov003_0217ea65[];
extern char data_ov003_0217ea6a[];
extern char data_ov003_0217ea6f[];
extern char data_ov003_0217ea74[];
extern char data_ov003_0217ea83[];
extern char data_ov003_0217ea86[];
extern char data_ov003_0217ea89[];
extern "C" void func_02050678(void *arg0, short arg1, short arg2, char *arg3, int arg4, int arg5, short *arg6, short *arg7);

struct Struct_ov003_0216e714_8 {
    char path_0_[0x40];
};

extern "C" ARM void DrawGuestListPage_ov003_0216e714(Struct_ov003_0216e714_7 *guestList) {
    int row;
    int firstGuestIndex;
    int guestIndex;
    Struct_ov003_0216e714_3 *guest;
    int endGuestIndex;
    Struct_ov003_0216e714 *questersRest         = &GetZone3D_02012fe4()->questersRest_860_;
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    if (guestList->step_2_ == 0) {
        Struct_ov003_0216e714_8 bgPath = *(Struct_ov003_0216e714_8 *) gGuestListBGPath_ov003_jpn_0217e264;
        guestList->loadTaskId_1c_        = backgroundLoader->QueueLoadFile(bgPath.path_0_, 0);
        if (!(guestList->flags_20_ & 0x20)) {
            ColorEffect_ConfigureAlphaBlend(0x04000050, 0x18, 1, 0, 0x10);
        }
        guestList->step_2_ = 1;
    } else if (guestList->step_2_ == 1) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            Struct_ov003_0216e714_4 textWindow;
            char textBuffer[0x80];
            Struct_ov003_0216e714_6 *innerFiles[3];
            int innerLengths[3];
            Struct_ov003_0216e714_5 bgLayer;
            void *innerName;
            void *fileData;
            unsigned int fileSize;
            short textWidth;
            short textHeight;
            int var18;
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
            endGuestIndex = firstGuestIndex + 8;
            for (guestIndex = firstGuestIndex; guestIndex < endGuestIndex; row++, guestIndex++) {
                if (guestIndex >= inline_ov003_0216e714(inline_ov003_0216e714_2(questersRest))) break;
                guest          = guestList->pGuests_f4_[guestIndex];
                textWindow.characterAdvance_b4_ = 10;
                textWindow.lineHeight_b6_ = 10;
                if (guestIndex == guestList->touchedRow_7_ + (guestList->page_0_ - 1) * 8) {
                    sprintf(textBuffer, gHighlightedStringFormat_ov003_jpn_0217ea1f, guest);
                } else {
                    sprintf(textBuffer, gStringFormat_ov003_jpn_0217ea2b, guest);
                }
                func_02050678(&textWindow, 0x14, row * 16 + 0x2f, textBuffer, 10, 15, &textWidth, &textHeight);
                switch (guest->vocation_c_0_) {
                    case 0: sprintf(textBuffer, data_ov003_0217ea2e); break;
                    case 1: sprintf(textBuffer, data_ov003_0217ea33); break;
                    case 2: sprintf(textBuffer, data_ov003_0217ea38); break;
                    case 3: sprintf(textBuffer, data_ov003_0217ea3d); break;
                    case 4: sprintf(textBuffer, data_ov003_0217ea42); break;
                    case 5: sprintf(textBuffer, data_ov003_0217ea47); break;
                    case 6: sprintf(textBuffer, data_ov003_0217ea4c); break;
                    case 7: sprintf(textBuffer, data_ov003_0217ea51); break;
                    case 8: sprintf(textBuffer, data_ov003_0217ea56); break;
                    case 9: sprintf(textBuffer, data_ov003_0217ea5b); break;
                    case 10: sprintf(textBuffer, data_ov003_0217ea60); break;
                    case 11: sprintf(textBuffer, data_ov003_0217ea65); break;
                    case 12: sprintf(textBuffer, data_ov003_0217ea6a); break;
                    default: sprintf(textBuffer, data_ov003_0217ea6f); break;
                }
                func_02050678(&textWindow, 0x51, row * 16 + 0x2f, textBuffer, 10, 15, &textWidth, &textHeight);
                switch (guest->suiteNumber_c_4_) {
                    case 2: sprintf(textBuffer, (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString(0))); break;
                    case 3:
                    case 4: sprintf(textBuffer, (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString(1))); break;
                    case 5:
                    case 6: sprintf(textBuffer, (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString(2))); break;
                    case 9:
                    case 10: sprintf(textBuffer, (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString(3))); break;
                    default: sprintf(textBuffer, (char *) ((int)((StringList*)((Struct_0201099c_3 *) guestList->stringList_dc_))->GetString(4))); break;
                }
                func_02050678(&textWindow, 0x80, row * 16 + 0x2f, textBuffer, 10, 15, &textWidth, &textHeight);
                textWindow.characterAdvance_b4_ = 8;
                textWindow.lineHeight_b6_ = 8;
                sprintf(textBuffer, data_ov003_0217ea74, guest->addedYear_b_0_ + 2000, guest->addedMonth_d_7_, guest->addedDay_e_3_);
                func_02050678(&textWindow, 0xa0, row * 16 + 0x30, textBuffer, 8, 15, &textWidth, &textHeight);
            }
            if (inline_ov003_0216e714(inline_ov003_0216e714_2(questersRest)) > 8) {
                textWindow.characterAdvance_b4_ = 8;
                textWindow.lineHeight_b6_ = 8;
                func_02050678(&textWindow, 0xc, 0xb2, data_ov003_0217ea83, 8, 15, &textWidth, &textHeight);
                func_02050678(&textWindow, 0xee, 0xb2, data_ov003_0217ea86, 8, 15, &textWidth, &textHeight);
                textWindow.characterAdvance_b4_ = 10;
                textWindow.lineHeight_b6_ = 10;
                sprintf(textBuffer, data_ov003_0217ea89, guestList->page_0_, guestList->pageCount_4_);
                func_02050678(&textWindow, 0x71, 0xaf, textBuffer, 8, 15, &textWidth, &textHeight);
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
#else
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
#endif
