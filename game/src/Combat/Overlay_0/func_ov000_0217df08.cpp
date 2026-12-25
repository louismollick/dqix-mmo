#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Util/Random.h"
#include "Input/Input.h"
#include "Resource/StringList.h"

struct Struct_ov000_0217df08 { char* unknown_0_; char* unknown_4_; unsigned int unknown_8_; };

struct Struct_ov000_0217df08_2 {
    char unknown_0_[0xa];
    unsigned short unknown_a_0_ : 7;
    unsigned short unknown_a_7_ : 9;
};

struct Struct_ov000_0217df08_6 {
    char unknown_0_[0x144];
    Struct_ov000_0217df08_2* pMonsterData_144_;
};

struct Struct_ov000_0217df08_7 {
    char unknown_0_[0xc];
    short unknown_c_;
};

struct Struct_ov000_0217df08_8 {
    char unknown_0_[0x10];
    void* unknown_10_;
    char unknown_14_[0x20 - 0x14];
    Struct_ov000_0217df08* unknown_20_;
    char unknown_24_[0x30 - 0x24];
    signed char unknown_30_;
    signed char unknown_31_;
    char unknown_32_[0x5c - 0x32];
    char* unknown_5c_;
    char* unknown_60_;
    char unknown_64_[0x998 - 0x64];
    int unknown_998_;
};

struct Struct_ov000_0217df08_9 {
    char unknown_0_[0xb8];
    char unknown_b8_[0x90c - 0xb8];
    int unknown_90c_;
    char unknown_910_[0x950 - 0x910];
    int unknown_950_;
    unsigned char unknown_954_;
    unsigned char unknown_955_;
    char unknown_956_[0x1d3c - 0x956];
    int unknown_1d3c_[8];
    char unknown_1d5c_[0x1d60 - 0x1d5c];
    signed char unknown_1d60_[8];
    signed char unknown_1d68_;
    char unknown_1d69_[0x1d70 - 0x1d69];
    unsigned char unknown_1d70_;
    char unknown_1d71_;
    unsigned short unknown_1d72_;
};

extern "C" Struct_ov000_0217df08_8* GetMessageWindow_020421a0();
extern "C" Struct_ov000_0217df08_7* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);
extern "C" int IsPanelMemberDead_ov000_02171a60(void*);
extern "C" void InitNoun_020e46c4(void*);
struct Struct_0201099c_3;
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" Struct_ov000_0217df08_6* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void InitEnemyNoun_020e4ce8(Struct_ov000_0217df08*, Struct_ov000_0217df08_6*, int);
extern "C" int func_ov000_0217ff34(void* arg0, int arg1, int* arg2);
extern "C" void ClearMessageParams_02046380(Struct_ov000_0217df08_8*);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" void AppendText_02042058(char*, const char*);
extern "C" void func_02046608(Struct_ov000_0217df08_8*, int, char*, char*, int, int, unsigned char);
extern "C" void __clear(void*, int);
extern "C" void func_ov000_0217aa08(char*, char*);
extern "C" void CopyNoun_020e4f18(Struct_ov000_0217df08*, Struct_ov000_0217df08*, int);
extern "C" void StartMessage_0204500c(Struct_ov000_0217df08_8*, char*, int, int);
extern "C" void CloseMessageWindow_02043124(Struct_ov000_0217df08_8*);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(Struct_ov000_0217df08_9* battleUI, int panelCount, int enemyTargetCount);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(Struct_ov000_0217df08_9* battleUI, int panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

extern const char gEnemyStatusMessagePath_ov000_02184070[];
extern const char gEnemyStatusMessageFileName_ov000_0218408a[];

// USA: func_ov000_0217df08
extern "C" ARM void func_ov000_0217df08(Struct_ov000_0217df08_9* arg0, int arg1, int arg2) {
    GameState* var22 = GameState::GetInstance();
    Struct_ov000_0217df08_8* var23 = GetMessageWindow_020421a0();
    BackgroundLoader* var24 = BackgroundLoader::GetInstance();

    if (arg0->unknown_1d70_ == 0) {
        if (arg0->unknown_90c_ >= 0) {
            var24->RemoveTask(arg0->unknown_90c_);
            arg0->unknown_90c_ = -1;
        }
        arg0->unknown_90c_ = var24->QueueLoadFileInGP2(gEnemyStatusMessagePath_ov000_02184070, gEnemyStatusMessageFileName_ov000_0218408a, 0);
        arg0->unknown_1d70_++;
    } else if (arg0->unknown_1d70_ == 1) {
        if (var24->GetTaskStatus(arg0->unknown_90c_) != 0) {
            void* var25;
            unsigned int var26;
            var24->GetLoadedFileByID(arg0->unknown_90c_, &var25, &var26);
            if (var25 != 0) {
                signed char var27 = 0;
                signed char var28 = 0;
                for (int var29 = 0; var29 < 4; var29++) {
                    Struct_ov000_0217df08_7* var30 = FindPartyMemberPanel_ov000_02161318(arg0, var29);
                    if (var30 != 0) {
                        var27++;
                        if (!IsPanelMemberDead_ov000_02171a60(var30)) {
                            if (var30->unknown_c_ != 0) {
                                var28++;
                            }
                        }
                    }
                }
                Struct_ov000_0217df08 var31;
                Struct_ov000_0217df08 var32;
                Struct_ov000_0217df08 var33;
                InitNoun_020e46c4(&var31);
                InitNoun_020e46c4(&var32);
                const char* var34 = ((StringList*)((Struct_0201099c_3*)arg0->unknown_b8_))->GetString(6);
                char* var35 = var23->unknown_5c_;
                char* var36 = var23->unknown_60_;
                memset(var35, 0, 0x960);
                memset(var36, 0, 0x960);
                int var37 = -1;
                int var38;
                int var39;
                int var40;
                int var41;
                Struct_ov000_0217df08_2* var42;
                for (var38 = 0; var38 < arg2; var38++) {
                    Struct_ov000_0217df08_6* var43 = GetEnemyByIndex_0200fea4(var22, arg0->unknown_1d3c_[var38]);
                    if (var43 != 0) {
                        var42 = var43->pMonsterData_144_;
                        if (var42 == 0) {
                            return;
                        }
                        if (var37 < var42->unknown_a_0_) {
                            InitEnemyNoun_020e4ce8(&var32, var43, 1);
                            InitEnemyNoun_020e4ce8(&var33, var43, 0);
                            var37 = var42->unknown_a_0_;
                        }
                    }
                }
                var40 = 0;
                for (var39 = 0; var39 < arg2; var39++) {
                    Struct_ov000_0217df08_6* var44 = GetEnemyByIndex_0200fea4(var22, arg0->unknown_1d3c_[var39]);
                    if (var44 != 0) {
                        int var45 = -1;
                        var41 = func_ov000_0217ff34(arg0, arg0->unknown_1d3c_[var39], &var45);
                        if (var41 >= 0) {
                            ClearMessageParams_02046380(var23);
                            InitEnemyNoun_020e4ce8(&var32, var44, 1);
                            InitEnemyNoun_020e4ce8(&var33, var44, 0);
                            InitPartyMemberNoun_020e4bf4(&var31, var45);
                            var23->unknown_20_ = &var32;
                            var23->unknown_10_ = &var31;
                            if (var40 != 0) {
                                AppendText_02042058(var36, var34);
                            }
                            var40 = 1;
                            memset(var35, 0, 0x960);
                            GetStringFromNAT((char*)(var35), (void*)(var25), var26, var41);
                            AppendText_02042058(var36, var35);
                            memset(var35, 0, 0x960);
                            var23->unknown_30_ = var27;
                            var23->unknown_31_ = var28;
                            func_02046608(var23, 0xc, var36, var35, 0xe3, 0, 1);
                            memset(var36, 0, 0x960);
                            sprintf(var36, var35);
                        }
                    }
                }
                if (var40 == 0) {
                    short var46 = 0;
                    var46 = var46 + (NextRandomMax(GetBTRandom(), 100) & 1);
                    if (arg0->unknown_950_ == 0 && arg0->unknown_954_ == 1) {
                        var46 = arg0->unknown_955_ + 0x3c;
                    }
                    if (arg2 > 1) {
                        var46 = var46 + 2;
                    }
                    ClearMessageParams_02046380(var23);
                    char var47[0x80];
                    __clear(var47, 0x80);
                    char var48[0x80];
                    __clear(var48, 0x80);
                    func_ov000_0217aa08(var32.unknown_0_, var47);
                    func_ov000_0217aa08(var32.unknown_4_, var48);
                    var32.unknown_0_ = var47;
                    var32.unknown_4_ = var48;
                    CopyNoun_020e4f18(&var33, &var32, 2);
                    var32.unknown_8_ &= ~0x80000000;
                    var23->unknown_20_ = &var32;
                    GetStringFromNAT((char*)(var36), (void*)(var25), var26, var46);
                    var23->unknown_30_ = var27;
                    var23->unknown_31_ = var28;
                    func_02046608(var23, 0xc, var36, var35, 0xe3, 0, 1);
                }
                var23->unknown_30_ = var27;
                var23->unknown_31_ = var28;
                StartMessage_0204500c(var23, var35, 0, 0xe3);
                var23->unknown_998_ = 1;
                var23->unknown_30_ = -1;
            }
            var24->RemoveTask(arg0->unknown_90c_);
            arg0->unknown_90c_ = -1;
            arg0->unknown_1d70_++;
        }
    } else if (arg0->unknown_1d70_ == 2) {
        if (var23->unknown_998_ == 0 || g_keyManager.TestKeysPressed(0x800) != 0) {
            CloseMessageWindow_02043124(var23);
            ResetMessageWindow_02043204((char*)var23);
            arg0->unknown_1d70_ = 0;
            arg0->unknown_1d60_[arg0->unknown_1d68_] = 0;
            arg0->unknown_1d68_ = arg0->unknown_1d68_ - 1;
            ConfigureBattleMenuCursors_ov000_0217c638(arg0, arg1, arg2);
            arg0->unknown_1d72_ |= 0x100;
            RebuildBattleMenuWindowText_ov000_02176e3c(arg0, 0, 1, arg1, arg2, 0);
        }
    }
}
