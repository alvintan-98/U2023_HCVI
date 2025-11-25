
#include <string>

// Add here all your taskXXX.h - derrived .h files
// #include "taskNextTask.h"
// #include "taskOtherTask.h"
// etc...

#include "taskDps16Diag.h"
#include "CSCVersionDiags.h"

#include <map>
#include "dmd_task_map.h"

using namespace std;

//////////////////////////////////////////////////////////////////////////////
//   Replace "YYY" with a human-friendly name for your shared object module.
//   It would be displayerd to the User in GUI to identify this module.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "Dps16DiagLib";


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


// This version of 'OnLibraryLoad' is for use in Unison diags.
extern "C" bool OnLibraryLoadUnison(p_taskMap p_taskList)
{
    // p_taskList is used in the definition of ADDTASK macros

    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagVerifyADCWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagForceVoltageWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagCurrentMeasureWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagCurrentLimitWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagGangMode_4AWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagGangMode_8AWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagGangMode_16AWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagSiteCtrlWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagMemTestWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiagContinuityWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiagIddqWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiag2AWrapper);
    #if 0 // SPR 128327
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiag2ALoopWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiag2ALoopHiWrapper);
    #endif
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiagGangMode4AWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiagGangMode8AWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiagGangMode16AWrapper);
    #if 0 // SPR 128327
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiag32ALoopMaxWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiag32ALoopWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsCpDiagTrWrapper);
    #endif
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagReadFPGAWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDutIoTestWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCDpsDiagCleanUpWrapper);

    // Created tasks would be deleted before unloading the module
    // Do not call RegisterTask() here.

    ADDTASK(CSC::Diag::Dps16::CSCCalEEPRomStoreWrapper);
    ADDTASK(CSC::Diag::Dps16::CSCCalEEPRomRestoreWrapper);
    return true;
}

// This version of 'OnLibraryUnload' is for use in Unison diags.
extern "C" bool OnLibraryUnloadUnison()
{
   //p_taskList will be freed in SYSTEM_PR_DCV_DMD_TASK_DMD::closeLibrary function 
   return true;
}
