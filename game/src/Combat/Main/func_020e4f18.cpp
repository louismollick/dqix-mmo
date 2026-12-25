#include <globaldefs.h>
#include "std_library_functions.h"
struct NounGrammar_020e4f18_2 { unsigned int singularIndefiniteArticle_0_0_:6, pluralIndefiniteArticle_0_6_:6, singularDefiniteArticle_1_4_:6, pluralDefiniteArticle_2_2_:6, gender_3_0_:2, isPluralOnly_3_2_:1, isProperName_3_3_:1, hasInitialVowelSound_3_4_:1, unknown_3_5_:2, unknown_3_7_:1; };
struct Noun_020e4f18 { char* pSingularText_0_; char* pPluralText_4_; NounGrammar_020e4f18_2 grammar_8_; };
// USA: CopyNoun_020e4f18
extern "C" ARM void CopyNoun_020e4f18(Noun_020e4f18* source, Noun_020e4f18* noun, int copyMask) {
    if (!source || !noun) return;
    if (copyMask & 1) {
        char* pluralText = noun->pPluralText_4_;
        sprintf(noun->pSingularText_0_, source->pSingularText_0_);
        sprintf(pluralText, source->pPluralText_4_);
    }
    if (copyMask & 2) {
        noun->grammar_8_.singularIndefiniteArticle_0_0_ = source->grammar_8_.singularIndefiniteArticle_0_0_;
        noun->grammar_8_.pluralIndefiniteArticle_0_6_ = source->grammar_8_.pluralIndefiniteArticle_0_6_;
        noun->grammar_8_.singularDefiniteArticle_1_4_ = source->grammar_8_.singularDefiniteArticle_1_4_;
        noun->grammar_8_.pluralDefiniteArticle_2_2_ = source->grammar_8_.pluralDefiniteArticle_2_2_;
    }
    noun->grammar_8_.gender_3_0_ = source->grammar_8_.gender_3_0_;
    noun->grammar_8_.isPluralOnly_3_2_ = source->grammar_8_.isPluralOnly_3_2_;
    noun->grammar_8_.isProperName_3_3_ = source->grammar_8_.isProperName_3_3_;
    noun->grammar_8_.hasInitialVowelSound_3_4_ = source->grammar_8_.hasInitialVowelSound_3_4_;
    noun->grammar_8_.unknown_3_7_ = source->grammar_8_.unknown_3_7_;
}
