#pragma once

#include <unordered_map>
#include <vector>

#include "Models.h"

class BalanceCalculator
{
public:
    static std::unordered_map<std::string, long long>
    computeBalances(const std::vector<Transaction>& transactions);
};