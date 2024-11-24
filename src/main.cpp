//
// Created by cain on 14/11/24.
//

#include <iostream>
#include "Toolbox/Random.h"
#include "Toolbox/Stopwatch.h"

int main(int argc, char *argv[])
{
    Random& rand = Random::getInstance();
    Stopwatch& watch = Stopwatch::getInstance();
    std::cout << rand.randNumber<int>(0, 10) << std::endl;
    std::cout << watch.getDuration<std::chrono::microseconds>().count() << std::endl;
    watch.reset();
    std::cout << watch.getDuration<std::chrono::nanoseconds>().count() << std::endl;
    return 0;
}
