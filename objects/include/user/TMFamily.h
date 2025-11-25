//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TMFamily.h
// Created: Aug 07, 2007
// Description:
//

#ifndef TMFAMILY_H
#define TMFAMILY_H

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"


namespace UTL{
    class TMParameterDataInternalData;
    class TMParameterListInternalData;
    class TMFamilyInternalData;


enum TM_PARAM_DIRECTION {
  TM_NO_PARAM_DIRECTION,
  TM_INPUT_PARAM,
  TM_OUTPUT_PARAM
};


enum TM_ACTION {
  TM_PREPARE_ON_LOAD,
  TM_PREPARE_ON_DEMAND,
  TM_INITIALIZE,
  TM_PARAMETER_CHANGE,
  TM_RTV_CHANGE,
  TM_MEASURE,
  TM_EXECUTE,
  TM_EXECUTE_PHASE1,
  TM_EXECUTE_PHASE3, 
  TM_EXECUTE_PHASE5, 
  TM_EXECUTE_PHASE7, 
  TM_EXECUTE_PHASE9,
  TM_EXECUTE_PHASE11, 
  TM_EXECUTE_PHASE13,
  TM_EXECUTE_PHASE15,
  TM_EXECUTE_PHASE17,
  TM_EXECUTE_PHASE19,
  TM_DISPLAY_VALUE
};


/** @file
@brief Defines base class for all Unison test methods */
/** @defgroup Method_enums Method Support Enums
@{
@ingroup Method_Create
*/
/** Method return enum */
enum TM_RETURN {
  TM_NO_RETURN,             ///< method sets neither block Value nor Result
  TM_HAS_VALUE,             ///< method sets block Value but not Result
  TM_HAS_RESULT,            ///< method sets block Result but not Value
  TM_HAS_VALUE_AND_RESULT   ///< method sets both block Value and Result
};
/** @} */

    /** @brief TMFamily test method parameter info */
    class TMParameterData
    {
public:
  // These first two constructors are needed for the list below
  TMParameterData();
  TMParameterData(const TMParameterData&);

  TMParameterData(BasicVar &param, const StringS &nm, const StringS &def,
                  TM_PARAM_DIRECTION dir);
  TMParameterData(UTL::Object &param, const StringS &nm, const StringS &def,
                  TM_PARAM_DIRECTION dir);

  ~TMParameterData();
    
  TMParameterData& operator=(const TMParameterData&);

  bool IsObject() const;

  // These are for BasicVar and its subclasses. If called for a parameter that is an
  // Object, the Get returns UTL_VOID and the Set does nothing.
  const BasicVar& GetValue() const;
  void SetValue(const BasicVar &val);

  // These are for Object and its subclasses. If called for a parameter that is a
  // BasicVar, the Get returns UTL_VOID and the Set does nothing.
  const UTL::Object& GetObject() const;
  void SetObject(const UTL::Object &obj);

  const StringS& GetName() const;
  const StringS& GetDefault() const;
  TM_PARAM_DIRECTION GetDirection() const;

  const StringS1D& GetAttributes() const;
  StringS GetAttribute(const StringS &attName) const;
  void SetAttribute(const StringS &attrName, const StringS &attrValue);
  
private:
	TMParameterDataInternalData *data;
    };


    /** @brief TMFamily test method parameter list */
    class TMParameterList
    {
public:
  TMParameterList();
  ~TMParameterList();
    
  int GetNumParameters() const;
  void InsertParameter(int position, const TMParameterData &param);
  void AddParameter(const TMParameterData &param);
  
  TMParameterData& operator[](int which);
  const TMParameterData& operator[](int which) const;

  int FindParameter(const StringS &paramName) const;
  
private:
	TMParameterListInternalData *data;
};


////////////////////////////////////////////////////////////////////////////////
//
//  Class TMFamily
//
////////////////////////////////////////////////////////////////////////////////

/** @brief Base class for all Unison test methods */
class TMFamily {
public:
  virtual ~TMFamily();

  int GetNumParameters() const;
  bool ValidParameterIndex(int which) const;

  const StringS& GetParameterName(int which) const;

  TM_PARAM_DIRECTION GetParameterDirection(int which) const;

  const StringS& GetParameterDefault(int which) const;
  const StringS1D& GetParameterAttributes(int which) const;
  const StringS GetParameterAttribute(int whichParam, const StringS &attrName) const;

  bool ParameterIsObject(int which) const;

  // These are for parameters that are a BasicVar or any of its subclasses. If called for
  // a parameter that is an Object, the Get returns UTL_VOID and the Set does nothing. 
  const BasicVar& GetParameterValue(int which) const;
  void SetParameterValue(int which, const BasicVar &val);

  // These are for parameters that are an Object or any of its subclasses. If called for
  // a parameter that is a BasicVar, the Get returns UTL_VOID and the Set does nothing. 
  const UTL::Object& GetParameterObject(int which) const;
  void SetParameterObject(int which, const UTL::Object &obj);

  int GetParameterIndex(const StringS &paramName) const;

  // Should I make this "=0" so that the family is required to implement it??
  // For now I added a default that does nothing.
  virtual TM_RETURN DoAction(TM_ACTION action);

  // accessors to retrieve the result and/or value after a call to DoAction
  // the setters are protected because only the method should be able to set them
  const BasicVar& GetValue() const;
  const EnumM<UTL::TM_RESULT>& GetResult() const;

  // Returns the a BasicVar that has the same type that will be in the value when
  // the value is set
  const BasicVar& GetValueType() const;

  virtual void HandleError() const;

  // to translate block ascii string
  /** @deprecated Do not use this function.  It is no longer called. */
  virtual StringS TranslateMethodArguments(const StringS &blockStr) const;
  
  // Called when the library containing this TestMethod is loaded into the session
  virtual void ProcessStart();

  // Initialization and ParamCheck support
  bool NeedsInitialized() const;
  void SetNeedsInitialization();
  bool NeedsParamCheck() const;
  void SetNeedsParamCheck();
  bool VarianceChecked() const;
  bool Invariant() const;
  void SetInvariant(bool);
  void ClearInvariant();

  bool ExecutePrepareOnLoad();
  bool ExecutePrepareOnDemand();

  BoolM ExecuteInitialization();
  BoolM ExecuteParamCheck();
  
  BoolM ExecuteRTParamCheck();
  
  
  static bool HasValue(TM_RETURN actionReturn);
  static bool HasResult(TM_RETURN actionReturn);

  // Breakpoint Support
  bool AddLocalBreakpoint(const char* brkpt);
  bool AddGlobalBreakpoint(const char* brkpt);
  const StringS1D& GetLocalBreakpoints();
  const StringS1D& GetGlobalBreakpoints();
  
  /** @defgroup Method_base Method Base Class
  @{
  @ingroup Method_Create
  */
  // Concurrent Test Support
  /**
  @par Synopsis

  - NumPhases = GetNumPhases();
  
  @par Description
          
  This function is returns the number of Concurrent Test phases
  to be handled when the method Execute is called from a 
  ConcurrentTestGroup. 
  
  @starttable
      @startrow
         @header{ Argument }
         @header{ I/O }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ Number of phases the method will be programmed to handle when
                run as a Concurrent test. The number of phases is an odd
                number from 3 to 19. }
      @endrow
  @endtable

  @par Restrictions

  None.
              
  @par Example
  
  @code
IntS PhaseCount = GetNumPhases();
  @endcode
          
  @par See Also
   - SetNumPhases() - Set the number of phases for Concurrent test
 
  */
  virtual int GetNumPhases() const;
  /** @} */

protected:
  TMFamily();

  /** @addtogroup Method_base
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
  FunctionCall arguments appear.
          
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
         @cell{ Reference to a structured variable or object declared in 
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
  void AddInputParameter(BasicVar &param, const StringS &name);
  /** See @ref AddInputParameter() */
  void AddInputParameter(BasicVar &param, const StringS &name, 
                         const StringS &defaultVal);
  /** @} */
  
  void InsertInputParameter(int position, BasicVar &param, const StringS &name, 
                         const StringS &defaultVal);
  void AddNewInputParameter(BasicVar &param, const StringS &name);
  void AddNewInputParameter(BasicVar &param, const StringS &name, 
                            const StringS &defaultVal);
  
  
  /** @defgroup Method_base Method Base Class
  @{
  @ingroup Method_Create
  */
  /** See @ref AddInputParameter() */
  void AddInputParameter(UTL::Object &param, const StringS &name);
  /** See @ref AddInputParameter() */
  void AddInputParameter(UTL::Object &param, const StringS &name, 
                         const StringS &defaultVal);
  /**
  @par Synopsis
  
  - AddOutputParameter(param, name);
  
  These routines are used to register a method class variable as a
  method output parameter. Method parameters appear automatically in the Test
  Tool block when the method is added to the block\, similar to how 
  FunctionCall arguments appear.
          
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
         @cell{ Reference to a structured variable or object declared in 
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
  void InsertOutputParameter(int position, BasicVar &param, const StringS &name);
  void AddOutputParameter(BasicVar &param, const StringS &name);
  /** See @ref AddOutputParameter() */
  void InsertOutputParameter(int position, UTL::Object &param, const StringS &name);
  void AddOutputParameter(UTL::Object &param, const StringS &name);

  // If the attribute already exists, this routine replaces it.
  // If the attribute does not exist, this routine adds it.
  /**
  This routine is used to assign attributes to the method parameters. The
  attributes can change how or even if the parameter is displayed in the
  Test Tool.
  
  If the attribute already exists, this routine replaces it.
  If the attribute does not exist, this routine adds it.
  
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
                - "description" - Text description that is available to the method 
                         user via the TestTool parameter Comments menu.
                - "display-if" - Controls visibility based on evaluation of the 
                         expression in attrValue. 
                - "parameter-group" - Name of a group to put the parameter
                         into. 
                - "restrict-type" - If the parameter is an Object\, the Object type
                  can be restricted to only the type(s) listed in the attrValue StringS }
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
         @cell{ Text description to be displayed in a mouse-over tooltip }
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
                 contained in the group. The parameter-group allows the 
                 method writer to conceptually partition parameters. 
                 The groups appears as different rows of parameters in 
                 the test tool. Parameters not assigned to a parameter group
                 are put into the default group named Parameters.}
      @endrow
      @startrow
         @cell{ "restrict-type" }
         @cell{ Comma-separated list of Objects that are legal for this method parameter.
                The Object Finder for the cell is restricted to only the 
                 type(s) listed in the attrValue StringS }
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
SetParameterAttribute("ExecuteSitesSerially", "description", text_field);
SetParameterAttribute("MyObjectVar", "restrict-type", "FunctionCall, Levels");  @endcode  

  @par See Also

   - AddInputParameter() - adds a method input parameter
   - AddOutputParameter() - adds a method output parameter
  */
  void SetParameterAttribute(const StringS &paramName, const StringS &attrName,
                             const StringS &attrValue);

  /**
  If the method return value is #TM_HAS_VALUE or
  #TM_HAS_VALUE_AND_RESULT, this routine is used to set the Value in
  the block. The Value may be set to a value of any structured variable 
  type.
  
  @par Example
  @code
SetResult(test_result);
if (!TestPerPin) {
    SetValue(search_value);
    return TM_HAS_VALUE_AND_RESULT;
}
else 
    return TM_HAS_RESULT;
  @endcode

  @par See Also

          
   - SetResult() - sets the block Result field
   - SetValueType() - sets the type for the block Value field
  */
  void SetValue(const BasicVar &val);
  /**
  If the method return value is #TM_HAS_RESULT or
  #TM_HAS_VALUE_AND_RESULT, this routine is used to set the Result in
  the block to a value of type #TM_RESULT.
  
  @par Example
  
  @code
TMResultM test_result = TM_NOTEST;
...
SetResult(test_result);
return TM_HAS_RESULT;
  @endcode
          
  @par See Also

   - SetValue() - sets the block Value field
   - SetValueType() - sets the type for the block Value field
  */
public:
  void SetResult(const EnumM<UTL::TM_RESULT> &rslt);
protected:
  /**
  @par Synopsis

  - SetValueType(valType);
  
  @par Description
          
  This function is used when the method Execute function sets the block Value as well as
  the Result. This should be called from the method constructor and the BasicVar
  passed in should be of the same type that the value will be.

  @par Example
  
  @code
SetValueType(FloatM());
  @endcode
          
  @par See Also
   - SetValue() - sets the block Value field
   - SetResult() - sets the block Result field
  */
  void SetValueType(const BasicVar &valType);


  /**
  @par Synopsis

  - SetNumPhases(numPhases);
  
  @par Description
          
  This function is used to set up the number of Concurrent Test phases
  to be handled when the method Execute is called from a 
  ConcurrentTestGroup. 
  This method must be called from the method constructor.

  @starttable
      @startrow
         @header{ Argument }
         @header{ I/O }
         @header{ Description }
      @endrow
      @startrow
         @cell{ IntS numPhases }
         @cell{ I }
         @cell{ Number of phases the method will be programmed to handle when
                run as a Concurrent test. The number of phases must be an odd
                number from 3 to 19. }
      @endrow
  @endtable

  @par Restrictions

  Can only be executed in the constructor of a method.
              
  @par Example
  
  @code
SetNumPhases(3);
  @endcode
          
  @par See Also
   - GetNumPhases() - retrieve the number of phases set
 
  */
  void SetNumPhases(IntS numPhases);
/** @} */

private:
    TMFamilyInternalData *data; // internal data for TMFamily class
};

}// namespace UTL

  
#endif

