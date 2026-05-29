#pragma once

#include <string>

struct Transaction
{
    std::string debtor;
    std::string creditor;
    long long amount;
};

struct Settlement
{
    std::string payer;
    std::string receiver;
    long long amount;
};