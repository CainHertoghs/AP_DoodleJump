//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SFML_H
#define DOODLEJUMP_SFML_H

/**
 * @file Sfml.h
 * @brief The Sfml class
 */

#include <SFML/Graphics.hpp>

/**
 * @class Sfml
 * @brief Singleton class for SFML
 */
class Sfml {
public:
    /**
     * @brief Get the instance of the Sfml class
     * @return The instance of the Sfml class
     */
    static Sfml &getInstance();

    Sfml(const Sfml &) = delete;

    Sfml &operator=(const Sfml &) = delete;

    void createWindow(int width, int height);

    sf::RenderWindow window;
private:
    Sfml() = default;

    ~Sfml() = default;
};


#endif //DOODLEJUMP_SFML_H
