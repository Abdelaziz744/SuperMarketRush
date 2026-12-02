#include "ExpressCounter.h"

ExpressCounter::ExpressCounter(int ID, int OT, int BA, int BD) : Counter(ID, OT, BA, BD) {}

char ExpressCounter::getType() const
{
	return 'E';
}

int ExpressCounter::calculateServiceTime(int items, int PAY, int BAG, int PE) const
{
	return PAY + BAG + (items * PE);
}