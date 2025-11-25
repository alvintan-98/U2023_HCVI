// DiagPassFilter

#include "diagPassFilter.hxx"
#include "DcvDlogControl.h"

using namespace DCV;

// constructor

DiagPassFilter::DiagPassFilter()
{
}
// outputLineOk()

bool DiagPassFilter::outputLineOk()
{
	DCV::DlogLevel on_off_failsOnly = DcvDlogControl::GetDlogLevel();
	// SPR133134: removing override
	// BUG: DcvDlogControl::GetDlogLevel() does not work yet; override it
	// on_off_failsOnly = DCV::DLOG_ON;
	switch (on_off_failsOnly) {
		case DCV::DLOG_ON      : break;
		case DCV::DLOG_ON_FAIL : return false;
		case DCV::DLOG_OFF     : return false;
	}
	if (DiagMaxLineFilter::outputLineOk()) {
		return true;
	}
	return false;
}

