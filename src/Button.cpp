#include "Button.h"

Button::Button() :
 Element(),
 mMouseFunctionIds(MouseFunctionIDs(0,0,0,0))
{
 mElementBehaviour = MouseOnly();
 mType = eButton;
}

Button::Button(float x, float y, int width, int height, eForm form, MouseFunctionIDs mouseFunctionIds) :
 Element(x, y, width, height, form),
 mMouseFunctionIds(mouseFunctionIds)
{
 mElementBehaviour = MouseOnly();
 mType = eButton;
}

Button::Button(Vector2 pos, int width, int height, eForm form, MouseFunctionIDs mouseFunctionIds) : 
 Element(pos, width, height, form),
 mMouseFunctionIds(mouseFunctionIds)
{
 mElementBehaviour = MouseOnly();
 mType = eButton;
}

void Button::HandleMouseMove(int mouseX, int mouseY)
{
 if (MouseInteractionAllowed(mouseX, mouseY))
 {
  mExecute(mMouseFunctionIds.MouseMove, this);
 }
}

void Button::HandleMouseDown(int mouseX, int mouseY)
{
 if (MouseInteractionAllowed(mouseX, mouseY))
 {
  mExecute(mMouseFunctionIds.MouseDown, this);
 }
}

void Button::HandleMouseUp(int mouseX, int mouseY)
{
 if (MouseInteractionAllowed(mouseX, mouseY))
 {
  mExecute(mMouseFunctionIds.MouseUp, this);
 }
}

void Button::HandleMouseClick(int mouseX, int mouseY)
{
 if (MouseInteractionAllowed(mouseX, mouseY))
 {
  mExecute(mMouseFunctionIds.MouseClick, this);
 }
}
