//****************************************************************************
//
//   Revision Information:
//
//   $Revision: $
//   $Date:    $
//   $Author:  $
//
//****************************************************************************
//
//   $Workfile: tracer_qual.cpp $ 
//
//=============================================================================
//
//   Copyright(c) Credence Systems Inc., 2004
//
//   Version:        1.0
//
//   Date:           01/15/2004
//
//   Author:         S. Whalen
//
//   Description:    Design Qualification for CSCTracer class
//
//
//=============================================================================
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//
//
//=============================================================================

//
// include 
//
#include <iostream>
#include <iomanip>
#include <string>
#include "CSCTracer.h"
#include <time.h>
//#include "test.h"
#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif  //defined(_MSC_VER) && defined(_WIN32)


//const, typedefs, macros, etc. 
//
#if !defined(uint64_t)
#if defined(_MSC_VER)
   typedef unsigned __int64 uint64_t;
#elif defined(__GNUC__)
#include <stdint.h>  //contains declaration for uint64_t
#else
   typedef unsigned long long uint64_t;
#endif
   #define uint64_t uint64_t
#endif //!defined(uint64_t)

#if defined(_MSC_VER)
#define USLEEP Sleep
#elif defined(__GNUC__)
#define USLEEP usleep
#endif

//name space usage
using namespace std;
   
//
const string myNamedTimer= "t0"; //default named timer
//const char * szMsg1= "tmr[t0]"; //named timer msg
//const char * szMsg2= "Otmr[0]"; //ordinal timer msg
const char * szMsg1= NULL; //named timer msg
const char * szMsg2= NULL; //ordinal timer msg
const unsigned long K_SLEEP = 1;
const unsigned long K_WAIT = 1 * CLOCKS_PER_SEC;
const unsigned long K_CPU_CALC = 30 * CLOCKS_PER_SEC;
const unsigned long K_STEP[] = {10, 100, 1000, 10000, 0}; //null terminated
const unsigned int K_STEP_SIZE= sizeof(K_STEP)/sizeof(unsigned long);

// timer variables-n-stuff
#if defined(__GNUC__)
#define ON (1)
#define TIMER_ARRAY (100)
#include "timer.h"  //from Kaz's .\dmd\distribution\apps\TestJobs\_shared
struct  timeval tp;
struct  timezone tz;
long    start_func_time_sec [TIMER_ARRAY];
long    start_func_time_usec [TIMER_ARRAY];
long    stop_func_time_sec;
long    stop_func_time_usec;
long    elapsed_func_time_minutes;
long    elapsed_func_time_sec;
long    elapsed_func_time_usec;
int     TimerMode = ON;
#endif


int
main( int argc, char *argv[])
{
	//local declarations
	unsigned int	i, j, k, nCount;
	uint64_t nCpuSpeed = 0; 	//
   double dblCpuRate= 0;
   unsigned int K     = 1000; //default number of iterations per qual test.
	unsigned int nTimerArraySize = 100; //
   struct timeb TbStart= {0};
   struct timeb TbFinish= {0};
	uint64_t nTscStart = 0; 	//for TSC Rate Calc
	uint64_t nTscFinish = 0; 	//for TSC Rate Calc
	uint64_t nTscDiff = 0; 	//for TSC Rate Calc
	char temp[ 100 ]= {0}; //for messages

   CSCTracer myTracer("myTracer");

	CSCTracer::teClkSel tClkSel= myTracer.GetClockSel();

   //** setup **
   //------------------------------
   //Calc CPU Rate
   ftime(&TbStart);
#if defined(_WIN32)
   QueryPerformanceCounter ( reinterpret_cast<LARGE_INTEGER*>(&nTscStart));
#else
   CSC_GET_CPUCNT( nTscStart );
#endif //defined(_WIN32)
	USLEEP(K_CPU_CALC); //
   ftime(&TbFinish);
#if defined(_WIN32)
   QueryPerformanceCounter ( reinterpret_cast<LARGE_INTEGER*>(&nTscFinish));
#else
   CSC_GET_CPUCNT( nTscFinish );
#endif //defined(_WIN32)
   TbFinish.time -= TbStart.time; //TB must be greater than Start
   if( TbFinish.millitm < TbStart.millitm ){
      TbFinish.time--; //dec seconds
      TbFinish.millitm += 1000; //add carry
   }//endif
   TbFinish.millitm -= TbStart.millitm;
   dblCpuRate = ( double )TbFinish.time + (( double )TbFinish.millitm )/1000;
   nTscDiff= nTscFinish - nTscStart;

   cout << "Calc CPU rate loop time= " << dblCpuRate << endl;
   cout << "TscFinish= " << nTscFinish 
      << "\tTscStart= "  << nTscStart
      << "\tdiff= " << nTscDiff << endl;

   dblCpuRate= nTscDiff/dblCpuRate;
   cout << "Calc TSC rate= " << dblCpuRate << endl;

   ios::fmtflags iosFlags = cout.flags();
	cout.flags( ios::internal|ios::dec|ios::showbase );
	char cFill = cout.fill( '0' );

   //** Empty Function Loop test **
   //------------------------------
   cout << "\nempty loop test, raw offset" << endl;
#if !defined(_WIN32)
   cout << "GetTimeOfDay" << endl;
#else 
   cout << "ftime" << endl;
#endif

   
   USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ )
	{
#if !defined(_WIN32)
      START_FUNC_TIMER( 1 );
	   STOP_FUNC_TIMER( "gettimeofday()", 1 );
#else
   ftime(&TbStart);
   ftime(&TbFinish);
   TbFinish.time -= TbStart.time; //TB must be greater than Start
   if( TbFinish.millitm < TbStart.millitm ){
      TbFinish.time--; //dec seconds
      TbFinish.millitm += 1000; //add carry
   }//endif
   TbFinish.millitm -= TbStart.millitm;
   cout <<  (long)TbFinish.time << "." << setw(3) << TbFinish.millitm << endl;
#endif

	}

	cout << "\n\nTracer Named Timer using TSC" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice

	for( i=0 ; i < K ; i++ ){
		CSCTRACER_TMRSTART( myNamedTimer )
		CSCTRACER_TMREND( myNamedTimer, szMsg1 )
	}

	cout << "\n\nTracer Ordinal Timer using TSC" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ ){
		CSCTRACER_TMRSTARTORD( 0 )
		CSCTRACER_TMRENDORD( 0, szMsg2 )
	}

	cout << "\n\nTracer Ordinal Timer using RTC" << endl;
	myTracer.SetClockSel(CSCTracer::keClkSel_RTC);
	USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ ){
		CSCTRACER_TMRSTARTORD( 0 )
		CSCTRACER_TMRENDORD( 0, szMsg2 )
	}

	//restore tracer to TSC
	myTracer.SetClockSel(CSCTracer::keClkSel_TSC);


   //** Measure 1 Sec Loop test **
   //------------------------------
   cout << "\nMeasure 1 Sec Loop test" << endl;

   cout << "Set TSC Clock Rate= " << dblCpuRate << endl;
//   myTracer.TscClkRate(dblCpuRate*1.0e-6);//set CPU rate in MHz
   CSCTracer::TscClkRate(dblCpuRate*1.0e-6);//set CPU rate in MHz

#if !defined(_WIN32)
   cout << "GetTimeOfDay" << endl;
#else 
   cout << "ftime" << endl;
#endif
   
   USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ )
	{
#if !defined(_WIN32)
      START_FUNC_TIMER( 1 );
      USLEEP(K_WAIT); //
	   STOP_FUNC_TIMER( "gettimeofday()", 1 );
#else
   ftime(&TbStart);
   USLEEP(K_WAIT); //
   ftime(&TbFinish);
   TbFinish.time -= TbStart.time; //TB must be greater than Start
   if( TbFinish.millitm < TbStart.millitm ){
      TbFinish.time--; //dec seconds
      TbFinish.millitm += 1000; //add carry
   }//endif
   TbFinish.millitm -= TbStart.millitm;
   cout <<  (long)TbFinish.time << "." << setw(3) << TbFinish.millitm << endl;
#endif

	}

	cout << "\n\nTracer Named Timer using TSC" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ ){
		CSCTRACER_TMRSTART( myNamedTimer )
      USLEEP(K_WAIT); //
		CSCTRACER_TMREND( myNamedTimer, szMsg1 )
	}

	cout << "\n\nTracer Ordinal Timer using TSC" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ ){
		CSCTRACER_TMRSTARTORD( 0 )
      USLEEP(K_WAIT); //
		CSCTRACER_TMRENDORD( 0, szMsg2 )
	}

	cout << "\n\nTracer Ordinal Timer using RTC" << endl;
	myTracer.SetClockSel(CSCTracer::keClkSel_RTC);
	USLEEP(K_SLEEP); //start on fresh context slice
	for( i=0 ; i < K ; i++ ){
		CSCTRACER_TMRSTARTORD( 0 )
      USLEEP(K_WAIT); //
		CSCTRACER_TMRENDORD( 0, szMsg2 )
	}

	//restore tracer to TSC
	myTracer.SetClockSel(CSCTracer::keClkSel_TSC);


#if 0  //leave multiple timers for later
	//** Empty Function Loop test for multiple timers **
	cout << "\nempty loop test, raw offset, multiple timers" << endl;
	//create 100 named timers to match config for gettimeofday macros and interval timer
	string myNamedTimers[nTimerArraySize]; //array of strings
	
	for( i=0 ; i < nTimerArraySize ; i++ )
	{
		//sprintf( temp, "t%i", i );
		myNamedTimers[ i ] = "t" + i;
		CSC_BENCHMARK_START( myTracer, myNamedTimers[i], NULL );
	}//end loop
	
	
	cout << "GetTimeOfDay" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice
	for(j=0; j < nTimerArraySize; j+=10){
    	sprintf( temp, "gettimeofday[%j]", j );
		for( i=0 ; i < 100 ; i++ )
		{
		    START_FUNC_TIMER( j );
		    STOP_FUNC_TIMER( temp, j );
		}//end loop
	}//end loop

	cout << "\n\nTracer Named Timer using TSC" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice

	for(j=0; j < nTimerArraySize; j+=10){
    	sprintf( temp, "tmr[%j]", j );
		for( i=0 ; i < 100 ; i++ )
		{
			CSC_BENCHMARK_START( myTracer, myNamedTimers[j], temp );
			CSC_BENCHMARK_END( myTracer, myNamedTimers[j], temp, false );
		}//end loop
	}//end loop

	cout << "\n\nTracer Ordinal Timer using TSC" << endl;
	USLEEP(K_SLEEP); //start on fresh context slice
	for(j=0; j < nTimerArraySize; j+=10){
		for( i=0 ; i < 100 ; i++ )
		{
			CSC_BENCHMARK_START_ORD( myTracer, j );
			CSC_BENCHMARK_END_ORD( myTracer, j, true );
		}//end loop
	}//end loop

	cout << "\n\nTracer Ordinal Timer using RTC" << endl;
	myTracer.SetClockSel(CSCTracer::keClkSel_RTC);
	USLEEP(K_SLEEP); //start on fresh context slice
	for(j=0; j < nTimerArraySize; j+=10){
		for( i=0 ; i < 100 ; i++ )
		{
			CSC_BENCHMARK_START_ORD( myTracer, j );
			CSC_BENCHMARK_END_ORD( myTracer, j, true );
		}//end loop
	}//end loop

	//restore tracer to TSC
	myTracer.SetClockSel(CSCTracer::keClkSel_TSC);
#endif  //leave multiple timers for later



   //** Step Function loop test **
   //------------------------------
	cout << "\nStep Function loop test" << endl;;
   cout << "Set TSC Clock Rate= " << dblCpuRate << endl;
   myTracer.TscClkRate(dblCpuRate*1.0e-6);//set CPU rate in MHz


   for (k = 0; k < 4; k++){
#if !defined(_WIN32)
      cout << "GetTimeOfDay" << endl;;
#else
      cout << "ftime" << endl;;
#endif

      for(j=0; j < K; j++){
		   nCount= j * K_STEP[k];
    	   sprintf( temp, "count= %i", nCount );
		   USLEEP(K_SLEEP); //start on fresh context slice
#if !defined(_WIN32)
         START_FUNC_TIMER( 1 );
#else
      ftime(&TbStart);
#endif
         for( i=0 ; i < nCount ; i++ );
#if !defined(_WIN32)
   	   STOP_FUNC_TIMER( temp, 1 );
#else
         ftime(&TbFinish);
         TbFinish.time -= TbStart.time; //TB must be greater than Start
         if( TbFinish.millitm < TbStart.millitm ){
            TbFinish.time--; //dec seconds
            TbFinish.millitm += 1000; //add carry
      }//endif
      TbFinish.millitm -= TbStart.millitm;
      cout <<  temp << "\t" << (long)TbFinish.time << "." << setw(3) << TbFinish.millitm << endl;
#endif
	   }//end loop

	   cout << "\n\nTracer Named Timer using TSC" << endl;

	   for(j=0; j < K; j++){
		   nCount= j * K_STEP[k];
		   USLEEP(K_SLEEP); //start on fresh context slice
		   CSCTRACER_TMRSTART( myNamedTimer )
		   for( i=0 ; i < nCount ; i++ );
		   CSCTRACER_TMREND( myNamedTimer, szMsg1 )
	   }//end loop


	   cout << "\n\nTracer Ordinal Timer using TSC" << endl;

	   for(j=0; j < K; j++){
		   nCount= j * K_STEP[k];
		   USLEEP(K_SLEEP); //start on fresh context slice
		   CSCTRACER_TMRSTARTORD( 0 )
		   for( i=0 ; i < nCount ; i++ );
		   CSCTRACER_TMRENDORD( 0, szMsg2 )
	   }//end loop


	   cout << "\n\nTracer Ordinal Timer using RTC" << endl;
	   myTracer.SetClockSel(CSCTracer::keClkSel_RTC);

	   for(j=0; j < K; j++){
		   nCount= j * K_STEP[k];
		   USLEEP(K_SLEEP); //start on fresh context slice
		   CSCTRACER_TMRSTARTORD( 0 )
		   for( i=0 ; i < nCount ; i++ );
		   CSCTRACER_TMRENDORD( 0, szMsg2 )
	   }//end loop

      //restore tracer to TSC
   	myTracer.SetClockSel(CSCTracer::keClkSel_TSC);

   }//end loop


	return( 0 );
}
