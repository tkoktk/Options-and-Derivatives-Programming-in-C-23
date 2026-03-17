//
// Created by Tom Keenan on 14/03/2026.
//

#ifndef __CppOptions_GenericOption__
#define __CppOptions_GenericOption__
#include <stdio.h>

// Option types based on direction: 'call' or 'put' options
enum OptionType {
	OptionType_Call,
	OptionType_Put
};

class GenericOption {
public:
	GenericOption(double strike, OptionType type, double cost);
	GenericOption(const GenericOption &p);
	~GenericOption();
	GenericOption &operator=(const GenericOption &p);
	double valueAtExpiration(double underlyingAtExpiration);
	double profitAtExpiration(double underlyingAtExpiration);

private:
	double m_strike;
	OptionType m_type;
	double m_cost;
};

#endif /* defined(__CppOptions_GenericOption__) */