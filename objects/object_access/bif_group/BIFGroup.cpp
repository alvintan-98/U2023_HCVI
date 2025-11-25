#include <TestProg.hxx>
#include <UTLErrorHandler.hxx>
#include <BIFGroup.h>
#include <UTL_TracerExtensions.h>
#include "BIFGroupRegistry.h"
#include <sstream>
#include <MtStack.h>
#include <ExternalVarSupport.h> // for TypeConfigToExternal
#include <BIFGroupSupport.h>
#include <boost/ref.hpp>

using namespace UTL;
using namespace std;

static char errBuf[1024]; // used for temporary storage of error messages

// array of mapping from the SV single site config to its multisite equivalent and vice versa
static SV_CONFIG sv_ms_map[] = {
    SV_CONFIG_NONE, SV_SCALAR_M, SV_SCALAR_S, SV_ARRAY_M1D, SV_ARRAY_S1D, SV_ARRAY_M2D, 
    SV_ARRAY_S2D, SV_ARRAY_M3D, SV_ARRAY_S3D, SV_LIST_M, SV_LIST_S };

static std::string GetSVTypeName (BasicVar const & var)
{
    if (var == UTL_VOID)
        return string("UTL_VOID");
    SV_TYPE type = var.GetType();
    SV_CONFIG config = var.GetConfig();
    return UTL_SV_Helpers::TypeConfigToExternal(type, config);
}

namespace
{
//
// Exceptions
class TaskNotFoundError : public std::exception
{
private:
    std::string taskName;
public:
    TaskNotFoundError(std::string const & taskName_arg) : taskName(taskName_arg)
    {
    };
    ~TaskNotFoundError()
    {
    };
    virtual const char* what() const noexcept
    {
        sprintf (errBuf, "BIFGroup::Execute task %s was not found.", taskName.c_str());
        return errBuf;
    }
};

class IncompatibleSVError : public std::exception
{
private:
    std::string taskName;
    std::string argName;
    std::string argType;
    std::string specType;
public:
    IncompatibleSVError (std::string const & taskName_arg, std::string const & argName_arg, std::string const & argType_arg, std::string const & specType_arg) : taskName(taskName_arg), argName(argName_arg), argType(argType_arg), specType(specType_arg)
    {
    };
    ~IncompatibleSVError()
    {
    };
    virtual const char* what() const noexcept
    {
        sprintf (errBuf, "BIFGroup::Execute task %s: task argument %s was incompatible with task parameter specification. Type passed in was: %s. Expected %s or its multisite equivalent", taskName.c_str(), argName.c_str(), argType.c_str(), specType.c_str());
        return errBuf;
    }
};

class IllegalMultisiteSVError : public std::exception
{
private:
    std::string taskName;
    std::string argName;
    std::string specType;
public:
    IllegalMultisiteSVError (std::string const & taskName_arg, std::string const & argName_arg, std::string const & specType_arg) : taskName(taskName_arg), argName(argName_arg), specType(specType_arg) {};
    ~IllegalMultisiteSVError() {};
    virtual const char* what() const noexcept
    {
        ostringstream errMsg;
        sprintf (errBuf, "BIFGroup::Execute task %s error: Task argument %s %s, Multisite arguments are not legal in a task implementation function unless the BIF_GROUP_MODE is BIF_GROUP_SINGLE", taskName.c_str(), specType.c_str(), argName.c_str());
        return errMsg.str().c_str();
    }
};
}

//
// This function adds a bif group to the bif group registry for access by finders and such
static void UTLRegisterBIFGroup (std::string const & name, std::string const & className, std::string const & filter, std::string const & sub_filter, BIFGroup* instance)
{
    BIFGroupRegistry::GetInstance()->RegisterGroup (name, className, filter, sub_filter, instance);
}

//
static void UTLUnregisterBIFGroup (std::string const & name, BIFGroup* instance)
{
    BIFGroupRegistry::GetInstance()->UnregisterGroup (name, instance);
}

//
// SV utility functions
static bool SVConfigIsSinglesite (SV_CONFIG config)
{
    return (config == SV_SCALAR_S || config == SV_ARRAY_S1D || config == SV_ARRAY_S2D || config == SV_ARRAY_S3D || config == SV_LIST_S);
}

static bool SVConfigIsMultisite (SV_CONFIG config)
{
    return (config == SV_SCALAR_M || config == SV_ARRAY_M1D || config == SV_ARRAY_M2D || config == SV_ARRAY_M3D || config == SV_LIST_M);
}

// true if the test is the same type as the spec or the test is the multisite version of the
// test type.
static bool SVIsCompatible (BIF_GROUP_MODE mode, BasicVar const & test, BasicVar const & spec)
{
    if (test.GetType() != spec.GetType())
        return false;

    SV_CONFIG testConfig = test.GetConfig();
    SV_CONFIG specConfig = spec.GetConfig();

    //
    // in single mode, SV configs must match exactly
    if (mode == BIF_GROUP_SINGLE)
    {
        if (testConfig != specConfig)
            return false;
    }
    //
    // in multisite modes, SV configs must match or be a MS equivalent
    else
    {
        if (testConfig != specConfig && testConfig != sv_ms_map[specConfig])
            return false;
    }
    return true;
}


// Convert the SV type in the input to the SV type in the output. If one of the two is multi-site and
// the other is not, use the site to select which site.
static bool ConvertSV (UTL::SITE site, BasicVar const & input, BasicVar &output)
{
    bool rval = false;
    //
    // null output. This happens with the machine driven interface
    if (output == UTL_VOID)
    {
        if (SVConfigIsSinglesite(input.GetConfig()))
            rval = UTL_SV_Helpers::AssignValueToSite(output, input, site);
        else
        {
            output = input;
            rval = true;
        }
    }
    else // output is configured
    {   // check types for compatability
        if (!SVIsCompatible (BIF_GROUP_PER_SITE, input, output))
            return false;

        SV_CONFIG inConfig = input.GetConfig(), outConfig = output.GetConfig();
        if (inConfig == outConfig)
        {
            output = input;
            rval = true;
        }
        else if (SVConfigIsMultisite(inConfig) && SVConfigIsSinglesite(outConfig))
        {
            const utl_BasicVar *iVar =  UTL_SV_Helpers::GetPointer(input);
            const BasicVar *slaveVar = (iVar) ? iVar->GetSlaveVar(site) : NULL;
            if (slaveVar)
            {
                output = *slaveVar;
                rval = true;
            }
        }
        else if (SVConfigIsSinglesite(inConfig) && SVConfigIsMultisite(outConfig))
        {
            rval = UTL_SV_Helpers::AssignValueToSite(output, input, site, false);
        }
    }
    return rval;
}

PluginContext BIFGroup::context;

//
// BIFGroup Implementation
BIFGroup::BIFGroup (const StringS &name_arg,
                    const StringS &className_arg,
                    const StringS &filter_arg,
                    const StringS &sub_filter_arg) : name(name_arg), className(className_arg), filter(filter_arg), sub_filter(sub_filter_arg)
{ UTL_TRACE_OBJECTS_NONCONST();   // register this object so that it can be found by data driven interfaces
    UTLRegisterBIFGroup ((const char *)name_arg, (const char *)className_arg, (const char *)filter_arg, (const char *)sub_filter_arg, this); 
};

BIFGroup::BIFGroup (const BIFGroup &other)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTLRegisterBIFGroup (other.name, other.className, other.filter, other.sub_filter, this); 
};

BIFGroup::~BIFGroup()
{ UTL_TRACE_OBJECTS_NONCONST();
    UTLUnregisterBIFGroup (name, this);
};

BIFGroup::BIFGroup()
{ UTL_TRACE_OBJECTS_NONCONST();
    // this should not be called
};

bool BIFGroup::InSerialMode()
{
    return EV_CURTP->GetBIFGroupSerialMode();
}

bool BIFGroup::DisplayDebugInfo()
{
    return EV_CURTP->GetBIFGroupDebugMode();
}

void BIFGroupRegistry::SetDebugMode (bool debugModeFlag)
{
    EV_CURTP->SetBIFGroupDebugMode(debugModeFlag); 
}

void BIFGroupRegistry::SetSerialMode (bool serialModeFlag) 
{
    EV_CURTP->SetBIFGroupSerialMode(serialModeFlag);
}

void BIFGroupRegistry::SetInteractiveMode (bool interactiveModeFlag) 
{
    SetSerialMode(interactiveModeFlag);
}

//
// BIFGroupRegistry Implementation
BIFGroupRegistry::BIFTaskWrapper BIFGroupRegistry::GetTask (std::string const & taskName) const
{
    std::map<std::string, BIFTaskWrapper>::const_iterator taskEntryIter = bifTaskEntries.find(taskName);
    if (taskEntryIter != bifTaskEntries.end())
        return taskEntryIter->second;
    else
        throw TaskNotFoundError (taskName);
}

taskPtr BIFGroupRegistry::Task(std::string const & taskName) const
{
    return GetTask(taskName).task;
}

taskSpecPtr BIFGroupRegistry::TaskSpec(std::string const & taskName) const
{
    return GetTask(taskName).taskSpec;
}

taskDescPtr BIFGroupRegistry::TaskDesc(std::string const & taskName) const
{
    return GetTask(taskName).taskDesc;
}

taskModePtr BIFGroupRegistry::TaskMode(std::string const & taskName) const
{
    return GetTask(taskName).taskMode;
}

BIFGroupRegistry::BIFTaskWrapper::BIFTaskWrapper()
{
}

BIFGroupRegistry *BIFGroupRegistry::instance = NULL;

//
// Get the singleton pointer
BIFGroupRegistry *BIFGroupRegistry::GetInstance()
{
    if (instance == NULL)
        instance = new BIFGroupRegistry;
    return instance;
}

std::ostream &operator<< (std::ostream &out, const BIFGroupRegistry::BIFTaskWrapper &data)
{
    out << " Task:" << data.taskName << " taskPtr=" << hex << data.task << " taskSpecPtr=" << data.taskSpec << " taskDescPtr=" << data.taskDesc << " taskMode=" << data.taskMode;
    return out;
}

BIFGroupRegistry::BIFGroupEntry::BIFGroupEntry()
{
}

//
// Add a new task to the registry
bool BIFGroupRegistry::RegisterTask(std::string const & taskName, taskPtr task, taskSpecPtr taskSpec, taskDescPtr taskDesc, taskModePtr taskMode)
{
    if (task == NULL || taskSpec == NULL || taskDesc == NULL || taskMode == NULL)
        UTL_ReportError (UTL_ERR_INTERNAL, "BIFGroupRegistry::RegisterTask error: task was registered with NULL callback pointers"); // should never happen
    bifTaskEntries[taskName] = BIFTaskWrapper(taskName, task, taskSpec, taskDesc, taskMode);
    return true;
}

std::ostream &operator<< (std::ostream &out, const BIFGroupRegistry::BIFGroupEntry &data)
{
    out << "BIFGroup:" << data.name << " filter=" << data.filter << " sub_filter=" << data.sub_filter << " instance=" << hex << data.instances.size() << endl;
    out << endl;
    return out;
}

//
// Add a new group to the registry
bool BIFGroupRegistry::RegisterGroup (std::string const & name_arg, std::string const & className_arg, std::string const & filter_arg, std::string const & sub_filter_arg, BIFGroup* instance_arg)
{
    std::string name = name_arg;
    bool exists = (bifGroupEntries.count(name) != 0);
    if (!exists)
        bifGroupEntries[name] = BIFGroupEntry(name_arg, className_arg, filter_arg, sub_filter_arg, instance_arg);
    else
    {
        if (className_arg == bifGroupEntries[name].className)
        {
            bifGroupEntries[name].AddInstance (instance_arg);
        }
        else
        {
            ostringstream errMsg;
            errMsg << "BIFGroupRegistry::RegisterGroup error: Attempt to register a BIFGroup instance named: " << name << ", but another BIFGroup instance already exists by that name with a different class name.";
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
        }
    }
    return exists;
}

bool BIFGroupRegistry::UnregisterGroup (std::string const & name_arg, BIFGroup* instance_arg)
{
    std::string name = name_arg;
    bool exists = (bifGroupEntries.count(name) != 0);
    if (exists)
        bifGroupEntries[name].RemoveInstance (instance_arg);

    if (bifGroupEntries[name].instances.size() == 0)
        bifGroupEntries.erase(name);

    return true;
}
//
// Get the individual input args and convert them to an ArrayOfBasicVar. Also, check the compatability of
// the passes in arguments vs the spec for the task. 
bool BIFGroupRegistry::ConvertInputArgs (ArrayOfBasicVar &arguments, std::string const & taskName, const BasicVar *arg1, const BasicVar *arg2, const BasicVar *arg3, const BasicVar *arg4, const BasicVar *arg5, const BasicVar *arg6, const BasicVar *arg7, const BasicVar *arg8, const BasicVar *arg9, const BasicVar *arg10, const BasicVar *arg11, const BasicVar *arg12, const BasicVar *arg13, const BasicVar *arg14, const BasicVar *arg15, const BasicVar *arg16, const BasicVar *arg17, const BasicVar *arg18, const BasicVar *arg19, const BasicVar *arg20) const
{
    taskSpecPtr taskSpec = TaskSpec(taskName);
    ArrayOfBasicVar specification;
    vector<ArgType> direction;
    vector<string> argNames;
    taskSpec (specification, argNames, direction); // get the specification
    BIF_GROUP_MODE mode = TaskMode(taskName)();

    arguments.Resize (specification.GetSize(), SV_CONTENT_LOSE);  // size the arguments array
    for (int taskArg = 0; taskArg < specification.GetSize(); taskArg++)
    {
        if (direction[taskArg] == ArgTypeInput && specification[taskArg] != UTL_VOID) // only copy the input arguments
        {
            switch (taskArg)
            {
            case 0: if (arg1) arguments[taskArg] = *arg1 ;break;
            case 1: if (arg2) arguments[taskArg] = *arg2 ;break;
            case 2: if (arg3) arguments[taskArg] = *arg3 ;break;
            case 3: if (arg4) arguments[taskArg] = *arg4 ;break;
            case 4: if (arg5) arguments[taskArg] = *arg5 ;break;
            case 5: if (arg6) arguments[taskArg] = *arg6 ;break;
            case 6: if (arg7) arguments[taskArg] = *arg7 ;break;
            case 7: if (arg8) arguments[taskArg] = *arg8 ;break;
            case 8: if (arg9) arguments[taskArg] = *arg9 ;break;
            case 9: if (arg10) arguments[taskArg] = *arg10 ;break;
            case 10: if (arg11) arguments[taskArg] = *arg11 ;break;
            case 11: if (arg12) arguments[taskArg] = *arg12 ;break;
            case 12: if (arg13) arguments[taskArg] = *arg13 ;break;
            case 13: if (arg14) arguments[taskArg] = *arg14 ;break;
            case 14: if (arg15) arguments[taskArg] = *arg15 ;break;
            case 15: if (arg16) arguments[taskArg] = *arg16 ;break;
            case 16: if (arg17) arguments[taskArg] = *arg17 ;break;
            case 17: if (arg18) arguments[taskArg] = *arg18 ;break;
            case 18: if (arg19) arguments[taskArg] = *arg19 ;break;
            case 19: if (arg20) arguments[taskArg] = *arg20 ;break;
            default: continue;
            }
            if (direction[taskArg] == ArgTypeInput || arguments[taskArg] != UTL_VOID)
            {
                if (!SVIsCompatible (mode, arguments[taskArg], specification[taskArg]))
                    throw IncompatibleSVError (taskName, argNames[taskArg], GetSVTypeName(arguments[taskArg]), GetSVTypeName(specification[taskArg]));
            }
            if (mode != BIF_GROUP_SINGLE && specification[taskArg].GetType() != SV_PIN && 
                SVConfigIsMultisite(specification[taskArg].GetConfig()))
                throw IllegalMultisiteSVError (taskName, argNames[taskArg], GetSVTypeName(specification[taskArg]));
        }
    }
    return true;
}

bool BIFGroupRegistry::ConvertOutputArgs (ArrayOfBasicVar &arguments, std::string const & taskName, const BasicVar *arg1, const BasicVar *arg2, const BasicVar *arg3, const BasicVar *arg4, const BasicVar *arg5, const BasicVar *arg6, const BasicVar *arg7, const BasicVar *arg8, const BasicVar *arg9, const BasicVar *arg10, const BasicVar *arg11, const BasicVar *arg12, const BasicVar *arg13, const BasicVar *arg14, const BasicVar *arg15, const BasicVar *arg16, const BasicVar *arg17, const BasicVar *arg18, const BasicVar *arg19, const BasicVar *arg20) const
{
    taskSpecPtr taskSpec = TaskSpec(taskName);
    BIF_GROUP_MODE mode = TaskMode(taskName)();
    ArrayOfBasicVar specification;
    vector<ArgType> direction;
    vector<string> argNames;
    taskSpec (specification, argNames, direction);

    for (int taskArg = 0; taskArg < specification.GetSize(); taskArg++)
     {
         if (direction[taskArg] == ArgTypeOutput) // only copy the output arguments
         {
             // check this again since before we were skipping output values which were UTL_VOID
             if (!SVIsCompatible (mode, arguments[taskArg], specification[taskArg]))
                  throw IncompatibleSVError (taskName, argNames[taskArg], GetSVTypeName(arguments[taskArg]), GetSVTypeName(specification[taskArg]));

             switch (taskArg)
             {
             case 0: if (arg1) *((BasicVar *)arg1) = arguments[taskArg]; break;
             case 1: if (arg2) *((BasicVar *)arg2) = arguments[taskArg]; break;
             case 2: if (arg3) *((BasicVar *)arg3) = arguments[taskArg]; break;
             case 3: if (arg4) *((BasicVar *)arg4) = arguments[taskArg]; break;
             case 4: if (arg5) *((BasicVar *)arg5) = arguments[taskArg]; break;
             case 5: if (arg6) *((BasicVar *)arg6) = arguments[taskArg]; break;
             case 6: if (arg7) *((BasicVar *)arg7) = arguments[taskArg]; break;
             case 7: if (arg8) *((BasicVar *)arg8) = arguments[taskArg]; break;
             case 8: if (arg9) *((BasicVar *)arg9) = arguments[taskArg]; break;
             case 9: if (arg10) *((BasicVar *)arg10) = arguments[taskArg]; break;
             case 10: if (arg11) *((BasicVar *)arg11) = arguments[taskArg]; break;
             case 11: if (arg12) *((BasicVar *)arg12) = arguments[taskArg]; break;
             case 12: if (arg13) *((BasicVar *)arg13) = arguments[taskArg]; break;
             case 13: if (arg14) *((BasicVar *)arg14) = arguments[taskArg]; break;
             case 14: if (arg15) *((BasicVar *)arg15) = arguments[taskArg]; break;
             case 15: if (arg16) *((BasicVar *)arg16) = arguments[taskArg]; break;
             case 16: if (arg17) *((BasicVar *)arg17) = arguments[taskArg]; break;
             case 17: if (arg18) *((BasicVar *)arg18) = arguments[taskArg]; break;
             case 18: if (arg19) *((BasicVar *)arg19) = arguments[taskArg]; break;
             case 19: if (arg20) *((BasicVar *)arg20) = arguments[taskArg]; break;
             default: continue;
             }
         }
     }
    return true;
}

//
// If we are using the dirty cache, this function will check the input arguments against the cache and get the 
// output values if they match. Returns true if the task needs execution, false if we are able to use the cache.
bool BIFGroupRegistry::CheckDirty (BIFGroup *instance, std::string const & taskName, ArrayOfBasicVar &arguments) const
{
    bool executionNeeded = true;
    if (instance->UseDirtySystem())
    {
        ArrayOfBasicVar cachedArguments = instance->GetArgumentCache(taskName);
        executionNeeded = false;
        if (cachedArguments.GetSize() != arguments.GetSize())
        {
            cachedArguments.Resize (arguments.GetSize(), SV_CONTENT_LOSE);
            executionNeeded = true;
        }
        else for (int taskArg = 0; taskArg < arguments.GetSize(); taskArg++)
        {   // check the input parameters against the cached input parameters, output parameters will
            // be UTL_VOID at this point
            if (arguments[taskArg] != UTL_VOID && arguments[taskArg] != cachedArguments[taskArg])
            {
                executionNeeded = true; // a difference was found, we need to reexecute
                break;
            }
        }
        //
        // The inputs match the cached inputs. Copy the cache (which includes outputs) to the arguments list
        if (executionNeeded == false)
            arguments = cachedArguments;
    }
    return executionNeeded;
}

//
// Store the results of the task execution for the dirty system
void BIFGroupRegistry::CacheResults (BIFGroup *instance, std::string const & taskName, ArrayOfBasicVar arguments) const
{
    if (instance->UseDirtySystem())
    {
        ArrayOfBasicVarRef cachedArguments = instance->GetArgumentCache(taskName);
        cachedArguments.Resize (arguments.GetSize(), SV_CONTENT_LOSE);
        cachedArguments = arguments;
    }
}


// Note: This is one of two entry points to the BIF execution engine. If we add additional entry points
// be sure to catch the exceptions!
bool BIFGroupRegistry::Execute (BIFGroup *instance, std::string const & taskName, const BasicVar *arg1, const BasicVar *arg2, const BasicVar *arg3, const BasicVar *arg4, const BasicVar *arg5, const BasicVar *arg6, const BasicVar *arg7, const BasicVar *arg8, const BasicVar *arg9, const BasicVar *arg10, const BasicVar *arg11, const BasicVar *arg12, const BasicVar *arg13, const BasicVar *arg14, const BasicVar *arg15, const BasicVar *arg16, const BasicVar *arg17, const BasicVar *arg18, const BasicVar *arg19, const BasicVar *arg20) const
{
    bool rval = true;
    BackgroundCalcImpl impl;

    std::string fullTaskName = instance->className + "::" + taskName;
    taskPtr task = Task(fullTaskName);
    BIF_GROUP_MODE mode = TaskMode(fullTaskName)();

    // Get the individual input args and convert them to an ArrayOfBasicVar. Also, check the compatability of
    // the passes in arguments vs the spec for the task. 

    ConvertInputArgs(impl.arguments, fullTaskName, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19, arg20);

    // If we are using the dirty cache, this function will check the input arguments against the cache and 
    // get the output values if they match. Returns true if the task needs execution, false if we are able to use the cache.
    if (CheckDirty(instance, fullTaskName, impl.arguments))
    {
        switch(mode)
        {
        case BIF_GROUP_SINGLE:
            rval = ExecuteBIFGroupSingle(instance, fullTaskName, impl.arguments);
            break;
        case BIF_GROUP_PER_SITE:
            rval = ExecuteBIFGroupPerSite(instance, fullTaskName, impl.arguments);
            break;
        case BIF_GROUP_MT_PER_SITE:
            {
                if (BIFGroup::InSerialMode()
                 || BIFGroupRegistry::GetInstance()->GetDebuggerAttached())
                    rval = ExecuteBIFGroupPerSite(instance, fullTaskName, impl.arguments);
                else
                    rval = ExecuteBIFGroupMTPerSite(instance, fullTaskName, impl);
                break;
            }
        }
        CacheResults(instance, fullTaskName, impl.arguments); // store the results for the dirty system
    }
    // Take the output arguments and copy them back to the individual parameters
    ConvertOutputArgs(impl.arguments, fullTaskName, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19, arg20);

    return rval;
}


// Note: This is one of two entry points to the BIF execution engine. If we add additional entry points
// be sure to catch the exceptions!

BackgroundCalc BIFGroupRegistry::Start(BIFGroup *instance, std::string const & taskName, const BasicVar *arg1, const BasicVar *arg2, const BasicVar *arg3, const BasicVar *arg4, const BasicVar *arg5, const BasicVar *arg6, const BasicVar *arg7, const BasicVar *arg8, const BasicVar *arg9, const BasicVar *arg10, const BasicVar *arg11, const BasicVar *arg12, const BasicVar *arg13, const BasicVar *arg14, const BasicVar *arg15, const BasicVar *arg16, const BasicVar *arg17, const BasicVar *arg18, const BasicVar *arg19, const BasicVar *arg20) const
{
    shared_ptr<BackgroundCalcImpl> impl = make_shared<BackgroundCalcImpl>();
    impl->args[0]  = arg1;
    impl->args[1]  = arg2;
    impl->args[2]  = arg3;
    impl->args[3]  = arg4;
    impl->args[4]  = arg5;
    impl->args[5]  = arg6;
    impl->args[6]  = arg7;
    impl->args[7]  = arg8;
    impl->args[8]  = arg9;
    impl->args[9]  = arg10;
    impl->args[10] = arg11;
    impl->args[11] = arg12;
    impl->args[12] = arg13;
    impl->args[13] = arg14;
    impl->args[14] = arg15;
    impl->args[15] = arg16;
    impl->args[16] = arg17;
    impl->args[17] = arg18;
    impl->args[18] = arg19;
    impl->args[19] = arg20;

    try
    {
        impl->fullTaskName = instance->className + "::" + taskName;
        taskPtr task = Task(impl->fullTaskName);
        BIF_GROUP_MODE mode = TaskMode(impl->fullTaskName)();

        // Get the individual input args and convert them to an ArrayOfBasicVar. Also, check the compatability of
        // the passes in arguments vs the spec for the task. 

        ConvertInputArgs(impl->arguments, impl->fullTaskName, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19, arg20);

        // If we are using the dirty cache, this function will check the input arguments against the cache and 
        // get the output values if they match. Returns true if the task needs execution, false if we are able to use the cache.

        if (BIFGroup::InSerialMode()
         || BIFGroupRegistry::GetInstance()->GetDebuggerAttached())
            ExecuteBIFGroupPerSite(instance, impl->fullTaskName, impl->arguments);
        else
            startMTPerSite(instance, impl->fullTaskName, *impl);

        // Take the output arguments and copy them back to the individual parameters
        //ConvertOutputArgs(impl.arguments, fullTaskName, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19, arg20);
    }
    catch (std::exception &err)
    {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.what());
    }

    BackgroundCalc calc;
    calc.impl = impl;
    return calc;
}


// Note: This is one of two entry points to the BIF execution engine. If we add additional entry points
// be sure to catch the exceptions!

bool BIFGroupRegistry::Wait(BackgroundCalc calc) const
{
    bool rval = false;
    try
    {
        rval = waitMTPerSite(*calc.impl);

        // Take the output arguments and copy them back to the individual parameters
        BIFGroupRegistry::ConvertOutputArgs(calc.impl->arguments, calc.impl->fullTaskName, calc.impl->args[0], calc.impl->args[1], calc.impl->args[2], calc.impl->args[3], calc.impl->args[4], calc.impl->args[5], calc.impl->args[6], calc.impl->args[7], calc.impl->args[8], calc.impl->args[9], calc.impl->args[10], calc.impl->args[11], calc.impl->args[12], calc.impl->args[13], calc.impl->args[14], calc.impl->args[15], calc.impl->args[16], calc.impl->args[17], calc.impl->args[18], calc.impl->args[19]);
    }
    catch (std::exception &err)
    {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.what());
    }

    return rval;
}


bool BIFGroupRegistry::ExecuteBIFGroupSingle (BIFGroup *instance, std::string const & taskName, ArrayOfBasicVar &arguments) const
{
    taskPtr task = Task(taskName);
    return task (instance, arguments);
}

bool BIFGroupRegistry::ExecuteBIFGroupPerSite (BIFGroup *instance, std::string const & taskName, ArrayOfBasicVar &arguments) const
{
    int numArgs = arguments.GetSize();
    bool rval = true;
    taskPtr task = Task(taskName);
    taskSpecPtr taskSpec = TaskSpec(taskName);
    ArrayOfBasicVar singleSiteArguments;
    vector<ArgType> direction;
    vector<string> argNames;

    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
    {
        taskSpec (singleSiteArguments, argNames, direction); // copy the specification into the output array

        for (int taskArg = 0; taskArg < numArgs; taskArg++)
            ConvertSV (*si1, arguments[taskArg], singleSiteArguments[taskArg]); // copy the arguments into their single site versions

        if (task (instance, singleSiteArguments) == false)
            rval = false;

        for (int taskArg = 0; taskArg < numArgs; taskArg++)
            if (direction[taskArg] == ArgTypeOutput)
                ConvertSV (*si1, singleSiteArguments[taskArg], arguments[taskArg]); // copy the single site output arguments into the arg array
    }
    return rval;
}


bool BIFGroupRegistry::ExecuteBIFGroupMTPerSite(BIFGroup *instance, std::string const & taskName, BackgroundCalcImpl &impl) const
{
    startMTPerSite(instance, taskName, impl);
    return waitMTPerSite(impl);
}


void BIFGroupRegistry::startMTPerSite(BIFGroup *instance, std::string const & taskName, BackgroundCalcImpl &impl) const
{
    impl.running = true;

    int numArgs = impl.arguments.GetSize();
    taskPtr task = Task(taskName);
    taskSpecPtr taskSpec = TaskSpec(taskName);
    vector<std::string> argNames;

    impl.vars.resize(UTL::ActiveSites.GetNumSites());
    impl.sites.resize(UTL::MAX_SUPPORTED_SITES);
    impl.executer._instance = instance;
    impl.executer._task     = task;
    impl.executer._sites    = impl.sites;

    std::vector<ArrayOfBasicVar>::iterator it = impl.vars.begin();
    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1, ++it)
    {
        UTL::SITE site = *si1;
        ArrayOfBasicVar & singleSiteArguments = *it;
        impl.sites[site].second = &singleSiteArguments;
        taskSpec (singleSiteArguments, argNames, impl.direction); // copy the specification into the output array

        for (int taskArg = 0; taskArg < numArgs; taskArg++)
            ConvertSV(site, impl.arguments[taskArg], singleSiteArguments[taskArg]); // copy the arguments into their single site versions
    }

    impl.stack = UTL_MT_Stack();
    impl.stack.Start(boost::ref(impl.executer));
}


bool BIFGroupRegistry::waitMTPerSite(BackgroundCalcImpl &impl) const
{
    impl.stack.WaitForCompletion();

    bool rval = true;
    int numArgs = impl.arguments.GetSize();

    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1)
    {
        UTL::SITE site = *si1;
        const std::pair<bool,ArrayOfBasicVar*> & result = impl.sites[site];
        ArrayOfBasicVar & singleSiteArguments = *result.second;

        if (!result.first)
            rval = false;

        for (int taskArg = 0; taskArg < numArgs; taskArg++)
            if (impl.direction[taskArg] == ArgTypeOutput)
                ConvertSV(*si1, singleSiteArguments[taskArg], impl.arguments[taskArg]); // copy the single site output arguments into the arg array
    }

    return rval;
}


//
// PAR TBD - this function will likely be rewritten once we have a concept for plugins
std::vector<BIFPlugin> BIFGroupRegistry::GetPluginsList() const
{
    std::vector<BIFPlugin> rval;
    //
    // Iterate over BIFGroup entries
    for (map<string, BIFGroupEntry>::const_iterator bifGroupEntriesIter = bifGroupEntries.begin(); bifGroupEntriesIter != bifGroupEntries.end(); bifGroupEntriesIter++)
    {
        string bifName = bifGroupEntriesIter->first;
        string className = bifGroupEntriesIter->second.className + "::";
        // Now that we have the class name, iterate over the task list to find tasks belonging to that group
        for (map<string, BIFTaskWrapper>::const_iterator  bifTaskEntriesIter = bifTaskEntries.begin(); bifTaskEntriesIter != bifTaskEntries.end(); bifTaskEntriesIter++)
        {   // full task name is className::taskFunction
            string fullTaskName = bifTaskEntriesIter->first; 
            string taskClassName, taskFuncName;
            // see if the beginning part of the full task name matches the class name
            // we are searching for.
            if (className.compare (fullTaskName.substr(0, className.size())) == 0)
            {
                taskClassName = bifGroupEntriesIter->second.className;
                taskFuncName = fullTaskName.substr (className.size());
                //
                // see if the specification of the task matches the requirements
                // of 1 input and 1 output parameter
                taskSpecPtr taskSpec = TaskSpec(fullTaskName);
                ArrayOfBasicVar arguments;
                vector<ArgType> direction;
                vector<string> argNames;
                taskSpec (arguments, argNames, direction);
                if (arguments.GetSize() == 2 && (direction[0] != direction[1]))
                {
                    // add it to the list
                    rval.push_back (BIFPlugin (bifName, className, taskFuncName));
                }
            }
        }
    }
    return rval;
}

//
// PAR TBD - this function will likely be rewritten once we have a concept for plugins
bool BIFGroupRegistry::ExecutePlugin (BIFPlugin plugin, PluginContext &context, BasicVar input, BasicVar &output)
{
    bool rval = false;
    std::string bifName = plugin.bifName;
    std::string className = plugin.className;
    std::string taskFuncName = plugin.taskFuncName;
    BIFGroup::context = context; // set the context
    BIFGroup *instance = NULL;

    cout << "BIFGroupRegistry::ExecutePlugin: bifName=" << bifName << " className=" << className << " taskFuncName=" << taskFuncName << endl;
    if (bifGroupEntries.count(bifName) != 0)
    {
        // get pointer to the first instance of this bifName
        if (!bifGroupEntries[bifName].instances.empty())
            instance = *(bifGroupEntries[bifName].instances.begin());
        if (instance)
            rval = Execute (instance, taskFuncName, &input, &output);
    }
    BIFGroup::context.clear(); // clear the context
    return rval;
}

//
// Function to register wrapper class callbacks
// This signature can not change without breaking existing BIFGroups
void UTLRegisterBIFGroupWrapper(std::string taskName, taskPtr task, taskSpecPtr taskSpec, taskDescPtr taskDesc, taskModePtr taskMode)
{
    BIFGroupRegistry::GetInstance()->RegisterTask (taskName, task, taskSpec, taskDesc, taskMode);
}

ostream &operator<< (ostream &out, const BIFGroupRegistry &data)
{
    for (std::map<std::string, BIFGroupRegistry::BIFGroupEntry>::const_iterator bifGroupEntriesIter = data.bifGroupEntries.begin(); bifGroupEntriesIter != data.bifGroupEntries.end(); bifGroupEntriesIter++)
        out << bifGroupEntriesIter->second << endl;
    for (std::map<std::string, BIFGroupRegistry::BIFTaskWrapper>::const_iterator tasksIter = data.bifTaskEntries.begin(); tasksIter != data.bifTaskEntries.end(); tasksIter++)
         out << tasksIter->second << endl;
    return out;
}

//
// Wrappers for the BIFGroup execution engine with varying numbers of parameters. Add more if we want to support more parameters
bool BIFGroup::Execute (std::string taskName)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, NULL);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7);
}    
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17, const BasicVar &arg18)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17, &arg18);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17, const BasicVar &arg18, const BasicVar &arg19)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17, &arg18, &arg19);
}
bool BIFGroup::Execute (std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17, const BasicVar &arg18, const BasicVar &arg19, const BasicVar &arg20)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Execute (this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17, &arg18, &arg19, &arg20);
}

//
// Wrappers for the BIFGroup execution engine with varying numbers of parameters. Add more if we want to support more parameters
BackgroundCalc BIFGroup::Start(std::string taskName)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, NULL);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7);
}    
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17, const BasicVar &arg18)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17, &arg18);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17, const BasicVar &arg18, const BasicVar &arg19)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17, &arg18, &arg19);
}
BackgroundCalc BIFGroup::Start(std::string taskName, const BasicVar &arg1, const BasicVar &arg2, const BasicVar &arg3, const BasicVar &arg4, const BasicVar &arg5, const BasicVar &arg6, const BasicVar &arg7, const BasicVar &arg8, const BasicVar &arg9, const BasicVar &arg10, const BasicVar &arg11, const BasicVar &arg12, const BasicVar &arg13, const BasicVar &arg14, const BasicVar &arg15, const BasicVar &arg16, const BasicVar &arg17, const BasicVar &arg18, const BasicVar &arg19, const BasicVar &arg20)
{ UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX();
    return BIFGroupRegistry::GetInstance()->Start(this, taskName, &arg1, &arg2, &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9, &arg10, &arg11, &arg12, &arg13, &arg14, &arg15, &arg16, &arg17, &arg18, &arg19, &arg20);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool BackgroundCalc::WaitForCompletion()
{
    if (!impl)
        return false;

    // Ensure we only wait once

    if (!impl->running)
        return true;

    impl->running = false;

    // Now do the real wait

    return BIFGroupRegistry::GetInstance()->Wait(*this);
}


BackgroundCalcImpl::BackgroundCalcImpl()
 : executer(0, 0, sites)
{
    running = false;
}


BackgroundCalcImpl::~BackgroundCalcImpl()
{
}

