#pragma once
#include "Counter.h"

class StandardCounter : public Counter {
public:
	StandardCounter(int ID, int OT, int BA, int BD);
	char getType() const override;
	int calculateServiceTime(int items, int PAY, int BAG, int PS) const override;
};