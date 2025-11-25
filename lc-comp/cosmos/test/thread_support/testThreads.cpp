#include <unistd.h>
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/thread_support/AsyncFifo.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/thread_support/ThreadedCOut.h"
#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/exception/Abort.h"
#include <iomanip>

#include "cosmlib/numeric/Random.h"

using namespace LTXC;

class ThreadTest : public Cosmos::UnitTest
{
	class LockedBool {
		mutable Cosmos::Mutex _mu;
		bool          _val;
	public:
		LockedBool(bool v=false): _mu(__FILE__), _val(v) {}
		~LockedBool() {}

		operator bool() const { 
			Cosmos::Mutex::Lock lock(_mu);
			return _val;
		}
		LockedBool &operator=(bool v) { 
			Cosmos::Mutex::Lock lock(_mu);
			_val = v;
			return *this;
		}

	private: 
		LockedBool(const LockedBool&);
		LockedBool operator=(const LockedBool&);
	};

	//-----------------------------------------------------
	class ExceptionTester : public Cosmos::BasicThread {
		int throwErr;
		
		void Exec() {
			if (throwErr == 0) return;
			if (throwErr == 1)
				COSMOS_THROW(Cosmos::RuntimeError, "ThreadTester:: TestError", "");
			throw "this is an Unknown error.";
		}

	public:
		ExceptionTester(int eflg):
			BasicThread(eflg<1?"ExcTest=Rtn":eflg<2?"ExcTest=Base":"ExcTest=Ukn"), throwErr(eflg) {
		}
		virtual ~ExceptionTester() {
			//shutdown(); // Assure shutdown prior to self deletion.
		}
		void kickit() { startup(); }

	private: // Disallow copies of any kind.
		ExceptionTester(const ExceptionTester&);
		ExceptionTester &operator=(const ExceptionTester&);
	};
	//-----------------------------------------------------
	//-----------------------------------------------------
	class AbortTester : public Cosmos::BasicThread {
		LockedBool _forceQuit;

		void Exec() {
			while (!_forceQuit) {
				COSMOS_ABORT_CHECK("AbortTester:Exec thread","");
				// Using OS mechanism, give up CPU momentarily for others to use.
				sched_yield();
			}
            Cosmos::ThreadedCOut::get()<<"AbortTester done:    "<<this<<std::endl;
		}

	public:
		AbortTester(): 
			BasicThread("AbortTester"), _forceQuit(false) {
		}
		virtual ~AbortTester() {
			shutdown(5); // Assure shutdown prior to self deletion.
            Cosmos::ThreadedCOut::get()<<"AbortTester deleted: "<<this<<std::endl;
		}
		void kickit() { startup(); }
		void forceQuit() { _forceQuit = true; }

	private: // Disallow copies of any kind.
		AbortTester(const AbortTester&);
		AbortTester &operator=(const AbortTester&);
	};
	//-----------------------------------------------------
	//-----------------------------------------------------
	class DelayTester : public Cosmos::BasicThread {
		Cosmos::AtomicCounter _loopCount;
		int  _usWait;
		LockedBool _forceQuit;

		void Exec() {
			while (!_forceQuit) {
				Cosmos::MicroSecDelay::wait(_usWait);
				_loopCount.inc();
			}
		}

	public:
		DelayTester(int wt): 
			BasicThread("DelayTester"), _usWait(wt), _forceQuit(false) {
		}
		virtual ~DelayTester() { 
			shutdown(); // Assure shutdown prior to self deletion.
		}
		void kickit() { startup(); }
		void forceQuit() { _forceQuit = true; }

		unsigned int loopCount() const { return _loopCount.get(); }

	private: // Disallow copies of any kind.
		DelayTester(const DelayTester&);
		DelayTester &operator=(const DelayTester&);
	};
	//-----------------------------------------------------
	//-----------------------------------------------------
	class AsyncTester : public Cosmos::BasicThread {
		Cosmos::AsyncFifo<64,int> _testFifo;
		Cosmos::AtomicCounter _loopCount;
		int  _msWait;
		LockedBool _forceQuit;

		void Exec() {
			int data;
			while (!_forceQuit) {
				_testFifo.popWait(&data, _msWait);
				_loopCount.inc();
			}
		}

	public:
		AsyncTester(int wt): 
			BasicThread("ASyncTester"), _msWait(wt), _forceQuit(false) {
		}
		virtual ~AsyncTester() {
			shutdown(); // Assure shutdown prior to self deletion.
		}
		void kickit() { startup(); }
		void pushD(int d) { _testFifo.push(d); }
		void forceQuit() { _forceQuit = true; }

		unsigned int loopCount() const { return _loopCount.get(); }

	private: // Disallow copies of any kind.
		AsyncTester(const AsyncTester&);
		AsyncTester &operator=(const AsyncTester&);
	};
	//-----------------------------------------------------
	//-----------------------------------------------------
	template<typename T> class ThreadKicker {
		T *_ptr;
	public:
		ThreadKicker(T *p): _ptr(p) { 
			Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
				<<_ptr<<" ThreadTest: "<<_ptr->getUniqueId()<<" started"<<std::endl;
			_ptr->kickit(); 
		}
		~ThreadKicker() { 
			Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
				<<_ptr<<" ThreadTest: "<<_ptr->getUniqueId()<<" done with thread"<<std::endl;
			delete _ptr;
		}
		T *operator->() { return _ptr; }
	private: // Disallow copies of any kind.
		ThreadKicker(const ThreadKicker&);
		ThreadKicker &operator=(const ThreadKicker&);
	};
	//-----------------------------------------------------
	//-----------------------------------------------------

public:
	ThreadTest(int argc, char *argv[]);
	~ThreadTest() {};
	void Run();

private:
	bool doExceptionTest(std::ostream&, int doErr);
	void testThreadExceptions(std::ostream&);
	void testThreadAbort(std::ostream&);
	void testDelayAbort(std::ostream&);
	void testAsyncAbort(std::ostream&);

	void testFuturePool(std::ostream&);

	bool processInput(int argc, char *argv[]);
	void printHelp();
	bool checkSpeed;
	bool noFail;
};

//----------------------------------------------------------------------------------
ThreadTest::ThreadTest(int argc, char *argv[]):
	checkSpeed(0), noFail(0)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (char *str) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << " " << str << std::endl;
		error = 1;
	}
	if (error) 
		printHelp();
}

bool ThreadTest::processInput(int argc, char *argv[])
{
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if ((c = *cptr++) != '-') return (true);

		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if      (token == "checkspeed") checkSpeed = 1;
		else if (token == "nofail")     noFail     = 0;
		else if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else error = true;
	}
	return (error);
}

void ThreadTest::printHelp()
{
	std::cout << std::endl
			  << " BitMaskTest parameters: "                                               << std::endl
			  << "  -checkSpeed :: If given, speed tests run and test limits."                << std::endl
			  << "  -noFail     :: Log all results, skipping test-failure reporting."         << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger."                    << std::endl
			  << std::endl;
}

//------------------------------------------------------------------------------------------------
bool ThreadTest::doExceptionTest(std::ostream &ostr, int doErr) 
{
	ThreadKicker<ExceptionTester> tthread(new ExceptionTester(doErr));
	bool stat = tthread->waitForDone(10000);
	if (!stat) {
		ostr<< " Thread did not complete correctly. "<<std::endl;
		return false;
	}
	ostr<<" Thread completed, expected "<<doErr<<", test had";
	bool err=false;
	if (!tthread->hasException()) 
		ostr << " no exception"<<((err=(doErr!=0))?", ****** Error":"");
	else {
		err = (doErr == 0);
		ostr << " an exception";
		if (tthread->hasUnknownException()) {
			err = (doErr != 2);
			ostr << ", as Unknown";
		}
		Cosmos::BaseException *e = tthread->getBaseException();
		if (!e) {
			const std::string &estr(tthread->getStdExceptionString());
			if (estr.empty()) ostr << ", with no BaseException";
			else ostr << ", stdExp: "<<estr;
		}
		else ostr <<", "<<e->getErrorData().getDetail();
	}
	ostr<<std::endl;

	return noFail ? true : !err;
}

//----------------------------------------------------------------------------------
void ThreadTest::testThreadExceptions(std::ostream &ostr)
{
	if (!doExceptionTest(ostr, 0)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 1)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 0)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 1)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 0)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 2)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 1)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 0)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 2)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 0)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 1)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	if (!doExceptionTest(ostr, 0)) UT_FAIL ("Error in ThreadTest::testThreadExceptions");
	ostr <<"  ++++ Test ran to completion ++++"<<std::endl;
}
	
//----------------------------------------------------------------------------------
void ThreadTest::testThreadAbort(std::ostream &ostr)
{
	ostr<<"  Testing thread abort mechanism"<<std::endl;
	ThreadKicker<AbortTester> abortTest0(new AbortTester());
	UT_CONFIRM(!abortTest0->waitForDone(100));
	{
		ThreadKicker<AbortTester> abortTest1(new AbortTester()); // Do without abort.
		UT_CONFIRM(!abortTest1->waitForDone(100));
		UT_CONFIRM(!abortTest1->waitForDone(100));
		abortTest1->forceQuit();
		UT_CONFIRM(abortTest1->waitForDone(10000));
		UT_CONFIRM(!abortTest1->hasException());
	}
	UT_CONFIRM(!abortTest0->waitForDone(100));
	{
		ThreadKicker<AbortTester> abortTest2(new AbortTester()); // Do with abort.
		UT_CONFIRM(!abortTest2->waitForDone(100));
		UT_CONFIRM(!abortTest2->waitForDone(100));
		Cosmos::BaseAbort::AbortThread(abortTest2->getThreadId());
		UT_CONFIRM(abortTest2->waitForDone(10000));
		UT_CONFIRM(abortTest2->hasException());
		UT_CONFIRM(dynamic_cast<Cosmos::BaseAbort*>(abortTest2->getBaseException()) != 0);
		ostr <<"    "<<abortTest2->getBaseException()->what()<<std::endl;
	}
	UT_CONFIRM(!abortTest0->waitForDone(100));
	abortTest0->forceQuit();
	UT_CONFIRM(abortTest0->waitForDone(10000));
	UT_CONFIRM(!abortTest0->hasException());
}

//----------------------------------------------------------------------------------
void ThreadTest::testDelayAbort(std::ostream &ostr)
{
	ostr<<"  Testing abort within a delay"<<std::endl;
	ThreadKicker<DelayTester> delayTest0(new DelayTester(0));
	UT_CONFIRM(!delayTest0->waitForDone(100));

	{
		ThreadKicker<DelayTester> delayTest1(new DelayTester(0)); // Do without abort.
		unsigned int loopCntA = delayTest1->loopCount();

		unsigned int loopCntB = delayTest1->loopCount();
		for (int i = 0; (i < 100) && (loopCntB == loopCntA); ++i)
		{
			UT_CONFIRM(!delayTest1->waitForDone(100));
			loopCntB = delayTest1->loopCount();
		}
		UT_CONFIRM(loopCntB > loopCntA);

		unsigned int loopCntC = delayTest1->loopCount();
		for (int i = 0; (i < 100) && (loopCntC == loopCntB); ++i)
		{
			UT_CONFIRM(!delayTest1->waitForDone(100));
			loopCntC = delayTest1->loopCount();
		}
		UT_CONFIRM(loopCntC > loopCntB);

		delayTest1->forceQuit();
		UT_CONFIRM(delayTest1->waitForDone(10000));
		UT_CONFIRM(!delayTest1->hasException());
	}

	UT_CONFIRM(!delayTest0->waitForDone(100));

	{
		ThreadKicker<DelayTester> delayTest2(new DelayTester(0)); // Do with abort.
		UT_CONFIRM(!delayTest2->waitForDone(100));
		UT_CONFIRM(!delayTest2->waitForDone(100));
		Cosmos::BaseAbort::AbortThread(delayTest2->getThreadId());
		UT_CONFIRM(delayTest2->waitForDone(10000));
		UT_CONFIRM(delayTest2->hasException());
		UT_CONFIRM(dynamic_cast<Cosmos::BaseAbort*>(delayTest2->getBaseException()) != 0);
		ostr <<"    "<<delayTest2->getBaseException()->what()<<std::endl;
	}

	{
		ThreadKicker<DelayTester> delayTest3(new DelayTester(10000000)); // Do with abort.
		unsigned int loopCnt = delayTest3->loopCount();
		UT_CONFIRM(!delayTest3->waitForDone(100));
		UT_CONFIRM(delayTest3->loopCount() == loopCnt);
		UT_CONFIRM(!delayTest3->waitForDone(100));
		UT_CONFIRM(delayTest3->loopCount() == loopCnt);
		Cosmos::BaseAbort::AbortThread(delayTest3->getThreadId());
		UT_CONFIRM(delayTest3->waitForDone(10000));
		UT_CONFIRM(delayTest3->hasException());
		UT_CONFIRM(dynamic_cast<Cosmos::BaseAbort*>(delayTest3->getBaseException()) != 0);
		ostr <<"    "<<delayTest3->getBaseException()->what()<<std::endl;
	}
	UT_CONFIRM(!delayTest0->waitForDone(100));
	delayTest0->forceQuit();
	UT_CONFIRM(delayTest0->waitForDone(10000));
	UT_CONFIRM(!delayTest0->hasException());
}

//----------------------------------------------------------------------------------
void ThreadTest::testAsyncAbort(std::ostream &ostr)
{
	ostr<<"  Testing abort within an asyncFifo event wait point"<<std::endl;
	ThreadKicker<AsyncTester> asyncTest0(new AsyncTester(10));
	UT_CONFIRM(!asyncTest0->waitForDone(100));
	{
		ThreadKicker<AsyncTester> asyncTest1(new AsyncTester(10)); // Do without abort.
		unsigned int loopCntA = asyncTest1->loopCount();
		UT_CONFIRM(!asyncTest1->waitForDone(100));
		unsigned int loopCntB = asyncTest1->loopCount();
		UT_CONFIRM(loopCntB >= loopCntA);
		UT_CONFIRM(!asyncTest1->waitForDone(100));
		unsigned int loopCntC = asyncTest1->loopCount();
		UT_CONFIRM(loopCntC >= loopCntB);
		asyncTest1->forceQuit();
		UT_CONFIRM(asyncTest1->waitForDone(10000));
		UT_CONFIRM(!asyncTest1->hasException());
	}
	UT_CONFIRM(!asyncTest0->waitForDone(100));
	{
		ThreadKicker<AsyncTester> asyncTest2(new AsyncTester(10)); // Do with abort.
		UT_CONFIRM(!asyncTest2->waitForDone(100));
		UT_CONFIRM(!asyncTest2->waitForDone(100));
		Cosmos::BaseAbort::AbortThread(asyncTest2->getThreadId());
		UT_CONFIRM(asyncTest2->waitForDone(10000));
		UT_CONFIRM(asyncTest2->hasException());
		UT_CONFIRM(dynamic_cast<Cosmos::BaseAbort*>(asyncTest2->getBaseException()) != 0);
		ostr <<"    "<<asyncTest2->getBaseException()->what()<<std::endl;
	}
	{
		ThreadKicker<AsyncTester> asyncTest3(new AsyncTester(10000)); // Do with 10sec delay assuring we pause for wait.
		unsigned int loopCnt = asyncTest3->loopCount();
		UT_CONFIRM(!asyncTest3->waitForDone(100));
		UT_CONFIRM(asyncTest3->loopCount() == loopCnt);
		UT_CONFIRM(!asyncTest3->waitForDone(100));
		UT_CONFIRM(asyncTest3->loopCount() == loopCnt);
		asyncTest3->pushD(0); // Wake up thread with data.
		UT_CONFIRM(!asyncTest3->waitForDone(100));
		UT_CONFIRM(asyncTest3->loopCount() == loopCnt+1);
		Cosmos::BaseAbort::AbortThread(asyncTest3->getThreadId());
		UT_CONFIRM(asyncTest3->waitForDone(10000));
		UT_CONFIRM(asyncTest3->hasException());
		UT_CONFIRM(dynamic_cast<Cosmos::BaseAbort*>(asyncTest3->getBaseException()) != 0);
		ostr <<"    "<<asyncTest3->getBaseException()->what()<<std::endl;
	}
	UT_CONFIRM(!asyncTest0->waitForDone(100));
	asyncTest0->forceQuit();
	UT_CONFIRM(asyncTest0->waitForDone(10000));
	UT_CONFIRM(!asyncTest0->hasException());
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/numeric/EngValue.h"
namespace {
	class DspCalc : public Cosmos::FutureData {
		const Cosmos::ConstArrayOfDouble dim1;
		const Cosmos::ConstArrayOfDouble dim2;
		Cosmos::ArrayOfDouble            work1;
		Cosmos::ArrayOfDouble            work2;
		Cosmos::ArrayOfDouble             out1;
		double fact1, fact2, offs1, offs2;
		double ratio1;
		int loopCount;
		void *tid;

		Cosmos::CpuTickTime trgTime;
		Cosmos::CpuTickTime strTime;
		Cosmos::CpuTickTime endTime;
		Cosmos::CpuTickTime donTime;

		void UserCode() {
			strTime.tag();
			tid = getTObj();
			double sum(0);
			while(--loopCount >= 0) {
				double adj(sum / (dim1.size() + dim2.size()));
				for(int i(0); i < dim1.size(); ++i)
					work1[i] = (dim1[i] * fact1) + offs1 + adj;
				for(int i(0); i < dim2.size(); ++i)
					work2[i] = (dim2[i] * fact2) + offs2 + adj;

				for(int i(0), k(0); i < dim1.size(); ++i)
					for(int j(0); j < dim2.size(); ++j, ++k) {
						double val(dim1[i] * dim2[j] * ratio1);
						out1[k] = val;
						sum += val;
					}
			}
			endTime.tag();
		}

		~DspCalc() { } // Only deletable by dispose method.
	public:
		DspCalc(const Cosmos::ConstArrayOfDouble &d1, 
				const Cosmos::ConstArrayOfDouble &d2,
				double f1, double f2, double o1, double o2,
				double r, int lpc):
			dim1(d1), dim2(d2), fact1(f1), fact2(f2), 
			offs1(o1), offs2(o2), ratio1(r), loopCount(lpc), tid(0),
			trgTime(0), strTime(0), endTime(0), donTime(0) {
			if (loopCount <= 0) loopCount =1;
			work1.resize(dim1.size());
			work2.resize(dim2.size());
			out1.resize(dim1.size()*dim2.size());
		}

		void go(bool direct) { 
			if (trgTime.count() != 0) return;
			trgTime.tag();
			if (direct) {
				UserCode();
				donTime.tag();
			}
			else
				triggerExecution();
		}
		void finish() { 
			if (donTime.count() != 0) return;

			while (!isDone())
				usleep(20000);

			donTime.tag();
		}

		double totalTime() {
			if (donTime.count() == 0) return 0;
			return donTime.time(trgTime);
		}
		double runTime() {
			if (donTime.count() == 0) return 0;
			return endTime.time(strTime);
		}
		double startOverhead() {
			if (donTime.count() == 0) return 0;
			return strTime.time(trgTime);
		}
		double doneDetect() {
			if (donTime.count() == 0) return 0;
			return donTime.time(endTime);
		}

		void displayInfo(int i, std::ostream &str) {
			double shrd(startOverhead());
			double ohrd(doneDetect() + shrd);
			str<<" Task["<<i<<"] == "<<Cosmos::SecondsValue(runTime())
			   <<" "<<Cosmos::SecondsValue(totalTime())
			   <<" "<<Cosmos::SecondsValue(shrd)
			   <<" "<<Cosmos::SecondsValue(ohrd)
			   <<" "<<tid
			   <<" "<<getStateName()
			   <<std::endl;
		}

	private: // Disallow copies of any kind.
		DspCalc(const DspCalc&);
		DspCalc &operator=(const DspCalc&);
	};

	enum { NumTbls = 10 };
	Cosmos::ArrayOfDouble _d1Tbl[NumTbls];
	Cosmos::ArrayOfDouble _d2Tbl[NumTbls];
	void initTables(int d1, int d2) {
		if (_d1Tbl[0].size() > 0) return; // Only do once.
		if (d1 < 4) d1 = 4;
		if (d2 < 8) d2 = 8;
		double seed(Cosmos::CpuTickTime::readCpuClockCount());
		seed /= 1000000;
		for(int i(0); i < NumTbls; ++i) {
			_d1Tbl[i].resize(d1);
			for(int j(0); j < d1; ++j)
				_d1Tbl[i][j] = (double) seed * LTXC::Cosmos::rand_r();

			_d2Tbl[i].resize(d2);
			for(int j(0); j < d2; ++j)
				_d2Tbl[i][j] = (double) seed * LTXC::Cosmos::rand_r();
		}
	}

	enum { Direct_Run, SingleTrig, TableTrig };
	void runTest(std::ostream &ostr, int mode, int numTasks, int lpCnt) {
		//unsigned int s = 1;
		initTables(20,40);		// Assure tables are initialized.
		Cosmos::FutureData::Table tasks;
		while(tasks.size() < numTasks) 
			tasks.push_back(new DspCalc(_d1Tbl[tasks.size()%NumTbls],
										_d2Tbl[tasks.size()%NumTbls],
										3,5,10,1.3,0.123,lpCnt));
		Cosmos::CpuTickTime startit;
		if (mode == TableTrig) 
			Cosmos::FutureData::ThreadPool::TriggerExecution(tasks);
		else
			for(int i(0); i < tasks.size(); ++i)
				static_cast<DspCalc*>(tasks[i])->go(mode == Direct_Run);

		for(int i(0); i < tasks.size(); ++i)
			static_cast<DspCalc*>(tasks[i])->finish();
		Cosmos::CpuTickTime allDone;

		double taskAvg(allDone.time(startit)/tasks.size());
		double runMin(taskAvg);
		double runMax(0);
		for(int i(0); i < tasks.size(); ++i) {
			double rtime(static_cast<DspCalc*>(tasks[i])->runTime());
			if (runMin > rtime) runMin = rtime;
			if (runMax < rtime) runMax = rtime;
		}

		ostr<<" ThreadTest-"<<(mode==Direct_Run?"LocalMode":
                               mode==SingleTrig?"SinglTrig":"TableTrig")
            <<" numTasks="<<tasks.size()
            <<" lpCount="<<lpCnt
            <<" time="<<Cosmos::SecondsValue(allDone.time(startit))
            <<" taskAvg="<<Cosmos::SecondsValue(taskAvg)
            <<" runMin="<<Cosmos::SecondsValue(runMin)
            <<" runMax="<<Cosmos::SecondsValue(runMax)
            <<std::endl;
		for(int i(0); i < tasks.size(); ++i) 
			static_cast<DspCalc*>(tasks[i])->displayInfo(i, ostr);
		ostr<<std::endl;
	}
}

void ThreadTest::testFuturePool(std::ostream &ostr)
{
	runTest(ostr, Direct_Run,  4, 1000);
	runTest(ostr, SingleTrig,  4, 1000);
	runTest(ostr, SingleTrig, 20, 1000);
	runTest(ostr, TableTrig,   4, 1000);
	runTest(ostr, TableTrig,  20, 1000);

	Cosmos::FutureData::ThreadPool::Reference().displayInfo(ostr, true);
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
void ThreadTest::Run()
{
    std::ostream &ostr(Cosmos::ThreadedCOut::get());
	testThreadExceptions(ostr);
	ostr<<std::endl;
	testThreadAbort(ostr);
	ostr<<std::endl;
	testDelayAbort(ostr);
	ostr<<std::endl;
	testAsyncAbort(ostr);
	ostr<<std::endl;
	testFuturePool(ostr);
	ostr<<std::endl;
	//speedCheckFuturePool(ostr);
	//ostr<<std::endl;
	UT_CONFIRM(Cosmos::BaseAbort::GetLostEventCount() == 0);
	UT_CONFIRM(Cosmos::BasicThread::GetForcedTerminateCount() == 0);
}

//----------------------------------------------------------------------------------
int main(int argc, char *argv[])
{
	std::cout<<"TestThreads::"<<std::endl;

	ThreadTest test(argc, argv);
	test.DoRun();

	Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
		<<1<<" ThreadTest: end of test"<<std::endl;
	std::cout<<" EndOf TestThreads::"<<std::endl;
}

//----------------------------------------------------------------------------------
