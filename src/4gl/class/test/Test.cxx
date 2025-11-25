// History:
//   04-07-97  RST  Added AutoProfiler.
//   11-10-97  RST  Modify the PutMid -- to take the Full name.
//   04-17-98  BTA  Prevents Null pointer beings passed to expr constructor
//   06-22-98  RST  When BaseSymbol is the last argument in the method, the
//                  resync will assigned SHMNULL and so the LargestDefined will
//                  be less than the actual arguments.  With this, the
//                  errorTool will prompt the user that one of the argument has
//                  been deleted which infact is incorrect.
//   12-10-98   JT  Change from getting expression using GetArgExprPtr() to
//                  getting it directly from ActualArgs (only for creating temp.
//                  argument list). Cannot use GetArgExprPtr() because it checks
//                  the arg# with mid--for Cadence mid, this mid has already
//                  updated its total number of arguments to the new number
//   02-02-99  RST  When resync the mid on the argument status, ignore
//                  EVM_IS_REQUIRED since this is not really essential.
//   04-23-07  GLM  Added external ProfilerTimers

#include <memory.h>
#include <EVO_CTest.hxx>
#include <Profiler/Region_Timer.hxx>

#include <ErrorMgmt.hxx>
#include "include/Breakpoint.h"

#include "EventsAPI.h"
#include "PrivacyEnum.h"

#define LOOP_EXPR_NAME "Loop"
extern boolean evtc_is_resetting;
#ifndef MAX
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#endif

const char* getEVTObjectTypeStr( evt_object_type the_type )
{
    switch( the_type )
    {
      case EVT_ON_ENTRY: return "Entry";
      case EVT_ON_EXIT:  return "Exit";
      case EVT_MASK:     return ev_GetTypeStr( EV_MASK );
    };
    return "";
}


ProgramValidateTransport::ProgramValidateTransport(BaseSymbol *symbol) :
    ev_ObjectDataTransport(symbol->GetType(), symbol, CA_ProgramVaidate),
    objects(BASE_SHARED_SHMINFO), validation_types(BASE_SHARED_SHMINFO) 
{ 
}

void ProgramValidateTransport::
AddObject(EVC_ProgramValidation validation, BaseSymbol *symbol) 
{
  int num_objects = objects.LargestDefined() + 1;
  objects[num_objects] = symbol;
  validation_types[num_objects] = validation;
}
///////////////////////////////////////////////////////////////////////////////
//
// USED FOR STORING ARGUMENTS WHEN RESYNCING MIDS
//
///////////////////////////////////////////////////////////////////////////////

class TempArgs_c {							
  /* This class should only be utilized by the ResyncToMid() member function of EVO_Test
    (see below). It is used to temporarily store away information about the arguments when
    a test needs to be updated to reflect changes in its mid. */
    // SPR115435, becuase argument list is too long, the code overrun
    // EV_Buffer::Submit().  Changes to use EV_String instead.
  public:
    TempArgs_c();
    ~TempArgs_c(); 

    unsigned32 GetArgStatus() { return ArgStatus; }
    const char *GetArgName() { return ArgName.getString(); }
    const char *GetArgValue(int which) { return (((which >= 0) && (which < NumElements)) ? Value[which].getString() : NULL); }
  private:
    unsigned32 ArgStatus;				/* This is the arg status */
    EV_String  ArgName;				/* The name for the argument, used for the remapping if necessary. */
    EV_String* Value;					/* This is an array for the string representation of arguments. It will have only
							one element for non-array arguments */
    int NumElements;					/* This is the number of values in Value (above) */
};

TempArgs_c::
TempArgs_c() :
  ArgStatus(0), ArgName(), 
  Value(NULL), NumElements(0)
{
}

TempArgs_c::
~TempArgs_c()								/* Note that none of the strings that are in this class need to be deleted because (by the
									algorithms used in this class) they are in a static buffer area provided by EV_Buffer. */
{
}

///////////////////////////////////////////////////////////////////////////////
//
// Test Object parent class - CONSTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////

EVO_Test::
EVO_Test(const char *n, ev_type type) : 
  BaseSymbol(n,type),
  Mask(BASE_SYMBOL_SHMINFO),
  Entry(BASE_SYMBOL_SHMINFO),
  Exit(BASE_SYMBOL_SHMINFO),
  EntryPoint(evm_BaseTestMethod::EXECUTE),
  Result(),
  GlobalResult(),
  PortExpr(0,0,EXPR_BOOLEAN,this,__FILE__,__LINE__),
  PortAction(0,0,EXPR_ANY,this,__FILE__,__LINE__),
  PortStat(0,0,EXPR_INTEGER,this,__FILE__,__LINE__),
  LoopNotify(TRUE),
  EntryMcl(),
  ExitMcl(),
  TestCount(0),
  SectionDomainId (EVr_INVALID_SEGCXT_ID),
  TestDomainId (EVr_INVALID_TEST_SEGCXT_ID),
  TestAbortPattern (0),
  ProgramSectionId (0),
  TestStatus (EVT_SegmentOutofDate),
  NumCTestAncestors(0),
  TestBPSet(),
  InheritMgr(this),
  IsMaskLocal(true),
  IsEntryLocal(true),
  IsExitLocal(true),
  IsGlobalRsltLocal(true)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    TR_DEBUG2(TEST_SUPPORT, BIT_0, FALSE,
	      "ENTER EVO_Test::EVO_Test(name=%s), this = %s",
	      n,Id());

    if (type != EV_UTEST && type != EV_CTEST)
        Init(0);

    if (type == EV_CTEST)
	TestBPSet = new(BASE_SYMBOL_SHMINFO) UTL_BreakpointSet((EVO_CTest*)this);
    else
	TestBPSet = new(BASE_SYMBOL_SHMINFO) UTL_BreakpointSet((UTL_UTest*)this);

    TR_DEBUG2(TEST_SUPPORT, BIT_0, FALSE, "EXIT  EVO_Test::EVO_Test(), this = %x,%s", this,to_cmd_line());
}

EVO_Test::
EVO_Test(ev_type type, const EVO_SharedFlowNode *parent) : 
  BaseSymbol(type),
  SharedFlowNodeParent(parent),
  Mask(BASE_SYMBOL_SHMINFO), 
  Entry(BASE_SYMBOL_SHMINFO),
  Exit(BASE_SYMBOL_SHMINFO),
  EntryPoint(evm_BaseTestMethod::EXECUTE),
  Result(),
  GlobalResult(),
  PortExpr(0,0,EXPR_BOOLEAN,this,__FILE__,__LINE__),
  PortAction(0,0,EXPR_ANY,this,__FILE__,__LINE__),
  PortStat(0,0,EXPR_INTEGER,this,__FILE__,__LINE__),
  ExecResultExpr(*GetTestGroupExprParent(), GetSharedString(EVT_EXEC_RESULT)),
  LoopNotify(TRUE),
  EntryMcl(),
  ExitMcl(),
  TestCount(0),
  SectionDomainId (EVr_INVALID_SEGCXT_ID),
  TestDomainId (EVr_INVALID_TEST_SEGCXT_ID),
  TestAbortPattern (0),
  ProgramSectionId (0),
  TestStatus (EVT_SegmentOutofDate),
  NumCTestAncestors(0),
  TestBPSet(),
  InheritMgr(this),
  IsMaskLocal(true),
  IsEntryLocal(true),
  IsExitLocal(true),
  IsGlobalRsltLocal(true)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    TR_DEBUG1(TEST_SUPPORT, BIT_0, FALSE, "ENTER EVO_Test::EVO_Test(), this=%s", Id());

    SetExprAttributes (ExecResultExpr, EXPR_INTEGER, NULL, FALSE);
    ExecResultExpr.Jam(-1);
					     
    if (type == EV_CTEST)
	TestBPSet = new(BASE_SYMBOL_SHMINFO) UTL_BreakpointSet((EVO_CTest*)this);
    else
	TestBPSet = new(BASE_SYMBOL_SHMINFO) UTL_BreakpointSet((UTL_UTest*)this);
    
    TR_DEBUG2(TEST_SUPPORT, BIT_0, FALSE, "EXIT  EVO_Test::EVO_Test(), this = %x,%s", this,to_cmd_line());
}

// clone a test object
EVO_Test::
EVO_Test(const EVO_Test &test, const EVO_SharedFlowNode *parent) :
  BaseSymbol(test),
  SharedFlowNodeParent(parent),
  Mask(BASE_SYMBOL_SHMINFO,test.Mask,this),
  Entry(BASE_SYMBOL_SHMINFO,test.Entry,this),
  Exit(BASE_SYMBOL_SHMINFO,test.Exit,this), 
  EntryPoint(test.EntryPoint),
  Result(),
  GlobalResult(),
  PortExpr(0,0,EXPR_BOOLEAN,this, __FILE__,__LINE__),
  PortAction(0,0,EXPR_ANY,this, __FILE__,__LINE__),
  PortStat(0,0,EXPR_INTEGER,this, __FILE__,__LINE__),
  ExecResultExpr(test.ExecResultExpr, *GetTestGroupExprParent(), GetSharedString(EVT_EXEC_RESULT)),
  LoopNotify(test.LoopNotify),
  EntryMcl(),
  ExitMcl(),
  TestCount(test.TestCount),
  SectionDomainId (test.SectionDomainId),
  TestDomainId (test.TestDomainId),
  TestAbortPattern (test.TestAbortPattern),
  ProgramSectionId (0),
  TestStatus (test.TestStatus),
  NumCTestAncestors(0),
  TestBPSet(),
  InheritMgr(this),
  IsMaskLocal(test.IsMaskLocal),
  IsEntryLocal(test.IsEntryLocal),
  IsExitLocal(test.IsExitLocal),
  IsGlobalRsltLocal(test.IsGlobalRsltLocal)
{
    TR_DEBUG1(TEST_SUPPORT, BIT_0, FALSE, "ENTER EVO_Test::EVO_Test(), this=%s", Id());    

    // update inherit manager
    EVO_Test *from = test.GetInheritsFrom();
    if (from)
        InheritMgr.Inherit(from);

    /* take care of anonymous entry, exit, and mask objects */
    CloneSetupObjects (EVT_MASK);
    CloneSetupObjects (EVT_ON_ENTRY);
    CloneSetupObjects (EVT_ON_EXIT);

    if (!test.Result.IsNull())
    {
	if (Result.IsNull())
	{
	    TR_DEBUG0(TEST_SUPPORT, BIT_0, FALSE, "Do Result expr");	
	    const SharedString *field_name = GetSharedString(EVT_RESULT_EXPR);
	    Result			   = *new(BASE_SYMBOL_SHMINFO) Expr(*(test.Result.dref()), *GetTestGroupExprParent(), field_name );

            // SPR145561 - need to setup the attributes so the limited persisteance
            // is setup properly
            SetExprAttributes (*(Result.dref()), EXPR_ENUM, "TM_RESULT:", FALSE);
	}

        // diana, 2/27/2012 -- Replaced legacy result setting 
        // In Unison, Result is always TM_RESULT
        Result->Jam("TM_RESULT:TM_NOTEST"); 

        // Jam reset this so set it back
        Result->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE |
                                             SYSTEM_DEFAULTED_VALUE));
    }

    if (!test.GlobalResult.IsNull()) {
      ChangeGlobalResultExpr(test.GlobalResult->GetString());
      if (from)
        GlobalResult->DoInheritanceBookeepingAfterClone(test.GlobalResult.dref());
    }
	
    /* Clone the port expressions */
    CloneExprs (test.PortExpr, PortExpr, EVT_PORT_EXPR);
    CloneExprs (test.PortAction, PortAction, EVT_PORT_ACTION);
    CloneExprs (test.PortStat, PortStat, EVT_PORT_STAT);

    ExecResultExpr.Jam(-1);

    if (GetType() == EV_CTEST)
	TestBPSet = new(BASE_SYMBOL_SHMINFO) UTL_BreakpointSet((EVO_CTest*)this);
    else
	TestBPSet = new(BASE_SYMBOL_SHMINFO) UTL_BreakpointSet((UTL_UTest*)this);
    UTL_BreakpointSet* bpset = GetTestBreakpointSet();
    EVO_Test &nc_other = (EVO_Test &) test;
    UTL_BreakpointSet* other_bpset = nc_other.GetTestBreakpointSet();
    bpset->AddBreakpointSet(*other_bpset, true);

    TR_DEBUG2(TEST_SUPPORT, BIT_0, FALSE, "EXIT  EVO_Test::EVO_Test(), this = %x,%s", this,to_cmd_line());	
}

void EVO_Test::Init(const EVO_SharedFlowNode *parent)
{
    SharedFlowNodeParent = parent; // set parent for expressions

    ExecResultExpr.SetBasePointer(*GetTestGroupExprParent());
    ExecResultExpr.SetAlias(GetSharedString(EVT_EXEC_RESULT));

    SetExprAttributes(ExecResultExpr, EXPR_INTEGER, NULL, FALSE);
    ExecResultExpr.Jam(-1);

    SetVPtr();
    Init__vtl();
}

void EVO_Test::Inherit(EVO_Test *test, bool makeCellMatrix)
{
    if (!InheritMgr.Inherit(test))
        return;

    // check for circular dependency
    if (!Inheritable(test)) {
        char buf[512];
        snprintf(buf, 512, "%s cannot inherit from %s due to circular dependency",
                 GetDisplayName(), test->GetDisplayName());
        tr_error_handler(EVERROR, TEST_METHOD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return;
    }

    // copy comment
    const char *comment = BaseSymbol::GetComment();
    if (comment)
        PutComment(comment);

    // inherit setup objects
    for (int type = EVT_ON_ENTRY; type <= EVT_MASK; ++type)
        InheritSetupObject((evt_object_type)type);

    // inherit global result
    InheritGlobalResult(*test);

    // inherit port and port action expressions
    InheritPortExprs(*test);

    SetVPtr();
    Inherit__vtl(test, makeCellMatrix);
}

void EVO_Test::MakeLocal()
{
    if (!IsInherited())
        return;

    Disinherit();

    NotifyChange(LOCAL_TEST_MADE);
}

void EVO_Test::Disinherit()
{
    if (!IsInherited())
        return;

    // make all setup objects local
    for (int type = EVT_ON_ENTRY; type <= EVT_MASK; ++type)
        MakeSetupObjectLocal((evt_object_type)type, false);

    // disinherit manager
    InheritMgr.Disinherit();

    // disinherit global result
    DisinheritGlobalResult();

    // disinherit port and port action expressions
    DisinheritPortExprs();

    // disinherit
    SetVPtr();
    Disinherit__vtl();
}

bool EVO_Test::IsLocal(evt_object_type type) const
{
    if (IsInherited()) {
        switch (type) {
            case EVT_ON_ENTRY: return IsEntryLocal;
            case EVT_ON_EXIT:  return IsExitLocal;
            case EVT_MASK:     return IsMaskLocal;
        }
    }

    return true;
}

bool EVO_Test::IsPortDefinitionLocal() const
{
    if (!IsInherited())
        return true;

    // return true if all port & port actions exprs are not inherited

    EVO_Test *thisPtr = const_cast<EVO_Test *>(this);

    // port
    int len = thisPtr->GetNumOfPortExprs();
    if (len > 0) {
        int start = PortExpr.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            const Expr *expr = thisPtr->GetPortPtr(idx);
            if (expr && expr->IsInherited())
                return false;
        }
    }

    // port action
    len = thisPtr->GetNumOfPortActions();
    if (len > 0) {
        int start = PortAction.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            const Expr *expr = thisPtr->GetPortActionPtr(idx);
            if (expr && expr->IsInherited())
                return false;
        }
    }

    return true;
}

bool EVO_Test::IsGlobalResultLocal() const
{
    if (!IsInherited())
        return true;

    const Expr *expr = GetGlobalResultExpr();
    if (expr)
        const_cast<EVO_Test *>(this)->IsGlobalRsltLocal = expr->IsValueLocal();

    return IsGlobalRsltLocal;
}

void EVO_Test::SetLocal(evt_object_type type, bool val)
{
    switch (type) {
        case EVT_ON_ENTRY: IsEntryLocal = val; break;
        case EVT_ON_EXIT:  IsExitLocal  = val; break;
        case EVT_MASK:     IsMaskLocal  = val; break;
    }
}

void EVO_Test::MakeSetupObjectLocal(evt_object_type type)
{
    MakeSetupObjectLocal(type, true);
}

void EVO_Test::MakeSetupObjectLocal(evt_object_type type, bool notify)
{
    if (!IsLocal(type)) {
        // clone anonymous objects
        BasePtrArray *array = GetObjectArray(type);
        int           num   = array->GetSize();
        for (int idx = 0; idx < num; ++idx) {
              BaseSymbol *orig = (*array)[idx].dref();
              if (orig && !orig->GetName()) // if anonymous
                  PutSetupObjectInList(type, CloneObject(orig), idx, *array);
        }

        SetLocal(type, true);
        if (notify)
            NotifyChange(SETUP_OBJ_CHANGED);
    }
}

void EVO_Test::MakePortDefinitionLocal()
{
    if (IsInherited()) {
        DisinheritPortExprs(); // disinherit makes local
        NotifyChange(LOCAL_PORTDEF_MADE);
    }
}

void EVO_Test::MakeGlobalResultLocal()
{
    if (IsInherited()) {
        Expr *expr = GetGlobalResultExpr();
        if (expr)
            expr->MakeInheritedValueLocal();

        IsGlobalRsltLocal = true;
    }
}

bool EVO_Test::Inheritable(const EVO_Test *test) const
{
    int num = NumInheritsFromMe();
    for (int idx = 0; idx < num; ++idx) {
        EVO_Test *child = GetInheritsFromMe(idx);
        if (child == test || !child->Inheritable(test))
            return false;
    }
    return true;
}

void EVO_Test::AddInheritsFromMe(const EVO_Test *test)
{
    if (InheritMgr.AddInheritsFromMe(test))
        AddAncestor(test);
}

void EVO_Test::RemoveInheritsFromMe(const EVO_Test *test)
{
    if (InheritMgr.RemoveInheritsFromMe(test))
        DelAncestor(test);
}

void EVO_Test::InheritPortExprs(EVO_Test &from)
{
    // create & inherit port
    int len = from.GetNumOfPortExprs();
    if (len > 0) {
        int start = from.PortExpr.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            Expr *fromExpr = from.GetPortPtr(idx);
            if (fromExpr) {
                Expr *expr = GetPortPtr(idx);
                if (!expr)
                    // false not to make all ports local during inherit
                    expr = AllocPort(idx, false);
                expr->Inherit(fromExpr);
            }
        }
    }

    // create & inherit port action
    len = from.GetNumOfPortActions();
    if (len > 0) {
        int start = from.PortAction.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            Expr *fromExpr = from.GetPortActionPtr(idx);
            if (fromExpr) {
                // false not to make all ports local during inherit
                Expr *expr = AllocPortAction(idx, false);
                expr->Inherit(fromExpr);
            }
        }
    }
}

void EVO_Test::DisinheritPortExprs()
{
    // disinherit port
    int len = GetNumOfPortExprs();
    if (len > 0) {
        int start = PortExpr.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            Expr *expr = GetPortPtr(idx);
            if (expr)
                expr->Disinherit();
        }
    }

    // disinherit port action
    len = GetNumOfPortActions();
    if (len > 0) {
        int start = PortAction.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            Expr *expr = GetPortActionPtr(idx);
            if (expr)
                expr->Disinherit();
        }
    }
}

void EVO_Test::InheritGlobalResult(EVO_Test &from)
{
    Expr *fromExpr = from.GetGlobalResultExpr();
    if (fromExpr) {
        Expr *expr = GetGlobalResultExpr();
        if (!expr)
            expr = CreateGlobalResultExpr();
        expr->Inherit(fromExpr);
    }

    IsGlobalRsltLocal = false;
}

void EVO_Test::DisinheritGlobalResult()
{
    Expr *expr = GetGlobalResultExpr();
    if (expr)
        expr->Disinherit();

    IsGlobalRsltLocal = true;
}

void EVO_Test::UpdatePortExprInheritance()
{
    if (!IsInherited())
        return;

    // this is called after ClearPortPtr() or ClearPortActionPtr():
    // if all port & port action expressions are cleared, reinherit
    // if not, make them local for structure change

    bool hasPortExprs = false;
    int len = GetNumOfPortExprs();
    if (len > 0) {
        int start = PortExpr.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            Expr *expr = GetPortPtr(idx);
            if (expr) {
                hasPortExprs = true;
                break;
            }
        }
    }

    len = GetNumOfPortActions();
    if (!hasPortExprs || len > 0) {
        int start = PortAction.GetMin();
        int stop  = start + len;
        for (int idx = start; idx < stop; ++idx) {
            Expr *expr = GetPortActionPtr(idx);
            if (expr) {
                hasPortExprs = true;
                break;
             }
        }
    }

    if (hasPortExprs)
        // make all port & port action exprs local for structure change
        DisinheritPortExprs();
    else
        // reinherit if no port and port action exprs
        InheritPortExprs(*GetInheritsFrom());
}

void EVO_Test::InheritSetupObject(evt_object_type type)
{
    EVO_Test *from = GetInheritsFrom();
    if (!from)
        return;

    SetLocal(type, false); // clear local flag

    // copy from inherit
    int           num   = from->GetNumOfSetupObjects(type);
    BasePtrArray *array = GetObjectArray(type);
    for (int idx = 0; idx < num; ++idx)
        PutSetupObjectInList(type, from->GetSetupObject(type, idx), idx, *array);
}


///////////////////////////////////////////////////////////////////////////////
//
// Test Object parent class - DESTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////

EVO_Test::
~EVO_Test()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_CURTP->DisableDerivedPrivacyUpdate();
    
    TR_DEBUG2(TEST_SUPPORT, BIT_0, FALSE, "ENTER EVO_Test::~EVO_Test(), this = %x, %s", this, to_cmd_line());

    DeleteExprs (PortExpr);
    DeleteExprs (PortAction);
    DeleteExprs (PortStat);

    tr_assert(Result.IsNull());
    
    Expr *ee = GlobalResult.dref();
    if (ee != NULL)
      delete ee;

    for (int type = EVT_ON_ENTRY; type <= EVT_MASK; ++type)
      DelAllSetupObjects((evt_object_type)type);

    SectionDomainId = EVr_INVALID_SEGCXT_ID;
    TestDomainId = EVr_INVALID_TEST_SEGCXT_ID;
    TestAbortPattern = 0;
    ProgramSectionId = 0;
    EV_CURTP->UnSetActiveTest(this);
    
    if (!TestBPSet.IsNull()) {
	TestBPSet.free();
    }	

    EVO_SharedFlowNode *parent = SharedFlowNodeParent.dref();
    if (parent != NULL)
        parent->PutExecuteObj(NULL);

    TR_DEBUG2(TEST_SUPPORT, BIT_0, FALSE, "EXIT EVO_Test::~EVO_Test(), this = %x, %s", this, to_cmd_line());
    EV_CURTP->EnableDerivedPrivacyUpdate();

}


///////////////////////////////////////////////////////////////////////////////
//
// Test Object parent class - PUBLIC METHODS
//
///////////////////////////////////////////////////////////////////////////////

void EVO_Test::
SetExprAttributes (Expr &expr,
                   ExprFundementalType type,
                   const char *unit,
                   boolean isinput)
{
    ExprType etype;
    if (FundementalTypeHasUnits(type) && unit && *unit)
        etype.SetType(unit);
    else
        etype.SetType(type);

    if (isinput)
        expr.FixType(etype);
    else
    {
        expr.SetOutputExpr();
	expr.JamType(etype);
	expr.SetRunTimeVariant();
	expr.SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
	expr.SetPersistance(PERSIST_DEVICE);
	expr.Change("#");
    }

    expr.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
}

boolean EVO_Test::IsTmRslt(Expr *expr)
{
	// cache the index once (much faster)
	static int enum_index = ev_EnumTypeLookup(EVT_RESULT_DEFAULT_TYPE);

	return (expr
		&& (expr->GetFundementalType() == EXPR_ENUM)
		&& (expr->GetExprType().GetEnumIndex() == enum_index));
}


int EVO_Test::
GetNumOfSetupObjects(evt_object_type type)
{
    return GetObjectArray(type)->LargestDefined() + 1;
}


boolean EVO_Test::
CheckForDigitalObject (evt_object_type otype, ev_type current_type, const char * current_name, int where)
{
    /* If there is already a PatSetup or a SyncTable object then give 
       an error and don't allow another one to be selected.
       return TRUE if no other digital object.
       return FALSE if already a digital object.
       */

    boolean result = TRUE;

    if ((current_type != EV_PAT_SETUP) && (current_type != EV_SYNC_REFERENCE))
	return result;

    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    BasePtrArray * array = GetObjectArray(otype);
    if (array == NULL)
	return result;

    int num_setups = array->LargestDefined() + 1;
    int ii = 0;
    for (ii = 0; ii < num_setups; ii++) {
	BaseSymbol *temp = (*array)[ii].dref();
	if (temp != NULL) {
	    ev_type type = temp->GetType();
	    if (type == current_type) {
 		if ( where == ii ) // rename
                    result = TRUE;
                else
		{
		    // Found existing Digital object so give error
		    EV_String str1;
		    str1.sprintf ("In setting up Global Object, '%s' can only have a single %s.\n"
			      "  Trying to add %s named '%s' into test %s.\n"
			      "  '%s' of type %s is already present. \n",
			      getEVTObjectTypeStr(otype), ev_GetTypeStr(type),
			      ev_GetTypeStr(type), EV_NS(current_name), GetDisplayName(),
			      temp->GetFullName(), ev_GetTypeStr(type));
		    tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
				 __FILE__, __LINE__, str1.getSafeString());
		    result = FALSE;
                }
	 	return result;	
	    }	
	}
    }
    return result;    
}

// 95700 05-07-2005 MEM Squeeze out an element space IF it is empty
// this is needed to support the combination of DeleteSetupObject,
// multiple row cut, and undo
boolean EVO_Test::
InsertSetupObject(evt_object_type otype, int which)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    return InsertSetupObj(otype, which, true);
}

bool EVO_Test::InsertSetupObj(evt_object_type otype, int which, bool makeLocal)
{
    BasePtrArray *array	= GetObjectArray(otype, makeLocal);

    if ( array == NULL || which < 0 )
      return FALSE; // No error spam! sheesh, the user cant do anything about this!

    array->Skootch(which); 

    // propagate to inheritsFromMe
    int num = NumInheritsFromMe();
    for (int idx = 0; idx < num; ++idx) {
        EVO_Test *test = GetInheritsFromMe(idx);
        if (test && !test->IsLocal(otype))
            test->InsertSetupObj(otype, which, false);
    }

    return TRUE;
}


const ev_type* EVO_Test::GetSetupObjectTypes(evt_object_type setupType) const
{
  SetVPtr();
  return GetSetupObjectTypes__vtl(setupType);
}

const ev_type* EVO_Test::GetSetupObjectTypes__vtl(evt_object_type setupType) const
{
  // This function was added in the the Unison project so that the knowledge of what
  // ev_types are valid setup types does not have to be hard coded in the GUI
  // Only the Unison test object and its concurrent counterpart implement this function.
  // If the legacy test objects have need for this at some point then these functions
  // can be added to them then.
  static ev_type types[] = { EV_NOTHING };
  return types;
}


bool EVO_Test::IsValidSetupObjectType(evt_object_type setupType, ev_type objType) const
{
  SetVPtr();
  return IsValidSetupObjectType__vtl(setupType, objType);
}

bool EVO_Test::IsValidSetupObjectType__vtl(evt_object_type setupType,
                                           ev_type objType) const
{
  bool goodType = true;
  
  if ((setupType == EVT_MASK  &&  !(objType == EV_MASK || objType == EV_NULL_SYMBOL)) ||
      !(objType == EV_LEVELS || 
        objType == EV_MICRO_FLOW ||
        objType == EV_MASK ||
        objType == EV_NULL_SYMBOL  || 
        objType == EV_PIN_STATE ||
	objType == EV_PAT_SETUP ||
	objType == EV_SYNC_REFERENCE))
  {
    goodType = false;
  }

  return goodType;
}

boolean EVO_Test::
PutSetupObject (evt_object_type otype, BaseSymbol *object, int where)
{
    SetVPtr ();
    return PutSetupObject__vtl (otype, object, where);
}

boolean EVO_Test::
PutSetupObject__vtl (evt_object_type otype, BaseSymbol *object, int where)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
	
    if (object == NULL) return FALSE; // No error spam! sheesh, the user cant do anything about this!

    ev_type type = object->GetType();

    // If illegal type, just return FALSE.
    if( !IsValidSetupObjectType(otype, type) )
    {
        const char* type_str = getEVTObjectTypeStr( otype );
        EV_String str;
        str.sprintf( "In %s '%s', '%s' of type '%s'  is not supported in %s Objects section.\n", 
                     ev_GetTypeStr( GetType() ), GetDisplayName(),
                     object->GetFullName(), ev_GetTypeStr( type ), type_str );
        tr_error_handler( ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                          __FILE__, __LINE__, str.getSafeString() );
        return FALSE;
    }

    return PutSetupObj(otype, object, where, true);
}

bool EVO_Test::PutSetupObj(evt_object_type otype, BaseSymbol *object, int where, bool makeLocal)
{
    BasePtrArray *array	= GetObjectArray(otype, makeLocal);

    if ( array == NULL || where < 0 )
      return FALSE; // No error spam! sheesh, the user cant do anything about this!

    BaseSymbol *temp = (*array)[where].dref();

    if (temp) // there is an object there, let's check some stuff.
      {
	if ( temp == object ) // there should be no penality for inserting the same object, duh.
	  return TRUE;

	  if (CheckForDigitalObject (otype, object->GetType(), object->GetFullName(), where) == FALSE)
	    return FALSE;
      }


    if (temp != object)
    {
	PutSetupObjectInList(otype, object, where, *array);

        NotifyChange(SETUP_OBJ_CHANGED); // notify tool

        // propagate to inheritsFromMe
        int num = NumInheritsFromMe();
        for (int idx = 0; idx < num; ++idx) {
            EVO_Test *test = GetInheritsFromMe(idx);
            if (test && !test->IsLocal(otype))
                test->PutSetupObj(otype, object, where, false);
        }
    }

    EV_CURTP->UpdateDerivedPrivacy();
    return TRUE;
}

// 95700 05-07-2005 MEM Squeeze out an element space IF it is empty
// this is needed to support the combination of DeleteSetupObject,
// multiple row cut, and undo
boolean EVO_Test::
SqueezeSetupObject(evt_object_type type, int which)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    tr_assert(which >= 0);
    BasePtrArray *array	= GetObjectArray(type);

    BaseSymbol *bb = (*array)[which].dref();
    if (bb != NULL)
    { 
        return FALSE;
    }
    array->Squeeze(which);// move everything down by one.

    NotifyChange(SETUP_OBJ_CHANGED); // notify tool

    // propagate to inheritsFromMe
    int num = NumInheritsFromMe();
    for (int idx = 0; idx < num; ++idx) {
        EVO_Test *test = GetInheritsFromMe(idx);
        if (test && !test->IsLocal(type))
            test->SqueezeSetupObject(type, which);
    }

    return TRUE;
}

boolean EVO_Test::
DelSetupObject (evt_object_type type, int which)
{
    SetVPtr();
    return DelSetupObject__vtl (type, which);
}

boolean EVO_Test::
DelSetupObject__vtl (evt_object_type type, int which)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    tr_assert(which >= 0);
    return DelSetupObj(type, which, true);
}

bool EVO_Test::DelSetupObj(evt_object_type type, int which, bool makeLocal)
{
    BasePtrArray *array	= GetObjectArray(type, makeLocal);

    boolean return_value = FALSE;
    BaseSymbol *bb = (*array)[which].dref();
    if (bb != NULL) {
	return_value = TRUE;

	DeleteAncestors(bb,type);
        MarkFNParamCheckDirty();   // diana added for spr 105984

        // need to do this before the CTest is notified
        (*array)[which].SetNull();

        // reinherit if all entries are deleted
        if (GetNumOfSetupObjects(type) == 0 && IsInherited())
            InheritSetupObject(type);
        
        switch (bb->GetType()) {
          case EV_MASK     : NotifyCTestsOfChange(MASK_CHANGED);          break;
          case EV_PAT_SETUP: NotifyCTestsOfChange(PSETUP_CHANGED, 0, bb); break;
          default: break;
        }

	// Notify parent ConcurrentTest object of Entry/Exit object changes
	if (type == EVT_ON_ENTRY) {
	    NotifyCTestsOfChange (ENTRY_OBJECTS_CHANGED);
	}
	else if (type == EVT_ON_EXIT) {
	    NotifyCTestsOfChange (EXIT_OBJECTS_CHANGED);
	}

        NotifyChange(SETUP_OBJ_CHANGED); // notify tool

        // propagate to inheritsFromMe
        int num = NumInheritsFromMe();
        for (int idx = 0; idx < num; ++idx) {
            EVO_Test *test = GetInheritsFromMe(idx);
            if (test && !test->IsLocal(type))
                test->DelSetupObj(type, which, false);
        }
    }

    return (return_value);
    EV_CURTP->UpdateDerivedPrivacy();
}

void EVO_Test::DelAllSetupObjects(evt_object_type type)
{
    int num = GetNumOfSetupObjects(type);
    if (num <= 0)
        return;

    // for ObjectProcessor: clear all inherited before loading local objects
    BasePtrArray *array	= GetObjectArray(type);
    for (int idx = num - 1; idx >= 0; --idx) {
        BaseSymbol *obj = (*array)[idx].dref();
        if (obj) {
            DeleteAncestors(obj, type);
            MarkFNParamCheckDirty();
        }
    }
    array->Zap();
    EV_CURTP->UpdateDerivedPrivacy();
}

const char *EVO_Test::
GetSetupObjectName(evt_object_type type, int which)
{
    tr_assert(which >= 0);
    BasePtrArray *array	= GetObjectArray(type);

    BaseSymbol *bb = (*array)[which].dref();
    if (bb != NULL)
	return bb->GetName();
    else
	return NULL;
}

BaseSymbol *EVO_Test::
GetSetupObject(evt_object_type type, int which)
{
    tr_assert(which >= 0);
    BasePtrArray *array	= GetObjectArray(type);

    return (*array)[which].dref();
}

bool EVO_Test::MoveUpSetupObject(evt_object_type type, int startIdx, int num)
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    return MoveUpSetupObj(type, startIdx, num, true);
}

bool EVO_Test::MoveUpSetupObj(evt_object_type type, int startIdx, int num, bool makeLocal)
{
    BasePtrArray *array	= GetObjectArray(type, makeLocal);
    if (!array)
        return false;

    int numObj = GetNumOfSetupObjects(type);
    if (numObj < 2 || startIdx < 1 || startIdx >= numObj || num < 1)
        return false;

    int end = startIdx + num;
    if (end > numObj)
        end = numObj;

    // save before overwritten
    BaseSymbol *save = (*array)[startIdx - 1].dref();

    // move up from startIdx
    bool ret = false;
    for (int idx = startIdx; idx < end; ++idx)
        ret = PutSetupObjectInList(type, (*array)[idx].dref(), idx - 1, *array, false) || ret;

    // put the saved one to the end of move
    ret = PutSetupObjectInList(type, save, end - 1, *array, false) || ret;

    NotifyChange(SETUP_OBJ_CHANGED); // notify tool

    // propagate to inheritsFromMe
    int numInh = NumInheritsFromMe();
    for (int idx = 0; idx < numInh; ++idx) {
        EVO_Test *test = GetInheritsFromMe(idx);
        if (test && !test->IsLocal(type))
            test->MoveUpSetupObj(type, startIdx, num, false);
    }

    return ret;
}

bool EVO_Test::MoveDownSetupObject(evt_object_type type, int startIdx, int num)
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    return MoveDownSetupObj(type, startIdx, num, true);
}

bool EVO_Test::MoveDownSetupObj(evt_object_type type, int startIdx, int num, bool makeLocal)
{
    BasePtrArray *array	= GetObjectArray(type, makeLocal);
    if (!array)
        return false;

    int numObj = GetNumOfSetupObjects(type);
    int end    = startIdx + num;
    if (numObj < 2 || startIdx < 0 || startIdx >= numObj - 1 || num < 1 || end >= numObj)
        return false;

    // save before overwritten
    BaseSymbol *save = (*array)[end].dref();

    // move down from the end
    bool ret = false;
    for (int idx = end - 1; idx >= startIdx; --idx)
        ret = PutSetupObjectInList(type, (*array)[idx].dref(), idx + 1, *array, false) || ret;

    // put the saved one to the start of move
    ret = PutSetupObjectInList(type, save, startIdx, *array, false) || ret;

    NotifyChange(SETUP_OBJ_CHANGED); // notify tool

    // propagate to inheritsFromMe
    int numInh = NumInheritsFromMe();
    for (int idx = 0; idx < numInh; ++idx) {
        EVO_Test *test = GetInheritsFromMe(idx);
        if (test && !test->IsLocal(type))
            test->MoveDownSetupObj(type, startIdx, num, false);
    }

    return true;
}

void EVO_Test::
NotifyChange(UIEvent event)
{
  LTXC::UBI::Events::SendChangedEvent(GetTestGroupSharedFlowNodeParent(), LTXC::UBI::Events::ChangeType::Children);
  Notify(EV_INTERTOOL, event);
}
int EVO_Test::
ExecMasks(boolean section)
{
  SetVPtr();
  return ExecMasks__vtl(section);
}


int EVO_Test::ExecMasks__vtl (boolean section)
{
    Region_Timer rt( "EVO_Test::ExecMasks", __FILE__, __LINE__, this );

    int count = 0;
	
    int num_masks = Mask.LargestDefined() + 1;
    for (int ii = 0; ii < num_masks; ii++) {
	EVO_Mask *mask = (EVO_Mask *)Mask[ii].dref();
	if (mask != NULL) {
	    if (mask -> GetType () == EV_MASK) {
		mask->Setup();
		count++;
	    }
	    else {
		// Advisory : Expected object type is EV_MASK. Got something else.
		tr_error_handler(ERR_ADVISORY, TEST_TOOL,
				 ERR_TR,
				 "WRONG_OBJECT_TYPE",
				 0, __FILE__, __LINE__,
				 EV_NS(mask -> GetName ()),
				 EV_NS(GetDisplayName ()),
				 EV_NS(ev_GetTypeStr (EV_MASK)),
				 EV_NS(ev_GetTypeStr (mask -> GetType())),
				 EV_NS(mask -> GetName ()));
 
	    }
	}
    }
    return count;
}

int EVO_Test::
GetSpecCxt(int modifier) const
{
    VIntArray cxt(0, 8);
    cxt[0] = modifier;
    EVs_MaskCatPair MCP;
    int num_masks = Mask.LargestDefined() + 1;
    int num_specs = EV_CURTP -> GetNumSpecs();
    cxt.PreSize(num_specs);
    int ii = 0;
    for (ii = 0; ii < num_masks; ii++) {
	EVO_Mask *mask = (EVO_Mask *)Mask[ii].dref();
	if (mask != NULL) {
	    if (mask -> GetType () == EV_MASK) {
		int mid = mask -> GetMaskID();
		MCP.Init();
		int nspecs = mask -> NumberOfSpecs();
		for (int sp = 0; sp < nspecs; sp++) {
		    const EVO_Spec *spec = mask -> GetSpec(sp);
		    if (spec != NULL) {
			int sid = spec -> GetSpecID();
			int cat = spec -> GetActiveCategory();
			if ((sid < cxt.GetSize()) && (cxt[sid + 1] != 0)) {		/* already defined */
			    MCP.Word = cxt[sid + 1];
			    if (MCP.Bits.Valid && (MCP.Bits.MaskID > mid)) {
				MCP.Set(cat, mid);
			    	cxt[sid + 1] = MCP.Word;
			    }
			}
			else {
			    MCP.Set(cat, mid);
			    cxt[sid + 1] = MCP.Word;
			}
		    }
		}
	    }
	}
    }
    for (ii = 0; ii < num_specs; ii++) {
	if (cxt[ii + 1] == 0) {
	    const EVO_Spec *spec = EV_CURTP -> GetSpec(ii);
	    if (spec != NULL) {
		int cat = spec -> GetActiveCategory();
		MCP.Set(cat, 0);			// force mask id of zero for matching reason
		cxt[ii + 1] = MCP.Word;
	    }
	}
    }
    return EV_CURTP -> GetSpecCxtID(cxt);
}

void EVO_Test::
SetEntryPoint(evm_BaseTestMethod::TMFunction entrypoint)
{
    TR_DEBUG3(TEST_SUPPORT, BIT_7, FALSE, "ENTER EVO_Test::SetEntryPoint(entrypoint = %d), this = %x,%s",entrypoint,this,to_cmd_line());
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EntryPoint = entrypoint;
    SetVPtr();
    SetEntryPoint__vtl(entrypoint);
    TR_DEBUG2(TEST_SUPPORT, BIT_7, FALSE, "ENTER EVO_Test::SetEntryPoint(), this = %x,%s",this,to_cmd_line());
}

void EVO_Test::
SetEntryPoint__vtl (evm_BaseTestMethod::TMFunction)
{
}


boolean 
EVO_Test::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
  return ((sessionType == EVX_UNISON_SESSION_TYPE) ? false : true);
}


// ---------------------------------------------------------------------------

void EVO_Test::
MarkTimingSetupDirty ()
{
    TR_DEBUG2 (TEST_SUPPORT, BIT_7, FALSE, "ENTER EVO_Test::MarkTimingSetupDirty(), this = %x,%s", this, to_cmd_line ());
    SetVPtr();
    MarkTimingSetupDirty__vtl();
    TR_DEBUG2 (TEST_SUPPORT, BIT_7, FALSE, "EXIT  EVO_Test::MarkTimingSetupDirty(), this = %x,%s", this, to_cmd_line ());
}

// ---------------------------------------------------------------------------

void EVO_Test::
MarkTimingSetupDirty__vtl ()
{
    TR_DEBUG2 (TEST_SUPPORT, BIT_7, FALSE, "ENTER EVO_Test::MarkTimingSetupDirty__vtl(), this = %x,%s", this, to_cmd_line ());
    // Iterate though the Entry/Exit object to find PSeq object and mark its timing stored state dirty
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
	int num_setups = GetNumOfSetupObjects ((evt_object_type)zz);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *symb = GetSetupObject ((evt_object_type)zz, ii);
	    if ((symb != NULL) && (symb -> GetType () == EV_PAT_SETUP)) {
		((EVO_PatSetup *)symb) -> MarkStoredStateDirty ();
	    } // if ((symb != NULL) && ...)
	} // for (int ii = 0; ...)
    } // for (int zz = EVT_ON_ENTRY; ...)
    TR_DEBUG2 (TEST_SUPPORT, BIT_7, FALSE, "EXIT  EVO_Test::MarkTimingSetupDirty__vtl(), this = %x,%s", this, to_cmd_line ());
}

// ---------------------------------------------------------------------------

const char* EVO_Test::
GetResultStr()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    Expr *expr = GetResultPtr();
    return expr ? expr->GetValue(NATURAL_FORMAT, Expr::GetDisplaySite()) : "";
}


Expr *EVO_Test::
AllocPort(int which, bool makeAllLocal)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    TR_DEBUG1(TEST_SUPPORT, BIT_30, FALSE, "/////  Enter AllocPort for which %d", which);            
	
    tr_assert(which >= PortExpr.GetMin());
    Expr* port = PortExpr.GetElement(which);
    Expr* stat = PortStat.GetElement(which); 
    bool newPort = false;
    if ( port == NULL ) {
       newPort = true;
       port = NewArgExpr(EXPR_BOOLEAN,NULL,TRUE,
                         GetSharedString(GetExprName(EVT_PORT_EXPR, which)));

       // make all port & port action exprs local for structure change
       if (makeAllLocal && IsInherited())
          DisinheritPortExprs();
    }
    if (stat == NULL)
    {
       stat = NewArgExpr(EXPR_INTEGER, NULL, FALSE,
                         GetSharedString(GetExprName(EVT_PORT_STAT, which)));
       stat->Jam(0, ev_AllSites);
    }
    
    if (which >= ( PortExpr.GetMin() + PortExpr.GetLen()))
	PortExpr.InsertElement(which,port);
    else
	PortExpr.SetElement(which,port);

    if (which >= (PortStat.GetMin() + PortStat.GetLen()))
       PortStat.InsertElement(which,stat);
    else
       PortStat.SetElement(which,stat);
    
    // create & inherit port if InheritsFromMe expr is null
    int num = NumInheritsFromMe();
    if (newPort && num > 0) {
        for (int idx = 0; idx < num; ++idx) {
            EVO_Test *test = GetInheritsFromMe(idx);
            if (test && !test->IsPortDefinitionLocal()) {
                Expr *expr = test->GetPortPtr(which);
                if (!expr) {
                    expr = test->AllocPort(which, false);
                    expr->Inherit(port);
                }
            }
        }
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_30, FALSE, "/////  Exit AllocPort for which %d", which);            
    return port;
}

Expr *EVO_Test::
GetPortPtr(int which)
{
    tr_assert(which >= PortExpr.GetMin());
    if (which >= (PortExpr.GetMin() + PortExpr.GetLen()))
	return NULL;
    else
	return PortExpr.GetElement(which);
}

void EVO_Test::ClearPortPtr( int which )  // added 2-19-93 VG
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    tr_assert( which >= PortExpr.GetMin());
    Expr *portexpr = PortExpr.GetElement(which);
    if ( portexpr != NULL )
    {
        delete portexpr;
	PortExpr.RemoveElement(which);
    }

    // update port & port action expr inheritance
    UpdatePortExprInheritance();
}

Expr *EVO_Test::
AllocPortAction(int which, bool makeAllLocal)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1(TEST_SUPPORT, BIT_30, FALSE, "/////  Enter AllocPortAction for which %d", which);        
    tr_assert(which >= PortAction.GetMin());
    Expr *port = PortAction.GetElement(which);

    if (port == NULL) {
	port = NewArgExpr(EXPR_ANY,NULL,TRUE,
                          GetSharedString(GetExprName(EVT_PORT_ACTION, which)));

       // make all port & port action exprs local for structure change
       if (makeAllLocal && IsInherited())
          DisinheritPortExprs();

	if (which >= (PortAction.GetMin() + PortAction.GetLen()))
	    PortAction.InsertElement(which,port);
	else
	    PortAction.SetElement(which,port);
    
        // create & inherit port action if InheritsFromMe expr is null
        int num = NumInheritsFromMe();
        for (int idx = 0; idx < num; ++idx) {
            EVO_Test *test = GetInheritsFromMe(idx);
            if (test && !test->IsPortDefinitionLocal()) {
                Expr *expr = test->GetPortActionPtr(which);
                if (!expr) {
                    expr = test->AllocPortAction(which, false);
                    expr->Inherit(port);
                }
            }
        }
    }
    TR_DEBUG1(TEST_SUPPORT, BIT_30, FALSE, "/////  Exit AllocPortAction for which %d", which);            
    return port;
}

Expr *EVO_Test::
GetPortActionPtr(int which)
{
    tr_assert(which >= PortAction.GetMin());
    if (which >= (PortAction.GetMin() + PortAction.GetLen()))
	return NULL;
    else
	return PortAction.GetElement(which);
}

void EVO_Test::ClearPortActionPtr( int which )  // added 2-19-93 VG
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    tr_assert(which >= PortAction.GetMin());
    Expr *portexpr = PortAction.GetElement(which);
    if ( portexpr != NULL )
    {
        delete portexpr;
	PortAction.RemoveElement(which);
    }

    // update port & port action expr inheritance
    UpdatePortExprInheritance();
}

int EVO_Test::
GetPortStat(int port, ev_SiteNumber sn )
{ // LTXtr12282 The active site is not correctly displayed at the test too 10-8-97 VG

  int pStat = 0;
  if (port >= 0) {
    Expr* ee =  PortStat.GetElement(port);
    if (ee != NULL)
      pStat = ee->GetIntValue(sn);
  }

  return pStat;
}

void EVO_Test::DeleteAllPortDefs()
{
  // for ObjectProcessor: clear all inherited before loading local objects
  DeleteExprs(PortExpr);
  DeleteExprs(PortAction);
  DeleteExprs(PortStat);
}

int EVO_Test::
GetExitedPort(ev_SiteNumber site_no) const
{
    int exited_port = ExecResultExpr.GetIntValue(site_no);
    
    TR_DEBUG2(TEST_SUPPORT, BIT_9, FALSE,
	      "EVO_Test::GetExitedPort(): returning %d, this = %s",
	      exited_port, Id());
    
    return exited_port;
}


void  EVO_Test::UpdateExitedPorts()
{
  // This is called from the FlowNode execute function after the Exit objects are
  // executed. It was initially only implemented by ETest because OldTest called
  // SetExitedPort in its own Execute function and hence it was done before the Exit
  // objects were executed.  Then later UTest and CTest implemented it and the
  // code was identical in all the places that implemented it.
  //
  // There is no OldTest to worry about anymore so as part of the Unison CTest work,
  // this was moved here and made non-virtual. 
#ifdef PHASE_EXEC_LIB

  if (GetEntryPoint() != evm_BaseTestMethod::EXECUTE) return;

  Region_Timer rt("EVO_UTest::UpdateExitedPorts", __FILE__, __LINE__, this);

  ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
  for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next())
    if (!SetExitedPort(site)) break;

#endif
}

void EVO_Test::
DoLoopNotify() 
{ 
  if (LoopNotify) Notify(GetType()); 
}

int EVO_Test::
SetTestCount(int count)
{
    if (count < 0) TestCount++;
    else           TestCount = count;

    return TestCount;
}


boolean EVO_Test::
ResyncToMid (BaseSymbol *new_mid, boolean &report_errors)
{
    BlockObjQueuedEvents block_queue(this);

    SetVPtr();
    boolean result = ResyncToMid__vtl (new_mid, report_errors);
    if (result) Notify(EV_CHANGE);

    return result;
}

boolean EVO_Test::
HasRTVParameters__vtl (int /* column */) const
{
    return FALSE;
}

ev_test_status_t EVO_Test::
GetTestStatus () const
{
    return (TestStatus);
}

void EVO_Test::
SetTestStatus (ev_test_status_t stat)
{
    TestStatus = (ev_test_status_t)(TestStatus | stat);
}

void EVO_Test::
ResetTestStatus (ev_test_status_t stat)
{
    TestStatus = (ev_test_status_t)(TestStatus & ~stat);
}

boolean EVO_Test::
IsTestStatusSet (ev_test_status_t stat) const
{
    return (((TestStatus & stat) != EVT_TestClean) ? TRUE : FALSE);
}


int EVO_Test::FindBlock(const char *nm) const
{
  int numSubs = NumBlocks();
  for (int i = 0; i < numSubs; i++) {
    const char *title = GetTitle(i);
    if (title != NULL  &&  strcmp(title, nm) == 0)
      return i;
  }

  return -1;
}

  
Expr* EVO_Test::ChangeGlobalResultExpr(const char *exprStr)
{
  // clear the global result if the string is null or all whitespace
  bool allWhite = true;
  if (exprStr != NULL) {
    int len = strlen(exprStr);
    for (int i = 0; i < len  &&  allWhite; i++)
      if (!isspace(exprStr[i]))
          allWhite = false;
  }
  if (allWhite) {
    if (!GlobalResult.IsNull()) {
      Expr *globResult = GlobalResult.dref();

      // if inherited, clear the value to reinherit
      if (globResult->IsInherited()) {
          globResult->Change(0);
          return globResult;
      }

      // reinherit if test is inherited and the parent has global expr
      EVO_Test *from = GetInheritsFrom();
      Expr *fromGlobal = (from ? from->GetGlobalResultExpr() : 0);
      if (fromGlobal) {
        globResult->Inherit(fromGlobal);
        return globResult;
      }

      DeleteGlobalResultExpr();
    }
    return NULL;
  }

  Expr *globResult = GlobalResult.dref();
  if (!globResult)
    globResult = CreateGlobalResultExpr();
  globResult->Change(exprStr);

  return globResult;
}

Expr *EVO_Test::CreateGlobalResultExpr()
{
  Expr *global =
    new(BASE_SYMBOL_SHMINFO) Expr(*GetTestGroupExprParent(), GetSharedString(EVT_GLOBAL_RESULT_EXPR));
  GlobalResult = global;
  global->FixType(Result->GetExprType());

  // create & inherit global result in InheritsFromMe if its expr is null
  int num = NumInheritsFromMe();
  for (int idx = 0; idx < num; ++idx) {
    EVO_Test *test = GetInheritsFromMe(idx);
    if (test && !test->IsGlobalRsltLocal) {
      Expr *expr = test->GetGlobalResultExpr();
      if (!expr) {
        expr = test->CreateGlobalResultExpr();
        expr->Inherit(global);
      }
    }
  }

  return global;
}

void EVO_Test::DeleteGlobalResultExpr()
{
  // delete global result in InheritsFromMe
  int num = NumInheritsFromMe();
  for (int idx = 0; idx < num; ++idx) {
    EVO_Test *test = GetInheritsFromMe(idx);
    if (test && !test->IsGlobalRsltLocal) {
      Expr *expr = test->GetGlobalResultExpr();
      if (expr && !expr->IsValueLocal())
        test->DeleteGlobalResultExpr();
    }
  }

  delete GlobalResult.dref();
  GlobalResult.SetNull();
  NotifyChange(SETUP_OBJ_CHANGED);
}

bool EVO_Test::GlobalResultIsValid() const
{
  // if we don't have a GlobalResult then that is a valid condition
  // only return false if there is an expr and it's type is not the same as the
  // overall Result expression -- note this way it handles tm_rslt (legacy) and 
  // TM_RESULT (unison) 
  bool good = true;
  
  const Expr *expr = GetGlobalResultExpr();
  if (expr) {
    // The code below suspends error reporting while parsing the temporary expression.
    // Some things to note about this...
    // 1. If you don't have an ErrorMgmt object in context, then turning on/off
    //    errors does nothing and later some of the expr error handling will make an
    //    error manager if there isn't one.
    // 2. I have to make a temporary expression instead of just calling
    //    GetExprTypeParse on the global result because the type of the global result is
    //    fixed, so calling GetType on it always returns tm_rslt/TM_RESULT even it 
    //    is not in a valid state.
    // 3. If any other error managers are created downstream, then their error
    //    reporting will be on. The Expr::Change function does create its own ErrorMgmt
    //    object so if I don't want errors to come out when we are making this valid
    //    check, I can't call Change. So I had to add a new constructor to Expr that
    //    could be passed both an expression string and a parent -- that constructor
    //    calls Expr::Parse directly avoiding the problem with Change.
    // 4. It is necessary to make this test the parent of the temporary
    //    expression otherwise things like ".column1.Result" will not resolve. That
    //    has the side effect that calling GlobalResultIsValid will notify the tool
    //    that an expression was updated. So the tool cannot call
    //    "GlobalResultIsValid" in its update operation otherwise it will flash forever.
    ErrorMgmt dummy("GlobalResultIsValid");
    Expr::SuspendErrorReports();
    Expr tempExpr(expr->GetString(), *this);
    Expr::ResumeErrorReports();

    if (tempExpr.GetExprType() != Result->GetExprType())
      good = false;
  }

  return good;
}


void EVO_Test::PSetupChanged(PSetupWhatChanged change, const BaseSymbol *setup, int row, int type)
{
  switch (change) {
    case PSETUP_TIMESET_TABLE_CHANGED:
      NotifyCTestsOfChange(TIMING_TABLE_CHANGED, CTestTimingSupport::Digital, setup, type, row);
      break;

    case PSETUP_INSTR_TABLE_CHANGED:
      NotifyCTestsOfChange(TIMING_TABLE_CHANGED, CTestTimingSupport::Instrument, setup, type, row);
      break;

    case PSETUP_SYNCREF_TABLE_CHANGED:
      NotifyCTestsOfChange(TIMING_TABLE_CHANGED, CTestTimingSupport::SyncRef, setup, type, row);
      break;

    case PSETUP_TIMESET_ROW_CHANGED:
      NotifyCTestsOfChange(TIMING_ROW_CHANGED, CTestTimingSupport::Digital);
      break;

    case PSETUP_INSTR_ROW_CHANGED:
      NotifyCTestsOfChange(TIMING_ROW_CHANGED, CTestTimingSupport::Instrument);
      break;

    case PSETUP_SYNCREF_ROW_CHANGED:
      NotifyCTestsOfChange(TIMING_ROW_CHANGED, CTestTimingSupport::SyncRef);
      break;
  }
}


/* *************************************************************************** */

void EVO_Test::
UnSetFlowNodeExecutionContext ()
{
    SetVPtr ();
    UnSetFlowNodeExecutionContext__vtl ();
}

void EVO_Test::
UnSetFlowNodeExecutionContext__vtl ()
{
#ifdef PHASE_EXEC_LIB
    EV_CURTP -> UnSetFlowNodeExecutionContext ();
#endif
}

/* *************************************************************************** */

void EVO_Test::
StartSetupTimer (evt_object_type type)
{
    SetVPtr ();
    StartSetupTimer__vtl (type);
}

void  EVO_Test::
StartSetupTimer__vtl (evt_object_type /* type */)
{
    // Intentionally left blank
}

/* *************************************************************************** */

void EVO_Test::
StopSetupTimer (evt_object_type type)
{
    SetVPtr ();
    StopSetupTimer__vtl (type);
}

void EVO_Test::
StopSetupTimer__vtl (evt_object_type /* type */)
{
    // Intentionally left blank
}

/* *************************************************************************** */

#ifdef PHASE_EXEC_LIB

boolean EVO_Test::
SetExitedPort(ev_SiteNumber site_no)
{
   Region_Timer rt( "EVO_Test::SetExitedPort", __FILE__, __LINE__, this );
   //ev_TestWhereStack dummy(this,"Set exited port", __FILE__, __LINE__);

    boolean rval = (boolean)FALSE; 
			/* figure out the port to exit. */
    int size  = PortExpr.GetLen();
    int start = PortExpr.GetMin();

    int ii	 = start;
    boolean done = FALSE;
    TR_DEBUG4(GHOST, BIT_14, FALSE, "\t%s::SetExitedPort (site %d), CHECKING PORT EXPRESSIONS, ports %d -> %d", 
	      EV_NS(GetName()), site_no, size, start );
    while ((ii < start + size) && !done) {
	Expr *ee = PortExpr.GetElement(ii);
	if (ee != NULL) {
	    TR_DEBUG4(GHOST, BIT_14, FALSE, "\t\tPort[%d] = %s = %s = %g",
		      ii, ee->GetString(), ee->GetValue(NATURAL_FORMAT), ee->GetValue(site_no));
	    double val = ee->GetValue(site_no);
	    if (val == TRUE)
		done = TRUE;
	    else {
		if (val != FALSE)
		    fprintf (stdout, "Warning: Test %s, Port %d, Site %d has a non resolved value in the expression.\n", EV_NS (GetName ()), ii, site_no);
		ii++;
	    }
	}
	else
	    ii++;
    }
    if (ii < start+size) {
	if ((ii >= PortAction.GetMin()) && (ii < (PortAction.GetMin() + PortAction.GetLen()))) {
	    TR_DEBUG1(GHOST, BIT_14, FALSE, "\tDOING ACTION for port %d...",ii);
	    Expr *ee = PortAction.GetElement(ii);
	    if (ee != NULL)  /* cause the action to be evaluated */
	      {
                // diana, 5/10/07, spr113899
                // Some expression operations take effect only on the active sites,
                // e.g. the assign operator will not assign to anything except an active
                // site. But port actions should always work on any site for which
                // this exit port applies, i.e. if that happens to be a site that
                // failed, the action should still take place. So set ii to be
                // active and then set it back after we are done.
                ev_SiteInfo saved_sites = EV_CURTP->GetActiveSites();
                EV_CURTP->GetActiveSites().SetSite(site_no);

                // diana, 10/10/2011, SPR138208
                // if the port action expr is not a multi-site expr, then ASSIGN_TO
                // in Expr::evaluate iterates all of the enabled sites and set them
                // all. That is not the behavior we want in this context, so do the
                // same thing for enabled sites that we did above for active sites.
                ev_SiteInfo saved_enabled_sites = EV_CURTP->GetEnabledSites();
                EV_CURTP->GetEnabledSites().SetSite(site_no);

		double rvx = ee->GetValue(site_no);
 
                // Note that I am explicitly not calling EV_CURTP->SetActiveSites()
                // because I do not want the overhead of propagating the active sites
                // to the hardware and I believe that this is a software only issue.
                EV_CURTP->GetActiveSites().SetSite(saved_sites);
                EV_CURTP->GetEnabledSites().SetSite(saved_enabled_sites);

		TR_DEBUG3(GHOST, BIT_14, FALSE, "\tPortAction[%d] = %s = %g",
			  ii, EV_NS(ee->DisplayCell(ev_ShowExpr)), rvx );
	      }
	}

	TR_DEBUG1(GHOST, BIT_14, FALSE, "\tEXITING OUT PORT %d",ii);
	
	if(site_no <=  EV_CURTP->GetLoadedSites().GetMaxSite())    //SPR 88245 Changing Adpater Board
	{
	    ExecResultExpr.Jam (ii, site_no);
	    int cur_value = PortStat.GetElement(ii)->GetIntValue(site_no) + 1;
	    if (cur_value < 0)
		cur_value = 0; 
	    PortStat.GetElement(ii)->Jam(cur_value, site_no);
	    rval          = (boolean) TRUE; 
	}
	else
	    rval = (boolean) FALSE;
    }
    
    else {
	TR_DEBUG0(GHOST, BIT_13, FALSE, "\tNEVER FOUND A VALID EXIT PORT, SETTING ExitedPort TO -1");
	Expr *cell = GetResultPtr ();
	tr_assert (cell != NULL);
	tr_error_handler (CONTINUE, GHOST, TR,
			  "BAD_EXIT_PORT", 0, __FILE__, __LINE__,
			  EV_NS(GetDisplayName ()), EV_NS(cell -> GetValue (NATURAL_FORMAT)));
	
	ExecResultExpr.Jam (-1, site_no);
	rval = (boolean) FALSE; 
    }
    return rval;
}

#endif


///////////////////////////////////////////////////////////////////////////////
//
// Test Object parent class - PROTECTED METHODS
//
///////////////////////////////////////////////////////////////////////////////

void EVO_Test::
DebugDump__vtl(FILE *file, unsigned int indent, const char*)
const
{
    int start, size;
    int ii;
	
    BaseSymbol::DebugDump__vtl(file,indent);
    fprintf(file,"%sEVO_Test::DebugDump(): %s %s\n",EV_NS(Indent(indent)), EV_NS(GetFullName()), EV_NS(to_cmd_line()) );

    InheritMgr.DebugDump(file, indent + 1);

    DebugDumpObjects (file, indent+1, "Mask Objects", Mask, EVT_MASK);
    DebugDumpObjects (file, indent+1, "Entry Objects", Entry, EVT_ON_ENTRY);
    DebugDumpObjects (file, indent+1, "Exit Objects", Exit, EVT_ON_EXIT);

    fprintf(file,"%sEntryPoint: %s\n",EV_NS(Indent(indent+1)), EV_NS(evm_BaseTestMethod::Name(EntryPoint)));

    // dnguyen_UTL125834
    if (ActiveFlowNode != NULL) {
        ActiveFlowNode->DebugDump(file, indent+1);
    }
    fprintf(file, "%sGlobalResult Expr ", Indent(indent+1));
    const Expr *gResult = GetGlobalResultExpr();
    if (gResult != NULL)
        fprintf(file, "= %s\n", EV_NS(gResult->Id()));
    else
        fprintf(file, "= Null%s\n", !IsGlobalRsltLocal ? " (Inherited)" : "");

    Expr *ee = Result.dref();
    if (ee) fprintf(file,"%sResult: %s\n",EV_NS(Indent(indent+1)),EV_NS(ee->Id()));
 
    EVO_Test * const Tmp = (EVO_Test * const)this;
    fprintf(file,"%sPorts: index count expr action (LargestDefined=%d)\n",EV_NS(Indent(indent+1)), Tmp->PortExpr.LargestDefined() );
    size  = PortExpr.GetLen();
    start = PortExpr.GetMin();
    for (ii = start; ii < start+size; ii++)
    {
       fprintf(file,"%s%3d %s %s %s\n",
               EV_NS(Indent(indent+2)),
               ii,
               EV_NS(PortStat.GetElement(ii)->Id()),
               EV_NS(PortExpr.GetElement(ii)->Id()),
               EV_NS(Tmp->GetPortActionPtr(ii)->Id()));
    }
    fprintf(file, "%sExecResultExpr = %s\n", EV_NS(Indent(indent+1)), EV_NS(ExecResultExpr.Id()));
    fprintf(file,"%sLoopNotify = %s\n",EV_NS(Indent(indent+1)), EV_NS(BooleanName ( LoopNotify)) );
    fprintf(file,"%sTestDomainId = %d\n", EV_NS(Indent (indent+1)), TestDomainId);
    fprintf(file,"%sTestAbortPattern = %d\n", EV_NS(Indent (indent+1)), TestAbortPattern);
    fprintf(file,"%sProgramSectionId = %d\n", EV_NS(Indent (indent+1)), ProgramSectionId);

    fprintf(file,"%sEntry MasterCellList:\n",EV_NS(Indent(indent+1)));
    Tmp->EntryMcl.DebugDump(file,indent+2);
    fprintf(file,"%sExit MasterCellList:\n",EV_NS(Indent(indent+1)));
    Tmp->ExitMcl.DebugDump(file,indent+2);

    fprintf(file,"%sNumCTestAncestors = %d\n", EV_NS(Indent(indent+1)), NumCTestAncestors);
    fprintf(file,"%sTestCount: %d\n",EV_NS(Indent(indent+1)), TestCount);
    fprintf(file,"%sTestStatus: %d (0x%08x)\n",EV_NS(Indent(indent+1)), GetTestStatus (), GetTestStatus ());

    // print the breakpoints for this test.
    fprintf(file, "%s Test %s BreakpointSet\n", Indent(indent+1), GetDisplayName());
    EVO_Test *nc_this = (EVO_Test *)this;
    UTL_BreakpointSet* bpset = nc_this->GetTestBreakpointSet();
    if (bpset != NULL) {
	bpset->DebugDump(file, indent+1);
    }

    fprintf(file,"%sEnd of EVO_Test::DebugDump()\n", EV_NS(Indent(indent)) );
}



const SharedString* EVO_Test::
GetSharedString (const char *str)
{
    ev_type type = GetType();
    if (type == EV_UTEST || type == EV_CTEST)
        type = EV_SHARED_FLOWNODE;

    return EV_CURTP->GetSharedStringTable().Submit(type, str);
}


Expr *EVO_Test::
NewArgExpr(ExprFundementalType type, const char *unit, boolean isinput,
	   const SharedString *s1,
           const SharedString *s2,
           const SharedString *s3,
           const SharedString *s4,
           const SharedString *s5)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    TR_DEBUG10(TEST_SUPPORT, BIT_7, FALSE, "ENTER EVO_Test::NewArgExpr(type=%d,unit=%s,mod=%s,SharedStrings=%s,%s,%s,%s,%s), this=%08x, %s",
	       type, unit, BooleanName(isinput),
               s1->Id(), s2->Id(), s3->Id(), s4->Id(), s5->Id(),
               this, to_cmd_line());

    Expr *ee = new(BASE_SYMBOL_SHMINFO) Expr(*GetTestGroupExprParent(),s1,s2,s3,s4,s5);
    SetExprAttributes (*ee, type, unit, isinput);

    TR_DEBUG4(TEST_SUPPORT, BIT_7, FALSE, "EXIT  EVO_Test::NewArgExpr(), this = %x, %s: returning Expr at %x,%s",this,to_cmd_line(),ee,ee->to_cmd_line());

    return ee;
}


BasePtrArray *EVO_Test::
GetObjectArray(evt_object_type type, bool makeLocal)
{
    TR_DEBUG3(TEST_SUPPORT, BIT_7, FALSE, "ENTER EVO_Test::GetObjectArray(type = %d), this = %x,%d",type,this,to_cmd_line());

    if (makeLocal)
        MakeSetupObjectLocal(type);

    switch(type) {
      case EVT_ON_ENTRY:
	return &Entry;
      case EVT_ON_EXIT:
	return &Exit;
      case EVT_MASK:
	return &Mask;
      default:
	tr_assert(0);
    }
    return NULL;
}


boolean EVO_Test::FindAndReplaceInList(const BaseStatusObj *old_symbol,
				       const BaseStatusObj *new_symbol,
				       evt_object_type otype,
				       BasePtrArray &list,
				       boolean update_global_mcl)
{
  boolean found = FALSE;

  int size = list.LargestDefined() + 1;
  for (int ii = 0; ii < size && !found; ii++) {
    if (list[ii].dref() == old_symbol) {
      if (new_symbol)
	// diana -- In principle, THIS IS NOT A SAFE CAST.
	// But it was the only thing I could think of to resolve the operator=
	// overloading ambiguity that produces a gcc error. It is probably ok 
	// because if we found the old_symbol, then it was in the Masks, or
	// Entry/Exit lists, which should always be BaseSymbols. So the new 
	// symbol is probably a BaseSymbol too.

	if (update_global_mcl)
	  PutSetupObjectInList(otype, (BaseSymbol*)new_symbol, ii, list);
        else
	  list[ii] = *(BaseSymbol*)new_symbol;
      else {
	DeleteAncestors((BaseSymbol *)old_symbol, otype);
        MarkFNParamCheckDirty();
	list[ii].SetNull();
      }
      found    = TRUE;
    }
  }

  return found;
}


boolean EVO_Test::FindAndReplace(const BaseStatusObj *old_symbol,
				 const BaseStatusObj *new_symbol)
{
  /* TODO: what to do???
  if (old_symbol == GetInheritsFrom()) {
    const EVO_Test *obj = (const EVO_Test *)new_symbol;
    if (obj) {
        if (obj->GetType() == EV_UTEST)
            Inherit(obj);
        else {
            Disinherit();
            InheritMgr.SetInherit(obj);
        }
    }
    // else is handled in the destructor
    return true;
  }
  */

  boolean found = FALSE;

  if (!found)
    found = FindAndReplaceInList(old_symbol, new_symbol, EVT_MASK, Mask, TRUE);
  
  if (!found) {
    found = FindAndReplaceInList(old_symbol, new_symbol, EVT_ON_ENTRY, Entry, TRUE);
    if (found && !new_symbol) { // deleted
        const BaseSymbol *obj = (const BaseSymbol *)old_symbol;
        switch (obj->GetType()) {
          case EV_PAT_SETUP: NotifyCTestsOfChange(PSETUP_CHANGED, 0, obj); break;
          default: break;
        }
    }
  }

  if (!found)
    found = FindAndReplaceInList(old_symbol, new_symbol, EVT_ON_EXIT, Exit, TRUE);

  if (!found)
  {
      SetVPtr();
      found = FindAndReplace__vtl (old_symbol, new_symbol);
  }

  if (found)
      EV_CURTP->UpdateDerivedPrivacy();
  return found;
}


void EVO_Test::
FlowNodePutMid (BaseSymbol *mid, int index)
{
    for (int ii=0, num=NumAncestors(); ii < num; ii++)
    {
        BaseStatusObj *ancestor = GetAncestor(ii);
        if (ancestor && (ancestor->GetType() == EV_TESTGROUP))
        {
            EVO_SharedFlowNode *node = (EVO_SharedFlowNode *)ancestor;
            if (node->GetExecuteObj() == this) node->PutTMMid(mid, index);
        }
    }
}

void EVO_Test::
PutResultPtr(Expr *expr)
{
    if (expr)
        Result = *expr;
    else
    {
        Expr *ee = GetResultPtr();
        if (ee) delete ee;
        Result.SetNull();
    }
}

void EVO_Test::
MarkFNParamCheckDirty() const
{
    int num_anc = NumAncestors();
    for (int ii = 0; ii < num_anc; ii++) {
        BaseStatusObj *anc = GetAncestor(ii);
        if ((anc != NULL) && (anc->GetType() == EV_FLOWNODE))
            ((EVO_FlowNode *)anc) -> MarkMethodsAsDirty();
    }
}

const char* EVO_Test::
GetExprName (const char *basename, int index)
{
    static char buf[40];
    sprintf (buf, "%s%d", basename, index);
    return buf;
}

void EVO_Test::
CloneExprs (const ev_ArrayOfExpr &src, ev_ArrayOfExpr &dest, const char *basename,
            const SharedString *s1,
            const SharedString *s2,
            const SharedString *s3,
            const SharedString *s4,
            const SharedString *s5)
{
    int start = src.GetMin();
    int stop  = start + src.GetLen();
    for (int tt=start; tt < stop; tt++)
    {
        Expr *content = src.GetElement(tt);
        if (content)
        {
            const SharedString *basestr = GetSharedString(GetExprName(basename, tt));
            const SharedString *e1      = s1;
            const SharedString *e2      = s2;
            const SharedString *e3      = s3;
            const SharedString *e4      = s4;
            const SharedString *e5      = s5;

            if (e1 == NULL)      e1 = basestr;
            else if (e2 == NULL) e2 = basestr;
            else if (e3 == NULL) e3 = basestr;
            else if (e4 == NULL) e4 = basestr;
            else if (e5 == NULL) e5 = basestr;
            Expr *expr = new(BASE_SYMBOL_SHMINFO) Expr(*content, GetTestGroupExprParent(),
                                                       e1,e2,e3,e4,e5);
            expr->DoInheritanceBookeepingAfterClone(content);
            dest.InsertElement(tt, expr);
        }
    }
}

void EVO_Test::
DeleteExprs (ev_ArrayOfExpr &array)
{
    int start = array.GetMin();
    int stop  = start + array.GetLen() - 1;
    for (int ii=stop; ii >= start; ii--)
    {
        delete array.GetElement(ii);
        array.RemoveElement(ii);
        array.DeleteElement(ii);
    }
}


void EVO_Test::
DebugDumpObjects (FILE *file, unsigned int indent, const char *name, const BasePtrArray &array, int inheritType)
const
{
    fprintf (file, "%s%s:\n", EV_NS(Indent(indent)), name);

    if (inheritType > 0)
        fprintf (file, "%sInherited = %s\n", EV_NS(Indent(indent + 1)),
                 BooleanName(!IsLocal((evt_object_type)inheritType)));

    int size = array.GetSize();
    for (int ii=0; ii < size; ii++)
    {
	BaseSymbol *bb = array[ii].dref();
	if (bb) fprintf(file,"%s%s\n",EV_NS(Indent(indent+1)),EV_NS(bb->Id()));
    }
}


EVO_FlowNode *EVO_Test::GetTestGroupFlowNode() const
{
  EVO_FlowNode *flowNode = NULL;
  EVO_SharedFlowNode *sharedFlowNode = GetTestGroupSharedFlowNodeParent();
  if (sharedFlowNode != NULL)
    flowNode = sharedFlowNode->GetFirstFlowNode();

  return flowNode;
}


const BaseSymbol *EVO_Test::GetTestGroupExprParent() const
{
    EVO_SharedFlowNode *node = GetTestGroupSharedFlowNodeParent();
    if (node)
        return node;

    // this is to catch the case when expr is created with no shared flow node
    if (GetType() == EV_UTEST || GetType() == EV_CTEST)
        tr_error_handler(EVERROR, TEST_METHOD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                         "Internal Error in EVO_Test::GetTestGroupExprParent(): "
                         "SharedFlowNodeParent is not set");
    return this;
}


///////////////////////////////////////////////////////////////////////////////
//
// Test Object parent class - PRIVATE METHODS
//
///////////////////////////////////////////////////////////////////////////////

void EVO_Test::
SetAncChange__vtl(BaseStatusObj * childobj,const EVO_Status &status, EVO_StatusData *data)
{
    TR_DEBUG2(GHOST, BIT_6, FALSE,
	      "ENTER EVO_Test::SetAncChange__vtl(), this=%s status=%s", Id(), status.Print());

    // D. Snitily, LTXtr11686 - updated this code to handle both SubObjChange cases.
    // The first is when called via the EVO_NullSymbol constructor and with the
    // DeletedSubObj status. This case, which was being handled previously, replaces
    // our child object with an EV_NULL_SYMBOL as a place holder during an overlay
    // operation. The second case, which was not being handled, is called from the 
    // CheckNullReplace function with the ChangedSubObj status, and is used to replace
    // the previous EV_NULL_SYMBOL place holder with the newly created object.
    //
    // As part of these updates, I generalized part of the code that was here and moved
    // it into the function FindAndReplace so as to eliminate code duplication.
    //
    if (status.IsChangeBitSet(EVO_Status::DeletedSubObj)  ||
	status.IsChangeBitSet(EVO_Status::ChangedSubObj))
    {
      boolean found = FALSE;
      if (data != NULL  &&  data->GetType() == EVO_StatusData::SubObjChange)
      {
	EVO_SubObjChangeData *real_data	= (EVO_SubObjChangeData *)data;
	const BaseSymbol *old_symbol	= real_data->GetOldSymbol();
	const BaseSymbol *new_symbol	= real_data->GetNewSymbol();
	EV_ASSERT0(old_symbol != NULL, "NULL symbol in EVO_Test::SetAncChange");
	EV_ASSERT0(new_symbol != NULL, "NULL symbol in EVO_Test::SetAncChange");
	found = FindAndReplace(old_symbol, new_symbol);
      }
      else if (data == NULL  && status.IsChangeBitSet(EVO_Status::DeletedSubObj))
      {
	// This is the simple delete case called from the BaseSymbol::Destruct function
	// when we are not in overlay mode.
	found = FindAndReplace(childobj, NULL);
      }
      if (found)
        Notify(EV_GLOBAL_REFRESH);
    }
    // if the calling object is a mask change, search the entry objects for Pattern Sequences 
    // and mark them dirty. This case is not otherwise covered by the dirty system.
    else if (childobj->GetType() == EV_MASK) 
    {
	MarkTimingSetupDirty ();
    }
    else
    {
      // This default case was already here. This results in passing the change info
      // along to this Test object's ancestors and I don't think that makes sense.
      // But I can't be sure since I don't know how all the other EV_Status values
      // are used.
      BaseStatusObj::SetAncChange__vtl(this, status, data);
    }

    if (status.IsChangeBitSet(EVO_Status::DeletedSubObj)  ||
        status.IsChangeBitSet(EVO_Status::RenameSubObj))
    {
      LTXC::UBI::Events::SendChangedEvent(GetTestGroupSharedFlowNodeParent(), LTXC::UBI::Events::ChangeType::Children);
    }
    // This case was also already here and I left it just the way it was.
    if (status.IsChangeBitSet(EVO_Status::RenameSubObj))
    {
        TR_DEBUG0(GHOST, BIT_6, FALSE,
              "In EVO_Test::SetAncChange__vtl(): Sending Notify Event");
        EVO_TestPtr temp = *this; 	// to get rid of compiler warning message
        WN.Notify(temp, EV_RENAME);
    }
}

void EVO_Test::AddAncestor__vtl(const BaseStatusObj *anc)
{
  if (anc->GetType() == EV_CTEST)
    NumCTestAncestors++;

  BaseSymbol::AddAncestor__vtl(anc);
}

void EVO_Test::DelAncestor__vtl(const BaseStatusObj *anc)
{
  if (anc->GetType() == EV_CTEST)
    NumCTestAncestors--;

  BaseSymbol::DelAncestor__vtl(anc);
}

void EVO_Test::NotifyCTestsOfChange(WhatChanged change, int changeData, const BaseSymbol *obj,
                                    int type, int row)
{
  // CHAR UIPC change:
  // CHAR cares about block changes (insert, delete, rename)
  // This is a common point used by these events for TestGroups
  switch(change)
  {
    case BLOCK_NAME:
    case BLOCK_INSERTED:
    case BLOCK_DELETED:
      LTXC::UBI::Events::SendChangedEvent(const_cast<BaseSymbol*>(GetTestGroupExprParent()), LTXC::UBI::Events::ChangeType::Children);
    default:
      break;
  }

  if (!IsUsedInCTest())
    return;
  
  for (BSO_AncestorIterator iter(this, EV_CTEST); !iter.Done(); ++iter) {
    EVO_CTest *ctest = (EVO_CTest *)(iter.CurrentAncestor());
    if (ctest)
      ctest->TestChanged(this, change, changeData, obj, row, type);
  }
}



/* ***************************************************************************** */

void EVO_Test::
SetSectionDomainId (int32 section_domain_id)
{
    SectionDomainId = section_domain_id;
}

/* ***************************************************************************** */

void EVO_Test::
SetTestDomainId (int test_domain_id)
{
    TestDomainId = test_domain_id;
    // Update the TestAbortPattern to 1 (if valid DomainId is set), 0 (otherwise)
    SetTestAbortPattern ((test_domain_id != -1) ? 1 : 0);
}

/* ***************************************************************************** */

int EVO_Test::
GetSectionDomainId () const
{
    return SectionDomainId;
}

/* ***************************************************************************** */

int EVO_Test::
GetTestDomainId () const
{
    return (TestDomainId);
}

/* ***************************************************************************** */

void EVO_Test::
SetTestAbortPattern (int abort)
{
    TestAbortPattern = abort;
}

/* ***************************************************************************** */

int EVO_Test::
GetTestAbortPattern () const
{
    return (TestAbortPattern);
}

/* ***************************************************************************** */

void EVO_Test::
SetProgramSectionId (int id)
{
    // Sets the Test Program Section Id
    ProgramSectionId = id;
}

/* ***************************************************************************** */

int EVO_Test::
GetProgramSectionId () const
{
    // Gets the Test Program Section Id
    return (ProgramSectionId);
}

/* ***************************************************************************** */

int EVO_Test::
GetBasePeriodCategoryIndex()
{
    SetVPtr ();
    return GetBasePeriodCategoryIndex__vtl();
}

/* ***************************************************************************** */

int EVO_Test::
GetBasePeriodCategoryIndex__vtl()
{
    return EV_BasePeriodSpec::GetDefaultCatIndex();
}




///////////////////////////////////////////////////////////////////////////////
//
// Test Object Context Execution Class
//      This class was originally called EVET_Context and was written for EVO_ETest
//   to provide block execution context not available via the existing API of
//   functions like Execute__vtl and ExecParamCheck_vtl.  This context is now needed
//   for the Unison UTL_UTest. So it was moved here, renamed and generalized to work
//   for both ETest and UTest on 8/19/08 in the UTL Project.
//
///////////////////////////////////////////////////////////////////////////////
#if PHASE_EXEC_LIB 
#include <UTL_UTest.h>
EVO_TestContext::EVO_TestContext (BaseSymbol *parent, int exec_block_index,
                                  evm_BaseTestMethod::TMFunction entry)
  : test(NULL)
{
    if (parent == NULL || parent->GetType() != EV_FLOWNODE) return;

    SharedMemory::lock shmLock;

    BaseSymbol *obj = ((EVO_FlowNode*)parent)->GetExecuteObj();

    if (obj != NULL && (EVT_OBJ_IS_ETEST(obj) || EVT_OBJ_IS_UTEST(obj))) {

      test = (EVO_Test *)obj;
      prev_entry = test->GetEntryPoint();
      test->SetEntryPoint (entry);
    
      if (EVT_OBJ_IS_ETEST(test)) {
        EVO_ETest *et = (EVO_ETest*)test;
        prev_exec_block_index = et->GetExecBlockIndex();
        et->SetExecBlockIndex (exec_block_index);

      }
      else if (EVT_OBJ_IS_UTEST(test)) {
        UTL_UTest *ut = (UTL_UTest*)test;
        prev_exec_block_index = ut->GetExecBlockIndex();
        ut->SetExecBlockIndex (exec_block_index);
        if (entry == evm_BaseTestMethod::EXECUTE)
        {
            prev_stage = evm_BaseTestMethod::current_stage;
            evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_UTEST_EXECUTE;
        }
      }

      if (entry == evm_BaseTestMethod::MAKE_READY) {
        prev_stage = evm_BaseTestMethod::current_stage;
        evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_POST_ON_LOAD;
      }
      //
      // hack here. This class only gets called from ghost. Ghost calling for execution of
      // a test with the STARTUP entry point means the user asked for Initialize from TestTool.
      // flag the current_stage as INITIALIZE so we know to force the execution of initialize
      if (entry == evm_BaseTestMethod::STARTUP)
      {
          prev_stage = evm_BaseTestMethod::current_stage;
          evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_INITIALIZE;
      }
    }
}

EVO_TestContext::~EVO_TestContext()
{
    if (test == NULL) return;

    SharedMemory::lock shmLock;

    if (test->GetEntryPoint() == evm_BaseTestMethod::MAKE_READY || 
        test->GetEntryPoint() == evm_BaseTestMethod::STARTUP ||
       evm_BaseTestMethod::current_stage ==  evm_BaseTestMethod::EVt_UTEST_EXECUTE)
        evm_BaseTestMethod::current_stage = prev_stage;
    test->SetEntryPoint (prev_entry);

    if (EVT_OBJ_IS_ETEST(test)) {
      EVO_ETest *et = (EVO_ETest*)test;
      et->SetExecBlockIndex (prev_exec_block_index);
    }
    else if (EVT_OBJ_IS_UTEST(test)) {
      UTL_UTest *ut = (UTL_UTest*)test;
      ut->SetExecBlockIndex (prev_exec_block_index);
    }
 }

#endif


///////////////////////////////////////////////////////////////////////////////
//
// Original Test Object - CONSTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////



 

//
// Per-column argument support for Concurrent Test
//

// These are the comment strings for the arguments
static const char *EnableComment =
"Enable (Input argument, Multiple value Boolean type):\n"
"\n"
"This is a Boolean expression, which specifies whether or not the\n"
"respective column test is to be performed.\n"
"\n"
"This is a required entry, which defaults to TRUE.\n"
"\n"
"Examples:\n"
"\n"
"TRUE\n"
"QA_flow\n";

static const char *ResultComment =
"Result (Output argument, Multiple value tm_rslt type):\n"
"\n"
"This is an output from the test method, providing the Pass/Fail\n"
"information for each test column. The following are the possible\n"
"values (of type tm_rslt) returned by this a test method:\n"
"\n"
"PASS - All the executed tests within a column\n"
"produced no fails.\n"
"FAIL - A fail was detected during test method execution.\n"
"DUT_SETUP_FAIL - A pattern used to pre-set the DUT for\n"
"testing (for example DC) failed to pass.\n"
"PARAM_FAIL - Error checking detected an invalid\n"
"(reported) condition.\n"
"SEARCH_FAIL - A parameter search failed to return a value.\n"
"TIME_OUT_FAIL - The method failed to obtain results within\n"
"the allowable time.\n"
"NO_TEST - The column was not tested.\n"
"REPAIRABLE - The method (for example, a memory test)\n"
"failed to pass the test, but can be repaired.\n"
"\n"
"Since this is an output argument, its contents can be used in\n"
"expressions, such as the Port or Global Result expressions.\n"
"For example, the syntax for a Port expression is:\n"
"\n"
"<Test_name>.<Test_title>.Result\n"
"\n"
"Examples of Port expression uses:\n"
"\n"
"Functional.Relaxed_levels.Test_result = tm_rslt:PARAM_FAIL\n";

static const char *COFComment =
"ContinueOnFail (Input argument, Multiple value Boolean type):\n"
"\n"
"This is a Boolean expression, which specifies whether or not to\n"
"continue testing additional column tests in the event the column\n"
"currently being tested returns a non-passing result.\n"
"\n"
"This is a required entry, which defaults to FALSE.\n"
"\n"
"Examples:\n"
"\n"
"TRUE\n"
"Debug_flow\n";


static const char *ESSComment =
"ExecuteSitesSerially (Input argument, Single value Boolean type):\n"
"\n"
"This is a Boolean expression, which specifies whether or not\n"
"the test column execution is to be performed serially per active\n"
"site or in multisite (the default).\n"
"\n"
"Examples:\n"
"\n"
"TRUE\n"
"FALSE\n";

 

#ifdef PHASE_EXEC_LIB

/* ***************************************************************************** */

void ev_BlockExecInfo::Reset() 
{
    BlockIndex = 0;
    PhaseNumber = 0;
    FirstBlock = FALSE;
    LastBlock = FALSE;
    ForceReset = FALSE;
}


#endif

//------------------------------------------------------------------------------
UTL_BreakpointSet* EVO_Test::GetTestBreakpointSet()
{
    return TestBPSet.dref();
}

//------------------------------------------------------------------------------
UTL_BreakpointList EVO_Test::GetBreakpointList()
{
    UTL_BreakpointList bplist;
    UTL_BreakpointSet* bpset = GetTestBreakpointSet(); 
    if (bpset != NULL) {
	bplist = bpset->GetList(UTL_BPL_Used);
    }
    return bplist;
}

//------------------------------------------------------------------------------
bool EVO_Test::SetBreakpointList( const UTL_BreakpointList &blist)
{
    //Take the given list and set the breakpoints according to the list if the breakpoints exist.
    UTL_BreakpointSet* bpset = GetTestBreakpointSet();
    if (bpset != NULL) {
	bpset->SetFromBreakpointList(blist);
	NotifyCTestsOfChange(BREAKPOINTS_CHANGED);
	return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool EVO_Test::AddNewBreakpoint(const char *name)
{
    UTL_BreakpointSet* bpset = GetTestBreakpointSet();
    if (bpset != NULL) {
	bpset->AddNewBreakpoint(name, true);
	NotifyCTestsOfChange(BREAKPOINTS_CHANGED);
	return true;
    }
    return false;
}

//------------------------------------------------------------------------------
const char* EVO_Test::GetBreakpointState()
{
    UTL_BreakpointSet* bpset = GetTestBreakpointSet();
    if (bpset != NULL) {
	const char* bpstring = bpset->GetToolString();
	return bpstring;
    }
    return "";
}

//------------------------------------------------------------------------------
 bool EVO_Test::UpdateTestBreakpointSet(const UTL_BreakpointSet &bpset)
{
    bool result = false;
    UTL_BreakpointSet* test_bpset = GetTestBreakpointSet();
    if (test_bpset != NULL) {
	test_bpset->AddBreakpointSet(bpset);
	result = true;
    }

    if (EV_UTEST == GetType()) 
	NotifyCTestsOfChange(BREAKPOINTS_CHANGED);

    return result;
}

stgcore::Privacy EVO_Test::GetDerivedPrivacy__vtl() const
{
    const BaseSymbol* testGroup = GetTestGroupExprParent();
    if (testGroup)
        return testGroup->GetDerivedPrivacy();
    else
    {
        return stgcore::Privacy::Private; // shouldn't happen, but error on side of caution
        std::cout << "I should not have hit this!!!" << std::endl;
    }
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
