#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_020e4b34_2 {
    unsigned int singularIndefiniteArticle_0_0_ : 6;
    unsigned int pluralIndefiniteArticle_0_6_ : 6;
    unsigned int singularDefiniteArticle_1_4_ : 6;
    unsigned int pluralDefiniteArticle_2_2_ : 6;
    unsigned int gender_3_0_ : 2;
    unsigned int unknown_3_2_ : 1;
    unsigned int isProperName_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int isInitialVowelFromText_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
};

struct Noun_020e4b34 {
    int pSingularText_0_;
    int pPluralText_4_;
    union {
        unsigned int unknown_0_;
        Struct_020e4b34_2 unknown1_0_;
    } grammar_8_;
};

// USA: SetNoun_020e4b34
extern "C" ARM void SetNoun_020e4b34(Noun_020e4b34* noun, int singularText, int pluralText, unsigned int singularIndefiniteArticle,
        unsigned char pluralIndefiniteArticle, unsigned char singularDefiniteArticle, unsigned char pluralDefiniteArticle, unsigned char gender,
        unsigned char isPluralOnly, unsigned char isProperName, unsigned char hasInitialVowelSound, unsigned char isInitialVowelFromText) {
    memset(noun, 0, 0xc);
    noun->pSingularText_0_ = singularText;
    noun->pPluralText_4_ = pluralText;
    noun->grammar_8_.unknown1_0_.singularIndefiniteArticle_0_0_ = singularIndefiniteArticle;
    noun->grammar_8_.unknown1_0_.pluralIndefiniteArticle_0_6_ = pluralIndefiniteArticle;
    noun->grammar_8_.unknown1_0_.singularDefiniteArticle_1_4_ = singularDefiniteArticle;
    noun->grammar_8_.unknown1_0_.pluralDefiniteArticle_2_2_ = pluralDefiniteArticle;
    noun->grammar_8_.unknown1_0_.gender_3_0_ = gender;
    noun->grammar_8_.unknown1_0_.unknown_3_2_ = isPluralOnly;
    noun->grammar_8_.unknown1_0_.isProperName_3_3_ = isProperName;
    noun->grammar_8_.unknown1_0_.unknown_3_4_ = hasInitialVowelSound;
    noun->grammar_8_.unknown1_0_.isInitialVowelFromText_3_6_ = isInitialVowelFromText;
}
