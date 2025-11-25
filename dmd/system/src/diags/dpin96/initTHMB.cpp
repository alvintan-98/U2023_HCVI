#include <string.h>
// #include "TaskBase.h"
#include "taskTHMB.h"
#include "CSCVersionDiags.h"

// Add here all your taskXXX.h - derrived .h files
// #include "taskNextTask.h"
// #include "taskOtherTask.h"
// etc...

using namespace std; 


//////////////////////////////////////////////////////////////////////////////
//   Replace "YYY" with a human-friendly name for your shared object library.
//   It would be displayerd to the User in GUI to identify this task lirary.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "THMBDiagLib";


//////////////////////////////////////////////////////////////////////////////
//   Put here the version of your Task Library. It is possible, that Diag.Controller
//   would allow the User to use different versions of the same .so library
//   (i.e. with different implementations of the same tasks) and would
//   allow the User to choose which one to load. The version you supply
//   would be shown to the User to make his choice.
//   This would also help to choose the latest version among the same files.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibVersion = BASELINE;//"1.00.00";


/////////////////////////////////////////////////////////////////////////////////
// OnLibraryLoad() function is called during the initializing when the module is loaded
// Add all declared tasks here
// During further initialization RegisterTask() would be called
// for each registered task
//////////////////////////////////////////////////////////////////////////////////


bool OnLibraryLoad()
{
    //Add all tasks present in this shared object. From taskTHMB.h
    AddTask(new taskTHMBTestVersionRegister);
    AddTask(new taskTHMBTestADCInterfaceVoltage);
    AddTask(new taskTHMBTestSetInputOutput);
//  AddTask(new taskTHMBAndOrEventTest);
//  AddTask(new taskOtherTask);
//  ....

    // Created tasks would be deleted before unloading the .so library

    // Do not call RegisterTask() here.


    // TODO: Do here any other initialization you need

    return true;
}

///////////////////////////////////////////////////////////////////////////////////
// OnLibraryUnload() function is called when the module is going to be unloaded,
// but before all tasks are deleted. (Do not delete the tasks, they
// will be deleted right after OnLibraryUnload() returns.
// Use it to make any data Clean Up if you need to.
///////////////////////////////////////////////////////////////////////////////////

void OnLibraryUnload()
{
    // Tasks created in OnLibraryLoad() still exist at this point.
    // Do not delete them here. They would be deleted after this function.

    // TODO: Do any data clean up here
}
