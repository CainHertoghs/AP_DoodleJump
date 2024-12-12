//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_WORLD_H
#define DOODLEJUMP_WORLD_H

/**
 * @file World.h
 * @brief World class
 */

#include <chrono>
#include <memory>
#include <vector>

class Player;
class Platform;
class Bonus;
class BGTile;

/**
 * @class World
 * @brief Class that represents the world of the game (singleton)
 */
class World {
private:
  World();
  ~World() = default;
  std::shared_ptr<Player> player;
  std::vector<std::shared_ptr<Platform>> platforms;
  std::vector<std::shared_ptr<Bonus>> bonuses;
  std::vector<std::shared_ptr<BGTile>> bgTiles;

public:
  /**
   * @brief Get the instance of the World class
   * @return The instance of the World class
   */
  static World &getInstance();

  World(const World &) = delete;
  World &operator=(const World &) = delete;

  void createWorld();

  void update(double elapsedTime);

    void movePlayerLeft();

    void movePlayerRight();

    void stopHorizontalMovement();
};

#endif // DOODLEJUMP_WORLD_H
