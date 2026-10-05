#include <font/font.h>

void printText(SDL_Renderer* renderer, std::string message, fvec2 pos, uint8_t size){
		fvec2 p;
		for (int i = 0; i < message.size(); i++){
				p.x = pos.x + (size * i);
				p.y = pos.y;
				alphabet.at(std::tolower(message[i])).render(renderer, p, ivec2(size, size));
		}
}
