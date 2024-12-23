//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_RANDOM_H
#define DOODLEJUMP_RANDOM_H

/**
 * @file Random.h
 * @brief The header file for the Random class
 */

#include <random>
#include <stdexcept>
#include <unordered_map>

/**
 * @class Random
 * @brief Singleton that is a random generator for the game
 */
class Random {
private:
    /**
     * The random device
     */
  std::random_device rd;

    /**
     * The random generator
     */
  std::mt19937 gen{rd()};

    /**
     * The random distribution
     */
  std::uniform_real_distribution<double> dis;

  /**
   * @brief Private constructor for the Random class
   */
  Random() = default;

public:
  /**
   * @brief Get the instance of the Random generator
   * @return The instance of the Random generator
   */
  static Random &getInstance();

  /**
   * @brief Delete the copy constructor
   */
  Random(Random const &) = delete;

    /**
     * @brief Delete the assignment operator
     */
  Random &operator=(Random const &) = delete;

  /**
   * @brief Generate a random number between min and max
   * @tparam Number The type of the number
   * @param min The minimum value
   * @param max The maximum value
   * @return The random number
   */
  template <class Number> Number randNumber(Number min, Number max) {
    dis = std::uniform_real_distribution<double>(min, max);
    return dis(gen);
  }

  /**
   * @brief Select a variable based on chances
   * @tparam T The type of the variable
   * @param pairs The pairs of variable and its chance
   * @return
   */
  template <typename T>
  T selectWithChance(const std::unordered_map<T, int> &pairs) {
    // Check total chance
    int totalChance = 0;
    for (const auto &pair : pairs) {
      totalChance += pair.second;
    }

    // Generate a random number in the range [1, totalChance]
    int randomValue = randNumber(1, totalChance);

    // Determine which variable to select based on chances
    int cumulativeChance = 0;
    for (const auto &pair : pairs) {
      cumulativeChance += pair.second;
      if (randomValue <= cumulativeChance) {
        return pair.first;
      }
    }
    // Should not be able to reach here. Just in case
    throw std::invalid_argument("No variable selected");
  }
};

#endif // DOODLEJUMP_RANDOM_H
