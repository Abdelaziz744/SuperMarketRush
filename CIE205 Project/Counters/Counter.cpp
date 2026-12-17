#include "Counter.h"

Counter::Counter(int ID, int OT, int BA, int BD)
{
	Counter::ID = ID;
	OpenTime = OT;
	BreakAfter = BA;
	BreakDuration = BD;
	status = NOT_OPEN;
	customersServedSinceBreak = 0;
	freeAtTime = 0;
	currentCustomer = nullptr;
}

int Counter::getID() const { return ID; }
int Counter::getOT() const { return OpenTime; }
int Counter::getBA() const { return BreakAfter; } 
int Counter::getBD() const { return BreakDuration; }
CounterStatus Counter::getStatus() const { return status; }
int Counter::getFreeAtTime() const { return freeAtTime; }

int Counter::getLoad() const
{
	if (status == CounterStatus::BUSY || status == CounterStatus::ON_BREAK)
	{
		return queue.Size() + 1;
	}
	else { return queue.Size(); }
}

Customer* Counter::getCurrentCustomer() const { return currentCustomer; }

void Counter::enqueueCustomer(Customer* customer) 
{
	queue.enqueue(customer);
}

Customer* Counter::dequeueCustomer()
{
	Customer* nextCustomer = queue.Front();
	queue.dequeue();
	return nextCustomer;
}

bool Counter::removeCustomer(Customer* customer)
{
	return queue.removeTarget(customer);
}

void Counter::open() 
{
	if (status == CounterStatus::NOT_OPEN)
	{
		status = CounterStatus::FREE;
	}
}

void Counter::startService(Customer* c, int finishTime)
{
	status = CounterStatus::BUSY;
	currentCustomer = c;
	freeAtTime = finishTime;
}
Customer* Counter::finishService(int currentTime)
{
	Customer* finished = currentCustomer;
	currentCustomer = nullptr;
	customersServedSinceBreak++;

	if (BreakAfter > 0 && customersServedSinceBreak >= BreakAfter)
	{
		status = CounterStatus::ON_BREAK;
		freeAtTime = currentTime + BreakDuration;
		customersServedSinceBreak = 0;
	}
	else
	{
		status = CounterStatus::FREE;
		freeAtTime = currentTime;
	}
	return finished;
}
void Counter::endBreak() 
{ 
	if (status == CounterStatus::ON_BREAK)
	{
		status = CounterStatus::FREE;
	}
}

// #Ahmed Ismail
void Counter::openAt(int time)
{
	if (status == NOT_OPEN && OpenTime <= time) status = FREE;
}

// #Ahmed Ismail
void Counter::endBreakAt(int time)
{
	if (status == ON_BREAK && freeAtTime <= time) status = FREE;
}

// #Ahmed Ismail
bool Counter::isAvailable() const
{
	return status == FREE;
}

// #Ahmed Ismail
int Counter::getQueueSize() const
{
	return queue.Size();
}
