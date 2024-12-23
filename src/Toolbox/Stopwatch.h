//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_STOPWATCH_H
#define DOODLEJUMP_STOPWATCH_H

/**
 * @file Stopwatch.h
 * @brief The header file for the Stopwatch class
 */

#include <chrono>

using TimePoint = std::chrono::time_point<std::chrono::high_resolution_clock>;

/**
 * @class Stopwatch
 * @brief Singleton that serves as stopwatch for the game
 */
class Stopwatch {
private:
    /**
     * The start time of the stopwatch
     */
  TimePoint start;

    /**
     * @brief Get the current time
     * @return The current time
     */
  static TimePoint getCurrentTime();

    /**
     * @brief Private constructor for the Stopwatch
     */
  Stopwatch();

public:
  /**
   * @brief Get the instance of the Stopwatch
   * @return The instance of the Stopwatch
   */
  static Stopwatch &getInstance();

  /**
   * @brief Delete the copy constructor
   */
  Stopwatch(Stopwatch const &) = delete;

  /**
   * @brief Delete the assignment operator
   */
  Stopwatch &operator=(Stopwatch const &) = delete;

  /**
   * @brief Get the duration of the stopwatch
   * @tparam Time The type of the duration
   * @return The duration of the stopwatch
   */
  template <class Time> Time getDuration() {
    return std::chrono::duration_cast<Time>(getCurrentTime() - start);
  }

  /**
   * @brief Reset the stopwatch
   */
  void reset();
};

#endif // DOODLEJUMP_STOPWATCH_H
