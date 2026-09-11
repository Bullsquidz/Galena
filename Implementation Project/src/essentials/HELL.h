#ifndef HELL_H
#define HELL_H

#include <cstdint>

//This contains data structs or variables that's used 
//	throughout the project
//
//Perhaps we can split it between HELL and HELL_TYPES if its necessary.

const int SCREENWIDTH = 1200;
const int SCREENHEIGHT = 750;
const int HALFSW = SCREENWIDTH / 2;
const int HALFSH = SCREENHEIGHT / 2;

extern uint8_t cellSize;
extern uint8_t halfCS;

enum states{
		IDLE,
		MOVING,
		COOLING
};

typedef struct{
		int x;
		int y;
} ivec2;


typedef struct{
		float x;
		float y;
} fvec2;
#endif
