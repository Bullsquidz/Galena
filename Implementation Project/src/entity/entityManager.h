#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "entity/entity.h"
#include "player/player.h"
#include "creation/characterCreation.h"
#include "tile/container.h"
#include "map/map.h"

struct MapSaveData {
		std::vector<Item> groundItems;
};


		#include <queue>
		#include <algorithm>


class EntityManager{
	public:
		void draw(SDL_Renderer* renderer, fvec2 playerPos);
		void placeEntity(uint8_t id, fvec2 p);
		void placeItem(uint8_t id, fvec2 p, uint8_t amount = 1, bool dropFlag = false);
		void placeContainer(uint8_t type, ivec2 cellPos);  // Added line to place container
		Player* createPlayer(PlayerCreation p);
		bool isPlayerTurn() { return playerTurn; }
		
		void rotateTurn(Map* map = nullptr);
		
		//void RangedSingleAttack(fvec2 playerPos, std::string direction, uint8_t damage);
		//void EntityManager:: RangedSingleAttack(fvec2 playerPos,ivec2 dir, std::string direction, uint8_t damage)
		void RangedSingleAttack(fvec2 playerPos,ivec2 dir, std::string direction, uint8_t damage);

		void DrawEnemyEntityHealthBar(SDL_Renderer* renderer, Entity* entity, fvec2 playerPos);

		void moveEntities();
		Entity* checkEntityBounds(fvec2 pos, ivec2& dir);
		Container* checkContainerBounds(fvec2 pos, ivec2& dir);  // Added line to check container bounds




		//Combat Related
		void combat(Entity& entity1, Entity& entity2);
		void deathCollector();
		void findItemToAddToInventory();
    MapSaveData getSaveData() const;
		void loadSaveData(
			const MapSaveData& data,
			int mapSize
		);
		void clearFloor();


		//A* pathfinding implementation from -> https://github.com/JDSherbert/A-Star-Pathfinding/tree/main
				struct Node { fvec2 pos; int f,g,h = 0; bool operator>(const Node& o) const { return f > o.f; }};
		std::vector<fvec2> FINDPATH(Map& map, fvec2 s, fvec2 g){
				SDL_Log("<%f,%f> -> <%f,%f>", s.x, s.y, g.x, g.y);

				Node start; start.pos = s;
				Node goal ; goal.pos = g;
		    
				const int directionX[] = {-1, 0, 1, 0};
				const int directionY[] = {0, 1, 0, -1};

				std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openList;

				std::vector<std::vector<bool>> closedList(map.mapSize, std::vector<bool>(map.mapSize, false));

		    // gScore: best-known cost to reach each cell
		    std::vector<std::vector<int>> gScore(map.mapSize, std::vector<int>(map.mapSize, std::numeric_limits<int>::max()));
		    // Parent matrix: stores the node from which we arrived at each position
		    std::vector<std::vector<Node>> parent(map.mapSize, std::vector<Node>(map.mapSize));

		    // Initialize start node cost
		    gScore[start.pos.x][start.pos.y] = 0;
		    openList.push(start);

		    // -------------------------
				// Main A* search loop
		    // -------------------------
		    while (!openList.empty())
		    {
		        // Get node with lowest f score
		        Node current = openList.top();
		        openList.pop();

		        // Check if we've reached the goal
		        if (current.pos == goal.pos)
		        {
				        // Reconstruct the path by backtracking through parents
						    std::vector<fvec2> path;
		            while (!(current.pos.x == start.pos.x && current.pos.y == start.pos.y))
				        {
						        path.push_back(current.pos);
								    current = parent[current.pos.x][current.pos.y];
		            }
		            path.push_back(start.pos);
		
		            // Reverse to get path from start → goal
		            std::reverse(path.begin(), path.end());
		            return path;
		        }
		
		        // Mark current node as closed (visited)
		        closedList[current.pos.x][current.pos.y] = true;
		
		        // Explore all 4 neighboring cells
		        for (int i = 0; i < 4; ++i){
								fvec2 newPos = current.pos;
								newPos.x += directionX[i];
								newPos.y += directionY[i];


		            // Check grid boundaries and walkability
								//BECAUSE THE DAMN FVEC2 AND IVEC2 NOT BEING THE SAME DAMN THING!!!!!! 
								ivec2 FUCK(static_cast<int>(newPos.x), static_cast<int>(newPos.y));
		            if (newPos.x >= 0 && newPos.x < map.mapSize && newPos.y >= 0 && newPos.y < map.mapSize && map.isPassableTile(FUCK))
		            {
		                // Skip already processed (closed) cells
		                if (closedList[newPos.x][newPos.y])
		                    continue;
		
		                // Tentative g cost (current cost + 1 for movement)
		                int newG = gScore[current.pos.x][current.pos.y] + 1;
		
		                // If we found a better path to this neighbor
		                if (newG < gScore[newPos.x][newPos.y])
		                {
		                    gScore[newPos.x][newPos.y] = newG;
		
		                    // Compute new neighbor costs
		                    Node neighbor;
												neighbor.pos = newPos;
		                    neighbor.g = newG;
		                    neighbor.h = std::abs(newPos.x - goal.pos.x) + std::abs(newPos.y - goal.pos.y); // Manhattan distance
		                    neighbor.f = neighbor.g + neighbor.h;
		
		                    // Record parent (for path reconstruction)
		                    parent[newPos.x][newPos.y] = current;
		
		                    // Add neighbor to open list for further exploration
		                    openList.push(neighbor);
		                }
		            }
		        }
		    }
		    return {};
		}

		std::vector<Entity> entityList;//Needed to check the status of each entity so made public

	private:
		Player player;
		bool playerTurn = true;
		
		std::vector<Item> itemList;
		std::vector<Container> containerList;  // Added line to check container lest
		#define DROPPED 1
	};


#endif
