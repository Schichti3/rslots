#include "EventManager.h"

EventManager::EventManager() :
 mMouseX(0),
 mMouseY(0),
 mMouseMove(false),
 mMouseDown(false),
 mMouseUp(false),
 mMouseClick(false),
 mKeyDown(false),
 mKeyUp(false),
 mKeyPress(false)
{

}

int EventManager::RegisterSubscriptions(std::vector<Layer>* layerVec)
{
 for (auto lay = layerVec->begin(); lay != layerVec->end(); lay++)
 {
  std::vector<std::shared_ptr<Element>>* elementVec = lay->GetElementsVecRef(); 
  for (auto el = elementVec->begin(); el != elementVec->end(); el++)
  {
   if((*el)->GetMouseMoveActive())
   {
    //GetTypeAndAdd(mMouseMoveSubscribers, *el);
    mMouseMoveSubscribers.push_back(*el);
   }
   if((*el)->GetMouseDownActive())
   {
    //GetTypeAndAdd(mMouseDownSubscribers, *el);
    mMouseDownSubscribers.push_back(*el);
   }
   if((*el)->GetMouseUpActive())
   {
    mMouseUpSubscribers.push_back(*el);
   }
   if((*el)->GetMouseClickActive())
   {
    mMouseClickSubscribers.push_back(*el);
   }
   if((*el)->GetKeyDownActive())
   {
    mKeyDownSubscribers.push_back(*el);
   }
   if((*el)->GetKeyUpActive())
   {
    mKeyUpSubscribers.push_back(*el);
   }
   if((*el)->GetKeyPressActive())
   {
    mKeyPressSubscribers.push_back(*el);
   }
  }
 }
 return 0;
}

void EventManager::HandleEvents()
{
 CheckEvents();
 NotifySubscribers();  
}

void EventManager::CheckEvents()
{
 CheckMouseClickEvents();
 CheckMouseMove();
 CheckKeyUp();
 CheckKeyDown();
 CheckKeyPress();
}

void EventManager::NotifySubscribers()
{
 if (mMouseMove)
 {
  for (auto pEl = mMouseMoveSubscribers.begin(); pEl != mMouseMoveSubscribers.end(); pEl++)
  {
   (*pEl)->HandleMouseMove(mMouseX, mMouseY);
  }
 }

 if (mMouseDown)
 {
  for (auto pEl = mMouseDownSubscribers.begin(); pEl != mMouseDownSubscribers.end(); pEl++)
  {
   (*pEl)->HandleMouseDown(mMouseX, mMouseY);
  }
 }

 if (mMouseClick)
 {
  for (auto pEl = mMouseUpSubscribers.begin(); pEl != mMouseUpSubscribers.end(); pEl++)
  {
   (*pEl)->HandleMouseClick(mMouseX, mMouseY);
  }
 }

 if (mMouseUp)
 {
  for (auto pEl = mMouseUpSubscribers.begin(); pEl != mMouseUpSubscribers.end(); pEl++)
  {
   (*pEl)->HandleMouseUp(mMouseX, mMouseY);
  }
 }

 if (mKeyDown)
 {
  for (auto pEl = mKeyDownSubscribers.begin(); pEl != mKeyDownSubscribers.end(); pEl++)
  {
   (*pEl)->HandleKeyDown(mDownKeys);
  }
 }

 if (mKeyUp)
 {
  for (auto pEl = mKeyUpSubscribers.begin(); pEl != mKeyUpSubscribers.end(); pEl++)
  {
   (*pEl)->HandleKeyUp(mUpKeys);
  }
 }

 if (mKeyPress)
 {
  for (auto pEl = mKeyPressSubscribers.begin(); pEl != mKeyPressSubscribers.end(); pEl++)
  {
   (*pEl)->HandleKeyPress();
  }
 }
}


void EventManager::CheckMouseClickEvents()
{
 if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
 {
  mMouseDown = true;
  mMouseClick = false;
  mMouseUp = false;
  return;
 }

 if (mMouseDown && IsMouseButtonUp(MOUSE_BUTTON_LEFT))
 {
  mMouseDown = false; 
  mMouseClick = true;
  mMouseUp = true;
  return;
 }

 mMouseClick = false;
 mMouseUp = false;
}

void EventManager::CheckMouseDown()
{
 if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
 {
  mMouseDown = true;
 }
}

void EventManager::CheckMouseUp()
{
 if (mMouseDown && IsMouseButtonUp(MOUSE_BUTTON_LEFT))
 {
  mMouseUp = true;
  mMouseDown = false;
 }
}

void EventManager::CheckMouseClick()
{
 if (mMouseUp)
 {
  mMouseClick = true;
 }
}

void EventManager::CheckMouseMove()
{
 int currentMouseX = GetMouseX();
 int currentMouseY = GetMouseY();

 if (currentMouseX != mMouseX || currentMouseY != mMouseY)
 {
  mMouseX = currentMouseX;
  mMouseY = currentMouseY;
  mMouseMove = true;
 }
 else
 {
  mMouseX = currentMouseX;
  mMouseY = currentMouseY;
  mMouseMove = false;
 }
}

void EventManager::CheckKeyDown()
{
 int keyCode = GetKeyPressed(); 
 if (keyCode)
 {
  mDownKeys.clear();
  while (keyCode)
  {
   mDownKeys.push_back(keyCode);
   keyCode = GetKeyPressed();
  }
  mKeyDown = true;
 }
 else
 {
  mKeyDown = false;
 }
}

void EventManager::CheckKeyUp()
{
 if (!mDownKeys.empty())
 {
  mUpKeys.clear();
  for (auto itKey = mDownKeys.begin(); itKey != mDownKeys.end(); itKey++)
  {
   if (IsKeyReleased(*itKey))
   {
    mUpKeys.push_back(*itKey);
   }
  }
  mKeyUp = true;
 }  
 else
 {
  mKeyUp = false;
 }
}

void EventManager::CheckKeyPress()
{
    
}
