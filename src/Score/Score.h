//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SCORE_H
#define DOODLEJUMP_SCORE_H

/**
 * @file Score.h
 * @brief The header file for the Score class
 */

#include "Observer.h"

/**
 * @class Score
 * @brief class that serves as score for the game
 */
class Score : public Observer {
private:
    /**
     * @brief The current score
     */
  double score;

    /**
     * @brief The high score
     */
  double highScore;

public:
    /**
     * @brief Constructor for the Score class
     */
  Score();

    /**
     * @brief Destructor for the Score class
     */
  ~Score() override = default;

  /**
   * @brief Get the current score
   * @return The current score
   */
  [[nodiscard]] double getScore() const;

  /**
   * @brief Increase the score by a certain amount
   * @param amount The amount to increase the score by
   */
  void increaseScore(double amount);

  /**
   * @brief Reset the score
   */
  void reset();

  /**
   * @brief Get the high score
   * @return The high score
   */
  [[nodiscard]] double getHighScore() const;

  /**
   * @brief Reset the high score. This will also save the high score to the file
   */
  void resetHighScore();

    /**
     * @brief Update the score
     * @param scoreChange The amount to change the score by
     */
  void update(double scoreChange) override;

    /**
     * @brief Load the high score from the file
     */
  void loadHighScore();

    /**
     * @brief Save the high score to the file
     */
  void saveHighScore();
};

#endif // DOODLEJUMP_SCORE_H
