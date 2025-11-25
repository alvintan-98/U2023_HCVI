////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      EVO_ETest.cxx
// Created:     2 09, 2001
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/09/01       Initial implementation by jhj
//              05/01/02  JT.  Redefinition of limit structure
//              04/23/07  GLM  Added external ProfilerTimers
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <alloca.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <TestProg.hxx>
#include <GhostExec.hxx>
#include <EVRegExpr.hxx>
#include <RunTimeData.hxx>
#include <dll_method.hxx>
#include <Profiler/Region_Timer.hxx>
#include <include/strlib_subs.h>

#include <contextStack.hxx>
#include "cosmlib/numeric/Random.h"


// CONSTANT DECLARATION ********************************************************

#define EVET_INDEX_EXPR    "Index"

#define EVET_VISIBLE_EXPR "ArgVisible"
#define EVET_NULL_BLOCK_NAME "__EV_Block_"
#define EVET_NULL_TAG_NAME "__EV_Tag_"

#define EVET_CONDITION (EVM_DEBUG | EVM_CHAR | \
                        EVM_USR_DEF0 | EVM_USR_DEF1 | \
                        EVM_USR_DEF2 | EVM_USR_DEF3 | \
                        EVM_USR_DEF4 | EVM_USR_DEF5 | \
                        EVM_USR_DEF6 | EVM_USR_DEF7 )

// MACRO DECLARATION ***********************************************************

#define CHECK_SHM_SEM tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__)
#define VALIDATE_ARG(ARG) ValidateArg(ARG, __FILE__, __LINE__)
#define VALIDATE_ARRAY_ARG(ARG, INDEX) ValidateArg(ARG, INDEX, __FILE__, __LINE__)
#define MAKESTR(STR) ((STR) ? (STR) : "") 

#define DEFAULT_EXPR(EE) ((EE).SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE|SYSTEM_DEFAULTED_VALUE)))

#define FAILING_RESULT_MIN 100
#define FAILING_RESULT_MAX 0x7fffffff
#define FAILING_RESULT(VAL) ((VAL) >= FAILING_RESULT_MIN)

#define ARG2EXPR(ARG)   ((Expr *)Args[ARG].dref())
#define ARG2OBJ(ARG)    ((BaseSymbol *)Args[ARG].dref())
#define ARG2STRUCT(ARG) ((EV_TAMidParam *)Args[ARG].dref())

#define STACK_ALLOC(TYPE, NUM) (TYPE*)alloca(sizeof(TYPE)*(NUM))
#define GetArgStructListFromStack(NUM) GetArgStructList(STACK_ALLOC(EV_TAMidParam*, NUM))

#if PHASE_EXEC_LIB

static const tm_rslt fail_results[] = 
{
    FAIL,
    DUT_SETUP_FAIL,
    PARAM_FAIL,
    SEARCH_FAIL,
    TIME_OUT_FAIL,
    REPAIRABLE
};
static const int num_fail_results = sizeof(fail_results)/sizeof(fail_results[0]);

#define RANDOM_PASS(VALUE, PER) (((VALUE) < (PER)) ? PASS : fail_results[(VALUE) % num_fail_results])

#endif

// CLASS IMPLEMENTATION ********************************************************

///////////////////////////////////////////////////////////////////////////////
//
// Class for temporarily storing method data during resync
// (copied and modified from TempArgs_c in Test.cxx)
//
///////////////////////////////////////////////////////////////////////////////

class EVET_ArgCache
{
  public:

    EVET_ArgCache();
    ~EVET_ArgCache();

    void PutArgName (const char *name)
        { ArgName = name ? strdup(name) : NULL; }
    void PutArgStatus (unsigned32 status)
        { ArgStatus = status; }
    void PutArgLen (int len);
    void PutArgValue (int index, const char *value)
        { if (value) Value[index] = (void *)strdup(value); }
    void PutArgValue (int index, BaseSymbol *value)
        { if (value) Value[index] = (void *)strdup(value->GetFullName()); }
    void PutArgValue (int index, EV_TAMidParam *value);
    void PutArgTag (int index, const char *tag)
        { if (tag) ArgTag[index] = strdup(tag); }

    const char* GetArgName() const { return ArgName; }
    unsigned32 GetArgStatus() const { return ArgStatus; }
    int GetArgLen() const { return ArgLen; }
    void* GetArgValue (int index) const
        { return (((index >= 0) && (index < ArgLen)) ? Value[index] : NULL); }
    const char* GetArgTag (int index) const
        { return (((index >= 0) && (index < ArgLen)) ? ArgTag[index] : NULL); }

  private:
    char *ArgName;
    unsigned32 ArgStatus;
    int ArgLen;
    void **Value;
    char **ArgTag;
};

EVET_ArgCache::EVET_ArgCache()
  : ArgName (NULL),
    ArgStatus (0),
    ArgLen (0),
    Value (NULL),
    ArgTag (NULL)
{} // EVET_ArgCache::EVET_ArgCache */

EVET_ArgCache::~EVET_ArgCache()
{
    if (ArgName) free (ArgName);

    for (int ii=0; ii < ArgLen; ii++)
    {
        if (Value[ii])
        {
            if (EVO_Test::IsBitSet(ArgStatus, EVM_IS_STRUCT))
                ((EV_TAMidParam *)Value[ii])->Destruct();
            else
                free (Value[ii]);
        }

        if (ArgTag[ii]) free (ArgTag[ii]);
    }

    delete[] Value;
    delete[] ArgTag;

} // EVET_ArgCache::~EVET_ArgCache */

void EVET_ArgCache::PutArgLen (int len)
{
    ArgLen = len;
    Value  = new void* [ArgLen];
    ArgTag = new char* [ArgLen];
    for (int ii=0; ii < ArgLen; ii++)
    {
        Value[ii]  = NULL;
        ArgTag[ii] = NULL;
    }

} // EVET_ArgCache::PutArgLen */

void EVET_ArgCache::PutArgValue (int index, EV_TAMidParam *value)
{
    switch (value->get_test_type())
    {
      case EV_TAMidParam::PARAMETRIC_TEST :
        Value[index] = (void *)new (BASE_SHMINFO) EV_ParamTest (*(EV_ParamTest*)value);
        break;

      case EV_TAMidParam::FUNCTIONAL_TEST :
        Value[index] = (void *)new (BASE_SHMINFO) EV_FuncTest (*(EV_FuncTest*)value);
        break;

      default :
        EV_ASSERT0 (0, "EVET_ArgCache::PutArgValue: arg has invalid structure type");
    }

} // EVET_ArgCache::PutArgValue */


#if PHASE_EXEC_LIB 

///////////////////////////////////////////////////////////////////////////////
//
// Looping Class
//
///////////////////////////////////////////////////////////////////////////////

class EVET_Loop
{
  public:

    EVET_Loop (const boolean *looping, Expr *max_loops, Expr *loop);
    ~EVET_Loop() {}

    void Start();
    int Continue();
    void Done (int done = TRUE);

    int GetCurrentLoop() const { return CurrentLoop; }

  private:

    const boolean *Looping;
    Expr *MaxLoops;
    Expr *Loop;
    int MaxLoopsVal;
    int Enable;
    int CurrentLoop;
};


EVET_Loop::EVET_Loop (const boolean *looping, Expr *max_loops, Expr *loop)
  : Looping(looping),
    MaxLoops(max_loops),
    Loop(loop)
{} // EVET_Loop::EVET_Loop */

void EVET_Loop::Start()
{
    // we will assume all pointers are valid for the sake of speed,
    // as it's designed to work this way
    CurrentLoop = 0;
    Enable = *Looping;
    if (Enable) MaxLoopsVal = MaxLoops->GetIntValue();

} // EVET_Loop::Start */

int EVET_Loop::Continue()
{
    if (Enable)
    {
        CurrentLoop++;
        Enable = *Looping && (CurrentLoop < MaxLoopsVal) && Loop->GetIntValue();
    }
    return Enable;

} // EVET_Loop::Continue */

void EVET_Loop::Done (int done)
{
    if (Enable) Enable = !done;

} // EVET_Loop::Done */


///////////////////////////////////////////////////////////////////////////////
//
// Timer Class
//
///////////////////////////////////////////////////////////////////////////////

class EVET_Timers
{
  public:

    EVET_Timers (boolean timing, ev_FlowTimers& timers)
      : Timers(NULL)
        {
            if (timing)
            {
                Timers = &timers;
                eVt_timestamp start_time = Timers->GetCumulativeTimer().synchro_stop();
                Timers->StartTimers (start_time);
            }
        }

    ~EVET_Timers()
        {
            if (Timers) Timers->StopTimers();
        }

  private:

    ev_FlowTimers *Timers;
};

#endif


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Blocks - CONSTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////

EVET_Block::EVET_Block (EVO_ETest *parent)
  : Parent (*parent),
    Title(),
    Index (*parent, &Title, parent->GetSharedString(EVET_INDEX_EXPR)),
    Enable (*parent, &Title, parent->GetSharedString(EVET_ENABLE_EXPR)),
    Char(),
    Entry (BASE_SHARED_SHMINFO),
    Exit (BASE_SHARED_SHMINFO),
    EntryExpr (0, 0, EXPR_ANY, parent, __FILE__, __LINE__),
    ExitExpr (0, 0, EXPR_ANY, parent, __FILE__, __LINE__),
    Method(),
    ArgNames (BASE_SHARED_SHMINFO),
    ArgStatus (BASE_SHARED_SHMINFO),
    ArgVisible (0, 0, EXPR_BOOLEAN, parent, __FILE__, __LINE__),
    Args (BASE_SHARED_SHMINFO),
    ArgTags (BASE_SHARED_SHMINFO),
    ArgErrors (BASE_SHARED_SHMINFO),
    SimValue(),
    Value(),
    Result (*parent, &Title, parent->GetSharedString(EVT_RESULT_EXPR)),
    ContinueOnFail (*parent, &Title, parent->GetSharedString(EVET_CONTINUE_EXPR)),
    MaxLoops (*parent, &Title, parent->GetSharedString(EVET_MAX_LOOPS_EXPR)),
    Loop (*parent, &Title, parent->GetSharedString(EVET_LOOP_EXPR)),
    BlockTimers (parent, &Title),
    Count (0),
    BlockStatus (0),
    Internal (0)
{
    //
    // initialize expression attributes
    //

    EVO_Test::SetExprAttributes (Index, EXPR_INTEGER);
    Index.SetJamOnly();
    EVO_Test::SetExprAttributes (Enable, EXPR_BOOLEAN);
    EVO_Test::SetExprAttributes (Result, EXPR_ENUM, EVT_RESULT_DEFAULT_TYPE);
    EVO_Test::SetExprAttributes (ContinueOnFail, EXPR_BOOLEAN);
    EVO_Test::SetExprAttributes (MaxLoops, EXPR_INTEGER);
    EVO_Test::SetExprAttributes (Loop, EXPR_BOOLEAN);
    Result.SetAlias (&Title);

    // make sure empty expressions have defaults
    CheckDefaults();

} // EVET_Block::EVET_Block */

EVET_Block::EVET_Block (const EVET_Block &block, EVO_ETest *parent)
  : Parent (*parent),
    Title(),
    Index (block.Index, *parent, &Title, parent->GetSharedString(EVET_INDEX_EXPR)),
    Enable (block.Enable, *parent, &Title, parent->GetSharedString(EVET_ENABLE_EXPR)),
    Char (block.Char),
    Entry (BASE_SHARED_SHMINFO, block.Entry, parent),
    Exit (BASE_SHARED_SHMINFO, block.Exit, parent),
    EntryExpr (0, 0, EXPR_ANY, parent, __FILE__, __LINE__),
    ExitExpr (0, 0, EXPR_ANY, parent, __FILE__, __LINE__),
    Method (),
    ArgNames (BASE_SHARED_SHMINFO),
    ArgStatus (BASE_SHARED_SHMINFO),
    ArgVisible (0, 0, EXPR_BOOLEAN, parent, __FILE__, __LINE__),
    Args (BASE_SHARED_SHMINFO),
    ArgTags (BASE_SHARED_SHMINFO),
    ArgErrors (BASE_SHARED_SHMINFO),
    SimValue(),
    Value(),
    Result (block.Result, *parent, &Title, parent->GetSharedString(EVT_RESULT_EXPR)),
    ContinueOnFail (block.ContinueOnFail, *parent, &Title,
                    parent->GetSharedString(EVET_CONTINUE_EXPR)),
    MaxLoops (block.MaxLoops, *parent, &Title, parent->GetSharedString(EVET_MAX_LOOPS_EXPR)),
    Loop (block.Loop, *parent, &Title, parent->GetSharedString(EVET_LOOP_EXPR)),
    BlockTimers (parent, &Title),
    Count (0),
    BlockStatus (0),
    Internal (block.Internal)
{
    Index.Jam (TR_NO_INT);
    Index.UnJam();
    SetTitle (block.GetTitle());
    Result.SetAlias (&Title);

    //
    // make copies of all the anonymous objects
    //

    BaseSymbol *obj;
    int ii, jj, size;

    obj = GetCharObj();
    if (obj && (obj->GetName() == NULL)) PutCharObj (parent->CloneObject(obj));

    for (ii=0, size=GetNumEntryObjs(); ii < size; ii++)
    {
        obj = GetEntryObj (ii);
        if (obj && (obj->GetName() == NULL))
            PutEntryObj (parent->CloneObject(obj), ii);
    }

    for (ii=0, size=GetNumExitObjs(); ii < size; ii++)
    {
        obj = GetExitObj (ii);
        if (obj && (obj->GetName() == NULL))
            PutExitObj (parent->CloneObject(obj), ii);
    }

    parent->CloneExprs (block.EntryExpr, EntryExpr, EVET_ENTRY_EXPR, &Title);
    parent->CloneExprs (block.ExitExpr, ExitExpr, EVET_EXIT_EXPR, &Title);

    //
    // copy the method and its arguments
    //
    PutMid (block.GetMid());
    size = GetNumArgs();
    for (ii=0; ii < size; ii++)
    {
        // argument is an array
        if (IsArrayArg(ii))
        {
            int len = block.GetArrayArgLen(ii);
            int new_len = GetArrayArgLen(ii);
            while (len > new_len) AllocArrayArgElem (ii, new_len++);

            // expression array
            if (IsExprArg(ii))
            {
                ev_ArrayOfExpr *from_array = block.GetArgExprArray(ii);
                ev_ArrayOfExpr *to_array   = GetArgExprArray(ii);

                for (jj=0; jj < len; jj++)
                    *to_array->GetElement(jj) = *from_array->GetElement(jj);
            }

            // structure array
            else if (IsStructArg(ii))
            {
                for (jj=0; jj < len; jj++)
                    CopyArgStruct (block.GetArrayArgStruct(ii, jj), ii, jj);
            }

            // object array
            else
            {
                for (jj=0; jj < len; jj++)
                {
                    obj = block.GetArrayArgObj(ii, jj);
                    if (obj)
                    {
                        if (obj->GetName())
                            PutArrayArgObj (ii, jj, obj);
                        else
                            PutArrayArgObj (ii, jj, parent->CloneObject(obj));
                    }
                }
            }

            // copy the array tags
            for (jj=0; jj < len; jj++)
            {
                if (((EVET_Block &)block).GetArrayArgSharedTag(ii, jj))
                    SetArrayArgTag (ii, jj, block.GetArrayArgTag(ii, jj));
            }
        }

        // argument is not an array
        else
        {
            // expression
            if (IsExprArg(ii))
            {
                *ARG2EXPR(ii) = *block.GetArgExpr(ii);
            }

            // structure
            else if (IsStructArg(ii))
            {
                CopyArgStruct (block.GetArgStruct(ii), ii);
            }

            // object
            else
            {
                obj = block.GetArgObj(ii);
                if (obj)
                {
                    if (obj->GetName()) PutArgObj (ii, obj);
                    else                PutArgObj (ii, parent->CloneObject(obj));
                }
            }
        }
    }
    // end for

    // update SimValue, Value, and Result (PutMid cleared them)
    SetSimValueExpr (block.GetSimValueStr(ev_ShowExpr));
    SetValueExpr (block.GetValueStr(ev_ShowExpr));
    SetResultExpr (block.GetResultStr(ev_ShowExpr));

    // make sure empty expressions have defaults
    CheckDefaults();

} // EVET_Block::EVET_Block */


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Blocks - DESTRUCTOR
//
///////////////////////////////////////////////////////////////////////////////

EVET_Block::~EVET_Block()
{
    int ii;

    Title.Zap();
    DeleteCharObj();
    for (ii=GetNumEntryObjs()-1; ii >= 0; ii--) DeleteEntryObj (ii);
    for (ii=GetNumExitObjs()-1;  ii >= 0; ii--) DeleteExitObj (ii);
    Parent->DeleteExprs (EntryExpr);
    Parent->DeleteExprs (ExitExpr);
    DeleteMid (FALSE);
    Count = 0;
    Parent.SetNull(); // must be last - still used by other delete routines

} // EVET_Block::~EVET_Block */


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Blocks - PUBLIC METHODS
//
///////////////////////////////////////////////////////////////////////////////

EVO_ETest* EVET_Block::GetParent () const
{
    return Parent.dref();
} // EVET_Block::GetParent */

void EVET_Block::SetTitle (const char *title)
{
    if (!IsRegExpr(title, "Block")) return;

    if (title && *title)
    {
        EVET_Block *block = Parent->GetBlock(title);
        if (block && block != this)
        {
            char buf[1024];
            sprintf (buf, "Another block is already using the name '%s'", title);
            tr_error_handler (ERR_ADVISORY, TEST_TOOL, ERR_TR, "ERROR_1_STR",
                              0, __FILE__, __LINE__, buf);
            title = GetTitle();  // revert to current title, autocalc if necessary
        }
    }

    char null_title[80];

    intptr_t index = Index.IsStatusFlagSet(JAMMED) ?
            GetIndex() :
            reinterpret_cast<intptr_t>(GetIndexExpr()); // guarantees temporary uniqueness
    if ((title == NULL) || (title[0] == 0))
    {
        sprintf (null_title, "%s%tu", EVET_NULL_BLOCK_NAME, index);
        title = null_title;
    }

    Title.SetString (title, BASE_SHARED_SHMINFO);

    Parent->NotifyCTestsOfChange(EVO_Test::BLOCK_NAME, index);

} // EVET_Block::SetTitle */

const char* EVET_Block::GetFullTitle() const
{
    const char *str = Title.GetString();
    return MAKESTR(str);

} // EVET_Block::GetFullTitle */

const char* EVET_Block::GetTitle() const
{
    const char *str = GetFullTitle();
    return (strstr(str, EVET_NULL_BLOCK_NAME) == str) ? "" : str;

} // EVET_Block::GetTitle */

ev_SiteInfo EVET_Block::GetEnable (const ev_SiteInfo& active_sites) const
{
    ev_SiteInfo sites; // defaults to no sites

    int exec_block = Parent->ExecBlockIndex;
    if (exec_block >= 0) // user requested specific block, return all sites or none
        return (GetIndex() == exec_block) ? active_sites : sites;

    // not necessary, but faster for common case
    if (Enable.IsStatusFlagSet(MULTI_VALUED))
    {
        ev_SiteIterator Iter(active_sites);
        for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next())
        {
            if (Enable.GetIntValue(site)) sites.AddSite(site);
        }
    }
    else if (Enable.GetIntValue())
        sites = active_sites;

    return sites;

} // EVET_Block::GetEnable */


boolean EVET_Block::PutCharObj (BaseSymbol *obj)
{
    if (obj == NULL) return FALSE;

    EV_ASSERT2 (obj->GetType() == GetCharObjType(),
                "EVET_Block::PutCharObj: obj (%s) is not type %s",
                obj->Id(), ev_GetTypeStr(GetCharObjType()));

    if (obj != GetCharObj())
    {
        DeleteCharObj();
        Char = *obj;
        obj->AddAncestor (GetParent());
    }

    return TRUE;

} // EVET_Block::PutCharObj */

void EVET_Block::DeleteCharObj()
{
    Parent->DeleteObject(GetCharObj());
    Char.SetNull();

} // EVET_Block::DeleteCharObj */

const char* EVET_Block::GetCharObjName() const
{
    BaseSymbol *obj = GetCharObj();
    const char *str = obj ? obj->GetName() : NULL;
    return MAKESTR(str);

} // EVET_Block::GetCharObjName */


void EVET_Block::SetResultExpr (const char *str)
{
    Result.Change(MAKESTR(str));

    if (EVO_Test::IsTmRslt(Value))
        EVO_ETest::CheckDefault (Result, EVET_RESULT_MID_DEFAULT_VALUE, FALSE);
    else
        EVO_ETest::CheckDefault (Result, EVT_RESULT_DEFAULT_VALUE, FALSE);

} // EVET_Block::SetResultExpr */

boolean EVET_Block::PutMid (const char *name)
{
    if ((name == NULL) || (*name == '\0'))
    {
        DeleteMid();
        return TRUE;
    }

    const char *nameptr = leafname((NC_TEXT)name);
    ev_type type = GetMidType();
    BaseSymbol *mid = TR_FindSymbol (nameptr, type);
    if (mid == NULL)
    {
        char buf[256];
        sprintf (buf, "%s.tm", nameptr);
        mid = TR_FindSymbol (buf, type);
        if (mid == NULL)
        {
            BaseSharedString  *mid_name = new(BASE_SHARED_SHMINFO) BaseSharedString(name);
            EV_Command (EXEC_BUILD_CADENCE_MID, mid_name, 0, type, 0, 0, TRUE);
            mid = TR_FindSymbol (nameptr, type);
            if (mid == NULL) mid = TR_FindSymbol (buf, type);
        }
    }

    boolean success = PutMid(mid);
    if (success) Parent->ObjectChanged();
    return success;

} // EVET_Block::PutMid */

boolean EVET_Block::PutMid (BaseSymbol *mid)
{
    if (mid == NULL) return FALSE;
    if (mid == GetMid()) return TRUE;

    EV_ASSERT2 (mid->GetType() == GetMidType(),
                "EVET_Block::PutMid: mid (%s) is not type %s",
                mid->Id(), ev_GetTypeStr(GetMidType()));

    EVO_TMMid *mm = (EVO_TMMid *)mid;
    if (
        !EVO_ETest::AllowCxxMethods(mm))
    {
        char buf[1024];
        sprintf (buf, "This test object cannot execute the C++ test method '%s'",
                 mm->GetName());
        tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR",
                          0, __FILE__, __LINE__, buf);
        return FALSE;
    }

    // Block miscellaneous queued events during the operation.
    // A notification will be sent when it's done.
    BlockObjQueuedEvents block_queue(GetParent());

    //
    // update method pointer and its return value
    //
    DeleteMid (FALSE);
    Method = *mm;
    mm->AddAncestor (GetParent());
    SyncFlowNodeToMid();
    PutValueExpr();
    if (Result.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)) ClearResultExpr();

    //
    // update method arguments
    //
    int size = mm->GetNumOfArgs();
    for (int ii=0; ii < size; ii++)
    {
        //
        // store the argument name and status
        //
        ArgNames[ii].SetString (mm->GetArgName(ii), BASE_SHARED_SHMINFO);
        ArgStatus[ii] = mm->GetStatus(ii);
        ArgVisible.InsertElement (ii, NULL);

        //
        // store the actual arguments
        //

        // argument is an array
        if (IsArrayArg(ii))
        {
            int len = mm->GetArgLength(ii);

            // expression array
            if (IsExprArg(ii))
            {
                ExprType etype = mm->GetArgType(ii);
                ExprFundementalType type = etype.GetType();
                const char *unit = mm->GetArgUnit(ii);

                if (FundementalTypeHasUnits(type) && unit && *unit)
                    etype.SetType(unit);

                ev_ArrayOfExpr *array = new(BASE_SHARED_SHMINFO)
                    ev_ArrayOfExpr(0, len, etype, GetParent(),
                                   __FILE__, __LINE__);

                for (int jj=0; jj < len; jj++)
                    array->SetElement (jj, AllocArgExpr(ii, jj));

                Args[ii] = *array;
            }

            // structure array
            else if (IsStructArg(ii))
            {
                ExprFundementalType type = mm->GetArgType(ii).GetType();
                EV_TAMidParam::type_enum str_type; 
                switch (type)
                {
                  case EXPR_PARAMETRIC_TEST :
                    str_type = EV_TAMidParam::PARAMETRIC_TEST;
                    break;
                  case EXPR_FUNCTIONAL_TEST :
                    str_type = EV_TAMidParam::FUNCTIONAL_TEST;
                    break;
                  default :
                    EV_ASSERT1 (0,
                                "EVET_Block::PutMid: arg %d has invalid structure type",
                                ii);
                }

                ev_ArrayOfTAMidParam *array = new(BASE_SHARED_SHMINFO)
                    ev_ArrayOfTAMidParam (str_type, 0, len);

                for (int jj=0; jj < len; jj++)
                    array->SetElement( jj, AllocArgStruct( ii, jj ));

                Args[ii] = *array;
            }

            // object array
            else
            {
                Args[ii] = *new(BASE_SHARED_SHMINFO) ev_ArrayOfSymbols(0, len);
            }

            // initialize the array tags
            RecalcArrayArgTags (ii);
        }

        // argument is not an array
        else
        {
            if (IsExprArg(ii))        Args[ii] = *AllocArgExpr(ii);
            else if (IsStructArg(ii)) Args[ii] = *AllocArgStruct(ii);
            else                      Args[ii].SetNull();
        }
    }
    // end for

    return TRUE;

} // EVET_Block::PutMid */

void EVET_Block::DeleteMid (boolean notify)
{
    EVO_TMMid *mid = GetMid();
    if (mid == NULL) return;

    // Block miscellaneous queued events during the deletion.
    // A notification will be sent when it's done.
    BlockObjQueuedEvents block_queue(GetParent());

    //
    // delete the visibility expressions
    //
    Parent->DeleteExprs (ArgVisible);

    //
    // clear the arguments
    //
    ClearArgErrors();
    int size = GetNumArgs();
    for (int ii=0; ii < size; ii++)
    {
        //
        // delete the actual arguments
        //

        // argument is an array
        if (IsArrayArg(ii))
        {
            for (int jj=GetArrayArgLen(ii)-1; jj >= 0; jj--)
                DeleteArrayArgElem (ii, jj, FALSE);

            if (IsExprArg(ii))        delete GetArgExprArray(ii);
            else if (IsStructArg(ii)) delete GetArgStructArray(ii);
            else                      delete GetArgObjArray(ii);
        }

        // argument is not an array
        else
        {
            if (IsExprArg(ii))        delete ARG2EXPR(ii);
            else if (IsStructArg(ii)) ARG2STRUCT(ii)->Destruct();
            else                      DeleteArgObj(ii);
        }

        //
        // clear the argument name
        //
        ArgNames[ii].Zap();

        //
        // clear the argument tag array
        //
        ArgTags[ii].Zap();
        ArgTags.Squeeze (ii);

        //
        // clear the argument error array
        //
        ArgErrors[ii].Zap();
        ArgErrors.Squeeze (ii);
    }
    // end for

    ArgNames.Zap();
    ArgStatus.Zap();
    Args.Zap();

    //
    // clear the method pointer and its return value
    //
    mid->DelAncestor (GetParent());
    Method.SetNull();
    SyncFlowNodeToMid();
    DeleteValueExpr();
    if (Result.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)) ClearResultExpr();
    Parent->ObjectChanged (notify);

} // EVET_Block::DeleteMid */

const char* EVET_Block::GetMidName (boolean full_name) const
{
    EVO_TMMid *mid = GetMid();
    EV_String str( mid ? mid->GetName() : NULL );
    if (str.hasString())
    {
       int tm = str.locate( '.', 0, 1 );
       if(( tm >= 0 ) && str.found( ".tm", tm )) str.replace( tm, '\0' );

    }
    return EV_Buffer::Submit(str);

} // EVET_Block::GetMidName */


void EVET_Block::SetSimValueExpr (const char *str)
{
    Expr *expr = GetSimValueExpr();
    if (expr)
    {
        expr->Change(MAKESTR(str));
        if (EVO_Test::IsTmRslt(expr))
            EVO_ETest::CheckDefault (*expr, EVET_SIM_VALUE_TM_DEFAULT);
        else
            EVO_ETest::CheckDefault (*expr, EVET_SIM_VALUE_DEFAULT);
    }

} // EVET_Block::SetSimValueExpr */

const char* EVET_Block::GetSimValueStr (ev_ExprDisplayMode dm) const
{
    Expr *expr = GetSimValueExpr();
    return expr ? expr->DisplayCell(dm) : "";

} // EVET_Block::GetSimValueStr */


void EVET_Block::SetValueExpr (const char *str)
{
    Expr *expr = GetValueExpr();
    if (expr)
    {
        expr->Change(MAKESTR(str));
        EVO_ETest::CheckDefault (*expr, EVET_VALUE_DEFAULT, FALSE);
    }

} // EVET_Block::SetValueExpr */

const char* EVET_Block::GetValueStr (ev_ExprDisplayMode dm) const
{
    const Expr *expr = GetValueExpr();
    return expr ? expr->DisplayCell(dm) : "";

} // EVET_Block::GetValueStr */


int EVET_Block::GetNumArgs() const
{
    return ArgNames.LargestDefined()+1;

} // EVET_Block::GetNumArgs */


const char* EVET_Block::GetArgName (int arg) const
{
    VALIDATE_ARG (arg);
    return ArgNames[arg].GetString();

} // EVET_Block::GetArgName */

const char* EVET_Block::GetArgError (int arg, int index) const
{
    if (!HasArgErrors()) return NULL;

    if (IsArrayArg(arg))
    {
        VALIDATE_ARRAY_ARG (arg, index);
        return ArgErrors[arg][index].dref();
    }

    return ArgErrors[arg][0].dref();

} // EVET_Block::GetArgError */


boolean EVET_Block::IsArg (int arg, unsigned32 status) const
{
    VALIDATE_ARG (arg);
    return ((ArgStatus[arg] & status) != 0);

} // EVET_Block::IsArg */


void EVET_Block::SetArgExpr (int arg, const char *str)
{
    Expr *expr = GetArgExpr(arg);
    EV_ASSERT2 (expr != NULL,
                "EVET_Block::SetArgExpr: arg %d (status = %#lx) is not an expression",
                arg, ArgStatus[arg]);

    expr->Change(MAKESTR(str));
    CheckArgDefault (arg, expr);

} // EVET_Block::SetArgExpr */

Expr* EVET_Block::GetArgExpr (int arg) const
{
    return (IsExprArg(arg) && !IsArrayArg(arg)) ? ARG2EXPR(arg) : NULL;

} // EVET_Block::GetArgExpr */

const char* EVET_Block::GetArgExprStr (int arg, ev_ExprDisplayMode dm) const
{
    Expr *expr = GetArgExpr(arg);
    return expr ? expr->DisplayCell(dm) : NULL;

} // EVET_Block::GetArgExprStr */


EV_TAMidParam* EVET_Block::GetArgStruct (int arg) const
{
    return (IsStructArg(arg) && !IsArrayArg(arg)) ? ARG2STRUCT(arg) : NULL;

} // EVET_Block::GetArgStruct */


boolean EVET_Block::PutArgObj (int arg, BaseSymbol *obj)
{
    ev_type obj_type = GetArgObjType(arg);
    EV_ASSERT2 (obj_type != EV_NOTHING,
                "EVET_Block::PutArgObj: arg %d (status = %#lx) is not an object",
                arg, ArgStatus[arg]);

    if (obj == NULL) return FALSE;

    EV_ASSERT2 (obj->GetType() == obj_type,
                "EVET_Block::PutArgObj: obj (%s) is not type %s",
                obj->Id(), ev_GetTypeStr(obj_type));

    if (obj != ARG2OBJ(arg))
    {
        DeleteArgObj (arg);
        Args[arg] = *obj;
        obj->AddAncestor (GetParent());
    }

    return TRUE;

} // EVET_Block::PutArgObj */

void EVET_Block::DeleteArgObj (int arg)
{
    EV_ASSERT2 (IsObjArg(arg) && !IsArrayArg(arg),
                "EVET_Block::DeleteArgObj: arg %d (status = %#lx) is not an object",
                arg, ArgStatus[arg]);

    BaseSymbol *obj = ARG2OBJ(arg);
    if (obj)
    {
        Parent->DeleteObject (obj);
        Args.Zap (arg);
    }

} // EVET_Block::DeleteArgObj */

const char* EVET_Block::GetArgObjName (int arg) const
{
    if (!IsObjArg(arg) || IsArrayArg(arg)) return NULL;

    BaseSymbol *obj = ARG2OBJ(arg);
    const char *str = obj ? obj->GetName() : NULL;
    return MAKESTR(str);

} // EVET_Block::GetArgObjName */

ev_type EVET_Block::GetArgObjType (int arg) const
{
    return (IsObjArg(arg) && !IsArrayArg(arg)) ?
        GetMid()->GetObjType(arg) : EV_NOTHING;

} // EVET_Block::GetArgObjType */

BaseSymbol* EVET_Block::GetArgObj (int arg) const
{
    return (IsObjArg(arg) && !IsArrayArg(arg)) ? ARG2OBJ(arg) : NULL;

} // EVET_Block::GetArgObj */


int EVET_Block::GetArrayArgLen (int arg) const
{
    int len = -1;

    if (IsArrayArg(arg))
    {
        if (IsExprArg(arg))        len = GetArgExprArray(arg)->GetLen();
        else if (IsStructArg(arg)) len = GetArgStructArray(arg)->GetLen();
        else                       len = GetArgObjArray(arg)->GetLen();
    }

    return len;

} // EVET_Block::GetArrayArgLen */

void EVET_Block::InsertArrayArgElem (int arg, int index)
{
    VALIDATE_ARRAY_ARG (arg, index);
    AllocArrayArgElem (arg, index);
    Parent->ObjectChanged();

} // EVET_Block::InsertArrayArgElem */

void EVET_Block::DeleteArrayArgElem (int arg, int index, boolean notify)
{
    VALIDATE_ARRAY_ARG (arg, index);

    // Block miscellaneous queued events during the deletion.
    // A notification will be sent when it's done.
    BlockObjQueuedEvents block_queue(GetParent());

    if (IsExprArg(arg))
    {
        delete GetArrayArgExpr(arg, index);
        ev_ArrayOfExpr *array = GetArgExprArray(arg);
        array->RemoveElement (index);
        array->DeleteElement (index);
    }
    else if (IsStructArg(arg))
    {
        ((EV_TAMidParam*)GetArrayArgStruct(arg, index))->Destruct();
        ev_ArrayOfTAMidParam *array = GetArgStructArray(arg);
        array->RemoveElement (index);
        array->DeleteElement (index);
    }
    else
    {
        DeleteArrayArgObj (arg, index);
        GetArgObjArray(arg)->DeleteElement (index);
    }

    ArgTags[arg][index].Zap();
    ArgTags[arg].Zap (index);
    ArgTags[arg].Squeeze (index);
    RecalcArrayArgTags (arg, index);

    ClearArgError (arg, index);
    ArgErrors[arg].Zap (index);
    ArgErrors[arg].Squeeze (index);

    Parent->ObjectChanged (notify);

} // EVET_Block::DeleteArrayArgElem */

void EVET_Block::SetArrayArgTag (int arg, int index, const char *tag)
{
    const char *new_tag = CheckArrayArgTag (arg, index, tag);
    if (new_tag == NULL) return;

    SharedString *str = GetArrayArgSharedTag (arg, index);
    EV_ASSERT2 (str != NULL,
                "EVET_Block::SetArrayArgTag: arg %d index (%d) has no tag allocated",
                arg, index);
    str->SetString (new_tag, BASE_SHARED_SHMINFO);

} // EVET_Block::SetArrayArgTag */

const char* EVET_Block::GetArrayArgFullTag (int arg, int index) const
{
    VALIDATE_ARRAY_ARG (arg, index);

    const char *tag = NULL;
    SharedString *str = ((EVET_Block *)this)->GetArrayArgSharedTag (arg, index);
    if (str) tag = str->GetString();
    return MAKESTR(tag);

} // EVET_Block::GetArrayArgFullTag */

const char* EVET_Block::GetArrayArgTag (int arg, int index) const
{
    const char *tag = GetArrayArgFullTag(arg, index);
    return (strstr(tag, EVET_NULL_TAG_NAME) == tag) ? "" : tag;

} // EVET_Block::GetArrayArgTag */

int EVET_Block::GetArrayArgIndex (int arg, const char *tag) const
{
    if (tag)
    {
        for (int ii=0, num=GetArrayArgLen(arg); ii < num; ii++)
        {
            if (strcmp(tag, GetArrayArgFullTag(arg, ii)) == 0)
                return ii;
        }
    }

    return -1;

} // EVET_Block::GetArrayArgIndex */


void EVET_Block::SetArrayArgExpr (int arg, int index, const char *str)
{
    Expr *expr = GetArrayArgExpr(arg, index);
    EV_ASSERT3 (expr != NULL,
                "EVET_Block::SetArrayArgExpr: arg %d index (%d) (status = %#lx) is out of range or is not an expression",
                arg, index, ArgStatus[arg]);

    expr->Change(MAKESTR(str));
    CheckArgDefault (arg, expr);

} // EVET_Block::SetArrayArgExpr */

Expr* EVET_Block::GetArrayArgExpr (int arg, int index) const
{
    VALIDATE_ARRAY_ARG (arg, index);
    return (IsExprArg(arg) && (index < GetArrayArgLen(arg))) ?
            GetArgExprArray(arg)->GetElement(index) : NULL;

} // EVET_Block::GetArrayArgExpr */

const char* EVET_Block::GetArrayArgExprStr (int arg, int index,
                                            ev_ExprDisplayMode dm) const
{
    Expr *expr = GetArrayArgExpr(arg, index);
    return expr ? expr->DisplayCell(dm) : "";

} // EVET_Block::GetArrayArgExprStr */


EV_TAMidParam* EVET_Block::GetArrayArgStruct (int arg, int index) const
{
    VALIDATE_ARRAY_ARG (arg, index);
    return (IsStructArg(arg) && (index < GetArrayArgLen(arg))) ?
            GetArgStructArray(arg)->GetElement(index) : NULL;

} // EVET_Block::GetArrayArgStruct */


boolean EVET_Block::PutArrayArgObj (int arg, int index, BaseSymbol *obj)
{
    ev_type obj_type = GetArrayArgObjType(arg, index);
    EV_ASSERT3 (obj_type != EV_NOTHING,
                "EVET_Block::PutArrayArgObj: arg %d index (%d) (status = %#lx) is out of range or is not an object",
                arg, index, ArgStatus[arg]);

    if (obj == NULL) return FALSE;

    EV_ASSERT2 (obj->GetType() == obj_type,
                "EVET_Block::PutArrayArgObj: obj (%s) is not type %s",
                obj->Id(), ev_GetTypeStr(obj_type));

    if (obj != GetArrayArgObj(arg, index))
    {
        DeleteArrayArgObj (arg, index);
        ev_ArrayOfSymbols *array = GetArgObjArray(arg);
        (*array)[index] = *obj;
        obj->AddAncestor (GetParent());
    }

    return TRUE;

} // EVET_Block::PutArrayArgObj */

void EVET_Block::DeleteArrayArgObj (int arg, int index)
{
    VALIDATE_ARRAY_ARG (arg, index);
    EV_ASSERT3 (IsObjArg(arg) && (index < GetArrayArgLen(arg)),
                "EVET_Block::DeleteArrayArgObj: arg %d index (%d) (status = %#lx) is out of range or is not an object",
                arg, index, ArgStatus[arg]);

    BaseSymbol *obj = GetArrayArgObj(arg, index);
    if (obj)
    {
        Parent->DeleteObject (obj);
        ev_ArrayOfSymbols *array = GetArgObjArray(arg);
        (*array)[index].SetNull();
    }

} // EVET_Block::DeleteArrayArgObj */

const char* EVET_Block::GetArrayArgObjName (int arg, int index) const
{
    VALIDATE_ARRAY_ARG (arg, index);
    if (!IsObjArg(arg) || (index >= GetArrayArgLen(arg))) return NULL;

    BaseSymbol *obj = GetArrayArgObj(arg, index);
    const char *str = obj ? obj->GetName() : NULL;
    return MAKESTR(str);

} // EVET_Block::GetArrayArgObjName */

ev_type EVET_Block::GetArrayArgObjType (int arg, int index) const
{
    VALIDATE_ARRAY_ARG (arg, index);
    return (IsObjArg(arg) && (index < GetArrayArgLen(arg))) ?
           GetMid()->GetObjType(arg) : EV_NOTHING;

} // EVET_Block::GetArrayArgObjType */

BaseSymbol* EVET_Block::GetArrayArgObj (int arg, int index) const
{
    VALIDATE_ARRAY_ARG (arg, index);
    BaseSymbol *obj = NULL;

    if (IsObjArg(arg) && (index < GetArrayArgLen(arg)))
    {
        ev_ArrayOfSymbols *array = GetArgObjArray(arg);
        obj = (*array)[index].dref();
    }

    return obj;

} // EVET_Block::GetArrayArgObj */


int EVET_Block::GetMaxSimpleArrayArgLen() const
{
    int ii, num_args;
    int num = 0;

    for (ii=0, num_args=GetNumArgs(); ii < num_args; ii++)
    {
        if (IsSimpleArrayArg(ii))
        {
            int len = GetArrayArgLen(ii);
            if (len > num) num = len;
        }
    }

    return num;

} // EVET_Block::GetMaxSimpleArrayArgLen */

void EVET_Block::InsertSimpleArrayElems (int index)
{
    AllocSimpleArrayElems (index);
    Parent->ObjectChanged();

} // EVET_Block::InsertSimpleArrayElems */

void EVET_Block::SetSimpleArrayTags (int index, const char *tag)
{
    const char *new_tag = NULL;
    int ii, num_args;
    for (ii=0, num_args=GetNumArgs(); ii < num_args; ii++)
    {
        if (IsSimpleArrayArg(ii))
        {
            if (new_tag == NULL)
            {
                new_tag = CheckArrayArgTag (ii, index, tag);
                if (new_tag == NULL) break;
            }

            SharedString *str = GetArrayArgSharedTag (ii, index);
            EV_ASSERT2 (str != NULL,
                        "EVET_Block::SetSimpleArrayTags: arg %d index (%d) has no tag allocated",
                        ii, index);
            str->SetString (new_tag, BASE_SHARED_SHMINFO);
        }
    }

} // EVET_Block::SetSimpleArrayTags */


void EVET_Block::NeedsParamCheck()
{
    Parent->NeedsParamCheck();

} // EVET_Block::NeedsParamCheck */


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Blocks - PRIVATE METHODS
//
///////////////////////////////////////////////////////////////////////////////

boolean EVET_Block::IsRegExpr (const char *str, const char *name)
{
    const char* REG_EXPR = "[_a-zA-Z][_a-zA-Z0-9]*";
    boolean valid = TRUE;
    if (str && *str)
    {
        EVRegExpr reg_expr(REG_EXPR);
        valid = reg_expr.ExactMatch(str);
    }
    if (!valid && name)
    {
        tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR,
                          "METHODTOOL_NAME_SYNTAX", 0, __FILE__, __LINE__,
                          name, EV_NS(str), REG_EXPR);
    }

    return valid;

} // EVET_Block::IsRegExpr */

void EVET_Block::ValidateArg (int arg, const char *file, int line) const
{
    EV_ASSERT3 ((arg >= 0) && (arg < GetNumArgs()),
                "EVET_Block::ValidateArg: arg (%d) is out of range [%s:%d]",
                arg, file, line);

} // EVET_Block::ValidateArg */

void EVET_Block::ValidateArg (int arg, int index, const char *file, int line) const
{
    ValidateArg (arg, file, line);
    EV_ASSERT4 (IsArrayArg(arg),
                "EVET_Block::ValidateArg: arg %d (status = %#lx) is not an array [%s:%d]",
                arg, ArgStatus[arg], file, line);
    EV_ASSERT4 (index >= 0,
                "EVET_Block::ValidateArg: arg %d index (%d) is out of range [%s:%d]",
                arg, index, file, line);

} // EVET_Block::ValidateArg */


void EVET_Block::CheckDefaults()
{
    EVO_ETest::CheckDefault (Enable, EVET_ENABLE_DEFAULT);
    EVO_ETest::CheckDefault (ContinueOnFail, EVET_CONTINUE_DEFAULT, FALSE);
    EVO_ETest::CheckDefault (MaxLoops, EVET_MAX_LOOPS_DEFAULT);
    EVO_ETest::CheckDefault (Loop, EVET_LOOP_DEFAULT);

    Expr *expr = GetSimValueExpr();
    if (EVO_Test::IsTmRslt(Value))
    {
        if (expr) EVO_ETest::CheckDefault (*expr, EVET_SIM_VALUE_TM_DEFAULT);
        EVO_ETest::CheckDefault (Result, EVET_RESULT_MID_DEFAULT_VALUE, FALSE);
    }
    else
    {
        if (expr) EVO_ETest::CheckDefault (*expr, EVET_SIM_VALUE_DEFAULT);
        EVO_ETest::CheckDefault (Result, EVT_RESULT_DEFAULT_VALUE, FALSE);
    }

    expr = GetValueExpr();
    if (expr) EVO_ETest::CheckDefault (*expr, EVET_VALUE_DEFAULT, FALSE);

    int ii, size;
    for (ii=0, size=GetNumArgs(); ii < size; ii++)
    {
        if (IsExprArg(ii))
        {
            if (IsArrayArg(ii))
            {
                int jj, len;
                for (jj=0, len=GetArrayArgLen(ii); jj < len; jj++)
                    CheckArgDefault (ii, GetArrayArgExpr(ii, jj));
            }
            else
            {
                CheckArgDefault (ii, ARG2EXPR(ii));
            }
        }
    }

} // EVET_Block::CheckDefaults */


void EVET_Block::SetIndex (int block_index)
{
    Index.Jam(block_index);
    if (*GetTitle() == '\0') ClearTitle();

    // mark expressions with new block number
    // (necessary to track expression changes for param checking)
    for (int arg=0, num_args=GetNumArgs(); arg < num_args; arg++)
    {
        if (IsInputArg(arg))
        {
            if (IsArrayArg(arg))
            {
                if (IsExprArg(arg))
                {
                    ev_ArrayOfExpr *array = GetArgExprArray(arg);
                    for (int index=0, len=array->GetLen(); index < len; index++)
                        MarkBlockExpr (array->GetElement(index), block_index);
                }
                else if (IsStructArg(arg))
                {
                    ev_ArrayOfTAMidParam *array = GetArgStructArray(arg);
                    for (int index=0, len=array->GetLen(); index < len; index++)
                        MarkBlockStruct (array->GetElement(index), block_index);
                }
            }
            else
            {
                if (IsExprArg(arg))
                    MarkBlockExpr (ARG2EXPR(arg), block_index);
                else if (IsStructArg(arg))
                    MarkBlockStruct (ARG2STRUCT(arg), block_index);
            }
        }
    }

    // Mark the Enable expr so we recognize it in SetExprChange
    MarkBlockExpr (&Enable, block_index);
    
    SyncFlowNodeToMid();

} // EVET_Block::SetIndex */

boolean EVET_Block::PutSetupObj (BasePtrArray &array, BaseSymbol *obj, int index)
{
    if (obj == NULL) return FALSE;

    EV_ASSERT1 ((obj->GetType() == EV_LEVELS)
                || (obj->GetType() == EV_MICRO_FLOW),
                "EVET_Block::PutSetupObj: %s is not a valid setup object type",
                obj->Id());

    if (index == EVET_APPEND_TO_END) index = GetNumSetupObjs (array);

    if (obj != GetSetupObj(array, index))
    {
        DeleteSetupObj (array, index);
        array[index] = *obj;
        obj->AddAncestor (GetParent());
    }

    return TRUE;

} // EVET_Block::PutSetupObj */

void EVET_Block::DeleteSetupObj (BasePtrArray &array, int index)
{
    Parent->DeleteObject (GetSetupObj(array, index));
    array.Zap (index);

} // EVET_Block::DeleteSetupObj */

const char* EVET_Block::GetSetupObjName (const BasePtrArray &array, int index) const
{
    BaseSymbol *obj = GetSetupObj (array, index);
    const char *str = obj ? obj->GetName() : NULL;
    return MAKESTR(str);

} // EVET_Block::GetSetupObjName */

BaseSymbol* EVET_Block::GetSetupObj (const BasePtrArray &array, int index) const
{
    EV_ASSERT1 (index >= 0, "EVET_Block::GetSetupObj: index = %d", index);
    return array[index].dref();

} // EVET_Block::GetSetupObj */

Expr* EVET_Block::GetSetupExpr (ev_ArrayOfExpr &array, int index, boolean alloc)
{
    EV_ASSERT1 (index >= 0, "EVET_Block::GetSetupExpr: index = %d", index);
    Expr *expr = array.GetElement (index);
    if (expr == NULL && alloc)
    {
        // hack
        const char *expr_name = (&array == &EntryExpr) ? EVET_ENTRY_EXPR : EVET_EXIT_EXPR;
        expr = Parent->NewArgExpr (EXPR_ANY, NULL, TRUE, &Title,
                                   Parent->GetSharedString(EVO_Test::GetExprName(expr_name, index)));
        if (index >= array.GetLen())
            array.InsertElement (index, expr);
        else
            array.SetElement (index, expr);
    }
    return expr;

} // EVET_Block::GetSetupExpr */

Expr* EVET_Block::GetSetupExpr (const ev_ArrayOfExpr &array, int index) const
{
    EV_ASSERT1 (index >= 0, "EVET_Block::GetSetupExpr: index = %d", index);
    return array.GetElement (index);

} // EVET_Block::GetSetupExpr */

void EVET_Block::PutValueExpr()
{
    DeleteValueExpr();

    EVO_TMMid *mid = GetMid();
    ExprFundementalType type = mid->GetResultType();
    const char *unit = mid->GetResultUnit();

    if (type == EXPR_NONE)
    {
        for (int ii=0, num=mid->GetNumOfArgs(); ii < num; ii++)
        {
            if (mid->IsStatusSet(ii, EVM_IS_STRUCT))
            {
                type = EXPR_ENUM;
                unit = EVT_RESULT_DEFAULT_TYPE;
                break;
            }
        }
    }

    if (type != EXPR_NONE)
    {
        SimValue = *Parent->NewArgExpr (type, unit, TRUE, GetSharedTitle(),
                                        Parent->GetSharedString(EVET_SIM_VALUE_EXPR));
        ClearSimValueExpr(); // initialize to default

        Value = *Parent->NewArgExpr (type, unit, FALSE, GetSharedTitle(),
                                     Parent->GetSharedString(EVET_VALUE_EXPR));
        Value->FixType (Value->GetExprTypeEvaluate()); // don't allow type to change
        ClearValueExpr(); // initialize to default
        if (EVO_Test::IsTmRslt(Value))
            Value->Jam (EVT_RESULT_DEFAULT_VALUE);
        else
            Value->Jam (TR_NO_FLOAT);
    }

} // EVET_Block::PutValueExpr */

void EVET_Block::DeleteValueExpr()
{
    Expr *ee = GetSimValueExpr();
    if (ee) delete ee;
    SimValue.SetNull();

    ee = (Expr *)GetValueExpr();
    if (ee) delete ee;
    Value.SetNull();

} // EVET_Block::DeleteValueExpr */

ev_ArrayOfExpr* EVET_Block::GetArgExprArray (int arg) const
{ 
    return (ev_ArrayOfExpr *)Args[arg].dref(); 
} // EVET_Block::GetArgExprArray */

ev_ArrayOfTAMidParam* EVET_Block::GetArgStructArray (int arg) const
{ 
    return (ev_ArrayOfTAMidParam *)Args[arg].dref(); 
} // EVET_Block::GetArgStructArray */

ev_ArrayOfSymbols* EVET_Block::GetArgObjArray (int arg) const
{ 
    return (ev_ArrayOfSymbols *)Args[arg].dref(); 
}// EVET_Block::GetArgObjArray */

SharedString* EVET_Block::GetArrayArgSharedTag (int arg, int index)
{
    SharedString *tag = NULL;

    if (IsArrayArg(arg) && (index >= 0))
    {
        ArgTags[arg][index].Init();
        tag = &ArgTags[arg][index];
    }

    return tag;

} // EVET_Block::GetArrayArgSharedTag */

void EVET_Block::RecalcArrayArgTags (int arg, int start_index)
{
    for (int ii=GetArrayArgLen(arg); ii >= start_index; ii--)
        SetArrayArgTag (arg, ii, GetArrayArgTag(arg, ii));

} // EVET_Block::RecalcArrayArgTags */

void EVET_Block::AllocArrayArgElem (int arg, int index)
{
    // Block miscellaneous queued events during the allocation.
    // A notification will be sent when it's done.
    BlockObjQueuedEvents block_queue(GetParent());

    ArgTags[arg].Skootch (index);
    RecalcArrayArgTags (arg, index);
    ArgErrors[arg].Skootch (index);

    if (IsExprArg(arg))        GetArgExprArray(arg)->InsertElement (index, AllocArgExpr(arg, index));
    else if (IsStructArg(arg)) GetArgStructArray(arg)->InsertElement (index, AllocArgStruct(arg, index));
    else                       GetArgObjArray(arg)->InsertElement (index);

} // EVET_Block::AllocArrayArgElem */

void EVET_Block::AllocSimpleArrayElems (int index)
{
    int ii, num_args;

    for (ii=0, num_args=GetNumArgs(); ii < num_args; ii++)
        if (IsSimpleArrayArg(ii)) AllocArrayArgElem(ii, index);

} // EVET_Block::AllocSimpleArrayElems */


Expr* EVET_Block::AllocArgExpr (int arg, int index)
{
    EVO_TMMid *mm = GetMid();
    boolean input = IsInputArg(arg);
    Expr *ee = Parent->NewArgExpr (mm->GetArgType(arg).GetType(),
                                   mm->GetArgUnit(arg),
                                   input,
                                   GetSharedTitle(),
                                   GetArgSharedName(arg),
                                   GetArrayArgSharedTag(arg, index));
    CheckArgDefault (arg, ee);
    if (input && Index.IsStatusFlagSet(JAMMED)) MarkBlockExpr(ee, GetIndex());
    return ee;

} // EVET_Block::AllocArgExpr */

EV_TAMidParam* EVET_Block::AllocArgStruct (int arg, int index)
{
    EV_TAMidParam *testarg = NULL;

    switch (GetMid()->GetArgType(arg).GetType())
    {
      case EXPR_PARAMETRIC_TEST :
        testarg = new (BASE_SHARED_SHMINFO)
            EV_ParamTest (GetParent(),
                          GetSharedTitle(),
                          GetArgSharedName(arg),
                          GetArrayArgSharedTag(arg, index));
        ((EV_ParamTest *)testarg)->set_type (GetMid()->GetArgTestType(arg));
        ((EV_ParamTest *)testarg)->alloc_units(); // remove if fixed in class
        break;

      case EXPR_FUNCTIONAL_TEST :
        testarg = new (BASE_SHARED_SHMINFO)
            EV_FuncTest (GetParent(),
                         GetSharedTitle(),
                         GetArgSharedName(arg),
                         GetArrayArgSharedTag(arg, index));
        ((EV_FuncTest *)testarg)->alloc_sim_value(); // remove if fixed in class
        break;

      default :
        EV_ASSERT1 (0,
                    "EVET_Block::AllogArgStruct: arg %d has invalid structure type",
                    arg);
    }

    // remove if fixed in class
    testarg->alloc_minor_id();
    testarg->alloc_test_rslt();
    testarg->alloc_test_pins();
    testarg->alloc_test_text();

    // alias the name to be the test_result
    testarg->get_test_rslt_ptr()->SetAlias (GetSharedTitle(),
                                            GetArgSharedName(arg),
                                            GetArrayArgSharedTag(arg, index));
    if (Index.IsStatusFlagSet(JAMMED)) MarkBlockStruct (testarg, GetIndex());
    return testarg;

} // EVET_Block::AllocArgStruct */

void EVET_Block::CopyArgStruct (EV_TAMidParam *from_ta, int arg, int index)
{
    EV_TAMidParam *testarg = NULL;

    if (index >= 0)
    {
        testarg = GetArrayArgStruct (arg, index);
        if (testarg == NULL)
        {
            testarg = AllocArgStruct (arg, index);
            ev_ArrayOfTAMidParam *array = GetArgStructArray(arg);
            array->SetElement (index, testarg);
        }
    }
    else
    {
        testarg = ARG2STRUCT (arg);
    }

    testarg->set_minor_id (from_ta->get_minor_id_ptr()->GetString());
    testarg->set_test_rslt (from_ta->get_test_rslt_ptr()->GetString());
    testarg->set_test_pins (from_ta->get_test_pins_ptr()->GetString());
    testarg->set_fail_bin (from_ta->get_fail_bin());
    testarg->set_test_text (from_ta->get_test_text_ptr()->GetString());

    if (from_ta->get_test_type() == testarg->get_test_type())
    {
        switch (from_ta->get_test_type())
        {
          case EV_TAMidParam::PARAMETRIC_TEST :
            {
                EV_ParamTest *from_pt = (EV_ParamTest *)from_ta;
                EV_ParamTest *pt = (EV_ParamTest *)testarg;

                pt->set_low_limit (from_pt->get_low_limit_ptr()->GetString());
                pt->set_high_limit (from_pt->get_high_limit_ptr()->GetString());
                pt->set_sim_value (from_pt->get_sim_value_ptr()->GetString());
                pt->set_units (from_pt->get_units_ptr()->GetString());
                break;
            }

          case EV_TAMidParam::FUNCTIONAL_TEST :
            {
                EV_FuncTest *from_ft = (EV_FuncTest *)from_ta;
                EV_FuncTest *ft = (EV_FuncTest *)testarg;

                ft->set_sim_value (from_ft->get_sim_value_ptr()->GetString());
                break;
            }

          default :
            EV_ASSERT1 (0,
                        "EVET_Block::CopyArgStruct: arg %d has invalid structure type",
                        arg);
        }

        // alias the name to be the test_result
        testarg->get_test_rslt_ptr()->SetAlias (GetSharedTitle(),
                                                GetArgSharedName(arg),
                                                GetArrayArgSharedTag(arg, index));
    }
    if (Index.IsStatusFlagSet(JAMMED)) MarkBlockStruct (testarg, GetIndex());

} // EVET_Block::CopyArgStruct */

void EVET_Block::MarkBlockStruct (EV_TAMidParam *ta, int block_index)
{
    switch (ta->get_test_type())
    {
      case EV_TAMidParam::PARAMETRIC_TEST:
        {
            EV_ParamTest *pt = (EV_ParamTest *)ta;
            MarkBlockExpr (pt->get_low_limit_ptr(), block_index);
            MarkBlockExpr (pt->get_high_limit_ptr(), block_index);
            MarkBlockExpr (pt->get_units_ptr(), block_index);
            if (EVO_Test::IsSimulator())
                MarkBlockExpr (pt->get_sim_value_ptr(), block_index);
        }
        break;

      case EV_TAMidParam::FUNCTIONAL_TEST:
        if (EVO_Test::IsSimulator())
            MarkBlockExpr (((EV_FuncTest *)ta)->get_sim_value_ptr(), block_index);
        break;
      default: break;
    }

    MarkBlockExpr (ta->get_test_rslt_ptr(), block_index);
    MarkBlockExpr (ta->get_test_pins_ptr(), block_index);
    MarkBlockExpr (ta->get_test_text_ptr(), block_index);
    MarkBlockExpr (ta->get_minor_id_ptr(), block_index);

} // EVET_Block::MarkBlockStruct */

int EVET_Block::GetArgStructListSize()
{
    // bypass normal access methods (where possible) for the sake of speed
    int ii, num = GetNumArgs();
    int size = 0;

    for (ii=0; ii < num; ii++)
    {
        if (ArgStatus[ii] & EVM_IS_STRUCT)
        {
            if (ArgStatus[ii] & EVM_IS_ARRAY)
                size += GetArgStructArray(ii)->GetLen();
            else
                size++;
        }
    }

    return size;

} // EVET_Block::GetArgStructListSize */

EV_TAMidParam** EVET_Block::GetArgStructList (EV_TAMidParam** list)
{
    // bypass normal access methods (where possible) for the sake of speed
    int ii, num = GetNumArgs();
    int size = 0;

    for (ii=0; ii < num; ii++)
    {
        if (ArgStatus[ii] & EVM_IS_STRUCT)
        {
            if (ArgStatus[ii] & EVM_IS_ARRAY)
            {
                ev_ArrayOfTAMidParam *array = GetArgStructArray(ii);
                for (int jj=0, elems=array->GetLen(); jj < elems; jj++)
                    list[size++] = array->GetElement(jj);
            }
            else
                list[size++] = (EV_TAMidParam *)Args[ii].dref();
        }
    }

    return list;

} // EVET_Block::GetArgStructList */


void EVET_Block::CheckArgDefault (int arg, Expr *expr)
{
    if (expr)
    {
        if (IsInputArg(arg))
            EVO_ETest::CheckDefault (*expr, GetMid()->GetArgDefault(arg));
        else
            EVO_ETest::CheckDefault (*expr, "#", FALSE);
    }

} // EVET_Block::CheckArgDefault */

const char* EVET_Block::CheckArrayArgTag (int arg, int index, const char *tag) const
{
    VALIDATE_ARRAY_ARG (arg, index);

    if (!IsRegExpr(tag, "Arg Tag")) return NULL;

    if (tag && *tag)
    {
        int lookup_index = GetArrayArgIndex (arg, tag);
        if (lookup_index >= 0 && lookup_index != index)
        {
            char buf[1024];
            sprintf (buf, "Another row is already using the name '%s'", tag);
            tr_error_handler (ERR_ADVISORY, TEST_TOOL, ERR_TR, "ERROR_1_STR",
                              0, __FILE__, __LINE__, buf);
            return NULL;
        }
    }
    else
    {
        char null_tag[80];
        sprintf (null_tag, "%s%d", EVET_NULL_TAG_NAME, index);
        tag = EV_Buffer::Submit(null_tag);
    }

    return tag;

} // EVET_Block::CheckArrayArgTag */

void EVET_Block::ClearArgError (int arg, int index)
{
    ArgErrors[arg][index].free();
    ArgErrors[arg].Zap(index);

} // EVET_Block::ClearArgError  */

void EVET_Block::ClearArgErrors()
{
    for (int arg=0, last_arg=ArgErrors.LargestDefined(); arg <= last_arg; arg++)
    {
        for (int ii=0, last_ii=ArgErrors[arg].LargestDefined(); ii <= last_ii; ii++)
            ClearArgError (arg, ii);
    }

} // EVET_Block::ClearArgErrors */


void EVET_Block::DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sParent: %s\n", Indent(indent), EV_NS(Parent->Id()));
    fprintf (file, "%sTitle: %s\n", Indent(indent), EV_NS(Title.Id()));
    fprintf (file, "%sIndex: %s\n", Indent(indent), EV_NS(Index.Id()));
    fprintf (file, "%sEnable: %s\n", Indent(indent), EV_NS(Enable.Id()));
    fprintf (file, "%sChar: %s\n", Indent(indent),
             EV_NS(GetCharObj() ? GetCharObj()->Id() : ""));
    Parent->DebugDumpObjects (file, indent, "Entry Objects", Entry);
    Parent->DebugDumpObjects (file, indent, "Exit Objects", Exit);

    EVO_TMMid *mid = GetMid();
    if (mid)
    {
        fprintf (file, "%sMid: %s\n", Indent(indent),EV_NS(mid->Id()));
        fprintf (file, "%sArguments:\n", Indent(indent));

        int ii, size;
        for (ii=0, size=GetNumArgs(); ii < size; ii++)
        {
            fprintf (file, "%sArg[%d]: %s (status = %#x)", Indent(indent+1),
                     ii, GetArgName(ii), ArgStatus[ii]);

            if (IsArrayArg(ii))
            {
                int jj, len;
                fprintf (file, "\n");
                for (jj=0, len=GetArrayArgLen(ii); jj < len; jj++)
                {
                    fprintf (file, "%s[%d] (tag = %s, error = %s)",
                             Indent(indent+2), jj, GetArrayArgTag(ii, jj),
                             EV_NS(GetArgError(ii, jj)));
                    if (IsExprArg(ii))
                    {
                        Expr *ee = GetArrayArgExpr(ii, jj);
                        if (ee) fprintf (file, " = %s", EV_NS(ee->Id()));
                    }
                    else if (IsStructArg(ii))
                    {
                        EV_TAMidParam *testarg = GetArrayArgStruct(ii, jj);
                        fprintf (file, "\n");
                        if (testarg) testarg->DebugDump (file, indent+3);
                    }
                    else
                    {
                        BaseSymbol *obj = (BaseSymbol *)GetArrayArgObj(ii, jj);
                        if (obj) fprintf (file, " = %s", EV_NS(obj->Id()));
                    }
                    fprintf (file, "\n");
                }
            }
            else
            {
                if (IsExprArg(ii))
                {
                    Expr *ee = ARG2EXPR(ii);
                    if (ee) fprintf (file, " = %s", EV_NS(ee->Id()));
                }
                else if (IsStructArg(ii))
                {
                    EV_TAMidParam *testarg = ARG2STRUCT(ii);
                    fprintf (file, "\n");
                    if (testarg) testarg->DebugDump (file, indent+2);
                }
                else
                {
                    BaseSymbol *obj = ARG2OBJ(ii);
                    if (obj) fprintf (file," = %s", EV_NS(obj->Id()));
                }
                fprintf (file, "\n");
            }
        }

        fprintf (file, "%sValue: %s\n", Indent(indent), EV_NS(Value->Id()));
    }

    fprintf (file, "%sResult: %s\n", Indent(indent), EV_NS(Result.Id()));
    fprintf (file, "%sContinueOnFail: %s\n", Indent(indent), EV_NS(ContinueOnFail.Id()));
    fprintf (file, "%sMaxLoops: %s\n", Indent(indent), EV_NS(MaxLoops.Id()));
    fprintf (file, "%sLoop: %s\n", Indent(indent), EV_NS(Loop.Id()));
    fprintf (file, "%sCount: %d\n", Indent(indent), Count);
    fprintf (file, "%sBlockStatus: %#x\n", Indent(indent), BlockStatus);
    fprintf (file, "%sInternal: %#x\n", Indent(indent), Internal);

} // EVET_Block::DebugDump */


boolean EVET_Block::FindAndReplace (const BaseStatusObj *old_symbol,
                                    const BaseStatusObj *new_symbol)
{
    // if we are replacing one symbol with another (non-NULL)
    // we need to avoid the normal interface methods that can affect ancestry

    boolean found = FALSE;

    // replace Char object
    if (GetCharObj() == old_symbol)
    {
        if (new_symbol) Char = *(BaseSymbol *)new_symbol;
        else            DeleteCharObj();
        found = TRUE;
    }

    // replace Entry and Exit objects
    if (!found) found = Parent->FindAndReplaceInList (old_symbol, new_symbol, EVT_ON_ENTRY, Entry);
    if (!found) found = Parent->FindAndReplaceInList (old_symbol, new_symbol, EVT_ON_EXIT, Exit);

    // replace Method
    if (!found && (GetMid() == old_symbol))
    {
        if (new_symbol) Method = *(EVO_TMMid *)new_symbol;
        else            DeleteMid();
        found = TRUE;
    }

    // replace Method arguments
    for (int ii=0, num=GetNumArgs(); !found && (ii < num); ii++)
    {
        if (IsObjArg(ii))
        {
            if (IsArrayArg(ii))
            {
                ev_ArrayOfSymbols *array = GetArgObjArray(ii);

                for (int jj=0, len=GetArrayArgLen(ii); !found && (jj < len); jj++)
                {
                    if (GetArrayArgObj(ii, jj) == old_symbol)
                    {
                        if (new_symbol) (*array)[jj] = *(BaseSymbol *)new_symbol;
                        else            DeleteArrayArgObj (ii, jj);
                        found = TRUE;
                    }
                }
            }
            else if (ARG2OBJ(ii) == old_symbol)
            {
                if (new_symbol) Args[ii] = *(BaseSymbol *)new_symbol;
                else            DeleteArgObj (ii);
                found = TRUE;
            }
        }
        else if (IsStructArg(ii))
        {
            EV_TAMidParam *ta;
	    if(( old_symbol->GetType() == EV_BIN ) &&
	       ( new_symbol->GetType() == EV_BIN ))
        {
	       if( IsArrayArg( ii ))
	       {
		  for( int jj = 0, len = GetArrayArgLen(ii); 
		       !found && ( jj < len ); jj++ )
		  {
		     ta = GetArrayArgStruct( ii, jj );
		     if( ta->get_fail_bin() == (EVO_Bin*)old_symbol )
		     {
                        ta->set_fail_bin ( (EVO_Bin*)new_symbol );
                        found = TRUE;
		     }
		  }
	       }
	       else
	       {
		  ta = ARG2STRUCT( ii );
		  if( ta->get_fail_bin() == (EVO_Bin*)old_symbol )
		  {
		     ta->set_fail_bin( (EVO_Bin*)new_symbol );
		     found = TRUE;
		  }
	       }
        }
        }
    }

    return found;

} // EVET_Block::FindAndReplace */

void EVET_Block::NeedsResync (BaseSymbol *old_mid)
{
    if ((BaseSymbol *)GetMid() == old_mid) BlockStatus |= EVET_NEEDS_MID_RESYNC;

} // EVET_Block::NeedsResync */

boolean EVET_Block::ResyncToMid (BaseSymbol *new_mid, boolean &report_errors)
{
    //
    // save the old argument data
    //

    if ((BlockStatus & EVET_NEEDS_MID_RESYNC) == 0) return FALSE;
    BlockStatus &= ~EVET_NEEDS_MID_RESYNC;

    int old_arg, ii, old_num_args = GetNumArgs();
    EVET_ArgCache *arg_cache = new EVET_ArgCache[old_num_args+2];
    arg_cache[old_num_args].PutArgLen (1);
    arg_cache[old_num_args].PutArgValue (0, GetSimValueStr(ev_ShowExpr));
    arg_cache[old_num_args+1].PutArgLen (1);
    arg_cache[old_num_args+1].PutArgValue (0, GetValueStr(ev_ShowExpr));

    for (old_arg=0; old_arg < old_num_args; old_arg++)
    {
        arg_cache[old_arg].PutArgName(GetArgName(old_arg));
        arg_cache[old_arg].PutArgStatus(ArgStatus[old_arg]);

        // argument is an array
        if (IsArrayArg(old_arg))
        {
            int len = GetArrayArgLen(old_arg);
            arg_cache[old_arg].PutArgLen (len);

            for (ii=0; ii < len; ii++)
            {
                if (IsExprArg(old_arg))
                    arg_cache[old_arg].PutArgValue (ii, GetArrayArgExprStr(old_arg, ii, ev_ShowExpr));
                else if (IsStructArg(old_arg))
                    arg_cache[old_arg].PutArgValue (ii, GetArrayArgStruct(old_arg, ii));
                else
                    arg_cache[old_arg].PutArgValue (ii, GetArrayArgObj(old_arg, ii));

                arg_cache[old_arg].PutArgTag (ii, GetArrayArgTag(old_arg, ii));
            }

        }

        // argument is not an array
        else
        {
            arg_cache[old_arg].PutArgLen (1);

            if (IsExprArg(old_arg))
                arg_cache[old_arg].PutArgValue (0, GetArgExprStr(old_arg, ev_ShowExpr));
            else if (IsStructArg(old_arg))
                arg_cache[old_arg].PutArgValue (0, ARG2STRUCT(old_arg));
            else
                arg_cache[old_arg].PutArgValue (0, ARG2OBJ(old_arg));
        }
    }

    //
    // put the new mid (need to delete the old one first)
    //

    DeleteMid (FALSE);
    PutMid (new_mid);

    //
    // preserve the data where argument names/types match
    //

    boolean report = report_errors;
    unsigned32 status_mask = ~(EVM_IS_REQUIRED|EVM_VISIBLE|EVET_CONDITION);
    int arg, num_args = GetNumArgs();

    for (old_arg=0; old_arg < old_num_args; old_arg++)
    {
        const char *old_arg_name = arg_cache[old_arg].GetArgName();
        for (arg=0; (arg < num_args) && (strcmp(old_arg_name, GetArgName(arg))); arg++);

        // argument not found (deleted)
        if (arg >= num_args)
        {
            if (report)
            {
                report_errors = FALSE;
		EV_WARNING2 (0, "The \"%s\" argument was deleted from the %s test method",
			     old_arg_name, Method->GetFullName());
            }
            continue;
        }

        // argument status changed (type is different)
        if ((ArgStatus[arg] & status_mask) !=
            (arg_cache[old_arg].GetArgStatus() & status_mask))
        {
            if (report)
            {
                report_errors = FALSE;
                EV_WARNING2 (0, "Argument type infomation has been modified for \"%s\" in test method %s",
                             old_arg_name, Method->GetFullName());
            }
            continue;
        }

        // argument name and type match, restore the old values

        // argument is an array
        if (IsArrayArg(arg))
        {
            int len = arg_cache[old_arg].GetArgLen();
            for (ii=0; ii < len; ii++)
            {
                if (IsExprArg(arg))
                {
                    if (ii >= GetArrayArgLen(arg)) AllocSimpleArrayElems (ii);
                    SetArrayArgExpr (arg, ii, (const char*)arg_cache[old_arg].GetArgValue(ii));
                    SetSimpleArrayTags (ii, arg_cache[old_arg].GetArgTag(ii));
                }
                else if (IsStructArg(arg))
                {
                    CopyArgStruct ((EV_TAMidParam*)arg_cache[old_arg].GetArgValue(ii), arg, ii);
                    SetArrayArgTag (arg, ii, arg_cache[old_arg].GetArgTag(ii));
                }
                else
                {
                    if (ii >= GetArrayArgLen(arg)) AllocSimpleArrayElems (ii);
                    const char *obj_name = (const char*)arg_cache[old_arg].GetArgValue(ii);
                    if (obj_name) PutArrayArgObj (arg, ii, TR_FindSymbol(obj_name, GetArrayArgObjType(arg, ii)));
                    SetSimpleArrayTags (ii, arg_cache[old_arg].GetArgTag(ii));
                }
            }
        }

        // argument is not an array
        else
        {
            if (IsExprArg(arg))
               SetArgExpr (arg, (const char*)arg_cache[old_arg].GetArgValue(0));
            else if (IsStructArg(arg))
                CopyArgStruct ((EV_TAMidParam*)arg_cache[old_arg].GetArgValue(0), arg );
            else
            {
               const char *obj_name = (const char*)arg_cache[old_arg].GetArgValue(0);
                if (obj_name) PutArgObj (arg, TR_FindSymbol(obj_name, GetArgObjType(arg)));
            }
        }
    }

    SetSimValueExpr ((const char*)arg_cache[old_num_args].GetArgValue(0));
    SetValueExpr ((const char*)arg_cache[old_num_args+1].GetArgValue(0));

    delete[] arg_cache;
    return TRUE;

} // EVET_Block::ResyncToMid */

void EVET_Block::SyncFlowNodeToMid()
{
    if (Index.IsStatusFlagSet(JAMMED))
        Parent->FlowNodePutMid (GetMid(), GetIndex());
    BlockStatus = 0;

} // EVET_Block::SyncFlowNodeToMid */

EVO_TMMid *EVET_Block::GetMid() const
{
    return (Method.dref());
} // EVET_Block::GetMid */

#if PHASE_EXEC_LIB

boolean EVET_Block::StructVariant (EV_TAMidParam *ta) const
{
    // bypass normal access methods (where possible) for the sake of speed
    boolean variant = FALSE;

    switch (ta->get_test_type())
    {
      case EV_TAMidParam::PARAMETRIC_TEST:
        {
            EV_ParamTest *pt = (EV_ParamTest *)ta;
            variant = variant ||
                ExprVariant(pt->get_low_limit_ptr())  ||
                ExprVariant(pt->get_high_limit_ptr()) ||
                ExprVariant(pt->get_units_ptr())      ||
                (EVO_Test::IsSimulator() && ExprVariant(pt->get_sim_value_ptr()));
        }
        break;

      case EV_TAMidParam::FUNCTIONAL_TEST:
        variant = variant ||
            (EVO_Test::IsSimulator() && ExprVariant(((EV_FuncTest *)ta)->get_sim_value_ptr()));
        break;
      default: break;
    }

    variant = variant ||
        ExprVariant(ta->get_test_pins_ptr()) ||
        ExprVariant(ta->get_test_text_ptr()) ||
        ExprVariant(ta->get_minor_id_ptr());

    return variant;

} // EVET_Block::StructVariant */

boolean EVET_Block::InputVariant (int arg) const
{
    // bypass normal access methods (where possible) for the sake of speed
    boolean variant = FALSE;

    if (ArgStatus[arg] & (EVM_IS_INPUT|EVM_IS_ACTION))
    {
        if (ArgStatus[arg] & EVM_IS_ARRAY)
        {
            if (ArgStatus[arg] & EVM_IS_EXPR)
            {
                ev_ArrayOfExpr *array = GetArgExprArray(arg);
                for (int index=0, len=array->GetLen();
                     !variant && (index < len); index++)
                    variant = ExprVariant (array->GetElement(index));
            }
            else if (ArgStatus[arg] & EVM_IS_STRUCT)
            {
                ev_ArrayOfTAMidParam *array = GetArgStructArray(arg);
                for (int index=0, len=array->GetLen();
                     !variant && (index < len); index++)
                    variant = StructVariant (array->GetElement(index));
            }
        }
        else
        {
            if (ArgStatus[arg] & EVM_IS_EXPR)
                variant = ExprVariant (ARG2EXPR(arg));
            else if (ArgStatus[arg] & EVM_IS_STRUCT)
                variant = StructVariant (ARG2STRUCT(arg));
        }
    }

    return variant;

} // EVET_Block::InputVariant */

evm_BaseTestMethod* EVET_Block::FlowNodeGetMethod (EVO_FlowNode *fn, int index)
{
    evm_MethodPtrRec *rec = NULL;
    evm_BaseTestMethod *fn_method = NULL;
    EVO_TMMid *mid = Method.dref();
    if (mid)
    {
        if (Parent->AltMethods)
        {
            evm_MethodPtrRecArray& alt_methods = *Parent->AltMethods;
            if (alt_methods[index].IsNull())
                alt_methods[index] = *new(BASE_SHARED_SHMINFO) evm_MethodPtrRec();

            rec = alt_methods[index].dref();
            if (rec->GetMidPtr().dref() != mid) rec->PutMidPtr(mid);
        }
        else
        {
            rec = &fn->GetTestMethodPtr(index);
            if (rec->GetMidPtr().IsNull()) rec->PutMidPtr(mid);
        }

        if (rec) fn_method = (evm_BaseTestMethod*)rec->GetMethodPtr();
    }

    if (fn_method && (rec->IsDirty() || Parent->Characterizing))
    {
        fn_method->ClearInvariant();
        fn_method->ClearLoadedSites();
        fn_method->ClearInitSites();
        rec->SetDirty(FALSE);
    }
    return fn_method;

} // EVET_Block::FlowNodeGetMethod */

boolean EVET_Block::LoadFields (EVO_FlowNode *fn,
                                evm_BaseTestMethod *fn_method,
                                ev_SiteInfo& active_sites)
{
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {   // Invariant() returns FALSE if not set
        // If not invariant, always load.  If invariant, only load once.
        // (This can greatly optimize execution)
        // The safest assumption to make here is to completely rebuild the Cadence
        // stack if the active sites is different in any way from the previous call.
        // This fixes both spr 88959 and spr 89146.  ICadStk now loads single site
        // values with data from the first active site (not from site 1 as it was
        // previously).  2004-07-23 jhj
	
	// Do not alter the 2 Region_Timers. They are used for metrics as they are. jcp 10-31-05
	Region_Timer rt("EVET_Block::LoadFields", __FILE__, __LINE__, GetParent());
	Region_Timer rt1(GetFullTitle(), __FILE__, __LINE__, GetParent());
        if (!fn_method->Invariant() || !fn_method->AreLoadedSites(active_sites))
        {
            TR_DEBUG2 (GHOST, BIT_13, FALSE,
                       "EVET_Block::LoadFields: Loading args for '%s.%s'",
                       Parent->GetFullName(), GetFullTitle());

            int num_tas = GetArgStructListSize();
            if (num_tas > 0)
            {
                EV_TAMidParam** tas = GetArgStructListFromStack(num_tas);
                int major_id = fn->GetTestIDExpr()->GetIntValue(); // not multisite
                int last_minor_id = EVET_MINOR_ID_BLOCK_INC * GetIndex();
                for (int ii=0; ii < num_tas; ii++)
                {
                    // stuff the major ID
                    tas[ii]->set_major_id (major_id);

                    // stuff/auto-increment the minor ID
                    int minor_id = tas[ii]->get_minor_id();
                    Expr *expr = tas[ii]->get_minor_id_ptr();
                    if (minor_id == 0 || minor_id == TR_NO_INT
                        || expr->IsStatusFlagSet(JAMMED))
                    {
                        last_minor_id += EVET_MINOR_ID_INC;
                        expr->Jam (last_minor_id);
                        EV_TAMidParam::check_expr_default (expr);
                    }
                    else
                        last_minor_id = minor_id;

                    // initialize the test result
                    expr = tas[ii]->get_test_rslt_ptr();
                    expr->Jam (EVT_RESULT_DEFAULT_VALUE);

                    // stuff the datalog units
                    if (tas[ii]->get_test_type() == EV_TAMidParam::PARAMETRIC_TEST)
                    {
                        EV_ParamTest *pt = (EV_ParamTest *)tas[ii]; 
                        const char *units = pt->get_units();
                        if ((units == NULL) || (*units == '\0'))
                        {
                            Expr *lim_expr = pt->get_low_limit_ptr();
                            boolean jam_units = lim_expr && !lim_expr->GetExprTypeParse().IsScalar();
                            if (!jam_units)
                            {
                                lim_expr = pt->get_high_limit_ptr();
                                jam_units = lim_expr && !lim_expr->GetExprTypeParse().IsScalar();
                            }
                            if (jam_units)
                            {
                                char dlog_units[80]; // let Cadence call chop it
                                sprintf (dlog_units, "=%s", lim_expr->GetUnit());
                                expr = pt->get_units_ptr();
                                expr->JamString(dlog_units);
                                EV_TAMidParam::check_expr_default (expr);
                            }
                        }
                    }
                }
            }

            fn_method->LoadFields( Args );
            if (fn_method->LoadByColumn()) // should always be FALSE for Cadence
            {  // will at least be partially compatible with per-column C++ methods
                for (int col=0, len=GetMaxSimpleArrayArgLen(); col < len; col++)
                    fn_method->LoadColumn (Args, col);
            }
            fn_method->SetLoadedSites (active_sites);
        }
        if (!fn_method->VarianceChecked() && !Parent->Characterizing)
        {
            boolean variant = fn->IsSpecCatRunTimeVariant();
            for (int arg=0, num_args=GetNumArgs(); !variant && (arg < num_args); arg++)
                variant = InputVariant(arg);
            fn_method->SetInvariant (!variant);
            TR_DEBUG3 (GHOST, BIT_13, FALSE,
                       "EVET_Block::LoadFields: Variance for '%s.%s' is %d",
                       Parent->GetFullName(), GetFullTitle(), variant);
        }
    }
    return (tr_sp->reset_flag == EVs_RUN_MODE);

} // EVET_Block::LoadFields */

boolean EVET_Block::UnLoadFields (evm_BaseTestMethod *fn_method)
{
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
        TR_DEBUG2 (GHOST, BIT_13, FALSE,
                   "EVET_Block::UnLoadFields: Unloading args for '%s.%s'",
                   Parent->GetFullName(), GetFullTitle());
        if (fn_method->LoadByColumn()) // should always be FALSE for Cadence
        {
            // will at least be partially compatible with per-column C++ methods
            for (int col=0, len=GetMaxSimpleArrayArgLen(); col < len; col++)
                fn_method->UnLoadColumn (Args, col);
        }
        fn_method->UnLoadFields (Args);
    }
    return (tr_sp->reset_flag == EVs_RUN_MODE);

} // EVET_Block::UnLoadFields */

void EVET_Block::Execute (EVO_FlowNode *fn,
                          ev_SiteInfo& active_sites,
                          ev_multi_int32& obj_result)
{
   ProfilerTimer pt( "Test Block", __FILE__, __LINE__, GetTitle() );
    // bypass normal access methods (where possible) for the sake of speed
    // perform block timing
    EVET_Timers bt(Parent->Timing, BlockTimers);

    // clear the old method return value
    boolean returns_tm_rslt = FALSE;
    Expr *value = Value.dref();
    if (value)
    {
        returns_tm_rslt = EVO_Test::IsTmRslt(value);
        if (returns_tm_rslt) value->Jam((int)NO_TEST);
        else                 value->Jam(TR_NO_FLOAT);
    }

    // only continue if at least one site is enabled for the block
    ev_SiteInfo sites = GetEnable (active_sites);
    if (sites.NumberOfSites() <= 0)
    {
        Result.Jam (TR_NO_FLOAT); // 2004-08-05 jhj (spr 90244)
        Result.Jam ((int)NO_TEST);
        return;
    }

    ev_SiteIterator site_loop(sites);
    ev_SiteNumber site;

    // clear any old results
    // (don't do an UnJam unless necessary, since it forces a reparse,
    // which is expensive)
    if (Result.IsStatusFlagSet(JAMMED))
    {
        Result.Jam (TR_NO_FLOAT);
        Result.UnJam();
    }

    // get the method pointer from the flownode
    // so the output arguments can be correctly stored
    int block_index = GetIndex();
    evm_BaseTestMethod *fn_method = FlowNodeGetMethod(fn, block_index);
    int index = block_index << 1;

    // determine if we are using the block simulated value
    Expr *sim_value = NULL;
    if (EVO_Test::IsSimulator() && (!SimValue.IsNull()))
    {
        const char *str = SimValue->GetString();
        if (str && *str)
        {
            if (returns_tm_rslt)
            {
                for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
                {
                    if (SimValue->GetIntValue(site) != (int)FLOW_SIM_OFF)
                    {
                        sim_value = GetSimValueExpr();
                        break;
                    }
                }
            }
            else
                sim_value = GetSimValueExpr();
        }
    }

    // cache the test argument list for calculating block value later
    EV_TAMidParam** tas = NULL;
    int num_tas = 0;
    if (value && (Method->GetResultType() == EXPR_NONE))
    {
        num_tas = GetArgStructListSize();
        if (num_tas > 0) tas = GetArgStructListFromStack(num_tas);
    }

    // Execute the block

    EVET_Loop loop(&Parent->Looping, &MaxLoops, &Loop);
    loop.Start();
    do
    {
        // reset the list of sites to what's enabled for the block
        EVO_ETest::SetActiveSites (sites);

        // if looping and not on the first pass
        // temporarily release shared memory so others can grab it
        if (loop.GetCurrentLoop() > 0)
        {
            Parent->DoLoopNotify();
        }
        {
            // execute the entry objects
	    ProfilerTimer pt1( "Block Entry Objects & Expressions", __FILE__, __LINE__, GetTitle() );
            ev_RunTime.ExecuteBlockSetup (index, Entry);
            ExecSetupObjects (Entry);

            // execute the entry expressions
            ExecSetupExprs (EntryExpr, sites);
	}

        // execute the method itself
        if (fn_method)
        {
            boolean initialized = FALSE;
            if (LoadFields(fn, fn_method, sites))
            {
                // make sure all the sites being executed
                // have been ParamChecked and initialized
                initialized = fn_method->AreInitSites(sites);
                if (!initialized)
                {
		    boolean param_check_result = FALSE;
                    boolean initialize_result = FALSE;
                    {
                        ProfilerTimer pt1( "ParamCheck", __FILE__, __LINE__, GetTitle() );
                        param_check_result = ExecParamCheck(fn_method);
                    }
                    if (param_check_result) {
                        ProfilerTimer pt1( "Initialize", __FILE__, __LINE__, GetTitle() );
                        initialize_result = ExecInitialize(fn_method, sites);
		    }
                    initialized = param_check_result && initialize_result;
                    if (!initialized)
                    {
                        if (HasArgErrors())
                        {
                            Result.Jam ((int)PARAM_FAIL, sites);
                            ParamCheckError (fn, ERR_CONTINUE);
                        }
                        loop.Done();
                    }
                }
            }

            // execute the initialized sites
            if (initialized)
            {
                ProfilerTimer pt1( "Execute", __FILE__, __LINE__, GetTitle() );
                if (!Execute(fn_method))
                {
                    if (HasArgErrors())
                    {
                        Result.Jam ((int)PARAM_FAIL, sites);
                        ParamCheckError (fn, ERR_CONTINUE);
                    }
                    loop.Done();
                }
                else if (UnLoadFields(fn_method))
                {
                    if (sim_value)
                    {
                        if (returns_tm_rslt)
                        {
                            ev_multi_int32 sim_rslt;
							long result;
                            for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
                            {
                                sim_rslt[site] = sim_value->GetIntValue(site);
                                LTXC::Cosmos::lrand48_r(&result);
                                int rand_value = result % 100;
                                switch ((tm_rslt)sim_rslt[site])
                                {
                                  case RANDOM_PASS_25 : sim_rslt[site] = RANDOM_PASS(rand_value, 25); break;
                                  case RANDOM_PASS_50 : sim_rslt[site] = RANDOM_PASS(rand_value, 50); break;
                                  case RANDOM_PASS_75 : sim_rslt[site] = RANDOM_PASS(rand_value, 75); break;
                                  case RANDOM_PASS_90 : sim_rslt[site] = RANDOM_PASS(rand_value, 90); break;
                                  case FLOW_SIM_OFF :   sim_rslt[site] = NO_TEST;                     break;
                                  default: break;
                                }
                            }
                            value->Jam (sim_rslt, sites);
                        }
                        else
                            value->Jam (*sim_value, sites);
                    }
                    else if (tas) // derive value from test arguments
                    {
                        // update the value for the executed sites
                        ev_multi_int32 bl_value;
                        for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
                        {
                            bl_value[site] = (int)NO_TEST;
                            int ordered_value = OrderedResult(bl_value[site]);
                            int test_result, ordered_result;
                            for (int ii=0; ii < num_tas; ii++)
                            {
                                test_result = tas[ii]->get_test_rslt_ptr()->GetIntValue(site);
                                ordered_result = OrderedResult(test_result);
                                if (ordered_result > ordered_value)
                                {
                                    bl_value[site] = test_result;
                                    ordered_value = ordered_result;
                                }
                            }
                        }
                        value->Jam (bl_value, sites);
                    }
                    else if (value) // use method return value
                        fn_method->GetReturnValue().SetExprValue(value);
                }
            }
        }

        {
            // execute the exit expressions
	    ProfilerTimer pt1( "Block Exit Objects & Expressions", __FILE__, __LINE__, GetTitle() );
            ExecSetupExprs (ExitExpr, sites);

            // execute the exit objects
            ev_RunTime.ExecuteBlockSetup (index+1, Exit, true);
            ExecSetupObjects (Exit);
	}
        Count++;
        loop.Done (tr_sp->reset_flag != EVs_RUN_MODE);
    }
    while (loop.Continue());

    // update the object result for the executed sites
    for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
    {
        int bl_rslt = GetResult(site);
        int ordered_rslt = OrderedResult(bl_rslt);

        if (ordered_rslt > OrderedResult(obj_result[site]))
            obj_result[site] = bl_rslt;

        // remove the failing site if necessary
        if (FAILING_RESULT(ordered_rslt) && (GetContinueOnFail(site) == 0))
            active_sites.RemoveSite(site);
    }

    // jam all sites not executed
    // (doing it this way is faster for the common case - all were executed, nothing jammed)
    sites = EV_CURTP->GetEnabledSites() & ~sites;
    if (sites.NumberOfSites() > 0) Result.Jam ((int)NO_TEST, sites);

    return;

} // EVET_Block::Execute */

void EVET_Block::Execute (EVO_FlowNode *fn,
			  const ev_SiteInfo& active_sites,
			  ev_multi_int32& cumulative_block_result,
			  ev_BlockExecInfo &exec_info)
{
    // bypass normal access methods (where possible) for the sake of speed
    // perform block timing
    EVET_Timers bt(Parent->Timing, BlockTimers);

    // clear the old method return value
    boolean returns_tm_rslt = FALSE;
    Expr *value = Value.dref();
    if (value)
    {
        returns_tm_rslt = EVO_Test::IsTmRslt(value);
        if (returns_tm_rslt) value->Jam((int)NO_TEST);
        else                 value->Jam(TR_NO_FLOAT);
    }

    // This block needs to be executed for all the active_sites.
    // Ignore the enable.
    ev_SiteInfo sites = active_sites;
    if (sites.NumberOfSites() <= 0)
    {
	// set the block result to NO_TEST
        Result.Jam (TR_NO_FLOAT);
        Result.Jam ((int)NO_TEST);
        return;
    }

    ev_SiteIterator site_loop(sites);
    ev_SiteNumber site;
    boolean first_phase = ((exec_info.PhaseNumber == 0) || (exec_info.PhaseNumber == 1)) ? TRUE : FALSE;
    boolean last_phase =  ((exec_info.PhaseNumber == 0) || (exec_info.PhaseNumber == NumPhases())) ? TRUE : FALSE;

    if (last_phase) {
	// clear any old results - this should be done only in last phase since the results
	// are processed in last phase only. Unjamming the Result in any other phase is incorrect.
	// (don't do an UnJam unless necessary, since it forces a reparse,
	// which is expensive)
	if (Result.IsStatusFlagSet(JAMMED))
	{
	    Result.Jam (TR_NO_FLOAT);
	    Result.UnJam();
	}
    }

    // get the method pointer from the flownode
    // so the output arguments can be correctly stored
    int block_index = GetIndex();
    evm_BaseTestMethod *fn_method = FlowNodeGetMethod(fn, block_index);
    int index = block_index << 1;
    
    // determine if we are using the block simulated value
    Expr *sim_value = NULL;
    if (last_phase && EVO_Test::IsSimulator() && (!SimValue.IsNull()))
    {
        const char *str = SimValue->GetString();
        if (str && *str)
        {
            if (returns_tm_rslt)
            {
                for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
                {
                    if (SimValue->GetIntValue(site) != (int)FLOW_SIM_OFF)
                    {
                        sim_value = GetSimValueExpr();
                        break;
                    }
                }
            }
            else
                sim_value = GetSimValueExpr();
        }
    }

    // cache the test argument list for calculating block value later
    EV_TAMidParam** tas = NULL;
    int num_tas = 0;
    if (last_phase) {
	if (value && (Method->GetResultType() == EXPR_NONE))
	{
	    num_tas = GetArgStructListSize();
	    if (num_tas > 0) tas = GetArgStructListFromStack(num_tas);
	}
    }

    // Execute the block
    {
        // reset the list of sites to what's enabled for the block
        EVO_ETest::SetActiveSites (sites);

	// Execute entry objects & expressions in first phase only.
	if (first_phase)
	{
            {
                // execute the entry objects
	        ProfilerTimer pt1( "Block Entry Objects & Expressions", __FILE__, __LINE__, GetTitle() );
	        ev_RunTime.ExecuteBlockSetup (index, Entry);
	        ExecSetupObjects (Entry);

	        // execute the entry expressions
	        ExecSetupExprs (EntryExpr, sites);
	    }
	}

        // execute the method itself
        if (fn_method)
        {
            boolean initialized = FALSE;
	    if (first_phase)
	    {
		if (LoadFields(fn, fn_method, sites))
		{
		    // make sure all the sites being executed
		    // have been ParamChecked and initialized
		    initialized = fn_method->AreInitSites(sites);
		    if (!initialized)
		    {
		        boolean param_check_result;
                        boolean initialize_result;
                        {
                            ProfilerTimer pt1( "ParamCheck", __FILE__, __LINE__, GetTitle() );
                            param_check_result = ExecParamCheck(fn_method);
                        }
                        {
                            ProfilerTimer pt1( "Initialize", __FILE__, __LINE__, GetTitle() );
                            initialize_result = ExecInitialize(fn_method, sites);
		        }
                        initialized = param_check_result && initialize_result;
			if (!initialized)
			{
			    if (HasArgErrors())
			    {
				Result.Jam ((int)PARAM_FAIL, sites);
				ParamCheckError (fn, ERR_CONTINUE);
			    }
			}
		    }
		}
	    }
	    else {
		// we reached here only when the previous phases executed w.o errors
		initialized = TRUE;	
	    }

            // execute the initialized sites
            if (initialized)
            {
                ProfilerTimer pt1( "Execute", __FILE__, __LINE__, GetTitle() );
                if (!Execute(fn_method))
                {
                    if (HasArgErrors())
                    {
                        Result.Jam ((int)PARAM_FAIL, sites);
                        ParamCheckError (fn, ERR_CONTINUE);
                    }
                }
                else if ((last_phase) && (UnLoadFields(fn_method)))
                {
                    if (sim_value)
                    {
                        if (returns_tm_rslt)
                        {
							long result;
                            ev_multi_int32 sim_rslt;
                            for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
                            {
                                sim_rslt[site] = sim_value->GetIntValue(site);
                                LTXC::Cosmos::lrand48_r(&result);
                                int rand_value = result % 100;
                                switch ((tm_rslt)sim_rslt[site])
                                {
                                  case RANDOM_PASS_25 : sim_rslt[site] = RANDOM_PASS(rand_value, 25); break;
                                  case RANDOM_PASS_50 : sim_rslt[site] = RANDOM_PASS(rand_value, 50); break;
                                  case RANDOM_PASS_75 : sim_rslt[site] = RANDOM_PASS(rand_value, 75); break;
                                  case RANDOM_PASS_90 : sim_rslt[site] = RANDOM_PASS(rand_value, 90); break;
                                  case FLOW_SIM_OFF :   sim_rslt[site] = NO_TEST;                     break;
                                  default: break;
                                }
                            }
                            value->Jam (sim_rslt, sites);
                        }
                        else
                            value->Jam (*sim_value, sites);
                    }
                    else if (tas) // derive value from test arguments
                    {
                        // update the value for the executed sites
                        ev_multi_int32 bl_value;
                        for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
                        {
                            bl_value[site] = (int)NO_TEST;
                            int ordered_value = OrderedResult(bl_value[site]);
                            int test_result, ordered_result;
                            for (int ii=0; ii < num_tas; ii++)
                            {
                                test_result = tas[ii]->get_test_rslt_ptr()->GetIntValue(site);
                                ordered_result = OrderedResult(test_result);
                                if (ordered_result > ordered_value)
                                {
                                    bl_value[site] = test_result;
                                    ordered_value = ordered_result;
                                }
                            }
                        }
                        value->Jam (bl_value, sites);
                    }
                    else if (value) // use method return value
                        fn_method->GetReturnValue().SetExprValue(value);
                }
            }
        }

	// Execute exit objects and expressions in last phase only.
	if (last_phase)
	{
            {
	        // execute the exit expressions
	        ProfilerTimer pt1( "Block Exit Objects & Expressions", __FILE__, __LINE__, GetTitle() );
	        ExecSetupExprs (ExitExpr, sites);

	        // execute the exit objects
	        ev_RunTime.ExecuteBlockSetup (index+1, Exit, true);
	        ExecSetupObjects (Exit);
	    }
	}
	
	if (first_phase) {
	    Count++;
	}
    }

    // update the cumulative_block_result for the executed sites
    for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
    {
        int bl_rslt = GetResult(site);
        int ordered_rslt = OrderedResult(bl_rslt);

        if (ordered_rslt > OrderedResult(cumulative_block_result[site]))
            cumulative_block_result[site] = bl_rslt;
    }

    // jam all sites not executed
    // (doing it this way is faster for the common case - all were executed, nothing jammed)
    sites = EV_CURTP->GetEnabledSites() & ~sites;
    if (sites.NumberOfSites() > 0) Result.Jam ((int)NO_TEST, sites);

    return;

} // EVET_Block::Execute */

boolean EVET_Block::Execute (evm_BaseTestMethod *fn_method)
{
    // bypass normal access methods (where possible) for the sake of speed
    boolean success = FALSE;
    BlockStatus &= ~EVET_HAS_ARG_ERRORS;

    TR_DEBUG2 (GHOST, BIT_13, FALSE,
               "EVET_Block::Execute: Executing '%s.%s'",
               Parent->GetFullName(), GetFullTitle());
    evm_ReturnValue rval = fn_method->ExecuteWrapper();
    success = (tr_sp->reset_flag == EVs_RUN_MODE) && !HasArgErrors();
    if (success) fn_method->SetReturnValue (rval);

    return success;

} // EVET_Block::Execute */

void EVET_Block::ExecInitialize (EVO_FlowNode *fn, const ev_SiteInfo& active_sites)
{
    // bypass normal access methods (where possible) for the sake of speed
    // perform block timing
    EVET_Timers bt(Parent->Timing, BlockTimers);

    // only continue if at least one site is enabled for the block
    ev_SiteInfo sites = GetEnable (active_sites);
    if (sites.NumberOfSites() <= 0) return;

    // get the method pointer from the flownode
    // so the output arguments can be correctly stored
    int block_index = GetIndex();
    evm_BaseTestMethod *fn_method = FlowNodeGetMethod (fn, block_index);
    int index = block_index << 1;

    // reset the list of sites to what's enabled for the block
    EVO_ETest::SetActiveSites (sites);

    // execute the entry levels objects (not microflows, per LTXun19575)
    ev_RunTime.ExecuteBlockSetup (index, Entry);

    // execute the method itself
    if (fn_method)
    {
        fn_method->ClearInitSites();
        if (LoadFields(fn, fn_method, sites))
        {
            if (ExecParamCheck(fn_method) && ExecInitialize(fn_method, sites))
                UnLoadFields (fn_method);
            else if (HasArgErrors())
                ParamCheckError (fn, ERR_ADVISORY);
        }
    }

    // execute the exit levels objects (not microflows, per LTXun19575)
    ev_RunTime.ExecuteBlockSetup (index+1, Exit, true);

    return;

} // EVET_Block::ExecInitialize */

boolean EVET_Block::ExecInitialize (evm_BaseTestMethod *fn_method, ev_SiteInfo& active_sites)
{
    // bypass normal access methods (where possible) for the sake of speed
    boolean success = FALSE;
    BlockStatus &= ~EVET_HAS_ARG_ERRORS;

    TR_DEBUG2 (GHOST, BIT_13, FALSE,
               "EVET_Block::ExecInitialize: Initializing '%s.%s'",
               Parent->GetFullName(), GetFullTitle());
    ev_SiteInfo &ld_sites = EV_CURTP -> GetLoadedSites();
    if (ld_sites != active_sites)
	EVO_ETest::SetActiveSites(ld_sites);
    fn_method->MakeReady (evm_BaseTestMethod::EVt_POST_ON_LOAD);
    success = (tr_sp->reset_flag == EVs_RUN_MODE) && !HasArgErrors();
    if (ld_sites != active_sites)
	EVO_ETest::SetActiveSites(active_sites);
    if (success && fn_method->Invariant()) fn_method->AddInitSites (active_sites);

    return success;

} // EVET_Block::ExecInitialize */

void EVET_Block::ExecParamCheck (EVO_FlowNode *fn, ev_SiteInfo& active_sites)
{
    // bypass normal access methods (where possible) for the sake of speed
    // perform block timing
    EVET_Timers bt(Parent->Timing, BlockTimers);

    // only continue if at least one site is enabled for the block
    ev_SiteInfo sites = GetEnable (active_sites);
    if (sites.NumberOfSites() <= 0) return;

    // get the method pointer from the flownode
    // so the output arguments can be correctly stored
    int block_index = GetIndex();
    evm_BaseTestMethod *fn_method = FlowNodeGetMethod (fn, block_index);

    // reset the list of sites to what's enabled for the block
    EVO_ETest::SetActiveSites (sites);

    // execute the method itself
    if (fn_method)
    {
        fn_method->ClearInitSites();
        if (LoadFields(fn, fn_method, sites))
        {
            if (ExecParamCheck(fn_method, TRUE)) // force it to get called
                UnLoadFields (fn_method);
        }
    }

} // EVET_Block::ExecParamCheck */

boolean EVET_Block::ExecParamCheck (evm_BaseTestMethod *fn_method, boolean force)
{
    // bypass normal access methods (where possible) for the sake of speed
    boolean success = TRUE;
    BlockStatus &= ~EVET_HAS_ARG_ERRORS;

    int32 pcheck = EV_CURTP->GetParamCheck();
    if (force || (pcheck == 0) || (pcheck == 4))
    {
        TR_DEBUG2 (GHOST, BIT_13, FALSE,
                   "EVET_Block::ExecParamCheck: Parameter checking '%s.%s'",
                   Parent->GetFullName(), GetFullTitle());
        // param check can return FALSE (parameter error)
        // without logging specific parameter errors,
        // so mark the block "bad" if it does
        if (!fn_method->ParamCheck()) LogParamError();
        success = (tr_sp->reset_flag == EVs_RUN_MODE) && !HasArgErrors();
    }

    return success;

} // EVET_Block::ExecParamCheck */

void EVET_Block::ParamCheckError (EVO_FlowNode *fn, Severity sev)
{
    char errmsg[1024];
    sprintf (errmsg,
             "Method '%s' returned a parameter check failure for block '%s'"
             "\nTest object: %s, Flow node: %s",
             GetMidName(), GetFullTitle(),
             Parent->GetFullName(), fn->GetFullName());
    tr_error_handler (sev, TEST_METHOD, ERR_TR, "ERROR_1_STR",
                      0, __FILE__, __LINE__, errmsg);

} // EVET_Block::ParamCheckError */

void EVET_Block::LogParamError (const char *error_str, const char *arg_name, int index)
{
    LogParamError();

    for (int arg=0, size=GetNumArgs(); arg < size; arg++)
    {
        if (strcmp(ArgNames[arg].GetString(), arg_name) == 0)
        {
            int len = GetArrayArgLen(arg);
            if (len >= 0)
            {
                if ((index >= 0) && (index < len))
                    ArgErrors[arg][index].strcpy (error_str, BASE_SHARED_SHMINFO);
                else
                    for (int ii=0; ii < len; ii++)
                        ArgErrors[arg][ii].strcpy (error_str, BASE_SHARED_SHMINFO);
            }
            else
                ArgErrors[arg][0].strcpy (error_str, BASE_SHARED_SHMINFO);

            break;
        }
    }

} // EVET_Block::LogParamError */

void EVET_Block::LogParamError()
{
    if (!HasArgErrors())
    {
        ClearArgErrors();
        BlockStatus |= EVET_HAS_ARG_ERRORS;
    }

} // EVET_Block::LogParamError */

void EVET_Block::ExecSetupObjects (BasePtrArray &array)
{
    // bypass normal access methods (where possible) for the sake of speed
    int last_obj = array.LargestDefined();
    if (last_obj < 0) return;

    boolean status = TRUE;
    BaseSymbol *bb;

    for (int ii=0;
         (ii <= last_obj) && (tr_sp->reset_flag == EVs_RUN_MODE) && status;
         ii++)
    {
        bb = array[ii].dref();
        if (bb && (bb->GetType() == EV_MICRO_FLOW)) status = bb->Execute();
    }

    if (!status)
    {
        extern void BasicSoftReset();
        EV_WARNING2 (status,
                     "Block object %s %s was unable to execute properly,\n"
                     "Halting execution and resetting the device",
                     ev_GetTypeStr(bb->GetType()), bb->GetName());
        BasicSoftReset();
    }

} // end EVET_Block::ExecSetupObjects */

void EVET_Block::ExecSetupExprs (ev_ArrayOfExpr &array, ev_SiteInfo &active_sites)
{
    // bypass normal access methods (where possible) for the sake of speed
    int last_expr = array.LargestDefined();
    if (last_expr < 0) return;

    ev_SiteIterator site_loop(active_sites);
    ev_SiteNumber site;

    int ii;
    Expr *ee;

    for (site=site_loop.Start(); !site_loop.Done(); site=site_loop.Next())
    {
        for (ii=0; (ii <= last_expr) && (tr_sp->reset_flag == EVs_RUN_MODE); ii++)
        {
            ee = array.GetElement (ii);
            if (ee) (void)ee->GetValue (site);
        }
    }

} // end EVET_Block::ExecSetupExprs */

int EVET_Block::NumPhases()
{
    EVO_TMMid *mid = Method.dref();
    if (mid != NULL)
	return mid->NumPhases();
  
    return 0;
} // end EVET_Block::NumPhases */

int EVET_Block::OrderedResult (int val)
{
    switch (val)
    {
      case NO_TEST :   return 0;
      case PASS :      return 1;
	case TR_NO_INT : return FAILING_RESULT_MAX;
    }

    int result = FAILING_RESULT_MIN+val;
    return FAILING_RESULT(result) ? result : FAILING_RESULT_MAX;

} // end EVET_Block::OrderedResult */

#endif



///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object Context Execution Class, EVET_Context,
// was moved to Test.cxx and renamed to EVO_TestContext 
// in the UTL project on 8/19/2008
//
///////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object - CONSTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////

EVO_ETest::EVO_ETest()
  : EVO_Test (EV_ETEST),
    Blocks (BASE_SHARED_SHMINFO),
    Looping (FALSE),
    MaxLoops (*this, GetSharedString(EVET_MAX_LOOPS_EXPR)),
    Loop (*this, GetSharedString(EVET_LOOP_EXPR)),
    Timing (FALSE),
    ExecBlockIndex (EVET_EXEC_ALL_BLOCKS),
    CurFlowNode(),
    TransactionCount(0),
    Characterizing (FALSE),
    AltMethods (NULL),
    Internal (0)
{
    CHECK_SHM_SEM;
    Init();
    CheckDefaults();

} // EVO_ETest::EVO_ETest */

EVO_ETest::EVO_ETest (boolean)
  : EVO_Test (EV_ETEST),
    Blocks (BASE_SHARED_SHMINFO),
    Looping (FALSE),
    MaxLoops(),
    Loop(),
    Timing (FALSE),
    ExecBlockIndex (EVET_EXEC_ALL_BLOCKS),
    CurFlowNode(),
    TransactionCount(0),
    Characterizing (FALSE),
    AltMethods (NULL),
    Internal (0)
{
    SetReserved();
    SetStatus (EVO_SymStatus::NoRename);

} // EVO_ETest::EVO_ETest */

EVO_ETest::EVO_ETest (const char* name)
  : EVO_Test (name, EV_ETEST),
    Blocks (BASE_SHARED_SHMINFO),
    Looping (FALSE),
    MaxLoops (*this, GetSharedString(EVET_MAX_LOOPS_EXPR)),
    Loop (*this, GetSharedString(EVET_LOOP_EXPR)),
    Timing (FALSE),
    ExecBlockIndex (EVET_EXEC_ALL_BLOCKS),
    CurFlowNode(),
    TransactionCount(0),
    Characterizing (FALSE),
    AltMethods (NULL),
    Internal (0)
{
    CHECK_SHM_SEM;
    Init();
    CheckDefaults();

    CheckNullReplace();

} // EVO_ETest::EVO_ETest */

EVO_ETest::EVO_ETest (const EVO_ETest& test)
  : EVO_Test (test),
    Blocks (BASE_SHARED_SHMINFO),
    Looping (test.Looping),
    MaxLoops (test.MaxLoops, *this, GetSharedString(EVET_MAX_LOOPS_EXPR)),
    Loop (test.Loop, *this, GetSharedString(EVET_LOOP_EXPR)),
    Timing (test.Timing),
    ExecBlockIndex (EVET_EXEC_ALL_BLOCKS),
    CurFlowNode(),
    TransactionCount(test.TransactionCount),
    Characterizing (FALSE),
    AltMethods (NULL),
    Internal (test.Internal)
{
    CHECK_SHM_SEM;

    // duplicate the blocks
    for (int ii=0, last=test.GetLastBlock(); ii <= last; ii++)
        AllocBlock (ii, FALSE, test.GetBlock(ii));

    CheckDefaults();

} // EVO_ETest::EVO_ETest */


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object - DESTRUCTOR
//
///////////////////////////////////////////////////////////////////////////////

EVO_ETest::~EVO_ETest()
{
    for (int ii=GetLastBlock(); ii >= 0; ii--) DeleteBlock(ii, FALSE);
    ClearResultPtr();

} // EVO_ETest::~EVO_ETest */


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object - PUBLIC METHODS
//
///////////////////////////////////////////////////////////////////////////////

boolean EVO_ETest::AllowCxxMethods (EVO_TMMid *mid)
{
    // cache the check once (faster)
    static char *env = getenv("LTX_INTERNAL_USE_ONLY_ALLOW_C++_METHODS");

    boolean allow = (env != NULL);
    if (!allow)
    {
        // be careful when adding to this list
        // once you add something to the list, you can probably never remove it
        static const char* allow_list[] = { "Tcal", NULL };

        if (mid)
        {
            // check if specific C++ method is allowed
            CHECK_SHM_SEM;
            for (int ii=0; !allow && allow_list[ii]; ii++)
                allow = (strcmp(allow_list[ii], mid->GetName()) == 0);
        }
        else
        {
            // check if any C++ methods are allowed
            allow = (allow_list[0] != NULL);
        }
    }
    return allow;

} // EVO_ETest::AllowCxxMethods */


EVET_Block* EVO_ETest::AppendBlock (int index, EVET_Block *block)
{
    CHECK_SHM_SEM;
    if (index == EVET_APPEND_TO_END) index = GetLastBlock();
    EVET_Block *new_block = AllocBlock(index+1, TRUE, block);
    if (new_block) {
      ObjectChanged();
      NotifyCTestsOfChange(BLOCK_INSERTED, index+1);
    }
    return new_block;

} // EVO_ETest::AppendBlock */

EVET_Block* EVO_ETest::AddOrGetBlock (int index, EVET_Block *block)
{
    EVET_Block *old_block = GetBlock(index);
    EVET_Block *new_block = AllocBlock(index, FALSE, block);
    if (new_block != old_block) {
      ObjectChanged();
      NotifyCTestsOfChange(BLOCK_INSERTED, index);
    }
    return new_block;

} // EVO_ETest::AddOrGetBlock */

void EVO_ETest::DeleteBlock (int index, boolean notify)
{
    EVET_Block *block = GetBlock(index);
    if (block)
    {
        // Block miscellaneous queued events during the deletion.
        // A notification will be sent when it's done.
        BlockObjQueuedEvents block_queue(this);

        delete block;
        Blocks.Zap (index);
        Blocks.Squeeze (index);
        RenumberBlocks (index);
        ObjectChanged (notify);
        NotifyCTestsOfChange(BLOCK_DELETED, index);
    }

} // EVO_ETest::DeleteBlock */

EVET_Block* EVO_ETest::GetBlock (int index) const
{
    EV_ASSERT1 (index >= 0, "EVO_ETest::GetBlock: index = %d", index);

    CHECK_SHM_SEM;
    return Blocks[index].dref();

} // EVO_ETest::GetBlock */

EVET_Block* EVO_ETest::GetBlock (const char *title) const
{
    if (title)
    {
        for (int ii=0, last=GetLastBlock(); ii <= last; ii++)
        {
            EVET_Block *block = GetBlock(ii);
            if (block && (strcmp(title, block->GetFullTitle()) == 0))
                return block;
        }
    }

    return NULL;

} // EVO_ETest::GetBlock */

int EVO_ETest::GetLastBlock() const
{
    CHECK_SHM_SEM;
    return Blocks.LargestDefined();

} // EVO_ETest::GetLastBlock */

void EVO_ETest::SetExecBlockIndex (int index)
{
    CHECK_SHM_SEM;
    ExecBlockIndex = index;

} // EVO_ETest::SetExecBlockIndex */

int EVO_ETest::GetExecBlockIndex() const
{
    CHECK_SHM_SEM;
    return ExecBlockIndex;

} // EVO_ETest::GetExecBlockIndex */


Expr* EVO_ETest::GetMaxLoopsExpr() const
{
    CHECK_SHM_SEM;
    return (Expr *)&MaxLoops;

} // EVO_ETest::GetMaxLoopsExpr */


Expr* EVO_ETest::GetLoopExpr() const
{
    CHECK_SHM_SEM;
    return (Expr *)&Loop;

} // EVO_ETest::GetLoopExpr */


void EVO_ETest::NeedsResync (BaseSymbol *old_mid)
{
    for (int ii=0, last=GetLastBlock(); ii <= last; ii++)
    {
        EVET_Block *block = GetBlock(ii);
        if (block) block->NeedsResync (old_mid);
    }

} // EVO_ETest::NeedsResync */


void EVO_ETest::NeedsParamCheck()
{
    for (int ii=0, num=NumAncestors(); ii < num; ii++)
    {
        BaseStatusObj *ancestor = GetAncestor(ii);
        if (ancestor && (ancestor->GetType() == EV_SHARED_FLOWNODE))
        {
            EVO_SharedFlowNode *node = (EVO_SharedFlowNode *)ancestor;
            if (node->GetExecuteObj() == this) node->MarkMidsAsDirty();
        }
    }

} // EVO_ETest::NeedsParamCheck */


void EVO_ETest::ResetPortExpr (int port)
{
    CHECK_SHM_SEM;
    const char *str = NULL;
    ClearPortPtr (port);

    if (port == 0)
        str = ".Result = tm_rslt:PASS OR NOT TestProgData.evFastBinning";
    else if (port == 1)
        str = "TRUE";

    if (str)
    {
        Expr *expr = AllocPort (port);
        if (expr) expr->Change (str);
    }

} // EVO_ETest::ResetPortExpr */


///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object - PRIVATE METHODS
//
///////////////////////////////////////////////////////////////////////////////

void EVO_ETest::DebugDump__vtl (FILE *file, unsigned int indent,
                                const char *) const
{
    int ii, size;

    EVO_Test::DebugDump__vtl (file, indent);

    fprintf (file, "%sDebugDump of %s, %s:\n", Indent(indent),
             EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

    // Implement debug dump of every member data here
    fprintf (file, "%sMaxLoops: %s\n", Indent(indent+1), EV_NS(MaxLoops.Id()));
    fprintf (file, "%sLoop: %s\n", Indent(indent+1), EV_NS(Loop.Id()));
    fprintf (file, "%sInternal: %#x\n", Indent(indent+1), Internal);

    for (ii=0, size=GetNumBlocks(); ii < size; ii++)
    {
        fprintf (file, "%sBlocks[%d]:\n", Indent(indent+1), ii);
        GetBlock(ii)->DebugDump (file, indent+2);
        fprintf (file, "%sEnd of Blocks[%d]\n", Indent(indent+1), ii);
    }

    fprintf (file, "%sEnd of DebugDump of %s, %s\n",
             Indent(indent), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));

} // EVO_ETest::DebugDump__vtl */

void EVO_ETest::SetExprChange__vtl (const EVO_Status &status, const Expr *expr)
{
    // bypass normal access methods (where possible) for the sake of speed
    TR_DEBUG3 (TEST_SUPPORT, BIT_0, FALSE,
               "EVO_ETest::SetExprChange__vtl[%d]: status: '%s', expr: '%s'",
               getpid(), status.Print(), EV_NS(expr->GetName(0, TRUE)));
    if (status.IsChangeBitSet(EVO_Status::ChangedExpr))
    {
        int block_index = expr->GetParentLookupId() - 1;
        TR_DEBUG2 (TEST_SUPPORT, BIT_1, FALSE,
                   "EVO_ETest::SetExprChange__vtl[%d]: block_index: %d",
                   getpid(), block_index);
        if ((block_index >= 0) && (block_index != TR_NO_INT) &&
            (block_index <= Blocks.LargestDefined()))
        {
            TR_DEBUG3 (TEST_SUPPORT, BIT_2, FALSE,
                       "EVO_ETest::SetExprChange__vtl[%d]: notifying block '%s.%s'",
                       getpid(), GetFullName(), GetTitle(block_index));
            if (status.IsChangeBitSet(EVO_Status::ChangedExpr)) {
              Blocks[block_index]->NeedsParamCheck();

              //these 2 change notifications are gone in Unison
              /*
              // Always notify our CTest parent if an argument changed so that its
              // flownodes will also set their methods as dirty
              NotifyCTestsOfChange(BLOCK_ARG_CHANGED, block_index);

              // The block's enable expression is a special case that gets an
              // additional notification to CTest parents
              if (Blocks[block_index]->GetEnableExpr() == expr)
                NotifyCTestsOfChange(BLOCK_ENABLE_CHANGED, block_index);
              */
            }
        }
    }
}


EVO_Test* EVO_ETest::Clone__vtl()
{
    return new(BASE_SHARED_SHMINFO) EVO_ETest(*this);

} // EVO_ETest::Clone__vtl */


boolean 
EVO_ETest::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
   return ((sessionType == EVX_UNISON_SESSION_TYPE) ? false : true);
}


boolean EVO_ETest::FindAndReplace__vtl (const BaseStatusObj *old_symbol,
                                        const BaseStatusObj *new_symbol)
{
    boolean found = FALSE;

    for (int ii=0, last=GetLastBlock(); !found && (ii <= last); ii++)
    {
        EVET_Block *block = GetBlock(ii);
        if (block) found = block->FindAndReplace (old_symbol, new_symbol);
    }

    return found;

} // EVO_ETest::FindAndReplace__vtl */

boolean EVO_ETest::ResyncToMid__vtl (BaseSymbol *new_mid, boolean &report_errors)
{
    boolean found = FALSE;

    for (int ii=0, last=GetLastBlock(); ii <= last; ii++)
    {
        EVET_Block *block = GetBlock(ii);
        if (block) found = block->ResyncToMid(new_mid, report_errors) || found;
    }

    return found;

} // EVO_ETest::ResyncToMid__vtl */


const char* EVO_ETest::GetTitle__vtl (int index) const
{
    CHECK_SHM_SEM;

    EVET_Block *block = GetBlock(index);
    return block ? block->GetFullTitle() : "";

} // EVO_ETest::GetTitle__vtl */


void EVO_ETest::Init()
{
    //
    // initialize expression attributes
    //

    Expr *result = NewArgExpr (EXPR_ENUM, EVT_RESULT_DEFAULT_TYPE, FALSE,
                               GetSharedString(EVT_RESULT_EXPR));
    result->FixType (result->GetExprTypeEvaluate()); // don't allow type to change
    result->Jam (EVT_RESULT_DEFAULT_VALUE);
    PutResultPtr (result);

    SetExprAttributes (MaxLoops, EXPR_INTEGER, NULL, TRUE);
    SetExprAttributes (Loop, EXPR_BOOLEAN, NULL, TRUE);

    //
    // create default port expressions
    //

    ResetPortExpr (0);
    ResetPortExpr (1);

} // EVO_ETest::Init */


void EVO_ETest::CheckDefault (Expr& expr, int jam_value)
{
    const char *str = expr.GetString();
    if (str == NULL || *str == '\0')
    {
        expr.Jam (jam_value);
        DEFAULT_EXPR (expr);
    }

} // EVO_ETest::CheckDefault */

void EVO_ETest::CheckDefault (Expr& expr, const char *value, boolean jam)
{
    const char *str = expr.GetString();
    if (str == NULL || *str == '\0')
    {
        if (value && *value)
        {
            if (jam) expr.Jam (value);
            else     expr.Change (value);
        }
        DEFAULT_EXPR (expr);
    }
    else if (!jam && value && (strcmp(value, str) == 0))
        DEFAULT_EXPR (expr);

} // EVO_ETest::CheckDefault */

void EVO_ETest::CheckDefaults()
{
    int ii, size;

    CheckDefault (MaxLoops, EVET_MAX_LOOPS_DEFAULT);
    CheckDefault (Loop, EVET_LOOP_DEFAULT);

    for (ii=0, size=GetNumBlocks(); ii < size; ii++)
    {
        EVET_Block *block = GetBlock(ii);
        if (block) block->CheckDefaults();
    }

} // EVO_ETest::CheckDefaults */


EVET_Block* EVO_ETest::AllocBlock (int index, boolean move,
                                   EVET_Block *block)
{
    EV_ASSERT1 (index >= 0, "EVO_ETest::AllocBlock: index = %d", index);

    if (move && (!Blocks[index].IsNull())) Blocks.Skootch (index);

    if (Blocks[index].IsNull())
    {
        // Block miscellaneous queued events during the operation.
        // A notification will be sent when it's done.
        BlockObjQueuedEvents block_queue(this);

        if (block)
            Blocks[index] = new (BASE_SHARED_SHMINFO) EVET_Block (*block, this);
        else
            Blocks[index] = new (BASE_SHARED_SHMINFO) EVET_Block (this);

        RenumberBlocks (index);
    }

    return Blocks[index].dref();

} // EVO_ETest::AllocBlock */

void EVO_ETest::RenumberBlocks (int start_index)
{
    for (int ii=GetLastBlock(); ii >= start_index; ii--)
    {
        EVET_Block *block = GetBlock(ii);
        if (block && (ii != block->GetIndex())) block->SetIndex(ii);
    }

} // EVO_ETest::RenumberBlocks */

void EVO_ETest::ObjectChanged (boolean notify)
{
    TransactionCount = ev_SystemAssignTransactionCount();
    if (notify) Notify (EV_CHANGE, (int16)getpid());

} // EVO_ETest::ObjectChanged */


// this returns the number of phases from the test method for the given block
int EVO_ETest::NumPhases__vtl(int whichBlock) const
{
  int numPhases = 0;
  
  if (whichBlock >=0  &&  whichBlock < NumBlocks()) {
    EVO_TMMid *mid = Blocks[whichBlock]->GetMid();
    if (mid != NULL)
      numPhases = mid->NumPhases();
  }
  
  return numPhases;
}


const char* EVO_ETest::GetBlockResultStr__vtl(int which, ev_ExprDisplayMode dm)
{
  Expr *expr = NULL;
  if (which >=0  &&  which < NumBlocks())
    expr = Blocks[which]->GetResultExpr();
  
  return expr ? expr->DisplayCell(dm) : "";
}

  
bool EVO_ETest::IsBlockEnabled__vtl(int which)
{
  if (which >=0  &&  which < NumBlocks()) {
    // return true if there is at least one site enabled for the given block
    ev_SiteInfo sites = Blocks[which]->GetEnable(EV_CURTP->GetLoadedSites());
    if (sites.NumberOfSites() > 0)
      return true;
  }
  
  return false;
}



boolean EVO_ETest::Execute__vtl()
{
#ifdef PHASE_EXEC_LIB

StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    // bypass normal access methods (where possible) for the sake of speed
    Region_Timer rt("EVO_ETest::Execute__vtl", __FILE__, __LINE__, this);
    int last_block;

    // get the list of sites for which to execute
    ev_SiteInfo exec_sites (EV_CURTP->GetEnabledSites());
    ev_SiteInfo active_sites (exec_sites);

    // determine the flownode in which we are executing and the entry point
    EVO_FlowNode *fn = GetFlowNode();
    evm_BaseTestMethod::TMFunction entry_point = GetEntryPoint();

    // check the pre-trigger
    DoTrigger (EV_TRIG_BEFORE);

    if (entry_point == evm_BaseTestMethod::EXECUTE)
    {
        Expr *result = GetResultPtr();

        // start the object loop
        EVET_Loop loop(&Looping, &MaxLoops, &Loop);
        loop.Start();
        do
        {
            // initialize the object result
            ev_multi_int32 obj_result = (int)NO_TEST;

            // if looping and not on the first pass
            // temporarily release shared memory so others can grab it
            if (loop.GetCurrentLoop() > 0)
            {
                active_sites = exec_sites;
                DoLoopNotify();
            }

            // execute all the test blocks until a reset occurs
            // or until the list of active sites is zero
            {
                ev_TM_LocalContext Globals;
                for (Globals.Column=0, last_block=Blocks.LargestDefined();
                     (Globals.Column <= last_block)
                         && (tr_sp->reset_flag == EVs_RUN_MODE)
                         && (active_sites.NumberOfSites() > 0);
                     Globals.Column++)
                {
                    Blocks[Globals.Column]->Execute (fn, active_sites, obj_result);
                }
            }

            SetTestCount();
            loop.Done (tr_sp->reset_flag != EVs_RUN_MODE);

            // reset active site list to what the object started with
            SetActiveSites (exec_sites);

            // update the overall object result
            result->Jam (obj_result, exec_sites);
        }
        while (loop.Continue());

        // diana, 1/2006, this global result expr is new in the ConcurrentTest project
        // if the user entered a global result expression, then it is determines
        // the test result instead of the block results above
        Expr* globResult = GetGlobalResultExpr();
        if (globResult != NULL)
          result->Jam(*globResult, exec_sites);
    }
    else if ((entry_point == evm_BaseTestMethod::MAKE_READY) &&
             (evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD))
    {
        // initialize all the test blocks until a reset occurs
        ev_TM_LocalContext Globals;
        for (Globals.Column=0, last_block=Blocks.LargestDefined();
             (Globals.Column <= last_block) && (tr_sp->reset_flag == EVs_RUN_MODE);
             Globals.Column++)
        {
            Blocks[Globals.Column]->ExecInitialize (fn, active_sites);
        }

        // reset active site list to what the object started with
        SetActiveSites (exec_sites);
    }

    // check the post-trigger
    DoTrigger (EV_TRIG_AFTER);
    return TRUE;
#else
    return FALSE;
#endif
} // EVO_ETest::Execute__vtl */

void EVO_ETest::ExecParamCheck__vtl()
{
#ifdef PHASE_EXEC_LIB
    // bypass normal access methods (where possible) for the sake of speed
    Region_Timer rt("EVO_ETest::ExecParamCheck__vtl", __FILE__, __LINE__, this);
    int last_block;

    // get the list of sites for which to execute
    ev_SiteInfo exec_sites (EV_CURTP->GetEnabledSites());
    ev_SiteInfo active_sites (exec_sites);

    EVO_FlowNode *fn = GetFlowNode();
    ev_TM_LocalContext Globals;
    for (Globals.Column=0, last_block=Blocks.LargestDefined();
         (Globals.Column <= last_block) && (tr_sp->reset_flag == EVs_RUN_MODE);
         Globals.Column++)
    {
        Blocks[Globals.Column]->ExecParamCheck (fn, active_sites);
    }

    // reset active site list to what the object started with
    SetActiveSites (exec_sites);

#endif
} // EVO_ETest::ExecParamCheck__vtl */


void EVO_ETest::LogParamError__vtl (const char *error_str,
                                    const char *arg_name,
                                    int index)
{
#if !defined(PHASE_EXEC_LIB)
  //error_str; arg_name; index;
#else
  
    int col = ev_RunTime.GetTMColumn();
    if (col >= 0) Blocks[col]->LogParamError (error_str, arg_name, index);

#endif
} // EVO_ETest::LogParamError__vtl */

void EVO_ETest::ExecuteBlock__vtl(ev_BlockExecInfo &exec_info,
                                  const ev_SiteInfo &active_sites,
                                  ev_multi_int32 &cumulative_block_result)
{
#if !defined(PHASE_EXEC_LIB)
  //exec_info; active_sites; cumulative_block_result;
#else
  
    StackContext stkCtx(this);  // Push BaseSymbol ptr onto stack

    // bypass normal access methods (where possible) for the sake of speed
    Region_Timer rt("EVO_ETest::ExecuteBlock__vtl", __FILE__, __LINE__, this);

    // determine the flownode in which we are executing and the entry point
    EVO_FlowNode *fn = GetFlowNode();
    evm_BaseTestMethod::TMFunction entry_point = GetEntryPoint();

    // check the pre-trigger
    if (exec_info.FirstBlock == TRUE) {
	DoTrigger (EV_TRIG_BEFORE);
    }
    
    if (entry_point == evm_BaseTestMethod::EXECUTE)
    {
	// execute the requested test block
	{
	    ev_TM_LocalContext Globals;
	    Globals.Column = exec_info.BlockIndex;
	    if (Globals.Column <= Blocks.LargestDefined())
	    {
		Blocks[Globals.Column]->Execute (fn, active_sites, cumulative_block_result, exec_info);
	    }
	}
	
	if (exec_info.FirstBlock == TRUE) {
	    SetTestCount();
	}
    }
    else {
	/*  This function should not be called for MAKE_READY and STARTUP entry point. */
	EV_ASSERT2(0,"Illegal TestMethod entry point! %d (%s)", GetEntryPoint(), evm_BaseTestMethod::Name(GetEntryPoint()) );	
    }
    
    // check the post-trigger
    if ((exec_info.ForceReset == FALSE) && (exec_info.LastBlock == TRUE)) {
	DoTrigger (EV_TRIG_AFTER);
    }
#endif
} // EVO_ETest::ExecuteBlock__vtl */



void EVO_ETest::
InitResults__vtl()
{
#if defined(PHASE_EXEC_LIB)
    // Initialize the block results
    int num_blocks = NumBlocks();
    for (int bl_idx = 0; bl_idx < num_blocks; bl_idx++) {
	EVET_Block *block = GetBlock(bl_idx);
	if (block) {
	    Expr *block_result = block->GetResultExpr();
	    tr_assert (block_result != NULL);
            // diana, 11/06, spr 110795
            // The "TRUE" arg tells Jam to check the persistance so that if it is out
            // of date then this Jam will be forced to update the value of the
            // expression for the current context. If not passed in as true, and if
            // the value is already NO_TEST then the update would not be done and
            // subsequent GetValue calls could think the persistance is out of date
            // and change the value to TR_NO_FLOAT.
	    block_result -> Jam (NO_TEST, ev_AllSites, TRUE);
	}
    }
    // Initialize the test object results
    Expr *test_result = GetResultPtr ();
    tr_assert (test_result != NULL);
    test_result -> Jam (NO_TEST);
#endif
} // EVO_ETest::InitResults__vtl */


#if PHASE_EXEC_LIB

EVO_FlowNode* EVO_ETest::GetFlowNode()
{
    EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode();
    tr_assert (fn != NULL);
    CurFlowNode = *fn;
    EV_CURTP->SetActiveTest (this);
    return fn;

} // EVO_ETest::GetFlowNode */

#endif
