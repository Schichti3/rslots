#include "GameLogicManager.h"

GameLogicManager::GameLogicManager()
{}

void GameLogicManager::ProvideElementsWithLogic(std::vector<Layer>* layerVec)
{
 for (auto lay = layerVec->begin(); lay != layerVec->end(); lay++)
 {
  std::vector<std::shared_ptr<Element>>* elementVec = lay->GetElementsVecRef(); 
  for (auto el = elementVec->begin(); el != elementVec->end(); el++)
  {
   (*el)->SetExecuteCallback(ExecuteLogic);
  }
 }
}

void GameLogicManager::ExecuteLogic(int functionId, Element* sender)
{
 switch (functionId)
 {
  case 1:
  {
   sender->SetY(0);
   sender->SetX(0);
  }
  break;
  case 2:
  break;
  case 3:
  break;
  case 4:
  break;
  case 5:
  break;
  default:
   return;
  break;
 }
}