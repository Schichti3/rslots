#pragma once
#include "Element.h"
#include "Layer.h"
#include <raylib.h>
//#include "SlotMachine.h"

class GameLogicManager
{
 public:
  GameLogicManager();
  void ProvideElementsWithLogic(std::vector<Layer>* layerVec);
 private:
  static void ExecuteLogic(int functionId, Element* sender);

  //SlotMachine mSlotMachine;
};
