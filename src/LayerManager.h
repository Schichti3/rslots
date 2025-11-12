#pragma once
#include <vector>
#include <functional>

#include "Layer.h"

class LayerManager
{
 public:
  LayerManager();
  ~LayerManager();
  std::vector<Layer>* LoadLayers();
  void UpdateAllLayers();
 private:
  std::vector<Layer> mLayers;
};