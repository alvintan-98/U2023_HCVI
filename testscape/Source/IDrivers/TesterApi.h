//
// Copyright (c) 2009 Ltx-Credence
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Provides convenient API layer for TestExec and Sba stuff.
//
// StiTesterApi class wraps all the non instrument driver functions that a test
// program can use.  Initializes testexec and sba pointers on construction.
//
// Also provided is a set of straight function calls.  These do not require a ->.
//
// History:
// 20090210 - Code for all StiTesterApi::methods moved to TesterApi.cpp
//            to allow the debugger to Step into them.
// 20070205: Fix warnings in Solaris which are errors in Linux
//---------------------------------------------------------------------------
#ifndef TesterApi_H
#define TesterApi_H

#ifdef WIN32
#define vsnprintf _vsnprintf
#endif /* WIN32 */

#include <stdarg.h>
#include "DeviceTestObject.h"
#include "Sba/Sba.h"

class StiDeviceTestObject;
class StiSba;
class MultiSite;
class IDRIVERS_API StiTesterApi
{
    public:

	// Test Applications API DLog

#if 0 /* obsolete */
// DLog(6 parameters) no value, no limits, (replaced by DLogTestMessage)
	static BOOL DLog (int testINumber, const char * testName, const char * comment, int slot, int pin, SITES site = SITE1 );
#endif /* obsolete */

#if 0 /* obsolete */
	// DLog(8 parameters) a double, with no limits.
	// Replaced by 10-parameter version (below) with both limits = TR_NO_FLOAT.
	static BOOL DLog (int testINumber, const char * testName, double value, STI_UNITS units, const char * comment, int slot, int pin, SITES site = SITE1);
#endif /* obsolete */

	// DLog(10 parameters) as Double, with limits, slot, channel, using char *
	// This overload is necessary for tests which pass NULL in the testName or comment field.
	static BOOL DLog (int testINumber, const char * testName,
        double value, double minVal, double maxVal,
        STI_UNITS units, const char * comment, int slot, int pin, SITES site = SITE1);

	// DLog(10 parameters) as Double, with limits, slot, channel, using std::string
	static BOOL DLog (int testINumber, std::string testName, double value, 
			             double minVal, double maxVal, STI_UNITS units, std::string comment, int slot, int pin, SITES site = SITE1);

	// DLog(10 parameters) as Int, with limits, slot, channel, using char *
	// This overload is necessary for tests which pass NULL in the testName or comment field.
	static BOOL DLog (int testINumber, const char * testName, int value, 
			             int minVal, int maxVal, STI_UNITS units, const char * comment, int slot, int pin, SITES site = SITE1);

	// DLog(10 parameters) as Int, with limits, slot, channel, using std::string
	static BOOL DLog (int testINumber, std::string testName, int value, 
			             int minVal, int maxVal, STI_UNITS units, std::string comment, int slot, int pin, SITES site = SITE1);

	static void DLogTestTitle (const char * testTitle);
	static void DLogTestTitle (std::string testTitle);
	static void DLogTestSubtitle (const char * testSubtitle);
	// For DLogTestMessage(),
	// verbose:0 means "The DList setting controls whether to print this"
	// verbose:1 means "override the DList setting: always print this message"
	static void DLogTestMessage (int verbose, const char* fmt, ...);
	static void DLogTestMessage (int verbose, std::string msg);
	static void DLogInfo (const char* info);

	static void DLogFailMessage (int slot, int channel, int testid, const char* name, const char* message);
	static void DLogPassMessage (int slot, int channel, int testid, const char* name, const char* message);	// SPR_164040
	static void DLogSetChansPerSlot (const int channels);

#if 0  /* obsolete */
    static void         SetFailed (SITES site = SITE1);
#endif /* obsolete */
    static void         DLogFlush (void);
	static void         DLogMode (DLOG_MODE mode, UINT filter = 0xFFFFFFFF);
#if 0  /* obsolete */
    static void         MultiSiteFunction (MULTI_SERIAL_FUNCTION function, const char* pinMap);
#endif /* obsolete */
    // Test Applications API Diagnostic
    static double       GetXTime    (UINT timer = 0);

    static int          PromptBox     (const char* message, UINT style = PB_YESNO);
	static const char * QuestionBox     (const char * message);

    static void         EnableTestPrompts (BOOL in);
    static void         EnableFailsOnlyDlog (BOOL in);
    static BOOL         IsEmulating   (void);
    static BOOL         IsHandlerRunning (void);
    // Test Applications API Mode Variables
    static BOOL         ModeVarExists   (const char* name);
    static BOOL         GetModeVarBool  (const char* name);
    static int          GetModeVarInt   (const char* name);
    static double       GetModeVarFloat (const char* name);
    static const char*  GetModeVarString(const char* name);

    // Test Applications API Binning
    static void         SetBin        (int in, SITES site = ALL_SITES);
    static void         DisqualifyBin (int in);

    // Test Applications API Test Sequence
    static BOOL         IsTestFunctionEnabled(const char* name);
    static BOOL         IsSequenceEnabled    (const char* name);

    // Test Applications API Parameters
    static BOOL         GParmExists   (const char* name);
    static BOOL         GetGParmBool  (const char* name);
    static int          GetGParmInt   (const char* name);
    static double       GetGParmFloat (const char* name);
    static const char*  GetGParmString(const char* name);
    static BOOL         ParmExists    (const char* name);
    static int          GetParmInt    (const char* name);
    static const char*  GetParmString (const char* name);
    static BOOL         UserParmExists    (const char* name);
    static BOOL         GetUserParmBool   (const char* name);
    static int          GetUserParmInt    (const char* name);
    static double       GetUserParmFloat  (const char* name);
    static const char*  GetUserParmString (const char* name);
    static void         SetUserParm     (const char* name, int value);
    static void         SetUserParm     (const char* name, double value);
    static void         SetUserParm     (const char* name, const char* value);

    static BOOL         SysVarExists    (const char* name);
    static const char*  GetSysVarString (const char* name);
  
    // Sequencer functions
    static void         StartSequenceRecording (const char* sequence);
    static UINT         EndSequenceRecording  (void);
    static void         ClearSequencer        (void);
    static void         SequenceWait          (double time);
    static BOOL         StartSequence         (const char* sequence);
    static UINT         WaitForSequencer      (double timeout = 10.0);
    static BOOL         AbortSequence         (void);

    // Test Applications API Data Access
	// GetFilePath() builds the full pathname for DCV Pattern files.
    static char*        GetSysPath   (const char* fileName, char* buffer);
    static const char*  GetCondition (void);
    // Calibration support.
    static void         UpdateCalibration (UINT slot=1);
    // End API

    // Generic StiIDriver stuff
    static void         Wait   (double seconds);
    static void         WaitmSec(UINT mSeconds);
    static STISTATUS    TriggerSyncBus      (UINT slot, SYNCBUS_LINE line);
    static BOOL         IsDutSiteOff (void);

	static SYS_TYPE	          GetSysType   (void);
    static TESTHEAD_SLOT_TYPE GetBoardType (UINT slot);
     
    StiTesterApi (StiDeviceTestObject& testExec, StiSba& sba);
	StiTesterApi ();

	// Unix stuff
	static void SetFile         (FILE * file=NULL);
	static void SetTestExec     (StiDeviceTestObject* pTestExec);

    private:
    static StiDeviceTestObject*    p_testExec;
};

//---------------------------------------------------------------------------
// Straight function calls, which do not require a ->.
// You lose the prompting supplied by the editor.
//---------------------------------------------------------------------------

// Test Applications API Diagnostic
inline double       GetXTime            (UINT timer = 0) {return StiTesterApi::GetXTime(timer);}

// Generic IDriver stuff
inline void         WaitmSec            (UINT mSeconds) {StiIDriver::WaitmSec(mSeconds);}

inline SYS_TYPE	          GetSysType    (void)       {return StiIDriver::GetSysType();}
IDRIVERS_API DRIVER_API TESTHEAD_SLOT_TYPE GetBoardType (UINT slot);
IDRIVERS_API DRIVER_API BOX_TYPE           GetBoxType   (UINT box);
#endif /* TesterApi_H */
