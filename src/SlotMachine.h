#pragma once
#include <map>
#include <array>
#include <vector>

#include "Symbol.h"

#define COL_COUNT 5
#define ROW_COUNT 3

class SlotMachine
{
 public:
  SlotMachine();
  std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT> Spin(int& wallet);

  void SetMoneyPerSpin(int money);

 private:
  unsigned int mMoneyPerSpin;  //money in european cent
  unsigned int mActiveLines;
  bool mFreeSpinsActive;
  unsigned int mFreeSpinsCount;
  unsigned int mAlreadyUsedFreeSpins;

  unsigned int mWinOnSpin;
  unsigned int mTotalFreeSpinWin;

  void InitLines();
  std::map<int, std::array<int, COL_COUNT>> mLines;  

  Symbol* GetSymbol(int rdGenOutcome);

  void DetermineWins(const std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT>& spinResult);

  void DetermineFreeSpinWins(const std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT>& spinResult);

  bool CheckForFreeSpins(const std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT>& spinResult);

  std::vector<Symbol*> mAvailableSymbolForFreeSpins;
  std::vector<Symbol*> mUsedFreeSpinSymbols;
  void InitFreeSpinSymbols();
  void RollFreeSpinSymbol();
  void ResetFreeSpins();

  
};