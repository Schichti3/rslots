#include "Layer.h"

Layer::Layer()
{}

Layer::Layer(bool visible, std::vector<std::shared_ptr<Element>> elements) : 
 mElements(elements),
 mVisible(visible)
{
}

Layer::~Layer()
{
}

void Layer::Update()
{
 if (mVisible)
 {
  Draw();
 }
}

void Layer::Draw()
{
 for (auto el = mElements.begin(); el != mElements.end(); el++)
 {
  (*el)->Draw();
 }
}

void Layer::SetVisible(bool visible)
{
 mVisible = visible;
}

std::vector<std::shared_ptr<Element>>* Layer::GetElementsVecRef()
{
 return &mElements;
}