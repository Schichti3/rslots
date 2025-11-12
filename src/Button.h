#pragma once
#include "Element.h"

class Button : public Element
{
 public:
  Button();
  Button(float x, float y, int width, int height, eForm form, MouseFunctionIDs mouseFunctionIds);
  Button(Vector2 pos, int width, int height, eForm form, MouseFunctionIDs mouseFunctionIds);

  void HandleMouseMove(int mouseX, int mouseY);
  void HandleMouseDown(int mouseX, int mouseY);
  void HandleMouseUp(int mouseX, int mouseY);
  void HandleMouseClick(int mouseX, int mouseY);
 private:
  MouseFunctionIDs mMouseFunctionIds;
};