
#include <string>

// Add here all your taskXXX.h - derrived .h files
// #include "taskNextTask.h"
// #include "taskOtherTask.h"
// etc...

#include "taskDpin96Diag.h"

#include "CPmuRelayLeakageTest.h"
#include <sstream>
#include "CPmuBusLeakageTest.h"
#include "CPEdieTest.h"

#include "CSCMCDramDiag2.h"
#include "CSCVersionDiags.h"
#include "map"
#include "CSCMeasurePETemperature.h"
#include "CSCOmniPmuVerCal.h"
#include "CSCDtsVernierCalVerify.h"
#include "CSCDtsVernierCal.h"
#include "CSCDtsMeasureC2CSkew.h"
#include "CSCCompPulseACCal.h"
#include "CSCScanReflectedWave.h"
#include "CSCVaryEOWidth.h"
#include "CSCDrvCmpThruEvenOddLB.h"
#include "CSCDtsVernierLinearityError.h"
#include "Dpin96BiFifoTest.h"
#include "CSCDpin96DiagBpDMA64.h"
#include "CSCDpin96ConCurrCounter.h"
#include "CSCAcCalDefault2Eeprom.h"
#include "CSCDTSDriveDeSkew.h"
#include "CSCDTSCompareDeSkew.h"
#include "CSCDcmApgConcurrent.h"
#include "CrashSMC.h"
#include "CSCDtsTdrTrial.h"
#include "CSCTempBaseline.h"
#include "CSCFixtureCal.h"
#include "CSCCompareModeDeskew.h"
#include "CSCDTSDrvCmpDeskew.h"
#include "CSCADCControllerDiag.h"
#include "CSCDeskewValidation.h"
#include "CSCLogCalRam.h"
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include <fstream>                      // ofstream, ifsream
#include "CDCPpmuCalMI_ls.h"
#include "dmd_task_map.h"
#include "CSCIncidentEdgeCal.h"
#include "CPmuHVLeakageTest.h"


//   It would be displayerd to the User in GUI to identify this module.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "Dpin96DiagLib";


//////////////////////////////////////////////////////////////////////////////
//   Put here the version of your Module. There possible, that Diag.Controller
//   would allow the User to user different versions of the same module
//   (i.e. with different implementations of the same tasks) and would
//   allow the User to choose which one to load. The version you supply
//   would be shown to the User to make his choice.
//   This would also help to choose the latest version among the same files.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibVersion = BASELINE;

// String-ify the task name, create a new instance of the class, then pass
// both of those as args to AddTask.
#define ADDTASK(task)  AddTaskUnison( #task, (new task), p_taskList)
#define ADDTASKWITHPARAM(task,param)  AddTaskUnison( #task#param, (new task(param)), p_taskList)
#define ADDTASKWITH3PARAMS(task,param,param1,param2) AddTaskUnison( #task#param, (new task(param1,param2)), p_taskList)
bool AddTaskUnison(const char *taskName, CTaskBase *task, p_taskMap p_taskList)
{
   if ((taskName == 0) || (task == 0) || (p_taskList == 0)) {
      return false;
   }

   // This inserts a task instance (pointer) into the STL map, with the task
   // name string as the key.
   (*p_taskList)[taskName] = task;

   return true;

}

/////////////////////////////////////////////////////////////////////////////////
// OnLibraryLoad() function is called during the initializing when the module is loaded
// Add all declared tasks here
// During further initialization RegisterTask() would be called
// for each registered task
//////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////
// OnLibraryUnload() function is called when the module is going to be unloaded,
// but before all tasks are deleted. (Do not delete the tasks, they
// will be deleted right after OnLibraryUnload() returns.
// Use it to make any data Clean Up if you need to.
///////////////////////////////////////////////////////////////////////////////////

#if 0
void OnLibraryUnload()
{
	// Tasks created in OnLibraryLoad() still exist at this point.
	// Do not delete them here. They would be deleted after this function.

	// TODO: Do any data clean up here
}
#endif // UNUSED_CODE

// This version of 'OnLibraryLoad' is for use in Unison diags.
extern "C" bool OnLibraryLoadUnison(p_taskMap p_taskList)
{
	// p_taskList is used in the definition of ADDTASK macros

	ADDTASK(CSCDcComparatorPretestWrapper);
	ADDTASK(CSCDcDriverPretestWrapper);
	ADDTASK(CSCDcFV16PretestWrapper);
	ADDTASK(CSCDcClampPretestWrapper);
	ADDTASK(CSCDcMVPretestWrapper);
	ADDTASK(CSCDcFIPretestWrapper);
	ADDTASK(CSCDcMIPretestWrapper);
	ADDTASK(CSCDcCompMIPretestWrapper);
	ADDTASK(CSCDispCorValWrapper);
	ADDTASK(CSCDispErrorsWrapper);
	ADDTASK(CSCDispOverallWrapper);
	ADDTASK(CSCDumpCalConstWrapper);
	ADDTASK(CSCDispErrorsPerChanWrapper);
	ADDTASK(CSCDispErrorsPerCalWrapper);
	ADDTASK(CSCDispLimitsWrapper);
	ADDTASK(CSCDacCalWrapper);

	//*****************************************

	ADDTASK(CSCDumpDP96BoardVersionsWrapper);
    ADDTASK(CSCCaldiagInitWrapper);
    ADDTASK(CSCMCDramDiag2);
    ADDTASK(CSCDMMcheckWrapper);

    ADDTASK(CSCDriverRefDiagWrapper);
    ADDTASK(CSCCompareRefDiagWrapper);
    ADDTASK(CSCDriverDisableWrapper);
    ADDTASK(CSCAdcDiagWrapper);
    ADDTASK(CSCAdcDiagAbridgedWrapper);
    ADDTASK(CSCBaseRegTestWrapper);
    ADDTASK(CSCRegWriteStressWrapper);
    ADDTASK(CSCPateRegTestWrapper);
    ADDTASK(CSCPmuFIMIWrapper);
    ADDTASK(CSCPmuFVMVWrapper);
    ADDTASK(CSCPmuClampWrapper);
    ADDTASK(CSCCheckBIWrapper);
    ADDTASK(CSCPeTempWrapper);
    ADDTASK(CSCHiSpeedCmpWrapper);
    ADDTASK(CSCPmuRelayLeakageTest);
    ADDTASK(CSCPmuBusLeakageTest);
    ADDTASK(CSCPEdieTest);
    ADDTASK(CSCCheckTriggerWrapper);
    ADDTASK(CSCCheckTriggerFromDibuWrapper);
    ADDTASK(CSCMcDramWrapper);
    ADDTASK(CSCMcDramWalk1Wrapper);
    ADDTASK(CSCMcDramCaptureWalk1Wrapper);
    ADDTASK(CSCMcDramStressWrapper);
    ADDTASK(CSCMcDramStressCaptureWrapper);
    ADDTASK(CSCMcDMALoadWrapper);
    ADDTASK(CSCMcDMALoadStressWrapper);
    ADDTASK(CSCMcParallelLoadWrapper);
    ADDTASK(CSCMcScanLoadWrapper);
    ADDTASK(CSCMcPatternBurstWrapper);
    ADDTASK(CSCDcmDeserWrapper);
    ADDTASK(CSCScanPatternWrapper);
    ADDTASK(CSCScanStressWrapper);
    ADDTASK(CSCCeTestWrapper);
    ADDTASK(CSCMcBitWalkWrapper);
    ADDTASK(CSCMcRepeatWrapper);
    ADDTASK(CSCMcProgressiveRepeatWrapper);
    ADDTASK(CSCMcLoopWrapper);
    ADDTASK(CSCMcLoopBoundaryWrapper);
    ADDTASK(CSCMcMultiPeriodWrapper);
    ADDTASK(CSCMcFailLastVecWrapper);
    ADDTASK(CSCMcFailPerChannelWrapper);
    ADDTASK(CSCMcCaptureFailWrapper);
    //ADDTASK(CSCDcmTransferTestWrapper);
    ADDTASK(CSCDcmScramblerTestWrapper);
    ADDTASK(CSCACDiagWrapper);
    ADDTASK(CSCACCharWrapper);
    ADDTASK(CSCVMCSequencerWrapper);
    ADDTASK(CSCMcExpandedPeriodBitsTestWrapper);
    ADDTASK(CSCChkRegmOmniWrapper);
    ADDTASK(CSCChkRegmMcWrapper);
    ADDTASK(CSCACDoublePulseWrapper);
    ADDTASK(CSCDcDriverLeakageWrapper);
    ADDTASK(CSCDcDriverLeakageLooseWrapper);
    ADDTASK(CSCDcDriverLeakageInternalWrapper);
    ADDTASK(CSCPmuHVLeakageWrapper);
    ADDTASK(CSCChkPgBracSfWrapper);
    ADDTASK(CSCChkPgBracScfWrapper);

    ADDTASK(CSC::Diag::CSCDynamicFormatLogic);
    ADDTASK(CSC::Diag::CSCBasicOmni);
    ADDTASK(CSC::Diag::CSCLogGateDelays);
    ADDTASK(CSC::Diag::CSCLogTincidentDiff);
    ADDTASK(CSC::Diag::CSCTestTimer3);
    ADDTASK(CSC::Diag::CSCMeasurePETemperature);
    ADDTASK(CSC::Diag::CSCOmniPmuVerCal);
    ADDTASK(CSC::Diag::CSCDtsVernierCalVerify);
    ADDTASK(CSC::Diag::CSCDtsVernierCal);
    ADDTASK(CSC::Diag::CSCADCControllerDiag);
    ADDTASK(CSC::Diag::CSCDtsMeasureC2CSkew);
    ADDTASK(CSC::Diag::CSCCompPulseACCal);
    ADDTASK(CSC::Diag::CSCScanReflectedWave);
    ADDTASKWITH3PARAMS(CSC::Diag::CSCVaryEOWidth,1,1, true); // Single Active Comparator (Shmoo)
    ADDTASKWITH3PARAMS(CSC::Diag::CSCVaryEOWidth,2,2, true); // both comparators active 
    ADDTASKWITH3PARAMS(CSC::Diag::CSCVaryEOWidth,3,1, false); // Vary Termination Voltage
    ADDTASK(CSC::Diag::CSCDrvCmpThruEvenOddLB);
    ADDTASK(CSC::Diag::CSCDtsVernierLinearityError);
    ADDTASK(CSC::Diag::CSCAcCalDefault2Eeprom);
    ADDTASK(CSC::Diag::CSCDcmApgConcurrent);

    ADDTASK(CSCPmuVForceMeasureWrapper);
    ADDTASK(CSCICVPRAMexMemTestWrapper);
    ADDTASK(CSCSlewRateWrapper);
    ADDTASK(CSCEnableDriversWrapper);

    ADDTASK(CSCDumpAcCalWrapper);
    ADDTASK(CSCAcContinuityWrapper);
    ADDTASK(CSCVernierCalWrapper);
    ADDTASK(CSCMultiPinVernierCalWrapper);
    ADDTASK(CSCMultiBoardAcWrapper);
    ADDTASK(CSCDpinTestWrapper);


    ADDTASK(CSCACMimiCalWrapper);

    ADDTASK(CSCMcTightPatternBurstWrapper);

    ADDTASK(CSCACVernierFuncWrapper);

    ADDTASK (CSCVmcVecMemoryFillWrapper);
    ADDTASK (CSCVmcVecMemoryShiftAndFillWrapper);
    ADDTASK (CSCVmcVecMemoryFpgaMemoryTestWrapper);
    ADDTASK (CSCVmcVecMemoryInsertWrapper);
    ADDTASK (CSCVmcVecMemoryDeleteWrapper);
    ADDTASK (CSCDcmMemoryFillWrapper);
    ADDTASK (CSCDcmMemoryShiftAndFillWrapper);
    ADDTASK (CSCDcmFpgaMemoryTestWrapper);
    ADDTASK (CSCDramCheckUpWrapper);
    ADDTASK (CSCDcmCheckUpWrapper);

    ADDTASK (CSC::Diag::Dpin96SlowBiFiFoTestWrapper);
    ADDTASK (CSC::Diag::Dpin96BiFiFoCreditBasedTestWrapper);
    ADDTASK (CSC::Diag::Dpin96FastBiFiFoTestWrapper);
    ADDTASK (CSC::Diag::Dpin96BiFiFoCredetBasedWithDelayTestWrapper);
    ADDTASK (CSCC2CWideWrapper);
    ADDTASK (CSCC2CWideCompareWrapper);
    ADDTASK (CSCSlot2SlotCalWrapper);
    ADDTASK (CSC::Diag::Dpin96::CSCIncidentEdgeCal);
    ADDTASK (CSC::Diag::Dpin96::CSCDpin96DiagBpDMA64 );
    ADDTASK (CSC::Diag::Dpin96SerialDeviceStatTest);
    ADDTASK (CSC::Diag::Dpin96::CSCDpin96DCMXferDiag);
    ADDTASK (CSC::Diag::Dpin96::CSCDpin96ConCurrCounter);
    ADDTASK (CSC::Diag::Dpin96::CSCDTSDriveDeSkew);
    ADDTASK (CSC::Diag::Dpin96::CSCDTSCompareDeSkew);
    ADDTASK (CSC::Diag::Dpin96::CrashSMC);
    ADDTASK (CSC::Diag::Dpin96::CSCDtsTdrTrial);
    ADDTASK (CSC::Diag::Dpin96::CSCCompareModeDeskew);
    ADDTASK (CSC::Diag::Dpin96::CSCDTSDrvCmpDeskew);
    ADDTASKWITHPARAM(CSC::Diag::Dpin96::CSCDeskewValidation,1);
    ADDTASKWITHPARAM(CSC::Diag::Dpin96::CSCDeskewValidation,2);
    ADDTASK (CSC::Diag::Dpin96::CSCLogCalRam);

    ADDTASK(CSC::Diag::TempBaseline::CSCTempBaseline);
    ADDTASK(CSC::Diag::FixtureCal::CSCFixtureCal);

    ADDTASK(CSCNvmMirror );
    ADDTASK(CSCNvmGetMirror );
    ADDTASK(CSCCreateDeskewFileWrapper);
    ADDTASK(CSCDutIoWrapper);
    ADDTASK(CSCCalDumpWrapper);
    ADDTASK(CSCCleanUpWrapper);
    ADDTASK(CSCScanRWaveWrapper);
    ADDTASK(CSCCalEEPRomStoreWrapper);
    ADDTASK(CSCCalEEPRomRestoreWrapper);
	// Created tasks would be deleted before unloading the module
   // Do not call RegisterTask() here.

	return true;
}

// This version of 'OnLibraryUnload' is for use in Unison diags.
extern "C" bool OnLibraryUnloadUnison()
{
   //p_taskList will be freed in SYSTEM_PR_DCV_DMD_TASK_DMD::closeLibrary function 
   return true;
}
