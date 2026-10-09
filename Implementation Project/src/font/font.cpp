#include <font/font.h>

void printText(SDL_Renderer* renderer, std::string message, fvec2 pos, uint8_t size){
	fvec2 p;
	for (int i = 0; i < message.size(); i++){
		unsigned char c = static_cast<unsigned char>(message[i]);
		char lower = static_cast<char>(std::tolower(c));

		auto it = alphabet.find(lower);
		if (it == alphabet.end()){
			SDL_Log("Missing: %c",lower);
			continue;   // skip unsupported character
		}

		p.x = pos.x + (size * i);
		p.y = pos.y;
		it->second.render(renderer, p, ivec2(size, size));
	
	}
}
