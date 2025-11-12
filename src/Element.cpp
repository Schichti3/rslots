#include "Element.h"
#include <cstring>
#include <cmath>
#include <string>

Element::Element() :
 mType(eElement),
 mPos({0, 0}),
 mWidth(100),
 mHeight(100),
 mVisible(true),
 mElementBehaviour(NoBehaviour()),
 mForm(eRectangle),
 mDrawTint(WHITE)
{
}


Element::Element(float x, float y, int width, int height , eForm form) :
 mType(eElement),
 mPos({x, y}),
 mWidth(width),
 mHeight(height),
 mVisible(true),
 mElementBehaviour(NoBehaviour()),
 mForm(form),
 mDrawTint(WHITE)
{
 static std::string applicationDir = GetApplicationDirectory();
 static std::string assetPath = "../share/assets/play.png";
 static std::string fullPath = applicationDir + assetPath;
 if (FileExists(fullPath.c_str()))
  testure = LoadTexture(fullPath.c_str());
}

Element::Element(Vector2 pos, int width, int height, eForm form) :
 mType(eElement),
 mPos(pos),
 mWidth(width),
 mHeight(height),
 mVisible(true),
 mElementBehaviour(NoBehaviour()),
 mForm(form),
 mDrawTint(WHITE)
{
 static std::string applicationDir = GetApplicationDirectory();
 static std::string assetPath = "../share/assets/Background_Desert.png";
 static std::string fullPath = applicationDir + assetPath;
 if (FileExists(fullPath.c_str()))
  testure = LoadTexture(fullPath.c_str());
}

Element::~Element()
{}

void Element::Draw()
{
 Rectangle source = { 0, 0, (float)testure.width, (float)testure.height };
 Rectangle dest = { mPos.x, mPos.y, (float)mWidth, (float)mHeight };
 Vector2 origin = { 0, 0 };
 float rotation = 0.0f;
 DrawTexturePro(testure, source, dest, origin, rotation, mDrawTint);
}

void Element::SetPos(float x, float y)
{
 mPos = {x, y};
}
void Element::SetPos(Vector2& pos)
{
 mPos = pos;
}
void Element::SetX(float x)
{
 mPos.x = x;
}
void Element::SetY(float y)
{
 mPos.y = y;
}
void Element::SetWidth(int width)
{
 mWidth = width;
}
void Element::SetHeight(int height)
{
 mHeight = height;
}
void Element::SetExecuteCallback(std::function<void(int, Element*)> cb)
{
 mExecute = cb;
}
void Element::SetDrawTint(Color color)
{
 mDrawTint = color;
}

void Element::HandleMouseMove(int mouseX, int mouseY)
{
 if(MouseInteractionAllowed(mouseX, mouseY))
 {
  //TraceLog(LOG_INFO, "Element MouseMove");
 }
}

void Element::HandleMouseDown(int mouseX, int mouseY)
{
 if(MouseInteractionAllowed(mouseX, mouseY))
 {
  TraceLog(LOG_INFO, "Element MouseDown");
 }
}

void Element::HandleMouseUp(int mouseX, int mouseY)
{
 if(MouseInteractionAllowed(mouseX, mouseY))
 {
  TraceLog(LOG_INFO, "Element MouseUp");
 }
}

void Element::HandleMouseClick(int mouseX, int mouseY)
{
 if(MouseInteractionAllowed(mouseX, mouseY))
 {
  TraceLog(LOG_INFO, "Element MouseClick");
 }
}

void Element::HandleKeyDown(const std::vector<int>& keys)
{
 if (!mVisible)
 {
  return;
 }

    //int newSize = strlen(mText) + 2;
    //char* newText = new char[newSize];

    // Copy the original string and append the character
    //strcpy(newText, mText);
    //newText[strlen(mText)] = (char)keys.back();
    //newText[newSize - 1] = '\0';

    // Assign back to mText (if allowed, after casting away const)
    //mText = newText;
}

void Element::HandleKeyUp(const std::vector<int>& keys)
{
 if (!mVisible)
 {
  return;
 }
    
}

void Element::HandleKeyPress()
{
 if (!mVisible)
 {
  return;
 }
    
}

bool Element::GetMouseMoveActive()
{
 return mElementBehaviour.MouseMove;
}

bool Element::GetMouseClickActive()
{
 return mElementBehaviour.MouseClick;
}

bool Element::GetMouseDownActive()
{
 return mElementBehaviour.MouseDown;
}

bool Element::GetMouseUpActive()
{
 return mElementBehaviour.MouseUp;
}

bool Element::GetKeyDownActive()
{
 return mElementBehaviour.KeyDown;
}

bool Element::GetKeyUpActive()
{
 return mElementBehaviour.KeyUp;
}

bool Element::GetKeyPressActive()
{
 return mElementBehaviour.KeyPress;
}

eElementType Element::GetType()
{
 return mType;
}

float Element::GetX()
{
 return mPos.x;
}
float Element::GetY()
{
 return mPos.y;
}
int Element::GetWidth()
{
 return mWidth;
}
int Element::GetHeight()
{
 return mHeight;
}

bool Element::MouseInHitbox(int mouseX, int mouseY)
{
 switch (mForm)
 {
  case eRectangle:
   if (mouseX > mPos.x && mouseX < mPos.x + mWidth &&  
       mouseY > mPos.y && mouseY < mPos.y + mHeight)
   {
    return true;
   }
  break;
  case eCircle:
  {
   int haltWidth = mWidth / 2;
   int halfHeight = mHeight / 2;
   int centerX = (int)mPos.x + haltWidth;
   int centerY = (int)mPos.y + halfHeight;
   int radius = mHeight / 2;
   int distanceSquared = std::pow(mouseX - centerX, 2) + std::pow(mouseY - centerY, 2);
   return distanceSquared <= std::pow(radius, 2);
  }
  break;
  case eTriangle:
  //schwiiierig
  break;
 }

 return false;
}

bool Element::MouseInteractionAllowed(int mouseX, int mouseY)
{
 if (!mVisible)
 {
  return false;  
 }

 if (!MouseInHitbox(mouseX, mouseY))
 {
  return false;  
 }

 return true;
}
