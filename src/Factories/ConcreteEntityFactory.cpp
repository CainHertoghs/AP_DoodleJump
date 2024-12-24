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

std::unique_ptr<Player> ConcreteEntityFactory::createPlayer() {
  // Create a player
  std::unique_ptr<Player> player =
      std::make_unique<Player>(Utils::playerWidth, Utils::playerHeight,
                               Utils::playerStartX, Utils::playerStartY);

  // Create a player view
  std::shared_ptr<PlayerView> playerView = std::make_shared<PlayerView>();

  // Add the player view to the game
  Game::getInstance().setPlayerView(playerView);

  // Add the player view to the player and update the views and hitbox
  player->addView(playerView);
  player->updateViews();
  player->updateHitBox();

  return std::move(player);
}

std::unique_ptr<Platform>
ConcreteEntityFactory::createPlatform(double x, double y,
                                      PlatformType platformType) {
  // Create a platform
  std::unique_ptr<Platform> platform = nullptr;

  // Create a platform view
  std::shared_ptr<PlatformView> platformView =
      std::make_shared<PlatformView>(platformType);

  // Add the platform view to the game
  Game::getInstance().addPlatformView(platformView);

  // Create a platform based on the platform type
  switch (platformType) {
  case PlatformType::STATIC:
    platform = std::make_unique<staticPlatform>(Utils::platformWidth,
                                                Utils::platformHeight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return std::move(platform);
  case PlatformType::HORIZONTAL:
    platform = std::make_unique<horizontalPlatform>(
        Utils::platformWidth, Utils::platformHeight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return std::move(platform);
  case PlatformType::VERTICAL:
    platform = std::make_unique<verticalPlatform>(Utils::platformWidth,
                                                  Utils::platformHeight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return std::move(platform);
  case PlatformType::TEMPORARY:
    platform = std::make_unique<temporaryPlatform>(Utils::platformWidth,
                                                   Utils::platformHeight, x, y);
    platform->addView(platformView);
    platform->updateViews();
    return std::move(platform);
  default:
    // Should never reach here
    return nullptr;
  }
}

std::unique_ptr<BGTile> ConcreteEntityFactory::createBGTile(double x,
                                                            double y) {
  // Create a background tile
  std::unique_ptr<BGTile> bgTile =
      std::make_unique<BGTile>(Utils::windowWidth, Utils::windowHeight, x, y);

  // Create a background tile view
  std::shared_ptr<BGTileView> bgTileView = std::make_shared<BGTileView>();

  // Add the background tile view to the game
  Game::getInstance().addBGTileView(bgTileView);

  // Add the background tile view to the background tile and update the views
  bgTile->addView(bgTileView);
  bgTile->updateViews();

  return std::move(bgTile);
}

std::shared_ptr<Bonus> ConcreteEntityFactory::createBonus(double x, double y,
                                                          BonusType bonusType) {
  // Create a bonus
  std::shared_ptr<Bonus> bonus;

  // Create a bonus view
  std::shared_ptr<BonusView> bonusView = std::make_shared<BonusView>(bonusType);

  // Add the bonus view to the game
  Game::getInstance().addBonusView(bonusView);

  // Create a bonus based on the bonus type
  switch (bonusType) {
  case SPRING:
    bonus = std::make_shared<Spring>(Utils::platformWidth,
                                     Utils::platformHeight, x, y);
    bonus->addView(bonusView);
    bonus->updateViews();
    return bonus;
  case JETPACK:
    bonus = std::make_shared<Jetpack>(Utils::platformWidth,
                                      Utils::platformHeight, x, y);
    bonus->addView(bonusView);
    bonus->updateViews();
    return bonus;
  default:
    // Should never reach here
    return nullptr;
  }
}
