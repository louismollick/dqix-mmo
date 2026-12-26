# Build only the headless interpreter from a local DeSmuME 0.9.11 source release.
CXXFLAGS = -O2 -fpermissive -w -fno-strict-aliasing -fwrapv -std=gnu++11 -I/tmp/src \
  -DHAVE_LIBZ -DHOST_LINUX -DHOST_64 -DFAKE_MIC -DNDEBUG -DSVN_REV=0 -DSVN_REV_STR=\"0\" \
  $(shell pkg-config --cflags glib-2.0)
sources = $(wildcard /tmp/src/*.cpp /tmp/src/addons/*.cpp /tmp/src/utils/*.cpp /tmp/src/utils/decrypt/*.cpp \
  /tmp/src/utils/libfat/*.cpp /tmp/src/utils/tinyxml/*.cpp /tmp/src/metaspu/metaspu.cpp)
exclude = /tmp/src/arm_jit.cpp /tmp/src/aggdraw.cpp /tmp/src/ctrlssdl.cpp /tmp/src/desmume_config.cpp \
  /tmp/src/commandline.cpp /tmp/src/sndsdl.cpp /tmp/src/lua-engine.cpp /tmp/src/GPU_osd.cpp \
  /tmp/src/fs-windows.cpp /tmp/src/mic_%.cpp /tmp/src/OGL%.cpp

objects = $(patsubst /tmp/src/%.cpp,%.o,$(filter-out $(exclude),$(sources)))
runner: $(objects) ConvertUTF.o main.o
	g++ -o $@ $^ -lz -pthread $(shell pkg-config --libs glib-2.0)
$(objects): %.o: /tmp/src/%.cpp
	@mkdir -p $(@D)
	g++ $(CXXFLAGS) -c $< -o $@
ConvertUTF.o: /tmp/src/utils/ConvertUTF.c
	gcc -O2 -c $< -o $@
main.o: /reference/main.cpp
	g++ $(CXXFLAGS) -c $< -o $@
