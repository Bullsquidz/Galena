#include "entity/entity.h"
#include "player/player.h"
#include "font/font.h"

#include <utility>

NPC::NPC(
		std::string name,
		uint8_t entityId,
		ivec2 pos,
		std::vector<std::string> dialogue
)
		: name(std::move(name)),
		  entityId(entityId),
		  pos(pos),
		  dialogue(std::move(dialogue)) {
}

void NPC::addItemForSale(uint8_t itemId, uint16_t price) {
		if (itemId < itemDict.size() && stock.size() < 5)
				stock.push_back({itemId, price});
}

bool NPC::isAdjacentTo(ivec2 playerTile) const {
		const int dx = std::abs(playerTile.x - pos.x);
		const int dy = std::abs(playerTile.y - pos.y);

		return dx + dy == 1;
}

void NPC::interact() {
		if (!open) {
				open = true;
				dialogueIndex = 0;
				statusMessage.clear();
		}
		else if (dialogueIndex + 1 < dialogue.size()) {
				++dialogueIndex;
				statusMessage.clear();
		}
		else {
				close();
		}
}

void NPC::close() {
		open = false;
		statusMessage.clear();
}

//bool NPC::purchase(Player& player, std::size_t stockIndex) {
		// if (!open || stockIndex >= stock.size())
		// 		return false;

		// const ShopItem& shopItem = stock[stockIndex];

		// if (player.buyItem(shopItem.itemId, shopItem.price)) {
		// 		statusMessage =
		// 				"Enjoy your " +
		// 				itemDict[shopItem.itemId].name +
		// 				"!";

		// 		return true;
		// }

		// statusMessage =
		// 		player.getGold() < shopItem.price
		// 		? "Come back when you're a little richer!"
		// 		: "Your bag is full";

		// return false;
//}

void NPC::drawUI(
		SDL_Renderer* renderer,
		uint32_t playerGold
) const {
		if (!open)
				return;

		SDL_FRect panel = {20, 340, 460, 145};

		SDL_SetRenderDrawColor(renderer, 24, 30, 34, 240);
		SDL_RenderFillRect(renderer, &panel);

		SDL_SetRenderDrawColor(renderer, 210, 190, 125, 255);
		SDL_RenderRect(renderer, &panel);

		printText(renderer, name, fvec2(30, 350), 10);

		printText(
				renderer,
				"gold " + std::to_string(playerGold),
				fvec2(360, 350),
				8
		);

		if (!dialogue.empty()) {
				printText(
						renderer,
						dialogue[dialogueIndex],
						fvec2(30, 367),
						8
				);
		}

		for (std::size_t i = 0; i < stock.size() && i < 5; ++i) {
				const ShopItem& shopItem = stock[i];

				std::string line =
						std::to_string(i + 1) + " " +
						itemDict[shopItem.itemId].name + " " +
						std::to_string(shopItem.price) + " gold";

				printText(
						renderer,
						line,
						fvec2(30, 384 + static_cast<float>(i * 12)),
						8
				);
		}

		printText(
				renderer,
				"e to talk 1-5 to choose esc to close",
				fvec2(30, 450),
				8
		);

		if (!statusMessage.empty()) {
				printText(
						renderer,
						statusMessage,
						fvec2(30, 467),
						8
				);
		}
}
