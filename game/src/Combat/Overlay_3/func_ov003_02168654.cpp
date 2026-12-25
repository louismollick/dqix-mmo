#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_02168654_128=0x7c, Enum_ov003_02168654_16=8 };
#else
enum { Enum_ov003_02168654_128=0x80, Enum_ov003_02168654_16=16 };
#endif
struct Struct_ov003_02168654_2 { char unknown_0_[0x1c]; unsigned char isSubScreen_1c_0_:4; unsigned char bgIndex_1c_4_:4; char unknown_1d_[3]; };
struct Struct_ov003_02168654_3 { int unknown_0_; void* pBGLayer_4_; char unknown_8_[0xd8]; };
struct Struct_ov003_02168654_4 { char unknown_0_[0x98]; void* pBGLayers_98_; char unknown_9c_[0x16]; unsigned char bgLayerCount_b2_; char unknown_b3_[9]; };
struct Struct_ov003_02168654_5 {
    SafeAllocator allocators_0_[4]; char unknown_50_[0x14]; char stringList_64_[Enum_ov003_02168654_128];
    Struct_ov003_02168654_4 windowManager_e4_; Struct_ov003_02168654_2 bgLayers_1a0_[2]; Struct_ov003_02168654_3 textWindows_1e0_[3]; char spriteSet_480_[0x3c];
    void* pSpriteList_4bc_; void* pMetatiles_4c0_; char unknown_4c4_[8]; short metatileCount_4cc_; char unknown_4ce_[2]; unsigned char isSubScreen_4d0_;
    char unknown_4d1_[3]; void* pMetatiles_4d4_; void* pSpriteList_4d8_; char unknown_4dc_[4]; int loadTaskId_4e0_; void* pCharacterData_4e4_;
    unsigned char step_4e8_; char unknown_4e9_[3]; unsigned char state_4ec_; char unknown_4ed_[0xb7];
    unsigned char isFontLoading_5a4_; unsigned char fontLoadStep_5a5_;
};
extern "C" {
void ColorEffect_ConfigureAlphaBlend(unsigned int*,unsigned char,unsigned char,unsigned char,int);
void SetTextWindowBuffers_0204c7a8(void*,SafeAllocator*,void*,unsigned int);
void SetTextWindowArray_0205cf78(void*,void*,unsigned char);
}
extern char gBankStringPath_ov003_021800e0[];
extern char gBankStringFileName_ov003_021800fb[];
struct Struct_ov003_02168654 { unsigned char layerValues_0_[2]; };
struct Struct_ov003_0217f528 {
#if defined(jpn)
    Struct_ov003_02168654 priorities_2_; Struct_ov003_02168654 bgIndices_0_;
#else
    Struct_ov003_02168654 bgIndices_0_; Struct_ov003_02168654 priorities_2_;
#endif
};
extern const Struct_ov003_0217f528 data_ov003_0217f528;
extern char gTopMenuBGPath_ov003_0218010d[];
extern char gBankSpritePath_ov003_02180120[];
#if defined(jpn)
extern char gBankStringPath_ov003_jpn_0217e8a0[];
#endif

// USA: UpdateBankLoad_ov003_02168654
extern "C" ARM void UpdateBankLoad_ov003_02168654(Struct_ov003_02168654_5* bank) {
    if (bank->step_4e8_==0) {
#if defined(jpn)
        bank->loadTaskId_4e0_=BackgroundLoader::GetInstance()->QueueLoadFile(gBankStringPath_ov003_jpn_0217e8a0,0);
#else
        bank->loadTaskId_4e0_=BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gBankStringPath_ov003_021800e0,gBankStringFileName_ov003_021800fb,0);
#endif
        bank->step_4e8_++;
    } else if (bank->step_4e8_==1) {
        if (BackgroundLoader::GetInstance()->GetTaskStatus(bank->loadTaskId_4e0_)!=0) {
            void* stringFile; unsigned int stringFileSize;
            BackgroundLoader::GetInstance()->GetLoadedFileByID(bank->loadTaskId_4e0_,&stringFile,&stringFileSize);
            bank->allocators_0_[0].Reset();
            ((StringList*)(bank->stringList_64_))->LoadFromMemory((SafeAllocator*)(bank->allocators_0_), (const void*)(stringFile), stringFileSize);
            BackgroundLoader::GetInstance()->RemoveTask(bank->loadTaskId_4e0_);
            bank->loadTaskId_4e0_=-1;
            Struct_ov003_02168654 bgIndices=data_ov003_0217f528.bgIndices_0_;
            Struct_ov003_02168654 priorities=data_ov003_0217f528.priorities_2_;
            Struct_ov003_02168654_2* bgLayer;
            for (int i=0;i<2;i++) {
                bgLayer=bank->bgLayers_1a0_+i;
                ((BGLayer*)(bgLayer))->ConfigureTextMode(0);
                int bgIndex=bgIndices.layerValues_0_[i]; int priority=priorities.layerValues_0_[i];
                bgLayer->isSubScreen_1c_0_=0;
                bgLayer->bgIndex_1c_4_=bgIndex;
                ((BGLayer*)(bgLayer))->SetPriority(priority);
                ((BGLayer*)(bgLayer))->AllocateIndexBuffer((SafeAllocator*)(bank->allocators_0_+1));
                ((BGLayer*)(bgLayer))->SetOffset(0, 0);
            }
            *(volatile unsigned short*)0x400000a=(*(volatile unsigned short*)0x400000a&0x43)|0x1d00;
            *(volatile unsigned short*)0x400000c=(*(volatile unsigned short*)0x400000c&0x43)|0x1e00;
            ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050,2,1,10,6);
            bank->loadTaskId_4e0_=BackgroundLoader::GetInstance()->QueueLoadFile(gTopMenuBGPath_ov003_0218010d,0);
            bank->step_4e8_++;
        }
    } else if (bank->step_4e8_==2) {
        BackgroundLoader* graphicsLoader=BackgroundLoader::GetInstance();
        if (graphicsLoader->GetTaskStatus(bank->loadTaskId_4e0_)!=0) {
            void* graphicsInnerName; void* graphicsPACFile; unsigned int graphicsPACFileSize; void* innerFiles[2]; int innerLengths[2];
            graphicsLoader->GetLoadedFileByID(bank->loadTaskId_4e0_,&graphicsPACFile,&graphicsPACFileSize);
            int graphicsFileCount=GetNumFilesInPAC((const void*)(graphicsPACFile));
            for (int i=0;i<graphicsFileCount;i++) innerFiles[i]=GetFileInPACByIndex((void*)(graphicsPACFile), i, (const char**)(&graphicsInnerName), (unsigned int*)(innerLengths+i));
            for (int i=0;i<graphicsFileCount;i++) {
                if (innerFiles[i]) {
                    ((BGLayer*)(bank->bgLayers_1a0_+1))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)(bank->allocators_0_+1), innerLengths[i]);
                    ((BGLayer*)bank->textWindows_1e0_)->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)(bank->allocators_0_+1), innerLengths[i]);
                }
            }
            graphicsLoader->RemoveTask(bank->loadTaskId_4e0_);
            bank->loadTaskId_4e0_=-1;
            Struct_ov003_02168654_2* clearedLayer;
            for (int i=0;i<2;i++) {
                clearedLayer=bank->bgLayers_1a0_+i;
                ((BGLayer*)(clearedLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)(clearedLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            }
            bank->allocators_0_[2].Reset();
            bank->pCharacterData_4e4_=bank->allocators_0_[2].Allocate(0x4000);
            Struct_ov003_02168654_3* textWindow;
            for (int i=0;i<3;i++) {
                textWindow=bank->textWindows_1e0_+i;
                SetTextWindowBuffers_0204c7a8(textWindow,bank->allocators_0_+1,bank->pCharacterData_4e4_,0x400);
                textWindow->pBGLayer_4_=bank->bgLayers_1a0_+1;
            }
            bank->windowManager_e4_.pBGLayers_98_=bank->bgLayers_1a0_;
            bank->windowManager_e4_.bgLayerCount_b2_=2;
            SetTextWindowArray_0205cf78(&bank->windowManager_e4_,bank->textWindows_1e0_,3);
            bank->step_4e8_++;
        }
    } else if (bank->step_4e8_==3) {
        bank->isSubScreen_4d0_=0;
        bank->pMetatiles_4c0_=bank->pMetatiles_4d4_;
        bank->metatileCount_4cc_=Enum_ov003_02168654_16;
        bank->pSpriteList_4bc_=bank->pSpriteList_4d8_;
        bank->loadTaskId_4e0_=BackgroundLoader::GetInstance()->QueueLoadFile(gBankSpritePath_ov003_02180120,0);
        bank->step_4e8_++;
    } else if (bank->step_4e8_==4) {
        BackgroundLoader* spriteLoader=BackgroundLoader::GetInstance();
        if (spriteLoader->GetTaskStatus(bank->loadTaskId_4e0_)!=0) {
            void* spriteInnerName; void* spritePACFile; unsigned int spritePACFileSize; int innerLength;
            spriteLoader->GetLoadedFileByID(bank->loadTaskId_4e0_,&spritePACFile,&spritePACFileSize);
            int spriteFileCount=GetNumFilesInPAC((const void*)(spritePACFile));
            bank->allocators_0_[3].Reset();
            for (int i=0;i<spriteFileCount;i++) {
                void* innerFile=GetFileInPACByIndex((void*)(spritePACFile), i, (const char**)(&spriteInnerName), (unsigned int*)(&innerLength));
                ((OBJSpriteSet*)(bank->spriteSet_480_))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(bank->allocators_0_+3));
            }
            spriteLoader->RemoveTask(bank->loadTaskId_4e0_);
            bank->loadTaskId_4e0_=-1;
            bank->step_4e8_++;
        }
    } else if (bank->step_4e8_==5) {
        *(volatile unsigned short*)0x4000008=(*(volatile unsigned short*)0x4000008&~3)|2;
        *(volatile unsigned short*)0x400000a=(*(volatile unsigned short*)0x400000a&~3)|1;
        *(volatile unsigned short*)0x400000c&=~3;
        *(volatile unsigned short*)0x400000e=(*(volatile unsigned short*)0x400000e&~3)|3;
        *(volatile unsigned int*)0x4000000=(*(volatile unsigned int*)0x4000000&~0x1f00)|0x1700;
        bank->state_4ec_=1;
        bank->step_4e8_=0;
        bank->isFontLoading_5a4_=1;
        bank->fontLoadStep_5a5_=0;
    }
}
