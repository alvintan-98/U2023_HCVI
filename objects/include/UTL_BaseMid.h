#pragma once

//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_BaseMid.h
// Created: Aug 14, 2007
// Description:
//

#include <symtab.hxx>
#include <UTL_MidData.h>
#include <UnisonGlobals.h>
#include <Chrptr1dArray.hxx>

////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_MidParam
//
////////////////////////////////////////////////////////////////////////////////


class UTL_MidParam : public BaseSharedObject {
public:

  UTL_MidParam(const char *nm, UTL::SV_TYPE svt, UTL::SV_CONFIG svc, const char *typeStr,
               UTL_MidData::ParamDirection dir, const char* defVal, const std::string &unit,
               const char *displayIf, const char *tooltip_str, 
               const char *description_str, const char *restrictedTypeStr,
               const char *finderTypeStr, bool initMinorId, bool isRTVariant, int fixedArrayLength = 0);
  ~UTL_MidParam();

  const char *GetName() const { return name.GetString(); }
  const SharedString* GetSharedName() const { return &name; }

  int GetNumExprTypes() const;
  const ExprType& GetExprType(int which = 0) const;
  const ExprTypeArray& GetExprTypes() const { return exprTypes; }

  int GetNumFinderTypes() const;
  int GetFinderType(int which) const;
  const IntArray& GetFinderTypes() const { return finderTypes;}

  UTL::SV_TYPE GetSVType() const { return svType; }
  UTL::SV_CONFIG GetSVConfig() const { return svConfig; }
  UTL::SV_TYPE GetSVArrOfType() const { return svArrOfType; }
  UTL::SV_CONFIG GetSVArrOfConfig() const { return svArrOfConfig; }
  const char* GetTypeStr() const { return typeStr.dref(); }
  bool IsPlainBasicVar() const { return isPlainBasicVar; }

  UTL_MidData::ParamDirection GetDirection() const { return direction; }
  
  const char* GetDefaultValue() const { return defaultValue.dref(); }

  const char* GetDisplayIfStr() const { return displayIfStr.dref(); }
  const char* GetTooltipStr() const { return tooltipStr.dref(); }
  const char* GetDescriptionStr() const { return descriptionStr.dref(); }

  bool NeedsMinorIdInit() const { return needsMinorIdInit; }
  bool GetIsRTVariant() const { return isRTVariant; }
  int GetFixedArrayLength() const { return fixedArrayLength; }

  bool IsObject() const { return (svType == UTL::SV_OBJECT  &&  svConfig == UTL::SV_CONFIG_NONE);}

  // returns true if param name and type is identical to other
  // defaultValue is not considered relevant and is not checked
  bool IsEqual(const UTL_MidParam *other) const;

  void DebugDump(FILE *file, int indent, int myParamIndex) const;

private:
  SharedString name;  // This is a shared string so it can be used for naming the
                      // block expressions -- Note that the legacy EVO_SharedMidParam
                      // also contains a SharedString but for some reason the legacy
                      // test objects don't use it -- they all have their own
                      // SharedStringArray of ArgNames --  not sure why -- if I run
                      // into a problem with this then I'll know...

  // this can have more than one entry if restrict-types parameter attribute is set
  ExprTypeArray exprTypes;

  // this contains values that correspond to ExprFinderMetaData::FinderType enum
  // values if the use-finders parameter attribute is set
  IntArray finderTypes;

  // the first two are the type/config of the param itself
  // if the param is an ArrayOf, then the next two are the type/config of the ArrayOf
  UTL::SV_TYPE svType;
  UTL::SV_CONFIG svConfig;
  UTL::SV_TYPE svArrOfType;
  UTL::SV_CONFIG svArrOfConfig;

  sm_chrptr typeStr;
  bool isPlainBasicVar;

  UTL_MidData::ParamDirection direction;

  sm_chrptr defaultValue;

  sm_chrptr displayIfStr;
  sm_chrptr tooltipStr;
  sm_chrptr descriptionStr;

  bool needsMinorIdInit;
  bool isRTVariant;
  int fixedArrayLength; 

  // not implemented
  UTL_MidParam(const UTL_MidParam&);
  UTL_MidParam& operator=(const UTL_MidParam&);
};


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_MidParamGroup
//
////////////////////////////////////////////////////////////////////////////////

class UTL_MidParamGroup : public BaseSharedObject
{
 public:
  UTL_MidParamGroup(int n, const char *nm);
  ~UTL_MidParamGroup();

  const char* GetName() const;
  int GetNumParams();
  int GetParamIndex(int whichParam) const;
  void AddParam(int index);

  // UTL126731 == array of tag name
  bool AddArrayOfGroupIndex(int whichParam, int bIndex, int eIndex);
  bool GetArrayOfGroupIndex(int whichParam, int &bIndex, int &eIndex) const;
  bool InitArrayOfGroupBoundaryIndex();

  void DebugDump(FILE *file, int indent) const;

 private:
  int number;
  sm_chrptr name;
  int numParamsInGroup;
  IntArray paramIndices;

  // variables to store the beginIndex and endIndex for each arrayOfGroup
  IntArray arrayOfGroupBegIndex;
  IntArray arrayOfGroupEndIndex;

};


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_BaseMid
//
////////////////////////////////////////////////////////////////////////////////

class UTL_MidData;
#include <ShmBaseMid.hxx>
class UTL_BaseMid : public ShmBaseMid {
public:

  int GetNumParameters() const { return (formalArgs.LargestDefined() + 1); }
  const char* GetParamName(int which) const;
  const SharedString* GetParamSharedName(int which) const;
  const ExprType& GetParamExprType(int whichParam, int whichType = 0) const;
  const ExprTypeArray* GetParamExprTypes(int whichParam) const;
  int GetNumParamFinderTypes(int which) const;
  int GetParamFinderType(int whichParam, int whichType) const;
  const IntArray* GetParamFinderTypes(int which) const;

  UTL::SV_TYPE GetParamSVType(int which) const;
  UTL::SV_CONFIG GetParamSVConfig(int which) const;
  UTL::SV_TYPE GetParamSVArrOfType(int which) const;
  UTL::SV_CONFIG GetParamSVArrOfConfig(int which) const;
  const char* GetParamTypeStr(int which) const;
  bool ParamIsPlainBasicVar(int which) const;
  UTL_MidData::ParamDirection GetParamDirection(int which) const;
  const char* GetParamDefaultValue(int which) const;
  const char* GetParamDisplayIfStr(int which) const;
  const char* GetParamTooltipStr(int which) const;
  const char* GetParamDescriptionStr(int which) const;
  int GetParamFixedArrayLength(int which) const;
  int ParamHasExtraRow(int which) const;

  // this info pointer is only valid in the utlrt process
  const std::type_info* GetParamTypeInfo(int which) const;

  // This is true when the parameter is really an Object or one of its subclasses
  bool ParamIsObject(int which) const;

  // The first returns true if any of the parameters of this mid have the
  // MINOR_ID_INIT attribute.  The returns true if it is set on the given param.
  bool SomeParamNeedsMinorIdInit() const { return paramNeedsMinorIdInit; }
  bool ParamNeedsMinorIdInit(int which) const;
  bool HasRTVariantParameter() const;

  // We don't need to retrieve anything except groups for now
  // So this API is not implemented yet
  // The data is stored in the UTL_MidData already, but I need to add storage 
  // for it in the UTL_MidParam class above
  /*
  int GetNumParamAttributes(int) const;
  UTL_MidData::ParamAttribute GetParamAttribute(int whichParam, int whichAttr) const;
  const char* GetParamAttributeValue(int whichParam, int whichAttr) const;
  */

  // support for parameter groups
  // I am not duplicating all of the param API for retrieving from the group
  // Pass the group number and the param index relative to the group to 
  // GetGroupParamIndex and it will return the index of the param in the full param list
  int GetNumParamGroups() const;
  const char* GetParamGroupName(int whichGroup) const;
  int GetNumParamsInGroup(int whichGroup);
  int GetGroupParamIndex(int whichGroup, int whichParam) const;

  // Use this for all access to the MidData pointer -- it is ifdef'd for EXEC_LIB
  // only and that way that is the only place that needs the ifdef
  UTL_MidData* GetMidData() const;
  void SetMidData(UTL_MidData *mid);
  void ZapMidData();

  // given a parameter index, find its group, and its index relative to that group
  bool ParamIndexToGroup(int paramIndex, int &groupIndex, int &indexInGroup) const;

  // returns true if name and type of param at paramIndex is the same as the param
  // with otherIndex in otherMid
  bool IsSameParam(int paramIndex, const UTL_BaseMid &otherMid, int otherIndex) const;

  // This returns true if it has never had its midData set, i.e. that means it was
  // created as a new method/function and source code for it was never compiled/loaded
  // Once loaded, this flag will always return true, even if it doesn't have midData
  // anymore because it was unloaded
  bool HasNeverBeenLoaded() const { return !hasBeenLoaded; }

  bool InitArrayOfGroupBoundaryIndex(int whichGroup);
  bool AddArrayOfGroupIndex(int whichGroup, int whichParam, int bIndex, int eIndex);
  bool GetArrayOfGroupIndex(int whichGroup, int whichParam, int &begIndex, int &endIndex) const;
  void UpdateArrayOfGroupIndexFlag() { hasArrayOfGroupIndexBeenBuilt = true; }
  bool HasArrayOfGroupIndexBeenBuilt() const { return hasArrayOfGroupIndexBeenBuilt; }
  std::string GetConfigAsYAML(int index = 0) const;
  static std::string GetConfigYAMLHeader();
  bool GetIsSureTest() const { return isSureTest; }

protected:
  UTL_BaseMid(const char *nm, ev_type type);
  UTL_BaseMid(UTL_MidData&, ev_type type);
  virtual ~UTL_BaseMid();

  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                              const char *select = NULL) const;

  virtual void SetMidData__vtl(UTL_MidData *mid);
  void SetArgMidData();

  // This mimics that stuff in EVO_BaseMid that I know we need.
  // There is some other stuff there related to file info, link status, etc
  // that I am pretty sure we will need, but will add that later.
  bool hasBeenLoaded;
  UTL_MidData *midData; // this ptr is only valid in the utlrt process

  UTL_MidParamArray formalArgs;

  int numParamGroups;
  BaseSharedShm1D<UTL_MidParamGroup> paramGroups;

  // has arrayof group index been built?
  bool hasArrayOfGroupIndexBeenBuilt;

  // true if any of the parameters of this mid have the MINOR_ID_INIT attribute
  bool paramNeedsMinorIdInit;

  bool isSureTest; // true if this is a suretest test method

  //int Phases;  Put this only in TMMid  

  // I could make these helpers public, but it is not necessary for now because 
  // I have accessors for all of the parameter data
  bool ValidParamIndex(int which) const;
  const UTL_MidParam* GetParam(int which) const;

  // This internal helper zaps the mid ptr and deletes its associated param data
  // I cannot add the cleaning of the param data to ZapMidData because it gets called 
  // from the static UTL_MidData destruction and at process exit, shared memory is
  // already gone.
  void CleanMidData();

private:
  // not implemented
  UTL_BaseMid(const UTL_BaseMid&);
  UTL_BaseMid& operator=(const UTL_BaseMid&);
};


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_TMFamily
//
////////////////////////////////////////////////////////////////////////////////

class UTL_TMMidData;
class evm_MethodPtrRec;

class UTL_TMFamily : public UTL_BaseMid {
public:
  UTL_TMFamily(const char *nm);
  UTL_TMFamily(UTL_TMMidData&);

  const ExprType& GetReturnType() const { return returnType; }
  int GetNumPhases() const { return numPhases; }

  // Create instances of the family upon request
  UTL::TMFamily* CreateFamilyInstance(evm_MethodPtrRec *parent);
  void DeleteFamilyInstance(UTL::TMFamily *);

  // breakpoint suppot
  bool StoreLocalBreakpoints();  // Get breakpoints from UTL_TMMidData
  bool StoreGlobalBreakpoints(); // Get breakpoints from UTL_TMMidData
  const int NumLocalBreakpoints() const;
  const int NumGlobalBreakpoints() const;
  const char* GetLocalBreakpoint(const int which) const;
  const char* GetGlobalBreakpoint(const int which) const;
 
protected:
  virtual ~UTL_TMFamily();

  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                              const char *select = NULL) const;

  virtual void SetMidData__vtl(UTL_MidData *mid);

private:
  ExprType returnType;
  int numPhases;
  
  // not implemented
  UTL_TMFamily(const UTL_TMFamily&);
  UTL_TMFamily& operator=(const UTL_TMFamily&);

  // breakpoint support
  Chrptr1dArray localBreakpoints;  // Array to hold breakpoints in shared memory.
  Chrptr1dArray globalBreakpoints; // Array to hold breakpoints in shared memory
};


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_FuncDescriptor
//
////////////////////////////////////////////////////////////////////////////////

class UTL_FDMidData;
class UTL_FuncDescriptor : public UTL_BaseMid {
public:
  UTL_FuncDescriptor(const char *nm);
  UTL_FuncDescriptor(UTL_FDMidData&);

  // FIXME -- move this into the base class
  // for methods it can store tm_rslt or whatever we decide methods will return
  const ExprType& GetReturnExprType() const;
  UTL::SV_TYPE GetReturnSVType() const;
  UTL::SV_CONFIG GetReturnSVConfig() const;
  const char* GetReturnTypeStr() const;
  bool ReturnTypeIsPlainBasicVar() const;

  // this pointer is only valid in the utlrt process
  const std::type_info* GetReturnTypeInfo() const;

  // returns true if this function can be used as a user function
  // that means it has only single site data in both its args and return type
  bool ValidForUserFunction() const;

  // Expressions calling this function as a UserFunction need to register themselves
  void AddClientExpression(Expr*);
  void RemoveClientExpression(Expr*);

  UTL::BasicVar Execute(UTL::BasicVar *params, int numActualParams);

protected:
  virtual ~UTL_FuncDescriptor();
  
  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                              const char *select = NULL) const;

  virtual void SetMidData__vtl(UTL_MidData *mid);

  void SetReturnMidData(UTL_FDMidData *mid);

private:
  ExprType returnType;
  UTL::SV_TYPE returnSVType;
  UTL::SV_CONFIG returnSVConfig;
  UTL::SV_TYPE retArrOfType;
  UTL::SV_CONFIG retArrOfConfig;
  sm_chrptr returnTypeStr;
  bool retTypeIsPlainBasicVar;
  
  bool validForUserFunction;
  ExprArray clientExpressions;

  // not implemented
  UTL_FuncDescriptor(const UTL_FuncDescriptor&);
  UTL_FuncDescriptor& operator=(const UTL_FuncDescriptor&);
};


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_DatalogMethod
//
////////////////////////////////////////////////////////////////////////////////

class UTL_DatalogMethodMidData;

class UTL_DatalogMethod : public UTL_BaseMid
{
public:
  UTL_DatalogMethod(const char *nm);
  UTL_DatalogMethod(UTL_DatalogMethodMidData&);

  // Create instances of the family upon request
  UTL::DatalogMethod *CreateInstance();
 
  int GetNumFormats() const;
  const char *GetFormatName(int index) const;
  int GetNumAttributes() const;
  const char *GetAttributeName(int index) const;
  bool GetAttributeValue(int index) const;
  bool GetDestinationDisable(const char *format, int which) const;

  void UpdateTestProg(const UTL_DatalogMethod * oldPtr) const;
protected:
  virtual ~UTL_DatalogMethod();

  virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                              const char *select = NULL) const;
  virtual void SetMidData__vtl(UTL_MidData *mid);

private:
  int NumFormats;
  Chrptr1dArray FormatNames;
  Chrptr1dArray AttributeNames;
  IntArray AttributeValues;
  IntArray DestinationDisables;
  // Not implemented
  UTL_DatalogMethod(const UTL_DatalogMethod &);
  UTL_DatalogMethod &operator=(const UTL_DatalogMethod &);
};



