#pragma once

#include "cstdio"

#include <UDSDiagSupportConstants.h>
#include <UTLProperty.h>

#if ((__GNUC__ == 4) && (__GNUC_MINOR__ >= 3))
// These forward declarations are reported meaningless by GCC 4.3 and higher
#else
namespace UTL { class PinML; }
#endif


// Forward declaraion of LTXC::DCVAPI::DiagSupportAPI class ===
namespace LTXC   {
namespace DCVAPI {
    class DiagSupportAPI;
}}

class DiagSupportLib;



namespace UDS {

    class UDSTask
    {
    public:
        UDSTask();                              // Init local members
        virtual ~UDSTask(){};                   // Virtual destructor ...not virtual-void dsl

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The InitParams method will be called by the system to tell the Task to read any Task parameters and to 
        // conditionally establish role based characterization parameters. This is done outside the constructor 
        // because the InitParams method will be called again upon a major change of setup such as change of role, 
        // load of a setup list, or change of attribute filters.
        virtual void InitParams() = 0;          // Used to initialize Task data

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The TaskSetup method will be called before the TaskExecute method and is provided to setup the hardware 
        // before start of the test. 
        virtual void TaskSetup() = 0;           // Hardware setup

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The TaskExecute method is the main test entry.
        virtual UDS::DiagStatus TaskExecute() = 0;   // Used to execute a Task

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The TaskCleanup method will be called after the TaskExecute method or upon a reset of the Task. An additional 
        // parameter is supplied to indicate that the service was called by a reset.						
        virtual void TaskCleanup(bool is_reset) = 0; // Cleanup hardware setup

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The UpdateCharParams method will be called upon any update of a characterization parameter in the SMC+. 
        // This is provided as an event to tell the Task that the parameters were changed in case any extra action 
        // is needed such as parameter check.					
        virtual void UpdateCharParams() = 0;        // Used to update Char parameters


    protected:
        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The UDSTask class will supply a set of methods to provide the Task initialization with the mechanisms to obtain 
        // the value of the Task parameters based off the name of the parameter. The API will expect a default value which 
        // is returned when the parameter is not found or the variable type does not match.
        UTL::IntS GetNumTaskParams ();                                        // number of parameters available for this task
        UTL::StringS GetTaskParamName (UTL::IntS index);                      // name of task parameter
        UTL::SV_TYPE GetTaskParamType (UTL::IntS index);                      // type of task parameter
        bool GetTaskParamType (const UTL::StringS &Name, UTL::SV_TYPE &type); // type of task parameter (get by name)
        bool GetTaskParameter(              // will return true if found
                                            const UTL::StringS &Name,        // parameter name
                                            UTL::IntS &Value,            // returned value
                                            const UTL::IntS &Default) const;
        bool GetTaskParameter(              // will return true if found
                                            const UTL::StringS &Name,        // parameter name
                                            UTL::UnsignedS &Value,       // returned value
                                            const UTL::UnsignedS &Default) const;
        bool GetTaskParameter(              // will return true if found
                                            const UTL::StringS &Name,        // parameter name
                                            UTL::FloatS &Value,          // returned value
                                            const UTL::FloatS &Default) const;
        bool GetTaskParameter(              // will return true if found
                                            const UTL::StringS &Name,        // parameter name
                                            UTL::StringS &Value,         // returned value
                                            const UTL::StringS &Default) const;
        bool GetTaskParameter(              // will return true if found
                                            const UTL::StringS &Name,      // parameter name
                                            UTL::BoolS &Value,           // returned value
                                            const UTL::BoolS &Default) const;

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The UDSTask class will supply a set of methods to establish and read parameters that the end user will program.
        // The SMC+ GUI will supply the editor for the parameters. Establishing the parameters has to be done as part of 
        // the Initialize method in order for the parameters to be available to the end user before execution. The software 
        // will call the Update method upon any change by the user. The Task can read the parameters in the Update method 
        // and transfer them to local members or read the parameters upon execution (which may have some overhead time). 
        // The read API will expect a default value which is returned when the parameter is not found or the variable 
        // type does not match.
        UTL::IntS GetNumTaskLimits ();                                        // number of limits available for this task
        UTL::StringS GetTaskLimitName (UTL::IntS index);                      // name of task limit
        UTL::SV_TYPE GetTaskLimitType (UTL::IntS index);                      // type of task limit
        bool GetTaskLimitType (const UTL::StringS &Name, UTL::SV_TYPE &type); // type of task limit (get by name)
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::IntS &Expected,         // Expected value
                                        UTL::IntS &LoLimit,          // Low limit value
                                        UTL::IntS &HiLimit,          // High limit value
                                        const UTL::IntS &ExDef,      // Expect default value
                                        const UTL::IntS &LoDef,      // Low default value
                                        const UTL::IntS &HiDef) const;     // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::UnsignedS &Expected,        // Expected value
                                        UTL::UnsignedS &LoLimit,     // Low limit returned value
                                        UTL::UnsignedS &HiLimit,     // High limit returned value
                                        const UTL::UnsignedS &ExDef,     // Expect default value
                                        const UTL::UnsignedS &LoDef,     // Low default value
                                        const UTL::UnsignedS &HiDef) const;    // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::FloatS &Expected,       // Expected value
                                        UTL::FloatS &LoLimit,        // Low limit returned value
                                        UTL::FloatS &HiLimit,        // High limit returned value
                                        const UTL::FloatS &ExDef,        // Expect default value
                                        const UTL::FloatS &LoDef,        // Low default value
                                        const UTL::FloatS &HiDef) const;       // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::StringS &Expected,      // Expected value
                                        UTL::StringS &LoLimit,       // Low limit returned value
                                        UTL::StringS &HiLimit,       // High limit returned value
                                        const UTL::StringS &ExDef,       // Expect default value
                                        const UTL::StringS &LoDef,       // Low default value
                                        const UTL::StringS &HiDef) const;      // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::IntS &Condition,        // Condition at which Exp, Lo, Hi apply
                                        UTL::IntS &Expected,         // Expected value
                                        UTL::IntS &LoLimit,          // Low limit value
                                        UTL::IntS &HiLimit,          // High limit value
                                        const UTL::IntS &CondDef,    // Condition Default Value
                                        const UTL::IntS &ExDef,      // Expect default value
                                        const UTL::IntS &LoDef,      // Low default value
                                        const UTL::IntS &HiDef) const;     // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,    // Limit Name
                                        UTL::UnsignedS &Condition,   // Condition
                                        UTL::UnsignedS &Expected,    // Expected value
                                        UTL::UnsignedS &LoLimit,     // Low limit returned value
                                        UTL::UnsignedS &HiLimit,     // High limit returned value
                                        const UTL::UnsignedS &CondDef,   // Condition Default Value
                                        const UTL::UnsignedS &ExDef,     // Expect default value
                                        const UTL::UnsignedS &LoDef,     // Low default value
                                        const UTL::UnsignedS &HiDef) const;    // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::FloatS &Condition,      // Condition value
                                        UTL::FloatS &Expected,       // Expected value
                                        UTL::FloatS &LoLimit,        // Low limit returned value
                                        UTL::FloatS &HiLimit,        // High limit returned value
                                        const UTL::FloatS &CondDef,      // Condition default value
                                        const UTL::FloatS &ExDef,        // Expect default value
                                        const UTL::FloatS &LoDef,        // Low default value
                                        const UTL::FloatS &HiDef) const;       // High default value
        bool GetTaskLimits(             // will return true if found
                                        const UTL::StringS &Name,        // Limit Name
                                        UTL::StringS &Condition,     // Condition Value
                                        UTL::StringS &Expected,      // Expected value
                                        UTL::StringS &LoLimit,       // Low limit returned value
                                        UTL::StringS &HiLimit,       // High limit returned value
                                        const UTL::StringS &CondDef,     // Condition default value
                                        const UTL::StringS &ExDef,       // Expect default value
                                        const UTL::StringS &LoDef,       // Low default value
                                        const UTL::StringS &HiDef) const;      // High default value

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The UDSTask class will supply a set of methods to establish and read parameters that the end user will program. 
        // The SMC+ GUI will supply the editor for the parameters. Establishing the parameters has to be done as part of 
        // the Initialize method in order for the parameters to be available to the end user before execution. The software 
        // will call the Update method upon any change by the user. The Task can read the parameters in the Update method 
        // and transfer them to local members or read the parameters upon execution (which may have some overhead time). 
        // The read API will expect a default value which is returned when the parameter is not found or the variable type 
        // does not match.
        UTL::IntS  GetNumCharParams ();                                        // number of parameters available for this char
        UTL::StringS GetCharParamName (UTL::IntS index);                       // name of char parameter
        UTL::SV_TYPE GetCharParamType (UTL::IntS index) const;                 // type of char parameter
        bool GetCharParamType (const UTL::StringS &Name, UTL::SV_TYPE &type) const;// type of char parameter (get by name)
        bool AddCharParameter(              // will return true if found
                                            const UTL::StringS &Name,        // name of parameter
                                            const UTL::StringS &Desc,        // description of parameter
                                            const UTL::BasicVar &Default) const;   // what a clear in GUI will use

        bool GetCharParameter(              // will return true if found
                                            const UTL::StringS &Name,    // parameter name
                                            UTL::IntS &Value) const;     // returned value
        bool GetCharParameter(              // will return true if found
                                            const UTL::StringS &Name,    // parameter name
                                            UTL::UnsignedS &Value) const;// returned value
        bool GetCharParameter(              // will return true if found
                                            const UTL::StringS &Name,    // parameter name
                                            UTL::FloatS &Value) const;   // returned value
        bool GetCharParameter(              // will return true if found
                                            const UTL::StringS &Name,    // parameter name
                                            UTL::BoolS &Value) const;    // returned value
        bool GetCharParameter(              // will return true if found
                                            const UTL::StringS &Name,    // parameter name
                                            UTL::StringS &Value) const;  // returned value

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // All Global Options will be made available to the Diagnostic Task as static members of the UDSTask. This is done as 
        // a wrapper layer to the Global Options. This concept is using shared memory to communicate the Global Options from 
        // the SMC+ process to the utlrt process but we may deprecate shared memory over time. It is also a requirement to 
        // keep enVision based include files out of the Unison generic layers.
        static DiagRoles GetUserRole();     // user role being used
        static bool GetFactoryMode();       // OpVar FactoryMode is on/off
        static UDS::DlogLevel GetDlogLevel();    // Datalog collection
        static bool GetBinaryDlog();        // Dlog to STDF
        static bool GetHaltOnFail();        // halt execution on fail
        static bool GetBreakOnFail();       // break on fail enable
        static bool GetBreakOnTask();       // break on task for current task
        static UTL::StringS GetBreakOnTestID();     // break on TestID number string
        static bool GetBreakEnable();         // breakEnable on/off
        static double GetBreakOnPercentLimits(); // break when measurement value is > the percentage value
        static unsigned GetLoopCount();     // running loop count

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // Inventory and configuration setups will be made available to the Diagnostic Task in the form of internal Unison pin groups. 
        // This way the Diagnostic Task will have a single interface to the present inventory setting and a single interface to the 
        // results of the configuration settings made in the SMC+ Configuration panel. The internal Unison pin group is used because 
        // it supplies both Pin (DUT pin) perspective as well as Resource perspective including slot and slot channel. The Unison 
        // internal pin group also supports a set of features for iterating the pins, filtering by hardware type, and pin positioned 
        // data iterating for variables indexed by pin index.

        // Inventory Access									
        static const utl_IPinML GetInventoryPins(); // Get all pins in inventory									
        static const utl_IPinML GetTaskInventoryPins(); // Get all pins that match the Hardware Type Attribute in Task Description 

        // Configuration Access					
        static const utl_IPinML GetConfiguredPins();    // Get all configured pins
        static const utl_IPinML GetTaskConfiguredPins();// Get all pins that match the Hardware Type Attribute in Task Description
        static const utl_IPinML GetTaskFilteredPins();  // Return a pre-filtered group of pins

    private:
        UTL::StringS InternalName;           // internal Task name
        UTL::StringS ExternalName;           // name shown in SMC+
        UTL::StringS Description;            // string describing task function
        UDS::DiagStatus taskStatus;          // pass, fail, done, etc.
        UTL::StringS STDFName;               // STDF file name
        static UDSTask *currentTask;

        void SetInternalName(const UTL::StringS &name) { InternalName = name; };
        void SetSTDFName(const UTL::StringS &name) { STDFName = name; };
        void InitTask (const UTL::StringS name, const UTL::StringS externalName, const UTL::StringS stdf, const UTL::StringS desc) {
            InternalName = name;
            ExternalName = externalName;
            STDFName = stdf;
            Description = desc;
        }
        static void SetCurrentTask (UDSTask *task) { currentTask = task; }
        void SetStatus (UDS::DiagStatus status);

    protected:
        // Provided so task source can define instead of file
        void SetExternalName(const UTL::StringS &name) { ExternalName = name; };
        void SetDescription(const UTL::StringS &name) { Description = name; };
        utl_HWAttr GetTaskHWAttr() const;            // primary HWattr
        utl_HWAttr GetTaskAssociatedHWAttr() const;  // Associated pins HWattr

    public:
        const UTL::StringS &GetInternalName() const { return InternalName; };
        const UTL::StringS &GetExternalName() const { return ExternalName; };
        const UTL::StringS &GetDescription() const { return Description; };
        UDS::DiagStatus GetStatus() const { return taskStatus; };
        const UTL::StringS &GetSTDFName() const { return STDFName; };
        const UTL::StringS GetHardwareTypeNames() const;
        const UTL::StringS GetAssociatedHwTypeNames() const;

        const UTL::StringS GetAttributes() const;

        // 3PTODO:  Mark will provide an implementation for this.
       void DcvDispatch(UTL_DISPATCH_ACTION action,
               const UTL::StringS        taskName,
               const UTL::StringS        libName,
               const utl_IPinML&         iPins,
               const UTL::StringS        hardwareType);

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // The following is provided so external services such as the Diagnostic datalogger and the
        // DiagnosticSupport class can get access to the methods on this class.
        static const UDSTask *GetCurrentTask() { return currentTask; };

    friend class UDIAGS_ControlLayer;       // Abstraction class
    friend class ::DiagSupportLib;
    friend class LTXC::DCVAPI::DiagSupportAPI;
    }; // class UDSTask
}; // namespace UDS
    //
// one of the following macros should be invoked for each derived UDSTask class. Normally you will want to use the
// first macro. If for some reason, you wish the class name specified in the Task XML file to be different from
// the actual class name, you can use the second macro.
#define UDSTASK_CLASS(classname) \
	extern "C" UDS::UDSTask *Instantiate##classname(); \
	UDS::UDSTask *Instantiate##classname() { return new classname();}

#define UDSTASK_CLASS_XML(classname, xmlname) \
	extern "C" UDS::UDSTask *Instantiate##xmlname(); \
	UDS::UDSTask *Instantiate##xmlname() { return new classname();}

