#pragma once
#include <vector>
#include <memory>
#include "Element.h"
#include "Button.h"

class Layer
{
 public:
  Layer();
  Layer(bool visible, std::vector<std::shared_ptr<Element>> elements);
  ~Layer();
  void Update();
  void SetVisible(bool visible);

  std::vector<std::shared_ptr<Element>>* GetElementsVecRef();
 private:
  void Draw();

  std::vector<std::shared_ptr<Element>> mElements;
  bool mVisible;
};