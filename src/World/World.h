//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_WORLD_H
#define DOODLEJUMP_WORLD_H

/**
 * @file World.h
 * @brief World class
 */

#include "../Enums/Enums.h"
#include <chrono>
#include <memory>
#include <unordered_map>
#include <vector>

class Player;
class Platform;
class Bonus;
class BGTile;
class Camera;
class ConcreteEntityFactory;
class Score;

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
  std::unique_ptr<Camera> camera;
  std::unique_ptr<ConcreteEntityFactory> factory;
  std::shared_ptr<Score> score;
  float height = 0;
  int platformCount = 0;
  int startPlatformCount = 0;
  int minPlatformCount = 0;
  int bonusChance = 0;
  std::unordered_map<PlatformType, int> platformTypeChances = {
      {PlatformType::STATIC, 100},
      {PlatformType::HORIZONTAL, 0},
      {PlatformType::VERTICAL, 0},
      {PlatformType::TEMPORARY, 0}};

  std::unordered_map<PlatformType, int> originalChances = {
      {PlatformType::STATIC, 100},
      {PlatformType::HORIZONTAL, 0},
      {PlatformType::VERTICAL, 0},
      {PlatformType::TEMPORARY, 0}};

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

  void makePlatforms(int amount);

  void attachScore(const std::shared_ptr<Score> &score);

  void reset();

  void setDifficulty(int score);
};

#endif // DOODLEJUMP_WORLD_H
