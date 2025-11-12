#include "PredefinedLayers.h"
#include "Element.h"
#include "Button.h"
#include "Enums.h"


PredefinedLayers::PredefinedLayers()
{
 Background =  Layer(
 true,
 {std::make_shared<Element>(Vector2({0,0}), 1280, 720, eRectangle)}
 );

 Reels =  Layer(
 true,
 {}
 );

 ReelsFrame =  Layer(
 true,
 {}
 );

 Menu =  Layer(
 true,
 {std::make_shared<Button>(1080, 520, 100, 100, eCircle, MouseFunctionIDs(2,1,0,0))}
 );

 AllLayers = {Background, Reels, ReelsFrame, Menu};
}




