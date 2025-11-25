
#include <string>

// Add here all your taskXXX.h - derrived .h files
// #include "taskNextTask.h"
// #include "taskOtherTask.h"
// etc...

#include "taskDpin96Cal.h"
#include "CSCVersionDiags.h"
#include "CSCPathResistanceCal.h"
#include <sstream>                      // ostringstream
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include <fstream>                      // ofstream, ifsream
#include "dmd_task_map.h"

using namespace std;

//////////////////////////////////////////////////////////////////////////////
//   Replace "YYY" with a human-friendly name for your shared object module.
//   It would be displayerd to the User in GUI to identify this module.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "Dpin96CalLib";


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


/////////////////////////////////////////////////////////////////////////////////
// OnLibraryLoad() function is called during the initializing when the module is loaded
// Add all declared tasks here
// During further initialization RegisterTask() would be called
// for each registered task
//////////////////////////////////////////////////////////////////////////////////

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

	ADDTASK(CSCPipeCalWrapper);
	ADDTASK(CSCPipeVerWrapper);
    ADDTASK(CSCInitCalFilesWrapper);
    ADDTASK(CSCExtDcCalWrapper);
    ADDTASK(CSCExtDcVerifyWrapper);
    ADDTASK(CSCDcGndLevelCalWrapper);
    ADDTASK(CSCDcComparatorCalWrapper);
    ADDTASK(CSCDcComparatorVerifyWrapper);
    ADDTASK(CSCDcDriverCalWrapper);
    ADDTASK(CSCDcDriverVerifyWrapper);
    ADDTASK(CSCDcFV16CalWrapper);
    ADDTASK(CSCDcFV16VerifyWrapper);
    ADDTASK(CSCDcClampCalWrapper);
    ADDTASK(CSCDcClampVerifyWrapper);
    ADDTASK(CSCDcMVCalWrapper);
    ADDTASK(CSCDcMVVerifyWrapper);
    ADDTASK(CSCDcFICalWrapper);
    ADDTASK(CSCDcFIVerifyWrapper);
    ADDTASK(CSCDcMICalWrapper);
#   if (MIP_TEST_ENABLE)
#   if (CHARACTERIZATION_TOOL_ENABLE)
    ADDTASK(CSCDcVenusResistorVerifyWrapper);
    ADDTASK(CSCDcPpmuVForceVerifyWrapper);
#   endif  // CHARACTERIZATION_TOOL_ENABLE
    ADDTASK(CSCDcMIPerformWrapper);
#   endif
    ADDTASK(CSCDcMIVerifyWrapper);
    ADDTASK(CSCDcCompMICalWrapper);
    ADDTASK(CSCDcCompMIVerifyWrapper);
    ADDTASK(CSCDcResetEEPROMWrapper);
    ADDTASK(CSCDcFileToEEPROMWrapper);
    ADDTASK(CSCFactoryDeskewCalToMainDeskewCal);
    ADDTASK(CSCDcEEPROMToFileWrapper);
    ADDTASK(CSCDcDmmLevelCharWrapper);

    ADDTASK(CSCSysCalWrapper);
    ADDTASK(CSCAcVerifyWrapper);
    ADDTASK(CSCDpin96TMS_Wrapper);
    ADDTASK(CSCPathResistanceCalWrapper);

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
