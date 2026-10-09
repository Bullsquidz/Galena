#ifndef CHARACTERCREATION_H
#define CHARACTERCREATION_H

#include "essentials/HELL.h"
#include "font/font.h"

#include <SDL3/SDL.h>
#include <string>
#include <vector>

enum class CreationStage{
		NAME,
		CLASS,
		DONE
};

struct ClassOption{
		Class       id;
		std::string name;
		std::string blurb;
		Attributes  attrs;
		fvec2       pos;
		fvec2       size;
};

class CharacterCreation{
		public:
				CharacterCreation();

				void start(SDL_Window* win);
				void handleEvent(const SDL_Event& e);
				void draw(SDL_Renderer* renderer, double clock);

				bool isDone() const { return stage == CreationStage::DONE; }

				const std::string& getName() const { return playerName; }
				Class              getChosenClass() const { return chosenClass; }
				Attributes         getChosenAttributes() const { return chosenAttrs; }

		private:
				static constexpr size_t MAX_NAME_LENGTH = 16;

				void confirmName();
				void chooseClass(int index);
				int  hitTest(float x, float y) const;

				CreationStage stage = CreationStage::NAME;

				std::string playerName;
				Class       chosenClass = Warrior;
				Attributes  chosenAttrs;

				std::vector<ClassOption> options;
				int hovered = -1;

				SDL_Window* window = nullptr;
};

#endif