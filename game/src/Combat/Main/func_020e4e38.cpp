#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_020e4e38_2 {
    unsigned int singularIndefiniteArticle_0_0_ : 6;
    unsigned int pluralIndefiniteArticle_0_6_ : 6;
    unsigned int singularDefiniteArticle_1_4_ : 6;
    unsigned int pluralDefiniteArticle_2_2_ : 6;
    unsigned int gender_3_0_ : 2;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int unknown_3_5_ : 3;
};

struct Struct_020e4e38 {
    void* pName_0_;
    char unknown_4_[0x30];
    void* pPluralText_34_;
    struct Struct_020e4e38_2 grammar_38_;
};

extern "C" void SetNoun_020e4b34(void* noun, void* singularText, void* pluralText,
    int singularIndefiniteArticle, int pluralIndefiniteArticle, int singularDefiniteArticle, int pluralDefiniteArticle, int gender, int isPluralOnly, int isProperName, int hasInitialVowelSound, int isInitialVowelFromText);

// USA: SetActionNoun_020e4e38
extern "C" ARM void SetActionNoun_020e4e38(void* noun, struct Struct_020e4e38* actionData) {
    memset(noun, 0, 0xc);
    if (actionData != NULL) {
        SetNoun_020e4b34(noun, actionData->pName_0_, actionData->pPluralText_34_,
            (unsigned char)actionData->grammar_38_.singularIndefiniteArticle_0_0_, (unsigned char)actionData->grammar_38_.pluralIndefiniteArticle_0_6_,
            (unsigned char)actionData->grammar_38_.singularDefiniteArticle_1_4_, (unsigned char)actionData->grammar_38_.pluralDefiniteArticle_2_2_,
            (unsigned char)actionData->grammar_38_.gender_3_0_, (unsigned char)actionData->grammar_38_.unknown_3_2_,
            (unsigned char)actionData->grammar_38_.unknown_3_3_, (unsigned char)actionData->grammar_38_.unknown_3_4_, 0);
    }
}
