CPL=
SRC := $(shell find src -type f -name '*.cpp')
INC=
LIB=
TGT=

ifeq ($(OS),Windows_NT)
	CPL = x86_64-w64-mingw32-g++
	INC = -Isrc -I/mingw64/include/SDL3 -I/mingw64/include/SDL3_image -I/mingw64/include/SDL3_mixer
	LIB = -lmingw32 -lSDL3 -lSDL3_image -lSDL3_mixer
	TGT = a.exe
else
	CPL = g++
	INC = -Isrc -I/usr/include/SDL3 -I/usr/include/SDL3_image -I/usr/include/SDL3_ttf -I/usr/include/SDL3_mixer
	LIB = -lSDL3 -lSDL3_image -lSDL3_ttf -lSDL3_mixer
	TGT = a
endif

all:
	$(CPL) $(SRC) $(INC) $(LIB) -o $(TGT)

run:
	./a

clean:
	rm -f *.o
	rm -f src/**/*.o
	rm -f a
	rm -f a.exe 
