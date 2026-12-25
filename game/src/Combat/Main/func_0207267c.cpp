#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/Script.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_0207267c { short id_0_; int pText_4_; };
struct Struct_02072a28;
extern "C" void AppendStringListEntry_02072a28(Struct_02072a28* stringList, Struct_0207267c* entry);
extern "C" int func_020d2ff0(const char* arg0);
struct Struct_02108db0_2 {
    unsigned char skippedStringCount_0_;
    unsigned char unknown_1_;
    unsigned short idFilterCount_2_;
    char* pDestination_4_;
    short* pIdFilter_8_;
    SafeAllocator* pAllocator_c_;
    Struct_02072a28* pStringList_10_;
};
extern Struct_02108db0_2 data_02108db0;
extern char gStringFormat_020f0cf0[];

// USA: RunStringListEntryCommand_0207267c
extern "C" ARM int RunStringListEntryCommand_0207267c(Script::Parameter* params) {
    Struct_0207267c entry;
    entry.pText_4_ = 0;
    entry.id_0_ = (params++)->ToInt();
    int isIdIncluded = 1;
    if (data_02108db0.pIdFilter_8_ != NULL && data_02108db0.idFilterCount_2_ != 0) {
        isIdIncluded = 0;
        for (unsigned short i = 0; i < data_02108db0.idFilterCount_2_; i++) {
            if (entry.id_0_ == data_02108db0.pIdFilter_8_[i]) isIdIncluded = 1;
        }
    }
    if (!isIdIncluded) return 1;
    for (unsigned char i = 0; i < data_02108db0.skippedStringCount_0_; i++) {
        (params++)->ToString();
    }
    int textLength;
    const char* text = params->ToString();
    if (data_02108db0.pDestination_4_ != NULL) {
        if (text != NULL) strcpy(data_02108db0.pDestination_4_, text);
        return 1;
    }
    textLength = 0;
    if (text != NULL) textLength = func_020d2ff0(text);
    entry.pText_4_ = (int)data_02108db0.pAllocator_c_->Allocate(textLength + 1);
    if (entry.pText_4_ == 0) return 0;
    ((char*)entry.pText_4_)[textLength] = 0;
    if (entry.pText_4_ != 0) sprintf((char*)entry.pText_4_, gStringFormat_020f0cf0, text);
    AppendStringListEntry_02072a28(data_02108db0.pStringList_10_, &entry);
    return 1;
}
