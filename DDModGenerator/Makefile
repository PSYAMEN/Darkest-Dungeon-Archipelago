CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++23
LDFLAGS = -LAPCpp/build -Wl,-rpath,'$$ORIGIN/APCpp/build'
LDLIBS = -lAPCpp -pthread

TARGET = main
APLIB = APCpp/build/libAPCpp.so
SOURCES = src/main.cpp src/ModGenerator.cpp src/SaveModifier.cpp src/Client.cpp src/LocationMaps.cpp src/ItemMaps.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = src/ModGenerator.hpp src/SaveModifier.hpp src/Client.hpp APCpp/Archipelago.h

# Distribution folders
LINUX_DIST = dist-linux
WIN_DIST = dist-win

# Windows cross-compilation (MinGW-w64)
WIN_HOST = x86_64-w64-mingw32
WIN_CXX = $(WIN_HOST)-g++
WIN_BUILD = APCpp/build-win
WIN_APLIB = $(WIN_BUILD)/libAPCpp.dll.a

all: $(TARGET)

$(TARGET): $(OBJECTS) $(APLIB)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS) $(LDFLAGS) $(LDLIBS)

$(APLIB):
	cmake -S APCpp -B APCpp/build
	cmake --build APCpp/build --target APCpp -j

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# "make linux" puts the program and its libraries in dist-linux/
linux: $(OBJECTS) $(APLIB)
	rm -rf $(LINUX_DIST)
	mkdir -p $(LINUX_DIST)/lib
	cp $(APLIB) $(LINUX_DIST)/lib/
	$(CXX) $(CXXFLAGS) -o $(LINUX_DIST)/main $(OBJECTS) -LAPCpp/build $(LDLIBS) \
		-Wl,--disable-new-dtags,-rpath,'$$ORIGIN/lib'
	ldd $(LINUX_DIST)/main | awk '$$3 ~ /^\// {print $$3}' \
		| grep -vE '/(ld-linux[^/]*|libAPCpp|libc|libm|libpthread|libdl|librt|libresolv)\.so' \
		| xargs -I{} cp -L {} $(LINUX_DIST)/lib/
	cp -r base localization $(LINUX_DIST)/

# "make windows" puts everything a player needs in dist-win/
windows: $(WIN_APLIB)
	mkdir -p $(WIN_DIST)
	$(WIN_CXX) $(CXXFLAGS) -O2 -static -o $(WIN_DIST)/main.exe $(SOURCES) $(WIN_APLIB)
	cp $(WIN_BUILD)/libAPCpp.dll $(WIN_DIST)/
	cp -r base localization $(WIN_DIST)/

$(WIN_APLIB):
	mkdir -p $(WIN_BUILD)/casefix
	ln -sf "$$($(WIN_CXX) -print-file-name=libcrypt32.a)" $(WIN_BUILD)/casefix/libCrypt32.a
	cmake -S APCpp -B $(WIN_BUILD) \
		-DCMAKE_SYSTEM_NAME=Windows \
		-DCMAKE_BUILD_TYPE=Release \
		-DCMAKE_C_COMPILER=$(WIN_HOST)-gcc \
		-DCMAKE_CXX_COMPILER=$(WIN_CXX) \
		-DCMAKE_RC_COMPILER=$(WIN_HOST)-windres \
		-DCMAKE_SHARED_LINKER_FLAGS="-L$(CURDIR)/$(WIN_BUILD)/casefix -Wl,--exclude-libs=libgcc_eh.a:libgcc.a:libstdc++.a:libwinpthread.a"
	cmake --build $(WIN_BUILD) --target APCpp -j

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all linux windows clean