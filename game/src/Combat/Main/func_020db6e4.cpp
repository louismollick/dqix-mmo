#include <globaldefs.h>
extern "C" int GetScreenOAMBuffer_020db2dc(int,int);
struct Struct_020db6e4 {
 unsigned int words01_0_;
 union { unsigned short unknown_0_; struct { unsigned short unknown_0_0_:10; unsigned short unknown_1_2_:2; unsigned short unknown_1_4_:4; } unknown1_0_; } word2_4_;
 unsigned short unknown_6_;
};
// USA: DrawLoadingIndicatorBackdrop_020db6e4
extern "C" ARM void DrawLoadingIndicatorBackdrop_020db6e4(unsigned char* indicatorBytes, unsigned short characterIndex) {
 Struct_020db6e4* oamEntries=(Struct_020db6e4*)GetScreenOAMBuffer_020db2dc((int)indicatorBytes,indicatorBytes[0x3c]);
 characterIndex|=0xf800;
 for(int i=0;i<3;++i) {
  for(int j=0;j<4;++j) {
   int entryIndex=j+i*4+0x10;
   oamEntries[entryIndex].words01_0_=0xc0000000|((i<<6)&0xff)|((unsigned)(j<<29)>>7);
   oamEntries[entryIndex].word2_4_.unknown_0_=characterIndex;
   oamEntries[entryIndex].word2_4_.unknown1_0_.unknown_1_2_=2;
  }
 }
}
