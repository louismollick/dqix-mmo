#include <globaldefs.h>
#include "Resource/Script.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char*);
struct Struct_ov017_021aca2c {
    char* pText_0_;
    char* pRecipeText_4_;
    char* pKnownText_8_;
    short* pRecipeIds_c_;
    unsigned short zoneId_10_;
    short shelfIndex_12_;
    unsigned char isRecipeBook_14_;
    unsigned char flagIndex_15_;
    unsigned char recipeCount_16_;
    unsigned char isFound_17_;
};
struct Struct_ov017_021d83cc {
    SafeAllocator* pAllocator_0_;
    Struct_ov017_021aca2c* pEntry_4_;
};
extern Struct_ov017_021d83cc data_ov017_021d83cc;

// USA: ParseBookshelfEntry_ov017_021aca2c
extern "C" ARM int ParseBookshelfEntry_ov017_021aca2c(Script::Parameter* params, int numParams) {
    int zoneId = params[0].ToInt();
    if (data_ov017_021d83cc.pEntry_4_->zoneId_10_ != zoneId) return 1;
    int shelfIndex = params[1].ToInt();
    if (data_ov017_021d83cc.pEntry_4_->shelfIndex_12_ != shelfIndex) return 1;
    if (shelfIndex < 0) return 1;
    data_ov017_021d83cc.pEntry_4_->isRecipeBook_14_ = params[2].ToInt();
    data_ov017_021d83cc.pEntry_4_->flagIndex_15_ = params[3].ToInt();
    const char* text = params[4].ToString();
    if (text) {
        int length = func_020d2ff0(text);
        if (length) {
            data_ov017_021d83cc.pEntry_4_->pText_0_ = (char*)data_ov017_021d83cc.pAllocator_0_->Allocate(length + 1);
            memset(data_ov017_021d83cc.pEntry_4_->pText_0_, 0, length + 1);
            memcpy(data_ov017_021d83cc.pEntry_4_->pText_0_, text, length);
            data_ov017_021d83cc.pEntry_4_->pText_0_[length] = 0;
        }
    }
    text = params[5].ToString();
    if (text) {
        int length = func_020d2ff0(text);
        if (length) {
            data_ov017_021d83cc.pEntry_4_->pRecipeText_4_ = (char*)data_ov017_021d83cc.pAllocator_0_->Allocate(length + 1);
            memset(data_ov017_021d83cc.pEntry_4_->pRecipeText_4_, 0, length + 1);
            memcpy(data_ov017_021d83cc.pEntry_4_->pRecipeText_4_, text, length);
            data_ov017_021d83cc.pEntry_4_->pRecipeText_4_[length] = 0;
        }
    }
    Script::Parameter* parameter = params + 6;
    params += 7;
    text = parameter->ToString();
    if (text) {
        int length = func_020d2ff0(text);
        if (length) {
            data_ov017_021d83cc.pEntry_4_->pKnownText_8_ = (char*)data_ov017_021d83cc.pAllocator_0_->Allocate(length + 1);
            memset(data_ov017_021d83cc.pEntry_4_->pKnownText_8_, 0, length + 1);
            memcpy(data_ov017_021d83cc.pEntry_4_->pKnownText_8_, text, length);
            data_ov017_021d83cc.pEntry_4_->pKnownText_8_[length] = 0;
        }
    }
    if (numParams - 7) {
        data_ov017_021d83cc.pEntry_4_->recipeCount_16_ = numParams - 7;
        data_ov017_021d83cc.pEntry_4_->pRecipeIds_c_ = (short*)data_ov017_021d83cc.pAllocator_0_->Allocate((numParams - 7) * 2);
        for (int i = 0; i < numParams - 7; ++params, ++i) {
            data_ov017_021d83cc.pEntry_4_->pRecipeIds_c_[i] = params->ToInt();
        }
    }
    data_ov017_021d83cc.pEntry_4_->isFound_17_ = 1;
    return 1;
}
