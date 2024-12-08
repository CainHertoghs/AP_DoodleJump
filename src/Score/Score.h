//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SCORE_H
#define DOODLEJUMP_SCORE_H

/**
 * @file Score.h
 * @brief Score for the game
 */

#include "Observer.h"

/**
 * @class Score
 * @brief Singleton that serves as score for the game
 */
class Score : public Observer {
private:
    int score;

    int highScore;

    Score();

    ~Score() override;
public:
    /**
     * @brief Get the instance of the Score
     * @return The instance of the Score
     */
    static Score &getInstance();

    Score(Score const &) = delete;

    Score &operator=(Score const &) = delete;

    /**
     * @brief Get the current score
     * @return The current score
     */
    [[nodiscard]] int getScore() const;

    /**
     * @brief Increase the score by a certain amount
     * @param amount The amount to increase the score by
     */
    void increaseScore(int amount);

    /**
     * @brief Reset the score
     */
    void reset();

    /**
     * @brief Get the high score
     * @return The high score
     */
    [[nodiscard]] int getHighScore() const;

    /**
     * @brief Set the score
     * @param i The score to set
     */
    void setScore(int i);

    /**
     * @brief Reset the high score
     */
    void resetHighScore();

    void update(int scoreChange) override;
};


#endif //DOODLEJUMP_SCORE_H
