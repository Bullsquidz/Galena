CPL=
SRC=
INC=
LIB=
TGT=

ifeq ($(OS),Windows_NT)
	CPL = x86_64-w64-mingw32-g++
	SRC := $(shell find src -type f -name '*.cpp')
	INC = -Isrc -I/mingw64/include/SDL3 -I/mingw64/include/SDL3_image
	LIB = -lmingw32 -lSDL3 -lSDL3_image
	TGT = a.exe
else
	CPL = g++
	SRC := $(shell find src -type f -name '*.cpp')
	INCS = -Isrc -I/usr/include/SDL3 -I/usr/include/SDL3_image
	LIBS = -lSDL3 -lSDL3_image
	TGT = a
endif

all:
	$(CPL) $(SRC) $(INCS) $(LIBS) -o $(TGT)

run:
	./a

clean:
	rm -f *.o
	rm -f src/**/*.o
	rm -f a
	rm -f a.exe 
