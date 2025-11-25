////////////////////////////////////////////////////////////////////////////////
//  File:        DcvApiGenericDlog.cpp
//
//  Contains implementation for a 3rd party wrapper interface
//  internal DCV::GenericDlog class (see /vobs/diags/include/genericDlog.h)
//  The wrapper API is implemented in LTXC::DCVAPI::DLOG namespace
// 
////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvApiGenericDlog.h"
#include <stdarg.h>
#include "dev/UnisonErrors.h"
#include "genericDlog.h"

#include <sstream>

#include <cstring>


namespace LTXC
{

namespace DCVAPI
{

namespace DLOG
{

	// Mapping for enumeration values from /vobs/diags/include/genericDlog.h

	DCV::DLOG_SCALE_ENUM  mapDLOG_SCALE_ENUM[] =
	{
		DCV::DLOG_SCALE_MILLI,
		DCV::DLOG_SCALE_MICRO,
		DCV::DLOG_SCALE_NANO,
		DCV::DLOG_SCALE_PICO,
		DCV::DLOG_SCALE_KILO,
		DCV::DLOG_SCALE_MEGA,
		DCV::DLOG_SCALE_GIGA,
		DCV::DLOG_SCALE_NONE,
		DCV::DLOG_SCALE_AUTO
	};


	DCV::DLOG_UNIT_ENUM   mapDLOG_UNIT_ENUM[] =  
	{
		DCV::DLOG_UNIT_NONE,
		DCV::DLOG_UNIT_AMP,
		DCV::DLOG_UNIT_VOLT,
		DCV::DLOG_UNIT_WATT,
		DCV::DLOG_UNIT_SEC,
		DCV::DLOG_UNIT_SIEMENS,
		DCV::DLOG_UNIT_HZ,
		DCV::DLOG_UNIT_DBM,
		DCV::DLOG_UNIT_DB,
		DCV::DLOG_UNIT_DBC,
		DCV::DLOG_UNIT_DBV,
		DCV::DLOG_UNIT_OHM,
		DCV::DLOG_UNIT_FARAD,
		DCV::DLOG_UNIT_HENRY,
		DCV::DLOG_UNIT_DEGREE,
		DCV::DLOG_UNIT_RPM,
		DCV::DLOG_UNIT_PPM,
		DCV::DLOG_UNIT_PERCENT,
		DCV::DLOG_UNIT_HEX16,
		DCV::DLOG_UNIT_HEX32,
		DCV::DLOG_UNIT_INT,
		DCV::DLOG_UNIT_BOOL
	};

	DCV::STDF_RATIO_ENUM mapSTDF_RATIO_ENUM[] = 
	{
		DCV::STDF_RATIO_LINEAR,
		DCV::STDF_RATIO_20LOG,
		DCV::STDF_RATIO_10LOG
	};



// Wrapper for GenericDlog::DLog(...)
bool DLog	(
			int                   testINumber,
			int                   slot,
			int                   channel,
			double                value,
			double                expected,
			double                loLimit,
			double                hiLimit,
			DLOG_SCALE_ENUM       displayScaling,
			DLOG_UNIT_ENUM        baseUnit,
			const char*           comment,
			int                   numDigits,
			STDF_RATIO_ENUM       stdfRatio
			)
{
	// check enumertion values for possible illegal values
	// forcefully casted to enimeration types in calling API (like (DLOG_SCALE_ITEM)(-1) ).
	// I.e. check displayScaling, baseUnit and stdfRatio be in valid range.
	const char* szBarParamName = NULL;
	const char* szBadEnumType = NULL;
	int         badParamVal = 0;

	if((unsigned int)displayScaling > DLOG_SCALE_AUTO)
	{
		szBarParamName = "displayScaling";
		szBadEnumType  = "DLOG_SCALE_ENUM";
		badParamVal    = displayScaling;
	}
	else if((unsigned int)baseUnit > DLOG_UNIT_BOOL)
	{
		szBarParamName = "baseUnit";
		szBadEnumType  = "DLOG_UNIT_ENUM";
		badParamVal    = baseUnit;
	}
	else if((unsigned int)stdfRatio > STDF_RATIO_10LOG)
	{
		szBarParamName = "stdfRatio";
		szBadEnumType  = "STDF_RATIO_ENUM";
		badParamVal    = stdfRatio;
	}

	if(szBarParamName)
	{
		std::stringstream errMsg;
		errMsg << __FILE__ << ": " << __LINE__ << ": Error: LTXC::DCVAPI::Dlog(): Received value for "
			   << szBarParamName << " (" << badParamVal << ") is not of type " << szBadEnumType << std::endl;
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.str().c_str());
	}

	// Question: What to do in case of illegal values? Whall we report error to stderr or omething like that?

	return DCV::GenericDlog::DLog(testINumber, slot, channel, value, expected, loLimit, hiLimit, 
								  mapDLOG_SCALE_ENUM[displayScaling], mapDLOG_UNIT_ENUM[baseUnit], 
								  comment, 
								  numDigits,
								  mapSTDF_RATIO_ENUM[stdfRatio]);
}



// Wrapper for GenericDlog::DLogTestTitle(...)
// This version creates temporary local DiagRegistry based on testIdBase and testIdEnd
// which is set out before DLogTestTitle returns
void DLogTestTitle(const char* title, unsigned int testIdBase, unsigned int testIdEnd)
{
	static DiagRegistry onetimeRegistry[2] = { {"", 0, 0}, {"", 0, 0} };

	if(title  &&  *title)
	{
		// setup onetimeRegistry[0] with data received
		onetimeRegistry->startTestID = testIdBase;
		onetimeRegistry->endTestID   = testIdEnd;
		strncpy(onetimeRegistry->testName, title, maxTestName);

		DCV::GenericDlog::useRegistry(onetimeRegistry);
		DCV::GenericDlog::DLogTestTitle(title);
		DCV::GenericDlog::useRegistry(NULL);
	}
	else
	{
		DCV::GenericDlog::DLogTestTitle(title);
	}
}



// Wrapper for GenericDlog::DLogTestMessage(...)
void DLogTestMessage(const int verbose, const char* fmt, ... )
{
	va_list params;
	va_start(params, fmt);

	DCV::GenericDlog::DLogTestMessage(verbose, fmt, params);

	va_end(params);
}



// Wrapper for GenericDlog::DLogFailMessage(...)
bool DLogFailMessage(int slot, int channel, int testId, const char *msg1, const char *msg2)
{
	return DCV::GenericDlog::DLogFailMessage(slot, channel, testId, msg1, msg2);
}


// Wrapper for GenericDlog::GenericDlog(...)
bool DLogPassMessage(int slot, int channel, int testId, const char *msg1, const char *msg2)
{
	return DCV::GenericDlog::DLogPassMessage(slot, channel, testId, msg1, msg2);
}



} // end of namespace DLOG2

} // end of namespace DCVAPI

} // end of namespace LTXC

