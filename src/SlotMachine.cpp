#include "SlotMachine.h"
#include <iostream>
#include <random>
#include <algorithm>

SlotMachine::SlotMachine()
{
 InitLines();
 ResetFreeSpins();

 mMoneyPerSpin = 10;
 mActiveLines = 10;

}

std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT> SlotMachine::Spin(int& wallet)
{
 mWinOnSpin = 0;
 std::cout << "\n";
 

 if (!mFreeSpinsActive)
 {
  wallet -= mMoneyPerSpin;
  std::cout << "Spinning with: " << mMoneyPerSpin << " Cent\n\n";
 } 
 else
 {
  std::cout << "Spinning free spin.\n\n";
 }
 
 std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT> outcome;
 
 for (int c = 0; c < COL_COUNT; c++)
 {
  std::array<int, 2> usedSymbolIds = {0, 0};
  for (long long unsigned int r = 0; r < ROW_COUNT; r++)
  {
   std::random_device rd;
   std::mt19937 gen(rd());
   std::uniform_int_distribution<> distr(1, 10000);
   int random_number = distr(gen);
   Symbol* pResultSymbol = GetSymbol(random_number); 

   bool retrySymbolRoll = false;
   for(long long unsigned int i = 0; i < usedSymbolIds.size(); i++)
   {
    if (pResultSymbol->Id == usedSymbolIds[i])
    {
     retrySymbolRoll = true;
    }
   }

   if (retrySymbolRoll)
   {
    r--;
    continue;
   }

   outcome[r][c] = pResultSymbol;

   if (r < usedSymbolIds.size())
   {
    usedSymbolIds[r] = pResultSymbol->Id;
   }
  }
 }


 //zum testen //freispiele forcen
 //outcome[0][0] = &Symbol_9;
 //outcome[0][1] = &Symbol_9;
 //outcome[0][2] = &Symbol_9;


 //Draw Slot
 std::cout << "*--------------------------------------------------*\n";
 for (int coutR = 0; coutR < ROW_COUNT; coutR++)
 {
  std::cout << "|\t";
  for (int coutC = 0; coutC < COL_COUNT; coutC++)
  {
   std::cout << outcome[coutR][coutC]->Name << "\t";
  }
  std::cout << "   |\n";
 }
 std::cout << "*--------------------------------------------------*\n";

 DetermineWins(outcome);

 if (mFreeSpinsActive && mAlreadyUsedFreeSpins < mFreeSpinsCount)
 {
  DetermineFreeSpinWins(outcome);
  mTotalFreeSpinWin += mWinOnSpin;
  mAlreadyUsedFreeSpins++;
 }

 if (CheckForFreeSpins(outcome) && !mAvailableSymbolForFreeSpins.empty())
 {
  std::cout << "\n\n";
  std::cout << "   **    **    **    **    **    **    **    **    **    **    **    **  \n" 
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "                                                                         \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n"
            << "   **    **    **    **    **    **    **    **    **    **    **    **  \n\n";
  std::cout << "\nEs wurden Freispiele gewonnen.\n";
  std::cout << "Enter druecken, um das Symbol zu rollen...";
  std::cin.get();
  RollFreeSpinSymbol();
  mFreeSpinsCount += 8;

  mFreeSpinsActive = true;
 }

 std::cout << "Total cents won: " << mWinOnSpin << "\n\n";

 if (mFreeSpinsActive)
 {
  std::cout << "Verwendete Freispiele: " << mAlreadyUsedFreeSpins << "/" << mFreeSpinsCount << "\n\n";
 }

 if (mFreeSpinsActive && mAlreadyUsedFreeSpins == mFreeSpinsCount)
 {
  std::cout << "Freispiele sind vorbei!\n";
  std::cout << "Es wurden insgesamt: " << mTotalFreeSpinWin << " Cent gewonnen!\n\n";
  ResetFreeSpins();
 }

 std::cout << "######################################################";
 std::cout << "\n\n";

 wallet += mWinOnSpin;
 return outcome;
}

void SlotMachine::SetMoneyPerSpin(int money)
{
 mMoneyPerSpin = money;
}

void SlotMachine::InitLines()
{
 mLines.insert({1,  std::array<int, COL_COUNT>({1, 1, 1, 1, 1})});
 mLines.insert({2,  std::array<int, COL_COUNT>({0, 0, 0, 0, 0})});
 mLines.insert({3,  std::array<int, COL_COUNT>({2, 2, 2, 2, 2})});
 mLines.insert({4,  std::array<int, COL_COUNT>({0, 1, 2, 1, 0})});
 mLines.insert({5,  std::array<int, COL_COUNT>({2, 1, 0, 1, 2})});
 mLines.insert({6,  std::array<int, COL_COUNT>({1, 0, 0, 0, 1})});
 mLines.insert({7,  std::array<int, COL_COUNT>({1, 2, 2, 2, 1})});
 mLines.insert({8,  std::array<int, COL_COUNT>({0, 0, 1, 2, 2})});
 mLines.insert({9,  std::array<int, COL_COUNT>({2, 2, 1, 0, 0})});
 mLines.insert({10, std::array<int, COL_COUNT>({1, 2, 1, 0, 1})});
}

Symbol* SlotMachine::GetSymbol(int rdGenOutcome)
{
 Symbol* pSymbol; 
 pSymbol = &Symbol_0;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_1;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_2;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_3;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_4;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_5;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_6;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_7;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_8;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 pSymbol = &Symbol_9;
 if (rdGenOutcome >= pSymbol->ProbabilityRange.first && rdGenOutcome <= pSymbol->ProbabilityRange.second)
 {
  return pSymbol;
 }
 return nullptr; //this line only exists so the compiler doesnt warn about a return value, if its ever reached something went terminally wrong
}

void SlotMachine::DetermineWins(const std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT>& spinResult)
{
 for (long long unsigned int lineNum = 1; lineNum <= mActiveLines; lineNum++)
 {
  std::array<int, COL_COUNT> line = mLines[lineNum];
  int row = line[0];
  Symbol* pFirstColSymbol = spinResult[row][0];
  int symbolCount = 1;
  for (int c = 1; c < COL_COUNT; c++)
  {
   row = line[c];
   int nextColId = spinResult[row][c]->Id;
   if (pFirstColSymbol->Id == nextColId || spinResult[row][c]->Joker)
   {
    symbolCount++;
   }
   else
   {
    break;
   }
  }
  auto mapIt = pFirstColSymbol->MultiForCount.find(symbolCount); 

  if (mapIt != pFirstColSymbol->MultiForCount.end())
  {
   int winFromThisSymbol = mMoneyPerSpin * pFirstColSymbol->MultiForCount[symbolCount]; 
   mWinOnSpin += winFromThisSymbol; 
   std::cout << "Line " << lineNum << ":\n";

   //int countTillSymbolCountReached = 0; keine Ahnung für was die gedacht war aber ich lass die mal hier stehen
   for (int r = 0; r < ROW_COUNT; r++)
   {
    for (int i = 0; i < COL_COUNT; i++)
    {
     if (line[i] == r && i < symbolCount)
     {
      std::cout << "X\t";
     }
     else if (line[i] == r)
     {
      std::cout << "O\t";
     }
     else
     {
      std::cout << "-\t";
     }
    }
    std::cout << "\n";
   }
   
   std::cout << "\n";

   std::cout << "Won " << winFromThisSymbol << " Cent with Symbol: " << pFirstColSymbol->Name << " x " << symbolCount << "\n";   
  }
 }
}

void SlotMachine::DetermineFreeSpinWins(const std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT>& spinResult)
{
 std::cout << "\nAll active free spin symbols: ";
 for (auto it = mUsedFreeSpinSymbols.begin(); it != mUsedFreeSpinSymbols.end(); it++)
 {
  std::cout << (*it)->Name << " ";
 } 
 std::cout << "\n";
 for (auto it = mUsedFreeSpinSymbols.begin(); it != mUsedFreeSpinSymbols.end(); it++)
 {
  std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT> freeSpinField = spinResult;
  Symbol* currentSymbol = *it;
  std::cout << "\nChecking free spin symbol: " << currentSymbol->Name << "\n";
  int symbolAppearances = 0;
  for (int c = 0; c < COL_COUNT; c++)
  {
   for (int r = 0; r < ROW_COUNT; r++)
   {
    if(spinResult[r][c]->Id == currentSymbol->Id)
    {
     symbolAppearances++;
     freeSpinField[0][c] = currentSymbol;
     freeSpinField[1][c] = currentSymbol;
     freeSpinField[2][c] = currentSymbol;
     break;
    }
   }
  }

  auto mapIt = currentSymbol->MultiForCount.find(symbolAppearances);
  if (mapIt != currentSymbol->MultiForCount.end())
  {
   int winFromThisSymbol = mMoneyPerSpin * currentSymbol->MultiForCount[symbolAppearances] * mActiveLines; 
   mWinOnSpin += winFromThisSymbol; 

   //Draw Slot
   std::cout << "*--------------------------------------------------*\n";
   for (int coutR = 0; coutR < ROW_COUNT; coutR++)
   {
    std::cout << "|\t";
    for (int coutC = 0; coutC < COL_COUNT; coutC++)
    {
     std::cout << freeSpinField[coutR][coutC]->Name << "\t";
    }
    std::cout << "   |\n";
   }
   std::cout << "*--------------------------------------------------*\n";

   std::cout << "Won " << winFromThisSymbol << " Cent with Symbol: " << currentSymbol->Name << " x " << symbolAppearances << " x " << mActiveLines << " Lines." << "\n";  
  }
  else
  {
   std::cout << "Won nothing.\n\n";
  }
 }
}

bool SlotMachine::CheckForFreeSpins(const std::array<std::array<Symbol*, COL_COUNT>, ROW_COUNT>& spinResult)
{
 int scatterCount = 0;

 for (int r = 0; r < ROW_COUNT; r++)
 {
  for (int c = 0; c < COL_COUNT; c++)
  {
   if (spinResult[r][c]->Joker)
   {
    scatterCount++;
   }
  }
 }

 if (scatterCount >= 3)
 {
  return true;
 }
 else
 {
  return false;
 }
}

void SlotMachine::ResetFreeSpins()
{
 mFreeSpinsActive = false;
 mFreeSpinsCount = 0;
 mAlreadyUsedFreeSpins = 0;
 mTotalFreeSpinWin = 0;

 mUsedFreeSpinSymbols.clear();
 mAvailableSymbolForFreeSpins.clear();
 mAvailableSymbolForFreeSpins.reserve(10);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_0);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_1);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_2);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_3);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_4);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_5);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_6);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_7);
 mAvailableSymbolForFreeSpins.emplace_back(&Symbol_8);
}

void SlotMachine::RollFreeSpinSymbol()
{
 if (mAvailableSymbolForFreeSpins.empty()) //if this is the case, all FreeSpinSymbols have been rolled already, the odds for that are REALLY FUCKING low
 {
  return;
 }

 std::random_device rd;
 std::shuffle(mAvailableSymbolForFreeSpins.begin(), mAvailableSymbolForFreeSpins.end(), rd);
 mUsedFreeSpinSymbols.push_back(mAvailableSymbolForFreeSpins.back());
 mAvailableSymbolForFreeSpins.pop_back();

 std::cout << "Rolled Symbol for free spins: " << mUsedFreeSpinSymbols.back()->Name << "\n\n";

 //Sorting the UsedFreeSpinSymbols, so its always ascending
 std::sort(mUsedFreeSpinSymbols.begin(), mUsedFreeSpinSymbols.end(), [](Symbol* a, Symbol* b){ return a->Id < b->Id; });
}