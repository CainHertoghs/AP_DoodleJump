//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_WORLD_H
#define DOODLEJUMP_WORLD_H

/**
 * @file World.h
 * @brief The header file for the World class
 */

#include "../Entities/BGTile.h"
#include "../Entities/Platform.h"
#include "../Entities/Player.h"
#include "../Enums/Enums.h"
#include "../Factories/AbstractEntityFactory.h"
#include "Camera.h"
#include <chrono>
#include <memory>
#include <unordered_map>
#include <vector>

// Forward declarations
class Score;
class Bonus;

/**
 * @class World
 * @brief Class that represents the world of the game. Implements the game logic
 */
class World {
private:
  /**
   * @brief The player object
   */
  std::unique_ptr<Player> player;

  /**
   * @brief The platforms in the world
   */
  std::vector<std::unique_ptr<Platform>> platforms;

  /**
   * @brief The bonuses in the world
   */
  std::vector<std::shared_ptr<Bonus>> bonuses;

  /**
   * @brief The background tiles in the world
   */
  std::vector<std::unique_ptr<BGTile>> bgTiles;

  /**
   * @brief The camera object
   */
  std::unique_ptr<Camera> camera;

  /**
   * @brief The factory object
   */
  std::unique_ptr<AbstractEntityFactory> factory;

  /**
   * @brief The score object
   */
  std::shared_ptr<Score> score;

  /**
   * @brief The y-coordinate of the highest platform
   */
  double height = 0;

  /**
   * @brief The amount of platforms that should be in the world
   */
  int platformCount = 0;

  /**
   * @brief The starting amount of platforms
   */
  int startPlatformCount = 0;

  /**
   * @brief The amount of platforms that should be in the world, platformCount
   * should not go below this value
   */
  int minPlatformCount = 0;

  /**
   * @brief The chance of a bonus spawning
   */
  int bonusChance = 0;

  /**
   * @brief The chance for every platform type to spawn
   */
  std::unordered_map<PlatformType, int> platformTypeChances = {
      {PlatformType::STATIC, 100},
      {PlatformType::HORIZONTAL, 0},
      {PlatformType::VERTICAL, 0},
      {PlatformType::TEMPORARY, 0}};

  /**
   * @brief The original chances for every platform type to spawn. Used to
   * update chance based on score
   */
  std::unordered_map<PlatformType, int> originalChances = {
      {PlatformType::STATIC, 100},
      {PlatformType::HORIZONTAL, 0},
      {PlatformType::VERTICAL, 0},
      {PlatformType::TEMPORARY, 0}};

public:
  /**
   * @brief The constructor for the World class
   */
  World();

  /**
   * @brief The destructor for the World class
   */
  ~World() = default;

  /**
   * @brief Sets everything up for the world
   */
  void createWorld();

  /**
   * @brief Updates the world
   * @param elapsedTime The time that has passed since the last update
   */
  void update(double elapsedTime);

  /**
   * @brief Makes the player move left
   */
  void movePlayerLeft();

  /**
   * @brief Makes the player move right
   */
  void movePlayerRight();

  /**
   * @brief Makes the player stop moving horizontally
   */
  void stopHorizontalMovement();

  /**
   * @brief Makes platforms from height to jumpHeight above screen for smooth
   * transition
   * @param amount The amount of platforms to make
   */
  void makePlatforms(int amount);

  /**
   * @brief Attaches score object to the world
   */
  void attachScore(const std::shared_ptr<Score> &scoreObject);

  void setFactory(std::unique_ptr<AbstractEntityFactory> factory);

  /**
   * @brief Resets the world
   */
  void reset();

  /**
   * @brief Sets the difficulty of the game
   * @param score The score on which the difficulty should be based
   */
  void setDifficulty(int score);
};

#endif // DOODLEJUMP_WORLD_H
