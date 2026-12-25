#include <globaldefs.h>

#include <std_library_functions.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"
#include "Resource/StringList.h"

struct Struct_ov014_02184f78 {
    Struct_ov014_02184f78* pNextItem_0_;
    const char* pModelName_4_;
    const char* pName_8_;
    short monsterId_c_;
    char unknown_e_[4];
    signed char unknown_12_;
    unsigned char unknown_13_0_ : 1;
    unsigned char isDefeated_13_1_ : 1;
    unsigned char unknown_13_2_ : 6;
    char unknown_14_[6];
    short monsterListId_1a_;
    char unknown_1c_[4];
};

struct Struct_020a95a4_5 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 1;
    unsigned int unknown_1_3_ : 7;
    unsigned int unknown_2_2_ : 7;
    unsigned int unknown_3_1_ : 7;
};

struct Struct_ov014_021850cc_3 {
    char unknown_0_[8];
    short itemIds_8_[2];
    unsigned char unknown_c_;
    char unknown_d_[3];
    float unknown_10_[3];
    float unknown_1c_;
    float unknown_20_[3];
    const char** pAnimationNames_2c_;
};

struct Struct_ov014_021850cc {
    unsigned int experience_0_;
    char unknown_4_[2];
    unsigned short gold_6_;
};

struct Struct_02000c9c_52 {
    char unknown_0_[0x10];
};

struct Struct_ov014_021850cc_2 {
    unsigned int experience_0_;
    short monsterId_4_;
    unsigned short gold_6_;
};

struct Struct_ov014_02188bfc {
    char unknown_0_[0x20];
};

struct Struct_ov014_02184dcc {
    void** unknown_0_;
    void* pSpriteSet_4_;
    void* pButtonIcons_8_;
    Struct_02000c9c_52 unknown_c_;
    Struct_ov014_02188bfc monsterHaunts_1c_;
    SafeAllocator* unknown_3c_;
    Object3D* pModelObject_40_;
    void* pCamera_44_;
    Struct_ov014_02184f78* unknown_48_;
    Struct_ov014_02184f78* unknown_4c_;
    Struct_020a95a4_5* pMonsterListEntry_50_;
    Struct_020a95a4_5* unknown_54_;
    void* pLayout_58_;
    void* unknown_5c_;
    char* pDropItemNames_60_[2];
    char* pText_68_;
    int loadTaskId_6c_;
    int unknown_70_;
    int animationIndex_74_;
    int unknown_78_;
    unsigned char state_7c_;
    unsigned char loadStep_7d_;
    unsigned char unknown_7e_;
    unsigned char step_7f_;
    unsigned char textPage_80_;
    unsigned char flags_81_;
    unsigned char unknown_82_0_ : 1;
    unsigned char unknown_82_1_ : 1;
    unsigned char unknown_82_2_ : 1;
    unsigned char unknown_82_3_ : 1;
    unsigned char unknown_82_4_ : 4;
    short unknown_84_;
    short loadTaskIds_86_[5];
    unsigned char unknown_90_[3];
    unsigned char isButtonIconPending_93_;
    unsigned char isButtonIconShown_94_;
    short* pMonsterIds_98_;
    Struct_ov014_021850cc_2 monsterRewards_9c_;
};

struct Struct_ov014_021845d4;
struct Struct_02097238;
struct Struct_02097054_5;
struct TextureVRAMArea_0203d028;
struct ObjectArchiveLoadInfo_0203d028_11;

extern char data_ov014_021895d5[];
extern char data_ov014_021895ed[];
extern char data_ov014_02189603[];
extern char data_ov014_02189615[];
extern char data_ov014_0218962c[];
extern char data_ov014_0218963f[];
extern char data_ov014_02189652[];
extern char data_ov014_02189661[];
extern char data_ov014_02189668[];
extern char data_ov014_02189680[];
extern char data_ov014_02189686[];
extern char data_ov014_0218968c[];

extern "C" bool StartMonsterHauntsLoad_ov014_02188bfc(Struct_ov014_02188bfc* monsterHaunts, SafeAllocator* allocator, short monsterListId);
extern "C" bool UpdateMonsterHauntsLoad_ov014_02188c34(Struct_ov014_02188bfc* monsterHaunts);
extern "C" void ResetMonsterRewards_ov014_021845d4(Struct_ov014_021845d4* monsterRewards);
extern "C" void ClearMonsterInfoTable_02096fb0(void* monsterInfoTable);
extern "C" void func_02097054(Struct_02000c9c_52* arg0, SafeAllocator* arg1, void* arg2, unsigned int arg3, short arg4);
extern "C" Struct_ov014_021850cc* func_02097238(Struct_02097238* arg0);
extern "C" Struct_ov014_021850cc_3* FindMonsterInfo_02097224(Struct_02097054_5* monsterInfoTable, int monsterId);
extern "C" void InitNounTable_020e526c(void* nounTable);
extern "C" void LoadNounTableInPlace_020e56fc(void* nounTable, int fileData, int fileSize);
extern "C" const char** FindNounInTable_020e5294(void* nounTable, int nounId);
extern "C" void ExpandInflectionTags_020e4864(const char* text, char* buffer, int, int, int, int);
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(ObjectArchiveLoadInfo_0203d028_11* loadInfo);
extern "C" void PlaceMonsterModel_ov014_02184c08(unsigned char* monsterPage);


// USA: UpdateMonsterPageLoad_ov014_021850cc
extern "C" ARM void UpdateMonsterPageLoad_ov014_021850cc(Struct_ov014_02184dcc* monsterPage) {
    if (!(monsterPage->flags_81_ & 1))
        return;

    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (monsterPage->step_7f_ == 0) {
#if !defined(jpn)
        char archivePath[0x40] = {};
#endif
        char fileName[0x40] = {};
        if (monsterPage->unknown_82_2_)
            monsterPage->loadTaskIds_86_[0] = backgroundLoader->QueueLoadFile(data_ov014_021895d5, NULL);
        monsterPage->unknown_3c_[1].Reset();
        StartMonsterHauntsLoad_ov014_02188bfc(&monsterPage->monsterHaunts_1c_, &monsterPage->unknown_3c_[1], monsterPage->unknown_48_->monsterListId_1a_);
#if defined(jpn)
        monsterPage->loadTaskIds_86_[1] = backgroundLoader->QueueLoadFile(data_ov014_021895ed, NULL);
        sprintf(fileName, data_ov014_02189615, monsterPage->textPage_80_ + 1);
        monsterPage->loadTaskIds_86_[2] = backgroundLoader->QueueLoadFile(fileName, NULL);
        monsterPage->loadTaskIds_86_[3] = backgroundLoader->QueueLoadFile(data_ov014_0218963f, NULL);
#else
        monsterPage->loadTaskIds_86_[1] = backgroundLoader->QueueLoadFileInGP2(data_ov014_021895ed, data_ov014_02189603, NULL);
        sprintf(archivePath, data_ov014_02189615, monsterPage->textPage_80_ + 1);
        sprintf(fileName, data_ov014_0218962c, monsterPage->textPage_80_ + 1);
        monsterPage->loadTaskIds_86_[2] = backgroundLoader->QueueLoadFileInGP2(archivePath, fileName, NULL);
        monsterPage->loadTaskIds_86_[3] = backgroundLoader->QueueLoadFileInGP2(data_ov014_0218963f, data_ov014_02189652, NULL);
#endif
        if (monsterPage->unknown_82_2_ && monsterPage->unknown_48_ != NULL && monsterPage->pMonsterListEntry_50_ != NULL && monsterPage->unknown_48_->isDefeated_13_1_ && monsterPage->unknown_48_->pModelName_4_ != NULL) {
            sprintf(fileName, data_ov014_02189661, monsterPage->unknown_48_->pModelName_4_);
            monsterPage->loadTaskIds_86_[4] = backgroundLoader->QueueLoadFileInGP2(data_ov014_02189668, fileName, NULL);
        }
        monsterPage->step_7f_++;
    } else if (monsterPage->step_7f_ == 1) {
        if (monsterPage->unknown_82_2_) {
            if (backgroundLoader->GetTaskStatus(monsterPage->loadTaskIds_86_[0])) {
                void* fileData;
                unsigned int fileSize;
                backgroundLoader->GetLoadedFileByID(monsterPage->loadTaskIds_86_[0], &fileData, &fileSize);
                if (fileData != NULL) {
                    short* monsterIds = monsterPage->pMonsterIds_98_;
                    ResetMonsterRewards_ov014_021845d4((Struct_ov014_021845d4*)&monsterPage->monsterRewards_9c_);
                    SafeAllocator* allocator = &monsterPage->unknown_3c_[0];
                    for (; *monsterIds != 0; monsterIds++) {
                        allocator->Reset();
                        short monsterId = *monsterIds;
                        ClearMonsterInfoTable_02096fb0(&monsterPage->unknown_c_);
                        func_02097054(&monsterPage->unknown_c_, allocator, fileData, fileSize, monsterId);
                        Struct_ov014_021850cc* monsterInfo = func_02097238((Struct_02097238*)&monsterPage->unknown_c_);
                        if (monsterPage->monsterRewards_9c_.monsterId_4_ < 0
                            || (monsterInfo != NULL && (monsterInfo->experience_0_ > monsterPage->monsterRewards_9c_.experience_0_ || monsterInfo->gold_6_ > monsterPage->monsterRewards_9c_.gold_6_))) {
                            monsterPage->monsterRewards_9c_.monsterId_4_ = monsterId;
                            monsterPage->monsterRewards_9c_.experience_0_ = monsterInfo->experience_0_;
                            monsterPage->monsterRewards_9c_.gold_6_ = monsterInfo->gold_6_;
                        }
                    }
                    allocator->Reset();
                    short monsterId = monsterPage->unknown_48_->monsterId_c_;
                    ClearMonsterInfoTable_02096fb0(&monsterPage->unknown_c_);
                    func_02097054(&monsterPage->unknown_c_, allocator, fileData, fileSize, monsterId);
                    func_02097238((Struct_02097238*)&monsterPage->unknown_c_);
                }
                backgroundLoader->RemoveTask(monsterPage->loadTaskIds_86_[0]);
                monsterPage->loadTaskIds_86_[0] = -1;
                monsterPage->step_7f_++;
            }
        } else {
            monsterPage->step_7f_++;
        }
    }

    if (monsterPage->step_7f_ == 2) {
        if (UpdateMonsterHauntsLoad_ov014_02188c34(&monsterPage->monsterHaunts_1c_))
            monsterPage->step_7f_++;
    }

    if (monsterPage->step_7f_ == 3 && backgroundLoader->GetTaskStatus(monsterPage->loadTaskIds_86_[1])) {
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(monsterPage->loadTaskIds_86_[1], &fileData, &fileSize);
        if (fileData != NULL) {
            Struct_ov014_021850cc_3* monsterInfo = FindMonsterInfo_02097224((Struct_02097054_5*)&monsterPage->unknown_c_, monsterPage->unknown_48_->monsterId_c_);
            if (monsterInfo != NULL) {
#if defined(jpn)
                StringList stringList;
                stringList.Reset();
                stringList.natData_0_.LoadFromMemory(fileData, fileSize);
                stringList.GetAndCopyString(monsterPage->pDropItemNames_60_[0], monsterInfo->itemIds_8_[0]);
                stringList.GetAndCopyString(monsterPage->pDropItemNames_60_[1], monsterInfo->itemIds_8_[1]);
#else
                char nounTable[0xc];
                InitNounTable_020e526c(nounTable);
                LoadNounTableInPlace_020e56fc(nounTable, (int)fileData, fileSize);
                const char** noun = FindNounInTable_020e5294(nounTable, monsterInfo->itemIds_8_[0]);
                if (noun != NULL) {
                    memset(monsterPage->pDropItemNames_60_[0], 0, 0x48);
                    ExpandInflectionTags_020e4864(*noun, monsterPage->pDropItemNames_60_[0], 1, 0, 0, 0);
                }
                noun = FindNounInTable_020e5294(nounTable, monsterInfo->itemIds_8_[1]);
                if (noun != NULL) {
                    memset(monsterPage->pDropItemNames_60_[1], 0, 0x48);
                    ExpandInflectionTags_020e4864(*noun, monsterPage->pDropItemNames_60_[1], 1, 0, 0, 0);
                }
#endif
            }
        }
        backgroundLoader->RemoveTask(monsterPage->loadTaskIds_86_[1]);
        monsterPage->loadTaskIds_86_[1] = -1;
        monsterPage->step_7f_++;
    }

    if (monsterPage->step_7f_ == 4 && backgroundLoader->GetTaskStatus(monsterPage->loadTaskIds_86_[2])) {
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(monsterPage->loadTaskIds_86_[2], &fileData, &fileSize);
        if (fileData != NULL) {
            StringList stringList;
            stringList.Reset();
            GetStringFromNAT((char*)(monsterPage->pText_68_), (void*)(fileData), fileSize, monsterPage->unknown_48_->monsterListId_1a_);
        }
        backgroundLoader->RemoveTask(monsterPage->loadTaskIds_86_[2]);
        monsterPage->loadTaskIds_86_[2] = -1;
        monsterPage->step_7f_++;
    }

    if (monsterPage->step_7f_ == 6) {
        if (!(monsterPage->flags_81_ & 8) && monsterPage->loadTaskIds_86_[4] == -1) {
            monsterPage->step_7f_ = 0;
            monsterPage->flags_81_ &= ~9;
        }
        monsterPage->step_7f_++;
    }

    if (monsterPage->step_7f_ == 7) {
        if (monsterPage->unknown_82_2_) {
            if (backgroundLoader->GetTaskStatus(monsterPage->loadTaskIds_86_[4])) {
                monsterPage->flags_81_ &= ~4;
                monsterPage->step_7f_++;
            }
        } else {
            monsterPage->step_7f_++;
        }
    } else if (monsterPage->step_7f_ == 8) {
        if (monsterPage->unknown_82_2_) {
            SafeAllocator* modelAllocator = &monsterPage->unknown_3c_[2];
            modelAllocator->Reset();
            void* narcBuffer;
            unsigned int narcFileSize;
            backgroundLoader->GetLoadedFileByID(monsterPage->loadTaskIds_86_[4], &narcBuffer, &narcFileSize);
            if (narcBuffer != NULL) {
                GameResources* gameResources = GetGameResources();
                const void* fileData;
                unsigned int fileSize;
                if (FindFilesInNarcBySubstring(narcBuffer, data_ov014_02189680, &fileData, &fileSize, 1)) {
                    unsigned int cchrSize;
                    void* cchrData = DecompressLZ77FileIntoAllocatedSpace(&(*modelAllocator), fileData, &cchrSize);
                    if (FindFilesInNarcBySubstring(narcBuffer, data_ov014_02189686, &fileData, &fileSize, 1)) {
                        unsigned int cmotSize;
                        void* cmotData = DecompressLZ77FileIntoAllocatedSpace(&(*modelAllocator), fileData, &cmotSize);
                        const void* bactFile;
                        unsigned int bactSize;
                        if (FindFilesInNarcBySubstring(narcBuffer, data_ov014_0218968c, &bactFile, &bactSize, 1)) {
                            monsterPage->pModelObject_40_->Initialize();
                            monsterPage->pModelObject_40_->unknown_2_ = monsterPage->unknown_48_->monsterId_c_;
                            monsterPage->pModelObject_40_->EnableFlag(4);
                            ((TextureArena*)((TextureVRAMArea_0203d028*)gameResources->unknown_2cc_))->Reset();
                            ((TextureArena*)(gameResources->unknown_2cc_))->Restore();
                            ObjectArchiveLoadInfo loadInfo;
                            ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                            loadInfo.fileData = cchrData;
                            loadInfo.allocator = modelAllocator;
                            loadInfo.unk_8 = cchrSize;
                            monsterPage->pModelObject_40_->LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
                            ((TextureArena*)(gameResources->unknown_2cc_))->Save();
                            ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                            loadInfo.allocator = modelAllocator;
                            loadInfo.fileData = cmotData;
                            loadInfo.unk_8 = cmotSize;
                            monsterPage->pModelObject_40_->LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
                            PlaceMonsterModel_ov014_02184c08((unsigned char*)monsterPage);
                            monsterPage->animationIndex_74_ = 0;
                            Struct_ov014_021850cc_3* monsterInfo = FindMonsterInfo_02097224((Struct_02097054_5*)&monsterPage->unknown_c_, monsterPage->unknown_48_->monsterId_c_);
                            if (monsterInfo != NULL)
                                monsterPage->pModelObject_40_->MaybeSetRegularAnimation(monsterInfo->pAnimationNames_2c_[0], 0);
                            monsterPage->flags_81_ |= 4;
                        }
                    }
                }
            }
            backgroundLoader->RemoveTask(monsterPage->loadTaskIds_86_[4]);
            monsterPage->loadTaskIds_86_[4] = -1;
        }
        monsterPage->step_7f_ = 0;
        monsterPage->flags_81_ &= ~9;
        if (monsterPage->unknown_82_3_)
            monsterPage->unknown_82_3_ = false;
        monsterPage->isButtonIconShown_94_ = monsterPage->isButtonIconPending_93_;
        monsterPage->isButtonIconPending_93_ = false;
    }
}
