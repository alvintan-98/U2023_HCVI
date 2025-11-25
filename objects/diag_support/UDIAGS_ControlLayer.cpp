/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "UDIAGS_ControlLayer.h"
#include "UDSTask.h"
#include "include/UDIAGS_ControlLayer.h"
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include "UTL_UDSTaskDescription.h"
#include "utl_PinML.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include "TestProg.hxx"
#include <dlfcn.h>
#include "Device.hxx"
#include <dirent.h>
#include <sys/stat.h>
#include <PinVars.h>
#include "DcvTypedefs.h"  //for DcvResetException
#include "UTLDCVDispatch.h"
#include "include/dev/TaskFactory.h"


using namespace UDS;
using namespace UTL;
using namespace std;
typedef UDSTask *(*UDSTaskInstantiateFunc) ();

UDIAGS_ControlLayer *UDIAGS_ControlLayer::ptrUDIAGS_ControlLayer = NULL;

UDIAGS_ControlLayer::UDIAGS_ControlLayer()
{
}

UDIAGS_ControlLayer *UDIAGS_ControlLayer::GetUDIAGS_ControlLayer()
{
    if (ptrUDIAGS_ControlLayer == NULL)
        ptrUDIAGS_ControlLayer = new UDIAGS_ControlLayer;
    return ptrUDIAGS_ControlLayer;
}

UTL_UDSGlobalTaskList *UDIAGS_ControlLayer::GetGlobalTaskList()
{
    return EV_CURTP->GetUDSGlobalTaskList();
}

int UDIAGS_ControlLayer::GetTaskIdFromName(const char *name)
{
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
        return globalTaskList->GetTaskDescIndex(name);
    return -1;
}

//
// Invoke the ExecuteTask function in the requested task. Catch exceptions
// that may be invoked in the case of a user reset.
bool UDIAGS_ControlLayer::ExecuteTask(int index)
{
    bool rval = false;
    UDSTask *task = GetTask(index, true);
    if (task)
    {
        try // datalogger or task may throw an exception in the case of a user reset
        {
            // Init status of the task to avoid left over status from previous execution
            task->SetStatus(DIAGSTATUS_NO_STATUS);
            task->SetCurrentTask(task);
            task->TaskSetup();
            DiagStatus status = task->TaskExecute();
            task->TaskCleanup(false);
            task->SetStatus(status);
            task->SetCurrentTask(NULL);
        }
        catch( DCV::DcvResetException& e )
        {
            // set reset status
            task->SetStatus(DIAGSTATUS_RESET);
            task->TaskCleanup(true); // restore hardware settings
        }
        catch ( ... )
        {
            // handle other error conditions
            task->SetStatus(DIAGSTATUS_ERROR);
            task->TaskCleanup(true); // restore hardware settings
        }
        rval = true;
    }
    return rval;
}

//
// Invoke the InitParams function in the requested task
bool UDIAGS_ControlLayer::Initialize(int index)
{
    bool rval = false;
    UDSTask *task = GetTask(index, true);
    if (task)
    {
        // Init status of the task to avoid left over status from previous execution
        task->SetStatus(DIAGSTATUS_NO_STATUS);
        task->SetCurrentTask(task);
        task->InitParams();
        task->SetCurrentTask(NULL);
        rval = true;
    }
    return rval;
}

void UDIAGS_ControlLayer::SetConfiguredPins (PinML pinExpr)
{
    configuredPins = pinExpr;
}

PinML UDIAGS_ControlLayer::GetConfiguredPins ()
{
    return configuredPins;
}

//
// Invoke the UpdateCharParams function in the requested task
bool UDIAGS_ControlLayer::Update(int index)
{
    bool rval = false;
    UDSTask *task = GetTask(index, true);
    if (task)
    {
        // Init status of the task to avoid left over status from previous execution
        task->SetStatus(DIAGSTATUS_NO_STATUS);
        task->SetCurrentTask(task);
        task->UpdateCharParams();
        task->SetCurrentTask(NULL);
        rval = true;
    }
    return rval;
}

bool UDIAGS_ControlLayer::ExecuteAction(int index)
{
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if ( !globalTaskList) {
        return false;
    }

    UTL_UDSCustomAction *action = globalTaskList->GetCustomAction(index);
    if ( !action) {
        return false;
    }

    CustomActionFunc func = (CustomActionFunc)action->GetFunction();
    if (!func)
    {
        std::string libraryName = action->GetLibraryName();
        //
        // open the DLL containing and get function pointer
        void *libHandle = NULL;
        if (openLibs.count(libraryName) != 0)   // Library is already open
        {
            libHandle = openLibs[libraryName];
        }
        else
        {
        	std::string hwTypes = globalTaskList->GetTaskDesc(index)->GetHardwareTypeStr();
            std::string libDLL = UTL::UTL_DCV_DISPATCH::GetInstance()->FindLib(libraryName, hwTypes);
			std::string excErr;
			try {
				if (!libDLL.empty()) {
					libHandle = dlopen (libDLL.c_str(), RTLD_GLOBAL | RTLD_LAZY);
				} else {
					libHandle = dlopen (libraryName.c_str(), RTLD_GLOBAL | RTLD_LAZY);
				}
			}
			catch(const std::exception &e) { // Cosmlib converts signals to exceptions.
				excErr = e.what();
			}

            if (!libHandle)
            {
                const char *errString = (excErr.empty() ? dlerror() : excErr.c_str());
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
                    "UDIAGS_ControlLayer::ExecuteAction critical error. Error opening DiagLibrary",
                    (const PinML)UTL_VOID, NO_SITES,
                    "Library name", (StringS)libraryName.c_str(),
                    "Error string", (StringS)EV_NS(errString), __FILE__, __LINE__);
                return false; // Just in case UTL_ReportError returns (by mistake)
            }

            openLibs[libraryName] = libHandle;
        }

        //
        // Get the pointer to the function
        const char *functionName = action->GetFunctionName();
        func = action->GetFunction();
        if ( !func)
        {
            func = (CustomActionFunc)dlsym (libHandle, functionName);
            if ( !func)
            {
                // Discard the leftover error message from from dlsym()
                dlerror();
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL,
                    "UDIAGS_ControlLayer::ExecuteAction critical error. DiagLibrary contains no function",
                    (const PinML)UTL_VOID, NO_SITES,
                    "Library Name", (StringS)libraryName.c_str(),
                    "Function name", (StringS)functionName, __FILE__, __LINE__);
                return false; // Just in case UTL_ReportError returns (by mistake)
            }
            action->SetFunction(func);
        }
    }

    func();
    return true;
}

/**
 * Unload DCV libraries.  Unload using either DCV_DISPATCH or 
 * by clearing pointers, depending on if it's a 
 * StandardDiagTask or not.
 */
void UDIAGS_ControlLayer::ReloadLibraries()
{
    //~ std::cout << "UDIAGS_ControlLayer::ReloadLibraries" << std::endl;
    bool standardDiagTask = false;
    
    std::set<int> task_numbers;
    for (map <int, UDSTask *>::iterator taskPointersIter = taskPointers.begin(); taskPointersIter != taskPointers.end(); taskPointersIter++)
    {
        task_numbers.insert(taskPointersIter->first);
        UDSTask *task = taskPointersIter->second;
        //~ std::cout << "task index: " << taskPointersIter->first << " " << task->GetInternalName() << std::endl;

        UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        if (globalTaskList)
        {
            UTL_UDSTaskDesc* taskDesc = globalTaskList->GetTaskDesc(task->GetInternalName());
            if (taskDesc)
            {
                //~ std::cout << "Class name: " << taskDesc->GetClassName() << std::endl;
                if (strcmp(taskDesc->GetClassName(), "StandardDiagTask") == 0)
                {
                    //~ std::cout << "Closing StandardDiagTask library" << std::endl;
                    UTL::UTL_DCV_DISPATCH::GetInstance()->CloseLibrary();
                    
                    // Set a flag so we don't unload the libraries the "old" way below
                    standardDiagTask = true;
                }
            }
        }
    }

    if (standardDiagTask)
        return;
        
    // Iterate over all loaded tasks and clear pointers / unload libraries
    for (map <int, UDSTask *>::iterator taskPointersIter = taskPointers.begin(); taskPointersIter != taskPointers.end(); taskPointersIter++)
        if (taskPointersIter->second)
            delete taskPointersIter->second;
    taskPointers.clear();
    for (map <std::string, void *>::iterator openLibsIter = openLibs.begin(); openLibsIter != openLibs.end(); openLibsIter++)
        if (openLibsIter->second)
            dlclose (openLibsIter->second);
    openLibs.clear();
    // Reload the libraries and intialize the tasks
    for (std::set<int>::iterator it1 = task_numbers.begin(); it1 != task_numbers.end(); ++it1)
        Initialize(*it1);
}
int UDIAGS_ControlLayer::GetTaskStatus(int index)
{
    DiagStatus rval = DIAGSTATUS_NO_STATUS;
     UDSTask *task = GetTask(index, false);
     if (task)
     {
         rval = task->GetStatus();
     }
     return rval;
}


//
// Get a pointer to the requested task based on its index in the global task list.
// If it does not exist, create it and initialize with data from the global task list.
UDSTask *UDIAGS_ControlLayer::GetTask(int index, bool createIfNotFound)
{
    static int TRACE_LOAD = 0;
    if (getenv("LTXC_DIAG_TRACE_LOAD") != NULL) {
        TRACE_LOAD = 1;
    }
    UDSTask *task = NULL;
    if (taskPointers.count(index) != 0)
    {
        task = taskPointers[index];
    }
    else if (createIfNotFound)
    {
        UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        if (globalTaskList)
        {
            UTL_UDSTaskDesc* taskDesc = globalTaskList->GetTaskDesc(index);
            if (taskDesc)
            {
                const char *internalName = taskDesc->GetInternalName();
                const char *externalName = taskDesc->GetExternalName();
                const char *description = taskDesc->GetDescription();
                const char *stdfName = taskDesc->GetStdfName();
                std::string sourceLibrary = taskDesc->GetSourceLibrary();
                std::string className = taskDesc->GetClassName();
                std::string hwTypes = taskDesc->GetHardwareTypeStr();
                //
                // open the DLL containing the UDS class
				std::string excErr;
                void *udsLib = NULL;
                if (openLibs.count(sourceLibrary) != 0)
                {
                    udsLib = openLibs[sourceLibrary];
                    if( TRACE_LOAD ) {
                        std::cout << "UDIAGS_ControlLayer::GetTask() - Using UTSO File: " << sourceLibrary << std::endl;
                    }
                }
                else
                {
                    std::string sourceDLL = UTL::UTL_DCV_DISPATCH::GetInstance()->FindLib(sourceLibrary, hwTypes);
                    if (!sourceDLL.empty())
                    {
                        if( TRACE_LOAD ) {
                            std::cout << "UDIAGS_ControlLayer::GetTask() - Opening UTSO File: " << sourceDLL << std::endl;
                        }
						try {
							udsLib = dlopen (sourceDLL.c_str(), RTLD_GLOBAL | RTLD_LAZY);
						}
						catch(const std::exception &e) { // Cosmlib converts signals to exceptions.
							excErr = e.what();
						}
                    }
                }

                if (udsLib)
                {
                    openLibs[sourceLibrary] = udsLib;
                    //
                    // Get the task instantiation function
                    string InstantiateFuncName = "Instantiate" + className;
                    UDSTaskInstantiateFunc instantFunc = (UDSTaskInstantiateFunc)dlsym (udsLib, InstantiateFuncName.c_str());
                    if (instantFunc)
                    {
                        //
                        // instantiate an instance of the class
                        task = instantFunc();
                        if (task)
                        {
                            task->InitTask(internalName, externalName, stdfName, description);
                            taskPointers[index] = task;
                        }
                        else
                        {
                            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "UDIAGS_ControlLayer::GetTask critical error. DiagLibrary instantiate function returned NULL", (const PinML)UTL_VOID, NO_SITES, "Library name", (StringS)sourceLibrary.c_str(), "Class Name", (StringS)className.c_str(), __FILE__, __LINE__);
                        }
                    }
                    else
                    {
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "UDIAGS_ControlLayer::GetTask critical error. DiagLibrary contains no instantiate function", (const PinML)UTL_VOID, NO_SITES, "Library Name", (StringS)sourceLibrary.c_str(), "Instantiate Function name", (StringS)InstantiateFuncName.c_str(), __FILE__, __LINE__);
                    }
                }
                else
                {
                    const char *errString = (excErr.empty() ? dlerror() : excErr.c_str());
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "UDIAGS_ControlLayer::GetTask critical error. DiagLibrary not found", (const PinML)UTL_VOID, NO_SITES, "Library name", (StringS)sourceLibrary.c_str(), "Error string", (StringS)EV_NS(errString), __FILE__, __LINE__);

                }
            }
        }
    }
    return task;
}

bool UDIAGS_ControlLayer::
SetCharParameter(const char *TaskName, const char *Name, int Value)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
        if (task)
                rval = task->SetTaskCharacterization<int> (Name, Value);
        else
             UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return rval;
}

bool UDIAGS_ControlLayer::
SetCharParameter(const char *TaskName, const char *Name, unsigned int Value)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
        if (task)
                rval = task->SetTaskCharacterization<unsigned int> (Name, Value);
        else
             UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return rval;
}

bool UDIAGS_ControlLayer::
SetCharParameter(const char *TaskName, const char *Name, double Value)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
        if (task)
                rval = task->SetTaskCharacterization<double> (Name, Value);
        else
             UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return rval;
}

bool UDIAGS_ControlLayer::
SetCharParameter(const char *TaskName, const char *Name, bool Value)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
        if (task)
                rval = task->SetTaskCharacterization<bool> (Name, Value);
        else
             UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return rval;
}

bool UDIAGS_ControlLayer::
SetCharParameter(const char *TaskName, const char *Name, const char *Value)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(TaskName);
        if (task)
                rval = task->SetTaskCharacterization<const char *> (Name, Value);
        else
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return rval;
}

int  UDIAGS_ControlLayer::
GetNumCharParameter(int task_index)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(task_index);
        if (task)
            return task->GetNumberOfTaskChars();
        else
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return -1;
}

bool UDIAGS_ControlLayer::
GetCharParameter(int task_index, int param_index, StringS &Name, BasicVar &defaultVar, StringS &desc)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(task_index);
        if (task)
        {
            DataType type;
            const char *charName;
            const char *description = "";
            task->GetTaskCharacterization(param_index, charName, type);
            Name = StringS(charName);
            switch (type)
            {
            case TYPE_INT:     
                {
                    int defaultInt;
                    rval = task->GetTaskCharacterization<int>((const char *)Name, defaultInt, description);
                    defaultVar = IntS(defaultInt);
                    break;
                }
            case TYPE_UINT:
                {
                    unsigned int defaultUInt;
                    rval = task->GetTaskCharacterization<unsigned int>((const char *)Name, defaultUInt, description);
                    defaultVar = UnsignedS(defaultUInt);
                    break;
                }
            case TYPE_STRING:
                {
                    const char * defaultStr;
                    rval = task->GetTaskCharacterization<const char *>((const char *)Name, defaultStr, description);
                    defaultVar = StringS(defaultStr);
                    break;
                }
            case TYPE_FLOAT:
            case TYPE_DOUBLE:
                {
                    double defaultDouble;
                    rval = task->GetTaskCharacterization<double>((const char *)Name, defaultDouble, description);
                    defaultVar = FloatS(defaultDouble);
                    break;
                }
            case TYPE_BOOL:
                {
                    bool defaultBool;
                    rval = task->GetTaskCharacterization<bool>((const char *)Name, defaultBool, description);
                    defaultVar = BoolS(defaultBool);
                    break;
                }
            default:
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "GetCharParameter Error: Unknown type.");
            }
            desc = StringS(description);
        }
        else
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "GetCharParameter Error: Task not found");
    }
    return rval;
}

bool UDIAGS_ControlLayer::
SetCharParameter(int task_index, const StringS &Name, const BasicVar &value)
{
    bool rval = false;
    UTL_UDSGlobalTaskList *globalTaskList = GetGlobalTaskList();
    if (globalTaskList)
    {
        UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(task_index);
        if (task)
        {
            switch (value.GetType())
            {
            case SV_INT:    rval = task->SetTaskCharacterization<int>((const char *)Name, (int)value.GetIntS()); break;
            case SV_UINT:   rval = task->SetTaskCharacterization<unsigned int>((const char *)Name, (unsigned int)value.GetUnsignedS()); break;
            case SV_FLOAT:  rval = task->SetTaskCharacterization<double>((const char *)Name, (double)value.GetFloatS()); break;
            case SV_BOOL:   rval = task->SetTaskCharacterization<bool>((const char *)Name, (bool)value.GetBoolS()); break;
            case SV_STRING: rval = task->SetTaskCharacterization<const char *>((const char *)Name, (const char *)value.GetStringS()); break;
            default:
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Unknown type.");
            }
        }
        else
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "SetCharParameter Error: Task not found");
    }
    return rval;
}
