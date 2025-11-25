#include <UTL_ModelSupport.h>
#include <ev_GetTime.hxx>
#include <UTLWaitTimeCollector.h>

//----------------------------------------
// Methods for class UTL_WaitTimeCollector
//----------------------------------------

UTL_WaitTimeCollector::UTL_WaitTimeCollector()  
{ 
    _measureWaitTime = UTLRuntimeSupport::IsMeasureWaitTimeEnabled();

    if( _measureWaitTime) 
    {
	// make sure that we only counted nested wait time once
	UTLRuntimeSupport::EnableMeasureWaitTime(false);
	_startTime = ev_GetTime(); 
    }
}

//----------------------------------------
UTL_WaitTimeCollector::~UTL_WaitTimeCollector() 
{ 
    if( _measureWaitTime)
    {
	UTLRuntimeSupport::EnableMeasureWaitTime(true);
	UTLRuntimeSupport::AddWaitTime(ev_GetTime()-_startTime);
    }
}

//=============================================================================
