//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jerry Yeung
// Module: Calibration.cxx
// Created: Aug 16, 1995
// Description:
// History:
//    12-16-02  vas  Expand digital pins over 1024 (SPR LTXun23525)
//

#include <unistd.h>
#include <cinttypes> //32_to_64_porting

#if !defined(CALIBRATION_HXX)
#endif

#if !defined(TESTPROG_HXX)
#include <TestProg.hxx>
#endif

#if !defined(TESTPROGDATA_HXX)
#endif

#if !defined(RUNTIMEDATA_HXX)
#include <RunTimeData.hxx>
#endif

#if !defined(TESTER_STRUCT_H)
#endif

#if !defined(RTUS_STUBS_H)
#endif

#if !defined(DEVICE_HXX)
#endif

#if defined(PHASE_EXEC_LIB)
#if !defined(RTTS_STUBS_H)
#endif
#endif  //#if defined(PHASE_EXEC_LIB)

#if !defined(TEST_PROG_STAGE3_HXX)
#endif

#include "UTLDigitalSupport.h"
#include "UTL_ModelInterface.h"

#include <alloca.h>

EVO_Calibration* EVO_Calibration::StandardCalObject = NULL;
// this initialization can take place here since it's NULL. Otherwise it needs
// to be set up in rtm/globals.cxx



static const char* CalTypeName[] =
// This is index by the EVO_Calibration::CalibrationMethod enumeration. 
{
    "Standard",
    "Focused",
    "ILLEGAL"
};

static const char* CalModeName[] =
// This is index by the EVO_Calibration::CalibrationMethod enumeration. 
{
    "Execute_Calibration",
    "Load_From_File",
    "ILLEGAL"
};

inline 
const SharedString*
EVO_Calibration::GetSharedString(const char* string)
{
   	return EV_CURTP->GetSharedStringTable().Submit (EV_CALIBRATION, string);
}


EVO_Calibration::
EVO_Calibration (const char *name)
  : BaseSymbol(EV_CALIBRATION,name),
    LocalCalID(*this, GetSharedString(LocalCalIDExprName)),
    CalID(*this, GetSharedString(CalIDExprName)),
    FileName(*this, GetSharedString(CalFileExprName)),
    ActiveFlowNode(),
    TransactionCount (-1),
    CalLoaded(FALSE),
    CalLoadedErrMsg(),
    CachedRTDOffsets(BASE_SYMBOL_SHMINFO, TR_NO_FLOAT, 64),
    UserLB_Lengths(BASE_SYMBOL_SHMINFO, TR_NO_FLOAT, 64),
    CachedRTDTransCnt(BASE_SYMBOL_SHMINFO, 0, 64),
    ReservedID(StandardCalID),
    IsComposite(false),
    CompCalNeedsDealloc(false),
    LookupID(EV_CURTP -> AllocateObjectId(*this)),
    CompositeCalObjects(BASE_SYMBOL_SHMINFO)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    LocalCalID.FixType(EXPR_INTEGER);
    SetLocalCalID(StandardCalID);  //Default to standard cal ID
    LocalCalID.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                            | SYSTEM_DEFAULTED_VALUE));
    if (EV_CURTP->StandardCalDone() == FALSE)  //is NextCalID != EVO_Calibration::StandardCalID?
    {
        tr_assert(name != NULL);  //Make sure cal object name is not NULL
        tr_assert(strcmp(name, StandardCalObjectName) == 0);
        int cal_id = EV_CURTP->AllocateCalibrationId();
        tr_assert(cal_id == StandardCalID);
        SetReserved();
    }
    else
	ReservedID = EV_CURTP->AllocateCalibrationId();		// cache the future calibration ID
    
    char cal_id_expr[128];
    sprintf(cal_id_expr,
            "SelectCalID(%s.%s, %s.%s, .%s)", 
            EV_NS(EVO_TestProgData::TestProgDataName),
            EV_NS(EVO_TestProgData::CalMethodName),
            EV_NS(StandardCalObjectName),
            EV_NS(LocalCalIDExprName),
            EV_NS(LocalCalIDExprName));
    CalID.FixType(EXPR_INTEGER);
    CalID.Change(cal_id_expr);
    CalID.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                       | SYSTEM_DEFAULTED_VALUE));

    FileName.FixType(EXPR_STRING);
    FileName.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                          | SYSTEM_DEFAULTED_VALUE));

    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_Calibration::
EVO_Calibration(const EVO_Calibration &other)
  : BaseSymbol(other),
    LocalCalID(other.LocalCalID, *this, GetSharedString(LocalCalIDExprName)),
    CalID(other.CalID, *this, GetSharedString(CalIDExprName)),
    TransactionCount (-1),
    CalLoaded(other.CalLoaded),
    CalLoadedErrMsg(other.CalLoadedErrMsg, BASE_SYMBOL_SHMINFO),
    CachedRTDOffsets(BASE_SYMBOL_SHMINFO, TR_NO_FLOAT, 64),
    UserLB_Lengths(BASE_SYMBOL_SHMINFO, TR_NO_FLOAT, 64),
    CachedRTDTransCnt(BASE_SYMBOL_SHMINFO, 0, 64),
    ReservedID(other.ReservedID),
    IsComposite(other.IsComposite),
    LookupID(EV_CURTP -> AllocateObjectId(*this)),
    CompCalNeedsDealloc(other.CompCalNeedsDealloc),
    CompositeCalObjects(other.CompositeCalObjects, BASE_SYMBOL_SHMINFO)
{
}

Expr* EVO_Calibration::
GetCalIDExpr()
{
    return &CalID;
}

void EVO_Calibration::
SetLocalCalID(int value)
{
    int old_cal_id = GetCalID();
    LocalCalID.Jam(value);
    if (old_cal_id != GetCalID())
        // If this change causes the calid that will actually be used to change,
        // then make sure that the stored states that depend on this cal id are
        // reset. 
    {
        SetAncChange(this, EVO_Status::ChangedExpr);
    }
}

int EVO_Calibration::
GetCalID()
{
    return CalID.GetIntValue();
}

int EVO_Calibration::
GetLocalCalID() const
{
    return LocalCalID.GetIntValue();
}

int EVO_Calibration::
GetReservedID() const
{
    return ReservedID;
}

boolean EVO_Calibration::
GetCalObjStatus() const
{
    return CalLoaded;  
}
void EVO_Calibration::
SetCalObjStatus(boolean status)
{
    CalLoaded = status;

    // If the status was set to false, i.e. no longer has a valid loaded cal table,
    // then we need to notify any of our composite calibration ancestors
    for (BSO_AncestorIterator iter(this, EV_CALIBRATION); !iter.Done(); ++iter) {
      EVO_Calibration *anc = (EVO_Calibration *)(iter.CurrentAncestor());
      anc->SetCompCalLoaded(false);
    }
}


const char* EVO_Calibration::GetStatusErrMsg() const
{
  const char *errMsg = NULL;
  
  if (!CalLoaded) {
    errMsg = CalLoadedErrMsg.dref();
    if (errMsg == NULL)
      // if we haven't set a more specific error message, then this returns the one
      // that the FlowNode was issuing before we moved the message here so that
      // composite failures could say more about what's wrong
      errMsg = GetDefaultNotLoadedMsg();
  }

  return errMsg;
}

const char* EVO_Calibration::GetDefaultNotLoadedMsg() const
{
  static EV_String errMsg;
  errMsg.sprintf("'%s' has not been loaded or had severe errors in calibration",
                 GetFullName());
  return errMsg.getString();
}


int EVO_Calibration::
AllocLocalCalIDMaybe()
{
    (void)GetStandardCalObject();
    int rval = StandardCalID;
#if defined(PHASE_EXEC_LIB)
    rval = LocalCalID.GetIntValue();
    if ((this != StandardCalObject)
        && (TransactionCount != EV_CURTP->GetCalTransactionCount()))
        // If this is the standard cal object, or we've already calibrated for
        // this object, then we don't need to bother.
    {
        if (rval == StandardCalID)
            // This means that we haven't actually allocated an id for this
            // object yet, so allocate it
        {
            rval = ReservedID;
            SetLocalCalID(rval);
        }
        
        // Now setup the flownode context. This is used for error checking
        // later. By doing this, we know what the entire setup is that this
        // object was calibrated to.
        EVO_FlowNode* fnode = ev_RunTime.GetEVOFlowNode();
        EV_ASSERT0(fnode != NULL, "Encountered a NULL FlowNode at runtime");
        ActiveFlowNode = *fnode;
        
        TransactionCount = EV_CURTP->GetCalTransactionCount();
    }
#endif
    return rval;
}

void EVO_Calibration::
SetFileName(const char* file_name)
{
    FileName.Change(file_name);
    if (file_name == NULL)
    {
        FileName.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                              | SYSTEM_DEFAULTED_VALUE));
    }
}

const char* EVO_Calibration::
GetFileName() const
{
    const char* rval = GetName();
    if (FileName.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) == FALSE)
    {
        rval = FileName.GetValue(NATURAL_FORMAT);
    }
    return rval;
}

const EVO_FlowNode* EVO_Calibration::
GetFlowNodeContext() const
{
    EVO_Calibration* This = (EVO_Calibration*)this;
    if (TransactionCount != EV_CURTP->GetCalTransactionCount())
        This->ActiveFlowNode.SetNull(); 
    return (const EVO_FlowNode*)ActiveFlowNode.dref();
}

void EVO_Calibration::
InitializeEnum()
{
    int MethodEnumIndex = ev_EnumCreateType(CalMethodTypeName,
                                            NUM_CAL_TYPES,
                                            SystemDefined);
    tr_assert (MethodEnumIndex >= 0);
    int ii = 0;
    for ( ii = 0; ii < NUM_CAL_TYPES; ii++)
    {
	ev_EnumAddElement (MethodEnumIndex, CalTypeName[ii], ii);
    }

    int ModeEnumIndex = ev_EnumCreateType(CalModeTypeName,
                                          NUM_CAL_MODES,
                                          SystemDefined);
    tr_assert(ModeEnumIndex >= 0);
    for (ii = 0; ii < NUM_CAL_MODES; ii++)
    {
	ev_EnumAddElement (ModeEnumIndex, CalModeName[ii], ii);
    }
}

const char* EVO_Calibration::
GetCalMethodName(EVO_Calibration::CalibrationMethod method)
{
    if ((method >= STANDARD)
        && (method < NUM_CAL_TYPES))
    {
        return CalTypeName[method];
    }
    else
        return CalTypeName[NUM_CAL_TYPES];
}

const char* EVO_Calibration::
GetCalModeName(EVO_Calibration::CalibrationMode mode)
{
    if ((mode >= EXECUTE_CALIBRATION)
        && (mode < NUM_CAL_MODES))
    {
        return CalModeName[mode];
    }
    else
        return CalModeName[NUM_CAL_MODES];
}

EVO_Calibration* EVO_Calibration::
GetStandardCalObject()
{
    if (StandardCalObject == NULL)
    {
        StandardCalObject = (EVO_Calibration*)(TR_FindSymbol(StandardCalObjectName,
                                                             EV_CALIBRATION));
        EV_ASSERT0(StandardCalObject != NULL,
                   "NULL StandardCalObject");
    }
    return StandardCalObject;
}

EVO_Calibration::
~EVO_Calibration()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    int num = GetNumCompCalObjects();
    for (int i = 0; i < num; i++)
      CompositeCalObjects[i]->DelAncestor(this);
    
    Notify(EV_CALIBRATION,1,-1,-1);
}


void EVO_Calibration::SetIsaComposite(bool isComp)
{
  if ((IsComposite == isComp) || isComp && !AllowedToBeComposite(true))
    return;

  IsComposite = isComp;
  
  // I know we are either changing from a non-composite to a composite or vice-versa
  // because if they are equal, we returned above
  // So first, no matter which way this is changing, if it was already loaded then
  // we need to treat this as not loaded and deallocate its table
  if (CalLoaded) {
    // Note that we still need our LocalCalID until the deallocation is actually
    // performed by UpdateCompCalTable.
    CalLoaded = false;
    SetCompCalNeedsDealloc();
  }
  else if (isComp) {
    // this is changing into a composite
    // since it wasn't already loaded, all we need to do is set the dirty flag
    EV_CURTP->SetChangeFlags(EVG_COMP_CAL_DIRTY);
  }
}


void EVO_Calibration::SetCompCalLoaded(bool loaded)
{
  // I let append, insert, replace, and remove act on the composite list even if this
  // is no longer a composite because I need some of these for overlay to maintain
  // the list we might be holding onto for the current session
  // But if this is not actually a composite at this time, I don't want those updates
  // to change the loaded state.
  if (!IsaComposite())  return;
  
  CalLoaded = loaded;
  if (!CalLoaded)
    EV_CURTP->SetChangeFlags(EVG_COMP_CAL_DIRTY);
}


void EVO_Calibration::SetCompCalNeedsDealloc()
{
  CompCalNeedsDealloc = true;
  EV_CURTP->SetChangeFlags(EVG_COMP_CAL_DIRTY);
}


bool EVO_Calibration::IsaStandardCal(bool checkID) const
{
  bool isStandard = false;

  // return true if this is literally the StandardCalObject
  // if checkID is true, also return true if it is loaded and has the standard cal id
  // not sure how the latter would happen but most of the places that check this want
  // to cover case if it happens 
  if (this == GetStandardCalObject() ||
      (checkID  &&  CalLoaded && GetLocalCalID() == StandardCalID))
    isStandard = true;
  
  return isStandard;
}


bool EVO_Calibration::AllowedToBeComposite(bool issueErrMsg) const
{
  // This function is called by the GUI and by SetIsaComposite to determine if an
  // existing calibration object is allowed to be converted to a composite.
  bool allowed = true;

  // if this is already a composite just return true
  if (IsaComposite())
    return allowed;

  // Not allowed to convert the StandardCalObject
  // The false says not to check the case where it is not "The" StandardCalObject,
  // but is loaded and has the standard cal id - I'm not sure how that would happen,
  // but if it did and they wanted to convert it to a composite I think that's ok
  if (IsaStandardCal(false)) {
    allowed = false;
    if (issueErrMsg) {
      EV_String errorStr;
      errorStr.sprintf("The Standard Calibration object '%s' cannot be converted to a composite calibration.",
                       GetFullName());
      tr_error_handler(ERR_EVERROR, CALIBRATION, ERR_TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, errorStr.getString());
    }
  }

  // Now we look for either test or calibration objects in this cal object's ancestor
  // list, and if we find any then this cal object cannot be turned into a composite.
  // Test objects are assumed to be an ancestor because it contains a TCal method
  // which is referencing the cal object, and so for now we will keep it simple and
  // reject any cals with test object ancestors. Later if this is too restrictive we
  // will address that when we know how a cal object is being used in a test that
  // would still make it legitimate to convert it to a composite.
  // Calibration object ancestors check is to make sure we are not converting a cal
  // object into a composite if it is already used in another composite.
  for (BSO_AncestorIterator iter(this, EV_CALIBRATION);
       !iter.Done() && allowed; ++iter) {
    // if we are inside this loop, then we either have an EV_TEST ancestor or we have
    // an EV_CALIBRATION ancestor
    BaseStatusObj *anc = iter.CurrentAncestor();
    // not a test so must be a cal object, so cast is safe
        if (((EVO_Calibration*)anc)->IsaComposite()) {
      allowed = false;
      if (issueErrMsg) {
        EV_String errorStr;
        errorStr.sprintf("Calibration object '%s' cannot be converted to a composite because it is already being used in composite calibration '%s'.",
                         GetFullName(), ((BaseSymbol*)anc)->GetFullName());
        tr_error_handler(ERR_EVERROR, CALIBRATION, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, errorStr.getString());
      }
    }
  }
    
  return allowed;
}


bool EVO_Calibration::AllowedToBeInComposite(EVO_Calibration *calObj,
                                             bool issueErrMsg) const
{
  EV_String errorStr;
  
  // return false if this is not a composite (because you can't add anything to it)
  // or if the calObj is NULL - but not doing an error message for these because I
  // don't think that will be a user error
  if (!IsaComposite()  ||  calObj == NULL)
    return false;
  
  // Composite cal objects are not allowed to contain other composite cals.
  bool allowed = !calObj->IsaComposite();
  if (!allowed  &&  issueErrMsg) {
    errorStr.sprintf("Composite Calibration object '%s' cannot be added to composite calibration object '%s'. Composites are not allowed to contain other composites.",
                     calObj->GetFullName(), GetFullName());
    tr_error_handler(ERR_EVERROR, CALIBRATION, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, errorStr.getString());
  }

  // Composite cal objects are not allowed to contain the standard cal
  // IsaStandardCal makes sure it is not literally the StandardCalObj, and also checks
  // to see if it is loaded that it does not have the standard cal id
  if (allowed  &&  calObj->IsaStandardCal()) {
    allowed = false;
    if (issueErrMsg) {
      errorStr.sprintf("The Standard Calibration object cannot be added to composite calibration object '%s'. Composites are not allowed to contain the Standard Calibration.",
                       GetFullName());
      tr_error_handler(ERR_EVERROR, CALIBRATION, ERR_TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, errorStr.getString());
    }
  }

  // now make sure we don't already have this one
  if (allowed) {
    allowed = (FindCompCalObject(calObj) < 0); // returns the index, so -1 is not found
    if (!allowed  &&  issueErrMsg) {
      errorStr.sprintf("Composite Calibration '%s' already contains calibration object '%s'. Duplicate entries are not permitted.",
                       GetFullName(), calObj->GetFullName());
      tr_error_handler(ERR_EVERROR, CALIBRATION, ERR_TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, errorStr.getString());
    }
  }

  return allowed;
}


int EVO_Calibration::FindCompCalObject(EVO_Calibration *calObj) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  int objIndex = -1;

  if (calObj != NULL) {
    int num = GetNumCompCalObjects();
    for (int i = 0; i < num  &&  objIndex == -1; i++)
      if (CompositeCalObjects[i].dref() == calObj)
        objIndex = i;
  }
  
  return objIndex;
}



EVO_Calibration* EVO_Calibration::GetCompCalObject(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  EVO_Calibration *calObj = NULL;
  
  int num = GetNumCompCalObjects();
  if (which >= 0  &&  which < num)
    calObj = CompositeCalObjects[which].dref();
  
  return calObj;
}


void EVO_Calibration::RemoveCompCalObject(int which)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  EVO_Calibration* calObj = GetCompCalObject(which);
  if (calObj != NULL) {
    calObj->DelAncestor(this);
    CompositeCalObjects[which].SetNull();
    CompositeCalObjects.Compress();
    SetCompCalLoaded(false);
  }
}


void EVO_Calibration::AppendCompCalObject(EVO_Calibration *calObj)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  if (calObj == NULL  ||  !AllowedToBeInComposite(calObj, true))
    return;

  CompositeCalObjects[GetNumCompCalObjects()] = calObj;
  calObj->AddAncestor(this);
  SetCompCalLoaded(false);
}


void EVO_Calibration::InsertCompCalObject(EVO_Calibration *calObj, int beforeIndex)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  if (beforeIndex < 0  ||  calObj == NULL  || !AllowedToBeInComposite(calObj, true))
    return;
  
  if (beforeIndex >= GetNumCompCalObjects())
    AppendCompCalObject(calObj);
  else {
    CompositeCalObjects.Skootch(beforeIndex);
    CompositeCalObjects[beforeIndex] = calObj;
    calObj->AddAncestor(this);
    SetCompCalLoaded(false);
  }
}



 
#ifdef PHASE_EXEC_LIB


bool EVO_Calibration::UpdateCompositeCalTable()
{
  // if this was a comp cal, and it switched to a non-composite,
  // then it needs to be deallocated
  // if it was switched off and back on then we will reallocate it below
  if (CompCalNeedsDealloc) {
    UTL_CalibrationEvent(UTL_CAL_DEALLOC, LocalCalID.GetIntValue());

    SetLocalCalID(StandardCalID);
    CalLoaded = FALSE;
    CompCalNeedsDealloc = false;
  }

  // now that we've handled any needed deallocation, there's nothing to do 
  // if this is not a composite, its already loaded or is empty
  if (!IsaComposite()  ||  CalLoaded  ||  GetNumCompCalObjects() <= 0)
    return true;

  int num = GetNumCompCalObjects();
  std::vector<int> compCalIds;
  for (int i = 0; i < num; i++) {
    EVO_Calibration *calObj = CompositeCalObjects[i].dref();
    int calId = calObj->GetLocalCalID();
    
    // If any of our cal objects have false status (this means they are not loaded),
    // then we are not ready to create the table for this composite. If any of them
    // are not allowed in composites, then that's an invalid condition. Note that I
    // am doing the "allowed" checks manually here instead of calling
    // AllowedToBeInComposite because it checks to make sure the given cal object is
    // not already in our list, and well, the object is in our list isn't it.
    // If any of these checks fail, just want to return - don't need an error message
    // here because we only care when the flownode referencing this composite is
    // executed and it issues an error message if its cal object has bad status.
    if (calObj->CalLoaded  &&  !calObj->IsaComposite()  &&  !calObj->IsaStandardCal())
      compCalIds.push_back(calId);
    else {
      EV_String errMsg;
      errMsg.sprintf("Composite calibration '%s' could not be loaded because "
                     "it contains calibration object '%s'. ",
                     GetFullName(), calObj->GetFullName());
      if (!calObj->CalLoaded)
        errMsg.concat(calObj->GetStatusErrMsg());
      else if (calObj->IsaComposite())
        errMsg.concatSprintf("'%s' is also a composite, and composites are not allowed "
                             "to contain other composites", calObj->GetFullName()) ;
      else if (calObj->IsaStandardCal())
        errMsg.concatSprintf("'%s' is the Standard Calibration, and composites are not "
                             "allowed to contain the Standard Calibration",
                             calObj->GetFullName()) ;
      
      CalLoadedErrMsg.strcpy(errMsg.getString(), BASE_SYMBOL_SHMINFO);
      
      return false;
    }
  }

  // if our id is set to the StandardCalID, then we haven't allocated an id for this 
  // composite yet, so do that
  int myCalId = LocalCalID.GetIntValue();
  if (myCalId == StandardCalID) {
    myCalId = EV_CURTP->AllocateCalibrationId();
    SetLocalCalID(myCalId);
  }
  
  // tell the tpa to create this composite table
  // note that this includes updates to the table if it already existed
  UTL_CalibrationEvent(UTL_CAL_COMPOSITE, myCalId, compCalIds);
  SetCompCalLoaded(true);

  return true;
}
  

void EVO_Calibration::UpdateCompositeCalTables()
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  // first try to use a fixed size list
  // if the symbol table finds that many, then we will have to allocate a dynamic list
  // I don't want to do that as the default because it means iterating the entire
  // symbol table twice. Of course, if we do exceed the fixed size list, then we will
  // iterate the symbol table three times, but I'm willing to take that hit if they
  // have that many cal objects (which is highly unlikely)
  const int numFixedCals = 500;
  BaseSymbol *calObjFixedList[numFixedCals];
  int numCalObjInList =
    EV_GetObjectPtrList(calObjFixedList, numFixedCals, EV_CALIBRATION);

  BaseSymbol **calObjList = calObjFixedList;
  if (numCalObjInList == numFixedCals) {
    int numCalObj = TR_GetNumOfNames(EV_CALIBRATION);
    calObjList = new BaseSymbol*[numCalObj];
    numCalObjInList = EV_GetObjectPtrList(calObjList, numCalObj, EV_CALIBRATION);
  }

  bool allOk = true;
  for (int i = 0; i < numCalObjInList; i++) {
    EVO_Calibration *calObj = (EVO_Calibration *)calObjList[i];

    // I need to call this for everything to cover the case where a composite cal
    // was reverted to a non-composite in which case we need to dealloc its table
    bool stat = calObj->UpdateCompositeCalTable();
    if (!stat)
      allOk = false;
  }

  if (calObjList != calObjFixedList)
    delete [] calObjList;
  
  if (allOk)
    EV_CURTP->ResetChangeFlags(EVG_COMP_CAL_DIRTY);
}
#endif

void EVO_Calibration::
DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
    fprintf(file,"%sDebugDump of Calibration %s\n", 
            EV_NS(Indent(indent)),EV_NS(GetName()));
    fprintf(file,"%sLocalCalID = %s\n", 
            EV_NS(Indent(indent)), EV_NS(LocalCalID.Id()));
    fprintf(file, "%sCalID = %s\n", 
            EV_NS(Indent(indent)), EV_NS(CalID.Id()));
    fprintf(file, "%sTransactionCount = %" __PRI64_PREFIX "d, system trans count = %" __PRI64_PREFIX "d\n", 
            EV_NS(Indent(indent)),
            TransactionCount.GetInt64(),
            EV_CURTP->GetCalTransactionCount().GetInt64() );//32_to_64_porting
    fprintf(file, "%sFlownode Context = %s\n", 
            EV_NS(Indent(indent)),
            EV_NS(GetFlowNodeContext()->Id()));

    if (IsaComposite()) {
        fprintf(file, "%sThis Calibration object is composed of the following:\n",
                Indent(indent));
        int num = GetNumCompCalObjects();
        for (int i = 0; i < num; i++)
        fprintf(file, "%s%s\n", Indent(indent+1),
                CompositeCalObjects[i]->GetFullName());
    }
    else
        fprintf(file, "%sThis Calibration object is not a Composite.\n",
                Indent(indent));
}

void EVO_Calibration::
AddAncestor__vtl(const BaseStatusObj* backarc)
{
    if (backarc != NULL)
    {
#if 0	/* Backed out for the XOR project. Functionality should be moved to TestMethod. */
        if (EVT_OBJ_IS_TEST(backarc))
        {
            int num = NumAncestors();
            for (int ii = 0; ii < num; ii++)
            {
                BaseStatusObj* anc = GetAncestor(ii);
                // Issue a warning if the ancestor is also a test. Note that the
                // login here --------------------------------+
                // seems inverted, but it's not, this is      |
                // asserting that the type is not test and    | 
                // warning if it is.                          V 
                EV_WARNING2(((anc != NULL) && !EVT_OBJ_IS_TEST(anc)),
                            "Calibration object %s is already being "
                            "calibrated in test %s",
                            GetFullName(),
                            ((BaseSymbol*)anc)->GetFullName());
                // Note that the downcasting is safe because an object of
                // type EV_TEST or EV_ETEST is always a BaseSymbol.
            }
        }
#endif
        BaseStatusObj::AddAncestor__vtl(backarc);
        // This needs to be __vtl so that an infinite loop won't be created. 
    }
}


void EVO_Calibration::SetAncChange__vtl(BaseStatusObj* obj, const EVO_Status& stat,
                                        EVO_StatusData* statData)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  static EVO_NullSymbol *lastNullSym = NULL;
  static int compCalObjIndex = -1;

  if (stat.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      stat.IsChangeBitSet(EVO_Status::ChangedSubObj)) {

    if (statData  &&  statData->GetType() == EVO_StatusData::SubObjChange) {
      
      // This is the overlay case - first need to replace old object (that is what is
      // being overlayed) with the given EVO_NullSymbol, then we'll get called again
      // to replace the EVO_NullSymbol with the new version of the object
      EVO_SubObjChangeData* data = (EVO_SubObjChangeData*)statData;
      const BaseSymbol* oldObj = data->GetOldSymbol();
      const BaseSymbol* newObj = data->GetNewSymbol();

      // this should not happen, but just return if it does
      if (oldObj == NULL  ||  newObj == NULL)
        return;

      if (oldObj->GetType() == EV_CALIBRATION  &&
          newObj->GetType() == EV_NULL_SYMBOL) {

        // look for the old cal object in our list
        compCalObjIndex = FindCompCalObject((EVO_Calibration*)oldObj);
        
        if (compCalObjIndex >= 0) {
          // we found it so store its index and the null symbol statically here,
          // and remove the cal object from our list
          lastNullSym = (EVO_NullSymbol *)newObj;
          RemoveCompCalObject(compCalObjIndex);
        }
      }
      else if (oldObj->GetType() == EV_NULL_SYMBOL  &&
               newObj->GetType() == EV_CALIBRATION) {
        
        // something is wrong if the given null symbol does not match the one we
        // stored locally, in that case we just clear out our static variables below
        // if it does match then insert the replacement cal object
        if (lastNullSym == (EVO_NullSymbol *)oldObj  &&  compCalObjIndex >= 0)
          InsertCompCalObject((EVO_Calibration*)newObj, compCalObjIndex);
        
        lastNullSym = NULL;
        compCalObjIndex = -1;
      }
    }
    else  if (statData == NULL  && stat.IsChangeBitSet(EVO_Status::DeletedSubObj)
              && obj != NULL  &&  obj->GetType() == EV_CALIBRATION) {
      
      // this is the simple delete case called from the BaseSymbol::Destruct function
      // when we are not in overlay mode - I don't think it is possible to delete a
      // cal object because I don't think there is any API for that - but might as
      // well handle it
      int removeIndex = FindCompCalObject((EVO_Calibration*)obj);
      if (removeIndex >= 0)
        RemoveCompCalObject(removeIndex);
    }
  }
}



/* ***************************************************************************** */

void evC_CalFileDef::
Init ()
{
    memset (this, char (0), sizeof (evC_CalFileDef));
}

#define EVc_TemplateName 	"Template"
#define EVc_EndTemplateName 	"EndTemplate"
#define EVc_DescriptionName 	"FileType"
#define EVc_RevisionName 	"Revision"
#define EVc_TimestampName 	"FileDate"
#define EVc_BuildID 	        "BuildID"
#define EVc_BuffSize		8192

/* ***************************************************************************** */
/* evC_ASCIICalFile class */
/* ***************************************************************************** */

evC_ASCIICalFile::
evC_ASCIICalFile (const char *Description, const char *Revision) : 
   Cache (), GroupNames (new StringKeeper(StringKeeper::USING_FREE)),
   Setup (), FPtr (NULL), Rev (NULL), ActiveGroup (-1),
	SBuff (), LineNo (0), Desc (NULL), BldID (NULL)
{
   EV_ASSERT0( GroupNames, "Failure to create GroupNames" );
    SetDescription (Description);
    SetRevision (Revision);
    SetBuildID (EV_NS(ev_GetBuildId()));
}

/* ***************************************************************************** */

evC_ASCIICalFile::
~evC_ASCIICalFile ()
{
    CloseFile ();
    if (Rev != NULL) {
	delete[] Rev;
	Rev = NULL;
    }
    if( Desc ) delete[] Desc;
    Desc = NULL;
    if( BldID ) delete[] BldID;
    BldID = NULL;
    if( GroupNames ) delete GroupNames;
    GroupNames = NULL;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
AddGroup (const char *GroupName, const evC_CalFileDef *GroupDef, int NumDef)
{
    int gnum = -1;
    if ((GroupName != NULL) && (GroupDef != NULL) && (NumDef > 0)) {
	gnum = GetGroupNum (GroupName);
	if (gnum < 0) {
           if( GroupNames )
              gnum = GroupNames->add_pointer_address( strdup( GroupName ));
	}
	int NumWords = NumDef * (sizeof (evC_CalFileDef) / sizeof (int));
	Setup[gnum].Zap ();
	Setup[gnum].PreSize (NumWords - 1);
	memcpy (Setup[gnum].GetArray (), GroupDef, NumWords * sizeof (int));
    }
    return gnum;
}

/* ***************************************************************************** */

const evC_CalFileDef *evC_ASCIICalFile::
GetGroupInfo (int GroupNum, int &NumData) const
{
    if( GroupNames && ((GroupNum >= 0) && (GroupNum <= GroupNames->get_last ()))) {
	NumData = (Setup[GroupNum].LargestDefined () + 1) / (sizeof (evC_CalFileDef) / sizeof (int));
	return (const evC_CalFileDef *) Setup[GroupNum].GetArray ();
    }
    return NULL;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
GetGroupNum (const char *GroupName) const
{
    if((GroupName != NULL) && GroupNames ){
	int num_groups = GroupNames->get_last () + 1;
	for (int ii = 0; ii < num_groups; ii++)
        {
           const char* name = ( const char* )GroupNames->get_pointer_address( ii );
           if( name && ( strcmp(GroupName, name ) == 0 ))
		return ii;
        }
    }
    return -1;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
GetGroupDefIndex (int GroupNum, const char *DefName) const
{
    int num_def = 0;
    const evC_CalFileDef *Defs = GetGroupInfo (GroupNum, num_def);
    if ((DefName != NULL) && (Defs != NULL)) {
	for (int ii = 0; ii < num_def; ii++)
	   if ((Defs[ii].Token != NULL) && (strcmp(DefName, Defs[ii].Token) == 0))
		return ii;
    }
    return -1;
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
SetDescription (const char *desc)
{
    if (Desc != NULL) {
	delete[] Desc;
	Desc = NULL;
    }
    if (desc != NULL) {
	int len = strlen (desc);
	Desc = new char[len + 1];
	tr_assert (Desc != NULL);
	strcpy (Desc, desc);
    }
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
SetRevision (const char *rev)
{
    if (Rev != NULL) {
	delete[] Rev;
	Rev = NULL;
    }
    if (rev != NULL) {
	int len = strlen (rev);
	Rev = new char[len + 1];
	tr_assert (Rev != NULL);
	strcpy (Rev, rev);
    }
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
SetBuildID (const char *buildID)
{
    if (BldID != NULL) {
	delete[] BldID;
	BldID = NULL;
    }
    if (buildID != NULL) {
	int len = strlen (buildID);
	BldID = new char[len + 1];
	tr_assert (BldID != NULL);
	strcpy (BldID, buildID);
    }
}

/* ***************************************************************************** */

const char *evC_ASCIICalFile::
GetDescription () const
{
    return Desc;
}

/* ***************************************************************************** */

const char *evC_ASCIICalFile::
GetGroupName (int GroupNum) const
{
    if( GroupNames && ((GroupNum >= 0) && (GroupNum <= GroupNames->get_last())))
	return (const char *) (*GroupNames)[GroupNum];
    return NULL;
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
GenGroup (int GroupNum, boolean DoTemplate)
{
    int num_def = 0;
    const evC_CalFileDef *Defs = GetGroupInfo (GroupNum, num_def);
    if (Defs != NULL) {
	const char *Name = (char *) GetGroupName(GroupNum);
	if (Name != NULL) {
	    char buff[32];
	    strcpy (buff, "  ");
	    if (DoTemplate)
	    	fprintf (FPtr, "%s: %s\n", EVc_TemplateName, Name);
	    else
		buff[0] = '#';
	    fprintf (FPtr, "%s", buff);
  	    boolean CRDone = FALSE;
	    for (int ii = 0; ii < num_def; ii++) {
		fprintf (FPtr, "%14s  ", Defs[ii].Token);
		if (Defs[ii].Flags & EVc_CR) {
		    fprintf (FPtr, "\n%s", buff);
		    CRDone = TRUE;
		}
		else
		    CRDone = FALSE;
	    }
	    if (CRDone == FALSE)
		fprintf (FPtr, "\n");
	    if (DoTemplate) {
	    	fprintf (FPtr, "%s:\n", EVc_EndTemplateName);
	    }
	    if (DoTemplate)
	    	fprintf (FPtr, "\n##################################################################################################\n\n");
	    else
		fprintf (FPtr, "\n");
	    ActiveGroup = GroupNum;
	}
    }
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
GenHeader ()
{
    if (FPtr != NULL) {
	fprintf (FPtr, "%s:\t%s\n", EVc_DescriptionName, (Desc != NULL) ? Desc : "");
	fprintf (FPtr, "%s:\t%s\n", EVc_RevisionName, (Rev != NULL) ? Rev : "");
	time_t dummy;
	time_t current_time = time (&dummy);
    tm t;
    char acb[32];
	fprintf (FPtr, "%s:\t%s", EVc_TimestampName, asctime (localtime (&current_time)));
	fprintf (FPtr, "#%s:\t%s\n\n", EVc_BuildID, (BldID != NULL) ? BldID : "");
	fprintf (FPtr, "##################################################################################################\n\n");
	int num_groups = ( GroupNames ? ( GroupNames->get_last() + 1 ) : 0 );
	for (int ii = 0; ii < num_groups; ii++)
	    GenGroup (ii, TRUE);
	ActiveGroup = -1;			/* Insure first group name gets printed */
	return TRUE;
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
OpenForWrite (const char *File, const char *Path)
{
    CloseFile ();
    const char *full_path = ResolveObjectFile (File, Path, FALSE, NULL);
    if (full_path != NULL) {
//	int fd = open (full_path, O_WRONLY | O_CREAT | O_TRUNC, 0666);		/* Force it to be created with open priviledge */
//	if (fd != -1)
//	    close (fd);
	FPtr = fopen (full_path, "w");
	if (FPtr != NULL) {
	    char buff[1024];
	    sprintf (buff, "chmod -f 777 %s", full_path);
	    system (buff);
	    return GenHeader ();
	}
    }
    return FALSE;
}

/* ***************************************************************************** */

// space, tab, newline, return
#define EVc_ParseTokens  " \t\n\r"

int evC_ASCIICalFile::
ParseLine (char *buff, char **Strs, int MaxStrs)
{
    tr_assert (Strs != NULL);
    int ntok = 0;
    if (buff != NULL) {
    char* l = 0;
	if ((Strs[ntok] = strtok_r (buff, EVc_ParseTokens, &l)) != NULL) {
	    ntok++;
	    while ((Strs[ntok] = strtok_r (NULL, EVc_ParseTokens, &l)) != NULL) {
	        ntok++;
		if (ntok >= MaxStrs)
		    break;
	    }
	}
    }
    return ntok;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
GetNextLine (FILE *fp, char *buff, int buff_size)
{
    while (fgets (buff, buff_size, fp) != NULL) {
	LineNo++;
	int len = strlen (buff);
	if ((len  > 0) && (buff[0] != '#'))
	    return len;
    }
    return 0;
}

static boolean evC_RemoveColon (char *buff)
{
    if (buff != NULL) {
	char *colon = strstr (buff, ":");
	if (colon != NULL) {
	    *colon = '\0';
	    return TRUE;
	}
    }
    return FALSE;
}

const char *evC_FormatAnyString (char **Strs, int NStrs, EV_StrBuff &SB)
{
    char buff[1024];
    buff[0] = '\0';
    for (int ii = 1; ii < NStrs; ii++) {
	if (Strs[ii] != NULL) {
	    strcat (buff, Strs[ii]);
	    strcat (buff, " ");
	}
    }
    return SB.Submit (buff);
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
ParseHeader ()
{
    if (FPtr != NULL) {
	LineNo = -1;
	char buff[EVc_BuffSize];
	boolean Continue = FALSE;
	char *Strs[256];
	int len = 0;
	while (Continue == FALSE) {
	    len = GetNextLine (FPtr, buff, EVc_BuffSize);
	    if (len > 0) {
		int NTokens = ParseLine (buff, Strs, 256);
		if ((NTokens > 0) && (Strs[0] != NULL) && (evC_RemoveColon (Strs[0]))) {
		    if (strcmp(Strs[0], EVc_DescriptionName) == 0)
			SetDescription (evC_FormatAnyString (Strs, NTokens, SBuff));
		    else if (strcmp(Strs[0], EVc_RevisionName) == 0)
			SetRevision (evC_FormatAnyString (Strs, NTokens, SBuff));
		    else if (strcmp(Strs[0], EVc_TimestampName) == 0)
		        ;
		    else if (strcmp(Strs[0], EVc_BuildID) == 0)
			;
		    else if (strcmp(Strs[0], EVc_EndTemplateName) == 0)
			;
		    else if (strcmp(Strs[0], EVc_TemplateName) == 0) {
			char GName[128];
			GName[0] = '\0';
			if (Strs[1] != NULL)
			    strcpy (GName, Strs[1]);		/* backup GroupName */
			boolean TemplateDone = FALSE;
			int PIndex = 0;
			evC_CalFileDef Defs[256];
			while (TemplateDone == FALSE) {
			    len = GetNextLine (FPtr, buff, EVc_BuffSize);
			    if (len > 0) {
				NTokens = ParseLine (buff, Strs, 256);
				if (NTokens > 0) {
				    if (evC_RemoveColon (Strs[0]) && (strcmp(Strs[0], EVc_EndTemplateName) == 0)) {
					(void) AddGroup (GName, Defs, PIndex);
					TemplateDone = TRUE;
				    }
				    else {
					for (int ii = 0; ii < NTokens; ii++) {
					    if (Strs[ii] != NULL) {
						Defs[PIndex].Init ();
						Defs[PIndex].Token = SBuff.Submit (Strs[ii]);
						PIndex++;
					    }
					}
					if (NTokens > 1)
					    Defs[PIndex - 1].Flags |= EVc_CR;
				    }
				}
			    }
			    else
				TemplateDone = TRUE;
			}
		    }
		    else {				/* Check for first group activate */
			ActiveGroup = GetGroupNum (Strs[0]);
			Continue = TRUE;
		    }
		}
	    }
	    else
		Continue = TRUE;			/* Must have encountered EOF */
	}
	return boolean ((len > 0) && ( GroupNames && (ActiveGroup >= 0) && (ActiveGroup <= GroupNames->get_last())));
    }
    return FALSE;
}

/* ***************************************************************************** */

boolean evC_ASCIICalFile::
OpenForRead (const char *File, const char *Path)
{
    CloseFile ();
    const char *full_path = ResolveObjectFile (File, Path, FALSE, NULL);
    if (full_path != NULL) {
	FPtr = fopen (full_path, "r");
	return ParseHeader ();
    }
    return FALSE;
}

/* ***************************************************************************** */

void evC_ASCIICalFile::
CloseFile ()
{
    if (FPtr != NULL) {
	fclose (FPtr);
	FPtr = NULL;
    }
}

/* ***************************************************************************** */

static void PrintData (FILE *FPtr, evC_CalData Data, const evC_CalFileDef &Def)
{
    if ((Def.Flags & EVc_STOK) && (Def.Token != NULL)) {
	fprintf (FPtr, "%s ", Def.Token);
    }
    switch (Def.DataType) {
        case EVc_Decimal:
	    fprintf (FPtr, "%-14d  ", Data.Data.IVal);
	    break;
        case EVc_Hex:
	    fprintf (FPtr, "    0x%08X  ", Data.Data.IVal);
	    break;
        case EVc_Float:
	    fprintf (FPtr, "%14e  ", Data.Data.FVal);
	    break;
        case EVc_Voltage:
	    fprintf (FPtr, "%13sV  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_Current:
	    fprintf (FPtr, "%13sA  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_Resistor:
	    fprintf (FPtr, "%13sR  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_Time:
	    fprintf (FPtr, "%13sS  ", feng (Data.Data.FVal, 11));
	    break;
        case EVc_LastCalDataType:
	default:
	    fprintf (FPtr, "%14s  ", "  ");
	    break;
    }
}

/* ***************************************************************************** */

/* ***************************************************************************** */

void evC_ASCIICalFile::
SaveData (const char *GroupName, const evC_CalData *Data, int NumData, boolean ForceHeader)
{
    int gnum = GetGroupNum (GroupName);
    if ((gnum >= 0) && (Data != NULL) && (NumData > 0)) {
    	int num_def = 0;
    	const evC_CalFileDef *Defs = GetGroupInfo (gnum, num_def);
    	if (Defs != NULL) {
	    EV_ASSERT3 (NumData == num_def, "evC_ASCIICalFile::SaveData (%s), NumData passed %d, expected %d",
			GroupName, NumData, num_def);
	    if (gnum != ActiveGroup) {
		fprintf (FPtr, "%s:\n", GroupName);
		GenGroup (gnum);
	    }
	    else if (ForceHeader)
		GenGroup (gnum);
	    boolean CRDone = FALSE;
 	    fprintf (FPtr, "  ");
	    for (int ii = 0; ii < NumData; ii++) {
		PrintData (FPtr, Data[ii], Defs[ii]);
		if (Defs[ii].Flags & EVc_CR) {
		    fprintf (FPtr, "\n  ");
		    CRDone = TRUE;
		}
		else
		    CRDone = FALSE;
	    }
	    if (CRDone == FALSE)
		fprintf (FPtr, "\n\n");
	    else
		fprintf (FPtr, "\n");
	}
    }
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
SyncToFile (const char *GroupName, const evC_CalFileDef *GroupDef, int NumDef)
{
   int nfound = 0;
   int gnum = GetGroupNum (GroupName);
   if (gnum >= 0) {
    	int num_def = 0;
    	evC_CalFileDef *Defs = (evC_CalFileDef *) GetGroupInfo (gnum, num_def);
	int ii = 0;
	for ( ii = 0; ii < num_def; ii++)
	    Defs[ii].UserIndex = -1;
	for (ii = 0; ii < NumDef; ii++) {
	    int tindex = GetGroupDefIndex (gnum, GroupDef[ii].Token);
	    if (tindex >= 0) {
		Defs[tindex].DataType = GroupDef[ii].DataType;
		Defs[tindex].Sort = GroupDef[ii].Sort;
		Defs[tindex].UserIndex = ii;
		nfound++;
	    }
	}
   }
   return nfound;
}

/* ***************************************************************************** */

evC_CalDataUnion evC_ParseData (char *str, evC_CalDataType)
{
    evC_CalDataUnion Res = 0;
    memset(reinterpret_cast<void*>(&Res), 0, sizeof(evC_CalDataUnion));
    if (str != NULL) {
	int len = strlen (str);
	if (len > 0) {
	    if (strncmp (str, "0x", 2) == 0) {
	        Res.IVal = strtoul (str, NULL, 0);
	    }
	    else if (strncmp (str, "0X", 2) == 0) {
	        Res.IVal = strtoul (str, NULL, 0);
	    }
	    else if (isalpha (str[len - 1])) {
		if (len > 1) {
		    double Multi = 1.0;
	    	    switch (str[len - 2]) {
    			case 'a':                               /* e-18 Atto */
			    Multi = 1e-18;
			    str[len - 2] = '\0';
			    break;
    			case 'f':                               /* e-15 Femto */
			    Multi = 1e-15;
			    str[len - 2] = '\0';
			    break;
    			case 'p':                               /* e-12 Pico */
			    Multi = 1e-12;
			    str[len - 2] = '\0';
			    break;
    			case 'n':                               /* e-9 Nano */
			    Multi = 1e-9;
			    str[len - 2] = '\0';
			    break;
    			case 'u':                               /* e-6 Micro */
			    Multi = 1e-6;
			    str[len - 2] = '\0';
			    break;
    			case 'm':                               /* e-3 Milli */
			    Multi = 1e-3;
			    str[len - 2] = '\0';
			    break;
    			case 'K':                               /* e3 Kilo */
			    Multi = 1e3;
			    str[len - 2] = '\0';
			    break;
    			case 'M':                               /* e6 Mega */
			    Multi = 1e6;
			    str[len - 2] = '\0';
			    break;
    			case 'G':                               /* e9 Giga */
			    Multi = 1e9;
			    str[len - 2] = '\0';
			    break;
    			case 'T':                               /* e12 Tera */
			    Multi = 1e12;
			    str[len - 2] = '\0';
			    break;
    			case 'P':                               /* e15 Peta */
			    Multi = 1e15;
			    str[len - 2] = '\0';
			    break;
    			case 'E':                               /* e18 Exa */
			    Multi = 1e18;
			    str[len - 2] = '\0';
			    break;
			default:
			    str[len - 1] = '\0';
			    break;
		    }
		    Res.FVal = atof (str) * Multi;
	    	}
	     }
	     else if (strstr (str, "e+")) {
	    	Res.FVal = atof (str);
	     }
	     else if (strstr (str, "e-")) {
	    	Res.FVal = atof (str);
	     }
	    else {
	        Res.IVal = strtoul (str, NULL, 0);
	    }
	}
    }
    return Res;
}

/* ***************************************************************************** */

int evC_ASCIICalFile::
LoadData (evC_CalData *Data, int &NumData)
{
    int gnum = ActiveGroup;
    if ((FPtr != NULL) && (Data != NULL)) {
	boolean GDone = FALSE;
	char buff[EVc_BuffSize];
	memset(buff, 0, EVc_BuffSize);
	char *Strs[256];
	const evC_CalFileDef *Defs = NULL;
	if (gnum >= 0)
	    Defs = GetGroupInfo (gnum, NumData);
	while (GDone == FALSE) {
	    int len = GetNextLine (FPtr, buff, EVc_BuffSize);
	    if (len > 0) {
		int NTokens = ParseLine (buff, Strs, 256);
		if (NTokens > 0) {
		    if (evC_RemoveColon (Strs[0])) {		/* Group must be changing */
			gnum = GetGroupNum (Strs[0]);
			if (gnum >= 0) {
			    Defs = GetGroupInfo (gnum, NumData);
			    ActiveGroup = gnum;
			}
			else {			/* Someone must of hand edited the file so it doesn't match any longer */
			    EV_WARNING3 (FALSE, "%s: Encountered group %s (line %d) that wasn't defined yet.",
				GetDescription (), Strs[0], LineNo);
			    NumData = 0;
			    return -1;
			}
		    }
		    else {			/* Must be group data */
			if (gnum < 0) {		/* File out of sync, tell them to be more careful with the editor.. */
			    EV_WARNING2 (FALSE, "%s: Encountered user data at line %d but group wasn't defined yet.",
				GetDescription (), LineNo);
			    NumData = 0;
			    return -1;
			}
			int nread = 0;
			for (int ii = 0; ii < NTokens; ii++) {
			    if ((Strs[ii] != NULL) && strcmp(Strs[ii], Defs[nread].Token) != 0) {
			    	if (Defs[nread].UserIndex >= 0) {
				    Data[Defs[nread].UserIndex].Data = evC_ParseData (Strs[ii], Defs[nread].DataType);
				    Data[Defs[nread].UserIndex].Sort = Defs[nread].Sort;
				}
			    	nread++;
			    }
			}
			while (nread < NumData) {
	    		    len = GetNextLine (FPtr, buff, EVc_BuffSize);
	    		    if (len > 0) {
			    	int NTokens_inner = ParseLine (buff, Strs, 256);
			    	if (NTokens_inner > 0) {
				    for (int jj = 0; jj < NTokens_inner; jj++) {
			    		if ((nread < NumData) && (Strs[jj] != NULL) && strcmp(Strs[jj], Defs[nread].Token) != 0) {
			    	    	    if (Defs[nread].UserIndex >= 0) {
					    	Data[Defs[nread].UserIndex].Data = evC_ParseData (Strs[jj], Defs[nread].DataType);
				    		Data[Defs[nread].UserIndex].Sort = Defs[nread].Sort;
					    }
			    		    nread++;
					}
				    }
				}
			    }
			    else {			/* Must be the end of the file, out of sync */
			    	EV_WARNING2 (FALSE, "%s: Encountered end of file at line %d in middle of user data block.",
				    GetDescription (), LineNo);
			    	NumData = 0;
			    	return -1;
			    }
// BJH 			    GDone = TRUE;
			}
			if (nread > NumData) {		/* File out of sync again... Someone been messing with it */
			    EV_WARNING4 (FALSE, "%s: Encountered more user data (%d) than expected (%d) at line %d.",
				    GetDescription (), nread, NumData, LineNo);
			}
			GDone = TRUE;
		    }
		}
	    }
	    else {				/* Must be the end of the file */
		NumData = 0;
		return -1;
	    }
	}
    }
    return gnum;
}


/* ***************************************************************************** */
/* PinCalRec                                                                     */
/* ***************************************************************************** */

PinCalRec::
PinCalRec(TS_Attr &attr, float levels_data[NUM_CAL_LEVELS])
{
    ts_attr = attr;
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	levels[ii] = levels_data[ii];
    }
}

PinCalRec::
~PinCalRec ()
{}

PinCalRec &PinCalRec::
operator= (PinCalRec& other)
{
    ts_attr = other.ts_attr;
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	levels[ii] = other.levels[ii];
    }
    /* other member data of the class */
    return (*this);
}

boolean PinCalRec::
operator== (PinCalRec &other) const
{
    if (ts_attr != other.ts_attr)
	return (FALSE);
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	if (levels[ii] > other.levels[ii]) {
	    if ((levels[ii] - other.levels[ii]) > CAL_PRECISION)
		return (FALSE);
	}
	else {
	    if ((other.levels[ii] - levels[ii]) > CAL_PRECISION)
		return (FALSE);
	}
    }
    return (TRUE);
}

boolean PinCalRec::
operator!= (PinCalRec &other) const
{
    return (!(*this == other));
}

void PinCalRec::
DebugDump (FILE *fout, int indent)
{
    tr_assert(fout != NULL);
    ts_attr.DebugDump (fout, indent);
    fprintf (fout, "%sLevels = [ ", EV_NS(BaseSharedObject::Indent(indent)));
    for (int ii = 0; ii < NUM_CAL_LEVELS; ii++) {
	fprintf (fout, "%f ", levels[ii]);
    }
    fprintf (fout, "]\n");
}


/* ***************************************************************************** */
/* PinCalRecArray                                                                */
/* ***************************************************************************** */

PinCalRecArray::
PinCalRecArray (const ev_ShmDebugInfo &debugInfo)
  : FlatArray(debugInfo, sizeof (PinCalRec))
{}

PinCalRecArray::
~PinCalRecArray ()
{}

PinCalRec& PinCalRecArray::
operator[] (int index)
{
    PreSize (index);
    return ((PinCalRec *) FlatArray::GetArray ())[index]; 
}

PinCalRec& PinCalRecArray::
operator[] (int index) const
{
    return ((PinCalRec *) FlatArray::GetArray ())[index]; 
}


/* ***************************************************************************** */
/* PinCalibrationInfo                                                            */
/* ***************************************************************************** */
PinCalibrationInfo::
PinCalibrationInfo (short tch) : tester_channel(tch), levels_info(BASE_SHARED_SHMINFO)
{}

PinCalibrationInfo::
~PinCalibrationInfo()
{}

PinCalRec *PinCalibrationInfo::
GetLevelsCal (int which) const
{
    tr_assert((which >= 0) && (which <= NumPinCalRecs ()));
    return &(levels_info[which]);
}

int PinCalibrationInfo::
NumPinCalRecs () const
{
    return (levels_info.LargestDefined() + 1);
}

void PinCalibrationInfo::
DebugDump (FILE * fout, int indent) const
{
    tr_assert(fout != NULL);
    int num_elements = levels_info.LargestDefined() + 1;
    fprintf (fout, "%sNumLevelsInfo = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_elements);
    for (int ii = 0; ii < num_elements; ii++) {
	fprintf (fout, "%sLevelsInfo[%d] :\n", EV_NS(BaseSharedObject::Indent(indent +1)), ii);
	PinCalRec *pcr_ptr = GetLevelsCal (ii);
	if (pcr_ptr != NULL) {
	    pcr_ptr -> DebugDump (fout, (indent +2));
	}
    }
}


/* ***************************************************************************** */
/* FlowNodeRecord                                                                */
/* ***************************************************************************** */
FlowNodeRecord::
FlowNodeRecord (short TCh, short rec_index, int pgid) : TesterChannel (TCh), RecordIndex (rec_index), Pgid (pgid)
{}

FlowNodeRecord::
~FlowNodeRecord ()
{}


FlowNodeRecord &FlowNodeRecord::
operator= (FlowNodeRecord &other)
{
    TesterChannel = other.TesterChannel;
    RecordIndex = other.RecordIndex;
    Pgid = other.Pgid;
    return (*this);
}

boolean FlowNodeRecord::
operator== (FlowNodeRecord &other) const
{
    // Note : Only TesterChannel and RecordIndex is used for comparison. Pgid is not used for comparison.
    return ((TesterChannel == other.TesterChannel) && (RecordIndex == other.RecordIndex));
}

boolean FlowNodeRecord::
operator!= (FlowNodeRecord &other) const
{
    return (!(*this == other));
}

void FlowNodeRecord::
DebugDump (FILE * fout, int indent) const
{
    tr_assert(fout != NULL);
    fprintf (fout, "%sTester Channel = %d\n", EV_NS(BaseSharedObject::Indent(indent)), TesterChannel);
    fprintf (fout, "%sRecord Index   = %d\n", EV_NS(BaseSharedObject::Indent(indent)), RecordIndex);
    fprintf (fout, "%sPinGroup Index = %d\n", EV_NS(BaseSharedObject::Indent(indent)), Pgid);
}


/* ***************************************************************************** */
/* FlowNodeRecordArray                                                           */
/* ***************************************************************************** */
FlowNodeRecordArray::
FlowNodeRecordArray(const ev_ShmDebugInfo &debugInfo)
  : FlatArray(debugInfo, sizeof(FlowNodeRecord))
{}

FlowNodeRecordArray::
~FlowNodeRecordArray ()
{}

FlowNodeRecord& FlowNodeRecordArray::
operator[] (int index)
{
    PreSize (index);
    return ((FlowNodeRecord *) FlatArray::GetArray ())[index]; 
}

FlowNodeRecord& FlowNodeRecordArray::
operator[] (int index) const
{
    return ((FlowNodeRecord *) FlatArray::GetArray ())[index]; 
}


/* ***************************************************************************** */
/* FlowNodeCalibrationInfo                                                       */
/* ***************************************************************************** */
FlowNodeCalibrationInfo::
FlowNodeCalibrationInfo (EVO_FlowNode *fn, int num_records) : flow_node (fn), flow_node_info (BASE_SHARED_SHMINFO), master_info (NULL), cal_object (NULL)
{
    flow_node_info.PreSize(num_records);
}

FlowNodeCalibrationInfo::
~FlowNodeCalibrationInfo ()
{}


FlowNodeRecord *FlowNodeCalibrationInfo::
GetEntry (int which) const
{
    tr_assert((which >= 0) && (which <= NumEntry ()));
    return &(flow_node_info[which]);
}

int FlowNodeCalibrationInfo::
NumEntry () const
{
    return (flow_node_info.LargestDefined () + 1);
}

void FlowNodeCalibrationInfo::
DebugDump (FILE * fout, int indent) const
{
    tr_assert(fout != NULL);
    fprintf (fout, "%sthis (address) = %p\tmaster_info (address) = %p\tcal_object (address) = %p\n", EV_NS(BaseSharedObject::Indent(indent)), this, master_info, cal_object);//32_to_64_porting
    int num_entries = flow_node_info.LargestDefined() + 1;
    fprintf (fout, "%sNumFlowNodeInfo = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_entries);
    for (int ii = 0; ii < num_entries; ii++) {
	fprintf (fout, "%sFlowNodeInfo[%d] :\n", EV_NS(BaseSharedObject::Indent(indent +1)), ii);
	FlowNodeRecord *fnr_ptr = GetEntry (ii);
	if (fnr_ptr != NULL) {
	    fnr_ptr -> DebugDump (fout, (indent +2));
	}
    }
}

