#pragma once

#include <UnisonVars.h>
#include <map>
#include <memory>
#include <vector>

/** @file
@brief Defines BIFGroup and BIFChain classes */
/** @defgroup BIFGroupAPIs BIFGroup User-Defined Functions
@{
@ingroup ObjectAccess
@par Description

Unison software allows the creation of user-defined math and data 
functions that are:
- defined as multisite
- coded as single-site tasks
- execute multisite and multithreaded, automatically

This makes it relatively easy to create math routines which are 
unique for your situation, but run in a way to take full advantage
of the workstation multiple processors. 

The Unison software uses the BIFGroup (BIF stands for built-in
function) and related BIFChain to implement this feature. The 
user implementation of BIFgroups requires the use of specific
pragmas in the user code. For more information on how to use and
implement BIFGroup and BIFChain functions, see
<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Unison_Test_Language&topic=section_BIFGroup"> 
"BIFGroup for User-Defined Functions"</a>

@par Restrictions

Because the task implementation functions can be called by the 
multi-threaded engine, there are restrictions to what services are 
available when running in multi-threaded mode. The restrictions are 
required to keep the routine multi-thread safe. These restrictions 
include:
- No access to Unison drivers
- No access to BIF versions that contain "M" variables in the API
- Read only access to Unison objects
- Read only access to Global variables
- Limited access by the IDE debugger
- Limited access to output stream
- Limited access to Plot APIs

@par Example Code

Example BIFGroup code, along with the required pragmas, can be found in
$LTXHOME/unison/ltx/include/DigRf3g.h and 
$LTXHOME/unison/ltx/methods/LTXCBIFGroups/DigRf3g.cpp.
*/
//
// Execution modes for a bif task
/**
@brief
Set the BIFGroup execution mode.
@details
These enum settings set the execution mode for the BIFGroup or BIFChain
when the Execute() call is made.
They are used in the BIFGroupTask pragma in the BIFGroup or BIFChain .h
file.

For example,
@code
#pragma UTL BIFGroupTask CreatePacketsTask "Digrf3g encode" BIF_GROUP_MT_PER_SITE
@endcode
*/
enum BIF_GROUP_MODE {
    BIF_GROUP_MT_PER_SITE,  ///< Multi-threaded per site BIF
    BIF_GROUP_PER_SITE,	    ///< Serialized per site BIF
    BIF_GROUP_SINGLE	    ///< Single call interface to BIF
};
/** @} */
/** @cond OMIT */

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
/** @endcond */


class BIFGroupRegistry;

namespace UTL
{
class BackgroundCalcImpl;
}


/** @addtogroup BIFGroupAPIs 
@{
*/
/** @brief Defines derivable class used for @ref BIFGroupAPIs
 *
 * An instance of this class is returned when a BIFGroup::Start method is
 * called to execute a BIFGroup in the background. It's sole purpose is to
 * permit the caller, sometime in the future, to wait for the background
 * execution to complete.
*/
class BackgroundCalc
{
public:
    /**
     * Wait for the BIFGroup, which is running in the background, to complete.
    */
    bool WaitForCompletion();

private:
    friend class BIFGroupRegistry;

    std::shared_ptr<UTL::BackgroundCalcImpl> impl;
};
/** @} */


/** @brief Defines derivable class used for @ref BIFGroupAPIs */
class BIFGroup
{
public:
/** @addtogroup BIFGroupAPIs 
@{
*/
    /**
    @anchor BIFGroup_constructor
    @par Synopsis
    
    - BIFGroup (name, className, filter, sub_filter);
    
    @par BIFGroup Constructor
            
    This constructor must be called from the derived BIFGroup constructor.
    
    @par Example
    
    @code
// Constructor for DigRf3g_GROUP, invokes the BIFGroup constructor to 
// register this class with the system
DigRf3g_GROUP::DigRf3g_GROUP () : BIFGroup("MyDigRf3gGroup", "DigRf3g_GROUP", "Encoder", "Stuff")
{
}
	@endcode
    */
    BIFGroup (  // this constructor must be called from the derived BIFGroup's constructor
        const UTL::StringS &name,        ///< the name of this instance of the BIFGroup
        const UTL::StringS &className,   ///< this string must match the name of the derived BIFGroup class
        const UTL::StringS &filter,      ///< for future use, a string that can match a filter
        const UTL::StringS &sub_filter   ///< for future use, a string that can match a filter
                                      );
    /**
    @par Synopsis
    
    - BIFGroup (BIFGroup &);
    
    @par Description
            
    BIFGroup copy constructor
            
	@sa
            
    - @ref BIFGroup_constructor "BIFGroup(name, className, filter, sub_filter)" - BIFGroup constructor   
    */
    BIFGroup (const BIFGroup &);               // copy constructor
    /**
    @par Synopsis
    
    - ~BIFGroup ();
    
    @par Description
            
    BIFGroup destructor
            
	@sa
            
    - @ref BIFGroup_constructor "BIFGroup(name, className, filter, sub_filter)" - BIFGroup constructor   
    */
    ~BIFGroup();

protected:
    //
    /**
    @par Synopsis
    
    - bool InSerialMode();
    
    @par Description
    
    This API reads the setting of the Test Tool Services "BIFGroup
    Serial Mode" menu item. When run in Serial Mode,
    multi-threaded BIFs execute serially in the main executive thread.

    @note BIFGroup BIFs are also run in single-thread execution if the
    @ref PerfTune "Performance Tuning" is turned off in the TestTool
    Services menu.
            
    @sa
            
    - DisplayDebugInfo() - detect Test Tool Services "BIFGroup Debug Mode"
    */
    static bool InSerialMode();
    //
    // the user can switch off of this flag in their BIF to enable optional code
    /**
    @par Synopsis
    
    - bool DisplayDebugInfo();
    
    @par Description
    
    This API reads the setting of the Test Tool Services "BIFGroup Debug Mode"
    menu item. The code in the BIFGroup can enable optional debug aids, such as
    waveform plots or print statements, when this flag is true.
    */
    static bool DisplayDebugInfo();
    //
    // override this virtual function to return true if you want to use the cache system in your BIFGroup
    // See the BIFChain class for an example.
    /**
    @par Synopsis
    
    - UseDirtySystem()
    
    @par Description
    
    By default, the dirty system is turned off for BIFGroup calls, but turned on for 
    BIFChain. The user-defined BIFGroup or BIFChain can override the defaults
    by redefining the API in their .h file.
    
    @code
protected:
    bool UseDirtySystem() const { return false; }
    @endcode
    or    
    @code
protected:
    bool UseDirtySystem() const { return true; }
    @endcode    
    
    @sa
    
    - MarkDirty() - reset the dirty system
    */
    virtual bool UseDirtySystem() const { return false; }
    //
    // If the cache system is in use, this function will reset the InputCache so that the next call to each task executes 
    // unconditionally. Call this function if the BIFGroup modifies local member data that can affect the output.
    /**
    @par Synopsis
    
    - MarkDirty();
    
    @par Description
            
    If the cache system is in use, this function will reset the
    input cache so that the next call to each task executes
    unconditionally. Call this function if the BIFGroup modifies local
    member data that can affect the output.

    @sa
            
    - UseDirtySystem() - define to use or not use the dirty system.
    */
    void MarkDirty();
	/** @} */
    /** @cond OMIT */
    //
    // These functions are a placeholder, the plugin context has not yet been defined. Do not use.
    static UTL::StringS GetWorkspaceName(); // get the workspace name from the context if it exists
    static UTL::StringS GetPlotName();      // get the plot name from the context if it exists
    static UTL::StringS GetDatasetName();   // get the dataset name from the context if it exists
    //
    /** @endcond */
    /** @addtogroup BIFGroupAPIs 
    @{
    */
    // Execute functions, one for each number of possible parameters (0-20).
    /**
    @par Synopsis
    
    - bool Execute(taskName, optional args);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS taskName }
         @cell{ I }
         @cell{ The name of a single-site API }
      @endrow
      @startrow
         @cell{ BasicVar args }
         @cell{ I }
         @cell{ Arguments passed to the single-site API }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ bool }
         @cell{ O }
         @cell{ Return status combined for all sites }
      @endrow
    @endtable
    
    @par Description
            
    This routine executes the single-site task API named by taskName,
    passing to it the optional list of arguments. Execute calls the task
    implementation function for each site; multisite arguments are
    decomposed to the single-site variable within each associated site.

    Execution will be multi-threaded or not, depending upon the setting
    of the execution mode #BIF_GROUP_MODE set in the BIFGroupTask
    pragma. Execution is also serialized and not multi-threaded if
    either TestTool Services "BIFGroup Serial Mode" or "BIFGroup
    Debug Mode" menu item is turned on.

    The single-site API may have 0 to 20 arguments, but any
    arguments must be structured variables and cannot be "M" multisite.
    It must return a bool, which is usually interpreted as true for
    success.   

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ taskName }
         @cell{ Name of the single-site task API to be executed }
      @endrow
      @startrow
         @cell{ arg1 through arg20 }
         @cell{ Structured variable arguments (which can be multisite) to be passed to the single-site task API to be executed. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns bool true if the single-site task API returned true 
                 for all sites\, false otherwise. }
      @endrow
    @endtable
              
    @par Example
              
    @code
// from DigRf3g.h
// multisite API
bool DecodePackets(UnsignedM1D packets, UnsignedS word_width, UnsignedM1D &iq);
#pragma UTL BIFGroupTask DecodePacketsTask "Digrf3g decode" BIF_GROUP_MT_PER_SITE
// single-site task
bool DecodePacketsTask(UnsignedS1D packets, UnsignedS word_width, UnsignedS1D &iq);
      
// from DigRf3g.cpp
// multisite API implementation
bool DigRf3g_GROUP::DecodePackets(UnsignedM1D packets, UnsignedS word_width, UnsignedM1D &iq)
{
    bool rval = Execute ("DecodePacketsTask", packets, word_width, iq);
    return rval;
}
    @endcode

    */
    bool Execute (std::string taskName);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7);  
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19);
    /** See Execute(). */
    bool Execute (std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19, const UTL::BasicVar &arg20);
/** @} */

    /** @addtogroup BIFGroupAPIs 
    @{
    */
    // Start functions, one for each number of possible parameters (0-20).
    /**
    @par Synopsis
    
    - BackgroundCalc Start(taskName, optional args);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS taskName }
         @cell{ I }
         @cell{ The name of a single-site API }
      @endrow
      @startrow
         @cell{ BasicVar args }
         @cell{ I }
         @cell{ Arguments passed to the single-site API }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ bool }
         @cell{ O }
         @cell{ Return status combined for all sites }
      @endrow
    @endtable
    
    @par Description
            
    This routine begins execution of the single-site task API named by taskName,
    passing to it the optional list of arguments. Execute calls the task
    implementation function for each site; multisite arguments are
    decomposed to the single-site variable within each associated site.

    Execution will be multi-threaded except when
    either TestTool Services "BIFGroup Serial Mode" or "BIFGroup
    Debug Mode" menu item is turned on.

    The single-site API may have 0 to 20 arguments, but any
    arguments must be structured variables and cannot be "M" multisite.
    It must return a bool, which is usually interpreted as true for
    success.   

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ taskName }
         @cell{ Name of the single-site task API to be executed }
      @endrow
      @startrow
         @cell{ arg1 through arg20 }
         @cell{ Structured variable arguments (which can be multisite) to be passed to the single-site task API to be executed. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns an object that can be waited on. }
      @endrow
    @endtable
              
    @par Example
              
    @code
// from DigRf3g.h
// multisite API
bool DecodePackets(UnsignedM1D packets, UnsignedS word_width, UnsignedM1D &iq);
#pragma UTL BIFGroupTask DecodePacketsTask "Digrf3g decode" BIF_GROUP_MT_PER_SITE
// single-site task
bool DecodePacketsTask(UnsignedS1D packets, UnsignedS word_width, UnsignedS1D &iq);
      
// from DigRf3g.cpp
// multisite API implementation
bool DigRf3g_GROUP::DecodePackets(UnsignedM1D packets, UnsignedS word_width, UnsignedM1D &iq)
{
    BackgroundCalc bgc = Start("DecodePacketsTask", packets, word_width, iq);
    return bgc.WaitForCompletion();
}
    @endcode

    */
    BackgroundCalc Start(std::string taskName);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7);  
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19);
    /** See Start(). */
    BackgroundCalc Start(std::string taskName, const UTL::BasicVar &arg1, const UTL::BasicVar &arg2, const UTL::BasicVar &arg3, const UTL::BasicVar &arg4, const UTL::BasicVar &arg5, const UTL::BasicVar &arg6, const UTL::BasicVar &arg7, const UTL::BasicVar &arg8, const UTL::BasicVar &arg9, const UTL::BasicVar &arg10, const UTL::BasicVar &arg11, const UTL::BasicVar &arg12, const UTL::BasicVar &arg13, const UTL::BasicVar &arg14, const UTL::BasicVar &arg15, const UTL::BasicVar &arg16, const UTL::BasicVar &arg17, const UTL::BasicVar &arg18, const UTL::BasicVar &arg19, const UTL::BasicVar &arg20);
/** @} */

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

/** @brief Defines derivable class used for @ref BIFChainAPIs */
class BIFChain : public BIFGroup
{
/** @defgroup BIFChainAPIs BIFChain Chain of BIFGroup User-Defined Functions
@{
@ingroup ObjectAccess
@par BIFChain Class

This class is much like BIFGroup, and is derived from it, but it is 
meant for chained calls to BIFGroup tasks. The dirty system is enabled 
by default.
*/
public:
    /**
    @anchor BIFChain_constructor
    @par Synopsis
    
    - BIFChain (name, className, filter, sub_filter);
    
    @par BIFChain Constructor
            
    This constructor must be called from the derived BIFChain constructor.
    
    @param name the   name of this instance of the BIFChain
    @param className  this string must match the name of the derived BIFChain class
    @param filter     for future use, a string that can match a filter
    @param sub_filter for future use, a string that can match a filter

    @par Example

    @code
// Constructor for DigRf3g_CHAIN
DigRf3g_CHAIN () : BIFChain("MyDigRf3gChain", "DigRf3g_CHAIN", "Encoder", "Stuff"){};
    @endcode
            
    */
    BIFChain (const UTL::StringS &name,
              const UTL::StringS &className,
	      const UTL::StringS &filter,
	      const UTL::StringS &sub_filter) : BIFGroup (name, className, filter, sub_filter) {};
    /**
    @par Synopsis
    
    - BIFChain (BIFChain &);
    
    @par Description
            
    BIFChain copy constructor

	@sa
            
    @ref BIFChain_constructor "BIFChain (name, className, filter, sub_filter)" - BIFChain constructor   
    */
    BIFChain (BIFChain &);
    /**
    @par Synopsis
    
    - ~BIFChain ();
    
    @par Description
            
    BIFChain destructor
            
	@sa
            
    @ref BIFChain_constructor "BIFChain (name, className, filter, sub_filter)" - BIFChain constructor   
    */
    ~BIFChain() {};

protected:
    /** See BIFGroup::UseDirtySystem() */
    virtual bool UseDirtySystem() const { return true; }   ///< The dirty system is enabled by default.
/** @} */

private:
    BIFChain();                  // disabled default constructor
};
/** @cond OMIT */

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
/** @endcond */
