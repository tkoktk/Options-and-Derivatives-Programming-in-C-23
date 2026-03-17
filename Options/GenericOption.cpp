//
// Created by Tom Keenan on 14/03/2026.
//

#include "GenericOption.h"
#include <iostream>
using std::cout;
using std::endl;

GenericOption::GenericOption(double strike, OptionType type, double cost) :
    m_strike(strike),
    m_type(type),
    m_cost(cost)
{

}

GenericOption::GenericOption(const GenericOption &p) :
m_strike(p.m_strike),
m_type(p.m_type),
m_cost(p.m_cost)
{
}

GenericOption::~GenericOption()
{
}

GenericOption &GenericOption::operator=(const GenericOption &p) {
    if (this != &p) {
        m_strike = p.m_strike;
        m_type = p.m_type;
        m_cost = p.m_cost;
    }
    return *this;
}

// Compute the value of the option at its expiration date
// Depends on option type and strike
double GenericOption::valueAtExpiration(double underlyingAtExpiration)
{
    auto value = 0.0;
    if (m_type == OptionType_Call) {
        if (m_strike < underlyingAtExpiration) {
            value = underlyingAtExpiration - m_strike;
        }
    }
    else //It's an OptionType_Put
    {
        if (m_strike > underlyingAtExpiration) {
            value = m_strike - underlyingAtExpiration;
        }
    }
    return value;
}

//Return the profit (value at expiration - option cost)
double GenericOption::profitAtExpiration(double underlyingAtExpiration) {
    auto value = 0.0;
    auto finalValue = valueAtExpiration(underlyingAtExpiration);
    if (finalValue > m_cost) {
        value = finalValue - m_cost;
    }
    return value;
}

int main() {
    GenericOption option(100.0, OptionType_Put, 1.1);
    auto price1 {120.0};
    auto value = option.valueAtExpiration(price1);
    cout << " For 100PUT, value at expiration for price:"
    << price1
    << " is "
    << value
    << endl;

    auto price2 {85.0};
    value = option.valueAtExpiration(85.0);
    cout << " For 100PUT, value at expiration for price:"
    << price2
    << "is"
    << value
    << endl;

    // Test profitAtExpiration
    auto limit = 120.0;
    //Auto type is determined at initialization
    for (auto price = 80.0; price <= limit; price += 0.1) {
        value = option.valueAtExpiration(price);
        cout << price << ", " << value << endl;
    }
    return 0;
}