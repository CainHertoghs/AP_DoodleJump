//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_GAME_H
#define DOODLEJUMP_GAME_H

/**
 * @file Game.h
 * @brief Singleton class for the game
 */

#include <memory>
#include <vector>

class PlayerView;

class PlatformView;

class BonusView;

class BGTileView;

/**
 * @class Game
 * @brief Singleton class for the game
 */
class Game {
private:
    Game() = default;

    ~Game() = default;

    std::shared_ptr<PlayerView> player = nullptr;
    std::vector<std::shared_ptr<PlatformView>> platforms;
    std::vector<std::shared_ptr<BonusView>> bonuses;
    std::vector<std::shared_ptr<BGTileView>> bgTiles;

public:
    /**
     * @brief Get the instance of the Game class
     * @return The instance of the Game class
     */
    static Game &getInstance();

    Game(const Game &) = delete;

    Game &operator=(const Game &) = delete;

    void run();

    void setPlayerView(const std::shared_ptr<PlayerView> &playerView);

    void addPlatformView(const std::shared_ptr<PlatformView> &platformView);

    void removePlatformView(const std::shared_ptr<PlatformView> &platformView);

    void addBonusView(const std::shared_ptr<BonusView> &bonusView);

    void removeBonusView(const std::shared_ptr<BonusView> &bonusView);

    void addBGTileView(const std::shared_ptr<BGTileView> &bgTileView);

    void removeBGTileView(const std::shared_ptr<BGTileView> &bgTileView);
};

#endif // DOODLEJUMP_GAME_H
