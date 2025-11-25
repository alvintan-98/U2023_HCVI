/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: evResource.cxx

	Created: Mei-Mei Su

	Purpose: isolate the metrics routines in this one file.

 ***************************************************************************/



#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <TestProg.hxx>
#include <unistd.h>


/***************** Metrics routines ***************************/


#include <sys/types.h>
 
static int
get_maxrss()
{
  int           fd_handle = 0;
  char          file_name[100] = "";
  int           maxrss = -1;

  char filename[100];
  int vsize = -1;
  int rv = 0;
  FILE *fp;

  sprintf( filename, "/proc/%u/stat", getpid() );

  fp = fopen( filename, "r" );
  if( fp ) {
      fscanf( fp, "%*d %*s %*c %*d %*d %*d %*d %*d %*u %*u %*u %*u "
	      "%*u %*u %*u %*d %*d %*d %*d %*d %*d %*u %d", &vsize);
      fclose( fp );
  } 

  return vsize / getpagesize();
}

inline static int
get_page_size() {
    return getpagesize();
}


unsigned32 EV_TestProg::
VirtualMemoryUsage () const
{
	TR_DEBUG0(METRIC_STUFF, BIT_0, 0, "Enter VirtualMemoryUsage() ");
	struct rusage usage = { { 0, 0 },    // struct timeval
                                { 0, 0 },    // struct timeval
                                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        
	// NOTE: There's a lot going on here that we don't need.  If this
	//       ever gets called much we should get it all out.  The getrusage()
	//       calls are no longer used except via debug bits.
	unsigned32 Memory = 0;
	if (getrusage(RUSAGE_SELF, &usage) != -1) {
		Memory = get_maxrss() * get_page_size();

		TR_DEBUG0(METRIC_STUFF, BIT_1, 0, "Usage by Operator Tool: ");
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  User time used = %d seconds %d microseconds", 
						usage.ru_utime.tv_sec, usage.ru_utime.tv_usec);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Sytem time used = %d seconds %d microseconds", 
						usage.ru_stime.tv_sec, usage.ru_stime.tv_usec);
		TR_DEBUG4(METRIC_STUFF, BIT_1, 0, "  Maximum resident set size = %d pages %d bytes %d Kbytes (page = %d)",
						get_maxrss(), get_maxrss() * get_page_size(),  
						get_maxrss() * get_page_size() / 1024, 
						get_page_size() );
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Integral resident set size = %d bytes or %d Kbytes",
						usage.ru_idrss, 
						usage.ru_idrss / 1000);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Page faults: no physical I/O = %d with physical I/O = %d",
						usage.ru_minflt, usage.ru_majflt);
		TR_DEBUG1(METRIC_STUFF, BIT_1, 0, "  Number of times this process is swapped out of main memory = %d",
						usage.ru_nswap);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Number of file system read() = %d write() = %d",
						usage.ru_inblock, usage.ru_oublock);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Number of socket messages send = %d received = %d",
						usage.ru_msgsnd, usage.ru_msgrcv);
		TR_DEBUG1(METRIC_STUFF, BIT_1, 0, "  Number of signals delivered = %d",
						usage.ru_nsignals);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Number of context switches: voluntarily = %d forced = %d",
						usage.ru_nvcsw, usage.ru_nivcsw);
	}
	if (getrusage(RUSAGE_CHILDREN, &usage) != -1) {
		TR_DEBUG0(METRIC_STUFF, BIT_1, 0, "Usage by Operator Tool's Childern: ");
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  User time used = %d seconds %d microseconds", 
						usage.ru_utime.tv_sec, usage.ru_utime.tv_usec);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Sytem time used = %d seconds %d microseconds", 
						usage.ru_stime.tv_sec, usage.ru_stime.tv_usec);
		TR_DEBUG4(METRIC_STUFF, BIT_1, 0, "  Maximum resident set size = %d pages %d bytes %d Kbytes (page = %d)",
						get_maxrss(), get_maxrss() * get_page_size(),  
						get_maxrss() * get_page_size() / 1024, 
						sysconf(_SC_PAGESIZE));
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Integral resident set size = %d bytes or %d Kbytes",
						usage.ru_idrss, 
						usage.ru_idrss / 1000);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Page faults: no physical I/O = %d with physical I/O = %d",
						usage.ru_minflt, usage.ru_majflt);
		TR_DEBUG1(METRIC_STUFF, BIT_1, 0, "  Number of times this process is swapped out of main memory = %d",
						usage.ru_nswap);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Number of file system read() = %d write() = %d",
						usage.ru_inblock, usage.ru_oublock);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Number of socket messages send = %d received = %d",
						usage.ru_msgsnd, usage.ru_msgrcv);
		TR_DEBUG1(METRIC_STUFF, BIT_1, 0, "  Number of signals delivered = %d",
						usage.ru_nsignals);
		TR_DEBUG2(METRIC_STUFF, BIT_1, 0, "  Number of context switches: voluntarily = %d forced = %d",
						usage.ru_nvcsw, usage.ru_nivcsw);
	}
	TR_DEBUG0(METRIC_STUFF, BIT_0, 0, "Exit VirtualMemoryUsage() ");
	return(Memory);
}

void EV_TestProg::
InitExecuteTime()
{
        EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

	double current = ev_GetTime();
	TR_DEBUG2(METRIC_STUFF, BIT_0, 0, "Enter InitExecuteTime() current = %s evInitTime = %s", 
		feng(current,0), feng(testProgData->GetevInitTime(),0));
	testProgData->SetevInitTime(current);    
	CalculateIndexTime();
	TR_DEBUG0(METRIC_STUFF, BIT_0, 0, "Exit InitExecuteTime()");
}


void EV_TestProg::
CalculateExecuteTime()
{
        EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

	double current = ev_GetTime();
	TR_DEBUG3(METRIC_STUFF, BIT_0, 0, "Enter CalculateExecuteTime() current = %s evInitTime = %s First = %s", 
		feng(current,0), feng(testProgData->GetevInitTime(),0),
		feng(testProgData->GetevFirstExecTime(),0));

    testProgData->SetevExecTime(current - testProgData->GetevInitTime());	/* record execution time */

    if (testProgData->GetevFirstExecTime() != (double) 0.0) { /* if the first execute is already recorded, */
		if (testProgData->GetevExecTime() < testProgData->GetevMinExecTime()) {
			testProgData->SetevMinExecTime(testProgData->GetevExecTime());
		}
	} else { /* otherwise record this at the first execution time */
		testProgData->SetevFirstExecTime(current - testProgData->GetevInitTime());	/* then recored n'th execution time */
		testProgData->SetevMinExecTime(testProgData->GetevFirstExecTime());
	}
	TR_DEBUG2(METRIC_STUFF, BIT_0, 0, "Exit CalculateExecuteTime() evFirstExecTime = %s evExecTime = %s", 
		feng(testProgData->GetevFirstExecTime(),0), feng(testProgData->GetevExecTime(),0));
}


void EV_TestProg::
CalculateIndexTime()
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    TR_DEBUG2(METRIC_STUFF, BIT_0, 0, "Enter CalculateIndexTime() evEndExecTime = %s evInitTime = %s", 
	      feng(testProgData->GetevEndExecTime(),0),
	      feng(testProgData->GetevInitTime(),0));

    if (testProgData->GetevEndExecTime() != (double) 0.0) { /* if the first execute then no end time yey, */
	testProgData->SetevIndexTime(testProgData->GetevInitTime() - testProgData->GetevEndExecTime()); 	
    }

    TR_DEBUG1(METRIC_STUFF, BIT_0, 0, "Exit CalculateIndexTime() evIndexTime = %s", 
	      feng(testProgData->GetevIndexTime(),0));
}


void EV_TestProg::
InitTestProgLoadTime()
{
        EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

	double current = ev_GetTime();
	TR_DEBUG2(METRIC_STUFF, BIT_0, 0, "Enter InitTestProgLoadTime() current = %s evInitTime = %s", 
		feng(current,0), feng(testProgData->GetevInitTime(),0));
	testProgData->SetevInitTime(current);
	TR_DEBUG0(METRIC_STUFF, BIT_0, 0, "Exit InitTestProgLoadTime()");
}

void EV_TestProg::
CalculateTestProgLoadTime()
{
        EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

	double current = ev_GetTime();
	TR_DEBUG2(METRIC_STUFF, BIT_0, 0, "Enter CalculateTestProgLoadTime() current = %s evInitTime = %s", 
		feng(current,0), feng(testProgData->GetevInitTime(),0));
	testProgData->SetevTPLoadTime(current - testProgData->GetevInitTime());
	TR_DEBUG1(METRIC_STUFF, BIT_0, 0, "Exit CalculateTestProgLoadTime() evTPLoadTime = %s ", 
		feng(testProgData->GetevTPLoadTime(),0));
}

double EV_TestProg::
GetTPCacheLoadTime()
{
	TR_DEBUG0(TESTPROG_CACHE, BIT_0, 0, "Enter GetTPCacheLoadTime()");
	return(ev_GetTime());
	// TR_DEBUG0(TESTPROG_CACHE, BIT_0, 0, "Exit GetTPCacheLoadTime()");   //this statment is unreachable
}

void EV_TestProg::
SetTPCacheLoadTime(double initload_time)
{
        EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

	TR_DEBUG1(TESTPROG_CACHE, BIT_0, 0, "Enter SetTPCacheLoadTime() initload_time = %s", feng(initload_time,0)); 
	testProgData->SetevInitTime(initload_time); 
        testProgData->SetevFirstExecTime(0.0);
        testProgData->SetevExecTime(0.0);
	testProgData->SetevPatLoadTime(0.0);
	testProgData->SetevResolveTime(0.0);
        testProgData->SetevCalibrationTime(0.0);
	testProgData->SetevTPLoadTime(0.0);
	TR_DEBUG1(TESTPROG_CACHE, BIT_0, 0, "Exit SetTPCacheLoadTime() evInitTime = %s ", feng(testProgData->GetevInitTime(),0)); 
}

double EV_TestProg::
evExecuteTime(boolean flag) const
{
        EVO_TestProgData *testProgData = NULL;
	EV_TestProg *non_const_this = (EV_TestProg *)this;

	non_const_this->assertTestProgData(testProgData);

	if (flag) { /* return N'th execution time */
		return testProgData->GetevExecTime();
	} else { /* return first execution time */
		return testProgData->GetevFirstExecTime();
	}
}

double EV_TestProg::
evIndexTime() const
{
        EVO_TestProgData *testProgData = NULL;
	EV_TestProg *non_const_this = (EV_TestProg *)this;

	non_const_this->assertTestProgData(testProgData);

	return testProgData->GetevIndexTime();
}

double EV_TestProg::
evTestProgLoadTime() const
{
        EVO_TestProgData *testProgData = NULL;
	EV_TestProg *non_const_this = (EV_TestProg *)this;

	non_const_this->assertTestProgData(testProgData);

	return(testProgData->GetevTPLoadTime());
}

unsigned32 EV_TestProg::
SharedMemoryUsage() const
{
	return (EV_SharedMemory::AllocatedMemorySize());
}

double EV_TestProg::
evPatternLoadTime() const
{
        EVO_TestProgData *testProgData = NULL;
	EV_TestProg *non_const_this = (EV_TestProg *)this;

	non_const_this->assertTestProgData(testProgData);

	return testProgData->GetevPatLoadTime();
}

void EV_TestProg::
CalcPatternLoadTime (double ref_time)
{
        EVO_TestProgData *testProgData = NULL;

        assertTestProgData(testProgData);

	double current = ev_GetTime ();
	double dif_time = current - ref_time;
	TR_DEBUG4 (METRIC_STUFF, BIT_1, 0,
		"Enter CalcPatternLoadTime (%sS) current time = %sS  (delta = %sS) - evPatLoadTime was %sS",
		feng (ref_time, 8), feng (current, 8), feng(dif_time, 8),
		feng (testProgData->GetevPatLoadTime(), 8));
	testProgData->SetevPatLoadTime(testProgData->GetevPatLoadTime() + dif_time);
}

double EV_TestProg::
evTimingResolveTime() const
{
        EVO_TestProgData *testProgData = NULL;
	EV_TestProg *non_const_this = (EV_TestProg *)this;

	non_const_this->assertTestProgData(testProgData);

	return testProgData->GetevResolveTime();
}


double EV_TestProg::
evTimingCalibration() const
{
        EVO_TestProgData *testProgData = NULL;
	EV_TestProg *non_const_this = (EV_TestProg *)this;

	non_const_this->assertTestProgData(testProgData);

	return testProgData->GetevCalibrationTime();
}

void EV_TestProg::
CalcTimingCalibration (double ref_time)
{
        EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

	double current = ev_GetTime ();
	double dif_time = current - ref_time;
	TR_DEBUG4 (METRIC_STUFF, BIT_1, 0,
		"Enter CalcTimingCalibrationTime (%sS) current time = %sS  (delta = %sS) - evCalibrationTime was %sS",
		feng (ref_time, 8), feng (current, 8), feng(dif_time, 8), feng (testProgData->GetevCalibrationTime(), 8));
	testProgData->SetevCalibrationTime(testProgData->GetevCalibrationTime() + dif_time);
}
