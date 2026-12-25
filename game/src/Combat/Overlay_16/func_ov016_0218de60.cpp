#include <globaldefs.h>
#include "Resource/Script.h"
#include "Memory/SafeAllocator.h"

struct Struct_ov016_0218de60_2 {
    short id_0_;
    short unknown_2_;
    char* pName_4_;
    char* pTopScreenFileName_8_;
    char* pBottomScreenFileName_c_;
#if !defined(jpn)
    bool isMusicStream_10_;
    bool isSoundReloaded_11_;
#endif
    short musicIndex_12_;
    int musicDelayMs_14_;
    Struct_ov016_0218de60_2* pNext_18_;
};
struct Struct_ov016_0218de60 {
    Struct_ov016_0218de60_2* pFirstEntry_0_;
    unsigned int entryCount_4_;
    SafeAllocator* pAllocator_8_;
};
extern Struct_ov016_0218de60* data_ov016_0219d1bc;
extern "C" void AppendMovieEntry_ov016_0218e020(Struct_ov016_0218de60*, void*);

// USA: RunAddMovieEntryCommand_ov016_0218de60
extern "C" ARM int RunAddMovieEntryCommand_ov016_0218de60(Script::Parameter* params, int numParams) {
    SafeAllocator* allocator = data_ov016_0219d1bc->pAllocator_8_;
    Struct_ov016_0218de60_2 entry;
    memset(&entry, 0, sizeof(entry));
    entry.id_0_ = params[0].ToInt();
    entry.unknown_2_ = params[1].ToInt();
    const char* paramText = params[2].ToString();
    if (paramText) {
        entry.pName_4_ = (char*)allocator->Allocate(strlen(paramText) + 1);
        if (entry.pName_4_) strcpy(entry.pName_4_, paramText);
    }
    paramText = params[3].ToString();
    if (paramText && strlen(paramText)) {
        entry.pTopScreenFileName_8_ = (char*)allocator->Allocate(strlen(paramText) + 1);
        if (entry.pTopScreenFileName_8_) strcpy(entry.pTopScreenFileName_8_, paramText);
    }
    paramText = params[4].ToString();
    if (paramText && strlen(paramText)) {
        entry.pBottomScreenFileName_c_ = (char*)allocator->Allocate(strlen(paramText) + 1);
        if (entry.pBottomScreenFileName_c_) strcpy(entry.pBottomScreenFileName_c_, paramText);
    }
    entry.musicIndex_12_ = params[5].ToInt();
    params += 6;
    entry.musicDelayMs_14_ = (params++)->ToInt();
#if !defined(jpn)
    numParams -= 7;
    if (numParams > 0) {
        entry.isMusicStream_10_ = (params++)->ToInt() != 0;
        --numParams;
    } else {
        entry.isMusicStream_10_ = true;
    }
    if (numParams > 0) entry.isSoundReloaded_11_ = params->ToInt() != 0;
    else entry.isSoundReloaded_11_ = false;
#endif
    AppendMovieEntry_ov016_0218e020(data_ov016_0219d1bc, &entry);
    return 1;
}
