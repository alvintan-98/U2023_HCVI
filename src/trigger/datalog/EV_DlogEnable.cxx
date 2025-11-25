//////////////////////////////////////////////////////////////////////
//             Copyright 2008, LTX Corporation, Milpitas, CA
//
// Author: Mark Deome
// EV_DlogEnable.cxx  --

#include <dlog/EV_DlogEnable.hxx>
#include <thread_index.hxx>
#include <mutex>

EV_FILTER_TYPE EV_DlogEnable::EventEnable[EV_MAX_DLOG_FUNC]  = 
    { EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, 
      EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF };
EV_FILTER_TYPE EV_DlogEnable::FormatEnable[EV_MAX_DLOG_FUNC] = 
    { EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, 
      EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF, EV_FILTER_OFF };
int EV_DlogEnable::NumEventEnables = 0;
int EV_DlogEnable::NumFormatEnables = 0;

static std::mutex Key1, Key2;

EV_DlogEnable::
EV_DlogEnable(EV_FILTER_TYPE filter)
  : EV_DlogBase(EV_DLNoType),
    DlogNum(-1),
    Filter(filter)
{
    std::unique_lock<std::mutex> lock(Key1);
    for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++)
	EventEnable[ii] = Filter;
    NumEventEnables = (filter == EV_FILTER_OFF) ? 0 : EV_MAX_DLOG_FUNC;
    if (filter != EV_FILTER_OFF)
	SetDlogSamplingFlag(FALSE);
}

EV_DlogEnable::
EV_DlogEnable(int dlog, EV_FILTER_TYPE filter)
  : EV_DlogBase(EV_DLNoType),
    DlogNum(dlog),
    Filter(filter)
{
    std::unique_lock<std::mutex> lock(Key1);
    if ((DlogNum >= 0) && (DlogNum < EV_MAX_DLOG_FUNC)) {
	if ((filter != EV_FILTER_OFF) && (EventEnable[DlogNum] == EV_FILTER_OFF))
	    NumEventEnables++;
	else if ((filter == EV_FILTER_OFF) && (EventEnable[DlogNum] != EV_FILTER_OFF) && (NumEventEnables > 0))
	    NumEventEnables--;
	EventEnable[DlogNum] = filter;
    	if (filter != EV_FILTER_OFF)
	    SetDlogSamplingFlag(FALSE, dlog);
    }
    else if (DlogNum == -1) {
	for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++)
	    EventEnable[ii] = filter;
    	NumEventEnables = (filter == EV_FILTER_OFF) ? 0 : EV_MAX_DLOG_FUNC;
    	if (filter != EV_FILTER_OFF)
	    SetDlogSamplingFlag(FALSE);
    }
}

EV_DlogEnable::
~EV_DlogEnable()
{
}

boolean EV_DlogEnable::
ForceUserDlog(unsigned32, boolean)
{
    return TRUE;
}

boolean EV_DlogEnable::
Enabled()
{
    if (evGetThreadIndex() == EXEC_TINDEX)
    	return (NumEventEnables > 0) ? TRUE : FALSE;
    return (NumFormatEnables > 0) ? TRUE : FALSE;
}


void EV_DlogEnable::
Execute()
{
    std::unique_lock<std::mutex> lock(Key2);
    if ((DlogNum >= 0) && (DlogNum < EV_MAX_DLOG_FUNC)) {
	if ((Filter != EV_FILTER_OFF) && (FormatEnable[DlogNum] == EV_FILTER_OFF))
	    NumFormatEnables++;
	else if ((Filter == EV_FILTER_OFF) && (FormatEnable[DlogNum] != EV_FILTER_OFF) && (NumFormatEnables > 0))
	    NumFormatEnables--;
	FormatEnable[DlogNum] = Filter;
    }
    else if (DlogNum == -1) {
	for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++)
	    FormatEnable[ii] = Filter;
    	NumFormatEnables = (Filter == EV_FILTER_OFF) ? 0 : EV_MAX_DLOG_FUNC;
    }
}


// Deal with various ways to format the data
void EV_DlogEnable::
Format(evm_BaseDlogMethod*, FILE*, boolean)
{
    Execute();
}

void EV_DlogEnable::
DebugDump()
{
}

