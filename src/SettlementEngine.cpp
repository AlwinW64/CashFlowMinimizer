#include "../include/SettlementEngine.h"

#include <queue>

std::vector<Settlement>
SettlementEngine::generateSettlements(
    const std::unordered_map<std::string, long long>& balances)
{
    std::vector<Settlement> result;

    using Node = std::pair<long long, std::string>;

    std::priority_queue<Node> creditors;
    std::priority_queue<Node> debtors;

    for (const auto& [name, balance] : balances)
    {
        if (balance > 0)
        {
            creditors.push({balance, name});
        }
        else if (balance < 0)
        {
            debtors.push({-balance, name});
        }
    }

    while (!creditors.empty() && !debtors.empty())
    {
        auto [creditAmount, creditor] = creditors.top();
        creditors.pop();

        auto [debtAmount, debtor] = debtors.top();
        debtors.pop();

        long long settled =
            std::min(creditAmount, debtAmount);

        result.push_back(
        {
            debtor,
            creditor,
            settled
        });

        creditAmount -= settled;
        debtAmount -= settled;

        if (creditAmount > 0)
        {
            creditors.push({creditAmount, creditor});
        }

        if (debtAmount > 0)
        {
            debtors.push({debtAmount, debtor});
        }
    }

    return result;
}