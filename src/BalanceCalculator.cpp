#include "../include/BalanceCalculator.h"

std::unordered_map<std::string, long long>
BalanceCalculator::computeBalances(
    const std::vector<Transaction>& transactions)
{
    std::unordered_map<std::string, long long> balances;

    for (const auto& t : transactions)
    {
        balances[t.debtor] -= t.amount;
        balances[t.creditor] += t.amount;
    }

    return balances;
}