
#include <string>

#include "CSCHDVIDiags.h"
#include "CSCVersionDiags.h"
#include "CSCHDVIDiagSRam.h"
#include "CSCHDVIFlash.h"
#include "CSCHDVIDiagCommunication.h"
#include "CSCHDVIDIAGVISWaveform.h"
#include "CSCHDVIDIAGPASWaveform.h"
#include "CSCHDVIUse_Cal_Sets.h"
#include "CSCHDVISpan_Check.h"
#include "CSCHDVIGang_check.h"
#include "CSCHDVICheck_Gang_Relay.h"
#include "CSCHDVIDiagReset.h"
#include "CSCHDVIVerifyIFVM.h"
#include "CSCHDVIVerifyVFIM.h"
#include "CSCHDVIVerifyIFIM.h"
#include "CSCHDVIVerifyVFVM.h"
#include "CSCHDVIVerifyResource.h"
#include "CSCHDVIVerifyVClamps.h"
#include "CSCHDVIVerifyIClamps.h"
#include "CSCHDVIVerifyPAS.h"
#include "CSCHDVIDiagCalResistors.h"
#include "CSCHDVIDiagVISCaptureMemory.h"
#include "CSCHDVIDiagEventCheck.h"
#include "CSCHDVIDiagAlarmCheck.h"
#include "CSCHDVIDIAGADC.h"
#include "CSCHDVIDiagDacCor.h"
#include "CSCHDVIDiagRelayMatrix.h"
#include "CSCHDVILeakage.h"
#include "CSCHDVIDifferential.h"
#include "CSCHDVIDiagShadows.h"
#include "CSCHDVIVerifyVMDiff.h"
#include "CSCHDVIDiagDMM3458A.h"
#include "CSCHDVIPASBaseline.h"
#include "CSCHDVIDiagDutIO.h"
#include "CSCHDVICleanUp.h"
#include "CSCHDVISROutCheck.h"
#include "CSCHDVIScreenDACOffset.h"
#include "CSCHDVIDiagTestDIB.h"
#include "CSCHDVIDiagContinuityTest.h"
#include "dmd_task_map.h"

using namespace std;

//////////////////////////////////////////////////////////////////////////////
//   Replace "YYY" with a human-friendly name for your shared object module.
//   It would be displayerd to the User in GUI to identify this module.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "HDVIDiagLib";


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

// String-ify the task name, create a new istance of the class, then pass
// both of those as args to AddTask.


#define ADDTASK(task) AddTaskUnison(#task, (new task), p_taskList)

bool AddTaskUnison(const char *taskName, CTaskBase *task, p_taskMap p_taskList)
{
	if((taskName == 0) || (task == 0) || (p_taskList == 0))
	{
                return false;
        }

	// This inserts a task instance (pointer) int the STL map, with the task
	// name string as the key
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


// This version of 'OnLibraryLoad' is for use in Unison diags
extern "C" bool OnLibraryLoadUnison(p_taskMap p_taskList)
{
    // p_taskList is used in the definition of ADDTASK macros

    // Communication Diagnostics    
    ADDTASK(HDVIDiagRecordTemperature);
    ADDTASK(HDVIDiagCharacterizeTemperature);
    ADDTASK(HDVIDiagCheckLocalBus);
    ADDTASK(HDVIDiagCheckHighspeedBus);
    ADDTASK(HDVIDiagCheckJupiter);
    ADDTASK(HDVIDiagCheckPAS);
    
// SRAM / FLASH Diagnostics
    ADDTASK(HDVIDiagSRAM);
    ADDTASK(Flash_Diagnostics);
    
// Reset Diagnostics
    ADDTASK(HDVIDiagPowerupReset);
    ADDTASK(HDVIDiagSoftwareReset);
    
// IC FPGA Functionality
    ADDTASK(Group_Site_Diagnostics);
    ADDTASK(Cal_Usage_Diagnostics);
    ADDTASK(Event_Check_Diagnostics);
    ADDTASK(Alarm_Check_Diagnostics);
    ADDTASK(HDVIDiagVISCaptureMemory);
    ADDTASK(HDVIDiagVISWaveform);
    ADDTASK(HDVIDiagPASWaveform);
    ADDTASK(HDVIDiagDacCor);

// SPR 138338 - DUT I/O test
    ADDTASK(CSCHDVIDiagDutIO);

// Manufacturing Loadboard Test
    ADDTASK(CSCHDVIDiagTestDIB);
    ADDTASK(CSCHDVIDiagContinuityTest);

// ADC Checking
    ADDTASK(HDVIDiagADC);
    ADDTASK(Span_Check_Diagnostics);
    
// Relay checking    
    ADDTASK(Check_Gang_Relay);
    ADDTASK(HDVIDiagVISRelayMatrix);

// Quickcheck
    ADDTASK(HDVIDiagCalResistor);
    ADDTASK(HDVIDiagDMM3458A);
    ADDTASK(CSCHDVIVerifyIFVM_QuickCheck);
    ADDTASK(CSCHDVIVerifyVFIM_QuickCheck);
    ADDTASK(CSCHDVIVerifyVClamps_QuickCheck);
    ADDTASK(CSCHDVIVerifyIClamps_QuickCheck);
    ADDTASK(CSCHDVIVerifyPAS_QuickCheck);
    ADDTASK(CSCHDVIScreenDACOffset);

// Verification     
    ADDTASK(CSCHDVIVerifyIFVM);
    ADDTASK(CSCHDVIVerifyVFIM);
    ADDTASK(CSCHDVIVerifyIFIM);
    ADDTASK(CSCHDVIVerifyVFVM);
    ADDTASK(CSCHDVIVerifyResource);
    ADDTASK(CSCHDVIVerifyVMDiff);
    ADDTASK(CSCHDVIVerifyPAS);
    ADDTASK(CSCHDVIVerifyVClamps);   
    ADDTASK(CSCHDVIVerifyIClamps);   
    ADDTASK(Gang_Check_Diagnostics);
    
    // Created tasks would be deleted before unloading the module
    // Do not call RegisterTask() here.
    ADDTASK(CSCHDVILeakage);
    ADDTASK(CSCHDVIDifferential);
    
    // inhouse
    ADDTASK(HDVIDiagShadows);
	ADDTASK(CheckPASBaseline);
    ADDTASK(CSCHDVISROutCheck);

    // cleanup
    ADDTASK(CSCHDVICleanUp);
		//ADDTASK(CSHDVIRestoreCalibrationData);
		//ADDTASK(CSHDVIStoreCalibrationData);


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
