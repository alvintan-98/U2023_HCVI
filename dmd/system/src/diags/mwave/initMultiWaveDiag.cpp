#include <string>

#include "taskMultiWaveDiag.h"
#include "taskMultiWaveDCDiag.h"
//#include "taskMultiWaveCalibrationDiag.h"

#include "CSCVersionDiags.h"

#include <map>
#include "dmd_task_map.h"

using namespace std;


const char* dcexport_szLibName = "MultiWaveDiagLib";
const char* dcexport_szLibVersion = BASELINE;

// String-ify the task name, create a new instance of the class, then pass
// both of those as args to AddTask.
#define ADDTASK(task)  AddTaskUnison( #task, (new task), p_taskList)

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


// This version of 'OnLibraryLoad' is for use in Unison diags.
extern "C" bool OnLibraryLoadUnison(p_taskMap p_taskList)
{
	// p_taskList is used in the definition of ADDTASK macros

   	ADDTASK(MultiWaveTestVersion);
	ADDTASK(MultiWaveTestSupply);
	ADDTASK(MultiWaveTestFaultSupply);

	ADDTASK(MultiWaveSRAMTest);

	
	ADDTASK(MultiWaveTempSensor); //tested - 2 commented function ks***

	ADDTASK(MultiWaveEEPROMTest);
	
	ADDTASK(MultiWaveClockLockingTest);
	ADDTASK(MultiWavePMUNormalTest);
	
	ADDTASK(MultiWaveDCLFAwgBaselineTest);
	ADDTASK(MultiWaveDCHFAwgBaselineTest);
	
	ADDTASK(MultiWaveDCLFAwgTest);
	ADDTASK(MultiWaveDCHFAwgTest);
	
	ADDTASK(MultiWaveDCLFAdcTest);
	ADDTASK(MultiWaveDCHFAdcTest);

	ADDTASK(MultiWaveAC_HFTest);
	ADDTASK(MultiWaveAC_LFTest);

	ADDTASK(MultiWaveReadKGrade);
	ADDTASK(MultiWaveSetKGrade);
	ADDTASK(MultiWaveClearKGrade);


	ADDTASK(MultiWaveAC_LF_ArbTest);
    ADDTASK(MultiWaveAC_HF_ArbTest);

	ADDTASK(MultiWaveAC_LF_AWG_filterTest);
	ADDTASK(MultiWaveAC_HF_AWG_filterTest);
        
    ADDTASK(MultiWaveDCHFAdcDriftTest);
    ADDTASK(MultiWaveDCLFAdcDriftTest);

    ADDTASK(MultiWaveLF_AWG_triggerTest);
    ADDTASK(MultiWaveHF_AWG_triggerTest);
    ADDTASK(MultiWaveLF_ADC_triggerTest);

    ADDTASK(MultiWaveDCHFAdcImpTest);

    ADDTASK(MultiWaveAC_HF_SquareTest);
	   
    ADDTASK(MultiWaveTestBlockXfer);

    ADDTASK(MultiWaveTestDutIO);
    ADDTASK(MultiWaveCleanUp);

    ADDTASK(MultiWaveCalEEPromResetToZero);

    ADDTASK(MultiWaveCalEEPRomStoreWrapper);
    ADDTASK(MultiWaveCalEEPRomRestoreWrapper);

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
