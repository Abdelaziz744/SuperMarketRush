#include "StandardCounter.h"

StandardCounter::StandardCounter(int ID, int OT, int BA, int BD) : Counter(ID, OT, BA, BD) {}
char StandardCounter::getType() const
{
	return 'S';
}
int StandardCounter::calculateServiceTime(int items, int PAY, int BAG, int PS) const
{
	return PAY + BAG + (items * PS);
}