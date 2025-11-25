//
// Copyright (c) 2010 Ltx-Credence
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Provides the wrapper class to keep the limited connection to Diamond 
// software.
//
// History:
//
//---------------------------------------------------------------------------
#ifndef DMDTesterApi_H
#define DMDTesterApi_H

#include <stdarg.h>

class StiDeviceTestObject;
class StiSba;
class MultiSite;
class DMDTesterApi
{
    public:

	// DLog(10 parameters) as Double, with limits, slot, channel, using char *
	// This overload is necessary for tests which pass NULL in the testName or
	// comment field.
	static bool DLog (int testINumber, const char * testName, double value, 
					double minVal, double maxVal, STI_UNITS units,
					const char * comment, int slot, int pin);

	// DLog(10 parameters) as Double, with limits, slot, channel, using std::string
	static bool DLog (int testINumber, std::string testName, double value, 
					double minVal, double maxVal, STI_UNITS units,
					std::string comment, int slot, int pin);

	// DLog(10 parameters) as Int, with limits, slot, channel, using char *
	// This overload is necessary for tests which pass NULL in the testName or
	// comment field.
	static bool DLog (int testINumber, const char * testName, int value, 
					int minVal, int maxVal, STI_UNITS units, const char * comment,
					int slot, int pin);

	// DLog(10 parameters) as Int, with limits, slot, channel, using std::string
	static bool DLog (int testINumber, std::string testName, int value, 
					int minVal, int maxVal, STI_UNITS units, std::string comment,
					int slot, int pin);

	static void DLogTestTitle (const char * testTitle);
	static void DLogTestTitle (std::string testTitle);
	static void DLogTestSubtitle (const char * testSubtitle);
	// For DLogTestMessage(),
	// verbose:0 means "The DList setting controls whether to print this"
	// verbose:1 means "override the DList setting: always print this message"
	// static void DLogTestMessage (int verbose, const char* fmt, ...);
	static void DLogTestMessage (int verbose, std::string msg);
	static void DLogInfo (const char* info);

	static void DLogFailMessage (int slot, int channel, int testid,
					const char* name, const char* message);
	static void DLogSetChansPerSlot (const int channels);

    static void DLogFlush (void);

    static void Wait (double seconds);

	static void WaitmSec (unsigned int mSeconds);

	static void WaituSec (unsigned int uSeconds);

};

#endif /* DMDTesterApi_H */
