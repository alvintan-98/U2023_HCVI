#include <unistd.h>
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/unit_test/UnitTest.h"


using namespace std;
using namespace LTXC;


const int Loops = getenv("PRE_UT") ? 10 : 1000000;

static Cosmos::Mutex plainMutex;
static Cosmos::Mutex recursiveMutex(true);
static int counter = 0;
static int tryLockSuccessCounter = 0;
static int tryLockFailCounter    = 0;


class CounterThread : public Cosmos::BasicThread
{
public:
	CounterThread();

	virtual void Exec();
};


CounterThread::CounterThread() : Cosmos::BasicThread("child")
{
	startup();
}


void CounterThread::Exec()
{
	for (int i = 0; i < Loops; ++i)
	{
		{
			Cosmos::Mutex::Lock lock(plainMutex);
			++counter;
		}

		yield();
	}
}


class TryLockThread : public Cosmos::BasicThread
{
public:
	TryLockThread();

	virtual void Exec();
};


TryLockThread::TryLockThread() : Cosmos::BasicThread("child")
{
	startup();
}


void TryLockThread::Exec()
{
	Cosmos::Mutex::Lock lock(plainMutex, false);

	if (lock.tryLock())
		++tryLockSuccessCounter;
	else
		++tryLockFailCounter;
}


class MutexTest : public Cosmos::UnitTest
{
public:
	void Run();

private:
	void testLockUnlock();
	void testRecursiveLock();
	void testLockedAccess();
	void testTryLock();
};


void MutexTest::testLockUnlock()
{
	Cosmos::Mutex::Lock lock(plainMutex, false);

	lock.lock();
	lock.lock();	// Should be ignored.
	lock.lock();	// Should be ignored.
	lock.unlock();
	lock.unlock();	// Should be ignored.
}


void MutexTest::testRecursiveLock()
{
	Cosmos::Mutex::Lock lock1(recursiveMutex);
	Cosmos::Mutex::Lock lock2(recursiveMutex);
}


void MutexTest::testLockedAccess()
{
	CounterThread t1;
	CounterThread t2;

	while (!t1.isDone() || !t2.isDone())
		sleep(0);

	UT_CONFIRM(counter == 2*Loops);
}


void MutexTest::testTryLock()
{
	TryLockThread t1;

	while (!t1.isDone())
		sleep(0);

	UT_CONFIRM(tryLockSuccessCounter == 1);
	UT_CONFIRM(tryLockFailCounter    == 0);

	// Grab the lock so the try lock in the child will fail.

	Cosmos::Mutex::Lock lock(plainMutex);

	TryLockThread t2;
	while (!t2.isDone())
		sleep(0);

	UT_CONFIRM(tryLockSuccessCounter == 1);
	UT_CONFIRM(tryLockFailCounter    == 1);
}


void MutexTest::Run()
{
cout << "Enter Run()" << endl;

	testLockUnlock();
	testRecursiveLock();
	testLockedAccess();
	testTryLock();
}


int main(int argc, const char *argv[])
{
	MutexTest test;
	test.Run();
}

