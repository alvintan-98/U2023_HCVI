//--------------------
// UTLWaitTimeCollector.h
//--------------------
// 
#ifndef UTL_WAIT_TIME_COLLECTOR_H
#define UTL_WAIT_TIME_COLLECTOR_H

//-----------------------------------------------------------------------------
// Created for Concurrent Test. It is used to measure the execution time of an API
// that waits for an event to happen or waits for a task to complete
//-----------------------------------------------------------------------------

class UTL_WaitTimeCollector
{
 public:
    // start wait time collection
    UTL_WaitTimeCollector();  
    // save wait time
    ~UTL_WaitTimeCollector();

 private:
    bool _measureWaitTime;
    double _startTime;
};

// This macro trick allows concatination of a predefined macro and something else:
#define __UTL_WAIT_TIME_CONCAT(X,Y) X##Y
#define UTL_WAIT_TIME_CONCAT(X,Y) __UTL_WAIT_TIME_CONCAT(X,Y)

// Create an object name of the form __WAIT_TIME_OBJ_# where # is the current line number
#define UTL_WAIT_TIME_OBJ_NAME() UTL_WAIT_TIME_CONCAT(__WAIT_TIME_OBJ_,__LINE__)

// UTL_MEASURE_WAIT_TIME() creates an UTL_WaitTimeCollector that measures wait time
#define UTL_MEASURE_WAIT_TIME() UTL_WaitTimeCollector UTL_WAIT_TIME_OBJ_NAME()
#endif

