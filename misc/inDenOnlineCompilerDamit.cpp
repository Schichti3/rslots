
#include <map>
#include <string>
#include <array>
#include <iostream>
#include <random>

#define COL_COUNT 5
#define ROW_COUNT 3

struct Symbol
{
 int Id;
 std::string Name;
 int MinForWin;
 std::map<int, float> MultiForCount; //Count, Multiplicator
 std::pair<float, float> ProbabilityRange;
 bool Joker;
};

extern Symbol Symbol_0; //10
extern Symbol Symbol_1; //J
extern Symbol Symbol_2; //Q
extern Symbol Symbol_3; //K
extern Symbol Symbol_4; //A
extern Symbol Symbol_5; //Bird
extern Symbol Symbol_6; //Prince
extern Symbol Symbol_7; //Anubis
extern Symbol Symbol_8; //Pharao
extern Symbol Symbol_9; //Scatter


Symbol Symbol_0 = { 0, "10", 3, std::map<int, float>({{3, 0.5}, {4, 2}, {5, 8}}), {1, 2000}, false };                     //10
Symbol Symbol_1 = { 1, "J", 3, std::map<int, float>({{3, 0.5}, {4, 2}, {5, 8}}), {2001, 4000}, false };                   //J
Symbol Symbol_2 = { 2, "Q", 3, std::map<int, float>({{3, 0.5}, {4, 2}, {5, 8}}), {4001, 6000}, false };                   //Q
                                                                                                                          //
Symbol Symbol_3 = { 3, "K", 3, std::map<int, float>({{3, 0.5}, {4, 3}, {5, 12}}), {6001, 7250}, false };                  //K
Symbol Symbol_4 = { 4, "A", 3, std::map<int, float>({{3, 0.5}, {4, 3}, {5, 12}}), {7251, 8500}, false };                  //A
                                                                                                                          //
Symbol Symbol_5 = { 5, "Bird", 2, std::map<int, float>({{2, 0.5}, {3, 2}, {4, 8}, {5, 60}}), {8501, 9000}, false };       //Bird
Symbol Symbol_6 = { 6, "Prince", 2, std::map<int, float>({{2, 0.5}, {3, 2}, {4, 8}, {5, 60}}), {9001, 9500}, false };     //Prince
                                                                                                                          //
Symbol Symbol_7 = { 7, "Anubis", 2, std::map<int, float>({{2, 0.5}, {3, 3}, {4, 30}, {5, 160}}), {9501, 9750}, false };   //Anubis
                                                                                                                          //
Symbol Symbol_8 = { 8, "Pharao", 2, std::map<int, float>({{2, 1}, {3, 10}, {4, 100}, {5, 500}}), {9751, 9875}, false };   //Pharao
                                                                                                                          //
Symbol Symbol_9 = { 9, "Scatter", 2, std::map<int, float>({{2, 1}, {3, 10}, {4, 100}, {5, 500}}), {9876, 10000}, true };  //Scatter


class SlotMachine
{
 public:
  SlotMachine();
  std::array<std::array<Symbol, COL_COUNT>, ROW_COUNT> Spin();

  void SetMoneyPerSpin(int money);

 private:
  unsigned int mMoneyPerSpin;  //money in european cent
  unsigned int mActiveLines;

  void InitLines();
  std::map<int, std::array<int, COL_COUNT>> mLines;  

  Symbol GetSymbol(int rdGenOutcome);

  void DetermineWins(const std::array<std::array<Symbol, COL_COUNT>, ROW_COUNT>& spinResult);
};

SlotMachine::SlotMachine()
{
 InitLines();

 mMoneyPerSpin = 10;
 mActiveLines = 10;

}

std::array<std::array<Symbol, COL_COUNT>, ROW_COUNT> SlotMachine::Spin()
{
 std::cout << "\n";
 std::cout << "Spinning with: " << mMoneyPerSpin << " Cent\n\n";
 std::cout << "*--------------------------------------------------*\n";
 std::array<std::array<Symbol, COL_COUNT>, ROW_COUNT> outcome;
 
 for (int r = 0; r < ROW_COUNT; r++)
 {
  std::cout << "|\t";
  for (int c = 0; c < COL_COUNT; c++)
  {
   std::random_device rd;

   std::mt19937 gen(rd());

   std::uniform_int_distribution<> distr(1, 10000);

   int random_number = distr(gen);

   outcome[r][c] = GetSymbol(random_number);

   std::cout << outcome[r][c].Name << "\t";
  }
  std::cout << "   |\n";
 }

 std::cout << "*--------------------------------------------------*\n";

 DetermineWins(outcome);

 return std::move(outcome);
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

Symbol SlotMachine::GetSymbol(int rdGenOutcome)
{
 Symbol symbol; 
 symbol = Symbol_0;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_1;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_2;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_3;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_4;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_5;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_6;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_7;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_8;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 symbol = Symbol_9;
 if (rdGenOutcome >= symbol.ProbabilityRange.first && rdGenOutcome <= symbol.ProbabilityRange.second)
 {
  return symbol;
 }
 return Symbol(); //this line only exists so the compiler doesnt warn about a return value, if its ever reached something went terminally wrong
}

void SlotMachine::DetermineWins(const std::array<std::array<Symbol, COL_COUNT>, ROW_COUNT>& spinResult)
{
 int winResult = 0;
 for (int lineNum = 1; lineNum <= mActiveLines; lineNum++)
 {
  std::array<int, COL_COUNT> line = mLines[lineNum];
  int row = line[0];
  Symbol firstColSymbol = spinResult[row][0];
  int symbolCount = 1;
  for (int c = 1; c < COL_COUNT; c++)
  {
   row = line[c];
   int nextColId = spinResult[row][c].Id;
   if (firstColSymbol.Id == nextColId || spinResult[row][c].Joker)
   {
    symbolCount++;
   }
   else
   {
    break;
   }
  }
  auto mapIt = firstColSymbol.MultiForCount.find(symbolCount); 

  if (mapIt != firstColSymbol.MultiForCount.end())
  {
   int winFromThisSymbol = mMoneyPerSpin * firstColSymbol.MultiForCount[symbolCount]; 
   winResult += winFromThisSymbol; 
   std::cout << "Line " << lineNum << ":\n";

   int countTillSymbolCountReached = 0;
   for (int r = 0; r < ROW_COUNT; r++)
   {
    for (int i = 0; i < COL_COUNT; i++)
    {
     if (line[i] == r)
     {
      std::cout << "X\t";
     }
     else
     {
      std::cout << "-\t";
     }
    }
    std::cout << "\n";
   }
   
   std::cout << "\n";

   std::cout << "Won " << winFromThisSymbol << " Cent with Symbol: " << firstColSymbol.Name << " x " << symbolCount << "\n";   
  }

  
 }
 std::cout << "Total cents won: " << winResult << "\n\n";
 std::cout << "######################################################";
 std::cout << "\n\n";
}

int main()
{
 SlotMachine machine;
 while (true)
 {
  std::cout << "Press enter to spin...";
  std::cin.get();
  machine.Spin();
 }
}

