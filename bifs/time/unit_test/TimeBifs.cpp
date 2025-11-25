// ****************************** Unison ***************************************
// TimeBifs.cpp
// Unit test code for time bifs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/MicroSecDelay.h"
#include <unit_test/LtxSutMacros.h>
#include "dev/UTLDelayManager.h"
#include <thread>
#include <Profiler/ProfilerTimer.hxx>
#include <Profiler/ProfilerControl.hxx>
#include <sstream>

using namespace LTXC;
using namespace std;

// The CputTickTime class is fast but not accurate.
// Assume it's within 10% of real time.

#define ERROR_LIMIT 0.90


// *****************************************************************************

TEST(QueueDelay_by_Name)
    {
    double measuredDelay;
    StringS Name1 = "Name1";
    StringS Name2 = "Name2";
    StringS Name3 = "Name3";
    FloatS Delay1 = 0.5;
    FloatS Delay2 = 0.7;
    FloatS Delay3 = 1.0;

    // Test Delay by Name
	Cosmos::CpuTickTime startTime;
    TIME.QueueDelay(Name1, Delay1);
    TIME.Wait(Name1);
    measuredDelay = Cosmos::CpuTickTime().time(startTime);
    CHECK(measuredDelay >= Delay1*ERROR_LIMIT);

    // Test Wait For All Delays
    startTime.tag();
    TIME.QueueDelay(Name1, Delay1);
    TIME.QueueDelay(Name2, Delay2);
    TIME.QueueDelay(Name3, Delay3);
    TIME.WaitForAllDelays();
    measuredDelay = Cosmos::CpuTickTime().time(startTime);
    CHECK(measuredDelay >= Delay3*ERROR_LIMIT);

    // Checking value out of range
    TIME.QueueDelay(Name1, -0.3);
    TIME.Wait(Name1);
    }


TEST(Delay_by_time)
    {
    double measuredDelay;
    FloatS Delay = 0.7;

    // Test Delay
	Cosmos::CpuTickTime startTime;
    TIME.Wait(Delay);
    measuredDelay = Cosmos::CpuTickTime().time(startTime);
    CHECK(measuredDelay >= Delay*ERROR_LIMIT);

    // Checking value out of range
    TIME.Wait(-0.5);
    }


TEST(GetDate)
    {
    UnsignedS Month, Day, Year;
    int month, day, year;
	time_t cur_time;
	struct tm *cur_time_st;

	time(&cur_time);
	cur_time_st = localtime(&cur_time);
	day = cur_time_st->tm_mday;
    TIME.GetDate(Month, Day, Year);
	time(&cur_time);
	cur_time_st = localtime(&cur_time);
    if (cur_time_st->tm_mday != day)
        TIME.GetDate(Month, Day, Year);
    month = Month;
    day = Day;
    year = Year;
    CHECK_EQUAL(cur_time_st->tm_year + 1900, year);
    CHECK_EQUAL(cur_time_st->tm_mon + 1, month);
    CHECK_EQUAL(cur_time_st->tm_mday, day);
    fprintf(stdout, "Current date: %02d/%02d/%04d\n", month, day, year);
    }


TEST(GetTime)
    {
    UnsignedS Hour, Minute, Second;
    int hour, minute, second;
	time_t cur_time;
	struct tm *cur_time_st;
    
	time(&cur_time);
	cur_time_st = localtime(&cur_time);
    second = cur_time_st->tm_sec;
    TIME.GetTime(Hour, Minute, Second);
	time(&cur_time);
	cur_time_st = localtime(&cur_time);
    if (cur_time_st->tm_sec != second)
        TIME.GetTime(Hour, Minute, Second);
    hour = Hour;
    minute = Minute;
    second = Second;
    CHECK_EQUAL(cur_time_st->tm_hour, hour);
    CHECK_EQUAL(cur_time_st->tm_min, minute);
    CHECK_EQUAL(cur_time_st->tm_sec, second);
    
    fprintf(stdout, "Current time: %02d:%02d:%02d\n", hour, minute, second);
    }


TEST(Test_Timer)
    {
    double timer_val;
    FloatS time (0.0), delay(0.0);

    TIME.StartTimer();
    delay = TIME.GetTimer();  // see what the base time is
    timer_val = delay;
    fprintf(stdout, "Timer minimal time: %.6g sec\n", timer_val);

	// The MicroSecDelay runs at a slightly different speed than real-time.
	// The difference can be approximately 0.3%. So the tests below use a
	// 0.99 fudge factor just in case the MicroSecDelay is running too fast.

    TIME.StartTimer();
	Cosmos::MicroSecDelay::wait(700000);
    delay = TIME.GetTimer();
    CHECK(delay >= 0.7*0.99);

	Cosmos::MicroSecDelay::wait(500000);
    delay = TIME.StopTimer();
    CHECK(delay >= 1.2*0.99);
    }


TEST(Disable_Enable_Delay_Timer)
    {
	UTL_DELAY_MANAGER& myDM = *UTL_DELAY_MANAGER::GetDelayManager();
    double measuredDelay;
    const StringS Name = "MyName";
    FloatS Delay = 0.7;

    //Disable system delays
    TIME.DisableSystemDelays();
    myDM.QueueSystemDelay (Delay);
    Cosmos::CpuTickTime startTime;
    myDM.WaitForSystem (); //waits for all delays
    measuredDelay = Cosmos::CpuTickTime().time(startTime);

    fprintf(stdout, "Delay time 0.7 sec when system delays disabled: %.6g sec\n", measuredDelay);

    // Check system delays enable state
    CHECK(!TIME.GetSystemDelaysState());

    //Enable system delays
    TIME.EnableSystemDelays();

    startTime.tag();
    myDM.QueueSystemDelay (Delay);
    myDM.WaitForSystem ();               //waits for all delays
    measuredDelay = Cosmos::CpuTickTime().time(startTime);

    CHECK(measuredDelay >= Delay*ERROR_LIMIT);
    fprintf(stdout, "Delay time 0.7 sec when system delays enabled: %.6g sec\n", measuredDelay);

    // Check system delays enable state
    CHECK(TIME.GetSystemDelaysState());
    }


TEST(ProfilerMarker)
    {
    StringS Comment = "Test Profiler Marker";
    TIME.ProfilerMarker(Comment);
    std::cout << "-----------------------------------------------------------\n";
    }


namespace
{
    void Worker()
    {
        // this ProfilerTimer should not get run since it's not in the main thread
        ProfilerTimer rt("{anonymous}::Worker", __FILE__, __LINE__, 0);
        FloatS1D f1(22);
        FloatS2D f2(10, 10);
        for (int i = 0; i < 1000; ++i)
        {
            UTL_MATH::ATan2(UTL_MATH::Deg(f1), UTL_MATH::ATan(f1));
            UTL_MATH::ATan2(UTL_MATH::Deg(f2), UTL_MATH::ATan(f2));
        }
    }
}

// Intended to verify the safety of running the MATH bifs against TIME.Wait from multiple threads.
// This is also checking the safetly of running ProfilerTimer in different threads, as it's not supposed
// to do anything unless it's run from the main thread.
TEST(MultiThread)
{
    ProfilerControl::toEnable();
    ProfilerTimer::enable();
    ProfilerTimer rt("TEST(MultiThread)", __FILE__, __LINE__, 0);
    vector<thread> threads;
    for (int i = 0; i < 4; ++i)
        threads.emplace_back(Worker);

    TIME.Wait(5.0);

    for (auto it = threads.begin(); it != threads.end(); ++it)
        it->join();
    stringstream ss;
    ProfilerControl::getLevelsInfo(ss);
    string str = ss.str();
    CHECK(str.find("TEST(MultiThread)") != string::npos);
    CHECK_EQUAL(str.find("{anonymous}::Worker"), string::npos);
}

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
    }


SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
