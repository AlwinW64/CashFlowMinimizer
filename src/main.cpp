#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <string>

using namespace std;

struct Transaction
{
    string debtor;
    string creditor;
    long long amount;
};

struct Settlement
{
    string payer;
    string receiver;
    long long amount;
};

class BalanceCalculator
{
public:
    static unordered_map<string, long long>
    computeBalances(const vector<Transaction>& transactions)
    {
        unordered_map<string, long long> balances;

        for (const auto& t : transactions)
        {
            balances[t.debtor] -= t.amount;
            balances[t.creditor] += t.amount;
        }

        return balances;
    }
};

class SettlementEngine
{
public:
    static vector<Settlement>
    generateSettlements(
        const unordered_map<string, long long>& balances)
    {
        vector<Settlement> settlements;

        using Node = pair<long long, string>;

        priority_queue<Node> creditors;
        priority_queue<Node> debtors;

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
                min(creditAmount, debtAmount);

            settlements.push_back(
            {
                debtor,
                creditor,
                settled
            });

            creditAmount -= settled;
            debtAmount -= settled;

            if (creditAmount > 0)
            {
                creditors.push(
                {
                    creditAmount,
                    creditor
                });
            }

            if (debtAmount > 0)
            {
                debtors.push(
                {
                    debtAmount,
                    debtor
                });
            }
        }

        return settlements;
    }
};

void printBalances(
    const unordered_map<string, long long>& balances)
{
    cout << "\nNet Balances\n";
    cout << "------------\n";

    for (const auto& [name, balance] : balances)
    {
        cout << name << " : " << balance << '\n';
    }
}

void printSettlements(
    const vector<Settlement>& settlements)
{
    cout << "\nOptimized Settlements\n";
    cout << "---------------------\n";

    if (settlements.empty())
    {
        cout << "No settlements required.\n";
        return;
    }

    for (const auto& s : settlements)
    {
        cout
            << s.payer
            << " pays "
            << s.receiver
            << " ₹"
            << s.amount
            << '\n';
    }
}

int main()
{
    vector<Transaction> transactions =
    {
        {"Tom", "Jerry", 1000},
        {"Jerry", "Spike", 1000},
        {"Spike", "Tom", 500}
    };

    auto balances =
        BalanceCalculator::computeBalances(
            transactions);

    printBalances(balances);

    auto settlements =
        SettlementEngine::generateSettlements(
            balances);

    printSettlements(settlements);

    return 0;
}