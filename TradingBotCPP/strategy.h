// strategy.h
#pragma once

enum TradeSignal { WAITING, BUY, SELL, HOLD }; 

class strategy {
public:
	virtual TradeSignal execute(double price) = 0;
	virtual ~strategy() = default;
};


