#include <globaldefs.h>

struct Struct_0200dad4_2 {
    char* pFunctionStart_0_;
    unsigned long sizeAndInlineFlag_4_;
    char* pUnwindData_8_;
};

struct Struct_0200dad4 {
    char* pFunctionStart_0_;
    char* pUnwindData_4_;
    char* pAction_8_;
    Struct_0200dad4_2* pUnwindTableStart_c_;
    Struct_0200dad4_2* pUnwindTableEnd_10_;
    int unknown_14_;
};

extern "C" int func_0200f29c(Struct_0200dad4* arg0, char* arg1);
extern "C" Struct_0200dad4_2* func_0200da70(Struct_0200dad4_2* arg0, unsigned long arg1,
                                           char* arg2);
extern "C" char* func_0200f2bc(char* arg0);
extern "C" char* ReadUnsignedVariableLengthInt_0200d9e4(char* encodedValue, unsigned long* decodedValue);

// USA: FindUnwindInfo_0200dad4
extern "C" ARM void FindUnwindInfo_0200dad4(char* codeAddress, Struct_0200dad4* unwindInfo) {
    Struct_0200dad4_2* entry;
    char* rangeBytes;
    unsigned long codeOffset;
    unsigned long rangeOffset;
    unsigned long gapSize;
    unsigned long rangeSize;
    unsigned long actionOffset;

    unwindInfo->pUnwindData_4_ = 0;
    unwindInfo->pAction_8_ = 0;

    if (!func_0200f29c(unwindInfo, codeAddress))
        return;

    if (!(entry = func_0200da70(unwindInfo->pUnwindTableStart_c_,
                                         unwindInfo->pUnwindTableEnd_10_ - unwindInfo->pUnwindTableStart_c_, codeAddress)))
        return;

    if ((entry->sizeAndInlineFlag_4_ & 1) != 0)
        unwindInfo->pUnwindData_4_ = (char*)&entry->pUnwindData_8_;
    else
        unwindInfo->pUnwindData_4_ = entry->pUnwindData_8_;

    unwindInfo->pFunctionStart_0_ = entry->pFunctionStart_0_;
    codeOffset = codeAddress - entry->pFunctionStart_0_;

    rangeBytes = func_0200f2bc(unwindInfo->pUnwindData_4_);

    for (rangeOffset = 0;;) {
        rangeBytes = ReadUnsignedVariableLengthInt_0200d9e4(rangeBytes, &gapSize);
        if (gapSize == 0)
            return;
        rangeBytes = ReadUnsignedVariableLengthInt_0200d9e4(rangeBytes, &rangeSize);
        rangeBytes = ReadUnsignedVariableLengthInt_0200d9e4(rangeBytes, &actionOffset);
        rangeOffset += gapSize;
        if (codeOffset < rangeOffset)
            return;
        rangeOffset += rangeSize;
        if (codeOffset <= rangeOffset)
            break;
    }

    unwindInfo->pAction_8_ = unwindInfo->pUnwindData_4_ + actionOffset;
}
