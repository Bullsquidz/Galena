#ifndef CHARACTERCREATION_H
#define CHARACTERCREATION_H

#include "essentials/HELL.h"
#include "font/font.h"

#include <SDL3/SDL.h>
#include <string>
#include <vector>
#include <unordered_map>







struct ClassOption{
		std::string name;
		std::string blurb;
		std::unordered_map<std::string, int> attrs;
		fvec2       pos;
		fvec2       size;
};

class CharacterCreation{
		public:
				CharacterCreation();
				std::string name;
				std::string chosenClass = "Warrior";
				std::unordered_map<std::string, int> chosenAttrs;

				std::string stage="Creation";

				void start(SDL_Window* win);
				void handleEvent(const SDL_Event& e);
				void draw(SDL_Renderer* renderer, double clock);

				bool isDone() const { return stage == "Done"; }

				const std::string& getName() const { return name; }
				const std::string& getChosenClass() const { return chosenClass; }
				const std::unordered_map<std::string, int>& getChosenAttributes() const { return chosenAttrs; }

		private:
				static constexpr size_t MAX_NAME_LENGTH = 16;

				void confirmName();
				void chooseClass(int index);
				int  hitTest(float x, float y) const;

				

				
				

				std::vector<ClassOption> options;
				int hovered = -1;

				SDL_Window* window = nullptr;
};

#endif