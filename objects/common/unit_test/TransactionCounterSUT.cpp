#include <TransactionCounter.h>
#include <unit_test/LtxSutMacros.h>

using namespace LTXC;
TEST(TransactionCountShm)
{
    TransactionCounterPtr myCounter1Shm = new(BASE_SHARED_SHMINFO) TransactionCounterShm;

    TransactionCounterPtr myCounter2Shm = new(BASE_SHARED_SHMINFO) TransactionCounterShm;
    TransactionCounterShm *myCounter1 = myCounter1Shm.dref(), *myCounter2 = myCounter2Shm.dref();
    TransactionTrackerPtr myTracker1Shm = new(BASE_SHARED_SHMINFO) TransactionTrackerShm(myCounter1);    
    TransactionTrackerShm* myTracker1 = myTracker1Shm.dref();
    CHECK_EQUAL (false, myTracker1->IsCurrent());   // tracker starts out dirty
    CHECK_EQUAL (true, myTracker1->MakeCurrent()); // update it
    CHECK_EQUAL (false, myTracker1->MakeCurrent()); // update it (wasn't dirty this time)
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // no longer dirty
    (*myCounter1)++;                                  // now bump the counter
    CHECK_EQUAL (false, myTracker1->IsCurrent());   // and it's dirty again
    CHECK_EQUAL (true, myTracker1->MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // and its clean

    myTracker1->AddTransactionCounter(myCounter2);          // add a dependant
    CHECK_EQUAL (false, myTracker1->IsCurrent());   // it's dirty because the depenant is dirty
    CHECK_EQUAL (true, myTracker1->MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // and its clean
    (*myCounter2)++;                                  // bump the dependant
    CHECK_EQUAL (false, myTracker1->IsCurrent());   // it's dirty because the depenant is dirty
    CHECK_EQUAL (true, myTracker1->MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // and its clean

    myTracker1->RemoveTransactionCounter(myCounter2);         // remove the dependant
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // should still be clean
    (*myCounter2)++;                                  // bump the dependant
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // should still be clean

    myTracker1->FlagDirty();                        // flag dirty
    CHECK_EQUAL (false, myTracker1->IsCurrent());   // tracker is dirty
    CHECK_EQUAL (true, myTracker1->MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1->IsCurrent());    // no longer dirty
    delete myTracker1;
    delete myCounter1;
    delete myCounter2;
}

TEST(TransactionCountVM)
{
    TransactionCounterPtr myCounter1Shm = new(BASE_SHARED_SHMINFO) TransactionCounterShm;
    TransactionCounter myCounter1VM, myCounter2VM;
    TransactionTracker myTracker1(&myCounter1VM);

    CHECK_EQUAL (false, myTracker1.IsCurrent());   // tracker starts out dirty
    CHECK_EQUAL (true, myTracker1.MakeCurrent()); // update it
    CHECK_EQUAL (false, myTracker1.MakeCurrent()); // update it (wasn't dirty this time)
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // no longer dirty
    myCounter1VM++;                                  // now bump the counter
    CHECK_EQUAL (false, myTracker1.IsCurrent());   // and it's dirty again
    CHECK_EQUAL (true, myTracker1.MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // and its clean

    myTracker1.AddTransactionCounter(&myCounter2VM);          // add a VM dependant
    CHECK_EQUAL (false, myTracker1.IsCurrent());   // it's dirty because the depenant is dirty
    CHECK_EQUAL (true, myTracker1.MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // and its clean
    myCounter2VM++;                                  // bump the dependant
    CHECK_EQUAL (false, myTracker1.IsCurrent());   // it's dirty because the depenant is dirty
    CHECK_EQUAL (true, myTracker1.MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // and its clean

    myTracker1.RemoveTransactionCounter(&myCounter2VM);         // remove the dependant
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // should still be clean
    myCounter2VM++;                                  // bump the dependant
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // should still be clean

    myTracker1.FlagDirty();                        // flag dirty
    CHECK_EQUAL (false, myTracker1.IsCurrent());   // tracker is dirty
    CHECK_EQUAL (true, myTracker1.MakeCurrent()); // update it
    CHECK_EQUAL (true, myTracker1.IsCurrent());    // no longer dirty

    // now try adding a shared memory dependant
    myTracker1.AddTransactionCounter(myCounter1Shm.dref());  // add a Shm dependant
    CHECK_EQUAL (false, myTracker1.IsCurrent());      // it's dirty because the depenant is dirty
    CHECK_EQUAL (true, myTracker1.MakeCurrent());     // update it
    CHECK_EQUAL (true, myTracker1.IsCurrent());       // and its clean
    (*myCounter1Shm.dref())++;                        // bump the dependant
    CHECK_EQUAL (false, myTracker1.IsCurrent());    // it's dirty because the depenant is dirty
    CHECK_EQUAL (true, myTracker1.MakeCurrent());   // update it
    CHECK_EQUAL (true, myTracker1.IsCurrent());     // and its clean

    myTracker1.RemoveTransactionCounter(myCounter1Shm.dref());// remove the dependant
    CHECK_EQUAL (true, myTracker1.IsCurrent());     // should still be clean
    (*myCounter1Shm.dref())++;                                    // bump the dependant
    CHECK_EQUAL (true, myTracker1.IsCurrent());     // should still be clean

    delete myCounter1Shm.dref();
}


SIMPLE_RUN_ALL()
