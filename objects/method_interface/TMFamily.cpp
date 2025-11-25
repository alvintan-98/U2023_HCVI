//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TMFamily.cpp
// Created: Aug 07, 2007
// Description:
//

#include <TMFamily.h>
#include <vector>
#include "thread_exception.hxx"

#include <UTLErrorHandlerSA.hxx>

using namespace UTL;
using namespace std;

////////////////////////////////////////////////////////////////////////////////
//
//  Classes TMParameterData and TMParameterList
//
////////////////////////////////////////////////////////////////////////////////
namespace UTL
{
    class TMParameterDataInternalData
    {
    public:
        // These first two constructors are needed for the list below
        TMParameterDataInternalData();
        ~TMParameterDataInternalData();

	TMParameterDataInternalData &operator= (const TMParameterDataInternalData &other);
        BasicVar *actualParam;
        StringS name;
        StringS defaultValue;
        BoolS isObject;
        TM_PARAM_DIRECTION direction;
        StringS1D attributes;

        // this should really be static but I cannot construct it statically until Mark
        // resolves issues related to static construction inter-dependencies
        StringS attributeDelimiter;
    };


    class TMParameterListInternalData
    {
    public:
        TMParameterListInternalData();
        ~TMParameterListInternalData();

        std::vector<TMParameterData> parameters;
    };

////////////////////////////////////////////////////////////////////////////////
//
//  Class TMFamilyInternalData
//
////////////////////////////////////////////////////////////////////////////////
    class TMFamilyInternalData
    {
    public:
        TMFamilyInternalData();
        ~TMFamilyInternalData();
        TMParameterList parameters;

        BoolM initStatus;
        BoolM paramCheckStatus;

        BoolS varianceChecked;
        BoolS invariant;

        BasicVar value;
        EnumM<UTL::TM_RESULT> result;

        BasicVar valueType;

        // use this for comparison so I don't construct it every time status is checked
        // this can be static in the check functions when statics work
        BoolM falseStatus;

        // Add members to hold breakpoint names
        StringS1D localBreakpoints;
        StringS1D globalBreakpoints;
        int numLocalBreakpoints;
        int numGlobalBreakpoints;

        int numPhases;

        int debugRow;
        UTL::StringS debugParameter;

    };
}


////////////////////////////////////////////////////////////////////////////////
//
//  Class TMParameterDataInternalData
//
////////////////////////////////////////////////////////////////////////////////
static const char *ATTR_DELIM = ":";

TMParameterDataInternalData::TMParameterDataInternalData()
  : actualParam(NULL),
    name(),
    defaultValue(),
    isObject(false),
    direction(TM_NO_PARAM_DIRECTION),
    attributes(),
    attributeDelimiter(ATTR_DELIM)
{
}

TMParameterDataInternalData::~TMParameterDataInternalData()
{
    // Do I have to do anything about the strings??????
}

TMParameterDataInternalData &TMParameterDataInternalData::operator=(const TMParameterDataInternalData &other)
{
    actualParam = other.actualParam;
    name = other.name;
    defaultValue = other.defaultValue;
    isObject = other.isObject;
    direction = other.direction;
    attributes = other.attributes;
    attributeDelimiter = other.attributeDelimiter;

    return *this;
}

////////////////////////////////////////////////////////////////////////////////
//
//  Class TMParameterData
//
////////////////////////////////////////////////////////////////////////////////

TMParameterData::TMParameterData()
{
    data = new TMParameterDataInternalData();
}
    

TMParameterData::TMParameterData(const TMParameterData &other)
{
    data = new TMParameterDataInternalData();
    if (data && other.data)
    {
	*data = *(other.data);
    }
}


TMParameterData::TMParameterData(BasicVar &param, const StringS &nm, const StringS &def,
                                 TM_PARAM_DIRECTION dir)
{
    data = new TMParameterDataInternalData();
    if (data) 
    {
	data->actualParam = (BasicVar*)&param;
	data->name = nm;
	data->defaultValue = def;
	data->direction = dir;
	
    }
}


TMParameterData::TMParameterData(Object &param, const StringS &nm, const StringS &def,
                                 TM_PARAM_DIRECTION dir)
{
    data = new TMParameterDataInternalData();
    if (data) 
    {
	data->actualParam = (BasicVar*)&param;
	data->name = nm;
	data->defaultValue = def;
	data->isObject = true;
	data->direction = dir;
	
    }
}


TMParameterData::~TMParameterData()
{
    if (data)
	delete data;
}


TMParameterData& TMParameterData::operator=(const TMParameterData &other)
{
    if (data && other.data)
    {
	*data = *(other.data);
    }
    return *this;
}


bool TMParameterData::IsObject() const
{
  return data->isObject;
}


const BasicVar& TMParameterData::GetValue() const
{
  static BasicVar empty;
  if (data->actualParam == NULL  ||  data->isObject)
    return empty;
  
  return *(data->actualParam);
}


void TMParameterData::SetValue(const BasicVar &val)
{
  if (data->actualParam != NULL  &&  !data->isObject)
      *(data->actualParam) = val;
}


const Object& TMParameterData::GetObject() const
{
  static Object empty;
  if (data->actualParam == NULL  ||  !data->isObject)
    return empty;
  
  return (const Object&)(*(data->actualParam));
}


void TMParameterData::SetObject(const Object &obj)
{
  if (data->actualParam != NULL  &&  data->isObject)
      *(data->actualParam) = (BasicVar&)obj;
}


const StringS& TMParameterData::GetName() const
{
  return data->name;
}

const StringS& TMParameterData::GetDefault() const
{
  return data->defaultValue;
}

TM_PARAM_DIRECTION TMParameterData::GetDirection() const
{
  return data->direction;
}


const StringS1D& TMParameterData::GetAttributes() const
{
  return data->attributes;
}


StringS TMParameterData::GetAttribute(const StringS &attrName) const
{
  //bool found = false;
  StringS value;

  /*
  // the const iterator crashes trying to construct
  // so cast away the constness for now and show this to Mark
  TMParameterData *non_const_this = (TMParameterData *)this;
  for(StringSLIter iter(non_const_this->attributes.Begin()); !iter.End() && !found; ++iter) {
    StringS attr = *iter;
    int delimPos = attr.Find(attributeDelimiter);
    if (attr.Substring(0, delimPos) == attrName) {
      found = true;
      int attrLen = attr.Length();

      // I expect this to be a single character, e.g. a colon, but no reason not to
      // go ahead and handle a multiple character delimiter (we might want 2 colons)
      int delimLen = attributeDelimiter.Length();
      
      value = attr.Substring(delimPos+delimLen, attrLen - (delimPos + delimLen));
    }
  }
  */

  int numAttr = data->attributes.GetSize();
  for (int i = 0; i < numAttr; i++) {
    const StringS attr = data->attributes[i];
    int delimPos = attr.Find(data->attributeDelimiter);
    if (delimPos < 0  &&  attr == attrName) {
      // found the attribute but it has no value so we are done
      break;
    }
    else if (attr.Substring(0, delimPos) == attrName) {
      //found = true;
      int attrLen = attr.Length();

      // I expect this to be a single character, e.g. a colon, but no reason not to
      // go ahead and handle a multiple character delimiter (we might want 2 colons)
      int delimLen = data->attributeDelimiter.Length();
      
      value = attr.Substring(delimPos+delimLen, attrLen - (delimPos + delimLen));
    }
  }
  
  return value;
}


void TMParameterData::SetAttribute(const StringS &attrName, const StringS &attrValue)
{
  // attribute name is required, if empty then don't do anything
  if (attrName.Length() <= 0) return;

  int attrPos = -1;
  int listPos = 0;
  // neither duplicates nor replacements are allowed
  // add that error checking later
  /*
  for(StringSLIter iter(attributes.Begin()); !iter.End(); ++iter, ++listPos) {
    StringS attr = *iter;
    int delimPos = attr.Find(attributeDelimiter);
    if (attr.Substring(0, delimPos) == attrName) { 
      attrPos = listPos;   // found it
      break;
    }
  }
  */

  // Some attributes don't have a value, so if there isn't one then don't put in the
  // delimiter 
  StringS newAttr;
  if (attrValue.Length() > 0)
    newAttr = attrName + data->attributeDelimiter + attrValue;
  else
    newAttr = attrName;
  
  // for now always add to the end of the list
  //this is for StringSL -- attributes.PushBack(newAttr);
  int numAttr = data->attributes.GetSize();
  data->attributes.Resize(numAttr+1);   // inefficient, but works for now
  data->attributes[numAttr] = newAttr;
}



////////////////////////////////////////////////////////////////////////////////
//
//  Class TMParameterListInternalData
//
////////////////////////////////////////////////////////////////////////////////
// Not sure if I want to make these member variables and add them as args to
// the constructor or not - it only makes sense to do that if I am going to add
// API for setting them to TMFamily... so this will do for now.
const int ParamListInitialSize = 20;
const int ParamListStepSize = 20;

TMParameterListInternalData::TMParameterListInternalData()
  : parameters()
{
  // presize the array
  // may want to give method writers a way to presize this
  // note that I am not passing this into the constructor because it is not clear to
  // me if that will result in setting the size or capacity of the vector and I want
  // to be sure to set the capacity
  parameters.reserve(ParamListInitialSize);
}

TMParameterListInternalData::~TMParameterListInternalData()
{
  // I don't think I have to do anything for the vector, but need to check on that
}


////////////////////////////////////////////////////////////////////////////////
//
//  Class TMParameterList
//
////////////////////////////////////////////////////////////////////////////////
TMParameterList::TMParameterList()
{
    data = new TMParameterListInternalData();
}


TMParameterList::~TMParameterList()
{
    if (data)
	delete data;
}


int TMParameterList::GetNumParameters() const
{
  return data->parameters.size();
}


void TMParameterList::AddParameter(const TMParameterData &param)
{
    InsertParameter(-1, param);
}

void TMParameterList::InsertParameter(int index, const TMParameterData &param)
{
    // grow the vector if we need to
    if (data->parameters.size() == data->parameters.capacity())
	    data->parameters.reserve(data->parameters.size() + ParamListStepSize);

    if (index < 0 || index > data->parameters.size())
        data->parameters.push_back(param);
    else
        data->parameters.insert(data->parameters.begin() + index, param);
}


TMParameterData& TMParameterList::operator[](int which)
{
  return data->parameters.at(which);
}


const TMParameterData& TMParameterList::operator[](int which) const
{
  return data->parameters.at(which);
}


int TMParameterList::FindParameter(const StringS &paramName) const
{
  int paramLoc = -1;
  
  int listPos = 0;
  vector<TMParameterData>::const_iterator iter;
  for (iter = data->parameters.begin(); iter != data->parameters.end(); ++iter, ++listPos) {
    const TMParameterData &paramData = *iter;
    if (paramData.GetName() == paramName) {
      // found it
      paramLoc = listPos;
      break;
    }
  }

  return paramLoc;
}


////////////////////////////////////////////////////////////////////////////////
//
//  Class TMFamilyInternalData
//
////////////////////////////////////////////////////////////////////////////////
TMFamilyInternalData::TMFamilyInternalData()
  : parameters(),
    initStatus(false),
    paramCheckStatus(false),
    varianceChecked(false),
    invariant(false),
    value(),
    result(TM_NOTEST),
    valueType(),
    falseStatus(false),
    localBreakpoints(10),
    globalBreakpoints(10),
    numLocalBreakpoints(0),
    numGlobalBreakpoints(0),
    numPhases(0),
    debugRow(-1)
{
}

TMFamilyInternalData::~TMFamilyInternalData()
{
}

////////////////////////////////////////////////////////////////////////////////
//
//  Class TMFamily
//
////////////////////////////////////////////////////////////////////////////////
TMFamily::TMFamily()
{
    data = new TMFamilyInternalData;
}


TMFamily::~TMFamily()
{
    if (data)
        delete data;
}


void TMFamily::AddInputParameter(BasicVar &param, const StringS &name)
{
  AddInputParameter(param, name, StringS());
}


// This is a wrapper around EV_CheckNameSyntax that I wrote just for TMFamily to use
// so it doesn't need to have knowledge about some of the other arg types in that
// function. This function is in symtab.cpp with EV_CheckNameSyntax.
extern bool CheckParamNameSyntax(const char *name);

void TMFamily::InsertInputParameter(int position, BasicVar &param, const StringS &name,
                                 const StringS &defaultVal)
{
  if (!CheckParamNameSyntax(name)) {
    StringS errMsg("Parameter named ");
    errMsg += name;
    errMsg += " has been added to a test method. Parameter names must be of the form: [_a-zA-Z][_a-zA-Z0-9]*\n If you put this argument into a test block and save it, your una file will have load errors.\n";
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (const char*) errMsg);
  }

  data->parameters.InsertParameter(position, TMParameterData(param, name, defaultVal, TM_INPUT_PARAM));
}

void TMFamily::AddInputParameter(BasicVar &param, const StringS &name,
                                 const StringS &defaultVal)
{
    InsertInputParameter(-1, param, name, defaultVal);
}

void TMFamily::AddNewInputParameter(BasicVar &param, const StringS &name)
{
  AddInputParameter(param, name, StringS());
}

void TMFamily::AddNewInputParameter(BasicVar &param, const StringS &name,
                                    const StringS &defaultVal)
{
    AddInputParameter(param, name, defaultVal);
}


void TMFamily::AddInputParameter(Object &param, const StringS &name)
{
  AddInputParameter(param, name, StringS());
}


void TMFamily::AddInputParameter(Object &param, const StringS &name,
                                 const StringS &defaultVal)
{
  if (!CheckParamNameSyntax(name)) {
    StringS errMsg("Parameter named ");
    errMsg += name;
    errMsg += " has been added to a test method. Parameter names must be of the form: [_a-zA-Z][_a-zA-Z0-9]*\n If you put this argument into a test block and save it, your una file will have load errors.\n";
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (const char*) errMsg);
  }

  data->parameters.AddParameter(TMParameterData(param, name, defaultVal, TM_INPUT_PARAM));
}

void TMFamily::AddOutputParameter(BasicVar &param, const StringS &name)
{
    InsertOutputParameter(-1, param, name);
}

void TMFamily::InsertOutputParameter(int position, BasicVar &param, const StringS &name)
{
  if (!CheckParamNameSyntax(name)) {
    StringS errMsg("Parameter named ");
    errMsg += name;
    errMsg += " has been added to a test method. Parameter names must be of the form: [_a-zA-Z][_a-zA-Z0-9]*\n If you put this argument into a test block and save it, your una file will have load errors.\n";
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (const char*) errMsg);
  }

  data->parameters.InsertParameter(position, TMParameterData(param, name, StringS(), TM_OUTPUT_PARAM));
}

void TMFamily::AddOutputParameter(Object &param, const StringS &name)
{
    InsertOutputParameter(-1, param, name);
}

void TMFamily::InsertOutputParameter(int position, Object &param, const StringS &name)
{
  if (!CheckParamNameSyntax(name)) {
    StringS errMsg("Parameter named ");
    errMsg += name;
    errMsg += " has been added to a test method. Parameter names must be of the form: [_a-zA-Z][_a-zA-Z0-9]*\n If you put this argument into a test block and save it, your una file will have load errors.\n";
    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (const char*) errMsg);
  }

  data->parameters.InsertParameter(position, TMParameterData(param, name, StringS(), TM_OUTPUT_PARAM));
}


void TMFamily::SetParameterAttribute(const StringS &paramName, const StringS &attrName,
                                     const StringS &attrValue)
{
  int paramIndex = (int)GetParameterIndex(paramName);

  if (paramIndex >= 0)
    data->parameters[paramIndex].SetAttribute(attrName, attrValue);
}


const BasicVar& TMFamily::GetValueType() const
{
  return data->valueType;
}


void TMFamily::SetValueType(const BasicVar &valType)
{
  data->valueType = valType;
}


int TMFamily::GetNumParameters() const
{
  return data->parameters.GetNumParameters();
}


bool TMFamily::ValidParameterIndex(int which) const
{
  bool valid = false;
  if (which >= 0  &&  which < GetNumParameters())
    valid = true;

  return valid;
}


const StringS& TMFamily::GetParameterName(int which) const
{
  if (ValidParameterIndex(which))
    return data->parameters[which].GetName();
  else
    return UTL_VOID;
}


TM_PARAM_DIRECTION TMFamily::GetParameterDirection(int which) const
{
  if (ValidParameterIndex(which))
    return data->parameters[which].GetDirection();
  else
    return TM_NO_PARAM_DIRECTION;
}


const StringS& TMFamily::GetParameterDefault(int which) const
{
  if (ValidParameterIndex(which))
    return data->parameters[which].GetDefault();
  else
    return UTL_VOID;
}


const StringS1D& TMFamily::GetParameterAttributes(int which) const
{
  if (ValidParameterIndex(which))
    return data->parameters[which].GetAttributes();
  else
    return UTL_VOID;
}

const StringS TMFamily::GetParameterAttribute(int whichParam,
                                              const StringS &attrName) const
{
  if (ValidParameterIndex(whichParam))
    return data->parameters[whichParam].GetAttribute(attrName);
  else
    return UTL_VOID;
}


bool TMFamily::ParameterIsObject(int which) const
{
  bool isObj = false;
  if (ValidParameterIndex(which))
    isObj = data->parameters[which].IsObject();

  return isObj;
}


const BasicVar& TMFamily::GetParameterValue(int which) const
{
  if (ValidParameterIndex(which))
    return data->parameters[which].GetValue();
  else
    return UTL_VOID;
}


void TMFamily::SetParameterValue(int which, const BasicVar &val)
{
  if (ValidParameterIndex(which))
    data->parameters[which].SetValue(val);
}


const Object& TMFamily::GetParameterObject(int which) const
{
  if (ValidParameterIndex(which))
    return data->parameters[which].GetObject();
  else
    return UTL_VOID;
}


void TMFamily::SetParameterObject(int which, const Object &obj)
{
  if (ValidParameterIndex(which))
    data->parameters[which].SetObject(obj);
}


int TMFamily::GetParameterIndex(const StringS &paramName) const
{
  return data->parameters.FindParameter(paramName);
}


TM_RETURN TMFamily::DoAction(TM_ACTION)
{
  return TM_NO_RETURN;
}


const BasicVar& TMFamily::GetValue() const
{
  return data->value;
}


const UTL::EnumM<TM_RESULT>& TMFamily::GetResult() const
{
  return data->result;
}
  

void TMFamily::SetValue(const BasicVar &val)
{
  data->value = val;
}


void TMFamily::SetResult(const UTL::EnumM<UTL::TM_RESULT> &rslt)
{
  data->result = rslt;
}


bool TMFamily::HasValue(TM_RETURN actionReturn)
{
  return (actionReturn == TM_HAS_VALUE  ||  actionReturn == TM_HAS_VALUE_AND_RESULT);
}
  

bool TMFamily::HasResult(TM_RETURN actionReturn)
{
  return (actionReturn == TM_HAS_RESULT  ||  actionReturn == TM_HAS_VALUE_AND_RESULT);
}


void TMFamily::HandleError() const
{
  
}


StringS TMFamily::TranslateMethodArguments(const StringS &blockStr) const
{
  return UTL_VOID;
}


void TMFamily::ProcessStart()
{
  // nothing to do in this base class version
}


bool TMFamily::NeedsInitialized() const
{
  return data->initStatus.AnyEqual(data->falseStatus);
}


void TMFamily::SetNeedsInitialization()
{
  data->initStatus = false;
}


bool TMFamily::NeedsParamCheck() const
{
  return data->paramCheckStatus.AnyEqual(data->falseStatus);
}


void TMFamily::SetNeedsParamCheck()
{
  data->paramCheckStatus = false;
}


bool TMFamily::VarianceChecked() const
{
  return (bool)data->varianceChecked;
}


bool TMFamily::Invariant() const
{
  return (bool)data->invariant;
}


void TMFamily::SetInvariant(bool invary)
{
  data->invariant = invary;
  data->varianceChecked = true;
}


void TMFamily::ClearInvariant()
{
  data->varianceChecked = false;
  data->invariant = false;
}


bool TMFamily::ExecutePrepareOnLoad()
{
    TM_RETURN actionReturn = DoAction(TM_PREPARE_ON_LOAD);

  // The TM_PREPARE_ON_LOAD action does not have a return value. But we decided to go
  // ahead and return a bool from this function to give us the option of changing our
  // mind later without having to incur an API change in TMFamily. 
  return true;
}


bool TMFamily::ExecutePrepareOnDemand()
{
  TM_RETURN actionReturn = DoAction(TM_PREPARE_ON_DEMAND);

  // The TM_PREPARE_ON_DEMAND action does not have a return value. But we decided to go
  // ahead and return a bool from this function to give us the option of changing our
  // mind later without having to incur an API change in TMFamily. 
  return true;
}


BoolM TMFamily::ExecuteInitialization()
{
  data->initStatus = false;

  TM_RETURN actionReturn = DoAction(TM_INITIALIZE);

  // Initialize should always return a BoolM return value
  if (TMFamily::HasValue(actionReturn)) {
    const BasicVar& returnVal = GetValue();

    if (returnVal.GetConfig() == SV_SCALAR_M  &&  returnVal.GetType() == SV_BOOL) {
      data->initStatus = returnVal.GetBoolM();
    }
  }

  return data->initStatus;
}



#include <UTL_ModelInterface.h>
class UTLValidateContext {		// this is done as a class so it will get unravelled if needed
    public:
	UTLValidateContext()
	{
	    UTL_SetDriversToValidate();
	}
	~UTLValidateContext()
	{
	    UTL_SetDriversToExecute();
	}
    private:
};


BoolM TMFamily::ExecuteParamCheck()
{
  data->paramCheckStatus = false;
  TM_RETURN actionReturn;

  try
  {
    UTLValidateContext vcxt;
    actionReturn = DoAction(TM_PARAMETER_CHANGE);
  }
  catch (LTXC::Exception::ResetExecution &ex) 
  {
       // we got an exception, handle it just like a param check failure
       SetValue(BoolM(false));
       actionReturn = TM_HAS_VALUE;
  }

  // ParamCheck should always return a BoolM return value
  if (TMFamily::HasValue(actionReturn)) {
    const BasicVar& returnVal = GetValue();

    if (returnVal.GetConfig() == SV_SCALAR_M  &&  returnVal.GetType() == SV_BOOL) {
      data->paramCheckStatus = returnVal.GetBoolM();
    }
  }

  return data->paramCheckStatus;
}


BoolM TMFamily::ExecuteRTParamCheck()
{
  BoolM rtParamCheckStatus(false);

  UTLValidateContext vcxt;
  TM_RETURN actionReturn = DoAction(TM_RTV_CHANGE);

  // ParamCheck should always return a BoolM return value
  if (TMFamily::HasValue(actionReturn)) {
    const BasicVar& returnVal = GetValue();

    if (returnVal.GetConfig() == SV_SCALAR_M  &&  returnVal.GetType() == SV_BOOL) {
      rtParamCheckStatus = returnVal.GetBoolM();
    }
  }

  return rtParamCheckStatus;
}


bool TMFamily::AddLocalBreakpoint(const char* brkpt)
{
    bool result = false;
    if (brkpt == NULL) return result;

    if (data->numLocalBreakpoints >= data->localBreakpoints.GetSize()) {
	data->localBreakpoints.Resize(data->numLocalBreakpoints+10);
    }
    data->localBreakpoints[data->numLocalBreakpoints++] = brkpt;
    result = true;
    return result;
}


bool TMFamily::AddGlobalBreakpoint(const char* brkpt)
{
    bool result = false;
    if (brkpt == NULL) return result;

    if (data->numGlobalBreakpoints >= data->globalBreakpoints.GetSize()) {
	data->globalBreakpoints.Resize(data->numGlobalBreakpoints+10);
    }
    int last = data->globalBreakpoints.GetSize();
    data->globalBreakpoints[data->numGlobalBreakpoints++] = brkpt;
    result = true;
    return result;
}

const StringS1D& TMFamily::GetLocalBreakpoints() 
{
    if (data->numLocalBreakpoints < data->localBreakpoints.GetSize()) {
	data->localBreakpoints.Resize(data->numLocalBreakpoints);
    }
    return data->localBreakpoints;
}

const StringS1D& TMFamily::GetGlobalBreakpoints() 
{
    if (data->numGlobalBreakpoints < data->globalBreakpoints.GetSize()) {
	data->globalBreakpoints.Resize(data->numGlobalBreakpoints);
    }
    return data->globalBreakpoints;
}

int TMFamily::GetNumPhases() const
{
  return data->numPhases;
}


void TMFamily::SetNumPhases(IntS numPhases)
{
  data->numPhases = (int)numPhases;
}
