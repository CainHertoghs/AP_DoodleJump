//
// Created by cain on 8/12/24.
//

#include "ConcreteEntityFactory.h"
#include "../Entities/Player.h"
#include "../Entities/Platform.h"
#include "../Entities/BGTile.h"
#include "../Entities/Bonus.h"
#include "../Views/PlayerView.h"
#include "../Game/Game.h"
#include "../utils.h"

std::shared_ptr<Player> ConcreteEntityFactory::createPlayer() {
    std::shared_ptr<Player> player = std::make_shared<Player>(Utils::playerWidth, Utils::platformheight, Utils::playerStartX, Utils::playerStartY, Utils::playerImageLeft);
    std::shared_ptr<PlayerView> playerView = std::make_shared<PlayerView>();
    Game::getInstance().setPlayerView(playerView);
    player->addView(playerView);
    return player;
}

std::shared_ptr<Platform> ConcreteEntityFactory::createPlatform(PlatformType platformType) {
    switch (platformType) {
        case STATIC:
            return std::make_shared<staticPlatform>(Utils::platformwidth, Utils::platformheight, 0, 0, Utils::greenPlatformImage);
        case HORIZONTAL:
            return std::make_shared<horizontalPlatform>(Utils::platformwidth, Utils::platformheight, 0, 0, Utils::bluePlatformImage);
        case VERTICAL:
            return std::make_shared<verticalPlatform>(Utils::platformwidth, Utils::platformheight, 0, 0, Utils::yellowPlatformImage);
        case TEMPORARY:
            return std::make_shared<temporaryPlatform>(Utils::platformwidth, Utils::platformheight, 0, 0, Utils::redPlatformImage);
        default:
            return nullptr;
    }
}

std::shared_ptr<BGTile> ConcreteEntityFactory::createBGTile() {
    return std::make_shared<BGTile>(Utils::windowWidth, Utils::windowHeight, 0, 0, "background.png");
}

std::shared_ptr<Bonus> ConcreteEntityFactory::createBonus(BonusType bonusType) {
    switch (bonusType) {
        case SPRING:
            return std::make_shared<Spring>(Utils::platformwidth, Utils::platformheight, 0, 0, "spring.png");
        case JETPACK:
            return std::make_shared<Jetpack>(Utils::platformwidth, Utils::platformheight, 0, 0, "jetpack.png");
        default:
            return nullptr;
    }
}
