#pragma once

#include<string>

enum class LoadResult{Loaded,Missing,Failed};

LoadResult loadGame(std::string &error);
bool saveGame(std::string &error);
