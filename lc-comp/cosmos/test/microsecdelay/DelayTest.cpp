#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/bitmask/BitMask.h"

using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

namespace {
	int idxCounter = 0;
	Cosmos::BitMask dItemState;
	unsigned int testMask = 0;

	//------------------------------------------------------
	class DItem : public MicroSecDelay::DelayItem {

		std::string _name;
		int _myIdx;
		int _tCode;
		Cosmos::CpuTickTime::RawTickVal _dly;
		bool _bitTest;
		
		int resolveDelay(bool) {
			if (_bitTest) return ((testMask & _dly) == _dly) ? -1 : 0;
			return (_dly > 0) ? (int)_dly : -1;
		}

		bool canMerge(DelayItem *inDly) { 
			DItem &rhs(*((DItem*)inDly));
			if ((_tCode != rhs._tCode) || (_bitTest != rhs._bitTest)) return false;
			if (_bitTest) _dly |= rhs._dly; // Accum testBit mask.
			else if (rhs._dly > _dly) _dly = rhs._dly; // Accum largest of self or inDly.
			std::cout <<"  Merged:"<<_name<<" + "<<rhs._name<<"  = "<<_tCode;
			if (_bitTest) std::cout<<" 0x"<<std::hex<<_dly<<std::dec<<std::endl;
			else std::cout<<" dly="<<_dly<<std::endl;
			return true;		// Flag input as being merged.
		};

		~DItem() {
			dItemState -= _myIdx;
			std::cout <<"  Disposed:"<<_name;
			if (_bitTest) std::cout<<" 0x"<<std::hex<<_dly<<std::dec<<std::endl;
			else std::cout<<" dly="<<_dly<<std::endl;
		}

	public:
		DItem(const std::string name, int tCode, unsigned int dly, bool dlyMode)
			:_name(name), _myIdx(idxCounter++), _tCode(tCode), _dly(dly), _bitTest(dlyMode) {
			dItemState += _myIdx;
		}
	private: // Disallow copies of any kind.
		DItem(const DItem&);
		DItem &operator=(const DItem&);
	};
	//------------------------------------------------------

	class MicroSecDelayTest : public Cosmos::UnitTest {
	public:
		void Run();

	private:
		void testIsDone();
		void testWait();
		void testOperators();
		void testRemaining();
		void testDlyItem();
	};
}

void MicroSecDelayTest::Run()
{
	// Run all the tests
	testIsDone();
	testWait();
	testOperators();
	testRemaining();
	testDlyItem();
}

void MicroSecDelayTest::testIsDone()
{
	MicroSecDelay delay(1000);

	MicroSecDelay delayLong(10000000);

	UT_CONFIRM(!delayLong.isDone());

	for (int ii=0; ii < 3; ++ii) {
		MicroSecDelay::wait(1000);
	}
	UT_CONFIRM(delay.isDone());
}

void MicroSecDelayTest::testWait()
{
	Cosmos::CpuTickTime start;

	int d = 12345;  // 12.345ms
	MicroSecDelay delay(d);
	delay.wait();

	// Make sure wait() actually delayed for a while
	double duration(Cosmos::CpuTickTime().time(start));
	std::cout<<"// duration :"<<Cosmos::SecondsValue(duration)<<std::endl;
	UT_CONFIRM(duration >= 12.345e-3);
}

void MicroSecDelayTest::testOperators()
{
	MicroSecDelay delay;
	Cosmos::CpuTickTime start;
	double duration;

	// Or-equal int operator: max(1000, 20000)
	start.tag();
	delay = 1000;	// 1ms
	delay |= 10000;
	delay.wait();
	duration = Cosmos::CpuTickTime().time(start);
	std::cout<<"// duration :"<<Cosmos::SecondsValue(duration)<<std::endl;
	UT_CONFIRM(duration >= 10e-3);

	// Or-equal MicroSecDelay operator: max(20000, 10000)
	start.tag();
	delay = 20000;
	MicroSecDelay delay2(10000);
	delay |= delay2;
	delay.wait();
	duration = Cosmos::CpuTickTime().time(start);
	std::cout<<"// duration :"<<Cosmos::SecondsValue(duration)<<std::endl;
	UT_CONFIRM(duration >= 20e-3);

	// Or operators
	start.tag();
	MicroSecDelay delay1(1000);
	delay2 = 5000;
	delay = delay1 | delay2 | 10000;
	delay.wait();
	duration = Cosmos::CpuTickTime().time(start);
	std::cout<<"// duration :"<<Cosmos::SecondsValue(duration)<<std::endl;
	UT_CONFIRM(duration >= 10e-3);

	// global Or operator
	start.tag();
	delay = 10000;
	delay2 = 20000;
	delay |= 30000 | delay2;
	delay.wait();
	duration = Cosmos::CpuTickTime().time(start);
	std::cout<<"// duration :"<<Cosmos::SecondsValue(duration)<<std::endl;
	UT_CONFIRM(duration >= 30e-3);
}

void MicroSecDelayTest::testRemaining()
{
	MicroSecDelay delay(1000);
	int remain = delay.remaining();
	std::cout<<"// remaining:"<<remain<<std::endl;
}

void MicroSecDelayTest::testDlyItem() 
{
	std::cout<<std::endl<<"Testing DelayItem:"<<std::endl;
	MicroSecDelay t1 (100);
	MicroSecDelay t2 (100);
	t1|=(new DItem("t1-1", 1,  500, false));
	t1|=(new DItem("t1-2", 2, 1000, false));
	t1|=(new DItem("t1-3", 3,  300, false));
	t1|=(new DItem("t1-4", 1,  700, false));

	t2|=(new DItem("t2-2", 2, 1000, false));
	t2|=(new DItem("t2-3", 3,  300, false));
	t1 |= t2;
	MicroSecDelay t4(new DItem("t4-4", 4, 1000, false));
	{
		MicroSecDelay t3 (100);
		t3|=(new DItem("t3-4", 4, 1000, false));
		t3|=(new DItem("t3-3", 3,  300, false));
		t3|=(new DItem("t3-2", 2,  300, false));
		t1 |= t3;
		// Assure all delays are expired for consistent test results.
		MicroSecDelay::wait(10000);
		std::cout << "AllocMask-       : "<<dItemState<<std::endl;
	}
	std::cout << "AllocMask-t3 free: "<<dItemState<<std::endl;
	t1.wait();
	std::cout << "AllocMask-t1.wait: "<<dItemState<<std::endl;
	t2.wait();
	std::cout << "AllocMask-t2.wait: "<<dItemState<<std::endl;
	t4.wait();
	std::cout << "AllocMask-t4.wait: "<<dItemState<<std::endl;
	std::cout<<std::endl;

	MicroSecDelay d1 (100);
	MicroSecDelay d2 (100);
	d1|=(new DItem("d1-1", 1, 0x0001, true));
	d1|=(new DItem("d1-2", 2, 0x0010, true));
	d1|=(new DItem("d1-3", 3, 0x0100, true));

	d2|=(new DItem("d2-2", 2, 0x0020, true));
	d2|=(new DItem("d2-3", 3, 0x0200, true));
	d1 |= d2;
	MicroSecDelay d4(new DItem("d4-4", 4, 0x1000, true));
	{
		MicroSecDelay d3 (100);
		d3|=(new DItem("d3-4", 4, 0x2000, true));
		d3|=(new DItem("d3-3", 3, 0x0400, true));
		d3|=(new DItem("d3-2", 2, 0x0040, true));
		d1 |= d3;
		std::cout << "AllocMask- -       : "<<dItemState<<std::endl;
	}
	std::cout << "AllocMask- -d3 free: "<<dItemState<<std::endl;
	d1.isDone();
	std::cout << "AllocMask-0-d1.done: "<<dItemState<<std::endl;
	d2.isDone();
	std::cout << "AllocMask-0-d2.done: "<<dItemState<<std::endl;
	d4.isDone();
	std::cout << "AllocMask-0-d4.done: "<<dItemState<<std::endl;
	testMask = 0x1111;
	d1.isDone();
	std::cout << "AllocMask-1-d1.done: "<<dItemState<<std::endl;
	d2.isDone();
	std::cout << "AllocMask-1-d2.done: "<<dItemState<<std::endl;
	d4.isDone();
	std::cout << "AllocMask-1-d4.done: "<<dItemState<<std::endl;
	testMask = 0x3333;
	d1.isDone();
	std::cout << "AllocMask-3-d1.done: "<<dItemState<<std::endl;
	d2.isDone();
	std::cout << "AllocMask-3-d2.done: "<<dItemState<<std::endl;
	d4.isDone();
	std::cout << "AllocMask-3-d4.done: "<<dItemState<<std::endl;
	testMask = 0x7777;
	d1.isDone();
	std::cout << "AllocMask-7-d1.done: "<<dItemState<<std::endl;
	d2.isDone();
	std::cout << "AllocMask-7-d2.done: "<<dItemState<<std::endl;
	d4.isDone();
	std::cout << "AllocMask-7-d4.done: "<<dItemState<<std::endl;
	testMask = 0xffff;	
	d1.isDone();
	std::cout << "AllocMask-F-d1.done: "<<dItemState<<std::endl;
	d2.isDone();
	std::cout << "AllocMask-F-d2.done: "<<dItemState<<std::endl;
	d4.isDone();
	std::cout << "AllocMask-F-d4.done: "<<dItemState<<std::endl;
}

int main(int argv, char **argc)
{
	MicroSecDelayTest test;
	test.DoRun();
}
