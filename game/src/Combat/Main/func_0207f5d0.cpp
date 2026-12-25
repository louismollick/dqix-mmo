#include <globaldefs.h>

struct Struct_0207f158 {
    int value_0_;
    short textId_4_;
    short x_6_;
    short y_8_;
    short width_a_;
    short height_c_;
    short stringId_e_;
    unsigned short messageParamIndex_10_;
    unsigned char entryType_12_;
    unsigned char unknown_13_;
    unsigned char unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    short offsetX_28_;
    unsigned char flags_2a_;
    unsigned char wrapWidth_2b_;
    unsigned char lineHeight_2c_;
    unsigned char unknown_2d_;
};

struct Struct_0207f158_2 {
    struct Struct_0207f158* unknown_0_;
    short unknown_4_;
    short unknown_6_;
};

// USA: AppendMenuLayoutTextEntry_0207f5d0
extern "C" ARM void AppendMenuLayoutTextEntry_0207f5d0(struct Struct_0207f158_2* textEntries, struct Struct_0207f158* entry) {
    struct Struct_0207f158* var0;
    struct Struct_0207f158* var1;
    short var2;
    var0 = textEntries->unknown_0_;
    if (var0 == NULL) {
        return;
    }
    var2 = textEntries->unknown_4_;
    if (textEntries->unknown_6_ <= var2) {
        return;
    }
    var1 = &var0[var2];
    var1->value_0_ = entry->value_0_;
    var1->textId_4_ = entry->textId_4_;
    var1->x_6_ = entry->x_6_;
    var1->y_8_ = entry->y_8_;
    var1->width_a_ = entry->width_a_;
    var1->height_c_ = entry->height_c_;
    var1->stringId_e_ = entry->stringId_e_;
    var1->messageParamIndex_10_ = entry->messageParamIndex_10_;
    var1->entryType_12_ = entry->entryType_12_;
    var1->unknown_13_ = entry->unknown_13_;
    var1->unknown_14_ = entry->unknown_14_;
    var1->unknown_18_ = entry->unknown_18_;
    var1->unknown_1c_ = entry->unknown_1c_;
    var1->unknown_20_ = entry->unknown_20_;
    var1->unknown_24_ = entry->unknown_24_;
    var1->offsetX_28_ = entry->offsetX_28_;
    var1->flags_2a_ = entry->flags_2a_;
    var1->wrapWidth_2b_ = entry->wrapWidth_2b_;
    var1->lineHeight_2c_ = entry->lineHeight_2c_;
    var1->unknown_2d_ = entry->unknown_2d_;
    textEntries->unknown_4_++;
}
