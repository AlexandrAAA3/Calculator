#ifndef CALCULATOR_FUNCTIONTABLE_H
#define CALCULATOR_FUNCTIONTABLE_H

#include <functional>
#include <string>
#include <unordered_map>

using PluginFunc = std::function<double(double)>;

extern std::unordered_map<std::string, PluginFunc> functionTable;

#endif //CALCULATOR_FUNCTIONTABLE_H