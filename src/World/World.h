//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_WORLD_H
#define DOODLEJUMP_WORLD_H

/**
 * @file World.h
 * @brief World class
 */

#include <memory>
#include <chrono>

class Player;

/**
 * @class World
 * @brief Class that represents the world of the game (singleton)
 */
class World {
private:
    World();
    ~World() = default;
    std::shared_ptr<Player> player;
public:
    /**
     * @brief Get the instance of the World class
     * @return The instance of the World class
     */
    static World& getInstance();

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    void createWorld();

    void update(double elapsedTime);
};


#endif //DOODLEJUMP_WORLD_H
