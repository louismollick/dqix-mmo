#include <globaldefs.h>
#include <std_library_functions.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

struct Struct_ov009_02189a4c_2;
struct Struct_ov009_02189a4c_3;
extern "C" int func_ov009_0218a420(Struct_ov009_02189a4c_2*, Struct_ov009_02189a4c_3*);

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
struct Struct_020e0424 { unsigned int unknown_0_0_ : 12; unsigned int unknown_1_4_ : 20; };
struct Struct_01ff8b48_27 { int unknown_0_; char* unknown_4_; };
struct Struct_0201099c_3 : Struct_020e0424 { Struct_01ff8b48_27* unknown_4_; char* unknown_8_; };
struct StringTable_0201099c_14 : Struct_0201099c_3 { short unknown_c_; short unknown_e_; int unknown_10_; void* unknown_14_; };
struct Struct_ov009_02189a4c_5 {
    StringTable_0201099c_14 stringList_0_;
    Struct_ov009_02189a4c_2 patternTable_18_;
    void* pWordListFile_24_;
    unsigned short wordListFileSize_28_;
    char unknown_2a_[4];
    unsigned char unknown_2e_, unknown_2f_, unknown_30_, unknown_31_, dollarGlyphIndex_32_;
    unsigned char slashGlyphIndex_33_, atSignGlyphIndex_34_, ampersandGlyphIndex_35_, commaGlyphIndex_36_, crossedCGlyphIndex_37_, apostropheGlyphIndex_38_;
    unsigned char unknown_39_[3];
    inline Struct_ov009_02189a4c_2* inline_ov009_02189a4c_5() { return &patternTable_18_; }
};
struct Struct_ov009_021842a0_2 {
    char unknown_0_[0xfc];
    Struct_ov009_02189a4c_5 bannedWordChecker_fc_;
    char unknown_138_[0xd9c - 0x138];
    unsigned int flags_d9c_;
    char unknown_da0_[3];
    unsigned char gender_da3_;
    char unknown_da4_[0xc];
    char** unknown_db0_;
    char unknown_db4_[4];
};
struct Struct_ov009_02189a4c {
    short start_0_;
    short length_2_;
    unsigned char isNextWordAdjacent_4_;
    unsigned char isOpen_5_;
};
extern const char* data_020f285c;
extern const char* data_020f2858;
extern char data_ov009_0218aca0[];
extern "C" void func_ov009_021847ec(Struct_ov009_02189a4c_5*);
extern "C" int func_ov009_0218a420(Struct_ov009_02189a4c_2*, Struct_ov009_02189a4c_3*);
extern "C" void __clear(void*, unsigned int);
extern "C" Struct_ov009_02186e00* FindFontGlyph_0204254c(int, int);
extern "C" void func_ov009_0218a484(int, char*, char*);
extern "C" int FindFontGlyphIndex_020424e4(int, int);
extern "C" Struct_ov009_02186e00* GetFontGlyph_020425b4(int, int);
extern "C" int func_020426bc(const char*, unsigned char*, int);
extern "C" int func_ov009_0218a4c8(int, int, int, int, int);
extern "C" int func_ov009_0218a518(Struct_ov009_02189a4c_5*, const unsigned char*, const unsigned char*, int, int);

static inline Struct_ov009_02189a4c_3* inline_ov009_02189a4c(const Struct_ov009_02189a4c_2* arg0) { return arg0->pPatterns_4_; }
static inline int inline_ov009_02189a4c_2(const Struct_ov009_02189a4c_2* arg0) { return arg0->header_0_.patternCount_0_0_; }

static inline unsigned int inline_ov009_02189a4c_3(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3) {
    unsigned int var0 = inline_ov009_02189a4c_4(arg2, arg3);
    unsigned int var1 = arg1 * var0;
    return arg0 + var1;
}

// USA: CheckCompanionCreationName_ov009_02189a4c
extern "C" ARM void CheckCompanionCreationName_ov009_02189a4c(Struct_ov009_021842a0_2* menu) {
    int patternIndex;
    Struct_ov009_02189a4c_3* relocatedPattern;
    int patternCount;
    Struct_ov009_02189a4c nameWords[30];
    char normalizedName[512];
    unsigned char nameGlyphs[128];
    unsigned char patternGlyphs[5][64];
    char uppercaseName[64];
    char uppercaseCode[12];
    char letterBuffer[12];
    unsigned int fileSizes[2];
    char* nameText = menu->unknown_db0_[menu->gender_da3_];
    if (!*nameText) return;
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
        func_ov009_021847ec((&menu->bannedWordChecker_fc_));
    fileSizes[0] = 0;
    fileSizes[1] = 0;
    LoadFileIntoMemory(data_020f285c, g_fileScratchSpace, &fileSizes[0]);
    unsigned int wordListOffset = (fileSizes[0] + 511) & ~511;
    LoadFileIntoMemory(data_020f2858, g_fileScratchSpace + wordListOffset, &fileSizes[1]);
    ((StringList*)(&menu->bannedWordChecker_fc_.stringList_0_))->Reset();
    ((StringList::NATData*)((&menu->bannedWordChecker_fc_)))->LoadFromMemory((void*)(g_fileScratchSpace + wordListOffset), fileSizes[1]);
    memset((&menu->bannedWordChecker_fc_.patternTable_18_), 0, 12);
    unsigned char* patternFile = g_fileScratchSpace;
    if (patternFile) {
        memcpy((&menu->bannedWordChecker_fc_.patternTable_18_), g_fileScratchSpace, 4);
        unsigned int headerSize = inline_ov009_02189a4c_4(sizeof(Struct_ov009_02189a4c_4), 4);
        unsigned char* patternFileBytes = g_fileScratchSpace;
        menu->bannedWordChecker_fc_.patternTable_18_.pPatterns_4_ = (Struct_ov009_02189a4c_3*)(patternFileBytes + headerSize);
        unsigned int patternsSize = inline_ov009_02189a4c_3(0, menu->bannedWordChecker_fc_.patternTable_18_.header_0_.patternCount_0_0_, sizeof(Struct_ov009_02189a4c_3), 4);
        menu->bannedWordChecker_fc_.patternTable_18_.pTexts_8_ = (char*)(patternFileBytes + (headerSize + patternsSize));
        unsigned int isRelocated = (&menu->bannedWordChecker_fc_.patternTable_18_)->header_0_.isRelocated_3_7_;
        if (!isRelocated) {
            const Struct_ov009_02189a4c_2* patternTable = &menu->bannedWordChecker_fc_.patternTable_18_;
            relocatedPattern = inline_ov009_02189a4c(patternTable);
            if (relocatedPattern) {
                patternCount = inline_ov009_02189a4c_2(patternTable);
                int (*relocatePattern)(Struct_ov009_02189a4c_2*, Struct_ov009_02189a4c_3*);
                if (patternCount && (relocatePattern = func_ov009_0218a420) != 0) {
                    for (patternIndex = 0; patternIndex < patternCount; ++patternIndex, ++relocatedPattern) func_ov009_0218a420(menu->bannedWordChecker_fc_.inline_ov009_02189a4c_5(), relocatedPattern);
                }
            }
            (&menu->bannedWordChecker_fc_.patternTable_18_)->header_0_.isRelocated_3_7_ = 1;
            ((Struct_ov009_02189a4c_4*)g_fileScratchSpace)->isRelocated_3_7_ = 1;
        }
    }
    (&menu->bannedWordChecker_fc_)->pWordListFile_24_ = 0;
    (&menu->bannedWordChecker_fc_)->wordListFileSize_28_ = 0;
    if (fileSizes[1]) {
        (&menu->bannedWordChecker_fc_)->pWordListFile_24_ = g_fileScratchSpace + wordListOffset;
        (&menu->bannedWordChecker_fc_)->wordListFileSize_28_ = fileSizes[1];
    }
    int isNameRejected;
    int isListedWord;
    {
__clear(uppercaseName, 64);
    char* uppercaseDest = uppercaseName;
    char* nameCursor = nameText;
    for (;;) {
        if (!*nameCursor) break;
        Struct_ov009_02186e00* glyph = FindFontGlyph_0204254c((int)nameCursor, 1);
        __clear(uppercaseCode, 12);
        int codeLength = glyph->codeLength_5_0_;
        char* glyphCode = glyph->pCode_0_;
        if (glyph->isLowercase_5_7_) {
            func_ov009_0218a484((int)(&menu->bannedWordChecker_fc_), glyphCode, uppercaseCode);
            glyphCode = uppercaseCode;
        }
        memcpy(uppercaseDest, glyphCode, codeLength);
        nameCursor += codeLength;
        uppercaseDest += codeLength;
    }
    int uppercaseNameLength = strlen(uppercaseName);
    int listedWordIndex;
    int listedWordCount = ((unsigned int)((StringList*)(&menu->bannedWordChecker_fc_.stringList_0_))->GetNumEntries());
    for (listedWordIndex = 0; listedWordIndex < listedWordCount; ++listedWordIndex) {
        char* listedWord = (char*)((int)((StringList*)(&menu->bannedWordChecker_fc_.stringList_0_))->GetString((short)listedWordIndex));
        if (listedWord && *listedWord) {
            int listedWordLength = strlen(listedWord);
            if (listedWordLength == uppercaseNameLength && strcmp(listedWord, uppercaseName) == 0) { isListedWord = 1; goto exact_done; }
        }
    }
    isListedWord = 0;

    }
exact_done:
    if (isListedWord) {
        isNameRejected = 1;
        goto finished;
    }
    int testedPatternCount;
    Struct_ov009_02189a4c* startWord;
    int startWordCount;
    __clear(nameWords, 180);
    __clear(normalizedName, 512);
    __clear(nameGlyphs, 128);
    {
    int crossedCGlyphIndex;
    int apostropheGlyphIndex;
    unsigned char ampersandGlyphIndex;
    unsigned char atSignGlyphIndex;
    unsigned char slashGlyphIndex;
    unsigned char dollarGlyphIndex;
    dollarGlyphIndex = menu->bannedWordChecker_fc_.dollarGlyphIndex_32_;
    slashGlyphIndex = menu->bannedWordChecker_fc_.slashGlyphIndex_33_;
    atSignGlyphIndex = menu->bannedWordChecker_fc_.atSignGlyphIndex_34_;
    ampersandGlyphIndex = menu->bannedWordChecker_fc_.ampersandGlyphIndex_35_;
    apostropheGlyphIndex = menu->bannedWordChecker_fc_.apostropheGlyphIndex_38_;
    crossedCGlyphIndex = menu->bannedWordChecker_fc_.crossedCGlyphIndex_37_;
    char* normalizedDest = normalizedName;
    for (;;) {
        if (!*nameText) break;
        int glyphIndex = FindFontGlyphIndex_020424e4((int)nameText, 1);
        Struct_ov009_02186e00* fontGlyph = GetFontGlyph_020425b4(glyphIndex, 1);
        if (!fontGlyph) goto fallback_character;
        if (((glyphIndex >= 8 && glyphIndex <= 69) || glyphIndex == 77 || glyphIndex == 83 ||
                      (glyphIndex >= 120 && glyphIndex <= 169) || glyphIndex == dollarGlyphIndex || glyphIndex == atSignGlyphIndex ||
                      glyphIndex == ampersandGlyphIndex || glyphIndex == 107 || glyphIndex == apostropheGlyphIndex)) {
            int typedCodeLength = fontGlyph->codeLength_5_0_;
            if (glyphIndex == 107) fontGlyph = GetFontGlyph_020425b4(slashGlyphIndex, 1);
            __clear(letterBuffer, 12);
            int copyLength = fontGlyph->codeLength_5_0_;
            char* copySource = fontGlyph->pCode_0_;
            if (fontGlyph->isLowercase_5_7_) {
                func_ov009_0218a484((int)(&menu->bannedWordChecker_fc_), copySource, letterBuffer);
                copySource = letterBuffer;
            }
            if (glyphIndex >= 120 && glyphIndex <= 169) {
                int letter = copySource[1];
                if ((letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z')) {
                    if (letter != 's') goto copy_character;
                }
                letter = copySource[2];
                if (letter >= 'a' && letter <= 'z') letter = (char)(letter - 32);
                memset(letterBuffer, 0, 12);
                letterBuffer[0] = letter;
                copySource = letterBuffer;
                copyLength = 1;
            }
        copy_character:
            memcpy(normalizedDest, copySource, copyLength);
            nameText += typedCodeLength;
            normalizedDest += copyLength;
        } else if (glyphIndex == crossedCGlyphIndex) {
            int crossedCCodeLength = fontGlyph->codeLength_5_0_;
            memcpy(normalizedDest, data_ov009_0218aca0, 1);
            nameText += crossedCCodeLength;
            normalizedDest++;
        } else {
        fallback_character:
            int skippedLength = 1;
            if (fontGlyph) {
                skippedLength = fontGlyph->codeLength_5_0_;
                *normalizedDest = ',';
            } else *normalizedDest = ' ';
            nameText += skippedLength;
            ++normalizedDest;
        }
    }
    }
    short testedPatternIndex;
    Struct_ov009_02189a4c_3* pattern;
    int wordCount;
    Struct_ov009_02189a4c* word;
    int var54;
    func_020426bc(normalizedName, nameGlyphs, 1);
    var54 = 0;
    unsigned int nameGlyph;
    Struct_ov009_02189a4c* openWord;
    unsigned char* glyphCursor;
    int glyphPosition;
    int commaGlyphIndex;
    openWord = nameWords;
    commaGlyphIndex = (&menu->bannedWordChecker_fc_)->commaGlyphIndex_36_;
    glyphCursor = nameGlyphs;
    glyphPosition = var54;
    wordCount = var54;
    for (;;) {
        nameGlyph = *glyphCursor;
        if (openWord->isOpen_5_) {
            if (nameGlyph == 0 || nameGlyph == 255 || nameGlyph == commaGlyphIndex) {
                wordCount++;
                openWord->length_2_ = glyphPosition - openWord->start_0_;
                openWord->isNextWordAdjacent_4_ = nameGlyph == 255 ? 1 : 0;
                openWord->isOpen_5_ = 0;
                openWord++;
            }
        } else {
            if (nameGlyph != 0 && nameGlyph < 255 && nameGlyph != commaGlyphIndex) {
                openWord->start_0_ = glyphPosition;
                openWord->isOpen_5_ = 1;
            }
            if (nameGlyph == commaGlyphIndex && wordCount != 0) (nameWords + (wordCount - 1))->isNextWordAdjacent_4_ = 0;
        }
        if (openWord->isOpen_5_ && var54 == 18) {
            wordCount++;
            openWord->length_2_ = glyphPosition - openWord->start_0_ + 1;
            openWord->isNextWordAdjacent_4_ = 1;
            openWord++;
        }
        if (!nameGlyph) break;
        var54++;
        glyphCursor++;
        glyphPosition++;
        if (var54 == 19) var54 = 0;
    }
    int separatorGlyphIndex;
    Struct_ov009_02189a4c* previousWord; previousWord = nameWords;
    separatorGlyphIndex = (&menu->bannedWordChecker_fc_)->commaGlyphIndex_36_;
    for (int i = 0; i < wordCount - 1; ++i, ++previousWord) {
        unsigned char* gapGlyph;
        int gapPosition = previousWord->start_0_ + previousWord->length_2_;
        var54 = previousWord[1].start_0_;
        previousWord->isNextWordAdjacent_4_ = 1;
        gapGlyph = nameGlyphs + gapPosition;
        while (gapPosition < var54) {
            if (separatorGlyphIndex == *gapGlyph) { previousWord->isNextWordAdjacent_4_ = 0; break; }
            ++gapPosition;
            ++gapGlyph;
        }
    }
    int replacedGlyphIndex; replacedGlyphIndex = (signed char)(&menu->bannedWordChecker_fc_)->commaGlyphIndex_36_;
    for (int i = 0; i < 128; ++i) {
        if (replacedGlyphIndex == (signed char)nameGlyphs[i]) ((char*)nameGlyphs)[i] = -1;
    }
    testedPatternCount = (short)menu->bannedWordChecker_fc_.patternTable_18_.header_0_.patternCount_0_0_;
    for (testedPatternIndex = 0; testedPatternIndex < testedPatternCount; ++testedPatternIndex) {
        pattern = (&menu->bannedWordChecker_fc_.patternTable_18_)->pPatterns_4_ + testedPatternIndex;
        startWord = nameWords;
        __clear(patternGlyphs, 320);
        for (int i = 0; i < pattern->wordCount_1e_; ++i) {
            func_020426bc(pattern->pWords_0_[i], patternGlyphs[i], 1);
            pattern->pWords_0_[i] = (char*)patternGlyphs[i];
        }
        startWordCount = wordCount - pattern->wordCount_1e_ + 1;
        for (int i = 0; i < startWordCount; ++i, ++startWord) {
            int isPatternMatched;
            {
                word = startWord;
                unsigned char* nameGlyphBytes = nameGlyphs;
int patternWordCount = pattern->wordCount_1e_;
    int lastPatternWordIndex = patternWordCount - 1;
    for (var54 = 0; var54 < patternWordCount; ++var54, ++word) {
        if (var54 < lastPatternWordIndex && !word->isNextWordAdjacent_4_) { isPatternMatched = 0; goto match_done; }
        int matchType;
        int patternWordLength = pattern->wordLengths_14_[var54];
        int wordLength = word->length_2_;
        int matchPlaceCount = wordLength - patternWordLength + 1;
        matchType = pattern->matchTypes_19_[var54];
        int patternWord = (int)pattern->pWords_0_[var54];
        switch (matchType) {
        case 0:
            if (patternWordLength != wordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a4c8((int)(&menu->bannedWordChecker_fc_), patternWord, (int)(nameGlyphBytes + word->start_0_), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
            break;
        case 3:
            if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a4c8((int)(&menu->bannedWordChecker_fc_), patternWord, (int)(nameGlyphBytes + word->start_0_), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
            break;
        case 2:
            if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a4c8((int)(&menu->bannedWordChecker_fc_), patternWord, (int)(nameGlyphBytes + (word->start_0_ + word->length_2_ - patternWordLength)), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
            break;
        case 1:
            if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a4c8((int)(&menu->bannedWordChecker_fc_), patternWord, (int)(nameGlyphBytes + word->start_0_), patternWordLength, matchPlaceCount)) { isPatternMatched = 0; goto match_done; }
            break;
        case 4:
            if (patternWordLength != wordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a518((&menu->bannedWordChecker_fc_), (unsigned char*)patternWord, nameGlyphBytes + word->start_0_, patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
            break;
        case 7:
            if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a518((&menu->bannedWordChecker_fc_), (unsigned char*)patternWord, nameGlyphBytes + word->start_0_, patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
            break;
        case 6:
            if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a518((&menu->bannedWordChecker_fc_), (unsigned char*)patternWord, nameGlyphBytes + (word->start_0_ + word->length_2_ - patternWordLength), patternWordLength, 1)) { isPatternMatched = 0; goto match_done; }
            break;
        case 5:
            if (wordLength < patternWordLength) { isPatternMatched = 0; goto match_done; }
            if (!func_ov009_0218a518((&menu->bannedWordChecker_fc_), (unsigned char*)patternWord, nameGlyphBytes + word->start_0_, patternWordLength, matchPlaceCount)) { isPatternMatched = 0; goto match_done; }
            break;
        }
    }
    isPatternMatched = 1;

            }
match_done:
            if (isPatternMatched) {
                isNameRejected = 1;
                goto finished;
            }
        }
    }
    isNameRejected = 0;
finished:
    BackgroundLoader::RemoveLockGlobal();
    if (isNameRejected) menu->flags_d9c_ |= 0x400000;
    else menu->flags_d9c_ |= 0x800;
}
