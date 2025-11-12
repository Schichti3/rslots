#pragma once
#include <vector>

#include <raylib.h>
#include "Element.h"
#include "Layer.h"
#include "Button.h"

class EventManager
{
 public:
  EventManager();
  int RegisterSubscriptions(std::vector<Layer>* layerVec);
  void HandleEvents();
 private:
  void CheckEvents();
  void NotifySubscribers();
  void CheckMouseDown();
  void CheckMouseUp();
  void CheckMouseMove();
  void CheckMouseClick();
  void CheckKeyDown();
  void CheckKeyUp();
  void CheckKeyPress();

  void CheckMouseClickEvents();


  int mMouseX;
  int mMouseY;

  std::vector<int> mDownKeys;
  std::vector<int> mUpKeys;

  bool mMouseMove;
  bool mMouseDown;
  bool mMouseUp;
  bool mMouseClick;
  bool mKeyDown;
  bool mKeyUp;
  bool mKeyPress;

  std::vector<std::shared_ptr<Element>> mMouseMoveSubscribers;
  std::vector<std::shared_ptr<Element>> mMouseClickSubscribers;
  std::vector<std::shared_ptr<Element>> mMouseDownSubscribers;
  std::vector<std::shared_ptr<Element>> mMouseUpSubscribers;
  std::vector<std::shared_ptr<Element>> mKeyDownSubscribers;
  std::vector<std::shared_ptr<Element>> mKeyUpSubscribers;
  std::vector<std::shared_ptr<Element>> mKeyPressSubscribers;

};
