//
// Created by cain on 8/12/24.
//

#include "ConcreteEntityFactory.h"
#include "../Entities/BGTile.h"
#include "../Entities/Bonus.h"
#include "../Entities/Platform.h"
#include "../Entities/Player.h"
#include "../Game/Game.h"
#include "../Views/BGTileView.h"
#include "../Views/BonusView.h"
#include "../Views/PlatformView.h"
#include "../Views/PlayerView.h"
#include "../utils.h"

std::shared_ptr<Player> ConcreteEntityFactory::createPlayer() {
  std::shared_ptr<Player> player =
      std::make_shared<Player>(Utils::playerWidth, Utils::playerHeight,
                               Utils::playerStartX, Utils::playerStartY);
  std::shared_ptr<PlayerView> playerView = std::make_shared<PlayerView>();
  Game::getInstance().setPlayerView(playerView);
  player->addView(playerView);
  player->updateViews();
  player->updateHitBox();
  return player;
}

std::shared_ptr<Platform>
ConcreteEntityFactory::createPlatform(float x, float y,
                                      PlatformType platformType) {
  std::shared_ptr<Platform> platform;
  std::shared_ptr<PlatformView> platformView =
      std::make_shared<PlatformView>(platformType);
  Game::getInstance().addPlatformView(platformView);
  switch (platformType) {
  case PlatformType::STATIC:
    platform = std::make_shared<staticPlatform>(Utils::platformwidth,
                                                Utils::platformheight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return platform;
  case PlatformType::HORIZONTAL:
    platform = std::make_shared<horizontalPlatform>(
        Utils::platformwidth, Utils::platformheight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return platform;
  case PlatformType::VERTICAL:
    platform = std::make_shared<verticalPlatform>(Utils::platformwidth,
                                                  Utils::platformheight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return platform;
  case PlatformType::TEMPORARY:
    platform = std::make_shared<temporaryPlatform>(Utils::platformwidth,
                                                   Utils::platformheight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return platform;
  default:
    return nullptr;
  }
}

std::shared_ptr<BGTile> ConcreteEntityFactory::createBGTile(float x, float y) {
  std::shared_ptr<BGTile> bgTile =
      std::make_shared<BGTile>(Utils::windowWidth, Utils::windowHeight, x, y);
  std::shared_ptr<BGTileView> bgTileView = std::make_shared<BGTileView>();
  Game::getInstance().addBGTileView(bgTileView);
  bgTile->addView(bgTileView);
  bgTile->updateViews();
  return bgTile;
}

std::shared_ptr<Bonus> ConcreteEntityFactory::createBonus(float x, float y,
                                                          BonusType bonusType) {
  std::shared_ptr<Bonus> bonus;
  std::shared_ptr<BonusView> bonusView = std::make_shared<BonusView>(bonusType);
  Game::getInstance().addBonusView(bonusView);
  switch (bonusType) {
  case SPRING:
    bonus = std::make_shared<Spring>(Utils::platformwidth,
                                     Utils::platformheight, x, y);
    bonus->addView(bonusView);
    bonus->updateViews();
    return bonus;
  case JETPACK:
    bonus = std::make_shared<Jetpack>(Utils::platformwidth,
                                      Utils::platformheight, x, y);
    bonus->addView(bonusView);
    bonus->updateViews();
    return bonus;
  default:
    return nullptr;
  }
}
