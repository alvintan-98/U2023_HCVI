
#include "TimerP.h"

//#include <stdlib.h>
#include <iostream>
#include <iomanip>
//#include <string>


using namespace std;



/////////////////////////////////////////////////////////////////////
// globals


UTL_TIME    Timer::test_time;

//FloatS      Timer::last_tt;        // = 0;
//FloatS      Timer::elapsed_time;   // = 0;
//int         Timer::fw;
FloatS      Timer::execTimeLast; 

const 	int    TMAX_ROW_SUM        = 2000;   // maximum number of Println_exec_time rows
const 	int    TMAX_COL_SUM        = 100;   // maximum number of Print_exec_time   columns

///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
Timer::Timer(){
/*
    startCount.tv_sec = startCount.tv_usec 	= 0;
    endCount.tv_sec   = endCount.tv_usec 	= 0;

    stopped 			= 0;
    startTimeInMicroSec = 0;
    endTimeInMicroSec 	= 0;
    execTimeLast		= 0;
*/
    cout.precision(3);   
    cout<<" never runs?"<<endl;  //QWHY

}



Timer::~Timer(){
}





// prints execution time since last printExecTime orprintlnExecTime
///////////////////////////////////////////////////////////////////////////////
void Timer::printExecTime(){

        FloatS      elapsedTime; 
//	double			elapsedTime;

	elapsedTime 	= test_time.GetTimer() - execTimeLast;

    cout << setw(10) << elapsedTime*1000.;
	//printf("%10.3f", elapsedTime *1000.);

	execTimeLast 	= test_time.GetTimer();;
}

///////////////////////////////////////////////////////////////////////////////
// prints execution time since last printExecTime orprintlnExecTime
///////////////////////////////////////////////////////////////////////////////
void Timer::printlnExecTime(){

    FloatS      elapsedTime;
    elapsedTime 	= test_time.GetTimer() - execTimeLast;

//	cout << setw(10) << elapsedTime << endl;  //???????????????
    cout << setw(10) << elapsedTime*1000.;
//	printf("%10.3f\n", elapsedTime);

	execTimeLast 	= test_time.GetTimer();
}


