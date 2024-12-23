//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_GAME_H
#define DOODLEJUMP_GAME_H

/**
 * @file Game.h
 * @brief The header file for the Game class
 */

#include "../Sfml/Sfml.h"
#include "../World/World.h"
#include "SFML/Graphics.hpp"
#include <memory>
#include <vector>

// Forward declarations
class PlayerView;
class PlatformView;
class BonusView;
class BGTileView;
class EntityView;

/**
 * @class Game
 * @brief Singleton class for the game
 */
class Game {
private:
    /**
     * @brief Constructor of the Game class
     */
  Game() = default;

    /**
     * @brief Destructor of the Game class
     */
  ~Game() = default;

  /**
   * @brief The player view of the game
   */
  std::shared_ptr<PlayerView> player = nullptr;

    /**
     * @brief The platform views of the game
     */
  std::vector<std::shared_ptr<PlatformView>> platforms;

    /**
     * @brief The bonus views of the game
     */
  std::vector<std::shared_ptr<BonusView>> bonuses;

    /**
     * @brief The background tile views of the game
     */
  std::vector<std::shared_ptr<BGTileView>> bgTiles;

  /**
   * @brief Indicates if the player should move to the right
   */
  bool right = false;

    /**
     * @brief Indicates if the player should move to the left
     */
  bool left = false;

    /**
     * @brief Indicates if right key is not pressed
     */
  bool rightReleased = true;

    /**
     * @brief Indicates if left key is not pressed
     */
  bool leftReleased = true;

    /**
     * @brief The instance of the Sfml class to render the game
     */
  std::unique_ptr<Sfml> sfml = nullptr;

    /**
     * @brief The instance of the World class to manage the game. All game logic is here
     */
  std::unique_ptr<World> world = nullptr;

    /**
     * @brief The instance of the Score class to keep track of the score
     */
    std::shared_ptr<Score> score = nullptr;

public:
  /**
   * @brief Get the instance of the Game class
   * @return The instance of the Game class
   */
  static Game &getInstance();

  /**
   * @brief Copy constructor of the Game class is deleted
   */
  Game(const Game &) = delete;

    /**
     * @brief Assignment operator of the Game class is deleted
     */
  Game &operator=(const Game &) = delete;

    /**
     * @brief Initialize the game and run the game loop
     */
  void run();

    /**
     * @brief Set the player view of the game
     * @param playerView The player view to set
     */
  void setPlayerView(const std::shared_ptr<PlayerView> &playerView);

    /**
     * @brief Add a platform view to the game
     */
  void addPlatformView(const std::shared_ptr<PlatformView> &platformView);

    /**
     * @brief Add a bonus view to the game
     */
  void addBonusView(const std::shared_ptr<BonusView> &bonusView);

    /**
     * @brief Add a background tile view to the game
     */
  void addBGTileView(const std::shared_ptr<BGTileView> &bgTileView);

    /**
     * @brief Remove obsolete views from the game
     */
  void removeObsoleteViews();

    /**
     * @brief Handle the events of the game, like key presses and window close
     * @param event The event to handle
     */
  void handleEvent(sf::Event event);
};

#endif // DOODLEJUMP_GAME_H
