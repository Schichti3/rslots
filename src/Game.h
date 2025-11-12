#pragma once
#include <raylib.h>
#include "Layer.h"
#include "LayerManager.h"
#include "EventManager.h"
#include "GameLogicManager.h"

class Game
{
 public:
  Game();
  Game(int windowWidth, int windowHeight, const char* windowName);
  void Run();

 private:
  int LoadLayers();
  void HandleKeys();
  void Update();

  LayerManager mLayerManager;
  EventManager mEventManager;
  GameLogicManager mGameLogicManager;

  int mWindowWith;
  int mWindowHeight;
  const char* mWindowName;
};
