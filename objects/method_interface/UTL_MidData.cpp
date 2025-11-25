//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_MidData.cpp
// Created: Aug 14, 2007
// Description:
//

// for evm_MethodPtrRec

#include <TestProg.hxx>


#include <evUserCallBreakpointHook.h>

#include <UTL_BaseMid.h>
#include <UTL_UTest.h>
#include <UTL_FunctionCall.h>
#include <UTL_ApplicationLibrary.h>

#include <TMFamily.h>


#include <VarSupport.h>

using namespace UTL; 
using namespace std;

////////////////////////////////////////////////////////////////////////////////
//
//  static member functions of class UTL_MidData
//
////////////////////////////////////////////////////////////////////////////////
const char* UTL_MidData::ParamDirToString(UTL_MidData::ParamDirection dir)
{
  switch (dir) {
    case NO_DIRECTION: return "NO_DIRECTION";
    case INPUT:        return "INPUT";
    case OUTPUT:       return "OUTPUT";
  }
  return "";
}


UTL_MidData::ParamAttribute UTL_MidData::StringToAttrType(const char *attrName)
{
  ParamAttribute attrType = NO_ATTRIBUTE;

  if (attrName != NULL) {
    if (strcmp(attrName, "parameter-group") == 0)
      attrType = PARAM_GROUP;
    else if (strcmp(attrName, "display-if") == 0)
      attrType = DISPLAY_IF;
    else if (strcmp(attrName, "tooltip") == 0)
      attrType = TOOLTIP;
    else if (strcmp(attrName, "description") == 0)
      attrType = DESCRIPTION;
    else if (strcmp(attrName, "needs-minor-id-init") == 0)
      attrType = MINOR_ID_INIT;
    else if (strcmp(attrName, "restrict-type") == 0)
      attrType = RESTRICT_TYPE;
    else if (strcmp(attrName, "use-finders") == 0)
      attrType = USE_FINDERS;
    else if (strcmp(attrName, "is-runtime-variant") == 0)
      attrType = IS_RUNTIME_VARIANT;
    else if (strcmp(attrName, "fixed-array-length") == 0)
      attrType = FIXED_ARRAY_LENGTH;
    }

  return attrType;
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_MidData
//
////////////////////////////////////////////////////////////////////////////////

static vector<UTL_MidData *> &midTable()
{
	static vector<UTL_MidData*> *Table = new vector<UTL_MidData *>;

	return *Table;
}


UTL_MidData::UTL_MidData(MidType mType, const char *nm, const char *dateTime, 
                         const char *fname, int line)
  : name(nm),
    dateTimeStamp(dateTime),
    filename(fname),
    linenum(line),
    numParams(0),    // the subclass constructor initializes the parameters
    paramData(NULL),
    numParamGroups(0),
    paramGroups(),
    tableIndex(-1),
    midType(mType),
    myDLLHandle( 0 ),
    myDLLPath(),
    myDLLInstalled( false ),
    myShmemMid( NULL ),
    isSureTest(false)
{
  // Add myself to the static table
  // We might want to presize this - not sure how efficiently vectors grow themselves.
  tableIndex = midTable().size();
  midTable().push_back(this);
}


UTL_MidData::~UTL_MidData()
{
  // remove myself from the table
  UTL_MidData  *&tableRef = midTable().at(tableIndex);
  tableRef = NULL;

  // first delete all the values in attribute pairs in the param data and then delete
  // the array of data 
  if (paramData != NULL) {
    int numParams = GetNumParams();
    for (int p = 0; p < numParams; p++) {
      int numAttr = GetNumParamAttributes(p);
      for (int a = 0; a < numAttr; a++) {
        delete[] paramData[p].attributes[a].value;
      }
    }
    delete[] paramData;
    paramData = NULL;
  }

  // delete my parameter groups
  for (int j = 0; j < numParamGroups; j++){
    ParamGroup *&pGroup = paramGroups.at(j);
    delete pGroup;
    pGroup = NULL;
  }

  myDLLHandle    = 0;

  if( myDLLInstalled )
  {
     if( myShmemMid )
     {
        myShmemMid->unlink_method();
        myShmemMid->ZapMidData();
        myShmemMid = NULL;
     }
     myDLLInstalled = false;
  }
}


const char* UTL_MidData::GetName() const
{
  return name.c_str();
}


const char *UTL_MidData::GetDateTimeStamp() const
{
  return dateTimeStamp.c_str();
}


bool UTL_MidData::SameDateTimeStamp(const char *dateTime) const
{
  bool same = false;

  const char *myDateTimeStamp = GetDateTimeStamp();
  if (myDateTimeStamp != NULL  &&  dateTime != NULL  &&
      strcmp(myDateTimeStamp, dateTime) == 0)
    same = true;

  return same;
}


const char* UTL_MidData::GetFileName() const
{
  return filename.c_str();
}

  
int UTL_MidData::GetLineNumber() const
{
  return linenum;
}


bool UTL_MidData::ValidParamIndex(int which) const
{
  return (which >= 0  &&  which < GetNumParams());
}


int UTL_MidData::GetNumParams() const
{
  return numParams;
}


const char* UTL_MidData::GetParamName(int which) const
{
  const char *nm = NULL;

  if (ValidParamIndex(which))
    nm = paramData[which].name.c_str();
      
  return nm;
}


SV_TYPE UTL_MidData::GetParamType(int which) const
{
  SV_TYPE type = SV_TYPE_NONE;

  if (ValidParamIndex(which))
    type = paramData[which].svType;
      
  return type;
}


SV_CONFIG UTL_MidData::GetParamConfig(int which) const
{
  SV_CONFIG config = SV_CONFIG_NONE;

  if (ValidParamIndex(which))
    config = paramData[which].svConfig;

  return config;
}


const char* UTL_MidData::GetParamTypeStr(int which) const
{
  const char *typeStr = NULL;
  if (ValidParamIndex(which))
    typeStr = paramData[which].typeStr.c_str();

  return typeStr;
}


UTL_MidData::ParamDirection UTL_MidData::GetParamDirection(int which) const
{
  UTL_MidData::ParamDirection dir = UTL_MidData::NO_DIRECTION;

  if (ValidParamIndex(which))
    dir = paramData[which].dir;

  return dir;
}


const type_info *UTL_MidData::GetParamTypeInfo(int which) const
{
  const type_info *tInfo = NULL;

  if (ValidParamIndex(which))
    tInfo = paramData[which].typeInfo;

  return tInfo;
}


const char* UTL_MidData::GetParamDefaultValue(int) const
{
  return NULL;
}


std::string UTL_MidData::GetParamUnit(int) const
{
  return "";
}


int UTL_MidData::GetNumParamAttributes(int which) const
{
  int numAttr = 0;
  if (ValidParamIndex(which))
    numAttr = paramData[which].attributes.size();
  return numAttr;
}


UTL_MidData::ParamAttribute 
UTL_MidData::GetParamAttribute(int whichParam, int whichAttr) const
{
  ParamAttribute attr = NO_ATTRIBUTE;
  if (whichAttr >= 0  &&  whichAttr < GetNumParamAttributes(whichParam))
    attr = paramData[whichParam].attributes[whichAttr].type;
  return attr;
}

const char* UTL_MidData::GetParamAttributeValue(int whichParam, int whichAttr) const
{
  const char *attrVal = NULL;
  if (whichAttr >= 0  &&  whichAttr < GetNumParamAttributes(whichParam))
    attrVal = paramData[whichParam].attributes[whichAttr].value;  
  return attrVal;
}


int UTL_MidData::GetNumParamGroups() const
{
  return numParamGroups;
}


const char* UTL_MidData::GetParamGroupName(int whichGroup) const
{
  const char *gName = NULL;
  if (whichGroup >= 0  &&  whichGroup < numParamGroups)
    gName = paramGroups.at(whichGroup)->name;
  return gName;
}


int UTL_MidData::GetNumParamsInGroup(int whichGroup)
{
  int numP = 0;
  if (whichGroup >= 0  &&  whichGroup < numParamGroups)
    numP = paramGroups.at(whichGroup)->numParamsInGroup;
  return numP;
}


int UTL_MidData::GetGroupParamIndex(int whichGroup, int whichParam) const
{
  int pIndex = -1;
  if (whichGroup >= 0  &&  whichGroup < numParamGroups) {
    ParamGroup *paramGroup = paramGroups.at(whichGroup);
    pIndex = paramGroup->paramIndices.at(whichParam);
  }
  return pIndex;
}


int UTL_MidData::GetTableIndex() const
{
  return tableIndex;
}


bool UTL_MidData::ValidateParamNames() const
{
  // make sure none of the parameter names are reserved words and if so do not
  // make/replace the shared memory mid
  for (int i = 0; i < numParams; i++) {
    BaseSymbol *lookForKeyword = TR_FindSymbol(paramData[i].name.c_str());

    // it's ok if it is a BaseSymbol name -- there is no ascii conflict with that
    // just make sure it is not a reserved word
    if (lookForKeyword != NULL && lookForKeyword->GetType() == EV_RESERVED_WORD) {
      string msg("Method named ");
      msg.append(name);
      msg.append(" cannot be loaded because it contains a parameter named '");
      msg.append(paramData[i].name);
      msg.append("' and that name is a RESERVED word.");

      // I tried this but my error did not show up in error tool...
      // I don't know if this is the code I should use or not
      // there is one called UTL_ERR_INVALID_NAME but it says it is critical and
      // implies it may terminate the program and that is not what I want here
      //UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.c_str(), NULL, __FILE__, __LINE__);
      //
      // reverting to tr_error_handler for now
      //tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
      //                __FILE__, __LINE__, msg.c_str());
      // Per Gary Murray, send this to the DataViewer
      printf("WARNING: %s\n", msg.c_str());

      return false;
    }
  }

  return true;
}


int UTL_MidData::InstallTableIntoSharedMemory(int startingIndex)
{
  SharedMemory::lock shmLock;
  
  int numInstalled = 0;
  int tableSize = total_mids();

  // first install all the enums
  for (int i = startingIndex; i < tableSize; i++) {
    UTL_MidData *mid = midTable()[i];
    if (mid != NULL  &&  mid->midType == ENUM_MID_DATA) {
      bool midStat = mid->InstallIntoSharedMemory();

      if (midStat) numInstalled++;
    }
  }

  // now install everything else
  for (int j = startingIndex; j < tableSize; j++) {
    UTL_MidData *mid = midTable()[j];
    if (mid != NULL  &&  mid->midType != ENUM_MID_DATA) {
      bool midStat = mid->InstallIntoSharedMemory();

      if (midStat) numInstalled++;
    }
  }

  // get dll file name
  const char *filename = 0;
  for (int idx = startingIndex; idx < tableSize && !filename; ++idx) {
    UTL_MidData *mid = midTable()[idx];
    if (mid)
      filename = mid->get_dll_path();
  }

  // delete all mid objects of the same file which has no mid data after install
  // this occurs when mid is not reloaded after compile
  if (filename) {
    ev_type types[] = { EV_MID_TM_FAMILY, EV_MID_FUNC_DESCRIPTOR, EV_MID_DATALOG_METHOD };
    for (int type = 0; type < 3; ++type) {
      int max = TR_GetNumOfNames(types[type], 0, 0, TRUE);
      if (max < 1)
        continue;

      // get all objects of the type
      BaseSymbol *objects[max];
      int numObj = EV_GetObjectPtrList(objects, max, types[type], 0, TRUE);

      // delete object if no mid data and from the same file
      for (int num = 0; num < numObj; ++num) {
        UTL_BaseMid *obj = (UTL_BaseMid *)objects[num];
        if (obj && !obj->GetMidData() && strcmp(obj->get_dll_path(), filename) == 0)
          obj->Destruct();
      }
    }
  }
  
  return numInstalled;
}

// Called from subclass -- needs to do some things differently for different
// subclasses, but so much of what it does is common that this was a better choice
// than having to make sure these functions all stay in sync when they need updating. 
bool UTL_MidData::InstallIntoSharedMemory(bool validateParamNames)
{
  ev_type evType = EV_NOTHING;
  switch(midType) {
  case METHOD_MID_DATA:          evType = EV_MID_TM_FAMILY;  break;
  case FUNCTION_MID_DATA:        evType = EV_MID_FUNC_DESCRIPTOR; break;
  case DATALOG_METHOD_MID_DATA:  evType = EV_MID_DATALOG_METHOD; break;
  default:
    return false;
  }

  if (validateParamNames  &&  !ValidateParamNames()) return false;

  UTL_BaseMid *oldMidPtr = FindMid(evType);

  // check the date on the old mid
  if(oldMidPtr != NULL && MidHasSameDate(oldMidPtr)) {
    // same compile date so does not need to be installed into shared memory
    // but we do need to update the DLLInfo for this new copy of the mid data
    return DLLInfoUpdate(oldMidPtr);
  }

  // copy the ancestor list because calling ReplaceExecObj will be updating the list
  int numAnc = 0;
  BaseStatusObj** anc = CopyAncestorsAndRename(oldMidPtr, numAnc);

  UTL_BaseMid *newMidPtr = NULL;
  switch (evType) {
  case EV_MID_TM_FAMILY:
    newMidPtr = new(BASE_SHMINFO) UTL_TMFamily((UTL_TMMidData&)*this);
    break;
  case EV_MID_FUNC_DESCRIPTOR:
    newMidPtr = new(BASE_SHMINFO) UTL_FuncDescriptor((UTL_FDMidData&)*this);
    break;
  case EV_MID_DATALOG_METHOD:
    newMidPtr = new(BASE_SHMINFO) UTL_DatalogMethod((UTL_DatalogMethodMidData&)*this);
    // SPR148615 - update test prog pointers from oldMidPtr to newMidPtr
    static_cast<const UTL_DatalogMethod*>(newMidPtr)->UpdateTestProg(static_cast<const UTL_DatalogMethod*>(oldMidPtr));
    break;
  }

  if (newMidPtr == NULL)
    // not sure what to do if this fails -- for now return false
    // the only way this can fail in shared memory is if we can't allocate another
    // segment, in which case I don't think we will end up back here
    // we can run tests in virtual memory also
    return false;

  ReplaceAncExecObj(anc, numAnc, oldMidPtr, newMidPtr);

  if (oldMidPtr != NULL) {
    // remove reference to the old shared memory mid object in the old mid data
    // this was the fix for SPR131951 and the only real change that was made to this
    // function when moving it here from the subclasses.
    UTL_MidData *oldMidData = oldMidPtr->GetMidData();
    if (oldMidData != NULL) oldMidData->zap_SMMidPtr();
    oldMidPtr->Destruct();
  }

  if (anc) delete[] anc;

  bool status = DLLInfoUpdate(newMidPtr);

  return status;  
}


bool UTL_MidData::DLLInfoUpdate( UTL_BaseMid* the_mid )
{
   myDLLInstalled = bool( the_mid );
   SetSMMidPtr( the_mid );

   if( the_mid )
   {
      the_mid->SetMidData( this );
      if( get_dll_handle() )
      {
         the_mid->set_dll_path( get_dll_path() );
         the_mid->link_method();
      }
      else the_mid->set_dll_path( 0 );
   }
   return true;
}


UTL_BaseMid* UTL_MidData::FindMid(ev_type requiredType)
{
  BaseSymbol *baseSym = TR_FindSymbol(GetName());
  UTL_BaseMid *midPtr = NULL;

  if (baseSym != NULL) {
    if (baseSym->GetType() != requiredType)
      // Error, name already exists as something else
      // NEED TO ADD ERROR MESSAGE
      return NULL;
    else
      midPtr = (UTL_BaseMid*)baseSym;
  }

  return midPtr;
}


bool UTL_MidData::MidHasSameDate(UTL_BaseMid *oldBaseMid)
{
  bool sameDate = false;

  if (oldBaseMid != NULL) {
    UTL_MidData *oldMidPtr = oldBaseMid->GetMidData();
    if (oldMidPtr != NULL)
      sameDate = SameDateTimeStamp(oldMidPtr->GetDateTimeStamp());
  }

  return sameDate;
}


BaseStatusObj** UTL_MidData::CopyAncestorsAndRename(UTL_BaseMid *oldMidPtr, 
                                                    int &numAnc)
{
  BaseStatusObj** anc = NULL;
  numAnc = 0;
  if (oldMidPtr != NULL) {
    numAnc = oldMidPtr->NumAncestors();
    if (numAnc > 0) {
      anc = new BaseStatusObj*[numAnc];   // caller needs to delete this
      for (int ii = 0; ii < numAnc; ++ii)
        anc[ii] = oldMidPtr->GetAncestor(ii);
    }
    oldMidPtr->Rename(oldMidPtr->MakeNewName("EVMIDNAME"));
  }
  return anc;
}


void UTL_MidData::ReplaceAncExecObj(BaseStatusObj **anc, int numAnc, 
                                    UTL_BaseMid *oldMidPtr, UTL_BaseMid *newMidPtr)
{
  if (anc == NULL  ||  oldMidPtr == NULL  ||  newMidPtr == NULL) return;

  for (int ii = 0; ii < numAnc; ++ii) {
     BaseStatusObj* bso = anc[ii];
     if (bso) {
       if (bso->GetType() == EV_UTEST) {
         UTL_UTest* test = (UTL_UTest*)bso;
         test->ReplaceExecObject(*oldMidPtr, *newMidPtr);
       }
       else if (bso->GetType() == EV_FUNCTION_CALL && 
                oldMidPtr->GetType() == EV_MID_FUNC_DESCRIPTOR  &&
                newMidPtr->GetType() == EV_MID_FUNC_DESCRIPTOR) {
         UTL_FunctionCall *fcall = (UTL_FunctionCall*)bso;
         UTL_FuncDescriptor *oldFd = (UTL_FuncDescriptor*)oldMidPtr;
         UTL_FuncDescriptor *newFd = (UTL_FuncDescriptor*)newMidPtr;
         fcall->ReplaceFuncDescriptor(*oldFd, *newFd);
       }
     }
  }
}


int UTL_MidData::total_mids()
{
	return midTable().size();
}


UTL_MidData* UTL_MidData::GetMid(int index)
{
  UTL_MidData *mid = NULL;
  if (index >= 0  &&  index < midTable().size())
    mid = midTable()[index];

  return mid;
}


void UTL_MidData::DebugDump(FILE* file, int indent) const
{
    int i;
    fprintf(file, "%sUTL_MidData::DebugDump\n", BaseSharedObject::Indent(indent));
    fprintf(file, "%sname = %s dataTimeStamp = %s fileName = %s\n", BaseSharedObject::Indent(indent+1), 
                     GetName(), GetDateTimeStamp(), GetFileName());
    fprintf(file, "%slineNum = %d numParams = %d numParamGroups = %d\n", BaseSharedObject::Indent(indent+1),
                     GetLineNumber(), GetNumParams(), GetNumParamGroups());
    fprintf(file, "%stableIndex = %d myDLLPath = %s myDLLInstalled = %s\n", BaseSharedObject::Indent(indent+1), GetTableIndex(), get_dll_path(), BooleanName(myDLLInstalled));
    if (paramData != NULL) {
        fprintf(file, "%sparamData dump:\n", BaseSharedObject::Indent(indent+1));
        for (i = 0; i < numParams; i++) {
           //32_to_64 porting
           fprintf(file, "%s       paramData[%d]::name = %s dir = %s type = %d config = %d typeStr = %s groupNum = %d\n", BaseSharedObject::Indent(indent+1),
                      i, GetParamName(i), ParamDirToString(GetParamDirection(i)), GetParamType(i), GetParamConfig(i), GetParamTypeStr(i), paramData[i].groupNum);
           int numAttr = GetNumParamAttributes(i);
           for (int attr = 0; attr < numAttr; attr++) 
              fprintf(file, "%s                    ::attributes[%d].value = %s\n", BaseSharedObject::Indent(indent+1), attr, GetParamAttributeValue(i, attr));            
        }
    } else 
        fprintf(file, "%sparamData is NULL\n", BaseSharedObject::Indent(indent+1));

    if (numParamGroups != 0) {
        fprintf(file, "%spramGroups dump:\n", BaseSharedObject::Indent(indent+1));
        for (i = 0; i < numParamGroups; i++) {
            ParamGroup *paramGroup = paramGroups.at(i);
            fprintf(file, "%s       paramGroup[%d].number = %d\n", BaseSharedObject::Indent(indent+1), i, paramGroup->number);
            fprintf(file, "%s                     .numParamsInGroup = %d\n", BaseSharedObject::Indent(indent+1), paramGroup->numParamsInGroup);
            fprintf(file, "%s                     .name = %s\n", BaseSharedObject::Indent(indent+1), paramGroup->name);
            for (int j = 0; j < paramGroup->paramIndices.size(); j++) {
                fprintf(file, "%s                     .paramIndices[%d] = %d\n", BaseSharedObject::Indent(indent+1), j, paramGroup->paramIndices.at(j));
            }
        }
    } else 
        fprintf(file, "%sparamGroups is NULL\n", BaseSharedObject::Indent(indent));
}

const UTL_EnumMidData* UTL_MidData::FindEnumMid(const char *enumName)
{
  if (enumName == NULL) return NULL;

  const UTL_EnumMidData *enumMid = NULL;

  vector<UTL_MidData*>::iterator iter;
  for (iter = midTable().begin(); iter != midTable().end()  &&  enumMid == NULL; ++iter) {
    UTL_MidData *mid = *iter;
    if (mid != NULL  &&  mid->midType == ENUM_MID_DATA  &&  
        strcmp(enumName, mid->name.c_str()) == 0) {
      enumMid = (const UTL_EnumMidData*)mid;
    }
  }

  return enumMid;
}



////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_TMMidData
//
////////////////////////////////////////////////////////////////////////////////

// in this case the class name is used as the method name
UTL_TMMidData::UTL_TMMidData(const char *classname, 
                             TMFamilyData::Instantiator instantiator,
                             const char *dateTime, const char *fname)
  : UTL_MidData(METHOD_MID_DATA, classname, dateTime, fname),
    className(classname), 
    classInstantiator(instantiator),
    familyInstance(NULL),
    familyInstances(NULL)
{
  Initialize();
}


// In this case the method name is what becomes the BaseSymbol name 
// and so it is in base class
UTL_TMMidData::UTL_TMMidData(const char *classname, const char *methodname,
                             TMFamilyData::Instantiator instantiator,
                             const char *dateTime, const char *fname)
  : UTL_MidData(METHOD_MID_DATA, methodname, dateTime, fname),
    className(classname), 
    classInstantiator(instantiator),
    familyInstance(NULL),
    familyInstances(NULL)
{
  Initialize();
}


UTL_TMMidData::~UTL_TMMidData()
{
  // this is our local instance that we use to get information about the family
  if (familyInstance != NULL) 
    delete familyInstance;

  // This is all the instances in all the evm_MethodPtrRecs for any FlowNode whose
  // test object has blocks that use this method
  // The PointerKeeper will call delete for each pointer it holds, the the
  // FamilyRecPair destructor delete the ref to the family in the evm_MethodPtrRec
  // and then deletes the family
  if (familyInstances != NULL) 
    delete familyInstances;
}


const UTL::BasicVar* UTL_TMMidData::GetReturnType() const
{
  const UTL::BasicVar *retType = NULL;

#ifdef PHASE_EXEC_LIB
  if (familyInstance != NULL) {
    const UTL::BasicVar &returnType = familyInstance->GetValueType();
    retType = &returnType;
  }
#endif

  return retType;
}


void UTL_TMMidData::Initialize()
{
#ifdef PHASE_EXEC_LIB
  // Initialize our family instance and setup the parameter array in the base class
  if (classInstantiator != NULL &&  familyInstance == NULL) {
    familyInstance = (*classInstantiator)();

    // If this is the first time this method has been loaded in then we want to call
    // the ProcessStart function -- this allows the method to do load time setups of
    // static data, etc. 
    //
    // See if there is already a shared memory mid for this -- if so then this is a
    // reload. 
    UTL_BaseMid* sharedMid = FindMid(EV_MID_TM_FAMILY);
    if (sharedMid == NULL)
      familyInstance->ProcessStart();
  }

  if (familyInstance != NULL) {
    numParams = familyInstance->GetNumParameters();

    if (numParams > 0) {
      // make a group for the params not in other groups
      // always do this even if it ends up empty because I expect this to be first
      paramGroups.push_back(new ParamGroup(numParamGroups++, "Parameters"));

      paramData = new ParamData[numParams]();
      for (int i = 0; i < numParams; i++) {
        paramData[i].name = familyInstance->GetParameterName(i);

        // NOTE: we do not get this from the parameter default because there might 
        // not be a default value. So get the actual parameter value -- this variable 
        // may not have a value yet but we don't need that in this context.
        BasicVar paramVal;
        if (familyInstance->ParameterIsObject(i))
          paramVal = (BasicVar&)(familyInstance->GetParameterObject(i));
        else
          paramVal = familyInstance->GetParameterValue(i);

        paramData[i].svType = paramVal.GetType();
        paramData[i].svConfig = paramVal.GetConfig();

        // This MidUtil sets the type string for enums, objects, ArrayOf and 
        // plain BasicVar. For now we don't need it for anything else to facilitate the 
        // BV<->Expr translation. For enums the type_info is also set.
        // Also note that for objects, we are hacking an object into a BasicVar, and
        // going through the back door to determine that it is an object. For that
        // case, the SV_TYPE and SV_CONFIG passed into BasicVarTypeToString will be
        // set to SV_OBJECT and SV_CONFIG_NONE respectively.
        // SV_OBJECT is actually intended for the BasicVar object types, 
        // i.e. ObjectS and ObjectM, and not for subclasses of the Object class.
        // When I have those cases, the the config will be SV_SCALAR_S/M.
        // Note that I can get away with this only in my own SV_TYPE/SV_CONFIG variables.
        UTL_MidUtil::BasicVarTypeToString(paramVal, paramData[i].typeStr, 
                                          paramData[i].svType, paramData[i].svConfig, 
                                          paramData[i].typeInfo);
                                          
        TM_PARAM_DIRECTION tmDir = familyInstance->GetParameterDirection(i);
        switch (tmDir) {
          case TM_NO_PARAM_DIRECTION: 
            paramData[i].dir = UTL_MidData::NO_DIRECTION; break;
          case TM_INPUT_PARAM: 
            paramData[i].dir = UTL_MidData::INPUT; break;
          case TM_OUTPUT_PARAM: 
            paramData[i].dir = UTL_MidData::OUTPUT; break;
        }

        // get the parameter attributes
        const StringS1D& paramAttr = familyInstance->GetParameterAttributes(i);
        bool hasGroupAttr = false;
        int numAttr = paramAttr.GetSize();
        if (numAttr > 0) {
          // presize the vector
          paramData[i].attributes.resize(numAttr);

          for(int attrIndex = 0; attrIndex < numAttr; attrIndex++) {
            const StringS attr = paramAttr[attrIndex];
            int attrLen = attr.Length();

            StringS attrNameStr;
            StringS attrValStr;
            int delimPos = attr.Find(":");
            
            // Some attributes don't have values and for those there is no delimiter 
            if (delimPos < 0)
              attrNameStr = attr;
            else
              attrNameStr = attr.Substring(0, delimPos);

            // If the delimiter is the first char, that implies there is no attribute 
            // name and TMFamily does not allow that. So if the delimiter is there it 
            // has to be at 1 or greater and that means the value is also there.
            if (delimPos > 0)
              attrValStr = attr.Substring(delimPos+1, attrLen - delimPos);

            ParamAttribute attrType = NO_ATTRIBUTE;
            const char *attrName = (const char*)attrNameStr;
            attrType = StringToAttrType(attrName);

            // if the attribute is an MINOR_ID_INIT the parameter must be an IntS or
            // else this attribute is not allowed. 
            if (attrType != MINOR_ID_INIT  ||
                (paramData[i].svType == SV_INT && paramData[i].svConfig == SV_SCALAR_S))
              paramData[i].attributes[attrIndex].type = attrType;

            if (attrValStr.Length() > 0) {
              const char *attrVal = (const char*)attrValStr;
              if (attrType != NO_ATTRIBUTE) {

                // I tried to make this a string but it crashed on me and I'm not
                // spending the time to figure out why - just use a char*
                // note this is used both in the parameter attribute and in
                // group for its name
                char *newVal = new char[strlen(attrVal)+1];
                strcpy(newVal, attrVal);
                paramData[i].attributes[attrIndex].value = newVal;

                if (attrType == PARAM_GROUP) {
                  // find the group, note group 0 is the default,
                  // named groups are at 1 through numParamGroups
                  int thisGroupIndex = -1;
                  for (int gIndex = 1; gIndex < numParamGroups && thisGroupIndex == -1; gIndex++)
                    if (strcmp(paramGroups.at(gIndex)->name, attrVal) == 0)
                      thisGroupIndex = gIndex;

                  ParamGroup *pGroup = NULL;
                  if (thisGroupIndex == -1) {
                    numParamGroups++;
                    pGroup = new ParamGroup(numParamGroups, newVal);
                    paramGroups.push_back(pGroup);
                    thisGroupIndex = 1;
                  }
                  else
                    pGroup = paramGroups.at(thisGroupIndex);
                  
                  paramData[i].groupNum = thisGroupIndex;
                  pGroup->AddParam(i);
                  hasGroupAttr = true;
                }
              }
            }
          }
        }

        // if param was not in a group, put it in the default group
        if (!hasGroupAttr) {
          paramData[i].groupNum = 0;
          paramGroups.at(0)->AddParam(i);
        }
      }
    }
  }
#endif
}


const char* UTL_TMMidData::GetParamDefaultValue(int which) const
{
  const char *def = NULL;

  // Note - I am not storing this in the param data because the proper translation of 
  // this into an expression requires that the enum mid data has been loaded into
  // shared memory (and maybe other things too)
  // So that part is left to the UTL_MidParam in UTL_BaseMid.cpp
#ifdef PHASE_EXEC_LIB
  if (familyInstance != NULL) {
    const StringS &defVal = familyInstance->GetParameterDefault(which);
    def = defVal;
  }
#else
  //which;  // keep compiler happy about unused vars
#endif

  return def;

}


std::string UTL_TMMidData::GetParamUnit(int which) const
{
#ifdef PHASE_EXEC_LIB
  if (familyInstance != NULL && GetParamType(which) == SV_FLOAT) {
    const BasicVar &var = familyInstance->GetParameterValue(which);
    switch (GetParamConfig(which)) {
      case SV_SCALAR_S : return static_cast<const FloatS   &>(var).GetUnits().operator const char *();
      case SV_SCALAR_M : return static_cast<const FloatM   &>(var).GetUnits().operator const char *();
      case SV_ARRAY_S1D: return static_cast<const FloatS1D &>(var).GetUnits().operator const char *();
      case SV_ARRAY_M1D: return static_cast<const FloatM1D &>(var).GetUnits().operator const char *();
      case SV_ARRAY_S2D: return static_cast<const FloatS2D &>(var).GetUnits().operator const char *();
      case SV_ARRAY_M2D: return static_cast<const FloatM2D &>(var).GetUnits().operator const char *();
      case SV_LIST_S   : return static_cast<const FloatSL  &>(var).GetUnits().operator const char *();
      case SV_LIST_M   : return static_cast<const FloatML  &>(var).GetUnits().operator const char *();
      case SV_ARRAY_S3D: return static_cast<const FloatS3D &>(var).GetUnits().operator const char *();
      case SV_ARRAY_M3D: return static_cast<const FloatM3D &>(var).GetUnits().operator const char *();
      default: break;
    }
  }
#else
  //which;  // keep compiler happy about unused vars
#endif

  return "";
}


bool UTL_TMMidData::InstallIntoSharedMemory()
{
  return UTL_MidData::InstallIntoSharedMemory(true);
}


TMFamily* UTL_TMMidData::CreateFamilyInstance(evm_MethodPtrRec *parent)
{
  TMFamily *newInstance = NULL;

  // don't allow instantiation without a parent
  if (classInstantiator != NULL  &&  parent != NULL) {
    newInstance = (*classInstantiator)();

    // put new instance into table
    if (familyInstances == NULL)
      familyInstances = new PointerKeeper<FamilyRecPair>;
    familyInstances->add_pointer_address(new FamilyRecPair(newInstance, parent));
  }
  
  return newInstance;
}
  

void UTL_TMMidData::DeleteFamilyInstance(TMFamily *family)
{
  if (familyInstances != NULL) {
    int last = familyInstances->get_last();
    for (int i = 0; i <= last; i++) {
      FamilyRecPair *pair = familyInstances->get_pointer_address(i);
      if (pair != NULL  &&  pair->family == family) {
	    familyInstances->remove_pointer_address(i);
        break;
      }
    }
  }
}


UTL_TMMidData::FamilyRecPair::~FamilyRecPair()
{
  methodPtrRec->zap_method_ptr();
  delete family;
}


const int UTL_TMMidData::NumLocalBreakpoints() const
{
    int result = 0;
#if defined PHASE_EXEC_LIB
    if (familyInstance != NULL) {
	const StringS1D& bp_arr = familyInstance->GetLocalBreakpoints();
	result = bp_arr.GetSize();	
    }
#endif
    return result;
}

const int UTL_TMMidData::NumGlobalBreakpoints() const
{
    int result = 0;
#if defined PHASE_EXEC_LIB
    if (familyInstance != NULL) {
	const StringS1D& bp_arr = familyInstance->GetGlobalBreakpoints();
	result = bp_arr.GetSize();	
    }
#endif
    return result;
}

const char* UTL_TMMidData::GetLocalBreakpoint(const int which) const
{
#if defined PHASE_EXEC_LIB
    if (familyInstance != NULL) {
	const StringS1D& bp_arr = familyInstance->GetLocalBreakpoints();
	int last = bp_arr.GetSize();
	if (which < last) {
	    const char* result = bp_arr[which];
	    return result;
	}
    }
#endif
    return NULL;
}

const char* UTL_TMMidData::GetGlobalBreakpoint(const int which) const
{
#if defined PHASE_EXEC_LIB
    if (familyInstance != NULL) {
	const StringS1D& bp_arr = familyInstance->GetGlobalBreakpoints();
	int last = bp_arr.GetSize();
	if (which < last) {
	    const char* result = bp_arr[which];
	    return result;
	}
    }
#endif
    return NULL;
}


int UTL_TMMidData::GetNumPhases() const
{
  int numPhases = 0;

#if defined PHASE_EXEC_LIB
    if (familyInstance != NULL) 
      numPhases = familyInstance->GetNumPhases();
#endif

  return numPhases;
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_FDMidData
//
////////////////////////////////////////////////////////////////////////////////

UTL_FDMidData::UTL_FDMidData(const char *nm, const char *rType, const char *attributes, 
                             int nParams, FunctionData::ParamData *params,
                             FunctionData::ExecFunction fptr,
                             const char *dateTime, const char *fname, int line)
  : UTL_MidData(FUNCTION_MID_DATA, nm, dateTime, fname, line),
    retType(UTL_MidUtil::GetSVType(rType)),
    retConfig(UTL_MidUtil::GetSVConfig(rType)),
    retTypeInfo(NULL),
    retTypeStr(rType),
    execFn(fptr),
    hideFunction(false)
{
  // first see if the hide-function attribute is present and if so don't bother to do
  // anything else
  if (attributes != NULL) {
    EV_String attrEVString(attributes);
    int hidePos = attrEVString.locate("hide-function");
    if (hidePos >= 0) {
      hideFunction = true;
      return;
    }
  }

  if (retType == SV_ENUM) {
    string enumName;
    bool found = UTL_MidUtil::GetExprEnumName(retTypeStr, enumName, false);
    if (found) {
      const UTL_EnumMidData *enumMid = FindEnumMid(enumName.c_str());
      if (enumMid != NULL)
        retTypeInfo = enumMid->GetTypeInfo();
    }
  }

  // parse the attributes 
  // can be hide-function (processed above) or use-finder 
  // process use-finder below, format of use-finder is 
  //   use-finders <param-name> = <finder-type>, ... ;  <repeat>
  // where there can be any number of finder types and the semi-colon is only
  // required if another attribute follows
  EV_String finderTypesEVString;
  CharPtrArray finderParamTypes(1, nParams);

  int attrLen = 0;
  if (attributes != NULL)
    attrLen = strlen(attributes);

  if (attrLen > 0) {
    int numAttr = 0;
    EV_String attrEVString(attributes);

    // if we are here then the attribute string did not contain hide-function
    // so there has to be at least one blank, one equal sign, and one use-finders
    // I do not expect any leading blanks from the preprocessor
    int startPos = 0;
    int blankPos = attrEVString.locate(" ", startPos);
    int equalPos = attrEVString.locate("=", startPos);
    int usePos = attrEVString.locate("use-finders", startPos);
    bool done = false;

    // I can't examine these with totalview, even if I move declarations outside of
    // the if statement. So had to resort to print statements to debug.
    //printf("In Attribute string '%s', first positions: startPos = %d, blankPos = %d, "
    //       "equalPos = %d, usePos = %d\n", startPos, blankPos, equalPos, usePos);

    // make this generic syntax error message so I can use it in multiple places as needed
    EV_String msg;
    msg.sprintf("Function %s has syntax error in the UTL_SetFunctionAttribute pragma.\n"
                "The pragma value is:\n     %s\nbut the correct syntax is:\n"
                "     use-finders param-name = FinderType1, ..., FinderTypeN\n"
                "where param-name is the name of one of the function's parameters\n"
                "and the FinderTypes are one or more of the following types:\n"
                "Spec, Pattern, PatternBurst or Calibration\n"
                "This may be followed optionally by a semi-colon and another "
                "use-finders clause, or multiple pragma lines may also be used "
                "to specify finders on multiple parameters.\n\n",
                nm, attributes);

    if (usePos != startPos)
      // I don't expect leading blanks from the preprocessor but handle them
      for ( ; startPos < attrLen &&  attributes[startPos] == ' '; startPos++);

    //usePos > -1  &&  blankPos > usePos  && equalPos > blankPos
    while (!done) {

      // check for correct syntax -- this isn't totally complete but is close enough
      // to catch what I think will be the common mistakes
      // note that the first time through we have already checked usePos but we need
      // that check with the other two here for the other loops
      if (usePos != startPos || blankPos < usePos  ||  equalPos < blankPos) {
        // usePos is not equal to startPos, something is wrong with the syntax
        // because startPos is always advanced over the blanks, above for first time
        // through and below for subsequent loops
        // also the blank between use-finders and the param-name is required and
        // the equal sign has to be after that 
        // issue error and ignore everything else
        tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, msg.getString());
        break;
      }

      // find the start of the parameter name and the next blank after it
      int paramNameStart = blankPos;
      for (; paramNameStart < attrLen && attributes[paramNameStart] == ' ';
           paramNameStart++);
      if (paramNameStart < attrLen)
        blankPos = attrEVString.locate(" ", paramNameStart);
      if (paramNameStart >= attrLen || blankPos < 0) {
        // something is wrong with the syntax, issue error and ignore everything else
        tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, msg.getString());
        break;
      }

      //printf("     paramNameStart = %d, ", paramNameStart);

      // get the parameter name and its index
      EV_String paramNameEVString;
      paramNameEVString.copy(attrEVString, blankPos - paramNameStart, paramNameStart);

      //printf("paramName = %s, ", paramNameEVString.getString());

      int paramIndex = -1;
      for (int i = 0; i < nParams  &&  paramIndex == -1; i++) {
        if (strcmp(paramNameEVString.getSafeString(), params[i].name) == 0)
          paramIndex = i;
      }

      //printf("paramIndex = %d\n", paramIndex);

      // find the start of the first finder type
      int firstFinderPos = equalPos + 1;
      for (; firstFinderPos < attrLen &&  attributes[firstFinderPos] == ' ';
           firstFinderPos++);

      //printf("     firstFinderPos = %d, ", firstFinderPos);

      int semiPos = -1;
      if (firstFinderPos < attrLen  &&  paramIndex >= 0) {
        // if there a semi-colon, get everything starting up to the semi-colon, if no
        // semi-colon, then to the end of the string 
        semiPos = attrEVString.locate(";", startPos);

        //printf("semiPos = %d, ", semiPos);

        if (semiPos > equalPos)
          finderTypesEVString.copy(attrEVString, semiPos - firstFinderPos, firstFinderPos);
        else
          finderTypesEVString.copy(attrEVString, attrLen - firstFinderPos, firstFinderPos);

        const char *finderTypesChar = finderTypesEVString.getString();
        int finderTypesLen = strlen(finderTypesChar);
        char *newAttrVal = new char[finderTypesLen+1];
        strcpy(newAttrVal, finderTypesChar);
        finderParamTypes[paramIndex] = newAttrVal;

        //printf("finderTypesChar = %s\n", finderTypesChar);

      }
      else {
        // something is wrong with the syntax, issue error and ignore everything else
        tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, msg.getString());
        break;
      }

      // if there was a semi-colon, setup for the next attribute
      // otherwise we are done
      if (semiPos != -1) {
        startPos = semiPos + 1;
        for ( ; startPos < attrLen &&  attributes[startPos] == ' '; startPos++);

        if (startPos < attrLen) {
          blankPos = attrEVString.locate(" ", startPos);
          equalPos = attrEVString.locate("=", startPos);
          usePos = attrEVString.locate("use-finders", startPos);
        }
        else
          done = true;

        //printf("   next  positions: startPos = %d, blankPos = %d, "
        //       "equalPos = %d, usePos = %d\n", startPos, blankPos, equalPos, usePos);

      }
      else {
        done = true;
        
        //printf("    no semicolon, we're done.\n\n");
      }
    }
  }

  numParams = nParams;
  if (numParams > 0) {
    // function only have the one default Parameters group
    ParamGroup *pGroup = new ParamGroup(numParamGroups++, "Parameters");
    paramGroups.push_back(pGroup);

    paramData = new ParamData[numParams]();
    for (int i = 0; i < numParams; i++) {
      paramData[i].name = params[i].name;
      paramData[i].svType = UTL_MidUtil::GetSVType(params[i].type);
      paramData[i].svConfig = UTL_MidUtil::GetSVConfig(params[i].type);
      paramData[i].typeStr.assign(params[i].type);
      paramData[i].groupNum = 0;
      pGroup->AddParam(i);

      switch (params[i].direction) {
        case FunctionData::INPUT: 
          paramData[i].dir = UTL_MidData::INPUT; 
          break;
        case FunctionData::OUTPUT: 
          paramData[i].dir = UTL_MidData::OUTPUT; 
          break;
        default:
          paramData[i].dir = UTL_MidData::NO_DIRECTION;
          break;
      }

      if (finderParamTypes[i] != NULL) {
        paramData[i].attributes.resize(1);
        paramData[i].attributes[0].type = UTL_MidData::USE_FINDERS;
        paramData[i].attributes[0].value = finderParamTypes[i];
      }

      // if this param is an enum, find the enum mid data and store its type info
      bool isEnum = (paramData[i].svType == SV_ENUM);
      if (!isEnum && paramData[i].svType == SV_ARRAY_OF)
        isEnum = (strncmp(paramData[i].typeStr.c_str() + 7, "Enum", 4) == 0);

      if (isEnum) {
        string enumName;
        bool found = UTL_MidUtil::GetExprEnumName(paramData[i].typeStr.c_str(), 
                                                  enumName, false);
        if (found) {
          const UTL_EnumMidData *enumMid = FindEnumMid(enumName.c_str());
          if (enumMid != NULL)
            paramData[i].typeInfo = enumMid->GetTypeInfo();
        }
      }
    }
  }
}


UTL_FDMidData::~UTL_FDMidData()
{
}


SV_TYPE UTL_FDMidData::GetReturnType() const
{
  return retType;
}


SV_CONFIG UTL_FDMidData::GetReturnConfig() const
{
  return retConfig;
}


const type_info* UTL_FDMidData::GetReturnTypeInfo() const
{
  return retTypeInfo;
}


const char* UTL_FDMidData::GetRetTypeStr() const
{
  return retTypeStr;
}


bool UTL_FDMidData::InstallIntoSharedMemory()
{
  // do not install functions that were requested to be hidden
  if (hideFunction)
    return true;

  return UTL_MidData::InstallIntoSharedMemory(true);
}


BasicVar UTL_FDMidData::Execute(BasicVar *params, int numActualParams)
{
#ifdef PHASE_EXEC_LIB
    evUserCallBreakpointHook bph; // IDE debugger uses this as a place to put a breakpoint for next function
    return (*execFn)(params, numActualParams);
#else
    return BasicVar();
#endif
}



////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_EnumMidData
//
////////////////////////////////////////////////////////////////////////////////

UTL_EnumMidData::UTL_EnumMidData(const char *enumName, const type_info *tInfo, 
                                 int numVals, const EnumData::EnumValue *vals,
                                 const char *filename, int line)
  : UTL_MidData(ENUM_MID_DATA, enumName, "", filename, line),
    typeInfo(tInfo),
    numValues(numVals),
    values(vals),
    enumTableIndex(-1)
{
}


UTL_EnumMidData::~UTL_EnumMidData()
{
  // Note: don't need to delete values array because it points to a statically
  // initialized struct in the unso 

  // Decrement our reference to this enum and if this is the last reference to the
  // enum, then uninstall it from the expr enum table. Note that a list of all the
  // expressions using the enum is maintained in the table. So when we uninstall it
  // they are all told they need to reparse.
  int refCount = -1;

  // If this is being called because the application library is being unloaded, then
  // I need to decrement the reference count for this enum and remove it from the
  // table when the count goes to zero. 
  // If it is being called because the process is shutting down, then not only is
  // there no point in doing this, but I can't do it because shared memory is already 
  // gone. So I added this function to EV_SharedMemory so I could determine that.
  if (EV_SharedMemory::IsMapped()) {
    if (enumTableIndex >= 0)
      refCount = ev_EnumDecrRefCount(enumTableIndex);
    if (refCount == 0)
      ev_EnumRemoveType(enumTableIndex);
  }
}


const type_info *UTL_EnumMidData::GetTypeInfo() const
{
  return typeInfo;
}

static UTL_ApplicationLibrary* FindApplLib(const char *dllPath)
{
  UTL_ApplicationLibrary *applLib = NULL;
  if (dllPath != NULL) {
    // the application library and the corresponding object always have the same name
    // so extract the name from the full path name
    EV_String pathStr(dllPath);
    int dotPos = pathStr.locate('.', 0, true);
    pathStr.truncate(dotPos);
    int slashPos = pathStr.locate('/', 0, true);
    pathStr.removeHead(slashPos+1);

    // now find it
    const char *applLibName = pathStr.getString();
    if (applLibName != NULL)
      applLib = (UTL_ApplicationLibrary*)TR_FindSymbol(applLibName, EV_APPL_LIB);
  }
  return applLib;
}

static EV_RefString ConvertToRelativePath(UTL_ApplicationLibrary *applLib,
                                          const char *fullPath)
{
  // Initialize to entire string
  EV_RefString relPathName(fullPath);

  if (applLib != NULL  &&  relPathName.hasString()) {
    // remove the path
    int slashPos = relPathName.locate('/', 0, true);
    relPathName.removeHead(slashPos+1);

    // now put on the relative path
    EV_RefString relPath = applLib->getLibraryPath(true); // true for relative path

    if (relPath.hasString()) {
      EV_String pathAddSlash(relPath);
      pathAddSlash += "/";
      relPathName.insert(0, pathAddSlash);
    }
  }

  return relPathName;
}



bool UTL_EnumMidData::InstallIntoSharedMemory()
{
  // In legacy: If the enum already exists, the one being loaded is ignored.
  //            See code in EVO_BaseMid ctor in Mid_internal.cxx
  //            Also, if the library is unloaded, the enum still remains in expr land.
  // In Unison: If the enum already exists, the one being loaded must match it.
  //            When the library is unloaded, the enum is removed from the expr table 
  //            if this library is the last reference to it.
  //            In order to update the enum, all references to it must be unloaded.
  //            Then it can be changed and loaded back in.
  bool status = true;
  bool reload = false;
  bool resetRefCount = false;

  const char *enumName = GetName();
  const char *thisFile = filename.c_str();
  const char *thisLib = get_dll_path();

  // create the expr enum name -- expr enum names have a colon on the end
  // and see if it is already in the enumeration table
  string exprEnumName(enumName);
  exprEnumName.append(":"); 
  bool isValid = false;
  int enumIndex = ev_EnumTypeLookup(exprEnumName.c_str(), isValid);

  if (enumIndex >= 0  &&  isValid) {
    // Check if this version matched the previously loaded one
    bool enumMatches = true;
    int prevNumElements = ev_EnumNumberOfElements(enumIndex);

    // SPR143056 -- we decided that supersets should come in cleanly and should
    // always be the default selection, so this code was updated to support that.
    // Also, they don't have to be in the same order either, they just
    // have to have the same value for each element.
    for (int valIndex = 0; valIndex < numValues &&  enumMatches; valIndex++) {
      int elemIndex = -1;
      int elemValue = ev_EnumElementLookup(enumIndex, values[valIndex].valueName,
                                           elemIndex);
      if (elemIndex >= 0  &&  values[valIndex].value != elemValue) {
        // value mismatch for same element name
        enumMatches = false;
      }
      else if (elemIndex < 0  &&  prevNumElements > numValues) {
        // the previous has more elements than new one but it is not a superset
        // because we didn't find this element in the previous one and 
        enumMatches = false;        
      }
      else {
        // this is the case where we did not find the new element but numValues is
        // greater than prevNumElements, so the new one is a superset
        // nothing to do here, just wanted this comment so this is clear
      }
    }

    // handle superset case
    if (enumMatches  &&  prevNumElements < numValues) {
      // the new one is the superset so need to reload
      // if the previous one is the superset don't need to do anything except bump
      // the ref count which will be done in the next if because enumMatches is true
      ev_EnumRemoveType(enumIndex);
      reload = true;
    }

    if (enumMatches) {
      // increment the reference count in the enum and store the index here
      ev_EnumIncrRefCount(enumIndex);
      enumTableIndex = enumIndex;
    }
    else if (EV_CURTP->GetSymbolTable().GetSymbolOverlay()) {
      // For now use the symbol overlay flag to not ask the question
      // eventually I might want a flag specific to enumeration overlay
      ev_EnumRemoveType(enumIndex);
      reload = true;
    }
    else {
      // Ask the user if they want to update the enumeration
      EV_String errMsg;
      errMsg.sprintf("The enumeration named %s does not match the previously loaded version.\n",
                     enumName);

      const char *prevFile = ev_EnumGetFileName(enumIndex);
      const char *prevLib = ev_EnumGetLibName(enumIndex);
      UTL_ApplicationLibrary *prevApplLib = FindApplLib(prevLib);
      EV_RefString prevFileWithRelPath = ConvertToRelativePath(prevApplLib, prevFile);
      const char *prevApplLibName = "";
      if (prevApplLib != NULL) {
        const char *pnm = prevApplLib->GetName();
        if (pnm != NULL)
          prevApplLibName = pnm;
      }

      errMsg.concatSprintf("Previous version%s%s \n%s%s \nhas the following elements/values:\n",
                           prevFile ? " from file:   " : "", 
                           prevFileWithRelPath.getSafeString(),
                           prevLib ? "in ApplicationLibrary:   " : "", prevApplLibName);

      for (int prevIndex = 0; prevIndex < prevNumElements; prevIndex++) {
        const char *existingValueName = ev_EnumGetElement(enumIndex, prevIndex);
        int existingValue = ev_EnumGetValue(enumIndex, prevIndex);
        errMsg.concatSprintf("     %s = %d\n", existingValueName, existingValue);
      }

      UTL_ApplicationLibrary *applLib = FindApplLib(thisLib);
      EV_RefString fileWithRelPath = ConvertToRelativePath(applLib, thisFile);
      const char *applLibName = "";
      if (applLib != NULL) {
        const char *nm = applLib->GetName();
        if (nm != NULL)
          applLibName = nm;
      }
      errMsg.concatSprintf("Current version%s%s \n%s%s \nhas the following elements/values:\n",
                           thisFile ? " from file:   " : "", fileWithRelPath.getSafeString(),
                           applLib ? "in ApplicationLibrary:   " : "", applLibName);
      for (int thisIndex = 0; thisIndex < numValues; thisIndex++) {
        errMsg.concatSprintf("     %s = %d\n", values[thisIndex].valueName,
                             values[thisIndex].value);
      }

      errMsg.concatSprintf("Do you want to replace the previous definition with the new one?\n\n");

      int answer = tr_error_handler(ERR_YES_NO, MID_BASE, ERR_TR, 
                                    "ERROR_1_STR", 0, __FILE__, __LINE__, 
                                    errMsg.getString());
      if (answer == UTL_ERR_DIALOG_ANSWER_YES) {
        ev_EnumRemoveType(enumIndex);
        reload = true;
      }
    }
  }
  else {
    // either we didn't find it or it was not valid so load it
    reload = true;
    resetRefCount = true;
  }


  // if we didn't find the enum create a new one, or reload it if it either
  // wasn't valid, or if it did not match and the user said to reload
  if (enumIndex == -1) {
    enumTableIndex = ev_EnumCreateType(exprEnumName.c_str(), numValues,
                                       UserDefined, thisFile, thisLib);
  }
  else if (enumIndex >= 0  &&  reload) {
    // The last arg, resetRefCount is true if this is either a new enum, or one that
    // was no longer valid. But if the enum is being reloaded because a new version
    // came in that was either a superset of the previous one or
    // the user said to use it to replace what was previously loaded, then
    // we want to keep the reference count -- the other libraries that are
    // referencing it are still using it, they are just using the new version.
    ev_EnumReloadType(enumIndex, numValues, UserDefined, thisFile, thisLib, resetRefCount);
    enumTableIndex = enumIndex;
  }
  if (reload) {
    for (int valIndex = 0; valIndex < numValues; valIndex++)
      ev_EnumAddElement(enumTableIndex, values[valIndex].valueName, values[valIndex].value);
  }

  return status;
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_DatalogMethodMidData
//
////////////////////////////////////////////////////////////////////////////////

UTL_DatalogMethodMidData::UTL_DatalogMethodMidData(const char *methodname,
                             DatalogMethodData::Instantiator instantiator,
                             const char *dateTime, const char *fname)
  : UTL_MidData(DATALOG_METHOD_MID_DATA, methodname, dateTime, fname),
    classInstantiator(instantiator)
{
}

#ifdef PHASE_EXEC_LIB
void DeleteVirtualMemoryFromRecs(evm_MethodPtrRecArray &Recs)
{
    int alen = Recs.LargestDefined() + 1;

    for (int ii = 0; ii < alen; ii++) {
      evm_MethodPtrRec *rec = Recs[ii].dref();
      if (rec)
          rec->DeleteUtlDatalogPtr();
    }
}
#endif

UTL_DatalogMethodMidData::~UTL_DatalogMethodMidData()
{
#ifdef PHASE_EXEC_LIB
    DeleteVirtualMemoryFromRecs(EV_CURTP->GetUTLDlogImmediateRecs());
    DeleteVirtualMemoryFromRecs(EV_CURTP->GetUTLDlogBufferedRecs());
#endif
}


bool UTL_DatalogMethodMidData::InstallIntoSharedMemory()
{
  return UTL_MidData::InstallIntoSharedMemory(false);
}


DatalogMethod *UTL_DatalogMethodMidData::CreateInstance()
{
  DatalogMethod *newInstance = (*classInstantiator)();
  
  return newInstance;
}
 
