// ****************************** Unison ***************************************
// TestWaitTime.cpp
// Unit test code for measuring the execution time of a function
// ****************************** Unison ***************************************

#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelSupport.h>
#include <UTLWaitTimeCollector.h>

void simple_wait_func(unsigned int time)
{
    UTL_MEASURE_WAIT_TIME();
    LTXC::Cosmos::MicroSecDelay::wait(time);
}

void nested_wait_func(unsigned int time)
{
    UTL_MEASURE_WAIT_TIME();
    LTXC::Cosmos::MicroSecDelay::wait(time);
    simple_wait_func(time);
}

TEST(MEASURE_WAIT_TIME_TEST)
{
    UTLRuntimeSupport::EnableMeasureWaitTime(true);
    UTLRuntimeSupport::ResetWaitTime();
    CHECK(UTLRuntimeSupport::GetWaitTime() == 0);

    // get the reference time for 8msec
    simple_wait_func(8000);
    double ref_8msec = UTLRuntimeSupport::GetWaitTime();
    UTLRuntimeSupport::ResetWaitTime();
    std::cout << "reference time 8msec = " << ref_8msec << std::endl;

    // testing nested wait time, expect 8msec
    nested_wait_func(4000); 
    double test_8msec = UTLRuntimeSupport::GetWaitTime();
    UTLRuntimeSupport::ResetWaitTime();
    std::cout << "testing wait time 8msec = " << test_8msec << std::endl;

     // get the reference time for 12msec
    simple_wait_func(12000);
    double ref_12msec = UTLRuntimeSupport::GetWaitTime();
    std::cout << "reference time 12 msec = " << ref_12msec << std::endl;

	// The Cosmos::MicroSecDelay isn't very accurate. Sometimes it can
	// run too fast. Therefore allow a couple of percent error.

    CHECK(test_8msec > 0.008 * 0.98);

    // add 1msec on top of 12msec
    simple_wait_func(1000); // wait 1msec

	// The Cosmos::MicroSecDelay isn't very accurate. Sometimes it can
	// run too fast. Therefore allow a couple of percent error.

    CHECK(UTLRuntimeSupport::GetWaitTime() > 0.013 * 0.98);

    UTLRuntimeSupport::EnableMeasureWaitTime(false);

    nested_wait_func(30);
    CHECK(UTLRuntimeSupport::GetWaitTime() == 0);

    simple_wait_func(40);
    CHECK(UTLRuntimeSupport::GetWaitTime() == 0);
}

SIMPLE_RUN_ALL();
