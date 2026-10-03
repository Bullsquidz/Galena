#include <font/font.h>

std::map<char, Texture> alphabet = {

		{'a', Texture("font/a.png")},
		{'b', Texture("font/b.png")},
		{'c', Texture("font/c.png")},
		{'d', Texture("font/d.png")},
		{'e', Texture("font/e.png")},
		{'f', Texture("font/f.png")},
		{'g', Texture("font/g.png")},
		{'h', Texture("font/h.png")},
		{'i', Texture("font/i.png")},
		{'j', Texture("font/j.png")},
		{'k', Texture("font/k.png")},
		{'l', Texture("font/l.png")},
		{'m', Texture("font/m.png")},
		{'n', Texture("font/n.png")},
		{'o', Texture("font/o.png")},
		{'p', Texture("font/p.png")},
		{'q', Texture("font/q.png")},
		{'r', Texture("font/r.png")},
		{'s', Texture("font/s.png")},
		{'t', Texture("font/t.png")},
		{'u', Texture("font/u.png")},
		{'v', Texture("font/v.png")},
		{'w', Texture("font/w.png")},
		{'x', Texture("font/x.png")},
		{'y', Texture("font/y.png")},
		{'z', Texture("font/z.png")},
		{'0', Texture("font/0.png")},
		{'1', Texture("font/1.png")},
		{'2', Texture("font/2.png")},
		{'3', Texture("font/3.png")},
		{'4', Texture("font/4.png")},
		{'5', Texture("font/5.png")},
		{'6', Texture("font/6.png")},
		{'7', Texture("font/7.png")},
		{'8', Texture("font/8.png")},
		{'9', Texture("font/9.png")},
		{'.', Texture("font/..png")},
		{',', Texture("font/,.png")},
		{' ', Texture("font/space.png")},
};

void printText(SDL_Renderer* renderer, std::string message, fvec2 pos, uint8_t size){

		fvec2 p;
		for (int i = 0; i < message.size(); i++){
				unsigned char c = static_cast<unsigned char>(message[i]);
				char lower = static_cast<char>(std::tolower(c));

				auto it = alphabet.find(lower);
				if (it == alphabet.end())
						continue;   // skip unsupported character

				p.x = pos.x + (size * i);
				p.y = pos.y;
				it->second.render(renderer, p, ivec2(size, size));
		}
}
