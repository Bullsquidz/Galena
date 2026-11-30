#ifndef HELL_H
#define HELL_H

#include <cstdint>

//This contains data structs or variables that's used 
//	throughout the project
//
//Perhaps we can split it between HELL and HELL_TYPES if its necessary.

const int SCREENWIDTH = 1050;//Increase to change the size of the window
const int SCREENHEIGHT = 950;//Increase to change the size of the window
const int HALFSW = SCREENWIDTH / 2;
const int HALFSH = SCREENHEIGHT / 2;

static uint8_t cellSize = 38;//Increase cell size to make the cells bigger screen
static uint8_t halfCS = cellSize / 2;





struct ivec2{
	int x;
	int y;

	bool operator==(const ivec2& other) const{ return x == other.x && y == other.y;	}
	bool operator==(const int& other) const{ return x == other && y == other;	}
	bool operator!=(const int& other) const{ return x != other && y != other;	}
	
	ivec2& operator/(const int& other) { 
		x = x / other; 
		y = y / other;	
		return *this;
	}

	ivec2& operator=(const ivec2& other) { 
		if (this == &other) 
			return *this;
		x = other.x; 
		y = other.y; 
		return *this;
	}

	ivec2(int nx = 0, int ny = 0) : x(nx), y(ny) {}
};

struct fvec2{
	float x;
	float y;
	bool operator==(const fvec2& other) const{ return x == other.x && y == other.y; }
	fvec2(float nx = 0, float ny = 0) : x(nx), y(ny) {}	
	fvec2& operator=(const fvec2& other) { 

		if (this == &other) 
			return *this;

		x = other.x; 
		y = other.y; 
		return *this;
	}
	fvec2& operator=(const ivec2& other) { 

		x = static_cast<float>(other.x); 
		y = static_cast<float>(other.y); 
		return *this;
	}
	fvec2& operator/(const float& other) { 
		x = x / other; 
		y = y / other;	
		return *this;
	}

};


#endif
