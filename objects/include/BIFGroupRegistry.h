#pragma once

#include <UnisonVars.h>
#include "BIFGroup.h"
#include "BIFGroupSupport.h"
#include "MtStack.h"
#include <map>
#include <vector>
#include <set>
#include <iostream>


//
// Placeholder, plugins have not yet been defined
class BIFPlugin
{
public:
    std::string bifName;
    std::string className;
    std::string taskFuncName;
    BIFPlugin () {};
    BIFPlugin (std::string const & bifName_arg,std::string const & className_arg, std::string const & taskFuncName_arg) : bifName(bifName_arg), className(className_arg), taskFuncName(taskFuncName_arg) {};
    BIFPlugin (std::string const & pluginName)
    {
        size_t dotPos = pluginName.find ('.');
        size_t colonPos = pluginName.find (":");
        bifName = pluginName.substr (0, dotPos);
        className = pluginName.substr (dotPos+1, colonPos-dotPos+1);
        taskFuncName = pluginName.substr (colonPos+2);
    }
    std::string GetLabel() const
    {
        std::string rval = bifName + "." + taskFuncName;
         return rval;
    }
    bool operator== (const BIFPlugin &other) const { 
        return (bifName == other.bifName && className == other.className && taskFuncName == other.taskFuncName);
    }
    // matches strings of the form instance.taskName
    bool operator== (const std::string &other) const {
        size_t dotPos = other.find ('.');
        std::string otherBIFName = other.substr (0, dotPos);
        std::string otherTaskFuncName = other.substr (dotPos+1);
        return (bifName == otherBIFName && taskFuncName == otherTaskFuncName);
    }
    bool operator< (const BIFPlugin &other) const { 
        if (bifName == other.bifName)
        {
            if (className == other.className)
                return (taskFuncName < other.taskFuncName);
            else
                return (className < other.className);
        }
        else return (bifName < other.bifName);
    }
    friend std::ostream& operator<< (std::ostream &out, const BIFPlugin &plugin) {
        out << plugin.bifName << "." << plugin.className << plugin.taskFuncName;
        return out;
    }
    template<class Archive>
        void serialize(Archive & ar, const unsigned int version)
    {
        ar & bifName;
        ar & className;
        ar & taskFuncName;
    }
};


namespace UTL
{
class BackgroundCalcImpl
{
public:
    BackgroundCalcImpl();
    ~BackgroundCalcImpl();

    bool wait();

    UTL_MT_Stack stack;
    std::string fullTaskName;
    UTL::ArrayOfBasicVar arguments;
    std::vector<UTL::ArrayOfBasicVar> vars;
    std::vector<std::pair<bool, UTL::ArrayOfBasicVar*> > sites;
    std::vector<ArgType> direction;
    const BasicVar *args[20];
    ExecuteTaskThread executer;
    bool running;
};
}


class BIFGroupRegistry
{
public:
    class BIFTaskWrapper
    {
    public:
        std::string taskName;
        taskPtr task;
        taskSpecPtr taskSpec;
        taskDescPtr taskDesc;
        taskModePtr taskMode;

        BIFTaskWrapper();
        BIFTaskWrapper (std::string const & taskName_arg, taskPtr task_arg, taskSpecPtr taskSpec_arg, taskDescPtr taskDesc_arg, taskModePtr taskMode_arg) : taskName (taskName_arg), task(task_arg), taskSpec(taskSpec_arg), taskDesc(taskDesc_arg), taskMode(taskMode_arg) {};
        friend std::ostream &operator<< (std::ostream &out, const BIFGroupRegistry::BIFTaskWrapper &data);
    };

    class BIFGroupEntry
    {
    public:
        std::string name;
        std::string className;
        std::string filter;
        std::string sub_filter;
        std::set<BIFGroup *> instances;
        BIFGroupEntry();
        BIFGroupEntry (std::string const & name_arg, std::string const & className_arg, std::string const & filter_arg, std::string const & sub_filter_arg, BIFGroup* instance_arg) :
            name(name_arg), className(className_arg), filter(filter_arg), sub_filter(sub_filter_arg) 
        {
            instances.insert (instance_arg);
        };
        void AddInstance (BIFGroup* instance_arg) { instances.insert (instance_arg); }
        void RemoveInstance (BIFGroup* instance_arg) { instances.erase (instance_arg); }
        friend std::ostream &operator<< (std::ostream &out, const BIFGroupRegistry::BIFGroupEntry &data);
    };

private:
    bool debuggerAttached; // set if the TestTool debugger is attached to utlrt
    std::map<std::string, BIFGroupEntry> bifGroupEntries;
    std::map<std::string, BIFTaskWrapper> bifTaskEntries;
    static BIFGroupRegistry *instance;
    BIFGroupRegistry() : debuggerAttached(false) {}; // private constructor

public:

     ~BIFGroupRegistry() {};
    bool RegisterGroup (std::string const & name_arg, std::string const & className_arg, std::string const & filter_arg, std::string const & sub_filter_arg, BIFGroup* instance_arg);
    bool UnregisterGroup (std::string const & name_arg, BIFGroup* instance_arg);
    bool RegisterTask (std::string const & taskName, taskPtr task, taskSpecPtr taskSpec, taskDescPtr taskDesc, taskModePtr taskMode);
    void clear() { bifGroupEntries.clear(); }
    friend std::ostream &operator<< (std::ostream &out, const BIFGroupRegistry &data);
    static BIFGroupRegistry *GetInstance();
    BIFTaskWrapper GetTask (std::string const & taskName) const;
    taskPtr Task(std::string const & taskName) const;
    taskSpecPtr TaskSpec(std::string const & taskName) const;
    taskDescPtr TaskDesc(std::string const & taskName) const;
    taskModePtr TaskMode(std::string const & taskName) const;

    bool ConvertInputArgs (UTL::ArrayOfBasicVar &arguments, std::string const & taskName, const UTL::BasicVar *arg1, const UTL::BasicVar *arg2, const UTL::BasicVar *arg3, const UTL::BasicVar *arg4, const UTL::BasicVar *arg5, const UTL::BasicVar *arg6, const UTL::BasicVar *arg7, const UTL::BasicVar *arg8, const UTL::BasicVar *arg9, const UTL::BasicVar *arg10, const UTL::BasicVar *arg11, const UTL::BasicVar *arg12, const UTL::BasicVar *arg13, const UTL::BasicVar *arg14, const UTL::BasicVar *arg15, const UTL::BasicVar *arg16, const UTL::BasicVar *arg17, const UTL::BasicVar *arg18, const UTL::BasicVar *arg19, const UTL::BasicVar *arg20) const;
    bool ConvertOutputArgs (UTL::ArrayOfBasicVar &arguments, std::string const & taskName, const UTL::BasicVar *arg1, const UTL::BasicVar *arg2, const UTL::BasicVar *arg3, const UTL::BasicVar *arg4, const UTL::BasicVar *arg5, const UTL::BasicVar *arg6, const UTL::BasicVar *arg7, const UTL::BasicVar *arg8, const UTL::BasicVar *arg9, const UTL::BasicVar *arg10, const UTL::BasicVar *arg11, const UTL::BasicVar *arg12, const UTL::BasicVar *arg13, const UTL::BasicVar *arg14, const UTL::BasicVar *arg15, const UTL::BasicVar *arg16, const UTL::BasicVar *arg17, const UTL::BasicVar *arg18, const UTL::BasicVar *arg19, const UTL::BasicVar *arg20) const;
    bool ExecuteBIFGroupSingle (BIFGroup *instance, std::string const & taskName, UTL::ArrayOfBasicVar &arguments) const;
    bool ExecuteBIFGroupPerSite (BIFGroup *instance, std::string const & taskName, UTL::ArrayOfBasicVar &arguments) const;
    bool ExecuteBIFGroupMTPerSite (BIFGroup *instance, std::string const & taskName, UTL::BackgroundCalcImpl &impl) const;
    bool Execute (BIFGroup *instance, std::string const & taskName, const UTL::BasicVar *arg1, const UTL::BasicVar *arg2 = NULL, const UTL::BasicVar *arg3 = NULL, const UTL::BasicVar *arg4 = NULL, const UTL::BasicVar *arg5 = NULL, const UTL::BasicVar *arg6 = NULL, const UTL::BasicVar *arg7 = NULL, const UTL::BasicVar *arg8 = NULL, const UTL::BasicVar *arg9 = NULL, const UTL::BasicVar *arg10 = NULL, const UTL::BasicVar *arg11 = NULL, const UTL::BasicVar *arg12 = NULL, const UTL::BasicVar *arg13 = NULL, const UTL::BasicVar *arg14 = NULL, const UTL::BasicVar *arg15 = NULL, const UTL::BasicVar *arg16 = NULL, const UTL::BasicVar *arg17 = NULL, const UTL::BasicVar *arg18 = NULL, const UTL::BasicVar *arg19 = NULL, const UTL::BasicVar *arg20 = NULL) const;
    BackgroundCalc Start(BIFGroup *instance, std::string const & taskName, const UTL::BasicVar *arg1, const UTL::BasicVar *arg2 = NULL, const UTL::BasicVar *arg3 = NULL, const UTL::BasicVar *arg4 = NULL, const UTL::BasicVar *arg5 = NULL, const UTL::BasicVar *arg6 = NULL, const UTL::BasicVar *arg7 = NULL, const UTL::BasicVar *arg8 = NULL, const UTL::BasicVar *arg9 = NULL, const UTL::BasicVar *arg10 = NULL, const UTL::BasicVar *arg11 = NULL, const UTL::BasicVar *arg12 = NULL, const UTL::BasicVar *arg13 = NULL, const UTL::BasicVar *arg14 = NULL, const UTL::BasicVar *arg15 = NULL, const UTL::BasicVar *arg16 = NULL, const UTL::BasicVar *arg17 = NULL, const UTL::BasicVar *arg18 = NULL, const UTL::BasicVar *arg19 = NULL, const UTL::BasicVar *arg20 = NULL) const;
    bool Wait(BackgroundCalc calc) const;  // Should not be public ??

    bool CheckDirty (BIFGroup *instance, std::string const & taskName, UTL::ArrayOfBasicVar &arguments) const;
    void CacheResults (BIFGroup *instance, std::string const & taskName, UTL::ArrayOfBasicVar arguments) const;
    std::vector<BIFPlugin> GetPluginsList() const;
    bool ExecutePlugin (BIFPlugin plugin, PluginContext &context, UTL::BasicVar input, UTL::BasicVar &output);

    void SetDebugMode (bool debugModeFlag = true);
    void SetSerialMode (bool serialModeFlag = true);
    void SetInteractiveMode (bool interactiveModeFlag = true); // This does the same as SetSerialMode
    void SetDebuggerAttached (bool isAttached) { debuggerAttached = isAttached; }
    bool GetDebuggerAttached() { return debuggerAttached; }

private:
    void startMTPerSite(BIFGroup *instance, std::string const & taskName, UTL::BackgroundCalcImpl &impl) const;
    bool waitMTPerSite(UTL::BackgroundCalcImpl &impl) const;
};


