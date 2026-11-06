#ifndef CONTAINER_H
#define CONTAINER_H

#include "tile/tile.h"
#include "item/item.h"
#include "essentials/HELL.h"
#include "texture/texture.h"
#include <vector>
#include <string>

// One line of a container type's contents.
// `id` indexes into itemDict, `amount` is how many to give.
struct ContainerEntry{
    uint8_t id;
    uint8_t amount = 1;
};

// The definition of a *kind* of container (chest, barrel, corpse, ...).
// Shared by every instance of that kind, like Tile in tileDict.
struct ContainerType{
    std::string name;
    std::vector<Texture> textures;     // reserved for when sprites exist
    bool animated = false;
    float frameTime = 0;
    std::vector<ContainerEntry> contents;
};

// Handy IDs, can be used to add more types of containers
#define CHEST_SMALL 0

// All container kinds live here, defined inline so no .cpp is needed.
// No textures yet — chest is currently drawn as a gold cell for now.
inline std::vector<ContainerType> containerDict = {
    {"Chest", {}, false, 0,
        { {SWORD, 1}, {LESSER_RED_POTION, 1} }}
};

// A single container placed in the world.
// References a ContainerType by index; holds its own tile position.
class Container{
    public:
        Container() = default;
        Container(uint8_t type, ivec2 tilePos)
            : type(type), tilePos(tilePos) {}

        // Move contents into `out`. No-op if already looted.
        // Handles stacking correctly via itemDict[id].stack.
        void loot(std::vector<Item>& out);

        // Draw at a screen-space position (already camera-transformed).
        // Currently renders the cell as gold
        void draw(SDL_Renderer* renderer, fvec2 screenPos);

        uint8_t getType()    const { return type; }
        ivec2   getTilePos() const { return tilePos; }
        bool    isLooted()   const { return looted; }

    private:
        uint8_t type = 0;
        ivec2   tilePos{0, 0};
        bool    looted = false;
};

inline void Container::loot(std::vector<Item>& out){
    if (looted)
        return;
    if (type >= containerDict.size())
        return;

    for (const ContainerEntry& entry : containerDict[type].contents){
        if (entry.id >= itemDict.size())
            continue;

        if (itemDict[entry.id].stack){
            // Try to merge into an existing stack first
            bool merged = false;
            for (Item& existing : out){
                if (existing.id == entry.id){
                    existing.amount += entry.amount;
                    merged = true;
                    break;
                }
            }
            if (merged)
                continue;
        }

        Item item;
        item.id     = entry.id;
        item.amount = entry.amount;
        out.push_back(item);
    }

    looted = true;
}

inline void Container::draw(SDL_Renderer* renderer, fvec2 screenPos){
    if (looted)
        return;

    // Placeholder visual: filled the cell gold with a darker gold outline
    // so it clearly reads as an object rather than grass.
    SDL_FRect rect = { screenPos.x, screenPos.y,
                       static_cast<float>(cellSize), static_cast<float>(cellSize) };

    SDL_SetRenderDrawColor(renderer, 0xFF, 0xD7, 0x00, 0xFF);  // gold fill
    SDL_RenderFillRect(renderer, &rect);

    SDL_SetRenderDrawColor(renderer, 0xB8, 0x86, 0x0B, 0xFF);  // darker gold border
    SDL_RenderRect(renderer, &rect);
}

#endif
