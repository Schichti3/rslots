#pragma once

#include <filesystem>
#include <map>

class TextureManager
{
 public:
  TextureManager(std::filesystem::path assetsDirectory);
 private:
  std::map<std::string, std::filesystem::path> mAssets;
};