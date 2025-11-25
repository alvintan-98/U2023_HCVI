// *************************************************************************************
//  Module      : CoreFamily.h
//  Description : CoreFamily class include file for Unison test method support
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef COREFAMILY_H
#define COREFAMILY_H

#include <Unison.h>
#include <TMFamily.h>


namespace LTXC
{
    /** @file
    @brief Defines CoreFamily base class for all Unison test methods */
    /** @brief Base class for all Unison test methods */
    class CoreFamily : public TMFamily
    {
     public:
        /** @defgroup CoreTMEnums Common Test Method Enums
        @ingroup MethodCommonArgs
        @{
        */
        enum LIMITS_TYPE_ENUM { 
            USE_LOCAL_LIMITS, ///< Use high and low limit parameters
            USE_LIMIT_STRUCT  ///< Use LimitStruct objects for all limits
            };
        /** @} */
     protected:
             
        CoreFamily();
        virtual ~CoreFamily() { }

        TM_RETURN DoAction(TM_ACTION action);

        // derived test method entry points
        // method entry points
        /** @defgroup Method_Entry_Points Method Entry Points
        @{
        @ingroup Method_Create

        Unison Test methods are executed from a 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_TestTool">Test Tool</a>       
        block. The Test
        executes method entry points. Once the Initialization and the
        ParamChecks have all passed at least once, the method Execute is
        run every time and performs the body of the task.

        */
        /** 
        @par Synopsis
        
        - TM_RETURN Execute();
        - TM_RETURN Execute(Phase);
        
        @par Execute Entry Point

        The Execute entry point is the routine which is run for every
        device. The Execute entry point is run only after the
        Initialize entry point has run once since the last ParamCheck
        execution.

        The Execute entry point returns a value of type enumeration
        #TM_RETURN.

        The Execute entry point can perform its tasks, and optionally
        set the Value and or the Result for the Test block. When the
        method sets the Value or the Result, the new values appear in
        these fields in the TestTool block display, if the user has not
        jammed them with fixed values. The Value may be set to any
        value of any structured variable type. The Result may be set to
        any value of EnumM #TM_RESULT.

        If the method sets the Value, the user may optionally set the
        Result by using an expression in the Result cell, typically
        based on the Value returned. Similarly the Value field can be
        set using an expression based upon the Result.

        The method sets the Value field by using the SetValue()
        function, and sets the Result field using SetResult().
        
        @par Concurrent Test Phase
        
        When the method is set up to support Concurrent Test phases, the 
        phase number (an odd number from 1 up to the number set by 
        SetNumPhases() in the method constructor) is passed in from the 
        ConcurrentTestGroup. The method execute gets called once for 
        each phase in order starting at phase == 1.
        
        When not running as a Concurrent Test, the phase argument is set
        to zero. When creating the method to support Concurrent Test,
        the method should be written to support phase == 0 as running
        the whole test in one execution without  concurrency. 

        */
        virtual TM_RETURN Execute() = 0;
        /** See @ref Execute() */
        virtual TM_RETURN Execute(IntS Phase);
        /** 
        @par ParamCheck Entry Point

        The intent of ParamCheck is to examine the values the user has
        inserted and make sure they are valid values for use in the
        method. ParamCheck is also used to check relationships
        between argument values, to be sure the arguments entered can
        be handled by the method execution.

        @par Driver Calls

        The ParamCheck also provides an opportunity to test the user
        values passed into the method by using them in the same driver
        calls used in the Execute entry point. The drivers know that it
        is a call from ParamCheck and test the values for
        validity without actually changing the hardware settings. No
        validity checking is required to be coded into the method for
        instrument ranges, maximum and minimum values, pin types, etc.,
        because the driver code is already testing for validity. If
        there are errors detected in the driver code, the errors are
        posted from the driver, not the method.
        
        @par Code Execution

        The ParamCheck entry point is immediately executed every time a
        user of the method makes a change to an argument value in any of
        the method cells in the TestTool block.

        If the ParamCheck fails for any reason an error is popped to
        the user. A fail is when the return value is not true, or if
        ParamCheck() executes ERR.ReportError().

        The ParamCheck will also execute with every program run, unless
        it returns a pass (true) result on all active sites. In normal
        circumstances when the program coding is done and argument
        values are not changing, the ParamCheck runs with the first
        execution of the program and then never again. It is run before
        the Initialize entry point.

        The ParamCheck entry point is also called with every device
        execution, to allow proper setup, if any of the method
        arguments vary with each run. If there are no runtime-variant
        arguments, the ParamCheck is only run once if it passes
        (returns true) on all active sites.

        The ParamCheck routine is not required, and the Core Family
        implementation supplies a pass (true) if the entry point is 
        omitted.
        */
        virtual BoolM     ParamCheck() { return BoolM(true); }
        /** 
        @par Initialize Entry Point
        
        The Initialize routine is run once after all of the arguments
        have been checked in ParamCheck, in the first run of the
        program. There is an interlock, such that if any method
        arguments are edited in the TestTool, ParamCheck is run again,
        and Initialize is run again in the next device run. This allows
        the Initialize to adjust internal variables in reaction to the
        argument values that changed. The Initialize routine is not run
        if the ParamCheck fails.

        The Initialize entry point is also called with every device
        execution, to allow proper setup, if any of the method
        arguments vary with each run. If there are no runtime-variant
        arguments, the Initialize is only run once if it passes
        (returns true) on all active sites.

        A runtime-variant argument can cause Initialize to run every
        time even if the argument is hidden by means of display-if.

        If the Initialize() fails for any reason an error is popped to
        the user. A fail is when the return value is not true, or if
        Initialize() executes ERR.ReportError().

        Initialize is typically used to set instance-specific
        variables, and other one-time-only set-up activities, which
        have a dependency on the user-entered argument values. Set-ups
        which are independent of user values can and should be
        performed in the method constructor.

        The Initialize routine is not required, and the Core Family
        implementation supplies a pass (true) if the entry point is
        omitted.

        */
        virtual BoolM     Initialize() { return BoolM(true); }
        /** @} */

        // service routines
        /** @defgroup Method_Service Method Helper Routines
        @{
        @ingroup Method_Create
        These are routines which may be useful to someone writing a test
        method.
        */
        /**
        AnalysisPinsMeasurements is used to filter a measurement made
        on a superset of pins, and return just the measurement results limited to
        and sorted by the analysis_pins.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PinML analysis_pins }
                 @cell{ I }
                 @cell{ Pin group to get the measurements of }
              @endrow
              @startrow
                 @cell{ FloatM1D per_pin_measurements }
                 @cell{ I }
                 @cell{ Measured results for all TestPins }
              @endrow
              @startrow
                 @cell{ FloatM1D }
                 @cell{ O Return }
                 @cell{ Measured results for just analysis_pins }
              @endrow
            @endtable

        */
        FloatM1D  AnalysisPinsMeasurements(const PinML analysis_pins, const FloatM1D per_pin_measurements);
        /** @} */
        typedef EnumS<SV_CONFIG> VarConfigS;
        /** @defgroup Method_Service Method Helper Routines
        @{
        @ingroup Method_Create
        */
        /**
        Each of the Unison-supplied methods accept user-supplied FunctionCall
        objects to be executed at various points in the method code. The methods
        can do extra processing on FunctionCall objects of certain signatures,
        such as when they return a multisite TM_RESULT. The CheckReturnType
        routine is used to compare the type and configuration of the FunctionCall
        return type to see if it matches a particular type.
        
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ FunctionCall &func }
                 @cell{ I }
                 @cell{ FunctionCall object to be checked for return type }
              @endrow
              @startrow
                 @cell{ VarTypeS expected_type }
                 @cell{ I }
                 @cell{ The structured variable type to check for\, of type #SV_TYPE. }
              @endrow
              @startrow
                 @cell{ VarConfigS expected_config }
                 @cell{ I }
                 @cell{ The structured variable configuration to check for\, of type #SV_CONFIG. }
              @endrow
              @startrow
                 @cell{ StringS expected_name }
                 @cell{ I }
                 @cell{ The return variable name to check for. }
              @endrow
              @startrow
                 @cell{ BoolS }
                 @cell{ O Return }
                 @cell{ The comparison result\, true if there is a match. }
              @endrow
            @endtable
        
        A comparison parameter will be skipped if #UTL_VOID is entered
        for expected_type or expected_config, the name match will be
        skipped if expected_name is empty.
                      
        @par Example

        @code
if (!(CheckReturnType(StepResultFunction, SV_BOOL, SV_SCALAR_M, ""))) {
    param_check_status = false;
    error_message = "StepResultFunction does not have a return type of BoolM.";
    ERR.ReportError(ERR_INVALID_PARAMETER, error_message, UTL_VOID, NO_SITES, UTL_VOID);
}                      
        @endcode
        */
        BoolS     CheckReturnType(const FunctionCall &func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const;
        /** @} */

        // Simulated parameter result support functions
        // These functions are to be converted to UserFunctions when the infrastructure is available
        // Note: the BoolS enable in the following 3 functions is to be replaced by an Expr when available
     public:
         StringS FormatBreakpointMessage(const StringS TestName, const StringS EventName, const StringS MethodMessage, const StringS ExtraMessage, const TMResultM result_break);
     protected:
        static PintypeTypeS1D DIGITAL_PINS;
        static PintypeTypeS1D POWER_PINS;
        static PintypeTypeS1D VI_PINS;
        static PintypeTypeS1D RESOURCE_PINS;
        static PintypeTypeS1D CBIT_PINS;
        static PintypeTypeS1D DSP_PINS;
        static PintypeTypeS1D SERDES_PINS;
        static PintypeTypeS1D TMU_PINS;
     private:
    };

    /** @defgroup Method_Cell Test Block Cell User Functions
    @{
    @ingroup Methods
    These routines can be inserted into Test Block and other expression cells,
    to provide pseudo-random test inputs or results.
    */
    /**    
    RandomizedOffset returns the set of default values plus a random
    selection from the return_offset array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS enable }
         @cell{ I }
         @cell{ 
                - If false\, default_value is returned unmodified.
                - if true\, default_value is returned with random 
                 values from return_offset added to each element.}
      @endrow
      @startrow
         @cell{ FloatS1D default_value }
         @cell{ I }
         @cell{ Set of values to be modified. }
      @endrow
      @startrow
         @cell{ FloatS1D return_ratios }
         @cell{ I }
         @cell{ A set of positive values\, one per return_offset. The ratio of each value
                 to the total of all values sets the probability of a given return_offset
                 value being added to the default_value. }
      @endrow
      @startrow
         @cell{ FloatS1D return_offset }
         @cell{ I }
         @cell{ A set of values that is selected from at random\, to be added to each element 
                 of the default_values. Must be the same size as return_ratios. }
      @endrow
      @startrow
         @cell{ FloatS1D }
         @cell{ O Return }
         @cell{ Return array of default_values plus random values selected
                from return_offset. }
      @endrow
    @endtable
    
    For example, 
    - enable = true
    - default_value = { 1, 4, 8, 16 }
    - return_ratios = { 3, 2, 1 } (1st return_offset element is 3 times more likely to appear than 3rd)
    - return_offset = { 0.3, 0.5, 0.1 }
    
    might return over multiple executions:
    - 1.3, 4.3, 8.1, 16.3
    - 1.3, 4.6, 8.3, 16.6
    - 1.6, 4.3, 8.3, 16.6    
    */
    FloatS1D RandomizedOffset( BoolS enable, FloatS1D default_value, FloatS1D return_ratios, FloatS1D return_offset);
    /**    
    RandomizedMultiple returns the default values with each element
    multiplied by a random selection from the return_multiple array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS enable }
         @cell{ I }
         @cell{ 
                - If false\, default_value is returned unmodified.
                - if true\, default_value is returned with random 
                 values from return_offset added to each element.}
      @endrow
      @startrow
         @cell{ FloatS1D default_value }
         @cell{ I }
         @cell{ Set of values to be modified. }
      @endrow
      @startrow
         @cell{ FloatS1D return_ratios }
         @cell{ I }
         @cell{ A set of positive values\, one per return_offset. The ratio of each value
                 to the total of all values sets the probability of a given return_offset
                 value being multiplied times the default_value. }
      @endrow
      @startrow
         @cell{ FloatS1D return_multiple }
         @cell{ I }
         @cell{ A set of values that is selected from at random\, to multiply each element 
                 of the default_values by. Must be the same size as return_ratios. }
      @endrow
      @startrow
         @cell{ FloatS1D }
         @cell{ O Return }
         @cell{ Return array of default_values times random values selected
                from return_multiple. }
      @endrow
    @endtable
    
    For example, 
    - enable = true
    - default_value = { 1, 4, 8, 16 }
    - return_ratios = { 3, 2, 1 } (1st return_multiple element is 3 times more likely to multiply than 3rd)
    - return_offset = { 5, 3, 7 }
    
    might return over multiple executions:
    - 3, 20, 24, 48
    - 5, 28, 24, 112
    - 3, 12, 40, 48    
    */
    FloatS1D  RandomizedMultiple(BoolS enable, FloatS1D default_value, FloatS1D return_ratios, FloatS1D return_multiple);
    /**    
    RandomizedTestResult returns a random test result 
    selection from the return_values array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BoolS enable }
         @cell{ I }
         @cell{ 
                - If false\, default_value is returned unmodified.
                - if true\, default_value is returned with values selected 
                 at random from return_values.}
      @endrow
      @startrow
         @cell{ TMResultS default_value }
         @cell{ I }
         @cell{ Value returned if enable is false. }
      @endrow
      @startrow
         @cell{ FloatS1D return_ratios }
         @cell{ I }
         @cell{ A set of positive values\, one per return_values. The ratio of each value
                 to the total of all values sets the probability of a given return_values
                 value being returned. }
      @endrow
      @startrow
         @cell{ FloatS1D return_values }
         @cell{ I }
         @cell{ A set of values that is selected from at random\, to be the returned value. 
                 Must be the same size as return_ratios. }
      @endrow
      @startrow
         @cell{ TMResultS }
         @cell{ O Return }
         @cell{ Return value selected at random from return_values. }
      @endrow
    @endtable
    
    For example, 
    - enable = true
    - default_value = TM_PASS
    - return_ratios = { 3, 2, 1 } (1st return_values element is 3 times more likely to appear than 3rd)
    - return_offset = { TM_PASS, TM_FAIL, TM_NOTEST }
    
    might return over multiple executions:
    - TM_PASS
    - TM_NOTEST
    - TM_PASS
    - TM_FAIL  
            
    This routine can be called from an expression cell that take a TM_RESULT,
    such as the Result cell in a Test Block, for example:
            
    LTXC::RandomizedTestResult(true, TM_RESULT:TM_PASS, Array(3,2,1), Array(TM_RESULT:TM_PASS, TM_RESULT:TM_FAIL, TM_RESULT:TM_NOTEST))    
    */
    TMResultS RandomizedTestResult(BoolS enable, TMResultS default_value, FloatS1D return_ratios, EnumS1D<TM_RESULT> return_values);

    BoolS VerifyBasicTypes(PinML TestPins, PintypeTypeS1D ValidTypes);
    /** @} */
} // namespace LTXC

#endif  // COREFAMILY_H
