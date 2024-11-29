//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_GAME_H
#define DOODLEJUMP_GAME_H

/**
 * @file Game.h
 * @brief Singleton class for the game
 */
class Game {
private:
    Game() = default;
    ~Game() = default;

public:
    /**
     * @brief Get the instance of the Game class
     * @return The instance of the Game class
     */
    static Game& getInstance();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    static void run();
};


#endif //DOODLEJUMP_GAME_H
