#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// DcvDlogControl class controls up to 4 outputs
//   Immediate (Dataviewer or stdout)
//   DcvAscii
//   DcvSTDF
//   DcvCSV

#include <string>
#include "DcvTypedefs.h"            // for DCV:: namespace

#ifndef WIN32
#define DCV_DATALOG_CLASS	/*nothing in Linux*/
#else
#ifdef  DCV_DATALOG_DLL_EXPORTS
#define DCV_DATALOG_CLASS	__declspec(dllexport)
#else
#define DCV_DATALOG_CLASS	__declspec(dllimport)
#endif
#endif

struct evR_DiagLoopDef;

namespace DCV {

class DcvSTDF;

class DCV_DATALOG_CLASS DcvDlogControl {
private:
	static std::string m_output_directory;      // Directory only, with trailing slash /
	static std::string m_stdfName;              // Filename only, no .std
	static std::string m_progName;              // qtmu_ck
	static std::string m_taskName;              // QTMU_MeasureVoltage
    static int m_taskCalInterval;               // 
	static std::string m_software_version;      // R15.4.0
	static std::string m_asciiTimestampFormat;  // Timestamps use strftime format
	static std::string m_csvTimestampFormat;
	static std::string m_stdfTimestampFormat;
	static std::string m_tester_type;           // DX, ASLX, etc.
	static std::string m_testerName;            // fx-alpha1
	static std::string m_targetName;            // ? what is this ?
	static std::string m_hostName;              // coreduo2

	// Breakpoint controls:
	static bool          bp_temporary_Disable;       // Overrides optool or SMC+ setting
	static std::string   bp_testId;                  // Overrides optool or SMC+ setting
	static double        bp_percent;
	static bool          bp_OnThisTask;

	static bool     m_TimestampEnable;
	static bool     m_asciiEnable;
	static bool     m_csvEnable;
	static bool     m_stdfEnable;
	static FILE    *m_activeAscii;
	static FILE    *m_activeCSV;
	static DcvSTDF *m_activeSTDF;          // The current STDF output, if any

	static bool     m_enableDeferredSubtitles;

	static int      m_MaxFailsPerTitle;
	static int      m_MaxLinesPerTitle;

	////////////////////////////////////////////////////////////
	// Pointers to callback methods, to access OS-specific controls,
	// which are Unison-specific, Envision-specific, or VisualATE-specific.

	static bool           (*m_GetResetPushed)();     // Has Reset been pushed?
	static DCV::DlogLevel (*m_GetDlogLevel)();       // Datalog collection
	static bool           (*m_GetBinaryDlog)();      // Dlog to STDF
	static int            (*m_GetMaxFailsPerTitle)(); // max fails to display per task
	static int            (*m_GetMaxLinesPerTitle)(); // max lines to display per task
	static bool           (*m_GetHaltOnFail)();      // halt execution on fail

	static bool           (*m_GetBreakEnable)();     // Global Breakpoint enable
	static bool           (*m_GetBreakOnFail)();     // break on fail enable
	static double         (*m_GetBreakOnPercent)();  // Multiplier for spec limits
	static std::string    (*m_GetBreakOnTestID)();   // break on TestID number
	static bool           (*m_GetBreakOnTask)();     // Break on this Task

	static void           (*m_BreakpointLaunchBreakTool)(const char *bpText, const evR_DiagLoopDef *loopDefs, const int& loopSize);
	static const std::string &  (*m_GetDiagName)();        // Gets top-level task group name
	static const std::string    (*m_GetTaskName)();        // Gets task name
	static const std::string &  (*m_GetStdfName)();        // Gets STDF name

public:

	////////////////////////////////////////////////////////////
	// Methods to register the OS-specific callback methods.

	static void SetCallback_GetResetPushed     (bool           (*ptr_GetResetPushed)()     ); // Reset?
	static void SetCallback_GetDlogLevel       (DCV::DlogLevel (*ptr_GetDlogLevel)()       ); // Datalog collection
	static void SetCallback_GetBinaryDlog      (bool           (*ptr_GetBinaryDlog)()      ); // Dlog to STDF

	static void SetCallback_GetBreakEnable     (bool                (*ptr_GetBreakEnable)()        );
	static void SetCallback_GetBreakOnFail     (bool                (*ptr_GetBreakOnFail)()        );
	static void SetCallback_GetBreakOnPercent  (double              (*ptr_GetBreakOnPercent)()     );
	static void SetCallback_GetBreakOnTestID   (std::string         (*ptr_GetBreakOnTestID)()       );
	static void SetCallback_GetBreakOnTask     (bool                (*ptr_GetBreakOnTask)()        );

	static void SetCallback_LaunchBreakTool    (void                (*ptr_BreakpointBIF)(const char *bpText, const evR_DiagLoopDef *loopDefs, const int& loopSize));
	
	static void SetCallback_GetDiagName        (const std::string & (*ptr_GetDiagName)()           );
	static void SetCallback_GetTaskName        (const std::string   (*ptr_GetTaskName)()           );
	static void SetCallback_GetStdfName        (const std::string & (*ptr_GetStdfName)()           );

	////////////////////////////////////////////////////////////
	// These functions are used by GenericDlog, to control datalog and breakpoints

	static bool           GetResetPushed();       // Reset?
	static DCV::DlogLevel GetDlogLevel();         // Datalog On/Off/FailsOnly
	static bool           GetBinaryDlog();        // Enable Dlog to STDF
	static int            GetMaxFailsPerTitle();       // max fails to display per task
	static int            GetMaxLinesPerTitle();       // max lines to display per task
	static bool           GetHaltOnFail();        // halt execution on fail

	// Call these to set temporary datalog limits (cleared at the next DLogTestTitle)
	static void           SetMaxFailsPerTitle(int);    // max fails to display per title
	static void           SetMaxLinesPerTitle(int);    // max lines to display per title

	////////////////////////////////////////////////////////////
	// These functions are used by GenericDlog, to decide when to break:
	static bool                 GetBreakEnable();           // Global Enable
	static bool                 GetBreakOnTask();           // restrict by SMC task selection
	static bool                 GetBreakOnFail();           // restrict by pass/fail
	static double               GetBreakOnPercent();        // restrict by percent of limits
	static const std::string    GetBreakOnTestID();         // restrict by testID range(s)
	static bool                 IsTestIdInBreakpointRange(unsigned int curTestID);

	////////////////////////////////////////////////////////////

	// This function is called by GenericDlog, to initiate a break:
	static void                 BreakTool(const char *msg, const evR_DiagLoopDef* = NULL, int = 0);

	////////////////////////////////////////////////////////////

	// SetBreakpointEnable(false) can be used by diags,
	// to temporarily override (=turn off) the global Enable set by the GUI.
	// Returns the previous state, so the caller can restore it.
	// This can be used surrounding uninteresting tests, as follows:
	//    bool saveEnable = SetBreakpointEnable(false);
	//    ... uninteresting tests ...
	//    SetBreakpointEnable(saveEnable);
	static bool                 SetBreakpointEnable(bool enable);

	// These are an alternate way to set the percent and testID values.
	// Values set here override the values set by the GUI.
	// To cancel the override, set the percent=0 and testID=""
	static void                 SetBreakpointPercent(double exceedsPercent);
	static void                 SetBreakpointTestID(std::string idList);

	////////////////////////////////////////////////////////////

	static  void               SetDirectoryName(const std::string &dir); // output directory
	static  const std::string &GetDirectoryName();
	static  void               SetStdfName(const std::string &basename); // filename (no .extension)
	// In Unison, GetStdfName() appends "_Slot%d_SN%s" to the base name. (not used for ASLX).
	static  const std::string  GetBaseName(int slot);

	static void    SetAsciiEnable(bool enabled);
	static bool    GetAsciiEnable();
	static void    SetStdfEnable (bool enabled);
	static bool    GetStdfEnable ();

	static void        SetSoftwareVersion(const std::string &dir);
	static const char *GetSoftwareVersion();

	// Tester Type example: FX1
	static void        SetTesterType(const std::string &typString);
	static const char *GetTesterType();

	// For ASLX: progName is the .prm name (SSBA_Checker)
	// For Envision, progName is the ".eva" name (ssba_ck)
	static void        SetProgramName(const std::string &progName);
	static const std::string &GetProgramName();

	static void        SetTaskName(const std::string &taskName);
	static const std::string GetTaskName();

	static void        SetTaskCalInterval(int calInterval);
	static int         GetTaskCalInterval();

	// Tester Name example: fx-alpha1 (== the tester connected to CPU ca-ldell390)
	static void        SetTesterName(const std::string &testerName);
	static const char *GetTesterName();

	static void        SetTargetName(const std::string &targetName);
	static const char *GetTargetName();

	// Host Name example: ca-ldell390 (== the computer for fx-alpha1)
	static const char *GetHostName();

	static void        EndOfTest();

	static void        Setup();
	static void        ExecEnd();
	static void        StartOfTest(const std::string &flowName);

	static DcvSTDF    *GetActiveSTDF ();

	// This method supports the SMC+ STDF preferences menu:
	static void        SetTimestampEnable(bool enabled);
	static bool        GetTimestampEnable();
	static std::string GetAsciiTimestampString();
	static std::string GetStdfTimestampString ();

	static std::string GetTimeString(const char *fmt);

	static void                EnableDeferredSubtitles(bool enable);
	static bool                GetDeferredSubtitleEnable();

	DcvDlogControl( void ){}
	~DcvDlogControl( void ){}

	// Utility function to update the Diagnostic Panel (Optool) history file.
	// Called by DcvController and SmcEventsNotifier
	static void setLogFiles(DiagState rslt, const char* progPathName);

}; /* class DcvDlogControl */

}; // end namespace DCV
