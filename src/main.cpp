#include <iostream>

using namespace std;

class Counter {
	public:
		virtual void inc() = 0;
		virtual void dec() = 0;
		virtual operator int() = 0;
		virtual ~Counter() {};
};

class LimitedCounter: public Counter
{
	private:
		int value;
		int upper_limit;
	public:
		LimitedCounter(int initial_val = 0, int upper_limit = 0);
		void inc();
		void dec();
		operator int();
};

class OverflowCounter: public Counter
{
	private:
		int value;
		int upper_limit;
	public:
		OverflowCounter(int initial_val = 0, int upper_limit = 0);
		void inc();
		void dec();
		operator int();
};

/*
	LimitedCounter methods
*/
LimitedCounter::LimitedCounter(int initial_val, int upper_limit) :
value(initial_val), upper_limit(upper_limit) {};
void LimitedCounter::inc()
{
	if (value < upper_limit) value++;
}
void LimitedCounter::dec()
{
	if (value > 0) value--;
}
LimitedCounter::operator int() { return value; }

/*
	OverflowCounter methods
*/
OverflowCounter::OverflowCounter(int initial_val, int upper_limit) :
value(initial_val), upper_limit(upper_limit) {};
void OverflowCounter::inc()
{
	if (value < upper_limit) value++;
	else value = 0;
}
void OverflowCounter::dec()
{
	if (value > 0) value--;
	else value = upper_limit;
}
OverflowCounter::operator int() { return value; }


// you need to implement this function
void UseCounter(Counter& ctr, int num)
{
	if (num > 0) {
		for (int i = 0; i < num; i++) {
			ctr.inc();
		}
	} else {
		for (;num < 0; num++) {
			ctr.dec();
		}
	}
}


int main(int argc, char** argv) {
	LimitedCounter lc(0, 5);
	OverflowCounter oc(5, 9);

	cout << oc << endl;
	UseCounter(oc, 5);
	cout << oc << endl; // should display zero
	UseCounter(oc, -1);
	cout << oc << endl; // should display 9
	oc.dec();
	cout << oc << endl; // should display 8

	cout << lc << endl;
	lc.inc();
	cout << lc << endl;
	lc.dec();
	cout << lc << endl;
	for(int i = 0; i < 10; ++i) lc.inc();
	cout << lc << endl;
	UseCounter(lc, -9);
	cout << lc << endl;

	return 0;
}
