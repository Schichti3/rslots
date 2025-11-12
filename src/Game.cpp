#include "Game.h"


Game::Game() : 
 mWindowWith(1280), mWindowHeight(720), mWindowName("RSlots")
{
 InitWindow(mWindowWith, mWindowHeight, mWindowName);

 std::vector<Layer>* layersRef = mLayerManager.LoadLayers();

 mEventManager.RegisterSubscriptions(layersRef);
 mGameLogicManager.ProvideElementsWithLogic(layersRef);
}


Game::Game(int windowWidth, int windowHeight, const char* windowName) : 
           mWindowWith(windowWidth), mWindowHeight(windowHeight), mWindowName(windowName)
{
 InitWindow(mWindowWith, mWindowHeight, mWindowName);

 std::vector<Layer>* layersRef = mLayerManager.LoadLayers();

 mEventManager.RegisterSubscriptions(layersRef);
 mGameLogicManager.ProvideElementsWithLogic(layersRef);
}


void Game::Run()
{

 SetTargetFPS(60);
 while (!WindowShouldClose())
 {
  BeginDrawing();
  ClearBackground(BLACK);
  Update();
  EndDrawing();
 }
}

void Game::Update()
{
 mEventManager.HandleEvents();
 mLayerManager.UpdateAllLayers();
}