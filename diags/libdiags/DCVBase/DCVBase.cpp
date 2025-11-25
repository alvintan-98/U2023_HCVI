/*************************************************************************\
* (c) Copyright 2010-2020 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Author: Dennis Lia
// Date: May 10, 2010
// File: DCVBase.cpp
// Description: Base class for DCV tasks.
//


#include "thread_exception.hxx"     // for ResetExecution
#include "DCVBase.h"
#include <string>                   // for std::string
#include "UDSDiagSupport.h"         // for DiagSupportLib
#include "utl_PinML.h"

#include "ovi_DcvPmu/ovi_DcvPmu.h"             // for ovi_DcvPmu
#include "thctl_DcvPmu/thctl_DcvPmu.h"           // for thctl_DcvPmu
#include "vthctl_DcvPmu/vthctl_DcvPmu.h"           // for vthctl_DcvPmu
#include "DcvDlogControl.h"                    // for DcvDlogControl
#include "DCVDatalog/diagSummary.hxx"                           // for DiagSummaryReport::Abort()
#include "x_DcvMeter/x_DcvMeter.h"                              // for x_DcvMeter
#include "phx_DcvMeter/phx_DcvMeter.h"           // for phx_DcvMeter
#include "testerbus/manager/TesterBusIf.h"

#include "sba_DcvSync/sba_DcvSync.h"           // for sba_DcvSync
#include "thctl_DcvSync/thctl_DcvSync.h"       // for thctl_DcvSync
#include "UnisonDriver.h"
#include "cosmos/cap/area/CapArea.h"           // For CapArea::Pointer

using namespace std;
using namespace UDS;
using namespace UTL;
using namespace DCV;
using namespace LTXC;
using namespace Cosmos;

namespace /*unnamed*/ {
	const std::string NullString("");
}

// initialize static variables
bool  DCVBase::CalPass = false;     // set to true in Setup task, set to false by any failing cal task, checked in Cleanup task to determine whether Calibration Data will be saved to the CalFile. 

bool  DCVBase::DCVTrace  = false; // default disables cout traces in task methods for debug purposes.  set to true by setting environment variable LTXC_DIAG_TRACE_DCV
int gDCVTraceIndent = 0; // gets incremented by the DCV_TRACE_BEGIN macro and gets deincremented by DCV_TRACE_END macro

// Usage: 
//    DCV_TRACE_ON=true; 
//    DCV_TRACE_BEGIN("methodName")
//    <DcvCodeMethodCode> 
//    DCV_TRACE_STR("milestone marker")
//    DCV_TRACE_VAR("variableName",variableValue)
//    DCV_TRACE_END("methodName") 
//    DCV_TRACE_ON=false;

bool  DCVBase::legacySetupDone = false;
bool  DCVBase::EnableWritePlotFiles = true;


// constructor
//--------------------------------------------------------------------------------------------------------
DCVBase::DCVBase()
	: gen_dlog()
{
	m_dlog = &gen_dlog; // Use m_dlog->DLog()

	if(( getenv("DCV_TRACE") != NULL )  || (DCVTrace))
	{
		DCVTrace = true;  // enables cout traces in task methods for debug purposes when environment variable DCV_TRACE is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
		DCV_TRACE_BEGIN("DCVBase::DCVBase");
	}
	ClearTaskStatus();
	IsNonPassFailTypeTask = false;  // Derived class may override this in its constructor

	// Register the callback functions which tell the datalogger how to get the controls
	//
	DcvDlogControl::SetCallback_GetResetPushed    (DiagSupportLib::DiagUserReset           );

// Optool sets DlogLevel in both EV_CURTP and global options.
	DcvDlogControl::SetCallback_GetDlogLevel      (PubGetDlogLevel                         );
//	DcvDlogControl::SetCallback_GetLimitScale     (DiagSupportLib::GetLimitScale           );
//	DcvDlogControl::SetCallback_GetHaltOnFail     (DiagSupportLib::GetHaltOnFail           );

	DcvDlogControl::SetCallback_GetBinaryDlog     (DiagSupportLib::GetBinaryDlog           );
	DcvDlogControl::SetCallback_GetBreakOnFail    (DiagSupportLib::GetBreakOnFail          );
	DcvDlogControl::SetCallback_GetBreakOnTask    (DiagSupportLib::GetBreakOnTask          );
	DcvDlogControl::SetCallback_GetBreakOnTestID  (DiagSupportLib::GetBreakOnTestID        );
	DcvDlogControl::SetCallback_GetBreakEnable    (DiagSupportLib::GetBreakEnable          );
	DcvDlogControl::SetCallback_GetBreakOnPercent (DiagSupportLib::GetBreakOnPercentLimits );
	DcvDlogControl::SetCallback_GetTaskName       (DCVBase::PubGetTaskName                 );
	DcvDlogControl::SetCallback_GetStdfName       (DCVBase::PubGetSTDFName                 );
	DcvDlogControl::SetCallback_LaunchBreakTool   (DiagSupportLib::LaunchDiagBreakTool     );

	// Instantiate the global PMU (g_pmu) and global DcvMeter (g_dcv_meter)
	// if not already instantiated.
	// The type is determined by the system type,
	// "PHX", "DMD", vs. "CX", "RX", "EX", etc.
	// (ASLX does not use DCVBase)

	StringS ThType = UTL_SYSTEM::GetTestHeadType();
	if (ThType == "DMDx" || ThType == "DxV")
	{
		if (!g_pmu){
			std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
			if (sysType.compare("VTAP") ==0)
				g_pmu       = new vthctl_dcvpmu();
			else 
				g_pmu       = new thctl_dcvpmu();
		}

		if (!g_dcv_meter)
			g_dcv_meter = new phx_DcvMeter();
		if (!g_sync)
			g_sync = new thctl_dcvsync();

	}

	else if (ThType == "DMD")
	{
		// Diamond "DMD" does not have or need a global PMU
		if (!g_dcv_meter)
			g_dcv_meter = new phx_DcvMeter();
		return;
	}

	else // Assume it is one of the X-Series types
	{
		// "CX", "RX", "EX", "DX", "MX", "MX20C", or "LX"
		if (!g_pmu)
			g_pmu = new ovi_dcvpmu();
		if (!g_dcv_meter)
			g_dcv_meter = new x_DcvMeter();
		if (!g_sync)
			g_sync = new sba_dcvsync();
	}

	pDatalogger = new UnisonDlog();

	DCV_TRACE_END("DCVBase::DCVBase");
	return;

} // end DCVBase::constructor


//--------------------------------------------------------------------------------------------------------
DCVBase::~DCVBase()  // destructor
{
    DCV_TRACE_BEGIN("DCVBase::~DCVBase")

    DCV_TRACE_END("DCVBase::~DCVBase")
    delete( pDatalogger );

}

// method that determines if the sequencer is SMCPlus
//--------------------------------------------------------------------------------------------------------
BoolS DCVBase::IsSequencerSMCPlus()
{
    DCV_TRACE_BEGIN("DCVBase::IsSequencerSMCPlus")

    bool rtnBool = tr_sp->GetSmcPid() > 0;

    DCV_TRACE_VAR("rtnBool",rtnBool)
    DCV_TRACE_END("DCVBase::IsSequencerSMCPlus")
    return( rtnBool);
}


//--------------------------------------------------------------------------------------------------------
bool DCVBase::GetFactoryMode()
{
    DCV_TRACE_BEGIN("DCVBase::GetFactoryMode")
	bool rtnFactoryMode = false;

  BoolS isSMCPlus = IsSequencerSMCPlus();
  if( isSMCPlus )
  {
    rtnFactoryMode = UDSTask::GetFactoryMode();  // get from UDSTask
  }
  else
  {
    StringS opvar = "FactoryMode";
    rtnFactoryMode = GetBoolOpVar( opvar ); // get from the OpVar
  }
  DCV_TRACE_VAR("rtnFactoryMode",rtnFactoryMode)
  DCV_TRACE_END("DCVBase::GetFactoryMode")
	return( rtnFactoryMode );
}


//--------------------------------------------------------------------------------------------------------
BoolS DCVBase::GetBoolOpVar( StringS& opVarName )
{
	DCV_TRACE_BEGIN("DCVBase::GetBoolOpVar")

	BoolS rtnBool = false;

	// Find OpVar, get Expression, check that it is Boolean and return value
	OpVar BoolOpVar = OpVar::Find( opVarName );
	if( BoolOpVar.Valid() )
	{
		Expression BoolExpr = BoolOpVar.GetContent();
		VarTypeS BoolVarTye = BoolExpr.GetType();
		if( BoolVarTye == SV_BOOL )
		{
			rtnBool = (BoolExpr.GetBoolValue())[SITE_1];
		}
		else
		{
			rtnBool = false;
		}
	}

	DCV_TRACE_VAR("rtnBool",rtnBool)
	DCV_TRACE_END("DCVBase::GetBoolOpVar")
	return( rtnBool );
}


//--------------------------------------------------------------------------------------------------------
IntS DCVBase::GetInt_OpVar( StringS& opVarName )
{
	DCV_TRACE_BEGIN("DCVBase::GetInt_OpVar")

/* TODO: remoce workaround when IntS opvars is working
	   IntS rtnIntS = 0;

	   OpVar IntSOpVar = OpVar::Find(opVarName);
	   if( IntSOpVar.Valid() )
	   {
		   Expression IntSExpr = IntSOpVar.GetContent();
		   VarTypeS IntSVarTye = IntSExpr.GetType();
		   if( IntSVarTye == SV_INT )
		   {
			   rtnIntS = (IntSExpr.GetIntValue())[SITE_1];
		   }
		   else
		   {
			   cout << "not SV_INT" << endl;
			   rtnIntS = 0;
		   }
	   }
	   else
	   {
		   cout << "invalid" << endl;
		   rtnIntS = 0;
	   }
 */
	// workaround
	IntS rtnIntS = 0;
	FloatS valFloat = GetFloatOpVar( opVarName );
	double valDouble = valFloat;
	int valInt = (int)valDouble;
	rtnIntS = valInt;

	DCV_TRACE_VAR("rtnIntS",rtnIntS)
	DCV_TRACE_END("DCVBase::GetInt_OpVar")
	return( rtnIntS );
}


//--------------------------------------------------------------------------------------------------------
FloatS DCVBase::GetFloatOpVar( StringS& opVarName )
{
    DCV_TRACE_BEGIN("DCVBase::GetFloatOpVar")

    FloatS rtnFloatS = 0;

    OpVar FloatSOpVar = OpVar::Find(opVarName);
    if( FloatSOpVar.Valid() )
    {
        Expression FloatSExpr = FloatSOpVar.GetContent();
        VarTypeS FloatSVarTye = FloatSExpr.GetType();
        if( FloatSVarTye == SV_FLOAT )
        {
            rtnFloatS = (FloatSExpr.GetFloatValue())[SITE_1];
        }
        else
        {
            rtnFloatS = 0;
        }
    }
    else
    {
        rtnFloatS = 0;
    }

    DCV_TRACE_VAR("rtnFloatS",rtnFloatS)
    DCV_TRACE_END("DCVBase::GetFloatOpVar")
     return( rtnFloatS );
}


//--------------------------------------------------------------------------------------------------------
StringS DCVBase::GetStringOpVar( StringS& opVarName )
{
    DCV_TRACE_BEGIN("DCVBase::GetStringOpVar")

    StringS rtnStringS = "";
    OpVar StringSOpVar = OpVar::Find("TEST_OPVAR_STR");
    if( StringSOpVar.Valid() )
    {
        Expression StringSExpr = StringSOpVar.GetContent();
        VarTypeS StringSVarTye = StringSExpr.GetType();
        if( StringSVarTye == SV_STRING )
        {
            rtnStringS = StringSExpr.GetStringValue()[SITE_1];
        }
        else
        {
            rtnStringS = "";
        }
    }
    else
    {
        rtnStringS = "";
    }

    DCV_TRACE_VAR("rtnStringS",rtnStringS)
    DCV_TRACE_END("DCVBase::GetStringOpVar")
    return( rtnStringS );
}


// DCVBase::PubGetDlogLevel()
// The only purpose is to convert DiagSupportLib::DlogLevel to DCV::DlogLevel
//--------------------------------------------------------------------------------------------------------
DCV::DlogLevel DCVBase::PubGetDlogLevel()    // Datalog collection
{
    DCV_TRACE_BEGIN_STATIC("DCVBase::PubGetDlogLevel")

    DCV::DlogLevel rtnDlogLevel = DCV::DLOG_OFF;
    UDS::DlogLevel on_off_failsonly = DiagSupportLib::GetDlogLevel();
    switch( on_off_failsonly )
    {
    case UDS::DLOG_ON      :
        rtnDlogLevel = DCV::DLOG_ON;
        break;
    case UDS::DLOG_OFF     :
        rtnDlogLevel = DCV::DLOG_OFF;
        break;
    case UDS::DLOG_ON_FAIL :
		default:
        rtnDlogLevel = DCV::DLOG_ON_FAIL;
        break;
    }

    DCV_TRACE_VAR_STATIC("rtnDlogLevel", rtnDlogLevel)
    DCV_TRACE_END_STATIC("DCVBase::PubGetDlogLevel")
    return( rtnDlogLevel );
}

// This is one of the DcvDatalogger callback functions
// The only purpose of this method is to convert StringS to std::string
//--------------------------------------------------------------------------------------------------------
const std::string &DCVBase::PubGetSTDFName()
{
	DCV_TRACE_BEGIN_STATIC("DCVBase::PubGetSTDFName")

	static std::string stdfName = NullString;
	const UDSTask *task = GetCurrentTask();
	if (task) 
	{
		stdfName = (const char *) task->GetSTDFName();
	}

	DCV_TRACE_VAR_STATIC("stdfName",stdfName)
	DCV_TRACE_END_STATIC("DCVBase::PubGetSTDFName")
		return stdfName;
	}

// This is one of the DcvDatalogger callback functions
// The only purpose of this method is to convert StringS to char *
//--------------------------------------------------------------------------------------------------------
const std::string DCVBase::PubGetTaskName()
{
    DCV_TRACE_BEGIN_STATIC("DCVBase::PubGetTaskName")

    static std::string taskName = NullString;
	const UDSTask *task = GetCurrentTask();
	if (task) 
	{
		taskName = (const char *) task->GetInternalName();
	}

	DCV_TRACE_VAR_STATIC("taskName",taskName)
	DCV_TRACE_END_STATIC("DCVBase::PubGetTaskName")
	return taskName;
}

//--------------------------------------------------------------------------------------------------------
void DCVBase::GetPinMFromIPinMLIter( utl_IPinMLIter& iter, PinM& pinm )
{
    DCV_TRACE_BEGIN_STATIC("DCVBase::GetPinMFromIPinMLIter")

    PinML pinml = EV_Pgid((*iter).GetPgid()).GetName();
    pinm = pinml[0];

    DCV_TRACE_VAR("pinm",pinm)
    DCV_TRACE_END_STATIC("DCVBase::GetPinMFromIPinMLIter")

}

//--------------------------------------------------------------------------------------------------------
int DCVBase::GetChanFromPinM( const PinM  &pinm )
{
    DCV_TRACE_BEGIN("DCVBase::GetChanFromPinM")
    int chan = 0;

    // determine channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pinm );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() )
    {
        chan = (*ipinsIter).GetBoardChannel();
    }

    DCV_TRACE_VAR("chan",chan)
    DCV_TRACE_END("DCVBase::GetChanFromPinM")
    return( chan );
} // GetChanFromPinM


//--------------------------------------------------------------------------------------------------------
void DCVBase::GetPinMLFromIPinML( const utl_IPinML& ipinml, PinML& pinml )
{
	DCV_TRACE_BEGIN("DCVBase::GetPinMLFromIPinML")
	 
	 string tempStr = " ";
	 bool isFirstPin = true;
	 for( utl_IPinMLIter iter = ipinml.Begin(); !iter.End(); iter++)
	 {
		 if( isFirstPin==true)
		 {
			 isFirstPin=false;
		 }
		 else
		 {
			 tempStr += "+";
		 }
		 tempStr += EV_Pgid((*iter).GetPgid()).GetName(); 
	}
	pinml = tempStr.c_str();

	DCV_TRACE_END("DCVBase::GetPinMLFromIPinML")
} // GetPinMLFromIPinML







namespace {
	//////////////////////////////////////////////////////////////////
	// getPdbCapArea()
	//   Connects to CAP
	//   Prints debug messages on first connection
	//   Returns a pointer to the DCV.PDB cap area.
	CapArea::Pointer getPdbCapArea()
	{
		// Initialize on first use:
        static std::map<int, CapArea::Pointer> topMap;
        static std::map<int, CapArea::Pointer> pdbMap;
		topMap[pthread_self()] = Cosmos::CapArea::rootArea("");
		pdbMap[pthread_self()] = topMap[pthread_self()]->getArea("DCV.PDB");
		static bool printedDebugOutput = false;
#ifdef DEBUG
		if ( !printedDebugOutput)
		{
			std::string debugMessage;
			pdbMap[pthread_self()]->getS("CAP.RootNavigator.Display", debugMessage);
			std::cout << debugMessage << std::endl;
			printedDebugOutput = true; // change in debugger to print again
		}
#endif
		return pdbMap[pthread_self()];
	}
};


//--------------------------------------------------------------------------------------------------------
void DCVBase::ClearTaskStatus()
{
    // Called before ExecuteDCVTask().
    DCV_TRACE_BEGIN("DCVBase::ClearTaskStatus")

    TaskPass =true;
    TaskNoError=true;
    TaskIncomplete=false;

    // Clear previous pass/fail data from the PDB (SPR164743).
    {
      CapArea::Pointer pdbArea = getPdbCapArea();
      const utl_IPinML testPins = GetTaskConfiguredPins();
      utl_IPinMLIter taskConfiguredPinsIter = testPins.Begin();
      int previousSlot = -1;
      for ( ; !taskConfiguredPinsIter.End(); ++taskConfiguredPinsIter) {
        int slot = (*taskConfiguredPinsIter).GetBoardSlot();
        if (slot != previousSlot) {
            pdbArea->setS("TaskName", std::string(GetInternalName()));
            pdbArea->setI("SlotNum", slot);
            pdbArea->invoke("ClearResults");
            previousSlot = slot;
        }
      }  // pin loop

      // Also clear any old results in non_slot.xml.  Some diags log to
      // non-slot deliberately (e.g. inventory check).  Others might do this
      // if a driver exception is thrown during diag execution.
      // CWLEE std::cout << "Task name: " << PubGetTaskName() << std::endl;

      pdbArea->setI("SlotNum", -1);
      pdbArea->invoke("ClearResults");
    }

    DCV_TRACE_END("DCVBase::ClearTaskStatus")
}

void DCVBase::setAbortStatus()
{
	DCV_TRACE_BEGIN("DCVBase::setAbortStatus")

	const utl_IPinML testPins = GetTaskConfiguredPins();
	utl_IPinMLIter taskConfiguredPinsIter = testPins.Begin();
	int previousSlot = -1;
	for ( ; !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++) {
		int slot = (*taskConfiguredPinsIter).GetBoardSlot();
		if (slot != previousSlot) {
			try {
			    DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, "ABORT", "");
			}
			catch (...) {
                // std::cout << "caught exception DCVBase::setAbortStatus()" << std::endl;
				// SPR 166701:  Ignore any additional exceptions.  It is
				// possible for the DCV datalogger to throw an exception, and
				// we don't want that happening in setAbortStatus, which is
				// called from the exception handlers in DCVBase.
			}
			previousSlot = slot;
		}
	}  // pin loop

	DCV_TRACE_END("DCVBase::setAbortStatus")
}

//--------------------------------------------------------------------------------------------------------
// GetTaskStatus()
//   Computes the task return value, which is used by SMC+.
//
// SPR 136419:
//   Changed this method to get the state from the datalogger,
//   Changed all diags to use this.
//   Retained the ability for diags to set status manually.
//
// Possible DiagState's from the datalogger are:
//   DiagNotRun   (datalogger never saw the task)    ... no effect (PASS)
//   DiagUntested (title but no measurements)
//   DiagPass     (at least one measurement passed, none failed) ... (PASS)
//   DiagFail     (at least one measurement failed)
//--------------------------------------------------------------------------------------------------------
DiagStatus DCVBase::GetTaskStatus()
{
	// Called before ExecuteDCVTask().
    DCV_TRACE_BEGIN("DCVBase::GetTaskStatus")

    DiagStatus rtnStatus = DIAGSTATUS_FAIL;

	// Has the reset button been pushed?
    if( tr_sp->reset_flag != EVs_RUN_MODE )
    {
        rtnStatus = UDS::DIAGSTATUS_RESET;
    }
    else

	// Did the task clear TaskPass (to false)?
    if( TaskPass == false )
    {
        rtnStatus = UDS::DIAGSTATUS_FAIL;
    }
    else
    {
	DCV::DiagState dlogStatus = DCV::GenericDlog::getTaskState();

	// Did the task datalog a failure?
        if( dlogStatus == DCV::DiagFail )
        {
            rtnStatus = UDS::DIAGSTATUS_FAIL;
        }
        else

	// Did the task clear TaskNoError (to false)?
        if( TaskNoError == false )
        {
            rtnStatus = UDS::DIAGSTATUS_ERROR;
        }
        else

	// Did the task (or the datalogger) throw a TaskIncompleteException?
	// (or it could also set TaskIncomplete manually)
        if( TaskIncomplete )
        {
            rtnStatus = UDS::DIAGSTATUS_INCOMPLETE;
        }
        else

	// Did the task datalog a pass? (overrides IsNonPassFailTypeTask)
        if( dlogStatus == DCV::DiagPass )
        {
            rtnStatus = UDS::DIAGSTATUS_PASS;
        }
        else

	// The task did not do anything to override the default return value
        if( IsNonPassFailTypeTask )
        {
            rtnStatus = UDS::DIAGSTATUS_DONE;
        }
        else                                       
        {
            rtnStatus = UDS::DIAGSTATUS_PASS;
        }
    }
    DCV_TRACE_VAR("rtnStatus",rtnStatus)
    DCV_TRACE_END("DCVBase::GetTaskStatus")
    return( rtnStatus );
}

//--------------------------------------------------------------------------------------------------------

static void DCVErrorHandler()
{
	const char *taskName = DCVBase::PubGetTaskName().c_str();
	DCV::GenericDlog::DLogTestMessage(1, "", "");

	UTL_ErrorLog* log = UTL_ErrorLog::instance();
	if( log == NULL ) return;

	int num = log->GetErrorNum();
	for( int ii = 0; ii < num; ++ii )
	{
		UTL_ErrorInfoBase* error = log->GetError( ii );
		if( error )
		{
			const char *fileName        = error->GetInternalFileName();
			int         lineNumber      = error->GetInternalLineNumber();
			const char *displayMessage  = error->GetDisplayMessage();

			// displayMessage is the same, multi-line message as displayed in Errortool.  Example:
			// Error: Unknown Read/Write action.
			// Value: UTL_VOID
			// ... optool shows the flowtool/testtool context here, SMC does not. (it doesn't have one).
			DCV::GenericDlog::DLogTestMessage(1, displayMessage, "");

			// Task : SDU_ck_TopLevel.SDU_Checker_Tasks.SDU_Register_Check
			DCV::GenericDlog::DLogTestMessage(1, "Task: %s", taskName);
			// Detected by  : system_phx_diag.cpp, line 977
			if ((fileName[0] != '\0') && (lineNumber != -1))
			{
					DCV::GenericDlog::DLogTestMessage(1, "Detected by: %s, line %i", fileName, lineNumber);
			}
			else if (fileName[0] != '\0')
			{
					DCV::GenericDlog::DLogTestMessage(1, "Detected by: %s", fileName);
			}
		}
	}
	// Don't throw an exception here.
	// It will be thrown by the error handler after Errortool is updated.

} // end DCVErrorHandler()

// SPR 136419 ... Diags must use this method from the base class, and MUST NOT override it.
//--------------------------------------------------------------------------------------------------------
DiagStatus DCVBase::TaskExecute()
{
    // Called before ExecuteDCVTask().
	DCV_TRACE_BEGIN("DCVBase::TaskExecute")

    DiagStatus taskStatus = DIAGSTATUS_NO_STATUS;
	// Task may either throw an TaskIncompleteException or return with TaskIncomplete set to true
	try
	{
		ClearTaskStatus();              // DCVBase class method
		ERR.InstallErrorHandler(DCVErrorHandler);
		DCVTaskExecute();               // Derived class method (virtual in DCVBase)
		ERR.UninstallErrorHandler();
		taskStatus = GetTaskStatus();   // DCVBase class method
		// Cal Data is valid so far if the Task Passed or is Done(no datalogging performed)
		CalPass &= (taskStatus==UDS::DIAGSTATUS_PASS || taskStatus==UDS::DIAGSTATUS_DONE);
	}
	catch( LTXC::Exception::ResetExecution const& )
	{
		// The Unison idrivers, among other things, can throw ResetExecution.
		ERR.UninstallErrorHandler();
		DCV_TRACE_STR("\n **********************************\n DCVBase::Caught LTXC::Exception::ResetExecution \n **********************************\n ")
		try {
			DCV::GenericDlog::DLogTestMessage(1, "\nResetExecution in DCV Task \"%s\"",
				DCVBase::PubGetTaskName().c_str());
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		setAbortStatus(); // Set the summary for all active slots to Aborted
		taskStatus = UDS::DIAGSTATUS_RESET;
		CalPass = false;
	}

	catch( DCV::DcvResetException& e )
	{
		ERR.UninstallErrorHandler();
        DCV_TRACE_STR("\n **********************************\n DCVBase::Caught DcvResetException \n **********************************\n ")
		try {
			DCV::GenericDlog::DLogTestMessage(1, "\nRESET in DCV Task \"%s\"",
				DCVBase::PubGetTaskName().c_str());
		}
		catch (...) {
            // std::cout << "caught exception ResetException" << std::endl;
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		setAbortStatus(); // Set the summary for all active slots to Aborted
		taskStatus = UDS::DIAGSTATUS_RESET;
		CalPass = false;
	}
	catch( TaskIncompleteException& e )
	{
		ERR.UninstallErrorHandler();
        DCV_TRACE_STR("\n **********************************\n DCVBase::Caught TaskIncompleteException\n **********************************\n ")
        cout << e.what() << endl;
		taskStatus = UDS::DIAGSTATUS_INCOMPLETE;
		setAbortStatus(); // Set the summary for all active slots to Aborted
		CalPass = false;
	}
	catch ( DCV::DcvAbortException& e )
	{
		ERR.UninstallErrorHandler();
        DCV_TRACE_STR("\n **********************************\n DCVBase::Caught DcvAbortException\n **********************************\n ")
		taskStatus = UDS::DIAGSTATUS_ERROR;
		CalPass = false;
		try {
			DCV::GenericDlog::DLogFailMessage(/*slot*/-1, /*chan*/TR_NO_INT, /*testID*/0, "ABORT", "");
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		setAbortStatus(); // Set the summary for all active slots to Aborted
		throw;
	}
	catch ( LTXC::Cosmos::BaseException& e )
	{
		ERR.UninstallErrorHandler();
		taskStatus = UDS::DIAGSTATUS_ERROR;
		CalPass = false;
		try {
			DCV::GenericDlog::DLogFailMessage(/*slot*/-1, /*chan*/TR_NO_INT, /*testID*/0,
				"Exception in DCV Task", DCVBase::PubGetTaskName().c_str());
			DCV::GenericDlog::DLogTestMessage(1, "Detail: %s", e.what());
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		setAbortStatus(); // Set the summary for all active slots to Aborted
		time_t timeNow = time(0);
		char timeStr[30];
		ctime_r(&timeNow,timeStr);
		try {
			DCV::GenericDlog::DLogTestMessage(1, "Skipping to next task - %s", timeStr);
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		throw;
	}
	catch ( std::exception& e )
	{
		// This is the most general exception class where we can still see the
		// exception message.
		ERR.UninstallErrorHandler();
		taskStatus = UDS::DIAGSTATUS_ERROR;
		CalPass = false;
		try {
			DCV::GenericDlog::DLogFailMessage(/*slot*/-1, /*chan*/TR_NO_INT, /*testID*/0,
				"Exception in DCV Task", DCVBase::PubGetTaskName().c_str());
			DCV::GenericDlog::DLogTestMessage(1, "Detail: %s", e.what());
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		setAbortStatus(); // Set the summary for all active slots to Aborted
		time_t timeNow = time(0);
		char timeStr[30];
		ctime_r(&timeNow,timeStr);
		try {
			DCV::GenericDlog::DLogTestMessage(1, "Skipping to next task - %s", timeStr);
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		throw;
	}
	catch( ... )
	{
		// Handle all other exceptions in pretty much the same way as
		// 'BaseException' (above), except we cannot display the 'what' message
		// string when the object type is unknown.
		ERR.UninstallErrorHandler();
        DCV_TRACE_STR("\n **********************************\n DCVBase::Caught ... Exception\n **********************************\n ")
		taskStatus = UDS::DIAGSTATUS_ERROR;
		CalPass = false;
		try {
			DCV::GenericDlog::DLogFailMessage(/*slot*/-1, /*chan*/TR_NO_INT, /*testID*/0,
				"Exception in DCV Task", DCVBase::PubGetTaskName().c_str());
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		setAbortStatus(); // Set the summary for all active slots to Aborted
		time_t timeNow = time(0);
		char timeStr[30];
		ctime_r(&timeNow,timeStr);
		try {
			DCV::GenericDlog::DLogTestMessage(1, "Skipping to next task - %s", timeStr);
		}
		catch (...) {
			// Ignore any additional exceptions -- see explanation in setAbortStatus
		}
		throw;
	}

	DCV_TRACE_END("DCVBase::TaskExecute")
    return( taskStatus );

}

// SPR 136419: Commented out the default (empty) implementation of DCVTaskExecute,
// which was added in SPR 132449.
// The intent is to enforce consistency in the return value.
// It is commented out using #if 0, instead of deleted, to prevent clearcase "merge" from restoring it.
#if 0

// SPR 132449:  Provide a default (empty) implementation for DCVTaskExecute,
// so existing SDU, THCTL, and DMD diags will continue to build and run
// without source code modifications.
void DCVBase::DCVTaskExecute()
{

}

#endif /* 0 */

//--------------------------------------------------------------------------------------------------------
void DCVBase::SetSlotsToTest(utl_IPinML testPins)
{
    DCV_TRACE_BEGIN("DCVBase::SetSlotsToTest(testPins)")

   for (int sltCnt = 0; sltCnt < MAX_PHX_SLOTS; sltCnt++)
      slotsToTest[sltCnt] = false;

   for (utl_IPinMLIter taskConfiguredPinsIter = testPins.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
   {
      int slotNum = (*taskConfiguredPinsIter).GetBoardSlot();

      if (slotNum < MAX_PHX_SLOTS)
      {
         if (!slotsToTest[slotNum])
         {
            slotsToTest[slotNum] = true;
            if ( DCVTrace )
               std::cout << "SetSlotsToTest - Found slot " << slotNum << " to test" << endl;
         }
      }
   }  //pin loop

   DCV_TRACE_END("DCVBase::SetSlotsToTest")
}

//--------------------------------------------------------------------------------------------------------
bool DCVBase::TestSlot(int slotNum)
{
    DCV_TRACE_BEGIN("DCVBase::TestSlot")

    bool rtnBool = slotsToTest[slotNum];

    DCV_TRACE_END("DCVBase::TestSlot")
    return(rtnBool);
}

//--------------------------------------------------------------------------------------------------------
// Convert an "internal" pinlist to a user pinlist.  Generic drivers only
// speak in PinML so we need to convert our pins.
//--------------------------------------------------------------------------------------------------------
PinML DCVBase::convertIPinML_to_PinML(utl_IPinML Ipins)
{
    DCV_TRACE_BEGIN("DCVBase::convertIPinML_to_PinML")

   //  We need to iterate over the IPinML to build a PinML
   PinML testPins;
//   std::cout << "Pins:  " ;
   for (utl_IPinMLIter tempIter = Ipins.Begin(); !tempIter.End(); tempIter++)
   {
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins += tempPinM;
//        std::cout << EV_Pgid((*tempIter).GetPgid()).GetName() << ", ";
      }
   }
//   std::cout << endl;
   DCV_TRACE_VAR("testPins",testPins)
   DCV_TRACE_END("DCVBase::convertIPinML_to_PinML")
   return testPins;
}


//--------------------------------------------------------------------------------------------------------
bool DCVBase::GetPWLTaskLimits(    // will return true if found
							const UTL::StringS &BaseLimitName,  // Limit BaseName for BaseLimitName_N number of condition, Limit names are BaseLimitName_LIM<1..N>
							const UTL::FloatS &XVal,            // Get Limit at XVal 
							UTL::FloatS &Expected,              // Expected value
							UTL::FloatS &LoLimit,               // Low limit returned value
							UTL::FloatS &HiLimit,               // High limit returned value
							const UTL::FloatS &ExDef,           // Expect default value
							const UTL::FloatS &LoDef,           // Low default value
							const UTL::FloatS &HiDef) const     // High default value 
{
	DCV_TRACE_BEGIN("DCVBase::GetPWLTaskLimits")
	DCV_TRACE_STR(BaseLimitName)
	DCV_TRACE_VAR("XVal",XVal)

	bool rtnStatus = true;
	bool getStatus = false;
	StringS LimitSuffix = "_LIM";
	StringS NSuffix = "_N";
	IntS N = 0;
	StringS NumberOfPointsName = BaseLimitName+NSuffix;

	Expected = ExDef;
	LoLimit = LoDef;
	HiLimit = HiDef;

	StringS InternalTaskName = GetInternalName();

	// get N from the Global Task List
	rtnStatus &= getStatus = GetTaskParameter( NumberOfPointsName, N, N);
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << NumberOfPointsName << " not in Global Task List." << endl;
	if( N>=2 )
	{
		FloatS2D PointsArrays( int(N), int(4) );
		FloatS X=0.0, Y=0.0, L=0.0, H=0.0;
		for( int ipoint=0; ipoint<N;ipoint++)
		{
									  
			IntS limNum = ipoint+1;

			// get limits Y, L, H from Global Task List 
			X=0.0, Y=0.0, L=0.0, H=0.0;
			rtnStatus &= getStatus = GetTaskLimits( BaseLimitName+LimitSuffix+limNum.GetText(),X, Y, L, H, X, Y, L, H );
			if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << BaseLimitName+LimitSuffix+limNum.GetText() << " not in Global Task List." << endl;

			PointsArrays[ipoint][0] = X;
			PointsArrays[ipoint][1] = Y;
			PointsArrays[ipoint][2] = L;
			PointsArrays[ipoint][3] = H;
			//cout << "X,Y,L,H = " << X << ", " << Y << ", " << L << ", " << H <<  endl;
		} // for

		int ipoint1=0; 
		int ipoint2=0;
		int i=0;
		for( i=0; i<N; i++)
		{
			if( XVal < PointsArrays[i][0] )// X value
				break;
		}
		if( i==0 )
		{
			ipoint1=0; ipoint2=1;
		}
		else if( i>=N )
		{
			ipoint1=N-2; ipoint2=N-1;
		}
		else
		{
			ipoint1=i-1; ipoint2=i;
		}
		//cout << "point 1, 2 = " << ipoint1 << ", " << ipoint2 << endl;

		// calculate Y, H, and L based on lines between point1 and point2
		double deltaX = PointsArrays[ipoint2][0]-PointsArrays[ipoint1][0]; // X2-X1
		double deltaY = PointsArrays[ipoint2][1]-PointsArrays[ipoint1][1]; // Y2-Y1
		double deltaL = PointsArrays[ipoint2][2]-PointsArrays[ipoint1][2]; // L2-L1
		double deltaH = PointsArrays[ipoint2][3]-PointsArrays[ipoint1][3]; // H2-H1
		double mH = deltaH/deltaX;
		double mL = deltaL/deltaX;
		double mY = deltaY/deltaX; 
		double bH = PointsArrays[ipoint1][3] - mH * PointsArrays[ipoint1][0]; // H1-mH*X1
		double bL = PointsArrays[ipoint1][2] - mL * PointsArrays[ipoint1][0]; // L1-mL*X1
		double bY = PointsArrays[ipoint1][1] - mY * PointsArrays[ipoint1][0]; // Y1-mY*X1

		HiLimit = mH * XVal + bH;
		LoLimit = mL * XVal + bL;
		Expected = mY * XVal + bY;

	} // if( N>=2 )

	DCV_TRACE_END("DCVBase::GetPWLTaskLimits")	
	return( rtnStatus );
} // GetPWLTaskLimits

//--------------------------------------------------------------------------------------------------------
bool DCVBase::Get2ConditionTaskLimits(    // will return true if found
									const UTL::StringS &Point1LimitName,   // Condition1 Limits
									const UTL::StringS &Point2LimitName,   // Condition2 Limits
									const UTL::FloatS &XVal,            // Get Limit at XVal 
									UTL::FloatS &Expected,              // Expected value
									UTL::FloatS &LoLimit,               // Low limit returned value
									UTL::FloatS &HiLimit,               // High limit returned value
									const UTL::FloatS &ExDef,           // Expect default value
									const UTL::FloatS &LoDef,           // Low default value
									const UTL::FloatS &HiDef) const     // High default value 
{
	DCV_TRACE_BEGIN("DCVBase::Get2ConditionTaskLimits")
	DCV_TRACE_STR(Point1LimitName)
	DCV_TRACE_STR(Point2LimitName)
	DCV_TRACE_VAR("XVal",XVal)

	bool rtnStatus = true;
	bool getStatus = false;
	Expected = ExDef;
	LoLimit = LoDef;
	HiLimit = HiDef;

	StringS InternalTaskName = GetInternalName();

	FloatS X1=0.0, Y1=0.0, L1=0.0, H1=0.0;
	FloatS X2=0.0, Y2=0.0, L2=0.0, H2=0.0;

	// get limits Y1, L1, H1 from Global Task List 
	rtnStatus &= getStatus = GetTaskLimits( Point1LimitName,X1,Y1,L1,H1, X1,Y1,L1,H1 );
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << Point1LimitName << " not in Global Task List." << endl;

	// get limits Y2, L2, H2 from Global Task List 
	rtnStatus &= getStatus = GetTaskLimits( Point2LimitName, X2,Y2,L2,H2, X2,Y2,L2,H2 );
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << Point2LimitName << " not in Global Task List." << endl;

	// calculate lines between point1 and point2
	double deltaX = X2-X1;
	double deltaY = Y2-Y1;
	double deltaL = L2-L1;
	double deltaH = H2-H1;
	double mH = deltaH/deltaX;
	double mL = deltaL/deltaX;
	double mY = deltaY/deltaX; 
	double bH = H1-mH*X1;
	double bL = L1-mL*X1;
	double bY = Y1-mY*X1;

	HiLimit = mH * XVal + bH;
	LoLimit = mL * XVal + bL;
	Expected = mY * XVal + bY;

	DCV_TRACE_END("DCVBase::Get2ConditionTaskLimits")
	return( rtnStatus );
}// Get2ConditionTaskLimits


//--------------------------------------------------------------------------------------------------------
bool DCVBase::GetLineTaskLimits(    // will return true if found
							const UTL::StringS &LimitName,      // Limits from Line Y = M*X + B. Expected = B
							const UTL::StringS &SlopeName,      // Line Slope (deltaY/deltaX)
							const UTL::FloatS &XVal,            // Get Limit at XVal 
							UTL::FloatS &Expected,              // Expected value
							UTL::FloatS &LoLimit,               // Low limit returned value
							UTL::FloatS &HiLimit,               // High limit returned value
							const UTL::FloatS &ExDef,           // Expect default value
							const UTL::FloatS &LoDef,           // Low default value
							const UTL::FloatS &HiDef) const     // High default value 
{
	DCV_TRACE_BEGIN("DCVBase::GetLineTaskLimits")
	DCV_TRACE_STR(LimitName)
	DCV_TRACE_STR(SlopeName)
	DCV_TRACE_VAR("XVal",XVal)

	bool rtnStatus = true;
	bool getStatus = false;
	Expected = ExDef;
	LoLimit = LoDef;
	HiLimit = HiDef;

	StringS InternalTaskName = GetInternalName();
	FloatS M=0.0, B=0.0, LTOL=0.0, HTOL=0.0;

	// get limits zero, ltol, htol from Global Task List 
	rtnStatus &= getStatus = GetTaskLimits( LimitName, B, LTOL, HTOL, B, LTOL, HTOL );
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << LimitName << " not in Global Task List." << endl;

	// get M parametter  from Global Task List
	rtnStatus &= getStatus = GetTaskParameter( SlopeName, M, M);
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << SlopeName << " not in Global Task List." << endl;

	Expected = M * XVal + B;
	LoLimit = Expected+LTOL;
	HiLimit = Expected+HTOL;

	DCV_TRACE_END("DCVBase::GetLineTaskLimits")
	return( rtnStatus );
} // GetLineTaskLimits


//--------------------------------------------------------------------------------------------------------
bool DCVBase::GetPolynomialTaskLimits(    // will return true if found
							const UTL::StringS &LimitName,      // Limits from Line Y = M2*X^2 + M1*X + B. Expected = B
							const UTL::StringS &M1Name,         // Line M1 * X 
							const UTL::StringS &M2Name,         // Line M2 * x^2 
							const UTL::FloatS &XVal,            // Get Limit at XVal 
							UTL::FloatS &Expected,              // Expected value
							UTL::FloatS &LoLimit,               // Low limit returned value
							UTL::FloatS &HiLimit,               // High limit returned value
							const UTL::FloatS &ExDef,           // Expect default value
							const UTL::FloatS &LoDef,           // Low default value
							const UTL::FloatS &HiDef) const     // High default value 
{
	DCV_TRACE_BEGIN("DCVBase::GetPolynomialTaskLimits")
	DCV_TRACE_STR(LimitName)
	DCV_TRACE_STR(M1Name)
	DCV_TRACE_STR(M2Name)
	DCV_TRACE_VAR("XVal",XVal)

	bool rtnStatus = true;
	bool getStatus = false;
	Expected = ExDef;
	LoLimit = LoDef;
	HiLimit = HiDef;

	StringS InternalTaskName = GetInternalName();
	FloatS M1=0.0, M2=0.0,  B=0.0, LTOL=0.0, HTOL=0.0;

	// get limits zero, ltol, htol from Global Task List 
	rtnStatus &= getStatus = GetTaskLimits( LimitName, B, LTOL, HTOL, B, LTOL, HTOL );
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << LimitName << " not in Global Task List." << endl;

	// get M parametter  from Global Task List
	rtnStatus &= getStatus = GetTaskParameter( M1Name, M1, M1);
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << M1Name << " not in Global Task List." << endl;

	// get M parametter  from Global Task List
	rtnStatus &= getStatus = GetTaskParameter( M2Name, M2, M2);
	if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << M2Name << " not in Global Task List." << endl;

	Expected = M1*XVal + M2*XVal*XVal + B;
	LoLimit = Expected+LTOL;
	HiLimit = Expected+HTOL;

	DCV_TRACE_END("DCVBase::GetPolynomialTaskLimits")
	return( rtnStatus );
} // GetPolynomialTaskLimits

//--------------------------------------------------------------------------------------------------------
bool DCVBase::GetPolynomialTaskLimits(    // will return true if found
							const UTL::StringS &LimitName,      // Limits from Line Y = M3*X^3 M2*X^2 + M1*X + B. Expected = B
							const UTL::StringS &M1Name,         // Line M1 * X 
							const UTL::StringS &M2Name,         // Line M2 * x^2 
							const UTL::StringS &M3Name,         // Line M3 * x^3
							const UTL::FloatS &XVal,            // Get Limit at XVal 
							UTL::FloatS &Expected,              // Expected value
							UTL::FloatS &LoLimit,               // Low limit returned value
							UTL::FloatS &HiLimit,               // High limit returned value
							const UTL::FloatS &ExDef,           // Expect default value
							const UTL::FloatS &LoDef,           // Low default value
							const UTL::FloatS &HiDef) const     // High default value 
{
	DCV_TRACE_BEGIN("DCVBase::GetPolynomialTaskLimits")
	DCV_TRACE_STR(LimitName)
	DCV_TRACE_STR(M1Name)
	DCV_TRACE_STR(M2Name)
	DCV_TRACE_STR(M3Name)
	DCV_TRACE_VAR("XVal",XVal)

	bool rtnStatus = true;
	bool getStatus = false;
	Expected = ExDef;
	LoLimit = LoDef;
	HiLimit = HiDef;

			FloatS M1=0.0, M2=0.0, M3=0.0, B=0.0, LTOL=0.0, HTOL=0.0;
			StringS InternalTaskName = this->GetInternalName();

			// get limits zero, ltol, htol from Global Task List 
			rtnStatus &= getStatus = GetTaskLimits( LimitName, B, LTOL, HTOL , B, LTOL, HTOL);
			if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << LimitName << " not in Global Task List." << endl;

			// get M parametter  from Global Task List
			rtnStatus &= getStatus = GetTaskParameter( M1Name, M1, M1);
			if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << M1Name << " not in Global Task List." << endl;

			// get M parametter  from Global Task List
			rtnStatus &= getStatus = GetTaskParameter( M2Name, M2, M2);
			if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << M2Name << " not in Global Task List." << endl;

			// get M parametter  from Global Task List
			rtnStatus &= getStatus = GetTaskParameter( M3Name, M3, M3);
			if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << M3Name << " not in Global Task List." << endl;
		
			Expected = M1*XVal + M2*XVal*XVal + M3*XVal*XVal*XVal + B;
			LoLimit = Expected+LTOL;
			HiLimit = Expected+HTOL;

	DCV_TRACE_END("DCVBase::GetPolynomialTaskLimits")
	return( rtnStatus );
} // GetPolynomialTaskLimits



//--------------------------------------------------------------------------------------------------------
unsigned int DCVBase::GetDlogTestID(
									unsigned int multiplyby100M,
									unsigned int multiplyby10M,
									unsigned int multiplyby1M,
									unsigned int multiplyby100K,
									unsigned int multiplyby10K,
									unsigned int multiplyby1K,
									unsigned int multiplyby100,
									unsigned int multiplyby10,
									unsigned int multiplyby1
								   )
{
    DCV_TRACE_BEGIN("DCVBase::GetDlogTestID")

    unsigned int rtnUInt = 100000000*multiplyby100M + 10000000*multiplyby10M +1000000*multiplyby1M + 100000*multiplyby100K + 10000*multiplyby10K + 1000*multiplyby1K + 100*multiplyby100 + 10*multiplyby10 + multiplyby1;

    DCV_TRACE_END("DCVBase::GetDlogTestID")
	return( rtnUInt );

} // GetDlogTestID


