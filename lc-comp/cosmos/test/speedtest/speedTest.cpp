#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/AsyncFifo.h"
#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/thread_support/ThreadedCOut.h"
#include "cosmlib/time/LoopTimer.h"

#include <iomanip>
#include <iostream>
#include <map>
#include <vector>
#include <sstream>
#include <fstream>

#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>
#include <unistd.h>
extern pid_t gettid(void);
#define getErrNum() errno

using namespace LTXC;

extern std::string buildStr(const std::string &);
extern void dummyFunc(int i);

extern int intAdd(int a, int b);
extern int intSub(int a, int b);
extern int intMul(int a, int b);
extern int intDiv(int a, int b);
extern void intMov(int a, int &b);

extern Cosmos::long64 l64Add(Cosmos::long64 a, Cosmos::long64 b);
extern Cosmos::long64 l64Sub(Cosmos::long64 a, Cosmos::long64 b);
extern Cosmos::long64 l64Mul(Cosmos::long64 a, Cosmos::long64 b);
extern Cosmos::long64 l64Div(Cosmos::long64 a, Cosmos::long64 b);
extern void l64Mov(Cosmos::long64 a, Cosmos::long64 &b);

extern double dblAdd(double a, double b);
extern double dblSub(double a, double b);
extern double dblMul(double a, double b);
extern double dblDiv(double a, double b);
extern void dblMov(double a, double &b);

namespace {
	int iterations(10000);

	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	class ThreadManager;
	class ThreadContext {
		pthread_t _tid;

		friend class ThreadManager; // Only the manager can create and delete us.
		ThreadContext():_tid(pthread_self()) { }
		~ThreadContext() {};
	public:
		pthread_t getId() const { return _tid; }

	private: // Disallow copies of any kind.
		ThreadContext(const ThreadContext&);
		ThreadContext &operator=(const ThreadContext&);
	};

	class ThreadManager {
		Cosmos::AtomicCounter _tCnt;
		pthread_key_t _tsdKey; // Assigned ThreadContext index in ThreadSpecificData object.

		static void cleanCxt(void *val) {
			ThreadContext *tcxt(static_cast<ThreadContext*>(val));
			if (tcxt) delete tcxt;
		}

		ThreadContext &getCxt() {
			ThreadContext *tcxt(static_cast<ThreadContext*>(pthread_getspecific(_tsdKey)));
			if (!tcxt) {
				pthread_setspecific(_tsdKey, (tcxt = new ThreadContext()));
				_tCnt.inc();
			}
			return *tcxt;
		}
	public:
		ThreadManager(); // Global to allow static instantiation.
		~ThreadManager() {}

		static ThreadContext &getContext();

	private: // Disallow copies of any kind.
		ThreadManager(const ThreadManager&);
		ThreadManager &operator=(const ThreadManager&);
	};
	ThreadManager tManager;

	ThreadContext &ThreadManager::getContext() { 
		return tManager.getCxt();
	}
	ThreadManager::ThreadManager() {
		if (this != &tManager)
			COSMOS_THROW(Cosmos::RuntimeError, "Bad initialixation only 1 existence allowed.", "");

		int err(pthread_key_create(&_tsdKey, cleanCxt));
		if (err) 
			COSMOS_THROW(Cosmos::RuntimeError, "Allocating ThreadContext object index", "");
		getCxt(); // Now set, establish our threads context.
	}

	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	double getTod() {
		struct timeval tv;
		gettimeofday(&tv,0);
		return tv.tv_sec + ((double)tv.tv_usec * 0.000001);
	}

	void doSleep(int msval) {
		if (msval <= 0) sched_yield();
		else            usleep(msval*1000);
	}

	std::string iToString(int id) {
		std::stringstream sstr;
		sstr<<id;
		return sstr.str();
	}

	Cosmos::Mutex critLockGroup;
	Cosmos::Mutex critLockExcl;
	Cosmos::Mutex critLockFight;
	Cosmos::CpuTickTime globalTick;
	double globalTOD = getTod();

	Cosmos::AtomicCounter readyCnt;
	Cosmos::AtomicCounter execCnt;

	Cosmos::MutexCondition readyWait(true);
	Cosmos::MutexCondition execWait (true);

	const char *gbl_ePtr="";
	const char *gbl_v8Ptr="areiwkju";
	const char *gbl_v32Ptr="areiwkjuareiwkjuareiwkjuareiwkju";

	typedef Cosmos::AsyncFifo<4096, unsigned int> SyncFifo;
	SyncFifo syncFifo;

	class TestSpeed : public Cosmos::BasicThread {
		mutable Cosmos::AtomicCounter _refCount;
		double durTOD;
		Cosmos::CpuTickTime startTick;
		Cosmos::CpuTickTime endTick;

		Cosmos::CpuTickTime preLockTick;
		Cosmos::CpuTickTime postLockTick;
		Cosmos::CpuTickTime endLockTick;
		Cosmos::CpuTickTime strtFightTick;
		Cosmos::CpuTickTime endFightTick;

		Cosmos::LoopTimer timeGetTod;
		Cosmos::LoopTimer timeCpuTick;
		Cosmos::LoopTimer timeWallTime;
		Cosmos::LoopTimer timeThreadCpu;
		Cosmos::LoopTimer timeProcCpu;
		Cosmos::LoopTimer timeRUsage;
		Cosmos::LoopTimer yieldTimer;
		Cosmos::LoopTimer yield2Timer;
		Cosmos::LoopTimer pthdSelfTimer;
		Cosmos::LoopTimer getTCxtTimer;

		Cosmos::AtomicCounter aCount;
		Cosmos::LoopTimer atomicTimerI;
		Cosmos::LoopTimer atomicTimerD;
		Cosmos::LoopTimer intTimerI;
		Cosmos::LoopTimer intTimerD;

		Cosmos::LoopTimer atmIIncTimer;
		Cosmos::LoopTimer atmIDecTimer;
		Cosmos::LoopTimer atmIAddTimer;
		Cosmos::LoopTimer atmISubTimer;
		Cosmos::LoopTimer atmIAndTimer;
		Cosmos::LoopTimer atmIOrTimer;
		Cosmos::LoopTimer atmIXorTimer;

		Cosmos::LoopTimer pushFifoTimer;
		Cosmos::LoopTimer popFifoTimer;
		Cosmos::LoopTimer chkAbortTimer;
	
		Cosmos::LoopTimer iaddTagTimer;
		Cosmos::LoopTimer isubTagTimer;
		Cosmos::LoopTimer imulTagTimer;
		Cosmos::LoopTimer idivTagTimer;
		Cosmos::LoopTimer imovTagTimer;
		Cosmos::LoopTimer laddTagTimer;
		Cosmos::LoopTimer lsubTagTimer;
		Cosmos::LoopTimer lmulTagTimer;
		Cosmos::LoopTimer ldivTagTimer;
		Cosmos::LoopTimer lmovTagTimer;
		Cosmos::LoopTimer daddTagTimer;
		Cosmos::LoopTimer dsubTagTimer;
		Cosmos::LoopTimer dmulTagTimer;
		Cosmos::LoopTimer ddivTagTimer;
		Cosmos::LoopTimer dmovTagTimer;

		Cosmos::LoopTimer bitMaskEqu;
		Cosmos::LoopTimer bitMaskEqu128;
		Cosmos::LoopTimer bitMaskEqu512;
		Cosmos::LoopTimer bitMaskEqu2k;
		Cosmos::LoopTimer bitMaskHasI;
		Cosmos::LoopTimer bitMaskAndEq;
		Cosmos::LoopTimer bitMaskOrEq;
		Cosmos::LoopTimer bitMaskXorEq;
		Cosmos::LoopTimer bitMaskAdd;
		Cosmos::LoopTimer bitMaskAnd;
		Cosmos::LoopTimer bitMaskOr;
		Cosmos::LoopTimer bitMaskXor;
		Cosmos::LoopTimer strETimer;
		Cosmos::LoopTimer str8Timer;
		Cosmos::LoopTimer str32Timer;
		Cosmos::LoopTimer dFuncTimer0;
		Cosmos::LoopTimer dFuncTimer1;
		Cosmos::LoopTimer dFuncTimer2;
		Cosmos::LoopTimer dFuncTimer10;
		Cosmos::LoopTimer dFuncTimer100;
		Cosmos::LoopTimer dFuncTagT100;
		Cosmos::LoopTimer syncLockExcl;
		Cosmos::LoopTimer syncLockFight;

		void threadWait() {
			Cosmos::MicroSecDelay tout(10000000); // 10 seconds.
			readyCnt.inc();
			{
				Cosmos::Mutex::Lock isReady(readyWait);
				readyWait.wait(tout);
			}
			execCnt.inc();
			{
				Cosmos::Mutex::Lock canGo(execWait);
				execWait.wait(tout);
			}
		}

		~TestSpeed() {}
		TestSpeed(int id):
			BasicThread("TestSpeed"+iToString(id)),
			startTick    (0),
			endTick      (0),
			preLockTick  (0),
			postLockTick (0),
			endLockTick  (0),
			strtFightTick(0),
			endFightTick (0),

			timeGetTod   ("  gettimeofday() Time"),

			timeCpuTick  ("  readClockTick()Time"),
			timeWallTime ("  os.WallTime()  Time"),
			timeThreadCpu("  os.ThrdCpuTim()Time"),
			timeProcCpu  ("  os.ProcCpuTim()Time"),
			timeRUsage   ("  os.ThrdUsage() Time"),
			yieldTimer   ("  sched_yield()  Time"),
			yield2Timer  ("  sched_yield() PTime"),
			pthdSelfTimer("  pthread_self() Time"),
			getTCxtTimer ("  getTContext()  Time"),
			atomicTimerI ("  atomicCntInc() Time"),
			atomicTimerD ("  atomicCntDec() Time"),
			intTimerI    ("  intCountInc()  Time"),
			intTimerD    ("  intCountDec()  Time"),

            atmIIncTimer ("  atomic<int>++  Time"),
            atmIDecTimer ("  atomic<int>++  Time"),
            atmIAddTimer ("  atomic<int>+=  Time"),
            atmISubTimer ("  atomic<int>-=  Time"),
            atmIAndTimer ("  atomic<int>&=  Time"),
            atmIOrTimer  ("  atomic<int>|=  Time"),
            atmIXorTimer ("  atomic<int>^=  Time"),

			pushFifoTimer("  push ASyncFifo Time"),
			popFifoTimer ("  pop  ASyncFifo Time"),
			chkAbortTimer("  checkAbort     Time"),
			iaddTagTimer ("  int    (a + b) Time"),
			isubTagTimer ("  int    (a - b) Time"),
			imulTagTimer ("  int    (a * b) Time"),
			idivTagTimer ("  int    (a / b) Time"),
			imovTagTimer ("  int move (b=a) Time"),
			laddTagTimer ("  l64    (a + b) Time"),
			lsubTagTimer ("  l64    (a - b) Time"),
			lmulTagTimer ("  l64    (a * b) Time"),
			ldivTagTimer ("  l64    (a / b) Time"),
			lmovTagTimer ("  l64 move (b=a) Time"),
			daddTagTimer ("  double (a + b) Time"),
			dsubTagTimer ("  double (a - b) Time"),
			dmulTagTimer ("  double (a * b) Time"),
			ddivTagTimer ("  double (a / b) Time"),
			dmovTagTimer ("  dbl move (b=a) Time"),
			bitMaskEqu   ("  BitMask ==     Time"),
			bitMaskEqu128("  BitMask == 128 Time"),
			bitMaskEqu512("  BitMask == 512 Time"),
			bitMaskEqu2k("  BitMask == 2k  Time"),
			bitMaskHasI  ("  BitMask bool&  Time"),
			bitMaskAndEq ("  BitMask &=     Time"),
			bitMaskOrEq  ("  BitMask |=     Time"),
			bitMaskXorEq ("  BitMask ^=     Time"),
			bitMaskAdd   ("  BitMask +=     Time"),
			bitMaskAnd   ("  BitMask = &    Time"),
			bitMaskOr    ("  BitMask = |    Time"),
			bitMaskXor   ("  BitMask = ^    Time"),
			strETimer    ("  Empty String() Time"),
			str8Timer    ("  8char String() Time"),
			str32Timer   ("  32chr String() Time"),
			dFuncTimer0  ("  DummyFunc(0)   Time"),
			dFuncTimer1  ("  DummyFunc(1)   Time"),
			dFuncTimer2  ("  DummyFunc(2)   Time"),
			dFuncTimer10 ("  DummyFunc(10)  Time"),
			dFuncTimer100("  DummyFunc(100) Time"),
			dFuncTagT100 ("  DFunc Tag(100) Time"),
			syncLockExcl ("  SLockExclusive Time"),
			syncLockFight("  SLockFight     Time") {
			startup(); // Fully instantiated, trigger our startup.
		}

		void Exec() { // The execute method of the BasicThread
			Cosmos::CpuTickTime tClk(0);
			Cosmos::BitMask myMask1;
			Cosmos::BitMask myMask2;
			Cosmos::BitMask myMask3;
			Cosmos::BitMask myMask4;
			Cosmos::BitMask myMask5;
			Cosmos::BitMask myMask6;
			int matchCount = 0;
			unsigned int fifoVal;

			myMask1 = "0,3..500";
			myMask2 = "2,4..768";
			myMask3 = "512-572,800,900,1023";
			myMask4 = "0-1023";
			myMask5 = "704-819";
			myMask6 = "130,135..2175";
			
			Cosmos::BitMask myMaska1(myMask1);
			Cosmos::BitMask myMaska5(myMask5);
			Cosmos::BitMask myMaska6(myMask6);

			{ 
				Cosmos::ThreadTagger tryit;
				tryit << " mark1" << myMask4 << std::endl;
			}

			threadWait();
			startTick.tag();
			double startTOD = getTod();

			int bival;
			double bdval;
			Cosmos::long64 blval;
			int intCount(0);
			struct timespec walltime, threadCpu, processCpu;
			struct rusage usageRef;
            std::atomic<int> aInt(0);
            int syncInt(0);

			while (timeGetTod    .loop(iterations)) getTod();
			while (timeCpuTick   .loop(iterations)) tClk.tag();
			while (timeWallTime  .loop(iterations)) clock_gettime(CLOCK_REALTIME, &walltime);
			while (timeThreadCpu .loop(iterations)) clock_gettime(CLOCK_THREAD_CPUTIME_ID, &threadCpu);
			while (timeProcCpu   .loop(iterations)) clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &processCpu);
			while (timeRUsage    .loop(iterations)) getrusage(RUSAGE_THREAD, &usageRef);

			while (yieldTimer    .loop(iterations)) doSleep(0);
			//while (pthdSelfTimer .loop(iterations)) pthread_self();
			while (getTCxtTimer  .loop(iterations)) ThreadManager::getContext();
			while (atomicTimerI  .loop(iterations)) aCount.inc();
			while (atomicTimerD  .loop(iterations)) aCount.dec();			
			while (intTimerI     .loop(iterations)) ++intCount;
			while (intTimerD     .loop(iterations)) if (--intCount <= 0) dummyFunc(0);
			//while (atmIIncTimer  .loop(iterations)) aInt++;
			//while (atmIDecTimer  .loop(iterations)) aInt--;
			//while (atmIAddTimer  .loop(iterations)) aInt+= 379;
			//while (atmISubTimer  .loop(iterations)) aInt-= 341;
			//while (atmIAndTimer  .loop(iterations)) aInt&= 0x1234;
			while (atmIIncTimer  .loop(iterations)) __sync_add_and_fetch(&syncInt, 1);
			while (atmIDecTimer  .loop(iterations)) __sync_fetch_and_add(&syncInt, 1);
			while (atmIAddTimer  .loop(iterations)) __sync_lock_test_and_set(&syncInt, 379);
			while (atmISubTimer  .loop(iterations)) aInt.fetch_add(341);
			while (atmIAndTimer  .loop(iterations)) aInt.exchange(341);
			while (atmIOrTimer   .loop(iterations)) aInt|= 0x5439;
			while (atmIXorTimer  .loop(iterations)) aInt^= 0xabcd;
			while (pushFifoTimer .loop(iterations)) syncFifo.push(4948);
			while (popFifoTimer  .loop(iterations)) syncFifo.pop(&fifoVal);
			while (chkAbortTimer .loop(iterations)) COSMOS_ABORT_CHECK("timeit","");
			while (iaddTagTimer  .loop(iterations)) intAdd(10191, 482);
			while (isubTagTimer  .loop(iterations)) intSub(10191, 482);
			while (imulTagTimer  .loop(iterations)) intMul(10191, 482);
			while (idivTagTimer  .loop(iterations)) intDiv(10191, 482);
			while (imovTagTimer  .loop(iterations)) intMov(10191, bival);
			while (laddTagTimer  .loop(iterations)) l64Add(10191, 482);
			while (lsubTagTimer  .loop(iterations)) l64Sub(10191, 482);
			while (lmulTagTimer  .loop(iterations)) l64Mul(10191, 482);
			while (ldivTagTimer  .loop(iterations)) l64Div(10191, 482);
			while (lmovTagTimer  .loop(iterations)) l64Mov(10191, blval);
			while (daddTagTimer  .loop(iterations)) dblAdd(10191.312, 482.75);
			while (dsubTagTimer  .loop(iterations)) dblSub(10191.312, 482.75);
			while (dmulTagTimer  .loop(iterations)) dblMul(10191.312, 482.75);
			while (ddivTagTimer  .loop(iterations)) dblDiv(10191.312, 482.75);
			while (dmovTagTimer  .loop(iterations)) dblMov(10191.312, bdval);
			while (dFuncTimer0   .loop(iterations)) dummyFunc(0);
			while (dFuncTimer1   .loop(iterations)) dummyFunc(1);
			while (dFuncTimer2   .loop(iterations)) dummyFunc(2);
			while (dFuncTimer10  .loop(iterations)) dummyFunc(10);
			while (dFuncTimer100 .loop(iterations)) dummyFunc(100);
			while (dFuncTagT100  .loopTag(iterations)) dummyFunc(100);
			while (strETimer     .loop(iterations)) buildStr(gbl_ePtr);
			while (str8Timer     .loop(iterations)) buildStr(gbl_v8Ptr);
			while (str32Timer    .loop(iterations)) buildStr(gbl_v32Ptr);
			{
				preLockTick.tag();
				Cosmos::Mutex::Lock myLock(critLockGroup); // Assure 1 thread at a time.
				postLockTick.tag();
				while (syncLockExcl.loop(iterations)) {
					Cosmos::Mutex::Lock myLock(critLockExcl);
					dummyFunc(10);
				}

				while (yield2Timer   .loop(iterations)) doSleep(0);

				while (bitMaskEqu.loop(iterations))  if (myMask1 != myMask2) matchCount++;
				while (bitMaskEqu512.loop(iterations)) if (myMask1 != myMaska1) matchCount++;
				while (bitMaskEqu128.loop(iterations)) if (myMask5 != myMaska5) matchCount++;
				while (bitMaskEqu2k.loop(iterations)) if (myMask6 != myMaska6) matchCount++;
				while (bitMaskHasI.loop(iterations)) if (myMask2.hasIntersect(myMask5)) matchCount++;
				while (bitMaskAnd.loop(iterations)) myMask4 = myMask2 & myMask3;
				while (bitMaskOr.loop(iterations))  myMask4 = myMask1 | myMask3;
				while (bitMaskXor.loop(iterations)) myMask4 = myMask1 ^ myMask3;
				while (bitMaskOrEq.loop(iterations))  myMask4 |= myMask3;
				while (bitMaskXorEq.loop(iterations)) myMask4 ^= myMask3;
				while (bitMaskAndEq.loop(iterations)) myMask4 &= myMask3;
				for (int j=0; (bitMaskAdd.loop(iterations)); j++) myMask4 += j%1024;

				endLockTick.tag();
			}

			threadWait(); // Assure CS lock fight is done with all threads engaged.
			strtFightTick.tag();
			while (syncLockFight.loop(iterations)) {
				Cosmos::Mutex::Lock myLock(critLockFight);
				dummyFunc(10);
			}
			endFightTick.tag();

			endTick.tag();
			durTOD = getTod() - startTOD;
			
			threadWait();
			printResults(Cosmos::ThreadedCOut::get());
		}
	public:
		typedef Cosmos::ManagedObjectPointer<TestSpeed> Pointer;
		static Pointer makeTester(int id) { return new TestSpeed(id); }
		void incRefCount() const { _refCount.inc(); }
		void destroy()           { if (_refCount.dec()) delete this; }

		void printResults(std::ostream &ostr) {
			Cosmos::Mutex::Lock myLock(critLockGroup); // Assure 1 thread at a time.
			ostr << "Processor speed:: "<<std::hex<<std::setfill('0')
				 << " self= 0x"<<std::setw(8)<<pthread_self()
				 <<std::dec<<std::setfill(' ')
				 <<", tid= "<<std::setw(5)<<gettid()
				 <<", pid= "<<std::setw(5)<<getpid()
				 <<" startTime= "<<Cosmos::SecondsValue(startTick.time(globalTick))
				 <<", startTick= "<<startTick.count(globalTick)
				 <<std::endl;

			ostr << std::endl;
			ostr << timeGetTod    << std::endl;
			ostr << timeCpuTick   << std::endl;
			ostr << timeWallTime  << std::endl;
			ostr << timeThreadCpu << std::endl;
			ostr << timeProcCpu   << std::endl;
			ostr << timeRUsage    << std::endl;
			ostr << yieldTimer    << std::endl;
			ostr << yield2Timer   << std::endl;
			ostr << pthdSelfTimer << std::endl;
			ostr << getTCxtTimer  << std::endl;
			ostr << atomicTimerI  << std::endl;
			ostr << atomicTimerD  << std::endl;
			ostr << intTimerI     << std::endl;
			ostr << intTimerD     << std::endl;
            ostr << atmIIncTimer  << std::endl;
            ostr << atmIDecTimer  << std::endl;
            ostr << atmIAddTimer  << std::endl;
            ostr << atmISubTimer  << std::endl;
            ostr << atmIAndTimer  << std::endl;
            ostr << atmIOrTimer   << std::endl;
            ostr << atmIXorTimer  << std::endl;
			ostr << pushFifoTimer << std::endl;
			ostr << popFifoTimer  << std::endl;
			ostr << chkAbortTimer << std::endl;
			ostr << std::endl;
			ostr << iaddTagTimer  << std::endl;
			ostr << isubTagTimer  << std::endl;
			ostr << imulTagTimer  << std::endl;
			ostr << idivTagTimer  << std::endl;
			ostr << imovTagTimer  << std::endl;
			ostr << laddTagTimer  << std::endl;
			ostr << lsubTagTimer  << std::endl;
			ostr << lmulTagTimer  << std::endl;
			ostr << ldivTagTimer  << std::endl;
			ostr << lmovTagTimer  << std::endl;
			ostr << daddTagTimer  << std::endl;
			ostr << dsubTagTimer  << std::endl;
			ostr << dmulTagTimer  << std::endl;
			ostr << ddivTagTimer  << std::endl;
			ostr << dmovTagTimer  << std::endl;
			ostr << std::endl;
			ostr << bitMaskEqu    << std::endl;
			ostr << bitMaskEqu128 << std::endl;
			ostr << bitMaskEqu512 << std::endl;
			ostr << bitMaskEqu2k  << std::endl;
			ostr << bitMaskHasI   << std::endl;
			ostr << bitMaskAndEq  << std::endl;
			ostr << bitMaskOrEq   << std::endl;
			ostr << bitMaskXorEq  << std::endl;
			ostr << bitMaskAdd    << std::endl;
			ostr << bitMaskAnd    << std::endl;
			ostr << bitMaskOr     << std::endl;
			ostr << bitMaskXor    << std::endl;
			ostr << std::endl;
			ostr << dFuncTimer0   << std::endl;
			ostr << dFuncTimer1   << std::endl;
			ostr << dFuncTimer2   << std::endl;
			ostr << dFuncTimer10  << std::endl;
			ostr << dFuncTimer100 << std::endl;
			ostr << dFuncTagT100  << std::endl;
			ostr << std::endl;
			ostr << strETimer     << " == " << buildStr(gbl_ePtr)   << std::endl;
			ostr << str8Timer     << " == " << buildStr(gbl_v8Ptr)  << std::endl;
			ostr << str32Timer    << " == " << buildStr(gbl_v32Ptr) << std::endl;
			ostr << std::endl;

			ostr <<"  Exclusive SyncLock waitTick:"<<Cosmos::SecondsValue(preLockTick.time(globalTick))
				 <<", startTick:"<<Cosmos::SecondsValue(postLockTick.time(globalTick))
				 <<", endTick:"<<Cosmos::SecondsValue(endLockTick.time(globalTick))
				 <<", Dur:"<<Cosmos::SecondsValue(endLockTick.time(postLockTick))
				 <<std::endl;
			ostr << syncLockExcl  << std::endl;

			ostr <<"  SyncLock Fight    startTick:"<<Cosmos::SecondsValue(strtFightTick.time(globalTick))
				 <<", endTick:"<<Cosmos::SecondsValue(endFightTick.time(globalTick))
				 <<", Dur:"<<Cosmos::SecondsValue(endFightTick.time(strtFightTick))
				 <<std::endl;
			ostr << syncLockFight << std::endl;
			ostr << std::endl;

			ostr << "  Test: endTime="<<Cosmos::SecondsValue(endTick.time(globalTick))
				 <<", endTick= "<<endTick.count(globalTick)
				 <<", numTicks= "<<(endTick.count(startTick))
				 <<std::endl
				 <<"  duration="<<Cosmos::SecondsValue(endTick.time(startTick))
				 <<"  durTOD="<<Cosmos::SecondsValue(durTOD)
				 <<"  tickFreq="<<Cosmos::FrequencyValue(endTick.count(startTick)/durTOD)
				 <<std::endl
				 <<std::endl;

			//COSMOS_THROW(Cosmos::RuntimeError, "Testing error throw in thread", getName());
		}
	};

class SpeedTest : public Cosmos::UnitTest
{
    unsigned char *_stackTop; // Stack position captured to help debug valgrind/helgrind issues.

public:
	SpeedTest(int argc, char *argv[], unsigned char *top): _stackTop(top) {
		if (argc > 1) {
			std::string tmpIn;
			std::cout << "Press return to continue:"<<std::endl;	
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
	}

	~SpeedTest() {};
	void Run();


private:

	Cosmos::ManagedObjectVector<TestSpeed> _testThreads;
	int activeThreads() {
		int num(0);
		for(unsigned int i(0); i<_testThreads.size(); ++i)
			if (_testThreads[i]->isRunning()) ++num;
		return num;
	}
	void trigger(int id) {
		while (readyCnt.get() < activeThreads()) doSleep(0);
		{
			Cosmos::Mutex::Lock isReady(readyWait);
			while (!readyCnt.dec());
			readyWait.signal();
		}
		while (execCnt.get() < activeThreads()) doSleep(0);
		{
			Cosmos::Mutex::Lock canGo(execWait);
			while (!execCnt.dec());
			execWait.signal();
		}
	}

    //---------------------------------------------------------------------------------
    // Put future data test into a thread so it will not crash the main thread stack.
	class FutureDataTest : public Cosmos::BasicThread {
        unsigned char *_mainStk;

        class FDatExec : public Cosmos::FutureData {
            class AtomicDouble {
                mutable Cosmos::Mutex _mu;
                double _val;
            public:
            AtomicDouble(double d=0): _val(d) {}
                ~AtomicDouble() {}
                void store(double d) { 
                    Cosmos::Mutex::Lock lock(_mu);
                    _val = d;
                }
                double load() const { 
                    Cosmos::Mutex::Lock lock(_mu);
                    return _val;
                }
            private: // Disallow copies of any kind.
                AtomicDouble(const AtomicDouble&);
                AtomicDouble &operator=(const AtomicDouble&);
            };

            Cosmos::AtomicCounter _rcnt;
            int    _lpCnt;
            double _initVal;
            AtomicDouble _rval;
            void UserCode() {
                _rcnt.inc();
                double tval(_rval.load());
                for(int i(0); i<_lpCnt; ++i) {
                    tval=dblDiv(tval, 1.01);
                }
                _rval.store(tval);
            }
        public: 
            FDatExec(int i, double d): _lpCnt(i), _initVal(d), _rval(0) {}
            ~FDatExec() {}
            void reinitialize() {
                _rval.store(_initVal);
                FutureData::reinitialize();
            }
            void runLocal() {
                reinitialize();
                setStart();
                UserCode();
                setDone();
            }
            double getRslt() const { return _rval.load(); }
            int    getRCnt() const { return _rcnt.get(); }
        private:
            FDatExec(const FDatExec&);
            FDatExec &operator=(const FDatExec&);
        };

        void execFDatTbl(Cosmos::FutureData::Table &tbl) {
            const Cosmos::FutureData::Table::const_iterator etr(tbl.end());
            for(Cosmos::FutureData::Table::const_iterator itr(tbl.begin()); itr!=etr; ++itr)
                (*itr)->reinitialize();
            Cosmos::FutureData::ThreadPool::TriggerExecution(tbl);
            Cosmos::MicroSecDelay tOut;
            bool done(false);
            while(!done) {
                done = true;
                tOut = 100000;
                for(Cosmos::FutureData::Table::const_iterator itr(tbl.begin()); itr!=etr; ++itr) 
                    if (!(*itr)->waitForDone(tOut)) done = false;
            }
        }

        std::string fdatInfo(Cosmos::FutureData *fdat) {
            long double rval(static_cast<FDatExec*>(fdat)->getRslt());
            unsigned long long    rcnt(static_cast<FDatExec*>(fdat)->getRCnt());
            std::string str(" ");
            str += std::to_string(rcnt);
            str += " ";
            if ((rval >= -1e250) && (rval <= 1e250)) str += std::to_string(rval);
            else if (rval > 1e250) str += "PHugeDoubleValue";
            else str += "UnexpectedDoubleValue";
            return str;
        }

        void Exec() {
            unsigned char testTop(0);

            Cosmos::LoopTimer fDataSLclExc("  FutData LclSml Time");
            Cosmos::LoopTimer fDataMLclExc("  FutData LclMid Time");
            Cosmos::LoopTimer fDataBLclExc("  FutData LclBig Time");
            Cosmos::LoopTimer fDataST2Exc ("  FutData T2-Sml Time");
            Cosmos::LoopTimer fDataMT2Exc ("  FutData T2-Mid Time");
            Cosmos::LoopTimer fDataBT2Exc ("  FutData T2-Big Time");
            Cosmos::LoopTimer fDataST4Exc ("  FutData T4-Sml Time");
            Cosmos::LoopTimer fDataMT4Exc ("  FutData T4-Mid Time");
            Cosmos::LoopTimer fDataBT4Exc ("  FutData T4-Big Time");

            Cosmos::FutureData::Pointer smPtr(new FDatExec(1,5924E4));
            Cosmos::FutureData::Pointer mdPtr(new FDatExec(5000,5924E24));
            Cosmos::FutureData::Pointer bgPtr(new FDatExec(50000,5924E230));
            Cosmos::FutureData::Table smT2Tbl;
            Cosmos::FutureData::Table mdT2Tbl;
            Cosmos::FutureData::Table bgT2Tbl;
            Cosmos::FutureData::Table smT4Tbl;
            Cosmos::FutureData::Table mdT4Tbl;
            Cosmos::FutureData::Table bgT4Tbl;
            smT2Tbl.push_back(new FDatExec(1,7924E4));
            smT2Tbl.push_back(new FDatExec(1,8924E4));
            smT4Tbl.push_back(new FDatExec(1,9924E4));
            smT4Tbl.push_back(new FDatExec(1,2924E4));
            smT4Tbl.push_back(new FDatExec(1,3924E4));
            smT4Tbl.push_back(new FDatExec(1,4924E4));
            mdT2Tbl.push_back(new FDatExec(5000,7924E24));
            mdT2Tbl.push_back(new FDatExec(5000,8924E34));
            mdT4Tbl.push_back(new FDatExec(5000,9924E44));
            mdT4Tbl.push_back(new FDatExec(5000,2924E54));
            mdT4Tbl.push_back(new FDatExec(5000,3924E64));
            mdT4Tbl.push_back(new FDatExec(5000,4924E74));
            bgT2Tbl.push_back(new FDatExec(50000,9924E240));
            bgT2Tbl.push_back(new FDatExec(50000,8924E200));
            bgT4Tbl.push_back(new FDatExec(50000,7924E231));
            bgT4Tbl.push_back(new FDatExec(50000,6924E232));
            bgT4Tbl.push_back(new FDatExec(50000,5924E233));
            bgT4Tbl.push_back(new FDatExec(50000,4924E234));

            int loopcnt = iterations/10;
            while (fDataSLclExc .loop(loopcnt)) static_cast<FDatExec*>(smPtr.get())->runLocal();
            while (fDataMLclExc .loop(loopcnt)) static_cast<FDatExec*>(mdPtr.get())->runLocal();
            while (fDataBLclExc .loop(loopcnt)) static_cast<FDatExec*>(bgPtr.get())->runLocal();
            while (fDataST2Exc  .loop(loopcnt)) execFDatTbl(smT2Tbl);
            while (fDataMT2Exc  .loop(loopcnt)) execFDatTbl(mdT2Tbl);
            while (fDataBT2Exc  .loop(loopcnt)) execFDatTbl(bgT2Tbl);
            while (fDataST4Exc  .loop(loopcnt)) execFDatTbl(smT4Tbl);
            while (fDataMT4Exc  .loop(loopcnt)) execFDatTbl(mdT4Tbl);
            while (fDataBT4Exc  .loop(loopcnt)) execFDatTbl(bgT4Tbl);

            std::ostream &ostr(Cosmos::ThreadedCOut::get());
            unsigned char currPos(0);
            ostr <<"\n FutureData test: TestThreadId= "<<pthread_self()
                 <<", MainThreadStack= "<<(void*)_mainStk<<", TestStack= "<<(void*)&testTop
                 <<", CurrPos="<<(void*)&currPos<<", depth="<<(&testTop - &currPos)
                 <<std::endl;
            ostr << fDataSLclExc  << fdatInfo(smPtr.get()) << std::endl;
            ostr << fDataMLclExc  << fdatInfo(mdPtr.get()) << std::endl;
            ostr << fDataBLclExc  << fdatInfo(bgPtr.get()) << std::endl;
            ostr << fDataST2Exc   << fdatInfo(smT2Tbl[0]) << std::endl;
            ostr << fDataMT2Exc   << fdatInfo(mdT2Tbl[0]) << std::endl;
            ostr << fDataBT2Exc   << fdatInfo(bgT2Tbl[0]) << std::endl;
            ostr << fDataST4Exc   << fdatInfo(smT4Tbl[0]) << std::endl;
            ostr << fDataMT4Exc   << fdatInfo(mdT4Tbl[0]) << std::endl;
            ostr << fDataBT4Exc   << fdatInfo(bgT4Tbl[0]) << std::endl;
            ostr << std::endl;
        }
        
	public:
		~FutureDataTest() {}
        FutureDataTest(unsigned char *mstk): 
			BasicThread("FutureDataTestThread"), _mainStk(mstk) {
			startup(); // Fully instantiated, trigger our startup.
		}
            
    private: // Disallow copies of any kind.
		FutureDataTest(const FutureDataTest&);
		FutureDataTest &operator=(const FutureDataTest&);
	};
    //---------------------------------------------------------------------------------
};

void SpeedTest::Run()
{
	Cosmos::LoopTimer basicTimer   ("  Basic Loop     Time");
	Cosmos::LoopTimer basicTagTimer("  Basic Tag      Time");

	doSleep(20); // Let any prior IO complete flush.

	while (basicTimer    .loop(iterations));
	while (basicTagTimer .loopTag(iterations));

	int numProc(Cosmos::ProcCpuInfo::reference().NumProcessors());

	// Create our threads for the test.  
	//  They will auto start and the wait for triggering.
	for(int i(0); i < numProc; ++i)
		_testThreads.push_back(TestSpeed::makeTester(i));

	doSleep(20); // Let any prior IO complete flush.

	trigger(1);
	trigger(2);

	while (readyCnt.get() < activeThreads()) doSleep(0);

    std::ostream &ostr(Cosmos::ThreadedCOut::get());
	ostr << Cosmos::ProcCpuInfo::reference() <<std::endl;

	ostr << "Simple speed test "<<std::hex<<std::setfill('0')
         << " tid= 0x"<<std::setw(8)<<pthread_self()
         <<", pid= 0x"<<std::setw(8)<<getpid()
         <<std::dec<<std::setfill(' ')
         <<std::endl
         <<"                      startTime="<<Cosmos::SecondsValue(globalTick.time())
         <<", startTick= "<<globalTick.count()
         <<std::endl;

	ostr << std::endl;
	ostr << basicTimer    << std::endl;
	ostr << basicTagTimer << std::endl;
	ostr << std::endl;

	trigger(3);

	Cosmos::MicroSecDelay tOut(10000000); // 10seconds to print out.
	while ((activeThreads() > 0) && !tOut.isDone());

	Cosmos::CpuTickTime endTick;
	double durTOD = getTod() - globalTOD;

	double durTime(endTick.time(globalTick));
	ostr << "  Overall TestTime:"
         <<" endTime="<<Cosmos::SecondsValue(endTick.time())
         <<", duration="<<Cosmos::SecondsValue(durTime)
         <<std::endl
         <<"            endTick= "<<endTick.count()
         <<", numTicks= "<<(endTick.count(globalTick))
         <<", freq="<<Cosmos::FrequencyValue(((double)(endTick.count(globalTick)))/durTime)
         <<std::endl
         <<"            durTOD="<<Cosmos::SecondsValue(durTOD)
         <<", tickFreq="<<Cosmos::FrequencyValue(endTick.count(globalTick)/durTOD)
         <<", freq="<<Cosmos::FrequencyValue(Cosmos::ProcCpuInfo::reference().ClockRate())
         <<std::endl;

	if (activeThreads() > 0)
		COSMOS_THROW(Cosmos::RuntimeError, "Test threads still active","");

	bool err(false);
	for(unsigned int i(0); i < _testThreads.size(); ++i) {
		if (_testThreads[i]->hasException()) {
			Cosmos::BasicThread *thrd(_testThreads[i]);
			err = true;
			if (thrd->getBaseException())
				ostr<<"**** Thread " <<thrd->getName()
                    <<" had an exception:"<<std::endl
                    <<thrd->getBaseException()->what()<<std::endl;
			else if (!thrd->getStdExceptionString().empty())
				ostr<<"**** Thread " <<thrd->getName()
                    <<" had an std::exception:"<<std::endl
                    <<thrd->getStdExceptionString()<<std::endl;
			else 
				ostr<<"**** Thread " <<thrd->getName()
                    <<" had an unknownn exception"<<std::endl;
		}
	}

    {
        // Execute FutureDataTest in a sub-thread to get around std lib issue with 
        //  mainthread entry depth triggered when running in valgrind.  See SPR161119
        FutureDataTest ftest(_stackTop);
        while(!ftest.waitForDone(1000));
        ftest.shutdown();
    }

	if (err) UT_FAIL("SpeedTest had an unexpected error");
	else     UT_PASS("SpeedTest ran as expected");
}
}

int main(int argc, char **argv)
{
    unsigned char stackTop(0); // Stack position added to help debug valgrind/helgrind issues.
	SpeedTest test(argc, argv, &stackTop);
	test.DoRun();
}
