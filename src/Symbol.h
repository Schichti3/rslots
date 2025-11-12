#pragma once
#include <map>
#include <string>
#include <array>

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





