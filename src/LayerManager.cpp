#include "LayerManager.h"
#include "PredefinedLayers.h"

LayerManager::LayerManager()
{

}

LayerManager::~LayerManager()
{

}

std::vector<Layer>* LayerManager::LoadLayers()
{
 PredefinedLayers pdl;
 mLayers.reserve(pdl.AllLayers.size());
 for (auto predefLay = pdl.AllLayers.begin(); predefLay != pdl.AllLayers.end(); predefLay++)
 {
  mLayers.emplace_back(*predefLay);
 }

 return &mLayers;   
}

void LayerManager::UpdateAllLayers()
{
 for (auto lay = mLayers.begin(); lay != mLayers.end(); lay++)
 {
  lay->Update();
 }   
}