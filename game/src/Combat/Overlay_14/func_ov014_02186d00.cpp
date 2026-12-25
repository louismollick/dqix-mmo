#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)

struct Struct_ov003_0215d4fc {
    char unknown_0_[0x16];
    unsigned char flags_16_;
};
struct Struct_ov014_02185c90_2 {
    unsigned int defeatCount_0_0_ : 10;
    unsigned int isFullyRecorded_1_2_ : 1;
    unsigned int firstDropCount_1_3_ : 7;
    unsigned int secondDropCount_2_2_ : 7;
};
struct Struct_ov014_02185c90_4 {
    char unknown_0_[8];
    int pName_8_;
    short monsterId_c_;
    char unknown_e_[4];
    signed char family_12_;
    char unknown_13_[7];
    short monsterListId_1a_;
};
struct Struct_ov014_02185c90_5 {
    unsigned short unknown_0_;
    unsigned short unknown_2_0_ : 12;
    unsigned short hauntCount_3_4_ : 4;
};
struct Struct_ov000_021700dc {
    unsigned short unknown_0_;
    unsigned short unknown_2_0_ : 1;
};
struct Struct_ov014_02185c90_6 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};
struct Struct_ov014_02185c90_7 {
    int unknown_0_;
    void* pTextWindow_4_;
    char unknown_8_[10];
    short unknown_12_;
};
struct Struct_ov014_02185c90_8 {
    int experience_0_;
    short monsterId_4_;
    unsigned short gold_6_;
};
struct Struct_ov000_0217c638_2 {
    void** unknown_0_;
    char unknown_4_[0x18];
    char monsterHaunts_1c_[0x2c];
    struct Struct_ov014_02185c90_4* pMonsterListItem_48_;
    char unknown_4c_[4];
    struct Struct_ov014_02185c90_2* pMonsterListEntry_50_;
    char unknown_54_[4];
    struct Struct_ov014_02185c90_7* pLayout_58_;
    void* pStringList_5c_;
    const char* pFirstDropItemName_60_;
    const char* pSecondDropItemName_64_;
    void* pText_68_;
    char unknown_6c_[4];
    int emblemBGLoadTaskId_70_;
    char unknown_74_[10];
    unsigned char emblemBGLoadStep_7e_;
    unsigned char step_7f_;
    unsigned char textPage_80_;
    unsigned char flags_81_;
    char unknown_82_[10];
    short pageBGLoadTaskId_8c_;
    char unknown_8e_[5];
    unsigned char isButtonIconPending_93_;
    unsigned char isButtonIconShown_94_;
    char unknown_95_[7];
    struct Struct_ov014_02185c90_8 monsterRewards_9c_;
};
struct Struct_ov014_02185c90 {
    char unknown_0_[8];
    void* pCharacterData_8_;
    char unknown_c_[0x9c];
    short width_a8_;
    short height_aa_;
    char unknown_ac_[8];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    char unknown_b8_[0x28];
};

struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
extern "C" void InitTextWindow_0204c684(void*);
struct Struct_02097054_5;
extern "C" int FindMonsterInfo_02097224(Struct_02097054_5*, int);
extern "C" void SetLayoutGroupNumber_ov023_021e24b0(void*, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void SetLayoutGroupText_ov023_021e23d0(void*, int, int, unsigned char, unsigned char);
struct Struct_0201099c_3;
extern "C" struct Struct_ov003_0215d4fc* func_ov014_021842a0(void*, short);
struct Struct_ov014_02185c90_3;
extern "C" void* func_ov014_021893c4(Struct_ov014_02185c90_3*, int);
extern "C" struct Struct_ov000_021700dc* func_ov014_0218940c(void*, int, void*);
extern "C" int* func_ov014_02189430(void*, int, void*);
extern "C" void DrawLayoutElements_ov023_021e257c(void*);
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_6;

#define FLAGOP(e, id, stmt) do { struct Struct_ov003_0215d4fc* p = func_ov014_021842a0(e, id); if (p) { stmt; } } while (0)
#define SetBit0(e, id) FLAGOP(e, id, p->flags_16_ |= 1)
#define ClrBit0(e, id) FLAGOP(e, id, p->flags_16_ &= ~1)

// JPN: DrawDefeatedMonsterPage_ov014_02185c90
extern "C" ARM void DrawDefeatedMonsterPage_ov014_02185c90(struct Struct_ov000_0217c638_2* arg0) {
    BackgroundLoader* var0 = BackgroundLoader::GetInstance();
    if ((arg0->flags_81_ & 1) && arg0->step_7f_ == 5 && var0->GetTaskStatus(arg0->pageBGLoadTaskId_8c_)) {
        void* var1;
        void* var2;
        unsigned int var3;
        int var4;
        struct Struct_ov014_02185c90 var5;
        struct Struct_ov014_02185c90_6 var11;
        int var12;
        var0->GetLoadedFileByID(arg0->pageBGLoadTaskId_8c_, &var2, &var3);
        var12 = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)var2));
        if (var12 != 0) {
            char* var13 = (char*)GetFileInPACByIndex((void*)((PacEntry_02020aec*)var2), 0, (const char**)(&var1), (unsigned int*)(&var4));
            if (var13 != 0) {
                InitTextWindow_0204c684(&var5);
                var5.width_a8_ = 0x20;
                var5.height_aa_ = 0x18;
                var5.characterAdvance_b4_ = 0xa;
                var5.lineHeight_b6_ = 0xb;
                var5.pCharacterData_8_ = var13 + 0x10;
                FindMonsterInfo_02097224((Struct_02097054_5*)((char*)arg0 + 0xc), arg0->pMonsterListItem_48_->monsterId_c_);
                void* var18;
                void* var19;
                struct Struct_ov014_02185c90_2* var20;
                struct Struct_ov014_02185c90_4* var21;
                unsigned char var22;
                short var23;
                short var24;
                short var25;
                int var26;
                const char* var14 = arg0->pFirstDropItemName_60_;
                const char* var15 = arg0->pSecondDropItemName_64_;
                char* var16 = (char*)arg0->pText_68_;
                var22 = arg0->textPage_80_;
                var18 = arg0->pLayout_58_;
                var20 = arg0->pMonsterListEntry_50_;
                var19 = arg0->pStringList_5c_;
                var21 = arg0->pMonsterListItem_48_;
                if (var18 && var21 && var19 && var20 && var20->defeatCount_0_0_) {
                    SetLayoutGroupNumber_ov023_021e24b0(var18, 2, var21->monsterListId_1a_, 8, 0xf, 1, 3, 0, 1);
                    SetLayoutGroupText_ov023_021e23d0(var18, 3, var21->pName_8_, 0xa, 0xf);
                    SetLayoutGroupText_ov023_021e23d0(var18, 4, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString((unsigned short)var21->family_12_))), 0xa, 0xf);
                    if (&arg0->monsterRewards_9c_ && arg0->monsterRewards_9c_.monsterId_4_ > 0) {
                        SetLayoutGroupNumber_ov023_021e24b0(var18, 5, arg0->monsterRewards_9c_.experience_0_, 8, 0xf, 1, 6, 0, 0);
                        SetLayoutGroupNumber_ov023_021e24b0(var18, 6, arg0->monsterRewards_9c_.gold_6_, 8, 0xf, 1, 6, 0, 0);
                    }
                    SetLayoutGroupNumber_ov023_021e24b0(var18, 7, var20->defeatCount_0_0_, 8, 0xf, 1, 6, 0, 0);
                    ClrBit0(var18, 8);
                    ClrBit0(var18, 0xa);
                    ClrBit0(var18, 0xc);
                    ClrBit0(var18, 9);
                    ClrBit0(var18, 0xb);
                    ClrBit0(var18, 0xd);
                    ClrBit0(var18, 0x16);
                    ClrBit0(var18, 0x14);
                    ClrBit0(var18, 0x1a);
                    ClrBit0(var18, 0x1b);
                    ClrBit0(var18, 0x17);
                    ClrBit0(var18, 0x18);
                    ClrBit0(var18, 0x19);
                    SetBit0(var18, 0x15);
                    var26 = 0;
                    var25 = 8;
                    var24 = 0xa;
                    var23 = 0xc;
                    if (var20->isFullyRecorded_1_2_ || var20->defeatCount_0_0_) {
                        var26 = 1;
                        if (var14[0] != 0) {
                            SetBit0(var18, 8);
                            SetBit0(var18, 0xa);
                            SetBit0(var18, 0xc);
                            SetLayoutGroupText_ov023_021e23d0(var18, 8, (int)var14, 0xa, 0xf);
                            SetLayoutGroupNumber_ov023_021e24b0(var18, 0xa, var20->firstDropCount_1_3_, 8, 0xf, 1, 3, 0, 0);
                            SetLayoutGroupText_ov023_021e23d0(var18, 0xc, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString(0xf))), 0xa, 0xf);
                            var25 = 9;
                            var24 = 0xb;
                            var23 = 0xd;
                        }
                    }
                    if (var20->secondDropCount_2_2_ || var20->isFullyRecorded_1_2_) {
                        if (var15[0] != 0) {
                            var26 = 1;
                            SetBit0(var18, var25);
                            SetBit0(var18, var24);
                            SetBit0(var18, var23);
                            SetLayoutGroupText_ov023_021e23d0(var18, var25, (int)var15, 0xa, 0xf);
                            SetLayoutGroupNumber_ov023_021e24b0(var18, var24, var20->secondDropCount_2_2_, 8, 0xf, 1, 3, 0, 0);
                            SetLayoutGroupText_ov023_021e23d0(var18, var23, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString(0xf))), 0xa, 0xf);
                        }
                    }
                    if (var26 == 0) {
                        SetBit0(var18, 0x16);
                        SetLayoutGroupText_ov023_021e23d0(var18, 0x16, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString(0xe))), 0xa, 0xf);
                    }
                    SetLayoutGroupText_ov023_021e23d0(var18, 0x13, (int)var16, 0xa, 0xf);
                    if (var20->isFullyRecorded_1_2_) {
                        ClrBit0(var18, 0x14);
                        SetBit0(var18, 0x17);
                        SetLayoutGroupText_ov023_021e23d0(var18, 0x17, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString(0x1c))), 8, 0xf);
                        SetBit0(var18, 0x18);
                        SetLayoutGroupNumber_ov023_021e24b0(var18, 0x18, var22 + 1, 8, 0xf, 1, 1, 0, 0);
                        SetBit0(var18, 0x19);
                        SetLayoutGroupNumber_ov023_021e24b0(var18, 0x19, 2, 8, 0xf, 1, 1, 0, 0);
                    }
                    ClrBit0(var18, 0xe);
                    ClrBit0(var18, 0xf);
                    ClrBit0(var18, 0x10);
                    int var27;
                    short var28;
                    struct Struct_ov014_02185c90_5* var29 = (struct Struct_ov014_02185c90_5*)func_ov014_021893c4((Struct_ov014_02185c90_3*)arg0->monsterHaunts_1c_, -1);
                    if (var29) {
                        var28 = 0xe;
                        for (var27 = 0; var27 < 2; var27++) {
                            if (var27 < var29->hauntCount_3_4_) {
                                SetBit0(var18, var28);
                                struct Struct_ov000_021700dc* var30 = func_ov014_0218940c(arg0->monsterHaunts_1c_, var27, var29);
                                int* var31 = func_ov014_02189430(arg0->monsterHaunts_1c_, var27, var29);
                                if (var30->unknown_2_0_) {
                                    SetLayoutGroupText_ov023_021e23d0(var18, var28, (int)((void*)*var31), 0xa, 0xf);
                                } else {
                                    SetLayoutGroupText_ov023_021e23d0(var18, var28, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString(0x15))), 0xa, 0xf);
                                }
                                var28++;
                            }
                        }
                        if (var29->hauntCount_3_4_ >= 3) {
                            if (func_ov014_0218940c(arg0->monsterHaunts_1c_, 2, var29)->unknown_2_0_) {
                                SetBit0(var18, 0x10);
                                SetLayoutGroupText_ov023_021e23d0(var18, 0x10, (int)(((void*)((StringList*)((Struct_0201099c_3*)var19))->GetString(0x10))), 0xa, 0xf);
                            }
                        }
                    }
                }
                struct Struct_ov014_02185c90_7* var32 = arg0->pLayout_58_;
                var32->pTextWindow_4_ = &var5;
                var32->unknown_12_ = 1;
                DrawLayoutElements_ov023_021e257c(arg0->pLayout_58_);
                ((BGLayer*)((BGLayer_02020cb8*)&var11))->Reset();
                ((BGLayer*)((unsigned char*)&var11))->ConfigureTextMode(0);
                var11.isSubScreen_1c_0_ = 0;
                var11.bgIndex_1c_4_ = 1;
                ((BGLayer*)(&var11))->SetPriority(1);
                ((BGLayer*)((BGLayer_02020cb8_5*)&var11))->SetOffset(0, 0);
                for (int var33 = 0; var33 < var12; var33++) {
                    void* var34 = GetFileInPACByIndex((void*)((PacEntry_02020aec*)var2), var33, (const char**)(&var1), (unsigned int*)(&var4));
                    if (var34) {
                        memcpy(arg0->unknown_0_[var33], var34, var4);
                        ((BGLayer*)(&var11))->StageGraphicsFileBuffer2((const void*)(arg0->unknown_0_[var33]));
                    }
                }
                arg0->flags_81_ &= ~0x20;
            }
        }
        var0->RemoveTask(arg0->pageBGLoadTaskId_8c_);
        arg0->pageBGLoadTaskId_8c_ = -1;
        arg0->step_7f_++;
    }
    if ((arg0->flags_81_ & 0x10) && arg0->emblemBGLoadStep_7e_ == 1 && var0->GetTaskStatus(arg0->emblemBGLoadTaskId_70_)) {
        void* var35;
        void* var36;
        unsigned int var37;
        int var38;
        struct Struct_ov014_02185c90_6 var39;
        var0->GetLoadedFileByID(arg0->emblemBGLoadTaskId_70_, &var36, &var37);
        int var40 = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)var36));
        ((BGLayer*)((BGLayer_02020cb8*)&var39))->Reset();
        ((BGLayer*)((unsigned char*)&var39))->ConfigureTextMode(0);
        var39.isSubScreen_1c_0_ = 0;
        var39.bgIndex_1c_4_ = 1;
        ((BGLayer*)(&var39))->SetPriority(1);
        ((BGLayer*)((BGLayer_02020cb8_5*)&var39))->SetOffset(0, 0);
        for (int var41 = 0; var41 < var40; var41++) {
            void* var42 = GetFileInPACByIndex((void*)((PacEntry_02020aec*)var36), var41, (const char**)(&var35), (unsigned int*)(&var38));
            if (var42) {
                ((BGLayer*)(&var39))->ProcessGraphicsFileMetadata((const void*)((char*)var42));
                ((BGLayer*)((BGLayer_02020cb8_6*)&var39))->StageGraphicsFileBuffer((const void*)((char*)var42));
            }
        }
        var0->RemoveTask(arg0->emblemBGLoadTaskId_70_);
        arg0->emblemBGLoadTaskId_70_ = -1;
        arg0->emblemBGLoadStep_7e_ = 0;
        arg0->flags_81_ &= ~0x10;
        arg0->isButtonIconShown_94_ = arg0->isButtonIconPending_93_;
        arg0->isButtonIconPending_93_ = 0;
    }
}

#endif
