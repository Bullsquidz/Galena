#ifndef PLAYER_H
#define PLAYER_H

#include "essentials/HELL.h"
#include <SDL3/SDL.h>
#include <cmath>

class Player{

		private:
				fvec2 pos;
				ivec2 tPos;
			
				//Movementshit
				ivec2 dir;
				float xa, xb, ya, yb;
				double t = 0;
				float movementSpeed = 2;

				states state = states::IDLE;
		public:
				Player();
				ivec2 inputMovement();
				void movement(double deltaTime);
				bool addPos(float xa, float xb, float ya, float yb, double t);
				void setTPos(int x, int y);
				fvec2 getPos();

};

#endif
