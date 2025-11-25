
#include <string>

// Add here all your taskXXX.h - derrived .h files
// #include "taskNextTask.h"
// #include "taskOtherTask.h"
// etc...

#include "taskVis16Ver.h"
#include "CSCVersionDiags.h"

#include <map>
#include "dmd_task_map.h"

using namespace std;

//////////////////////////////////////////////////////////////////////////////
//   Replace "YYY" with a human-friendly name for your shared object module.
//   It would be displayerd to the User in GUI to identify this module.
//   DO NOT CHANGE THE NAME OF THE VARIABLE!
//////////////////////////////////////////////////////////////////////////////
const char* dcexport_szLibName = "Vis16VerLib";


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
	if((taskName == 0) || (task == 0) || (p_taskList == 0)){
		return false;
	}

	// This inserts a task instance (pointer) int the STL map, with the task
	// name string as the key
	(*p_taskList)[taskName] = task;

	return true;
}

// This version of 'OnLibraryLoad' is for use in Unison diags
extern "C" bool OnLibraryLoadUnison(p_taskMap p_taskList)
{
        // p_taskList is used in the definition of ADDTASK macros

	ADDTASK(Vis16VRangeVerification);
	ADDTASK(Vis16CMRRIVerification);
	ADDTASK(Vis16VDiffRangeVerification);
	ADDTASK(Vis16IRangeVerification);
	ADDTASK(Vis16RLoadVerification);	
	ADDTASK(Vis16CheckTemperature);
	ADDTASK(Vi1xMeasureCurrentLeakage);
	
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
