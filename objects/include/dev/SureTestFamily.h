
// *************************************************************************************
//  Copyright (C) Cohu Inc. 2022  All rights reserved.
// *************************************************************************************
#pragma once

#include <Unison.h>
#include <TMFamily.h>

class TestBasicSureTestFamilyTest;
class TestNegativeSureTestFamilyTest;

namespace UTL {
    ////////////////////////////////////////////////////////////////////////////////
    //
    //  Class SureTestFamily
    //
    ////////////////////////////////////////////////////////////////////////////////

    /** @brief Base class for all Unison TestIP methods.
    */
    class SureTestFamily : public TMFamily
    {
    public:
        virtual ~SureTestFamily() {}

        virtual TM_RETURN DoAction(TM_ACTION action) override;

        // Accessors to retrieve the result and/or value after a call to DoAction.
        // The setters are protected because only the method should be able to set
        // them.
        BasicVar              GetRowValue(int rowIndex) const;
        EnumM<UTL::TM_RESULT> GetRowResult(int rowIndex) const;

        // Stop at a breakpoint on the given row if it is enabled
        // SureTest uses a BreakAfter scheme in SureTests to support BreakOnFail, 
        // so the Breakpoint API should be called after the fail has been registered 
        // (i.e. after the Dlog statement). 
        // This breakpoint is specific to TestIP style debugging and single
        // stepping. It will not show up in the Unison Breakpoint API.
        void Breakpoint(int rowIndex) const;

        // This API allows the SureTest to specify which rows are available for
        // breakpointing. This is to support the SureTest combining rows for more
        // efficient execution. If this API is not called, all rows of the SureTest 
        // will be available for breakpointing.
        void SetBreakpointRows(const IntS1D& Rows);

        // Return true if the designated row has an active breakpoint or if step
        // mode is active. It is not necessary to call this before calling the
        // Breakpoint() API.  Breakpoint() will check whether the breakpoint is
        // active.  This API is provided in case the code needs to execute tests
        // differently when breakpoints are enabled.
        bool IsBreakpointActive(int rowIndex) const;

        // Check the enabled flag for the specified row.
        bool IsRowEnabled(int rowIndex) const;

        // Returns true if Debug trace is enabled
        bool IsDebugTraceEnabled() const;

        // Write a message to the program trace log. This message will be
        // output as part of the program trace on the DEBUG I/O stream.
        void WriteDebugTrace(const std::string& message) const;
        
        void FlushDataAnalysisTool() const;
        /** @} */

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
        virtual TM_RETURN Execute(const BoolS& /* isShmoo */) = 0;

        /** 
        @par Synopsis
        
        - TM_RETURN ExecuteRow(IntS RowIndex, const BoolS& isShmoo);
        
        @par ExecuteRow Entry Point

        This is the entry point for executing a single row of the SureTest.
        This is intended for Debug and Shmoo usage. This entry point will be 
        called when ExecuteRow is selected on the right-click menu in TestTool
        and when Shmoo is run on a single row of the SureTest.

        Arguments:
            RowIndex - the row to be executed
            IsShmoo - whether ExecuteRow has been invoked as part of a Shmoo.
                      Use this to skip statements not relevant to the Shmoo
                      (e.g. datalog)
        */
        virtual TM_RETURN ExecuteRow(const IntS& /* RowIndex */, const BoolS& /* IsShmoo */) { return TM_NO_RETURN; }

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
        virtual BoolM ParamCheck() { return BoolM(true); }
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
        virtual BoolM Initialize() { return BoolM(true); }

        /** 
        @par Synopsis
        
        - bool DisplayValue(IntS RowIndex, const StringS& parameter);
        
        @par DisplayValue Entry Point

        This is the entry point for showing the contents of one of the SureTest parameters
        (both input and output). The row index and the display name of the parameter will
        be passed into this function. The Test Method implementer can use this entry point
        to output the contents of the parameter in whatever way seems appropriate to the test.
        This could be a plot in DataAnalysis tool or it could be simple formatted output
        to DataViewer.
        Displaying the value should be considered optional. If this function does not handle
        the display of the value, the default behavior will happen instead.
        If the value was displayed, this function should return true. If the value was not
        displayed, the function should return false.
        */
        virtual StringS DisplayValue(const IntS& /* rowIndex */, const StringS& /* parameter */) const { return StringS(); }
        /** 
        @par Debug Entry Point

        The Debug Entry Point is called when the user presses the Debug
        callback button on TestTool.
        The Debug Entry Point is only valid when at a Unison Breakpoint
        or a C++ Debugger breakpoint.
        The executeRow parameter indicates whether the user would like to execute
        the row again before displaying the debug information.
        */
        virtual void Debug(const IntS& /*rowIndex*/, const BoolS& /* executeRow */) {}

    protected:
        SureTestFamily();

        /** @defgroup SureTestFamily_base SureTestFamily Base Class
        @{
        @ingroup Method_Create
        */
        /**
        @par Synopsis

        - AddInputParameter(param, name);
        - AddInputParameter(param, name, defaultVal);

        These routines are used to register a method class variable as a
        method input parameter. Method parameters appear automatically in the Test
        Tool block when the method is added to the block, similar to how 
        FunctionCall arguments appear.  All parameter variables must be of ArrayOf
        types.  Object and scalar SV types are not permitted.

        The order the parameters are added sets the order they appear in the 
        Test Tool. 

        @starttable
            @startrow
               @header{ Argument }
               @header{ I/O }
               @header{ Description }
            @endrow
            @startrow
               @cell{ param }
               @cell{ I }
               @cell{ Reference to an ArrayOf structured variable declared in 
                      the method class. When the method user fills in the 
                      corresponding cell in the Test Tool\, it is this 
                      variable that will receive the contents of the user 
                      input.}
            @endrow
            @startrow
               @cell{ name }
               @cell{ I }
               @cell{ String name that appears in the Test Tool. While the 
                      Unison-supplied methods match the name in the TestTool 
                      to the name of the variable\, it is perhaps good 
                      practice but not a requirement. The name is the label the
                      user sees for the cell. It cannot include spaces. }
            @endrow
            @startrow
               @cell{ defaultVal }
               @cell{ I }
               @cell{ Optional default value. This value is applied if the user
                      doesn't input anything. }
            @endrow
        @endtable

        @par Example

        @code
    AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
        @endcode  

        @par See Also

         - AddOutputParameter() - adds a method output parameter
         - SetParameterAttribute() - sets Test Tool attributes for the parameter
        */
        void AddInputParameter(BasicVar& param, const StringS& name);
        /** See @ref AddInputParameter() */
        void AddInputParameter(BasicVar& param, const StringS& name,
                               const StringS& defaultVal);

        // Not supported.
        void AddInputParameter(UTL::Object& param, const StringS& name);
        void AddInputParameter(UTL::Object& param, const StringS& name,
                               const StringS& defaultVal);

        /**
        @par Synopsis

        - AddOutputParameter(param, name);

        These routines are used to register a method class variable as a
        method output parameter. Method parameters appear automatically in the Test
        Tool block when the method is added to the block\, similar to how 
        FunctionCall arguments appear.  All parameter variables must be of ArrayOf
        types.  Object and scalar SV types are not permitted.

        The order the parameters are added sets the order they appear in the 
        Test Tool. 

        @starttable
            @startrow
               @header{ Argument }
               @header{ I/O }
               @header{ Description }
            @endrow
            @startrow
               @cell{ param }
               @cell{ I }
               @cell{ Reference to an ArrayOf structured variable declared in 
                      the method class. When the method user references the 
                      corresponding cell in the Test Tool\, it is this 
                      variable that will contain the user cell output contents.}
            @endrow
            @startrow
               @cell{ name }
               @cell{ I }
               @cell{ String name that appears in the Test Tool. While the 
                      Unison-supplied methods match the name in the TestTool 
                      to the name of the variable\, it is perhaps good 
                      practice but not a requirement. The name is the label the
                      user sees for the cell\, and may include spaces. }
            @endrow
        @endtable
        @par Example

        @code
    AddOutputParameter(PerPinMeasurements, "PerPinMeasurements");
        @endcode  

        @par See Also

         - AddInputParameter() - adds a method input parameter
         - SetParameterAttribute() - sets Test Tool attributes for the parameter
        */
        void AddOutputParameter(BasicVar& param, const StringS& name);
        // Not supported.
        void AddOutputParameter(UTL::Object& param, const StringS& name);

        /**
        This routine is used to assign attributes to the method parameters. The
        attributes can change how or even if the parameter is displayed in the
        Test Tool.

        If the attribute already exists, this routine replaces it.
        If the attribute does not exist, this routine adds it.
        If the attribute name is "parameter-group", only an attribute value of
        "Execute" is allowed.

        @starttable
            @startrow
               @header{ Argument }
               @header{ I/O }
               @header{ Description }
            @endrow
            @startrow
               @cell{ StringS &paramName }
               @cell{ I }
               @cell{ Label string identifying the argument\, as assigned to the 
                       variable using AddInputParameter() or AddOutputParameter() }
            @endrow
            @startrow
               @cell{ StringS &attrName }
               @cell{ I }
               @cell{ String name identifying the attribute to be set. Currently
                      supported attributes are:
                      - "tooltip" - short description or hint that appears
                                when the user's cursor lingers on the parameter 
                                in the Test Tool. 
                      - "description" - Text description that is available to the
                               method user via the TestTool parameter Comments
                               menu.
                      - "display-if" - Controls visibility based on evaluation of
                               the expression in attrValue.
                      - "parameter-group" - Name of a group to put the parameter
                               into. Only the value "Execute" is allowed.
            @endrow
            @startrow
               @cell{ StringS &attrValue }
               @cell{ I }
               @cell{ The value the attribute is to be set to. }
            @endrow
        @endtable

        @starttable
            @startrow
               @header{ attrName type }
               @header{ Description }
            @endrow
            @startrow
               @cell{ "tooltip" }
               @cell{ Text description to be displayed in a mouse-over tooltip. }
            @endrow
            @startrow
               @cell{ "description" }
               @cell{ Text description to be displayed in an output pad.
                      There is support for HTML tags\, including headers\,
                      lists\, character formats\, and some table support. }
            @endrow
            @startrow
               @cell{ "display-if" }
               @cell{ Any valid cell expression that evaluates to a boolean.
                      The method parameter is displayed if the expression
                      evaluates to true\, otherwise the parameter is hidden 
                      from the user. The expression is evaluated in the context
                      of the block that contains the method\, and must be a valid
                      expression in that context. }
            @endrow
            @startrow
               @cell{ "parameter-group" }
               @cell{ Label identifying a group of parameters\, it appears
                       in the Test Tool block on the left side of the parameters
                       contained in the group. All TestIP parameters are members of
                       the "Execute" group, so that is the only permitted value for
                       this attribute. All other values will be rejected. Setting
                       this attribute is not required - the parameter will
                       automatically be added to the "Execute" group. }
            @endrow
        @endtable
        @par Example

        @code
    AddInputParameter(ExecuteSitesSerially,  "ExecuteSitesSerially", "FALSE");
    SetParameterAttribute("ExecuteSitesSerially", "display-if", "..ShowAdditionalArgs");
    text_field = "Executes sites serially when set to TRUE";
    SetParameterAttribute("ExecuteSitesSerially", "tooltip", text_field);
    text_field = "ExecuteSiteSerially - Boolean expression that causes the test to execute the ";
    text_field += "sites individually in a serial site loop if set to TRUE. The default value ";
    text_field += "for this parameter is FALSE.";
    SetParameterAttribute("ExecuteSitesSerially", "description", text_field);  @endcode  

        @par See Also

         - AddInputParameter() - adds a method input parameter
         - AddOutputParameter() - adds a method output parameter
        */
        void SetParameterAttribute(const StringS& paramName, const StringS& attrName,
                                   const StringS& attrValue);

        /** 
        @par Synopsis
        
        - IntS GetRowCount();
        
        @par Get Row Count

        Return the number of valid rows in the SureTest. This is calculated by determining
        the number of entries in the enables ArrayOf parameter.
        */
        IntS GetRowCount() const;

        /**
        If the method return value is #TM_HAS_VALUE or
        #TM_HAS_VALUE_AND_RESULT, this routine is used to set the Value in
        a row. The Value may be set to a value of any structured variable 
        type unless SetRowValueType has been called.  If SetRowValueType has
        been called, only a value of the same type is allowed.  If the
        LimitStructure is defined, the LimitTable will automatically be executed
        for the row and the result will be set.

        @par Example
        @code
    SetRowResult(0, test_result);
    if (!TestPerPin) {
        SetRowValue(0, search_value);
        return TM_HAS_VALUE_AND_RESULT;
    }
    else 
        return TM_HAS_RESULT;
        @endcode

        @par See Also


         - SetRowResult() - sets the block Result field
         - SetRowValueType() - sets the type for the block Value field
        */
        void SetRowValue(int rowIndex, const BasicVar& val);

        /**
        Set the TM_RESULT for an individual SureTest Row.
        
        If the updateTestblockResult parameter is set to true, this function will
        also update the TestBlock result using the following algorithm:
           Previous result     New value     Final Result
           TM_NOTEST             TM_PASS      TM_PASS
           TM_NOTEST             TM_FAIL      TM_FAIL
           TM_PASS               TM_PASS      TM_PASS
           TM_PASS               TM_FAIL      TM_FAIL
           TM_FAIL               TM_PASS      TM_FAIL
           TM_FAIL               TM_FAIL      TM_FAIL

        @par Example

        @code
    TMResultM test_result = TM_NOTEST;
    ...
    SetRowResult(0, test_result);
    return TM_HAS_RESULT;
        @endcode

        @par See Also

         - SetRowValue() - sets the block Value field
         - SetRowValueType() - sets the type for the block Value field
        */
        void SetRowResult(int rowIndex, const EnumM<UTL::TM_RESULT>& result, bool updateTestblockResult = true);

        /**
        @par Synopsis

        - SetRowValueType(valType);

        @par Description

        This function is used when the method's Execute member function sets the
        block Value as well as the Result. This should be called from the method
        constructor and the BasicVar passed in should be an "ArrayOf" the same type
        that the value will be. The type will be checked in the SetRowValue
        function.  Values that are not of the element type provided here will be
        rejected by SetRowValue.

        @par Example

        @code
    SetRowValueType(FloatM());
        @endcode

        @par See Also
         - SetRowValue() - sets the block Value field
         - SetRowResult() - sets the block Result field
        */
        void SetRowValueType(const UTL::BasicVar& valType);

        /**
        This API can be called from the TM_PARAMETER_CHANGE action to check the
        parameters in the base class.

        @par Example

        @code
    return CheckCommonParameters();
        @endcode
        */
        UTL::BoolM CheckCommonParameters();
        /** See @ref Execute() */
        virtual TM_RETURN Execute(IntS Phase);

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
        BoolS CheckReturnType(const FunctionCall& func, const VarTypeS expected_type, const VarConfigS expected_config, const StringS expected_name) const;
        /** @} */

        // Simulated parameter result support functions
        // These functions are to be converted to UserFunctions when the infrastructure is available
        // Note: the BoolS enable in the following 3 functions is to be replaced by an Expr when available
    public:
        static StringS FormatBreakpointMessage(const StringS& TestName, const StringS& EventName, const StringS& MethodMessage, const StringS& ExtraMessage, const TMResultM& result_break);


        // These are the standard parameters that all TestIP will have.
        UTL::ArrayOfBoolS   enables;  // boolean enable flag, might be deleted
        UTL::ArrayOfStringS comments; // user comments per row

        // Values and results for the TestIP rows.
        UTL::ArrayOfBasicVar         values;  // output measured value per row
        UTL::ArrayOfEnumM<TM_RESULT> results; // output pass/fail value per row

        void SetDebugRow(int row);
        int GetDebugRow() const;
        void ClearDebugRow();
        void SetDebugMethod(bool enable);
        void SetIsShmoo(bool isShmoo);
        bool GetIsShmoo() const;

    private:
        // Type checking metadata.
        UTL::BasicVar  rowValueVar;
        UTL::SV_TYPE   rowValueType;
        UTL::SV_CONFIG rowValueConfig;
        std::string    rowValueTypeName;

        int debugRow;
        bool debugMethod;
        bool isShmoo;

        friend class ::TestBasicSureTestFamilyTest;
        friend class ::TestNegativeSureTestFamilyTest;

    protected:
    }; // class SureTestFamily

// One of the two macros below must be declared in method source code for each
// SureTestFamily method class that is being loaded into a Unison test program.
// This first version will use the class name as the test method name.
#define SURETEST_CLASS(classname)                                                   \
    typedef classname   CONCAT(InstantiateTMFamilyType, __LINE__);                  \
    static TMFamily*    CONCAT(Instantiate, __LINE__)() { return new classname(); } \
    static TMFamilyData CONCAT(MidData, __LINE__)(#classname, CONCAT(Instantiate, __LINE__), true, __DATE__ " " __TIME__, __FILE__);


// Optionally, the method writer may choose a name other than the class name
// to identify the test method in their test program.
#define SURETEST_CLASS_NAMED(classname, methodname)                                 \
    typedef classname   CONCAT(InstantiateTMFamilyType, __LINE__);                  \
    static TMFamily*    CONCAT(Instantiate, __LINE__)() { return new classname(); } \
    static TMFamilyData CONCAT(MidData, __LINE__)(#classname, #methodname, CONCAT(Instantiate, __LINE__), true, __DATE__ " " __TIME__, __FILE__);

} // namespace UTL
