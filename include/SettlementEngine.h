#pragma once

#include <vector>
#include <unordered_map>

#include "Models.h"

class SettlementEngine
{
public:
    static std::vector<Settlement>
    generateSettlements(
        const std::unordered_map<std::string, long long>& balances);
};