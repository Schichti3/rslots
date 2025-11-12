#pragma once


struct ElementBehaviour
{
 //Mouse
 bool MouseMove;
 bool MouseClick;
 bool MouseDown;
 bool MouseUp;

 //Keyboard
 bool KeyDown;
 bool KeyUp;
 bool KeyPress;

 ElementBehaviour(bool mouseMove = false, bool mouseClick = false, bool mouseDown = false, bool mouseUp = false,
                  bool keyDown = false, bool keyUp = false, bool keyPress = false) : 
                   MouseMove(mouseMove), MouseClick(mouseClick), MouseDown(mouseDown), MouseUp(mouseUp),
                   KeyDown(keyDown), KeyUp(keyUp), KeyPress(keyPress) 
 {}
};

struct NoBehaviour : public ElementBehaviour
{
 NoBehaviour() : 
  ElementBehaviour(false, false, false, false, false, false, false) 
 {}
};

struct MouseOnly : public ElementBehaviour
{
 MouseOnly() : 
  ElementBehaviour(true, true, true, true, false, false, false) 
 {}
};

struct KeyboardOnly : public ElementBehaviour
{
 KeyboardOnly() : 
  ElementBehaviour(false, false, false, false, true, true, true) 
 {}
};

struct MouseAndKeyboard : public ElementBehaviour
{
 MouseAndKeyboard() : 
  ElementBehaviour(true, true, true, true, true, true, true) 
 {}
};


struct MouseFunctionIDs
{
 unsigned int MouseMove;
 unsigned int MouseClick;
 unsigned int MouseDown;
 unsigned int MouseUp;

 MouseFunctionIDs(unsigned int mouseMove = 0, unsigned int mouseClick = 0, 
                  unsigned int mouseDown = 0, unsigned int mouseUp = 0) :
                   MouseMove(mouseMove), MouseClick(mouseClick),
                   MouseDown(mouseDown), MouseUp(mouseUp)
 {}
};

struct KeyboardFunctionIDs
{
 unsigned int KeyDown;
 unsigned int KeyUp;
 unsigned int KeyPress;

 KeyboardFunctionIDs(unsigned int keyDown = 0, unsigned int keyUp = 0, 
                     unsigned int keyPress = 0) :
                      KeyDown(keyDown), KeyUp(keyUp),
                      KeyPress(keyPress)
 {}
};