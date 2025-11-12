#include "Symbol.h"


Symbol Symbol_0 = { 0, "10", 3, std::map<int, float>({{3, 0.5}, {4, 2}, {5, 8}}), {1, 2000}, false };                     //10      //20% Probability
Symbol Symbol_1 = { 1, "J", 3, std::map<int, float>({{3, 0.5}, {4, 2}, {5, 8}}), {2001, 4000}, false };                   //J       //20% Probability
Symbol Symbol_2 = { 2, "Q", 3, std::map<int, float>({{3, 0.5}, {4, 2}, {5, 8}}), {4001, 6000}, false };                   //Q       //20% Probability
                                                                                                                          //
Symbol Symbol_3 = { 3, "K", 3, std::map<int, float>({{3, 0.5}, {4, 3}, {5, 12}}), {6001, 7250}, false };                  //K       //12.5% Probability
Symbol Symbol_4 = { 4, "A", 3, std::map<int, float>({{3, 0.5}, {4, 3}, {5, 12}}), {7251, 8500}, false };                  //A       //12.5% Probability
                                                                                                                          //
Symbol Symbol_5 = { 5, "Bird", 2, std::map<int, float>({{2, 0.5}, {3, 2}, {4, 8}, {5, 60}}), {8501, 9000}, false };       //Bird    //5% Probability
Symbol Symbol_6 = { 6, "Prince", 2, std::map<int, float>({{2, 0.5}, {3, 2}, {4, 8}, {5, 60}}), {9001, 9500}, false };     //Prince  //5% Probability
                                                                                                                          //
Symbol Symbol_7 = { 7, "Anubis", 2, std::map<int, float>({{2, 0.5}, {3, 3}, {4, 30}, {5, 160}}), {9501, 9750}, false };   //Anubis  //2.5% Probability
                                                                                                                          //
Symbol Symbol_8 = { 8, "Pharao", 2, std::map<int, float>({{2, 1}, {3, 10}, {4, 100}, {5, 500}}), {9751, 9875}, false };   //Pharao  //1.25% Probability
                                                                                                                          //
Symbol Symbol_9 = { 9, "Scatter", 2, std::map<int, float>({{2, 1}, {3, 10}, {4, 100}, {5, 500}}), {9876, 10000}, true };  //Scatter //1.25% Probability
