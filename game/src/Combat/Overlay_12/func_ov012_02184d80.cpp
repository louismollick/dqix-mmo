#include <globaldefs.h>
#include <std_library_functions.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "Filesystem/FileIO.h"

struct Struct_ov009_02189a4c_2;
struct Struct_ov009_02189a4c_3;
extern "C" int func_ov012_0218558c(Struct_ov009_02189a4c_2*, Struct_ov009_02189a4c_3*);

struct Struct_ov009_02189a4c_3 {
    char* pWords_0_[5];
    signed char wordLengths_14_[5];
    unsigned char matchTypes_19_[5];
    unsigned char wordCount_1e_;
    char unknown_1f_;
};
struct Struct_ov009_02189a4c_4 {
    unsigned int patternCount_0_0_ : 12;
    unsigned int unknown_1_4_ : 19;
    unsigned int isRelocated_3_7_ : 1;
};
static inline unsigned int inline_ov009_02189a4c_4(unsigned int arg0, unsigned int arg1) {
    unsigned int var0 = arg1 - 1;
    return (arg0 + var0) & ~var0;
}
struct Struct_ov009_02189a4c_2 {
    Struct_ov009_02189a4c_4 header_0_;
    Struct_ov009_02189a4c_3* pPatterns_4_;
    char* pTexts_8_;
};
struct Struct_ov009_02186e00 {
    char* pCode_0_;
    signed char width_4_;
    signed char codeLength_5_0_ : 6;
    signed char unknown_5_6_ : 1;
    signed char isLowercase_5_7_ : 1;
    char unknown_6_[2];
};
struct Struct_ov012_02184d80 {
    char unknown_0_[0x18];
    Struct_ov009_02189a4c_2 patternTable_18_;
    void* pWordListFile_24_;
    unsigned short wordListFileSize_28_;
    char unknown_2a_[4];
    unsigned char unknown_2e_, unknown_2f_, unknown_30_, unknown_31_, dollarGlyphIndex_32_;
    unsigned char slashGlyphIndex_33_, atSignGlyphIndex_34_, ampersandGlyphIndex_35_, commaGlyphIndex_36_, crossedCGlyphIndex_37_, apostropheGlyphIndex_38_;
    unsigned char unknown_39_[3];
    inline Struct_ov009_02189a4c_2* inline_ov012_02184d80() { return &patternTable_18_; }
};
struct Struct_ov009_02189a4c {
    short start_0_;
    short length_2_;
    unsigned char isNextWordAdjacent_4_;
    unsigned char isOpen_5_;
};
struct Struct_ov012_02184d80_2 {
    unsigned int patternFileSize_0_;
    char unknown_4_[64];
    char unknown_44_[12];
    char letterBuffer_50_[12];
};
extern const char* data_020f285c;
extern char gCentSignReplacementText_ov012_0218b220[];
extern "C" void __clear(void*, unsigned int);
extern "C" void func_ov012_021855f0(void*, char*, char*);
extern "C" int FindFontGlyphIndex_020424e4(int, int);
extern "C" Struct_ov009_02186e00* GetFontGlyph_020425b4(int, int);
extern "C" int func_020426bc(const char*, unsigned char*, int);
extern "C" int func_ov012_02185634(void*, void*, int, int, int);
extern "C" int func_ov012_02185684(void*, unsigned char*, unsigned char*, int, int);

static inline Struct_ov009_02189a4c_3* inline_ov009_02189a4c(const Struct_ov009_02189a4c_2* arg0) { return arg0->pPatterns_4_; }
static inline int inline_ov009_02189a4c_2(const Struct_ov009_02189a4c_2* arg0) { return arg0->header_0_.patternCount_0_0_; }

static inline unsigned int inline_ov009_02189a4c_3(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3) {
    unsigned int var0 = inline_ov009_02189a4c_4(arg2, arg3);
    unsigned int var1 = arg1 * var0;
    return arg0 + var1;
}

// USA: HasBannedWord_ov012_02184d80
extern "C" ARM int HasBannedWord_ov012_02184d80(Struct_ov012_02184d80* bannedWordChecker, char* text, char* normalizedDest) {
    int lastPatternWordIndex;
    int patternWordCount;
    unsigned char dollarGlyphIndex;
    unsigned char slashGlyphIndex;
    unsigned char atSignGlyphIndex;
    unsigned char ampersandGlyphIndex;
    int apostropheGlyphIndex;
    int crossedCGlyphIndex;
    int startWordCount;
    Struct_ov009_02189a4c* startWord;
    int testedPatternCount;
    int patternIndex;
    Struct_ov009_02189a4c_3* relocatedPattern;
    int patternCount;
    unsigned char patternGlyphs[5][64];
    unsigned char textGlyphs[128];
    char normalizedText[512];
    Struct_ov009_02189a4c textWords[30];
    Struct_ov012_02184d80_2 var18;
    unsigned short var19 = 0;
    var18.patternFileSize_0_ = 0;
    LoadFileIntoMemory(data_020f285c, g_fileScratchSpace, &var18.patternFileSize_0_);
    memset(&bannedWordChecker->patternTable_18_, 0, 12);
    unsigned char* patternFile = g_fileScratchSpace;
    if (patternFile) {
        memcpy(&bannedWordChecker->patternTable_18_, g_fileScratchSpace, 4);
        unsigned int headerSize = inline_ov009_02189a4c_4(sizeof(Struct_ov009_02189a4c_4), 4);
        unsigned char* patternFileBytes = g_fileScratchSpace;
        bannedWordChecker->patternTable_18_.pPatterns_4_ = (Struct_ov009_02189a4c_3*)(patternFileBytes + headerSize);
        unsigned int patternsSize = inline_ov009_02189a4c_3(0, bannedWordChecker->patternTable_18_.header_0_.patternCount_0_0_, sizeof(Struct_ov009_02189a4c_3), 4);
        bannedWordChecker->patternTable_18_.pTexts_8_ = (char*)(patternFileBytes + (headerSize + patternsSize));
        unsigned int isRelocated = bannedWordChecker->patternTable_18_.header_0_.isRelocated_3_7_;
        if (!isRelocated) {
            const Struct_ov009_02189a4c_2* patternTable = &bannedWordChecker->patternTable_18_;
            relocatedPattern = inline_ov009_02189a4c(patternTable);
            if (relocatedPattern) {
                patternCount = inline_ov009_02189a4c_2(patternTable);
                int (*relocatePattern)(Struct_ov009_02189a4c_2*, Struct_ov009_02189a4c_3*);
                if (patternCount && (relocatePattern = func_ov012_0218558c) != 0) {
                    for (patternIndex = 0; patternIndex < patternCount; ++patternIndex, ++relocatedPattern) func_ov012_0218558c(bannedWordChecker->inline_ov012_02184d80(), relocatedPattern);
                }
            }
            bannedWordChecker->patternTable_18_.header_0_.isRelocated_3_7_ = 1;
            ((Struct_ov009_02189a4c_4*)g_fileScratchSpace)->isRelocated_3_7_ = 1;
        }
    }
    bannedWordChecker->pWordListFile_24_ = 0;
    bannedWordChecker->wordListFileSize_28_ = 0;
    if (var19) {
        bannedWordChecker->pWordListFile_24_ = g_fileScratchSpace + var19;
        bannedWordChecker->wordListFileSize_28_ = var19;
    }
    __clear(textWords, 180);
    __clear(normalizedText, 512);
    __clear(textGlyphs, 128);
    {
    dollarGlyphIndex = bannedWordChecker->dollarGlyphIndex_32_;
    slashGlyphIndex = bannedWordChecker->slashGlyphIndex_33_;
    atSignGlyphIndex = bannedWordChecker->atSignGlyphIndex_34_;
    ampersandGlyphIndex = bannedWordChecker->ampersandGlyphIndex_35_;
    apostropheGlyphIndex = bannedWordChecker->apostropheGlyphIndex_38_;
    crossedCGlyphIndex = bannedWordChecker->crossedCGlyphIndex_37_;
    normalizedDest = normalizedText;
    for (;;) {
        if (!*text) break;
        Struct_ov009_02186e00* fontGlyph;
        int glyphIndex = FindFontGlyphIndex_020424e4((int)text, 1);
        fontGlyph = GetFontGlyph_020425b4(glyphIndex, 1);
        if (!fontGlyph) goto fallback_character;
        if (((glyphIndex >= 8 && glyphIndex <= 69) || glyphIndex == 77 || glyphIndex == 83 ||
                      (glyphIndex >= 120 && glyphIndex <= 169) || glyphIndex == dollarGlyphIndex || glyphIndex == atSignGlyphIndex ||
                      glyphIndex == ampersandGlyphIndex || glyphIndex == 107 || glyphIndex == apostropheGlyphIndex)) {
            int typedCodeLength = fontGlyph->codeLength_5_0_;
            if (glyphIndex == 107) fontGlyph = GetFontGlyph_020425b4(slashGlyphIndex, 1);
            __clear(var18.letterBuffer_50_, 12);
            int copyLength = fontGlyph->codeLength_5_0_;
            char* copySource = fontGlyph->pCode_0_;
            if (fontGlyph->isLowercase_5_7_) {
                func_ov012_021855f0(bannedWordChecker, copySource, var18.letterBuffer_50_);
                copySource = var18.letterBuffer_50_;
            }
            if (glyphIndex >= 120 && glyphIndex <= 169) {
                int letter = copySource[1];
                if ((letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z')) {
                    if (letter != 's') goto copy_character;
                }
                letter = copySource[2];
                if (letter >= 'a' && letter <= 'z') letter = (char)(letter - 32);
                memset(var18.letterBuffer_50_, 0, 12);
                var18.letterBuffer_50_[0] = letter;
                copySource = var18.letterBuffer_50_;
                copyLength = 1;
            }
        copy_character:
            memcpy(normalizedDest, copySource, copyLength);
            text += typedCodeLength;
            normalizedDest += copyLength;
        } else if (glyphIndex == crossedCGlyphIndex) {
            int crossedCCodeLength = fontGlyph->codeLength_5_0_;
            memcpy(normalizedDest, gCentSignReplacementText_ov012_0218b220, 1);
            text += crossedCCodeLength;
            normalizedDest++;
        } else {
        fallback_character:
            int skippedLength = 1;
            if (fontGlyph) {
                skippedLength = fontGlyph->codeLength_5_0_;
                *normalizedDest = ',';
            } else *normalizedDest = ' ';
            text += skippedLength;
            ++normalizedDest;
        }
    }
    }
    int gapPosition;
    int startWordIndex;
    int convertedWordIndex;
    int textGlyphPosition;
    unsigned char* gapGlyph;
    int nextWordStart;
    int previousWordIndex;
    int replacedGlyphIndex;
    Struct_ov009_02189a4c* previousWord;
    int separatorGlyphIndex;
    int commaGlyphIndex;
    int glyphPosition;
    unsigned char* glyphCursor;
    Struct_ov009_02189a4c* openWord;
    int var49;
    Struct_ov009_02189a4c* word;
    Struct_ov009_02189a4c_3* pattern;
    short testedPatternIndex;
    int wordCount;
    unsigned int textGlyph;
    func_020426bc(normalizedText, textGlyphs, 1);
    var49 = 0;
    openWord = textWords;
    commaGlyphIndex = bannedWordChecker->commaGlyphIndex_36_;
    glyphCursor = textGlyphs;
    glyphPosition = var49;
    wordCount = var49;
    for (;;) {
        textGlyph = *glyphCursor;
        if (openWord->isOpen_5_) {
            if (textGlyph == 0 || textGlyph == 255 || textGlyph == commaGlyphIndex) {
                wordCount++;
                openWord->length_2_ = glyphPosition - openWord->start_0_;
                openWord->isNextWordAdjacent_4_ = textGlyph == 255 ? 1 : 0;
                openWord->isOpen_5_ = 0;
                openWord++;
            }
        } else {
            if (textGlyph != 0 && textGlyph < 255 && textGlyph != commaGlyphIndex) {
                openWord->start_0_ = glyphPosition;
                openWord->isOpen_5_ = 1;
            }
            if (textGlyph == commaGlyphIndex && wordCount != 0) (textWords + (wordCount - 1))->isNextWordAdjacent_4_ = 0;
        }
        if (openWord->isOpen_5_ && var49 == 18) {
            wordCount++;
            openWord->length_2_ = glyphPosition - openWord->start_0_ + 1;
            openWord->isNextWordAdjacent_4_ = 1;
            openWord++;
        }
        if (!textGlyph) break;
        var49++;
        glyphCursor++;
        glyphPosition++;
        if (var49 == 19) var49 = 0;
    }
    previousWord = textWords;
    separatorGlyphIndex = bannedWordChecker->commaGlyphIndex_36_;
    for (previousWordIndex = 0; previousWordIndex < wordCount - 1; ++previousWordIndex, ++previousWord) {
        gapPosition = previousWord->start_0_ + previousWord->length_2_;
        nextWordStart = previousWord[1].start_0_;
        previousWord->isNextWordAdjacent_4_ = 1;
        gapGlyph = textGlyphs + gapPosition;
        while (gapPosition < nextWordStart) {
            if (separatorGlyphIndex == *gapGlyph) { previousWord->isNextWordAdjacent_4_ = 0; break; }
            ++gapPosition;
            ++gapGlyph;
        }
    }
    replacedGlyphIndex = (signed char)bannedWordChecker->commaGlyphIndex_36_;
    for (textGlyphPosition = 0; textGlyphPosition < 128; ++textGlyphPosition) {
        if (replacedGlyphIndex == (signed char)textGlyphs[textGlyphPosition]) ((char*)textGlyphs)[textGlyphPosition] = -1;
    }
    testedPatternCount = (short)bannedWordChecker->patternTable_18_.header_0_.patternCount_0_0_;
    for (testedPatternIndex = 0; testedPatternIndex < testedPatternCount; ++testedPatternIndex) {
        pattern = bannedWordChecker->patternTable_18_.pPatterns_4_ + testedPatternIndex;
        startWord = textWords;
        __clear(patternGlyphs, 320);
        for (convertedWordIndex = 0; convertedWordIndex < pattern->wordCount_1e_; ++convertedWordIndex) {
            func_020426bc(pattern->pWords_0_[convertedWordIndex], patternGlyphs[convertedWordIndex], 1);
            pattern->pWords_0_[convertedWordIndex] = (char*)patternGlyphs[convertedWordIndex];
        }
        startWordCount = wordCount - pattern->wordCount_1e_ + 1;
        for (startWordIndex = 0; startWordIndex < startWordCount; ++startWordIndex, ++startWord) {
            int isPatternMatched;
            {
                word = startWord;
                unsigned char* textGlyphBytes = textGlyphs;
                patternWordCount = pattern->wordCount_1e_;
                lastPatternWordIndex = patternWordCount - 1;
                for (var49 = 0; var49 < patternWordCount; ++var49, ++word) {
                    if (var49 < lastPatternWordIndex && !word->isNextWordAdjacent_4_) { isPatternMatched = 0; goto match_done; }
                    int matchType;
                    int patternWordLength = pattern->wordLengths_14_[var49];
                    int wordLength = word->length_2_;
                    int matchPlaceCount = wordLength - patternWordLength + 1;
                    matchType = pattern->matchTypes_19_[var49];
                    int patternWord = (int)pattern->pWords_0_[var49];
                    switch (matchType) {
                    case 0:
                        if (patternWordLength != wordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185634(bannedWordChecker, (void*)patternWord, (int)(textGlyphBytes + word->start_0_), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 3:
                        if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185634(bannedWordChecker, (void*)patternWord, (int)(textGlyphBytes + word->start_0_), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 2:
                        if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185634(bannedWordChecker, (void*)patternWord, (int)(textGlyphBytes + (word->start_0_ + word->length_2_ - patternWordLength)), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 1:
                        if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185634(bannedWordChecker, (void*)patternWord, (int)(textGlyphBytes + word->start_0_), patternWordLength, matchPlaceCount)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 4:
                        if (patternWordLength != wordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185684(bannedWordChecker, (unsigned char*)patternWord, textGlyphBytes + word->start_0_, patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 7:
                        if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185684(bannedWordChecker, (unsigned char*)patternWord, textGlyphBytes + word->start_0_, patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 6:
                        if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185684(bannedWordChecker, (unsigned char*)patternWord, textGlyphBytes + (word->start_0_ + word->length_2_ - patternWordLength), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
                        break;
                    case 5:
                        if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
                        if (!func_ov012_02185684(bannedWordChecker, (unsigned char*)patternWord, textGlyphBytes + word->start_0_, patternWordLength, matchPlaceCount)) { isPatternMatched = 0; goto match_done; }
                        break;
                    }
                }
                isPatternMatched = 1;
            }
match_done:
            if (isPatternMatched) {
                return 1;
            }
        }
    }
    return 0;
}
