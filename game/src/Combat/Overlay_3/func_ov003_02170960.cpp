#if !defined(jpn)
#include <globaldefs.h>
#include "Combat/Main/BattleList.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void func_02042764(unsigned char* arg0, char* arg1, int arg2);

struct Noun_020e4b34 { int pSingularText_0_; int pPluralText_4_; unsigned int grammar_8_; };
extern "C" void SetNoun_020e4b34(Noun_020e4b34* noun, void* singularText, int pluralText, unsigned int singularIndefiniteArticle,
    unsigned char pluralIndefiniteArticle, unsigned char singularDefiniteArticle, unsigned char pluralDefiniteArticle, unsigned char gender,
    unsigned char isPluralOnly, unsigned char isProperName, unsigned char hasInitialVowelSound, unsigned char isInitialVowelFromText);


struct Struct_0201099c_3;

extern "C" void StartMessage_0204500c(void*, int, int, int);

struct Struct_ov003_02170960 {
    char unknown_0_[0xc];
    unsigned int unknown_c_0_ : 4;
    unsigned int unknown_c_4_ : 28;
    char unknown_10_[0x1e];
    unsigned char unknown_2e_0_ : 1;
};

struct Struct_ov003_02170960_2 { char unknown_0_[0xd8]; struct Struct_0201099c_3* unknown_d8_; };

// USA: func_ov003_02170960
extern "C" ARM void func_ov003_02170960(struct Struct_ov003_02170960_2* arg0, int arg1, struct Struct_ov003_02170960* arg2) {
    int var0 = GetMessageWindow_020421a0();
    ClearMessageParams_02046380();

    Noun_020e4b34 var1;
    Noun_020e4b34 var2;
    char var3[0x30];
    __clear(var3, 0x30);

    if (arg2 != 0) {
        func_02042764((unsigned char*)arg2, var3, 1);

        SetNoun_020e4b34(&var1, var3, 0, 0, 0, 0, 0, arg2->unknown_2e_0_, 0, 1, 0, 1);
        *(void**)(var0 + 0x10) = &var1;

        int var4 = ((int)GetGameString((eGameString)(arg2->unknown_c_0_)));

        SetNoun_020e4b34(&var2, (void*)var4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        *(void**)(var0 + 0x28) = &var2;
    }

    int var5 = ((int)((StringList*)(arg0->unknown_d8_))->GetString((short)arg1));
    StartMessage_0204500c((void*)var0, var5, 0, 0xe3);

    *(unsigned char*)(var0 + 0x1000 + 0x9b2) = 1;
    *(int*)(var0 + 0x99c) = 2;
}
#endif
