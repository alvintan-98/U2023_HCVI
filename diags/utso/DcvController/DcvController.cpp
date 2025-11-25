/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "TestProg.hxx"                // for current_test_program
#include "DCVBase.h"

#include "diagSummary.hxx"             // for DCV::DiagSummaryReport::
#include "DcvDlogControl.h"            // for DcvDlogControl

#if !defined(SYSTEM_DIAG_H)
#include "SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#endif

using namespace UTL;
using namespace DCV;

namespace /*static*/ {

	// SPR133090
	// This is DcvController, therefore it is Bridge mode (Optool).
	// In bridge mode, the diag name = the ".una" name,
	// which does not change until the program is unloaded (= process exit).
	const std::string &GetDiagName()
	{
		static std::string progPath("");
		if (progPath.empty()) {
			progPath = current_test_program->GetProgName();
		}
		return progPath;
	};


}; // end namespace /*static*/

class DcvController : public DCVBase
{
public:
	DcvController()
	{
		const char *taskname = "DcvController";
		if( DCVTrace ) printf("Executing %s::Constructor()\n", taskname);
	}
	~DcvController()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::Destructor()\n", taskname);
	}

private:
    virtual void InitParams()
    {
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::InitParams()\n", taskname);
    }

    virtual void TaskSetup()
    {
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::TaskSetup()\n", taskname);
    }

    virtual void DCVTaskExecute()
	{
		// This should never be executed.
		printf("Error: Executing DcvController::DCVTaskExecute() is invalid\n");
	}

// The parameter is commented out to avoid compiler warnings re: unused args.
	virtual void TaskCleanup(bool /*is_reset*/)
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::TaskCleanup()\n", taskname);
	}

	virtual void UpdateCharParams()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::UpdateCharParams()\n", taskname);
	}

protected:
	static bool printedFromEndFlow;
	static bool printedStartSummary;

}; // end DcvController

bool DcvController::printedFromEndFlow = false;
bool DcvController::printedStartSummary = false;

class DcvInitFlow : public DcvController
{
    virtual void DCVTaskExecute()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::DCVTaskExecute()\n", taskname);

		DcvDlogControl::SetCallback_GetDiagName(GetDiagName);

		// Print the large "DCV Begin" banner (uses the DiagName, above)
		DcvDlogControl::StartOfTest(GetDiagName());
		printedStartSummary = true;
		printedFromEndFlow  = false;

		// Do not clear the optool history in DcvInitFlow
		// Clear the leftover history status for the optool diagpanel
		// DiagState rslt = DiagUntested;
		// DcvDlogControl::setLogFiles(rslt);
	}
}; // end class DcvInitFlow

class DcvStartFlow : public DcvController
{
    virtual void DCVTaskExecute()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::DCVTaskExecute()\n", taskname);

		if (!printedStartSummary) {
			DcvDlogControl::StartOfTest("DcvStartFlow");
		}
	}
};

class DcvEndFlow : public DcvController
{
    virtual void DCVTaskExecute()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::DCVTaskExecute()\n", taskname);

		// Store the history status for the optool diagpanel
		DiagState rslt = DiagSummaryReport::create()->getProgramState();
		const char* progPathName = current_test_program->GetDir();
		DcvDlogControl::setLogFiles(rslt, progPathName);

		// Print the EndOfTest summary and send PDB results
		DcvDlogControl::EndOfTest();
		printedFromEndFlow = true;

		// Convert the overall ProgramState into DCVBase member variables
		// which control the task result for this task:
		switch (rslt) {
		  case DiagNotRun:
		  case DiagUntested:
		  case DiagAborted:
			// DiagNotRun, DiagUntested, abd DiagAborted connect to FailBin:10 here,
			// but the bin number will be overridden to ResetBin:0 in DcvPowerDown (see below)
		  case DiagFail:
			TaskPass = false; // Port 1 connects to FailBin:10
			break;
		  case DiagPass:
		  case DiagNotApplicable:
			// Do nothing; Pass is the default 
			break;            // Port 0 connects to PassBin:1
		}
	}
};

class DcvPowerDown : public DcvController
{
    virtual void DCVTaskExecute()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::DCVTaskExecute()\n", taskname);

		// Print the summary
  
		if ( !printedFromEndFlow)
		{
			// Preserve the status from the previous run.
			// (do not set the history status file to Halted)

			// Print the EndOfTest summary
			DcvDlogControl::EndOfTest();
		}
		printedStartSummary = false;
		printedFromEndFlow  = false;

		// Select the output port for the flowtool "PowerDown" node
		DiagState rslt = DiagSummaryReport::create()->getProgramState();
		switch (rslt) {
		  case DiagNotRun:
		  case DiagUntested:
		  case DiagAborted:
			// Port 1 is the Fail port: it connects to ResetBin:10
			TaskPass = false;
			break;
		  case DiagPass:
		  case DiagNotApplicable:
		  case DiagFail:
			// Port 0 is not connected (bin was already set in EndFlow)
			break;
		}

	}
};

class DcvUnloadFlow : public DcvController
{
    virtual void DCVTaskExecute()
	{
		const char *taskname = GetInternalName();
		if( DCVTrace ) printf("Executing %s::DCVTaskExecute()\n", taskname);
		DcvDlogControl::ExecEnd();

		const utl_IPinML taskInventoryIPinML = GetTaskConfiguredPins();
		PinML pins = convertIPinML_to_PinML(taskInventoryIPinML);
		UTL_SYSTEMDIAG::CleanupDcvTask(
                   NULL, NULL, UTL_SYSTEMDIAG::GetHwType(), pins);
	}
};

UDSTASK_CLASS(DcvController)

UDSTASK_CLASS(DcvInitFlow)

UDSTASK_CLASS(DcvStartFlow)

UDSTASK_CLASS(DcvEndFlow)

UDSTASK_CLASS(DcvPowerDown)

UDSTASK_CLASS(DcvUnloadFlow)

