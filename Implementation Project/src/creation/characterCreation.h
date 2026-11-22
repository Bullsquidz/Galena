#ifndef CREATION_H
#define CREATION_H

#include <SDL3/SDL.h>
#include <string>
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include "font/font.h"
#include "player/player.h"

#define MAX_NAME_LENGTH 16

enum Stage{
	NAME,
	PROFESSION,
	COMPLETE
};

struct PlayerCreation{
	std::string name;
	Profession profession;
	Attributes attributes;
};


//UI SHIT
struct ProfessionOption{
	Profession profession;
	std::string description;
	Attributes attributes;
	fvec2 pos;
	fvec2 size;
};

class Creation{

	public:
		void stageNAMELOGIC(SDL_Event e){//Handles the logic for when the user is inputtign their Name
			if (e.type == SDL_EVENT_KEY_DOWN){
				SDL_Keycode keycode = SDL_GetKeyFromScancode(e.key.scancode, e.key.mod, false);
				if (e.key.key == SDLK_BACKSPACE && !player.name.empty())
					player.name.pop_back();
				else if (e.key.key == SDLK_RETURN){
					if (!player.name.empty()){
						stage = PROFESSION;
						SDL_Log("Name entered: %s", player.name.c_str());
					}
				}
				else{
					if (player.name.size() < MAX_NAME_LENGTH && alphabet.count(keycode) > 0)
						player.name += keycode;
				}
			}
		}
		
		void stageNAMEDraw(SDL_Renderer* renderer, double clock){//Draws the screen where the user inputs their Name
			SDL_SetRenderDrawColor(renderer, 0,0,0,255);
			//SDL_RenderClear(renderer); Should Fix the Flickering
			printText(renderer, "What is your name?", fvec2(50, 150), 16);

			SDL_FRect box = { 50, 185, 400, 40 };

			SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
			SDL_RenderRect(renderer, &box);

			std::string shown = player.name;
			if (std::fmod(clock, 1.0) < 0.5)
				shown += "|";

			printText(renderer, shown, fvec2(58, 195), 16);
			printText(renderer, "Press ENTER to continue", fvec2(50, 245), 8);
			//SDL_RenderPresent(renderer); Should Fix the Flickering
		}

		
		void stagePROFESSIONLOGIC(SDL_Window* window, SDL_Event e){//Handles the logic for when the user is on the screen for choosing their Profession
				if (e.type == SDL_EVENT_MOUSE_MOTION){
						hoveredProfession = -1;
						fvec2 mPos(e.motion.x, e.motion.y);
						for (int i = 0; i < professionOptions.size(); i++){
								ProfessionOption* option = &professionOptions.at(i);
								if (mPos.x >= option->pos.x && 
									mPos.x <= option->pos.x + option->size.x && 
									mPos.y >= option->pos.y && 
									mPos.y <= option->pos.y + option->size.y){

									hoveredProfession = i;
									break;
								}
						}
				}
				if (e.button.button == SDL_BUTTON_LEFT){
					if (hoveredProfession != -1){
						player.profession = professionOptions.at(hoveredProfession).profession;
						player.attributes = professionOptions.at(hoveredProfession).attributes;

						stage = COMPLETE;
						//SDL_StopTextInput(window);
						SDL_Log("%s the %s was created!", player.name.c_str(), professionToString(player.profession).c_str());
					}
				}
		}

		void stagePROFESSIONDraw(SDL_Renderer* renderer){//Draws the screen where the user chooses their Profession
			SDL_SetRenderDrawColor(renderer, 0,0,0,255);
			//SDL_RenderClear(renderer); Should fix the flickering

			printText(renderer, "Choose your class", fvec2(50, 125), 16);
			printText(renderer, "Welcome, " + player.name, fvec2(50, 150), 8);

			for (int i = 0; i < professionOptions.size(); i++){
					ProfessionOption* option = &professionOptions.at(i);

					SDL_FRect r = { option->pos.x, option->pos.y, option->size.x, option->size.y };

					if (i == hoveredProfession)
						SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
					else
						SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);

					//SDL_RenderFillRect(renderer, &r);

					//SDL_SetRenderDrawColor(renderer, 170, 170, 190, 255);
					SDL_RenderRect(renderer, &r);

					printText(renderer, professionToString(option->profession), fvec2(option->pos.x + 12, option->pos.y + 10), 16);

					std::string stats = 
						"VIT " + std::to_string(option->attributes.vitality) +
						"   STR " + std::to_string(option->attributes.strength) +
						"   INT " + std::to_string(option->attributes.intelligence) +
						"   RES " + std::to_string(option->attributes.resistance) +
						"   AGI " + std::to_string(option->attributes.agility);

					printText(renderer, stats,  fvec2(option->pos.x + 12, option->pos.y + 34), 8);
					printText(renderer, option->description, fvec2(option->pos.x + 12, option->pos.y + 48), 8);
			}
			printText(renderer, "Click a class", fvec2(50, 440), 8);
			
			//SDL_RenderPresent(renderer); Should fix the flickering
		}//end of stafePROFESSION

		bool LOGIC(SDL_Window* window, SDL_Event e){
			switch(stage){
				case NAME: stageNAMELOGIC(e); break;
				case PROFESSION: stagePROFESSIONLOGIC(window,e); break;
				default: return true;
			}
			return false;
		}
		void DRAW(SDL_Renderer* renderer, double clock){
			switch(stage){
				case NAME: stageNAMEDraw(renderer, clock); break;
				case PROFESSION: stagePROFESSIONDraw(renderer); break;
			}
		}

		PlayerCreation GETPLAYER(){ return player; }


	private:
		Stage stage = NAME;

		std::vector<ProfessionOption> professionOptions = {//Where the class Options are drawn on the screen, as well as their stats and descriptions
			{Warrior,"Sturdy and string.",{10,8,2,7,3}, fvec2(50,190), fvec2(345,70)},
			{Thief,	"Quick on their feet.",	{6,5,4,4,10},	fvec2(50,270), fvec2(345,70)},
			{Mage,	"Frail body, fierce mind.",	{5,3,8,9,6},fvec2(50,350), fvec2(345,70)}
		};

		PlayerCreation player;
		int hoveredProfession = -1;
};

#endif
