#pragma once
#include "Counter.h"

class ExpressCounter : public Counter {
public:
	ExpressCounter(int ID, int OT, int BA, int BD);
	char getType() const override;
	int calculateServiceTime(int items, int PAY, int BAG, int PE) const override;
	static int calculateExpressPriority(const Customer* c, int currentTime);
};