#include "TextureManager.h"


TextureManager::TextureManager(std::filesystem::path assetsDirectory)
{
 if(std::filesystem::exists(assetsDirectory))
 {
  for (const auto& entry : std::filesystem::recursive_directory_iterator(assetsDirectory)) 
  {
   if (std::filesystem::is_regular_file(entry)) 
   {
    std::filesystem::path ext = entry.path().extension();
    if (ext == ".png" || ext == ".jpg" || ext == ".jpeg") 
    {
     mAssets[entry.path().stem().string()] = entry.path();
    }
   }
  }
 }
}