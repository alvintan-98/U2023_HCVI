#pragma once

#include <UnisonVars.h>
#include <map>
#include <memory>
#include <vector>



//
// Execution modes for a bif task

enum BIF_GROUP_MODE {
    BIF_GROUP_MT_PER_SITE,  // Multi-threaded per site BIF
    BIF_GROUP_PER_SITE,	    // Serialized per site BIF
    BIF_GROUP_SINGLE	    // Single call interface to BIF
};

//
// This class is used to store the context from which a plugin
// was executed.
class PluginContext
{
public:
    bool isSyntaxMode;        // true for syntax mode, false for debugger mode
    int workspaceHandle;      // syntax mode workspace handle
    int plotHandle;           // syntax mode plot handle
    int dataIndex;            // syntax mode data index
    std::string variableName; // debugger mode variable name
    std::string file;         // debugger mode file name
    int line;                 // debugger mode file line
    int position;             // debugger mode line position
    PluginContext() : workspaceHandle(-1), plotHandle(-1), dataIndex(-1) {}
    template<class Archive>
         void serialize(Archive & ar, const unsigned int version)
    {
        ar & workspaceHandle;
        ar & plotHandle;
        ar & dataIndex;
    }
    void clear() 
    {
        workspaceHandle = -1;
        plotHandle = -1;
        dataIndex = -1;
    }
};


class BIFGroupRegistry;

namespace UTL
{
class BackgroundCalcImpl;
}




class BackgroundCalc
{
public:

    bool WaitForCompletion();

private:
    friend class BIFGroupRegistry;

    std::shared_ptr<UTL::BackgroundCalcImpl> impl;
};


class BIFGroup
{
public:


    BIFGroup (  // this constructor must be called from the derived BIFGroup's constructor
        const UTL::StringS &name,        // the name of this instance of the BIFGroup
        const UTL::StringS &className,   // this string must match the name of the derived BIFGroup class
        const UTL::StringS &filter,      // for future use, a string that can match a filter
        const UTL::StringS &sub_filter   // for future use, a string that can match a filter
                                      );

    BIFGroup (const BIFGroup &);               // copy constructor

    ~BIFGroup();

protected:
    //

    static bool InSerialMode();
    //
    // the user can switch off of this flag in their BIF to enable optional code

    static bool DisplayDebugInfo();
    //
    // override this virtual function to return true if you want to use the cache system in your BIFGroup
    // See the BIFChain class for an example.

    virtual bool UseDirtySystem() const { return false; }
    //
    // If the cache system is in use, this function will reset the InputCache so that the next call to each task executes 
    // unconditionally. Call this function if the BIFGroup modifies local member data that can affect the output.

    void MarkDirty();
    //
    // These functions are a placeholder, the plugin context has not yet been defined. Do not use.
    static UTL::StringS GetWorkspaceName(); // get the workspace name from the context if it exists
    static UTL::StringS GetPlotName();      // get the plot name from the context if it exists
    static UTL::StringS GetDatasetName();   // get the dataset name from the context if it exists
    //

    // Execute functions, one for each number of possible parameters (0-20).

    bool Execute (std::string taskName);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7);  
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19);
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19, const UTL::BasicVar &arg20);


    // Start functions, one for each number of possible parameters (0-20).

    BackgroundCalc Start(std::string taskName);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7);  
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19);
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19, const UTL::BasicVar &arg20);

private:
    BIFGroup();                     // disabled default constructor
    std::string name;               // name of this instance of the class, passed in in the constructor
    std::string className;          // this string must match the name of the class, passed in in the constructor
    std::string filter;             // for future use, a string that can be matched by a filter
    std::string sub_filter;         // for future use, a string that can be matched by a filter
    static PluginContext context;   // placeholder, the plugin context has not been defined
    static void SetContext (PluginContext context);
    std::map<std::string,UTL::ArrayOfBasicVar> argumentCache;  // Cached input and output parameters from last execution for dirty system
    UTL::ArrayOfBasicVarRef GetArgumentCache(std::string taskName) { return argumentCache[taskName]; }

    friend class BIFGroupRegistry;
};

class BIFChain : public BIFGroup
{

public:

    BIFChain (const UTL::StringS &name,
              const UTL::StringS &className,
	      const UTL::StringS &filter,
	      const UTL::StringS &sub_filter) : BIFGroup (name, className, filter, sub_filter) {};

    BIFChain (BIFChain &);

    ~BIFChain() {};

protected:
    virtual bool UseDirtySystem() const { return true; }   // The dirty system is enabled by default.

private:
    BIFChain();                  // disabled default constructor
};

//
// Typedefs for the various callbacks defined by the wrapper class
enum ArgType
{
    ArgTypeInput, 
    ArgTypeOutput,
    ArgTypeCount
};

typedef bool (*taskPtr) (BIFGroup *instance, UTL::ArrayOfBasicVar &arguments );
typedef void (*taskSpecPtr) ( UTL::ArrayOfBasicVar &arguments, std::vector<std::string> &argNames, std::vector<ArgType> &direction );
typedef UTL::StringS (*taskDescPtr) ();
typedef BIF_GROUP_MODE (*taskModePtr) (); 

void UTLRegisterBIFGroupWrapper(std::string taskName, taskPtr task, taskSpecPtr taskSpec, taskDescPtr taskDesc, taskModePtr taskMode);
