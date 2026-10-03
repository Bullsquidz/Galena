#include "characterCreation.h"

#include <cmath>

CharacterCreation::CharacterCreation(){
		ClassOption warrior;
		warrior.id     = Warrior;
		warrior.name   = "Warrior";
		warrior.blurb  = "Sturdy and strong.";
		warrior.attrs  = {10, 8, 7, 3};
		warrior.pos    = fvec2(50, 190);
		warrior.size   = fvec2(400, 70);

		ClassOption thief;
		thief.id       = Thief;
		thief.name     = "Thief";
		thief.blurb    = "Quick on their feet.";
		thief.attrs    = {6, 5, 4, 10};
		thief.pos      = fvec2(50, 270);
		thief.size     = fvec2(400, 70);

		ClassOption mage;
		mage.id        = Mage;
		mage.name      = "Mage";
		mage.blurb     = "Frail body, fierce mind.";
		mage.attrs     = {5, 3, 9, 6};
		mage.pos       = fvec2(50, 350);
		mage.size      = fvec2(400, 70);

		options = { warrior, thief, mage };
}

void CharacterCreation::start(SDL_Window* win){
		window = win;

		//SDL 3.2.0+ takes the window. On older SDL3 drop the argument.
		if (window)
				SDL_StartTextInput(window);
}

void CharacterCreation::confirmName(){
		if (playerName.empty())
				return;

		stage = CreationStage::CLASS;
		SDL_Log("Name entered: %s", playerName.c_str());
}

void CharacterCreation::chooseClass(int index){
		if (index < 0 || index >= static_cast<int>(options.size()))
				return;

		chosenClass = options[index].id;
		chosenAttrs = options[index].attrs;
		stage       = CreationStage::DONE;

		if (window)
				SDL_StopTextInput(window);

		SDL_Log("%s the %s was created.", playerName.c_str(), options[index].name.c_str());
}

int CharacterCreation::hitTest(float x, float y) const{
		for (int i = 0; i < static_cast<int>(options.size()); i++){
				const ClassOption& o = options[i];

				if (x >= o.pos.x && x <= o.pos.x + o.size.x &&
						y >= o.pos.y && y <= o.pos.y + o.size.y)
						return i;
		}

		return -1;
}

void CharacterCreation::handleEvent(const SDL_Event& e){
		if (stage == CreationStage::NAME){
				if (e.type == SDL_EVENT_TEXT_INPUT){
						if (playerName.size() < MAX_NAME_LENGTH)
								playerName += e.text.text;
				}
				else if (e.type == SDL_EVENT_KEY_DOWN){
						if (e.key.key == SDLK_BACKSPACE && !playerName.empty())
								playerName.pop_back();
						else if (e.key.key == SDLK_RETURN || e.key.key == SDLK_KP_ENTER)
								confirmName();
				}
		}
		else if (stage == CreationStage::CLASS){
				if (e.type == SDL_EVENT_MOUSE_MOTION){
						hovered = hitTest(e.motion.x, e.motion.y);
				}
				else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT){
						int index = hitTest(e.button.x, e.button.y);
						if (index >= 0)
								chooseClass(index);
				}
				else if (e.type == SDL_EVENT_KEY_DOWN){
						if (e.key.key == SDLK_1) chooseClass(0);
						if (e.key.key == SDLK_2) chooseClass(1);
						if (e.key.key == SDLK_3) chooseClass(2);
				}
		}
}

void CharacterCreation::draw(SDL_Renderer* renderer, double clock){
		if (stage == CreationStage::NAME){
				printText(renderer, "What is your name?", fvec2(50, 150), 16);

				SDL_FRect box = { 50, 185, 400, 40 };

				SDL_SetRenderDrawColor(renderer, 40, 40, 50, 255);
				SDL_RenderFillRect(renderer, &box);

				SDL_SetRenderDrawColor(renderer, 170, 170, 190, 255);
				SDL_RenderRect(renderer, &box);

				std::string shown = playerName;
				if (std::fmod(clock, 1.0) < 0.5)
						shown += "|";

				printText(renderer, shown, fvec2(58, 195), 16);
				printText(renderer, "Press ENTER to continue", fvec2(50, 245), 8);
		}
		else {
				printText(renderer, "Choose your class", fvec2(50, 125), 16);
				printText(renderer, "Welcome, " + playerName, fvec2(50, 150), 8);

				for (int i = 0; i < static_cast<int>(options.size()); i++){
						const ClassOption& o = options[i];

						SDL_FRect r = { o.pos.x, o.pos.y, o.size.x, o.size.y };

						if (i == hovered)
								SDL_SetRenderDrawColor(renderer, 70, 70, 95, 255);
						else
								SDL_SetRenderDrawColor(renderer, 40, 40, 50, 255);

						SDL_RenderFillRect(renderer, &r);

						SDL_SetRenderDrawColor(renderer, 170, 170, 190, 255);
						SDL_RenderRect(renderer, &r);

						printText(renderer, o.name, fvec2(o.pos.x + 12, o.pos.y + 10), 16);

						std::string stats = "VIT " + std::to_string(o.attrs.vitality) +
								"   STR " + std::to_string(o.attrs.strength) +
								"   RES " + std::to_string(o.attrs.resistance) +
								"   AGI " + std::to_string(o.attrs.agility);

						printText(renderer, stats,  fvec2(o.pos.x + 12, o.pos.y + 34), 8);
						printText(renderer, o.blurb, fvec2(o.pos.x + 12, o.pos.y + 48), 8);
				}

				printText(renderer, "Click a class, or press 1 / 2 / 3", fvec2(50, 440), 8);
		}
}