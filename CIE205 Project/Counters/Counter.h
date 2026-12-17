#pragma once
#include "../DataStructures/LinkedQueue.h"
#include "../Customers/Customers.h"

enum CounterStatus {
	NOT_OPEN,
	FREE,
	BUSY,
	ON_BREAK
};

class Counter {
protected:
	int ID; 
	int OpenTime;
	int BreakAfter;
	int BreakDuration;
	CounterStatus status;
	int customersServedSinceBreak;
	int freeAtTime;
	Customer* currentCustomer;
	Queue<Customer*> queue;
public:
	Counter(int ID, int OT, int BA, int BD);

	virtual ~Counter() {}

	int getID() const;
	int getOT() const;
	int getBA() const;
	int getBD() const;
	CounterStatus getStatus() const;
	int getFreeAtTime() const;
	int getLoad() const;

	virtual char getType() const = 0;
	virtual int calculateServiceTime(int items, int PAY, int BAG, int perItem) const = 0;

	Customer* getCurrentCustomer() const;
	void enqueueCustomer(Customer* customer);
	Customer* dequeueCustomer();
	bool removeCustomer(Customer* customer);
	void open();
	void startService(Customer* c, int finishTime);
	Customer* finishService(int currentTime);
	void endBreak();
	void openAt(int time);
	void endBreakAt(int time);
	static Counter* selectBestRegularCounter(const LinkedList<Counter*>& counters);
	static Counter* findAvailableCounterForExpress(const LinkedList<Counter*>& counters);
	bool isAvailable() const;
	int getQueueSize() const;
	template <typename Func>
	void forEachQueuedCustomer(Func fn) const
	{
		queue.forEach(fn);
	}
};
