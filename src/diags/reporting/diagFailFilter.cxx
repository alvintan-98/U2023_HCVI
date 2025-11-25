// DiagFailFilter

#include "diagFailFilter.hxx"
#include "DcvDlogControl.h"

using namespace DCV;

// constructor

DiagFailFilter::DiagFailFilter()
{
}


// outputLineOk()

bool DiagFailFilter::outputLineOk()
{
	DCV::DlogLevel on_off_failsOnly = DcvDlogControl::GetDlogLevel();
	switch (on_off_failsOnly) {
		case DCV::DLOG_ON      : break;
		case DCV::DLOG_ON_FAIL : break;
		case DCV::DLOG_OFF     : break; // Ignore OFF setting
	//	case DCV::DLOG_OFF     : return false;
	}
	if (DiagMaxFailFilter::outputLineOk()) {
		return true;
	}
	if (DiagMaxLineFilter::outputLineOk()) {
		return true;
	}
	return false;
}

// static bool inc()

