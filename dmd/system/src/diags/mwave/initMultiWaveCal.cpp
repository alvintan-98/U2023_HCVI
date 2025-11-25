#include <string.h>
//#include "CMultiWaveCalibration.h"

#include "taskMultiWaveCalibrationDiag.h"
// Add here all your taskXXX.h - derrived .h files
// #include "taskNextTask.h"
// #include "taskOtherTask.h"
// etc...

#include <map>
#include "dmd_task_map.h"

using namespace std;

//////////////////////////////////////////////////////////////////////////////
//   Replace "YYY" with a human-friendly name for your shared object library.
//   It would be displayerd to the User in GUI to identify this task lirary.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "MultiWaveCalLib";


//////////////////////////////////////////////////////////////////////////////
//   Put here the version of your Task Library. It is possible, that Diag.Controller
//   would allow the User to use different versions of the same .so library
//   (i.e. with different implementations of the same tasks) and would
//   allow the User to choose which one to load. The version you supply
//   would be shown to the User to make his choice.
//   This would also help to choose the latest version among the same files.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibVersion = "1.00.00";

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


extern "C" bool OnLibraryLoadUnison(p_taskMap p_taskList)
{
    // p_taskList is used in the definition of ADDTASK macros

    ADDTASK(MultiWaveCalPmu);   // calibration
    ADDTASK(MultiWaveTestPmu);  // calibration

    ADDTASK(MultiWaveCalLfAwg);  // calibration
    ADDTASK(MultiWaveTestLfAwg);  // calibration

    ADDTASK(MultiWaveCalHfAwg);  // calibration
    ADDTASK(MultiWaveTestHfAwg);  //calibration

    ADDTASK(MultiWaveCalLfAdc);   // calibration
    ADDTASK(MultiWaveTestLfAdc);  // calibration

    ADDTASK(MultiWaveCalHfAdc);   // calibration
    ADDTASK(MultiWaveTestHfAdc);  // calibration

    ADDTASK(MultiWaveResistorCal);  // calibration
    ADDTASK(MultiWaveClearCalData);  // calibration
    ADDTASK(MultiWaveMeasAgnd);   // calibration

    ADDTASK(MultiWaveCalAdcDac);

   // ADDTASK(MultiWaveCalTestInitRegister);
        
//  ADDTASK(taskNextTask);
//  ADDTASK(taskOtherTask);
//  ....

    return true;
}


// This version of 'OnLibraryUnload' is for use in Unison diags.
extern "C" bool OnLibraryUnloadUnison()
{
   //p_taskList will be freed in SYSTEM_PR_DCV_DMD_TASK_DMD::closeLibrary function 
   return true;
}
