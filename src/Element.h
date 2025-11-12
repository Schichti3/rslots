#pragma once
#include <raylib.h>
#include <vector>
#include <functional>

#include "Enums.h"
#include "Structs.h"

class Element
{
 public:
  Element();
  Element(float x, float y, int width, int height, eForm form);
  Element(Vector2 pos, int width, int height, eForm form);
  virtual ~Element();
  virtual void Draw();

  void SetPos(float x, float y);
  void SetPos(Vector2& pos);
  void SetX(float x);
  void SetY(float y);
  void SetWidth(int width);
  void SetHeight(int height);

  void SetExecuteCallback(std::function<void(int, Element*)> cb);

  void SetDrawTint(Color color);

  virtual void HandleMouseMove(int mouseX, int mouseY);
  virtual void HandleMouseDown(int mouseX, int mouseY);
  virtual void HandleMouseUp(int mouseX, int mouseY);
  virtual void HandleMouseClick(int mouseX, int mouseY);

  virtual void HandleKeyDown(const std::vector<int>& keys);
  virtual void HandleKeyUp(const std::vector<int>& keys);
  virtual void HandleKeyPress();

  bool GetMouseMoveActive();
  bool GetMouseClickActive();
  bool GetMouseDownActive();
  bool GetMouseUpActive();
  bool GetKeyDownActive();
  bool GetKeyUpActive();
  bool GetKeyPressActive();

  eElementType GetType();
  float GetX();
  float GetY();
  int GetWidth();
  int GetHeight();

 private:
  bool MouseInHitbox(int mouseX, int mouseY);
 protected:
  bool MouseInteractionAllowed(int mouseX, int mouseY);

  std::function<void(int, Element*)> mExecute;

  eElementType mType;

  Vector2 mPos;
  
  unsigned int mWidth;
  unsigned int mHeight;

  bool mVisible;

  Texture2D testure;
  ElementBehaviour mElementBehaviour;
  eForm mForm;
  Color mDrawTint;
};
