#pragma once
#include <array>
#include "Layer.h"

#define LAYER_COUNT 4


class PredefinedLayers
{
 public:
  PredefinedLayers();

  //define needed Layers here
  std::array<Layer, LAYER_COUNT> AllLayers;
  Layer Background;
  Layer Reels;
  Layer ReelsFrame;
  Layer Menu;
};
