//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_RANDOM_H
#define DOODLEJUMP_RANDOM_H

/**
 * @file Random.h
 * @brief Random generator for the game
 */

#include <random>


/**
 * @class Random
 * @brief Singleton that is a random generator for the game
 */
class Random {
private:
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::uniform_real_distribution<double> dis;

    Random() = default;
public:
    /**
     * @brief Get the instance of the Random generator
     * @return The instance of the Random generator
     */
    static Random &getInstance();

    Random(Random const &) = delete;

    Random &operator=(Random const &) = delete;

    /**
     * @brief Generate a random number between min and max
     * @tparam Number The type of the number
     * @param min The minimum value
     * @param max The maximum value
     * @return The random number
     */
    template<class Number>
    Number randNumber(Number min, Number max) {
        dis = std::uniform_real_distribution<double>(min, max);
        return dis(gen);
    }
};


#endif //DOODLEJUMP_RANDOM_H
