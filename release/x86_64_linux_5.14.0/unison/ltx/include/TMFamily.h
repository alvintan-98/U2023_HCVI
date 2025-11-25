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




enum TM_RETURN {
  TM_NO_RETURN,             // method sets neither block Value nor Result
  TM_HAS_VALUE,             // method sets block Value but not Result
  TM_HAS_RESULT,            // method sets block Result but not Value
  TM_HAS_VALUE_AND_RESULT   // method sets both block Value and Result
};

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
  

  // Concurrent Test Support

  virtual int GetNumPhases() const;

protected:
  TMFamily();



  void AddInputParameter(BasicVar &param, const StringS &name);
  void AddInputParameter(BasicVar &param, const StringS &name, 
                         const StringS &defaultVal);
  
  void InsertInputParameter(int position, BasicVar &param, const StringS &name, 
                         const StringS &defaultVal);
  void AddNewInputParameter(BasicVar &param, const StringS &name);
  void AddNewInputParameter(BasicVar &param, const StringS &name, 
                            const StringS &defaultVal);
  
  

  void AddInputParameter(UTL::Object &param, const StringS &name);
  void AddInputParameter(UTL::Object &param, const StringS &name, 
                         const StringS &defaultVal);

  void InsertOutputParameter(int position, BasicVar &param, const StringS &name);
  void AddOutputParameter(BasicVar &param, const StringS &name);
  void InsertOutputParameter(int position, UTL::Object &param, const StringS &name);
  void AddOutputParameter(UTL::Object &param, const StringS &name);

  // If the attribute already exists, this routine replaces it.
  // If the attribute does not exist, this routine adds it.

  void SetParameterAttribute(const StringS &paramName, const StringS &attrName,
                             const StringS &attrValue);


  void SetValue(const BasicVar &val);

public:
  void SetResult(const EnumM<UTL::TM_RESULT> &rslt);
protected:

  void SetValueType(const BasicVar &valType);



  void SetNumPhases(IntS numPhases);

private:
    TMFamilyInternalData *data; // internal data for TMFamily class
};

}// namespace UTL

  
#endif

