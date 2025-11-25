//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Fannie Ho
// Module: FlowNode.cxx
// Created: Oct 24, 1994
// Description: This file contains member functions of class
//              ev_InstanceExitPort, ev_SharedExitPort, EVO_FlowNode
//              and EVO_SharedFlowNode.
// History:
//   04-07-97  RST  Added AutoProfiler.
//   04/09/03  JT   Add a check if the method pointer being deleted is Cadence
//                  and we are in the middle of executed, don't delete.  This
//                  pointer will be deleted when unloading the program occurs.
//
#include <cinttypes> //32_to_64_porting
#include <UNO_TestGroup.hxx>

#include <Profiler/Region_Timer.hxx>
#include <RunTimeData.hxx>
#include <object_load.hxx>
#include <EVO_ExternalRef.hxx>

#include <EVO_CTest.hxx>

#include <UTL_UTest.h>
#include <UTL_BaseMid.h>

#include "EventsAPI.h"

const int NO_UIF_PREFERENCE = -1; 
const int NO_UIF_PORT = -1; 
const char* FLOWNODE_ACTION_EXPR	   = "Action";
const char* FLOWNODE_INTERVAL_TIME_EXPR	   = "IntervalTime";
const char* FLOWNODE_TESTID_EXPR	   = "TestId"; 
const char* FLOWNODE_PORTSELECT_EXPR	   = "PortSelect"; 
const char* FLOWNODE_BASEPERIOD_EXPR	   = "BasePeriod";
const char* FLOWNODE_LOCALRUNNUMBER_EXPR   = "LocalRunNumber";
const char* FLOWNODE_TRAVERSECOUNT_EXPR	   = "TraverseCount";
const char* FLOWNODE_CUMTRAVERSECOUNT_EXPR = "CumTraverseCount"; 
const char* FLOWNODE_ENABLE_EXPR = "Enable";

extern bool LtxUnitTestProgram;

namespace {
    const char *FlowNodeStr = "FlowNode";
    const char *PortStr     = "port";

    inline bool emptyStr(const char *str) { return (!str || *str == '\0'); }

    void CopyNumber(char *dest, int num, const char *data = NULL)
    {
	char buf[64];
	if (data == NULL)
	  sprintf(buf, "%d", num);
	else
	  sprintf(buf, "%s%d", data, num);
	strcat(dest, buf);
    }

    void CopyValidChars(char *dest, const char *src)
    {
      // copy valid characters
      for (int i = 0; i < strlen(src); ++i) {
	  char ch = src[i];
	  if (isalnum(ch) || ch == '_')
	      *dest++ = ch;
      }
      *dest = '\0';
    }

}

const char *EVO_FlowNode::GenerateNewName(const std::string &name, int &count)
    {
      // use the original name
      const char *orgName = name.c_str();
      if (!TR_FindSymbol(orgName))
        return EV_Buffer::Submit(orgName);

      // build a new name
      while (1) {
        char buf[1024];
        sprintf(buf, "%s_%d", orgName, ++count);
        if (!TR_FindSymbol(buf))
          return EV_Buffer::Submit(buf);
      }

      return 0;
    }

extern VIntArray *evH_PatternIdArray;	// Found in globals.cxx

inline
const SharedString* 
ev_InstanceExitPort::GetSharedString(const char* string)
{
        return EV_CURTP->GetSharedStringTable().Submit(EV_FLOWNODE, string);
}
inline
const SharedString* 
EVO_FlowNode::GetSharedString(const char* string) const
{
        return EV_CURTP->GetSharedStringTable().Submit(EV_FLOWNODE, string);
}
inline
const SharedString* 
EVO_SharedFlowNode::GetSharedString(const char* string)
{
        return EV_CURTP->GetSharedStringTable().Submit(EV_FLOWNODE, string);
}


/***************************************************************************
                  class ev_InstanceExitPort
 ***************************************************************************/

ev_InstanceExitPort::
ev_InstanceExitPort(EVO_FlowNode* parent, ev_SharedExitPort* shared) :
  BaseSharedObject(),
  FlowNodeParent(*parent),
  SharedExitPort(*shared),
  ActionExpr(*parent, GetSharedString(FLOWNODE_ACTION_EXPR)),
  IntervalTime(*parent, GetSharedString(FLOWNODE_INTERVAL_TIME_EXPR)),
  LocalRunNumber(*parent, GetSharedString(FLOWNODE_LOCALRUNNUMBER_EXPR)),
  TraverseCount(*parent, GetSharedString(FLOWNODE_TRAVERSECOUNT_EXPR)),
  CumulativeTraverseCount(*parent, GetSharedString(FLOWNODE_CUMTRAVERSECOUNT_EXPR))
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT2(parent != NULL && shared != NULL,
	       "ev_InstanceExitPort::ev_InstanceExitPort: "
	       "Both parent %08x and shared %08x can't be NULL",
	       parent, shared);
    TR_DEBUG3(FLOW_NODE, BIT_27, FALSE,
	      "ENTER ev_InstanceExitPort::ev_InstanceExitPort"
	      "(parent = %s, shared = %s): this = %s",
	      parent->Id(), shared->Id(), Id());
    
    IntervalTime.JamType("S");
    IntervalTime.SetOutputExpr();
    IntervalTime.Change("#");
    IntervalTime.Jam(0.0);
    IntervalTime.SetStatusFlag(FIXED_LIMITED_PERSISTANCE);
    IntervalTime.SetPersistance(PERSIST_DEVICE);
    LocalRunNumber.FixType(EXPR_INTEGER);
    LocalRunNumber.Change("0");
    TraverseCount.FixType(EXPR_INTEGER);
    TraverseCount.Change("0");
    CumulativeTraverseCount.FixType(EXPR_INTEGER);
    CumulativeTraverseCount.Change("0");
    
    TR_DEBUG0(FLOW_NODE, BIT_27, FALSE,
	      "EXIT ev_InstanceExitPort::ev_InstanceExitPort()");    
}

ev_InstanceExitPort::
~ev_InstanceExitPort()
{
    TR_DEBUG0(FLOW_NODE, BIT_27, FALSE,
	      "ev_InstanceExitPort::~ev_InstanceExitPort()");
}

void ev_InstanceExitPort::
PutSharedExitPort(ev_SharedExitPort* shared)
{
    EV_ASSERT0(shared != NULL,
	       "ev_InstanceExitPort::PutSharedExitPort: shared = NULL");
    TR_DEBUG2(FLOW_NODE, BIT_28, FALSE,
	      "ev_InstanceExitPort::PutSharedExitPort(shared = %s): this = %s",
	      shared->Id(), Id());
    
    SharedExitPort = *shared;
}

ev_SharedExitPort* ev_InstanceExitPort::
GetSharedExitPort()
{
    TR_DEBUG2(FLOW_NODE, BIT_28, FALSE,
	      "ev_InstanceExitPort::GetSharedExitPort(): "
	      "returning %X, this = %s",
	      SharedExitPort.dref(), Id());

    return SharedExitPort.dref();
}

void ev_InstanceExitPort::
SetAction(const char* action, boolean change_shared)
{
    EV_ASSERT0(action != NULL,
	       "ev_InstanceExitPort::SetAction: action = NULL");
    TR_DEBUG3(FLOW_NODE, BIT_29, FALSE,
	      "ev_InstanceExitPort::SetAction(action = %s, change_shared = %s): "
		  "this = %s",
	      action, BooleanName(change_shared), Id());

    if (change_shared == ev_True)
    	GetSharedExitPort()->PutActionStr(action);
    ActionExpr.Change(action);
}

const Expr* ev_InstanceExitPort::
GetActionExpr() const
{
    TR_DEBUG2(FLOW_NODE, BIT_29, FALSE,
	      "ev_InstanceExitPort::GetActionExpr(): returning %s, this = %s",
	      ActionExpr.Id(), Id());
    
    return &ActionExpr;
}

Expr* ev_InstanceExitPort::
GetIntervalTimeExpr()
{
    TR_DEBUG2(FLOW_NODE, BIT_29, FALSE,
	      "ev_InstanceExitPort::GetIntervalTimeExpr(): "
	      "returning %s, this = %s",
	      IntervalTime.Id(), Id());
    
    return &IntervalTime;
}

void ev_InstanceExitPort::
ResetIntervalTimeExpr()
{
    TR_DEBUG2(FLOW_NODE, BIT_29, FALSE,
          "ev_InstanceExitPort::ResetIntervalTimeExpr(): "
          "returning %s, this = %s",
          IntervalTime.Id(), Id());

    IntervalTime.Jam(0.0);
}

void ev_InstanceExitPort::
ChangeExprValue(Expr* expr, int value)
{
    EV_ASSERT0(expr != NULL,
	       "ev_InstanceExitPort::ChangeExprValue(): expr = NULL");
    TR_DEBUG3(FLOW_NODE, BIT_30, FALSE,
	      "ev_InstanceExitPort::ChangeExprValue(): "
	      "expr = %s, value = %d, this = %s",
	      expr->Id(), value, Id());
    int expr_value = (value == -1) ? expr -> GetIntValue () + 1 : value;
    expr -> Jam (expr_value);
}

void ev_InstanceExitPort::
SetLocalRunNumber(int run_number)
{
    EV_ASSERT1(run_number >= 0,
	       "ev_InstanceExitPort::SetLocalRunNumber: "
	       "Illegal run_number, has to be >= 0",
	       run_number);
    TR_DEBUG2(FLOW_NODE, BIT_30, FALSE,
	      "ev_InstanceExitPort::SetLocalRunNumber(run_number = %d): "
	      "this = %s",
	      run_number, Id());

    LocalRunNumber.Jam(run_number);
}

int ev_InstanceExitPort::
GetLocalRunNumber() const
{
    TR_DEBUG2(FLOW_NODE, BIT_30, FALSE,
	      "ev_InstanceExitPort::GetLocalRunNumber: "
	      "returning %d, this = %s",
	      LocalRunNumber.GetIntValue(), Id());
    
    return LocalRunNumber.GetIntValue();
}

int ev_InstanceExitPort::
GetSubFlowRunNumber() const
{
    int rval = FlowNodeParent->GetSubFlowRunNumber();

    TR_DEBUG2(FLOW_NODE, BIT_30, FALSE,
	      "ev_InstanceExitPort::GetSubFlowRunNumber(): "
	      "returning %d, this = %s",
	      rval, Id());
    
    return rval;
}

void ev_InstanceExitPort::
IncTraverseCount()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    int run_num = GetSubFlowRunNumber();
    if (GetLocalRunNumber() < run_num )
    {
	SetLocalRunNumber(run_num);
	SetTraverseCount(0);
    }
    ChangeExprValue(&TraverseCount);
    IncCumulativeTraverseCount();
    
    TR_DEBUG3(FLOW_NODE, BIT_31, FALSE,
	      "ev_InstanceExitPort::IncTraverseCount(): "
	      "TraverseCount after increment = %d, "
	      "CumulativeTraversCount after increment = %d, this = %s",
	      TraverseCount.GetIntValue(),
	      CumulativeTraverseCount.GetIntValue(), Id());
}

void ev_InstanceExitPort::
SetTraverseCount(int traverse_count)
{
    EV_ASSERT1(traverse_count >= 0,
	       "ev_InstanceExitPort::SetTraverseCount: "
	       "Illegal traverse_count %d, has to be >= 0",
	       traverse_count);
    
    TR_DEBUG2(FLOW_NODE, BIT_31, FALSE,
	      "ev_InstanceExitPort::SetTraverseCount(traverse_count = %d): "
	      "this = %s",
	      traverse_count, Id());

    ChangeExprValue(&TraverseCount, traverse_count);
}


void ev_InstanceExitPort::
IncCumulativeTraverseCount()
{
    ChangeExprValue(&CumulativeTraverseCount);

    TR_DEBUG2(FLOW_NODE, BIT_31, FALSE,
	      "ev_InstanceExitPort::IncCumulativeTraverseCount(): "
	      "CumulativeTraverseCount after increment = %d, this = %s",
              CumulativeTraverseCount.GetIntValue(), Id());
}

void ev_InstanceExitPort::
SetCumulativeTraverseCount(int traverse_count)
{
    EV_ASSERT1(traverse_count >= 0,
	       "ev_InstanceExitPort::SetCumulativeTraverseCount: "
	       "Illegal traverse_count %d, has to be >= 0",
	       traverse_count);
    TR_DEBUG2(FLOW_NODE, BIT_31, FALSE,
	      "ev_InstanceExitPort::SetCumulativeTraverseCount"
	      "(traverse_count = %d): this = %s",
	      traverse_count, Id());

    ChangeExprValue(&CumulativeTraverseCount, traverse_count);
}


void ev_InstanceExitPort::
PutChildState(int state, boolean connect)
{
    TR_DEBUG2(FLOW_NODE, BIT_8, FALSE,
	      "ev_InstanceExitPort::PutChildState(state = %d): this = %s",
	      state, Id());
    
    GetSharedExitPort()->PutChildState(state, connect);
}

void ev_InstanceExitPort::
DeleteChildState()
{
    TR_DEBUG1(FLOW_NODE, BIT_8, FALSE,
	      "ev_InstanceExitPort::DeleteChildstate(): this = %s",
	      Id());

    GetSharedExitPort()->DeleteChildState();
}

void ev_InstanceExitPort::
PutUIFPort(int value)
{
    TR_DEBUG2(FLOW_NODE, BIT_8, FALSE,
	      "ev_InstanceExitPort::PutUIFPort(value = %d): this = %s",
	      value, Id());

	GetSharedExitPort()->PutUIFPort(value);
}

int ev_InstanceExitPort::
GetUIFPort() const
{
	int rval = SharedExitPort->GetUIFPort();
    TR_DEBUG2(FLOW_NODE, BIT_8, FALSE,
	      "ev_InstanceExitPort::GetUIFPort(): returning %d, this = %s",
	      rval, Id());

	return rval;
}

void ev_InstanceExitPort::
DebugDump(FILE * file, unsigned int indent) const
{
	fprintf(file, "%sev_InstanceExitPort: %s\n", EV_NS(Indent(indent)), EV_NS(Id()));

	if (FlowNodeParent.dref() != NULL)
	    fprintf(file, "%sFlowNodeParent = %s\n",
		    EV_NS(Indent(indent+1)), EV_NS(FlowNodeParent->Id()));

	if (SharedExitPort.dref() != NULL)
	    fprintf(file, "%sSharedExitPort = %s\n",
		    EV_NS(Indent(indent+1)), EV_NS(SharedExitPort->Id()));
	    
	fprintf(file, "%sActionExpr = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(ActionExpr.Id()));
	
	fprintf(file, "%sIntervalTime = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(IntervalTime.Id()));
	
	fprintf(file, "%sLocalRunNumber = %s\t(SubFlowRunNumber = %d)\n",
		EV_NS(Indent(indent+1)), EV_NS(LocalRunNumber.Id()), GetSubFlowRunNumber());

	fprintf(file, "%sTraverseCount = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(TraverseCount.Id()));
	
	fprintf(file, "%sCumulativeTraverseCount = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(CumulativeTraverseCount.Id()));
}




/***************************************************************************
                      class ev_SharedExitPort
 ***************************************************************************/


ev_SharedExitPort::
ev_SharedExitPort(EVO_SharedFlowNode* parent) :
  BaseSharedObject(),
  SharedFlowNodeParent(*parent),
  ChildState(-1),
  ActionStr(),
  UIFPort(NO_UIF_PORT)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_24, FALSE,
	      "ev_SharedExitPort::ev_SharedExitPort(parent = %s): this = %s",
	      parent->Id(), Id());
}

ev_SharedExitPort::
ev_SharedExitPort(const ev_SharedExitPort& shared, EVO_SharedFlowNode* parent) :
  BaseSharedObject(),
  SharedFlowNodeParent(*parent),
  ChildState(shared.ChildState),
  ActionStr(shared.ActionStr, BASE_SHARED_SHMINFO),
  UIFPort(shared.UIFPort)
{
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_24, FALSE,
	      "ev_SharedExitPort::ev_SharedExitPort"
	      "(shared = %s, parent = %s): this = %s",
	      shared.Id(), parent->Id(), Id());
}

ev_SharedExitPort::
~ev_SharedExitPort()
{
    TR_DEBUG1(SHARED_FLOW_NODE, BIT_24, FALSE,
	      "ev_SharedExitPort::~ev_SharedExitPort(): this = %s",
	      Id());
    
    if (ActionStr.dref() != NULL)
	ActionStr.free();
}

EVO_SharedFlowNode* ev_SharedExitPort::
GetSharedFlowNodeParent()
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_25, FALSE,
	      "ev_SharedExitPort::GetSharedFlowNodeParent(): "
	      "returning %s, this = %s",
	      SharedFlowNodeParent->Id(), Id());

    return SharedFlowNodeParent.dref();
}

void ev_SharedExitPort::
PutChildState(int state, boolean connect)
{
    if ((state >= 0) && (ChildState == -1))
    {
	ChildState = state;

	EVO_SharedFlowNode* parent = GetSharedFlowNodeParent();
	if (connect == ev_True)
	    parent->Connect(ChildState);
    
	parent->IncTransactionCount(FN_EXITPORT_TC);
    }
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_26, FALSE,
	      "ev_SharedExitPort::PutChildState(state = %d): "
	      "ChildState = %d, this = %s",
	      state, ChildState, Id());
    
}

void ev_SharedExitPort::
DeleteChildState()
{
    if (ChildState != -1)
    {
	EVO_SharedFlowNode* parent = GetSharedFlowNodeParent();
	parent->Disconnect(ChildState);
	parent->IncTransactionCount(FN_EXITPORT_TC);
	ChildState = -1;
    }
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_26, FALSE,
	      "ev_SharedExitPort::DeleteChildState(): "
	      "ChildState = %d, this = %s",
	      ChildState, Id());
}

int ev_SharedExitPort::
GetChildState() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_26, FALSE,
	      "ev_SharedExitPort::GetChildState(): returning %d, this = %s",
	      ChildState, Id());
    return ChildState;
}

void ev_SharedExitPort::
PutActionStr(const char* action)
{
    EV_ASSERT0(action != NULL,
	       "ev_SharedExitPort::PutActionStr: action = NULL");
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_27, FALSE,
	      "ev_SharedExitPort::PutActionStr(action = %s): this = %s",
	      EV_NS(action), Id());
       
    ActionStr.strcpy(action, BASE_SHARED_SHMINFO);
    GetSharedFlowNodeParent()->IncTransactionCount(FN_ACTION_TC);
}

const char* ev_SharedExitPort::
GetActionStr() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_27, FALSE,
	      "ev_SharedExitPort::GetActionStr(): returning %s, this = %s",
	      EV_NS((const char *)ActionStr), Id());
    return ActionStr;
}

void ev_SharedExitPort::
PutUIFPort(int value)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_28, FALSE,
	      "ev_SharedExitPort::PutUIFPort(value = %d): this = %s",
	      value, Id());

	UIFPort = value;
}

int ev_SharedExitPort::
GetUIFPort() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_28, FALSE,
	      "ev_SharedExitPort::GetUIFPort(): returning %d, this = %s",
	      UIFPort, Id());

	return UIFPort;
}

void ev_SharedExitPort::
DebugDump(FILE* file, unsigned int indent) const
{
	fprintf(file, "%sev_SharedExitPort: %s\n", EV_NS(Indent(indent)), EV_NS(Id()));
	
	if (SharedFlowNodeParent.dref() != NULL)
	    fprintf(file, "%sSharedFlowNodeParent = %s\n",
		    EV_NS(Indent(indent+1)), EV_NS(SharedFlowNodeParent->Id()));

	fprintf(file, "%sNextState = %d\n",
		EV_NS(Indent(indent+1)), ChildState);

	fprintf(file, "%sActionStr = %s\n",
		EV_NS(Indent(indent+1)), EV_NS((char *)ActionStr));

	fprintf(file, "%sUIFPort = %d\n",
		EV_NS(Indent(indent+1)), UIFPort);
}


/***************************************************************************
                  class EVO_FlowNode
 ***************************************************************************/

EVO_FlowNodeArray::
EVO_FlowNodeArray(const EVO_FlowNodeArray& array, EVO_SubFlow* parent,
		  const ev_ShmDebugInfo &debugInfo) :
  EVO_FlowNodeShallowArray(debugInfo)
{
    FlowNodeMap nodeMap; // map of the node in the source to the new flow node
    bool hasCtest = false;

    // first copy non-ctest groups because ctest may use these test groups
    for (int i = array.LargestDefined(); i >= 0; i--)
    {
	if (!array[i].IsNull()) {
            if (array[i]->IsCTestGroup())
                hasCtest = true;
            else {
                EVO_FlowNode *newNode = new(debugInfo) EVO_FlowNode(*array[i].dref());
                newNode->PutSubFlowParent(parent);
                (*this)[i] = *newNode;
                nodeMap[array[i].dref()->GetSharedFlowNode()] = newNode->GetSharedFlowNode();
            }
	}
    }

    if (!hasCtest)
        return;

    // copy ctest groups using the node map
    for (int i = array.LargestDefined(); i >= 0; --i) {
	if (!array[i].IsNull() && array[i]->IsCTestGroup()) {
	    (*this)[i] = *new(debugInfo) EVO_FlowNode(*array[i].dref(), true, &nodeMap);
	    (*this)[i]->PutSubFlowParent(parent);
	}
    }
}

EVO_FlowNode::
EVO_FlowNode(const char* name, EVO_SharedFlowNode* shared, boolean doNotify)
    : BaseSymbol(EV_FLOWNODE, NULL, NULL, doNotify),
      SubFlowParent(),
      RunNumber(-1),
      ExitPort(BASE_SYMBOL_SHMINFO),
      LastExitedPort(BASE_SYMBOL_SHMINFO, -1),
      PortSelectExpr(*this, GetSharedString(FLOWNODE_PORTSELECT_EXPR)),
      EntryMcl(EV_MclLStatus::StoredStateOk | EV_MclLStatus::ParallelSS | EV_MclLStatus::StoredStateInHwCell),
      ExitMcl(EV_MclLStatus::StoredStateOk | EV_MclLStatus::ParallelSS | EV_MclLStatus::StoredStateInHwCell),
      TCList(BASE_SYMBOL_SHMINFO, 0, 1, MAX_FN_TC_ITEM),
      TransactionCount(0),
      ExecuteObj(),
      SuspendObj(),
      Calibration(),
      CalID(*this, GetSharedString(EVO_Calibration::CalIDExprName)),
      CalTransactionCount(0),
      MidArray(BASE_SYMBOL_SHMINFO),
      FlowNodeTimer(this),
      FlowNodeID (EV_CURTP -> AllocateFlowNodeId (*this)),
      FailingMinorId(0),
      PerColumnSetup (BASE_SYMBOL_SHMINFO, 8),
      ReferencedTestSetup (BASE_SYMBOL_SHMINFO, 8),
      user_delete_flag (0),  // 80060, 12-3-03 VG
      ProgramValidateHeaderDisplayed (FALSE),
      outParamsInContext(false)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG3(FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_FlowNode::EVO_FlowNode(name = %s, shared = %08x): "
	      "this = %s",
	      EV_NS(name), shared, Id());

    // create test id expr
    AllocateTestIDExpr();
    
    for (int i = 0; i < EVg_MAX_WALK_INDEX; i++)
	node_visited[i] = 0;

    if (shared != NULL)
    {
	EV_ASSERT1(name == NULL,
		   "EVO_SubFlow::EVO_FlowNode: name = %s, it should equal to "
		   "NULL when shared != NULL",
		   EV_NS(name) );
	shared->PutFlowNode(this);
	SharedFlowNode = *shared;
    }
    else 
      SharedFlowNode = *new(BASE_SYMBOL_SHMINFO) EVO_SharedFlowNode(this, name);
    RenameFlowNode();
//    PutCalObj(NULL); // force this to point to StandardCal.

//   PortSelectExpr.FixType(EXPR_INTEGER);
//   PortSelectExpr.Change("0");

    Resync();
    
    Stage2Initialize();        
//    EV_CURTP->GetPTRanges().AddParent(EntryMcl);
// Execution moved to PreExec to avoid multisite execution - LAS LTXun07178
			// set up the PinType constraint info to happen at the
			// beginning of each test

    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    TR_DEBUG0(FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_FlowNode::EVO_FlowNode(name, parent, shared)");
}

EVO_FlowNode::
EVO_FlowNode(ev_type type, const char *name, bool doNotify)
    : BaseSymbol(EV_FLOWNODE, NULL, NULL, doNotify),
      SubFlowParent(),
      RunNumber(-1),
      ExitPort(BASE_SYMBOL_SHMINFO),
      LastExitedPort(BASE_SYMBOL_SHMINFO, -1),
      PortSelectExpr(*this, GetSharedString(FLOWNODE_PORTSELECT_EXPR)),
      EntryMcl(EV_MclLStatus::StoredStateOk | EV_MclLStatus::ParallelSS | EV_MclLStatus::StoredStateInHwCell),
      ExitMcl(EV_MclLStatus::StoredStateOk | EV_MclLStatus::ParallelSS | EV_MclLStatus::StoredStateInHwCell),
      TCList(BASE_SYMBOL_SHMINFO, 0, 1, MAX_FN_TC_ITEM),
      TransactionCount(0),
      ExecuteObj(),
      SuspendObj(),
      Calibration(),
      CalID(*this, GetSharedString(EVO_Calibration::CalIDExprName)),
      CalTransactionCount(0),
      MidArray(BASE_SYMBOL_SHMINFO),
      FlowNodeTimer(this),
      FlowNodeID(EV_CURTP->AllocateFlowNodeId(*this)),
      FailingMinorId(0),
      PerColumnSetup(BASE_SYMBOL_SHMINFO, 8),
      ReferencedTestSetup(BASE_SYMBOL_SHMINFO, 8),
      user_delete_flag(0),
      ProgramValidateHeaderDisplayed(FALSE),
      outParamsInContext(false)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG3(FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_FlowNode::EVO_FlowNode(type = %d, name = %s): "
	      "this = %s", type, EV_NS(name), Id());

    // create test id expr
    AllocateTestIDExpr();
    
    for (int i = 0; i < EVg_MAX_WALK_INDEX; ++i)
	node_visited[i] = 0;

    switch (type) {
      case EV_TESTGROUP:
          SharedFlowNode = *new(BASE_SYMBOL_SHMINFO) UNO_TestGroup(this, name);
          break;

      case EV_CTESTGROUP:
          SharedFlowNode = *new(BASE_SYMBOL_SHMINFO) UNO_CTestGroup(this, name);
          break;

      default:
          SharedFlowNode = *new(BASE_SYMBOL_SHMINFO) EVO_SharedFlowNode(this, name);
          break;
    }

    RenameFlowNode();
    Resync();
    Stage2Initialize();
    CheckNullReplace();

    TR_DEBUG0(FLOW_NODE, BIT_0, FALSE, "EXIT EVO_FlowNode::EVO_FlowNode(type, name)");
}

EVO_FlowNode::
EVO_FlowNode(const EVO_FlowNode& flownode, boolean doNotify, const FlowNodeMap *nodeMap)
    : BaseSymbol(flownode, doNotify),
      SubFlowParent(),
      RunNumber(-1),
      ExitPort(BASE_SYMBOL_SHMINFO),
      LastExitedPort(BASE_SYMBOL_SHMINFO, -1),
      PortSelectExpr(flownode.PortSelectExpr, *this, GetSharedString(FLOWNODE_PORTSELECT_EXPR)),
      EntryMcl((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) ? EV_MclLStatus::StoredStateOk : EV_MclLStatus::StoredStateOk | EV_MclLStatus::ParallelSS),
      ExitMcl((EV_CURTP -> Stage2() -> GetControlFlags() & EVt_DisableParallelSS) ? EV_MclLStatus::StoredStateOk : EV_MclLStatus::StoredStateOk | EV_MclLStatus::ParallelSS),
      TCList(BASE_SYMBOL_SHMINFO, 0, 1, MAX_FN_TC_ITEM),  
      TransactionCount(0),
      ExecuteObj(),
      SuspendObj(),
      Calibration(),
      CalID(*this, GetSharedString(EVO_Calibration::CalIDExprName)),
      CalTransactionCount(0),
      MidArray(BASE_SYMBOL_SHMINFO),
      FlowNodeTimer(this),
      FlowNodeID (EV_CURTP -> AllocateFlowNodeId (*this)),
      FailingMinorId(0),
      PerColumnSetup (BASE_SYMBOL_SHMINFO, 8),
      ReferencedTestSetup (BASE_SYMBOL_SHMINFO, 8),
      user_delete_flag (0),  // 80060, 12-3-03 VG
      ProgramValidateHeaderDisplayed (flownode.ProgramValidateHeaderDisplayed),
      outParamsInContext(false)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG2(FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_FlowNode::EVO_FlowNode(flownode = %s): this = %s",
	      flownode.Id(), Id());

    // create test id expr
    AllocateTestIDExpr();
    
    int i = 0;
    for (i = 0; i < EVg_MAX_WALK_INDEX; i++)
	node_visited[i]	= 0;

    CopySharedFlowNode(flownode.SharedFlowNode.dref(), doNotify, nodeMap);

    //if (doNotify) BaseSymbol::Rename("test");
    Resync();
    
    if (ExecuteObj.IsNull()) {
        BaseSymbol* exec_obj = SharedFlowNode->GetExecuteObj(); 
        if (exec_obj != NULL)
        {
            if (exec_obj -> GetType () == EV_SHARED_SUBFLOW) {
                EVO_SharedSubFlow *shared = (EVO_SharedSubFlow *) exec_obj;
                EVO_SubFlow* sflow = new(BASE_SYMBOL_SHMINFO) EVO_SubFlow(NULL, shared, doNotify);
                tr_assert (sflow != NULL);
                ExecuteObj = *sflow;
                sflow->AddAncestor(this);
                SetPortSelect(NULL); // default
                SharedFlowNode->IncTransactionCount(FN_TC);
            }
            else {
                ExecuteObj = *exec_obj;
                exec_obj->AddAncestor(this);
                if (EVT_OBJ_IS_TEST(exec_obj))
                {
                    ((EVO_Test *)exec_obj)->GetEntryMcl().AddParent(EntryMcl);
                    ((EVO_Test *)exec_obj)->GetExitMcl().AddParent(ExitMcl);
                }
            }
        }
    }

    if (flownode.NumOfChildren() > 0) {
        EVO_SharedFlowNode *node = flownode.SharedFlowNode.dref();
        for ( int np = 0; np < flownode.NumOfChildren(); np++ )
            ObtainExitPort(np, node); // create the port, if not already created
    }

    BaseSymbol* suspend_obj = SharedFlowNode->GetSuspendObj(); 
    if (suspend_obj != NULL)
    {
	SuspendObj = *suspend_obj;
	suspend_obj->AddAncestor(this);
    }

    PutCalObj(SharedFlowNode->GetCalObj());

    for (i = 0; i <= ExitPort.LargestDefined(); i++)
        if (ExitPort[i].dref() != NULL) {
	    ExitPort[i]->PutSharedExitPort(SharedFlowNode->ObtainExitPortMap(i));
	    IncTransactionCount(FN_EXITPORT_TC);
	    SharedFlowNode->IncTransactionCount(FN_EXITPORT_TC);
        }

    Resync();
    Stage2Initialize();

//    EV_CURTP->GetPTRanges().AddParent(EntryMcl);
// Execution moved to PreExec to avoid multisite execution - LAS LTXun07178
    			// set up the PinType constraint info to happen at the
			// beginning of each test

    TR_DEBUG0(FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_FlowNode::EVO_FlowNode(flownode)");    
}

EVO_FlowNode::
~EVO_FlowNode()
{
    DestructFlowNode();
    SharedFlowNode->DeleteFlowNode(InstanceIndex);
    EV_CURTP -> DeallocateFlowNodeId (FlowNodeID);
    delete TestIDExpr.dref();
    
    if (EV_CURTP->GetActiveEVOFlowNode() == this)
        EV_CURTP->SetActiveEVOFlowNode(EVO_FlowNodePtr::SHMNULL());

    //TR_DEBUG0(FLOW_NODE, BIT_0, FALSE,
	      //"EXIT EVO_FlowNode::~EVO_FlowNode()");
}


void EVO_FlowNode::ClearCalObj()
{
  Calibration.SetNull();
  CalID.Change("");
  SharedFlowNode->ClearCalObj();
}

void EVO_FlowNode::
DestructFlowNode()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_FlowNode::DestructFlowNode: this = %s",
	      Id());

    DelAncestor(SubFlowParent.dref());

    int i = 0;
    for (i = 0; i <= ExitPort.LargestDefined(); i++)
	DeleteExitPort(i);
    ExitPort.Compress();

    BaseSymbol* exec_obj = ExecuteObj.dref();
    if (exec_obj != NULL) {
	exec_obj->DelAncestor(this);
	// do not destruct the sub flow if it is being overlayed. It will be destructed and
	// recreated by the overlay for its subflow, instead of the flow node destructor.
	if (exec_obj->GetType() == EV_SUBFLOW && !ObjectProcess::translating()) {
	    EVO_SubFlow* subflow = (EVO_SubFlow*)exec_obj;
	    if (subflow->GetSharedSubFlow()->IsToOverlay() == FALSE) {
 	        exec_obj->Destruct (subflow->GetSharedSubFlow()->IsToOverlay());
	        ExecuteObj.SetNull();
            }
	}
    }
    BaseSymbol* suspend_obj = SuspendObj.dref();
    if (suspend_obj != NULL)
	suspend_obj->DelAncestor(this);

    if (!Calibration.IsNull())
        Calibration->DelAncestor(this);
    
      {
	int num_parents = SharedFlowNode->NumOfParents() + 1;
	for (int parent_index = 0; parent_index < num_parents; parent_index++)
	  {
	    EVO_FlowNode* parent = GetParent(parent_index);
	    if (parent) {
              LTXC::UBI::Events::SendChangedEvent(parent, LTXC::UBI::Events::ChangeType::Data);

              if (user_delete_flag)
	        parent->DisconnectChild(GetState());
            }
	  }
      }

    SharedFlowNode->DelAncestor(this);
//    EV_CURTP->GetPTRanges().DelParent(EntryMcl);
// Execution moved to PreExec to avoid multisite execution - LAS LTXun07178
			// Remove this flownode from this list of parents that
			// the PinTypeConstraint cell list in the TestProg
			// object deals with.
    for (int i = 0; i <= MidArray.LargestDefined(); i++) {
      if (!MidArray[i].IsNull()) delete MidArray[i].dref();
    }
}

void EVO_FlowNode::
RenameFlowNode()
{
    const char* name = SharedFlowNode->GetName();

    TR_DEBUG2(FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_FlowNode::RenameFlowNode(): name = %s, this = %s",
	      EV_NS(name), Id());
    if (name != NULL)
    {
        EV_String flowNodeName;
        flowNodeName.sprintf("%s__%d", name, InstanceIndex);
	TR_DEBUG1(FLOW_NODE, BIT_0, FALSE,
		  "\tflownodename = %s",
		  EV_NS(flowNodeName.getString()));
        if (flowNodeName != GetName()) {
            SetVPtr();
            BaseSymbol::Rename__vtl(flowNodeName.getString());
        }
    }
    
    TR_DEBUG1(FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_FlowNode::RenameFlowNode(): this = %s",
	      Id());
}

boolean EVO_FlowNode::
Rename__vtl(const char* name, const char *special_chars)
{
    EV_ASSERT1(name != NULL && *name != '\0',
	       "EVO_FlowNode::Rename__vtl: name = %s",
	       EV_NS(name));
    TR_DEBUG2(FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_FlowNode::Rename__vtl(name = %s): this = %s",
	      EV_NS(name), Id());
    
    bool ret = SharedFlowNode->Rename(name);

    TR_DEBUG1(FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_FlowNode::Rename__vtl(): this = %s",
	      Id());
    return ret;
}


void EVO_FlowNode::
PutSubFlowParent(EVO_SubFlow* parent)
{
    EV_ASSERT0(parent != NULL,
	       "EVO_FlowNode::PutSubFlowParent: parent = NULL");
    TR_DEBUG2(FLOW_NODE, BIT_1, FALSE,
	      "EVO_FlowNode::PutSubFlowParent(parent = %s): this = %s",
	      parent->Id(), Id());
    
    SubFlowParent = *parent;
    AddAncestor(parent);
}
    
EVO_SubFlow* EVO_FlowNode::
GetSubFlowParent()
{
    TR_DEBUG2(FLOW_NODE, BIT_1, FALSE,
	      "EVO_FlowNode::GetSubFlowParent(): returning %08x, this = %s",
	      SubFlowParent.dref(), Id());

    return SubFlowParent.dref();
}

int EVO_FlowNode::
GetSubFlowRunNumber() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    TR_DEBUG2(FLOW_NODE, BIT_2, FALSE,
	      "EVO_FlowNode::GetSubFlowRunNumber(): "
	      "SubFlowParent = %08x, this = %s",
	      SubFlowParent.dref(), Id());
    
    return (!SubFlowParent.IsNull()) ?
           SubFlowParent->GetRunNumber() : 0;
}

EVO_SharedFlowNode* EVO_FlowNode::
GetSharedFlowNode()
{
    TR_DEBUG2(FLOW_NODE, BIT_3, FALSE,
	      "EVO_FlowNode::GetSharedFlowNode(): returning %s, this = %s",
	      SharedFlowNode->Id(), Id());
    
    return SharedFlowNode.dref();
}

void EVO_FlowNode::
SetInstanceIndex(int index)
{
    EV_ASSERT1(index >= 0,
	       "EVO_FlowNode::SetInstanceIndex: "
	       "Illegal index %d: has to be >= 0",
	       index);
    TR_DEBUG2(FLOW_NODE, BIT_4, FALSE,
	      "EVO_FlowNode::SetInstanceIndex(index = %d): this = %s",
	      index, Id());
    
    InstanceIndex = index;
}


int EVO_FlowNode::
GetNextStateByPort(int port) const
{
    int rval = SharedFlowNode->GetChildState(port); 
    TR_DEBUG3(FLOW_NODE, BIT_5, FALSE,
	      "EVO_FlowNode::GetNextStateByPort(port = %d): "
	      "returning %d, this = %s",
	      port, rval, Id());        
    return rval;
}

boolean EVO_FlowNode::
FoundTestID(const char *test_id)
{
   BaseSymbol *flow_obj_list[32000];
   memset( flow_obj_list, 0, sizeof( flow_obj_list ));
   // Check to assure that the test id is not duplicated
 
   // Get the Flows
   int flow_objects = EV_GetObjectPtrList( flow_obj_list, 32000, EV_SUBFLOW,  NULL, (boolean)FALSE );
 
   SharedMemory::lock shmLock;     // get semaphore
 
   for (int ii = 0; ii <= flow_objects; ii++)
   {
      //this will walk all defined flows
      EVO_SubFlow * subflow = (EVO_SubFlow*) flow_obj_list[ii]; //GetEntryPoint((evo_flow_entry_point)(ii));
      if (subflow != NULL)
      {
          EVO_FlowNode *flownode = NULL;
          const EVO_FlowNodeArray* fred = subflow->GetFlowNodeArray();
          int fn_state = 0, num = ( fred ? fred->GetSize() : 0 );
          for ( fn_state = 0; fn_state < num;  fn_state++ )
          {
              flownode = subflow->GetFlowNode(fn_state);
              if (flownode != NULL)
              {
                  const Expr *expr = flownode->GetTestIDExpr();
                  if (expr) {
                      const char *fn_test_id = expr->GetString();
                      if (fn_test_id && (strcmp(test_id, fn_test_id) == 0)) return 1;
                  }
              }
          }
      }
    }
    return 0;
}
    
ev_InstanceExitPort* EVO_FlowNode::
ObtainExitPort(int port_index, const EVO_SharedFlowNode *node)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT1(port_index >= 0,
	       "EVO_FlowNode::ObtainExitPort: Illegal index %d: "
	       "has to be >= 0",
	       port_index);
    ev_InstanceExitPort* rval = NULL;
    if (port_index >= 0)
    {
	if (ExitPort[port_index].IsNull())
	{
      LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);
	    ev_SharedExitPort* map = SharedFlowNode->ObtainExitPortMap(port_index, node);
	    ExitPort[port_index]   = *new(BASE_SYMBOL_SHMINFO) ev_InstanceExitPort(this, map);
	}
	rval =  ExitPort[port_index].dref();
	EV_ASSERT0(rval != NULL,
		   "EVO_FlowNode::ObtainExitPort: returning NULL");
    }
    TR_DEBUG4(FLOW_NODE, BIT_6, FALSE,
	      "EVO_FlowNode::ObtainExitPort(port_index = %d, node = %s): "
	      "returning %s, this = %s",
	      port_index, (node ? node->Id() : "NULL"), ExitPort[port_index]->Id(), Id());

    return rval;
}

void EVO_FlowNode::
DeleteExitPort(int port_index)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    if ((port_index >= 0) && (port_index < ExitPort.GetSize()))
    {
	if (!ExitPort[port_index].IsNull())
	{
      LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);
	    delete ExitPort[port_index].dref();
	    ExitPort.Zap(port_index);
	}
    }
    TR_DEBUG2(FLOW_NODE, BIT_6, FALSE,
	      "EVO_FlowNode::DeleteExitPort(port_index = %d): this = %s",
	      port_index, Id());
    
}

EVO_FlowNode* EVO_FlowNode::
GetFlowNode(int state)
{
    EVO_FlowNode* rval = NULL; 
    if (state >= 0)
    {
	EVO_SubFlow* parent = GetSubFlowParent();
	if (parent != NULL)
	    rval = parent->GetFlowNode(state);
    }
    TR_DEBUG3(FLOW_NODE, BIT_7, FALSE,
	      "EVO_FlowNode::GetFlowNode(state = %d): "
	      "returning %08x, this = %s",
	      state, rval, Id());    
    return rval;
}

void EVO_FlowNode::
PutNode(int port_index, int child_state, boolean connect)
{
    if ((port_index >= 0) && (child_state >= 0))
    {
      // SPR146034, update FlowNode connection table for SyncPoint support.
      // This code makes sure that the new connection does not introduce a circular
      // path between any of the sync points. If it will, then it issues an error and
      // the connection should not be made.
      //
      // Note that at load time, the FlowNode is created and then put in the SubFlow.
      // In the old port syntax, the port contained the state number that it connects
      // to and when this function is called for that case, there is no SharedSubFlow
      // yet.  In the new port syntax, all the connections are separate from the
      // FlowNode syntax and the connection syntax is by FlowNode name. When those
      // connections are loaded, all the nodes are already in the SubFlow.
      // So if we don't have a SubFlow, allow the connection here, and then added code to
      // EVO_SharedSubFlow::PutFlowNode to see if the flow node has connections and
      // if it does, update the connection table and do the circularity check.
      EVO_SharedSubFlow *sharedSF = SharedFlowNode->GetSharedSubFlowParent();
      bool connectionOk = true;
      if (sharedSF != NULL)
        connectionOk = 
          sharedSF->AddFlowNodeConnection(SharedFlowNode->GetState(), child_state);

      if (connectionOk) {
        LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Data);
        ObtainExitPort(port_index)->PutChildState(child_state, connect);
        IncTransactionCount(FN_EXITPORT_TC);
        // Mark the flag for doing the validation of licence check and PWT
        EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE | EVG_CHECK_LICENSE);
      }
    }
    TR_DEBUG3(FLOW_NODE, BIT_8, FALSE,
	      "EVO_FlowNode::PutNode(port_index = %d, child_state = %d): "
	      "this = %s",
	      port_index, child_state, Id());

}

void EVO_FlowNode::
CutNode(int port_index)
{
    if ((port_index >= 0) && (port_index < ExitPort.GetSize()))
    {
	ev_InstanceExitPort* exit_port = ExitPort[port_index].dref();

	EV_ASSERT1(exit_port != NULL,
		   "EVO_FlowNode::CutNode: exit_port at %d = NULL",
		   port_index);

        EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE); // flag PWT dirty

        // SPR146034, update FlowNode connection table for SyncPoint support
        ev_SharedExitPort *sharedExitPort = exit_port->GetSharedExitPort();
        EVO_SharedSubFlow *sharedSF = SharedFlowNode->GetSharedSubFlowParent();
        sharedSF->RemoveFlowNodeConnection(SharedFlowNode->GetState(), 
                                           sharedExitPort->GetChildState());

	exit_port->DeleteChildState();
	DeleteExitPort(port_index);
	SharedFlowNode->DeleteExitPortMap(port_index);
	IncTransactionCount(FN_EXITPORT_TC);
    }
    TR_DEBUG2(FLOW_NODE, BIT_8, FALSE,
	      "EVO_FlowNode::CutNode(port_index = %d): this = %s",
	      port_index, Id());

}

EVO_FlowNode* EVO_FlowNode::
GetChild(int port_index)
{
    EVO_FlowNode* rval = NULL;
    int child_state = SharedFlowNode->GetChildState(port_index);
    if (child_state >= 0)
	rval = GetFlowNode(child_state);
    else
	rval = NULL;
    
    TR_DEBUG3(FLOW_NODE, BIT_9, FALSE,
	      "EVO_FlowNode::GetChild(port_index = %d): "
	      "returning %08x, this = %s",
	      port_index, rval, Id());

    return rval;
}

void EVO_FlowNode::ClearChildState()
{
    SharedFlowNode->ClearChildState();
}

void EVO_FlowNode::SetSharedFlowNode(const EVO_SharedFlowNode *shared)
{
    SharedFlowNode = *shared;
}
	
int EVO_FlowNode::
NumOfChildren() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    
    int rval = ExitPort.LargestDefined() + 1;
    
    TR_DEBUG2(FLOW_NODE, BIT_9, FALSE,
	      "EVO_FlowNode::NumOfChildren(): returning %d, this = %s",
	      rval, Id());
    return rval;
}

boolean EVO_FlowNode::
AnyChildren() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    boolean rval = FALSE;
    if (NumOfChildren() > 0)
	rval = TRUE;
    else
	rval = FALSE; 

    TR_DEBUG2(FLOW_NODE, BIT_9, FALSE,
	      "EVO_FlowNode::AnyChildren(): returning %s, this = %s",
	      BooleanName(rval), Id());

    return rval;
}

EVO_FlowNode* EVO_FlowNode::
GetParent(int which)
{
    EVO_FlowNode* rval = NULL;
    if (which >= 0)
    {
	int parent_state = SharedFlowNode->GetParentState(which);
	if (parent_state >= 0)
	    rval = GetFlowNode(parent_state);
    }
    TR_DEBUG3(FLOW_NODE, BIT_10, FALSE,
	      "EVO_FlowNode::GetParent(which = %d): "
	      "returning %08x, this = %s",
	      which, rval, Id());

    return rval;
}

int EVO_FlowNode::
NumOfParents() const
{
    int rval = SharedFlowNode->NumOfParents();
    TR_DEBUG2(FLOW_NODE, BIT_10, FALSE,
	      "EVO_FlowNode::NumOfParents(): returning %d, this = %s",
	      rval, Id());
    return rval;
}

boolean EVO_FlowNode::
AnyParents() const
{
    boolean rval = SharedFlowNode->AnyParents();
    TR_DEBUG2(FLOW_NODE, BIT_10, FALSE,
	      "EVO_FlowNode::AnyParents(): returning %s, this = %s",
	      BooleanName(rval), Id());    
    return rval;
}

void EVO_FlowNode::
DisconnectChild(int child_state)
{
    int num_children = NumOfChildren() + 1;
    for (int child_index = 0; child_index < num_children; child_index++)
    {
        if (GetNextStateByPort(child_index) == child_state)
            CutNode(child_index);
    }
}

void EVO_FlowNode::
SetAction(int port_index, const char* action, boolean change_shared)
{
    TR_DEBUG4(FLOW_NODE, BIT_11, FALSE,
	      "EVO_FlowNode::SetAction"
	      "(port_index = %d, action = %s, changed_shared = %s): this = %s",
	      port_index, EV_NS(action), BooleanName(change_shared), Id());        
    ObtainExitPort(port_index)->SetAction(action, change_shared);
    if (change_shared == ev_True)
    	IncTransactionCount(FN_ACTION_TC);
}

const Expr* EVO_FlowNode::
GetActionExpr(int port_index) const
{
    Resync();
    const Expr* rval = NULL;
    if (port_index >= 0)
    {
        ev_InstanceExitPort* exit_port = ExitPort[port_index].dref();
        if (exit_port != NULL)
            rval = exit_port->GetActionExpr();
    }

    TR_DEBUG3(FLOW_NODE, BIT_11, FALSE,
	      "EVO_FlowNode::GetActionExpr(port_index = %d): "
	      "returning %08x, this = %s",
	      port_index, rval, Id());            
    return rval;
}

void EVO_FlowNode::
PutPortUIF(int port_index, int value)
{
    TR_DEBUG3(FLOW_NODE, BIT_11, FALSE,
	      "EVO_FlowNode::PutPortUIF"
	      "(port_index = %d, value = %d): this = %s",
	      port_index, value, Id());        
    ObtainExitPort(port_index)->PutUIFPort(value);
}

int EVO_FlowNode::
GetPortUIF(int port_index) const
{
    Resync();
    int rval			   = NO_UIF_PORT;
    ev_InstanceExitPort* exit_port = ExitPort[port_index].dref();
    if (exit_port != NULL)
	rval = exit_port->GetUIFPort();

    TR_DEBUG3(FLOW_NODE, BIT_11, FALSE,
	      "EVO_FlowNode::GetPortUIF(port_index = %d): "
	      "returning %d, this = %s",
	      port_index, rval, Id());            
    return rval;
}

int EVO_FlowNode::
GetLocalRunNumber(int port_index) const
{
    int rval = 0; 
    if (port_index >= 0)
    {
	Resync();
	ev_InstanceExitPort* exit_port = ExitPort[port_index].dref();
	if (exit_port != NULL)
	    rval = exit_port->GetLocalRunNumber();
    }

    TR_DEBUG3(FLOW_NODE, BIT_12, FALSE,
	      "EVO_FlowNode::GetLocalRunNumber(port_index = %d): "
	      "returning %d, this = %s",
	      port_index, rval, Id());

    return rval;
}

Expr* EVO_FlowNode::
GetIntervalTimeExpr(int port_index)
{
    Expr* rval = NULL;
    if (port_index >= 0)
    {
	Resync();
	ev_InstanceExitPort* exit_port = ExitPort[port_index].dref();
	if (exit_port != NULL)
	    rval = exit_port->GetIntervalTimeExpr();
    }
    TR_DEBUG3(FLOW_NODE, BIT_13, FALSE,
	      "EVO_FlowNode::GetIntervalTimeExpr(port_index = %d): "
	      "returning %08x, this = %s",
	      port_index, rval, Id());

    return rval;
}

void EVO_FlowNode::
ResetIntervalTimeExpr()
{
    Resync();
    for (int i = 0; i <= ExitPort.LargestDefined(); i++)
    {
        ev_InstanceExitPort* exit_port = ExitPort[i].dref();
        if (exit_port != NULL)
            exit_port->ResetIntervalTimeExpr();
    }
    TR_DEBUG1(FLOW_NODE, BIT_13, FALSE,
          "EVO_FlowNode::ResetIntervalTimeExpr(): this = %s",
          Id());

}

void EVO_FlowNode::
IncTraverseCount(int port_index)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    if (port_index >= 0)
	ObtainExitPort(port_index)->IncTraverseCount();
    TR_DEBUG2(FLOW_NODE, BIT_14, FALSE,
	      "EVO_FlowNode::IncTraverseCount(port_index = %d): this = %s",
	      port_index, Id());
}


void EVO_FlowNode::
ResetCumulativeTraverseCount()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(FLOW_NODE, BIT_15, FALSE,
	      "EVO_FlowNode::ResetCumulativeTraverseCount(): this = %s",
	      Id());

    Resync();
    for (int i = 0; i <= ExitPort.LargestDefined(); i++)
    {
	ev_InstanceExitPort* exit_port = ExitPort[i].dref(); 
	if (exit_port != NULL)
	    exit_port->SetCumulativeTraverseCount(0);
    }
}


void EVO_FlowNode::SetTestID(const char* test_id)
{
    TR_DEBUG2(FLOW_NODE, BIT_16, FALSE,
	      "EVO_FlowNode::SetTestID(test_id = %s): this = %s",
	      EV_NS(test_id), Id());
    
    SharedFlowNode->PutTestIDStr(test_id);

    Expr *idExpr = AllocateTestIDExpr();
    idExpr->Change(test_id);
    
    IncTransactionCount(FN_TESTID_TC);    
}

const Expr* EVO_FlowNode::GetTestIDExpr()
{
    Expr *idExpr = AllocateTestIDExpr();
    
    TR_DEBUG2(FLOW_NODE, BIT_16, FALSE,
	      "EVO_FlowNode::GetTestIDExpr(): returning %s, this = %s",
	      idExpr->Id(), Id());
    
    Resync();
    return idExpr;
}


Expr* EVO_FlowNode::AllocateTestIDExpr()
{
  Expr *idExpr = TestIDExpr.dref();
  
  // allocate the expression if we don't have one
  if (idExpr == NULL) {
    idExpr = new(BASE_SYMBOL_SHMINFO) Expr(*this, GetSharedString(FLOWNODE_TESTID_EXPR));
    TestIDExpr = idExpr;
  }

  return idExpr;
}


void EVO_FlowNode::
SetFailingMinorID(ev_SiteNumber site, int minor_id_int)
{
    if ((FailingMinorId.GetValue(site) == 0)
        && (minor_id_int != 0))
    {
        FailingMinorId[site] = minor_id_int;
    }
}

int EVO_FlowNode::
GetFailingMinorID(ev_SiteNumber site)
{
    return FailingMinorId.GetValue(site);
}


void  EVO_FlowNode::
set_user_delete()
{
  // tag the flownodes in the flowTool that are to be cut. This will prevent
  // the recursive destruction of sharedflownode connections. 80060, 12-3-03 VG
  user_delete_flag = 1; 
}

const Expr* EVO_FlowNode::
GetPortSelectExpr() const
{
    Resync();
    TR_DEBUG2(FLOW_NODE, BIT_19, FALSE,
	      "EVO_FlowNode::GetPortSelectExpr(): returning %s, this = %s",
	      PortSelectExpr.Id(), Id());

    return &PortSelectExpr;
}

void EVO_FlowNode::
SetPortSelect(const char* port_select)
{
    TR_DEBUG2(FLOW_NODE, BIT_19, FALSE,
	      "EVO_FlowNode::SetPortSelect(port_select = %s): this = %s",
	      EV_NS(port_select), Id());

    SharedFlowNode->PutPortSelectStr(port_select);
//    PortSelectExpr.Change(port_select);
//    IncTransactionCount(FN_PORTSELECT_TC);
}


int EVO_FlowNode::
UpdateExitedPort(ev_SiteNumber site)
{
    Resync();
    UpdateRunData();
    int rval = -1;

    BaseSymbol* sym = GetExecuteObj();

    if ((sym == NULL) 
        || (sym->GetType() != EV_BIN)
        || (EVO_TestProgData::GetTestProgData()->GetFastBinning() == FALSE)
        || (((EVO_Bin*)sym)->GetBinType() == EVB_PASS) 
        || (((EVO_Bin*)sym)->GetHWBin() == -1))
    {
      // SPR145634 -- sitesNotExecuted is set by ManageEnabledSites which is used in
      // EVO_FlowNode::Execute__vtl and sets up enabled sites to remove any sites
      // whose value is false in the new FlowNode enable expression. Any sites that
      // are not enabled for this FlowNode are to go out port 0.
      if (sitesNotExecuted.IsSiteSet(site))
        rval = 0;
      else {
        rval = PortSelectExpr.GetIntValue(site);
        if (rval == TR_NO_INT)
            rval = -1;
    }
    }
    
    LastExitedPort[site] = rval;
    TR_DEBUG2(FLOW_NODE, BIT_19, FALSE,
	      "EVO_FlowNode::GetPortSelect(): returning %d, this = %s",
	      rval, Id());
    return rval;
}


int EVO_FlowNode::
GetPortSelect(ev_SiteNumber site) const
{
    Resync();
    UpdateRunData();
    int rval = LastExitedPort[site]; 
    TR_DEBUG2(FLOW_NODE, BIT_19, FALSE,
	      "EVO_FlowNode::GetPortSelect(): returning %d, this = %s",
	      rval, Id());
    return rval;
}

void EVO_FlowNode::
IncTransactionCount(evo_flownode_tc_list tc)
{
    EV_ASSERT2(tc >= FN_TC && tc < MAX_FN_TC_ITEM,
	       "EVO_FlowNode::IncTransactionCount: "
	       "Invaild transaction count %d: legal range is -1..%d",
	       tc, MAX_FN_TC_ITEM-1);

    TransactionCount++;

    if (tc == FN_TC)
    {
	for (int i = FN_TESTID_TC; i < MAX_FN_TC_ITEM; i++)
	    TCList[i]++;
    }
    else
	TCList[tc]++;

    TR_DEBUG2(FLOW_NODE, BIT_20, FALSE,
	      "EVO_FlowNode::IncTransactionCount(): "
	      "TransactionCount after increment = %d , this = %s",    
	      TransactionCount, Id());
}


void EVO_FlowNode::
PutExecuteObj(BaseSymbol* exec_obj, bool update_name)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    ev_type type = EV_BEGIN_TYPES;
    if (exec_obj != NULL)
    {
	EV_ASSERT0(exec_obj != NULL,
		   "EVO_FlowNode::PutExecuteObj: exec_obj = NULL");
	type = exec_obj->GetType();
	if (!(EVT_IS_TEST(type) || // this allows both old and new test objects, cc test too
	      (type == EV_SUBFLOW) ||
	      (type == EV_SHARED_SUBFLOW) ||
	      (type == EV_BIN) ||
	      (type == EV_PLOT) ||
              (type == EV_NULL_SYMBOL))) 
        {
           tr_error_handler (CONTINUE, NEW_FLOW, TR,
              "ERROR_4_STR", 0, __FILE__, __LINE__,
	      "EVO_FlowNode::PutExecuteObj:  Illegal type" ,ev_GetTypeStr(type),
              "for EVO_FlowNode Execute object: ",
	       EV_NS(exec_obj->GetDisplayName()));
	   TR_DEBUG2(FLOW_NODE, BIT_22, FALSE,
		  "ENTER EVO_FlowNode::PutExecuteObj(exec_obj = %s): this = %s",
		  exec_obj->Id(), Id());
           return;
        }
    }
    
    BaseSymbol* curr_exec_obj = ExecuteObj.dref();

    if (curr_exec_obj != NULL)
    {
	curr_exec_obj->DelAncestor(this);
	switch (curr_exec_obj->GetType())
	{
	  case EV_CTEST:
	  case EV_ETEST:
	  case EV_UTEST:
	    ((EVO_Test *)curr_exec_obj)->GetEntryMcl().DelParent(EntryMcl);
	    ((EVO_Test *)curr_exec_obj)->GetExitMcl().DelParent(ExitMcl);
	    break;
	  case EV_SUBFLOW:
	    // do not destrcut the subflow if the object to replace it with is
	    // a NULL symbol. This will happen when we are overlaying the subflow
	    // and the subflow is in the process of being destructed. This method
	    // is being called from the NullSymbol PostChange.
	    if (exec_obj == NULL && exec_obj->GetType() != EV_NULL_SYMBOL)
	      curr_exec_obj->Destruct();
	    break;
	  default:
	    break;
	}
    }

    if (exec_obj != NULL)
    {
	if (type == EV_SHARED_SUBFLOW)
	{

            EV_CURTP->DisableDerivedPrivacyUpdate();

	    EVO_SharedSubFlow* shared   = (EVO_SharedSubFlow *)exec_obj; 
	    EVO_SubFlow* first_instance = shared->GetFirstSubFlow();
	    if (first_instance == NULL || first_instance->NumAncestors() > 0)
	    {

		EVO_SubFlow* instance = new(BASE_SYMBOL_SHMINFO) EVO_SubFlow(NULL, shared);
		ExecuteObj = *instance;
		instance->AddAncestor(this);
		SharedFlowNode->PutExecuteObj(instance, update_name);	
		TR_DEBUG1(FLOW_NODE, BIT_22, FALSE,
			  "EXIT EVO_FlowNode::PutExecuteObj(): new a instance %x",
			  instance);
	    }
	    else
	    {
		ExecuteObj = *first_instance;
		first_instance->AddAncestor(this);
		SharedFlowNode->PutExecuteObj(first_instance, update_name);
	    }	

            EV_CURTP->EnableDerivedPrivacyUpdate();

	}
	else
	{
	    if (EVT_IS_TEST(type))
	    {
		((EVO_Test *)exec_obj)->GetEntryMcl().AddParent(EntryMcl);
		((EVO_Test *)exec_obj)->GetExitMcl().AddParent(ExitMcl);
	    }

	    ExecuteObj = *exec_obj;
	    exec_obj->AddAncestor(this);
	    SharedFlowNode->PutExecuteObj(exec_obj, update_name);
	}

	SetPortSelect(NULL); // default
    }
    else
    {
	ExecuteObj.SetNull();
	SharedFlowNode->PutExecuteObj(exec_obj, update_name);
    }

//    IncTransactionCount(FN_EXECUTEOBJ_TC);    

    TR_DEBUG0(FLOW_NODE, BIT_22, FALSE,
	      "EXIT EVO_FlowNode::PutExecuteObj()");
}

bool EVO_FlowNode::IsTestGroup() const
{
    return SharedFlowNode->IsTestGroup();
}

bool EVO_FlowNode::IsCTestGroup() const
{
    return SharedFlowNode->IsCTestGroup();
}

bool EVO_FlowNode::IsTestGroupType() const
{
    return SharedFlowNode->IsTestGroupType();
}

bool EVO_FlowNode::IsTempObj() const
{
    return SharedFlowNode->IsTempObj();
}

void EVO_FlowNode::SetTempObj()
{
    SharedFlowNode->SetTempObj();
}

void EVO_FlowNode::CreateTestGroup(const char *midName)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    // as part of the initial TestGroup work, we no longer allow the exec object to be
    // changed, so if we already have one ignore the request as this is an internal error
    if (!ExecuteObj.IsNull())
      return;

    // create a new utest exec obj
    SharedFlowNode->CreateTestGroup(midName);

    // get the created exec obj and update
    BaseSymbol *exec = SharedFlowNode->GetExecuteObj();
    if (exec) {
        ExecuteObj = *exec;
        exec->AddAncestor(this);
        ((EVO_Test *)exec)->GetEntryMcl().AddParent(EntryMcl);
        ((EVO_Test *)exec)->GetExitMcl().AddParent(ExitMcl);
	SetPortSelect(0); // default

        // add ports
        int num = ((EVO_Test *)exec)->GetNumOfPortExprs();
        for (int idx = 0; idx < num; ++idx)
            ObtainExitPort(idx);
    }
}

void EVO_FlowNode::CreateCTestGroup()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    // as part of the initial TestGroup work, we no longer allow the exec object to be
    // changed, so if we already have one ignore the request as this is an internal error
    if (!ExecuteObj.IsNull())
      return;

    // create a new ctest exec obj
    SharedFlowNode->CreateCTestGroup();

    // get the created exec obj and update
    BaseSymbol *exec = SharedFlowNode->GetExecuteObj();
    if (exec) {
        ExecuteObj = *exec;
        exec->AddAncestor(this);
        ((EVO_Test *)exec)->GetEntryMcl().AddParent(EntryMcl);
        ((EVO_Test *)exec)->GetExitMcl().AddParent(ExitMcl);
	SetPortSelect(0); // default
        
        // add ports
        int num = ((EVO_Test *)exec)->GetNumOfPortExprs();
        for (int idx = 0; idx < num; ++idx)
            ObtainExitPort(idx);
    }

}


UTL_UTest* EVO_FlowNode::GetTestGroupExecObj()
{
  Resync();
  BaseSymbol* rval = ExecuteObj.dref();

  if (rval != NULL && rval->GetType() == EV_UTEST)
    return (UTL_UTest* )rval;
  else
    return NULL;
}


EVO_CTest* EVO_FlowNode::GetCTestGroupExecObj()
{
  Resync();
  BaseSymbol* rval = ExecuteObj.dref();

  if (rval != NULL && rval->GetType() == EV_CTEST)
    return (EVO_CTest* )rval;
  else
    return NULL;
}

EVO_FlowNode *EVO_FlowNode::CloneTestGroup(const char *name, bool addToSubFlow)
{
    if (!IsTestGroupType())
        return 0;

    EVO_FlowNode *newNode = new(BASE_SHMINFO) EVO_FlowNode(*this);
    newNode->Rename(name);
    newNode->ClearChildState();

    if (addToSubFlow) {
        newNode->Move(GetX() + 15, GetY() + 15);

        EVO_SubFlow *subflow = GetSubFlowParent();
        if (subflow)
            subflow->PutFlowNode(newNode);
    }

    return newNode;
}

void EVO_FlowNode::CopySharedFlowNode(const EVO_SharedFlowNode *shared,
                                      bool doNotify, const FlowNodeMap *nodeMap)
{
    if (!shared)
        return;

    switch (shared->GetType()) {
      case EV_TESTGROUP:
          SharedFlowNode = *new(BASE_SYMBOL_SHMINFO)
                  UNO_TestGroup(*(const UNO_TestGroup *)shared, this, doNotify, nodeMap);
          break;

      case EV_CTESTGROUP:
          SharedFlowNode = *new(BASE_SYMBOL_SHMINFO)
                  UNO_CTestGroup(*(const UNO_CTestGroup *)shared, this, doNotify, nodeMap);
          break;

      default:
          SharedFlowNode = *new(BASE_SYMBOL_SHMINFO)
                  EVO_SharedFlowNode(*shared, this, doNotify, nodeMap);
          break;
    }
}


const char* EVO_FlowNode::
GetExecuteObjName() //const
{
    Resync();

    const char* objname = NULL;
    if (!ExecuteObj.IsNull())
        objname = ExecuteObj->GetDisplayName();
    else
	objname	= NULL; 

    TR_DEBUG2(FLOW_NODE, BIT_22, FALSE,
	      "EVO_FlowNode::GetExecuteObjName(): returning = %s, this = %s",
	      EV_NS(objname), Id());
    
    return objname;
}

BaseSymbol* EVO_FlowNode::
GetExecuteObj()
{
    Resync();
    BaseSymbol* rval = ExecuteObj.dref();

    if (rval != NULL && rval->GetType() == EV_SUBFLOW)
	((EVO_SubFlow *)rval)->Resync();

    TR_DEBUG2(FLOW_NODE, BIT_22, FALSE,
	      "EVO_FlowNode::GetExecuteObj(): returning = %08x, this = %s",
	      rval, Id());

    return rval;
}

void EVO_FlowNode::
PutSuspendObj (BaseSymbol *suspend_obj)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__,__LINE__);
    TR_DEBUG2 (FLOW_NODE, BIT_22, FALSE,
      	"ENTER EVO_FlowNode::PutSuspendObj (suspend_obj = 0x%X): this = %s",
		suspend_obj, Id ());
    if ( suspend_obj != NULL )
    {
        ev_type type = suspend_obj -> GetType ();
        EV_ASSERT1 ((type == EV_SUSPEND) ||
	  	  (type == EV_NULL_SYMBOL),
		    "EVO_FlowNode::PutSuspendObj: "
		    "Illegal type %s for EVO_FlowNode Suspend object",
	          	ev_GetTypeStr (type));
        TR_DEBUG2 (FLOW_NODE, BIT_22, FALSE,
		"EVO_FlowNode::PutSuspendObj (suspend_obj = %s): this = %s",
		suspend_obj -> Id (), Id ());
        BaseSymbol* curr_suspend_obj = SuspendObj.dref();
        if (curr_suspend_obj != NULL)
           curr_suspend_obj -> DelAncestor (this);
        SuspendObj = *suspend_obj;
        suspend_obj -> AddAncestor (this);
	SharedFlowNode -> PutSuspendObj (suspend_obj);
    }
    else  // allow suspend object to be cleared 3-28-95 VG
    {
        BaseSymbol* curr_suspend_obj = SuspendObj.dref();
        if (curr_suspend_obj != NULL)
            curr_suspend_obj -> DelAncestor (this);
	SharedFlowNode -> PutSuspendObj (NULL);
        SuspendObj.SetNull();
    }
    IncTransactionCount(FN_SUSPENDOBJ_TC);    
}

BaseSymbol* EVO_FlowNode::
GetSuspendObj()
{
    BaseSymbol* rval = SuspendObj.dref();

    TR_DEBUG2(FLOW_NODE, BIT_22, FALSE,
	      "EVO_FlowNode::GetSuspendObj (): returning = %08x, this = %s",
	      rval, Id ());

    return rval;
}

EVO_Calibration* EVO_FlowNode::
GetCalObj()
{
    return Calibration.dref();
}

bool EVO_FlowNode::AllowedToUseCompCal(EV_String *errmsg)
{
  bool allowed = false;

  // Composite calibration objects are only allowed to be used in concurrent tests.
  // So before a composite cal can be selected, we also require that the flow node 
  // already have an execution object so we can determine if it is a concurrent test.
  BaseSymbol *exec_obj = GetExecuteObj();
  if (exec_obj) {
    if (exec_obj->GetType() == EV_CTEST)
      allowed = true;
    else if (errmsg != NULL)
      errmsg->concatSprintf("%s is not a Concurrent Test", EV_NS(exec_obj->GetName()));
  }
  else if (errmsg != NULL) {
      errmsg->concatSprintf("this FlowNode has no execution object");    
  }
  
  return allowed;
}


evm_MethodPtrRec& EVO_FlowNode::
GetTestMethodPtr(int index)
{
    if (MidArray[index].IsNull())
        MidArray[index] = *new(BASE_SYMBOL_SHMINFO) evm_MethodPtrRec();
        
    TR_DEBUG3(FLOW_NODE, BIT_23, FALSE,
	      "EVO_FlowNode::GetMid(index = %d): returning %s, this = %s",
	      index, MidArray[index]->Id(), Id());
    
    return *MidArray[index].dref();
}

void EVO_FlowNode::
SyncMethodsToShared()
{
    EVO_SharedFlowNode *shared = GetSharedFlowNode();
    int new_num_blocks = shared->NumBlocksInTMMidArray();
    int old_num_blocks = MidArray.LargestDefined();
    for (int block_idx = 0; block_idx <= new_num_blocks; ++block_idx)
      GetTestMethodPtr(block_idx).PutTestMethodPtr (shared->GetTMMid(block_idx));

    for (int old_blocks = new_num_blocks + 1; old_blocks <= old_num_blocks; old_blocks++)
      GetTestMethodPtr(old_blocks).PutTestMethodPtr (BaseSymbolPtr::SHMNULL());
}


void EVO_FlowNode::
MarkMethodsAsDirty()
{
  int num_blocks = MidArray.LargestDefined();
  for (int ii = 0; ii <= num_blocks; ii++) {
    GetTestMethodPtr(ii).SetDirty();
  }
}


ev_param_check_t EVO_FlowNode::GetParamCheckStatus () const
{ 
  ev_param_check_t stat = EVT_NoParamCheckFails;
  if (!SharedFlowNode.IsNull())
    stat =  SharedFlowNode->GetParamCheckStatus();

  return stat;
}


void EVO_FlowNode::SetParamCheckStatus (ev_param_check_t stat)
{
  if (!SharedFlowNode.IsNull())
    SharedFlowNode->SetParamCheckStatus(stat);
}


Expr* EVO_FlowNode::
GetLastExecTimeExpr()
{
    TR_DEBUG1(FLOW_NODE, BIT_24, FALSE,
          "EVO_FlowNode::GetLastExecTimeExpr(): this = %s",
          Id());

    return FlowNodeTimer.GetLastExecTimeExpr();
}

Expr* EVO_FlowNode::
GetCumulativeTimeExpr()
{
    TR_DEBUG1(FLOW_NODE, BIT_24, FALSE,
          "EVO_FlowNode::GetCumulativeTimeExpr(): this = %s",
          Id());
    
    return FlowNodeTimer.GetCumulativeTimeExpr();
}

void EVO_FlowNode::
AddSpecPair(EVO_Spec* spec, const char* cat)
{
    TR_DEBUG3(FLOW_NODE, BIT_25, FALSE,
	      "ENTER EVO_FlowNode::AddSpecPair(spec = %08x, cat = %s): this = %s",
	      spec, EV_NS(cat), Id());
    SharedFlowNode->AddSpecPair(spec, cat);
    EntryMcl.SetNeedsEval();
    ExitMcl.SetNeedsEval();
    MarkSetupMclNeedsEval();
    IncTransactionCount(FN_MCL_TC);    
    TR_DEBUG0(FLOW_NODE, BIT_25, FALSE,
	      "EXIT EVO_FlowNode::AddSpecPair()");        
}

void EVO_FlowNode::
DeleteSpecPair(EVO_Spec* spec)
{
    TR_DEBUG2(FLOW_NODE, BIT_25, FALSE,
	      "ENTER EVO_FlowNode::DeleteSpecPair(spec = %08x): this = %s",
	      spec, Id());
    SharedFlowNode->DeleteSpecPair(spec);
    EntryMcl.SetNeedsEval();
    ExitMcl.SetNeedsEval();
    MarkSetupMclNeedsEval();
    IncTransactionCount(FN_MCL_TC);    
    TR_DEBUG0(FLOW_NODE, BIT_25, FALSE,
	      "EXIT EVO_FlowNode::DeleteSpecPair()");        
}

int EVO_FlowNode::
ExecSpec()
{
   Region_Timer rt( "EVO_FlowNode::ExecSpec", __FILE__, __LINE__, this );
    TR_DEBUG1(FLOW_NODE, BIT_25, FALSE,
	      "EVO_FlowNode::ExecSpec(): this = %s",
	      Id());

    return SharedFlowNode->ExecSpec();
}

boolean EVO_FlowNode::
IsSpecCatRunTimeVariant() const
{
    TR_DEBUG1(FLOW_NODE, BIT_25, FALSE,
	      "EVO_FlowNode::IsSpecCatRunTimeVariant(): this = %s",
	      Id());
    return SharedFlowNode->IsSpecCatRunTimeVariant();
}

int EVO_FlowNode::
GetCatNum(EVO_Spec* spec) const
{
    TR_DEBUG2(FLOW_NODE, BIT_25, FALSE,
	      "EVO_FlowNode::GetCatNum(spec = %08x): this = %s",
	      spec, Id());
    return SharedFlowNode->GetCatNum(spec);
}

Expr* EVO_FlowNode::
GetCatNumExpr(EVO_Spec* spec)
{
    TR_DEBUG2(FLOW_NODE, BIT_25, FALSE,
	      "EVO_FlowNode::GetCatNumExpr(spec = %08x): this = %s",
	      spec, Id());
    return SharedFlowNode->GetCatNumExpr(spec);
}


int EVO_FlowNode::
GetState() const
{
    return SharedFlowNode->GetState();
}

void EVO_FlowNode::
SetPortNumber(int port_number)
{
    SharedFlowNode->SetPortNumber(port_number);
}

int EVO_FlowNode::
GetPortNumber() const
{
    return SharedFlowNode->GetPortNumber();
}

void EVO_FlowNode::
SetSyncPoint(boolean sync_point)
{
    SharedFlowNode->SetSyncPoint(sync_point);
}

void EVO_FlowNode::
SetAlignmentAnchor(boolean alignment_anchor)
{
    SharedFlowNode->SetAlignmentAnchor(alignment_anchor);
}

boolean EVO_FlowNode::
IsSyncPoint() const
{
    return SharedFlowNode->IsSyncPoint();
}

boolean EVO_FlowNode::
IsAlignmentAnchor() const
{
    return SharedFlowNode->IsAlignmentAnchor();
}

int EVO_FlowNode::GetSyncPointId() const
{
  return SharedFlowNode->GetSyncPointId();
}

void EVO_FlowNode::
Move(int nx, int ny)
{
    SharedFlowNode->Move(nx, ny);
}

int EVO_FlowNode::
GetX() const
{
    return SharedFlowNode->GetX();
}

int EVO_FlowNode::
GetY() const
{
    return SharedFlowNode->GetY();
}

void EVO_FlowNode::
PutUIF(int value)
{
    SharedFlowNode->PutUIF(value);
}

int EVO_FlowNode::
GetUIF() const
{
    return SharedFlowNode->GetUIF(); 
}

ev_FlowTimers* EVO_FlowNode::
GetFlowNodeTimer()
{
    return &FlowNodeTimer;
}

EV_Mcl *EVO_FlowNode::
GetSetupMcl (int col) const
{
    if ((col >= 0) && (col < PerColumnSetup.GetSize ())) {
	EVf_PerColumnSetup *Setup = PerColumnSetup[col].dref ();
	if (Setup != NULL)
	    return Setup -> GetMcl ();
    }
    return NULL;
}

EV_Mcl *EVO_FlowNode::
GetReferencedTestSetupMcl (int index) const
{
    if ((index >= 0) && (index < ReferencedTestSetup.GetSize ())) {
	EVf_ReferencedTestSetup *Setup = ReferencedTestSetup[index].dref ();
	if (Setup != NULL) {
	    return Setup -> GetMcl ();
	}
    }
    return NULL;
}

void EVO_FlowNode::
MarkSetupMclNeedsEval ()
{
    // Mark the per column MCLs for re-evaluation
    for (int col = 0; col < PerColumnSetup.GetSize (); col++) {
        EV_Mcl *col_mcl = GetSetupMcl (col);
        if (col_mcl != NULL) {
            col_mcl -> SetNeedsEval();
        }
    }
    // Also mark the ReferencedTest Entry/Exit MCLs for re-evaluation
    // (so separate notification is not needed when AdapaterBoard is changed)
    for (int index = 0; index < ReferencedTestSetup.GetSize (); index++) {
        EV_Mcl *reftest_mcl = GetReferencedTestSetupMcl (index);
        if (reftest_mcl != NULL) {
            reftest_mcl -> SetNeedsEval();
        }
    }
    // Mark the executable object's timing setup needs evaluation
    BaseSymbol *exec_obj = ExecuteObj.dref ();	// Do not use GetExecuteObj (); as it would cause end less recursion.
    if (exec_obj && EVT_OBJ_IS_TEST(exec_obj)) {
	((EVO_Test *)exec_obj) -> MarkTimingSetupDirty ();
    }
}

void EVO_FlowNode::
ExecuteEntryMcl(boolean in_vmem, boolean do_param_check)
{
#ifdef PHASE_EXEC_LIB
    BaseSymbol *exec = GetExecuteObj();
    if (exec && EVT_OBJ_IS_CTEST(exec)) { // Concurrent Test
	GetEntryMcl().ExecuteNonStoredState(in_vmem);
    }
    else { // C++Test and ETest
	GetEntryMcl().Execute(in_vmem, do_param_check);
    }
#else
    // to avoid compilation warning under other phases
    //in_vmem;
    //do_param_check;
#endif
}

int EVO_FlowNode::
SetAsActiveFlowNode()
{
    if( EV_CURTP->GetExecNestLevel() <= 1 ) {
	EV_CURTP->SetActiveEVOFlowNode( this );
	return 1;
    }
    return 0;
}

void EVO_FlowNode::
DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
	Resync();
	BaseSymbol::DebugDump__vtl(file, indent);

	fprintf(file, "%sDebugDump: %s at (%d, %d)\n",
		EV_NS(Indent(indent)), EV_NS(Id()), GetX(), GetY());

        fprintf(file, "%sSubFlowParent = %s\n",
                EV_NS(Indent(indent+1)), EV_NS(SubFlowParent->Id()));

        fprintf(file, "%sSharedFlowNode = %s\n",
                EV_NS(Indent(indent+1)), EV_NS(SharedFlowNode->Id()));

	int i = 0;
	for (i = 0; i <= ExitPort.LargestDefined(); i++)
	{
	    fprintf(file, "%sExitPort[%d]:\n",
		    EV_NS(Indent(indent+1)), i);
	    ExitPort[i]->DebugDump(file, indent+2);
	}

        int numExitedPorts = LastExitedPort.LargestDefined() + 1;
        fprintf(file, "%sThere are %d entries in LastExitedPort:\n", 
                EV_NS(Indent(indent+1)), numExitedPorts);
	for (i = 0; i < numExitedPorts; i++)
	{
	    fprintf(file, "%sLastExitedPort[%d] = %d\n", 
		    EV_NS(Indent(indent+2)), i, LastExitedPort[i]);
        }

        const Expr *expr = TestIDExpr.dref();
        fprintf(file, "%sTestIDExpr = %s\n",
                EV_NS(Indent(indent+1)), expr ? EV_NS(expr->Id()) : "NULL");

	fprintf(file, "%sPortSelectExpr = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(PortSelectExpr.Id()));

	BaseSymbol* bs_ptr = ExecuteObj.dref();
	if (bs_ptr != NULL) 
            fprintf(file, "%sExecuteObj = %s\n", EV_NS(Indent(indent+1)), EV_NS(ExecuteObj->Id()));
	else
            fprintf(file, "%sBaseSymbolPtr ExecuteObj= NULL\n", EV_NS(Indent(indent+1)));
	
	bs_ptr = SuspendObj.dref();
	if (bs_ptr != NULL) 
            fprintf(file, "%sSuspendObj = %s\n", EV_NS(Indent(indent+1)), EV_NS(SuspendObj->Id()));
	else
            fprintf(file, "%sBaseSymbolPtr SuspendObj= NULL\n", EV_NS(Indent(indent+1)));

        fprintf(file, "%sCalibration = %s\n",
                EV_NS(Indent(indent+1)), EV_NS(Calibration->Id()));

	int num_blocks = MidArray.LargestDefined();
        for (i = 0; i <= num_blocks; i++)
          {
            if (!MidArray[i].IsNull())
              fprintf(file, "%sMidArray[%d] = %s %s dirty\n",
                      EV_NS(Indent(indent+1)), i, 
                      EV_NS(MidArray[i]->Id()),
                      MidArray[i]->IsDirty() ? "is" : "is not");
          }
	
	for (i = 0; i < EVg_MAX_WALK_INDEX; i++)
	    fprintf(file, "%snode_visited[%d] = %d\n",
		    EV_NS(Indent(indent+1)), i, node_visited[i]);

	fprintf(file, "%sEntryMcl:\n",
		EV_NS(Indent(indent+1)));
	EntryMcl.DebugDump(file, indent+2);

	fprintf(file, "%sExitMcl:\n",
		EV_NS(Indent(indent+1)));
	ExitMcl.DebugDump(file, indent+2);

	if (TR_DEBUG (NEW_FLOW, BIT_17, 0)) { // (0x00020000) to get PerColumnSetup, ReferencedTestSetup
	    int num_per_col_setup = PerColumnSetup.GetSize ();
	    fprintf(file, "%sPerColumnSetup: Total Setup = %d\n", EV_NS(Indent(indent+1)), num_per_col_setup);
	    for (i = 0; i < num_per_col_setup; i++) {
		EVf_PerColumnSetup *Setup = (EVf_PerColumnSetup *) PerColumnSetup[i].dref ();
		if (Setup != NULL) {
		    fprintf (file, "%s[%d] = %p\n", EV_NS(Indent(indent+2)), i, Setup);
		    Setup -> DebugDump (file, indent + 3);
		}
	    }
	    int num_reftest_setup = ReferencedTestSetup.GetSize ();
	    fprintf(file, "%sReferencedTestSetup: Total Setup = %d\n", EV_NS(Indent(indent+1)), num_reftest_setup);
	    for (i = 0; i < num_reftest_setup; i++) {
		EVf_ReferencedTestSetup *Setup = (EVf_ReferencedTestSetup *) ReferencedTestSetup[i].dref ();
		if (Setup != NULL) {
		    fprintf (file, "%s[%d] = %p\n", EV_NS(Indent(indent+2)), i, Setup);
		    Setup -> DebugDump (file, indent + 3);
		}
	    }
	}

	fprintf(file, "%sTransactionCount = %d\n",
		EV_NS(Indent(indent+1)), TransactionCount);

	for (i = FN_TESTID_TC; i < MAX_FN_TC_ITEM; i++)
	    fprintf(file, "%sTCList[%d] = %d\n",
		    EV_NS(Indent(indent+1)), i, TCList[i]);
	
        fprintf(file, "%sRunNumber = %d\n", EV_NS(Indent(indent+1)), RunNumber);

        fprintf(file, "%sFlowNodeTimer:\n", EV_NS(Indent(indent+1)));
        FlowNodeTimer.DebugDump(file, indent+2);
        fprintf(file, "%sCalTransactionCount = %" __PRI64_PREFIX "d, system trans count = %" __PRI64_PREFIX "d\n",
                EV_NS(Indent(indent)),
                CalTransactionCount.GetInt64(),
                EV_CURTP->GetCalTransactionCount().GetInt64() );//32_to_64_porting
        fprintf(file, "%sCalID = %s\n",
                EV_NS(Indent(indent)),
                EV_NS(CalID.Id()));
        

        fprintf(file, "%sFailingMinorId: ", EV_NS(Indent(indent)));
        FailingMinorId.DebugDump(file,indent);
        fprintf(file, "\n");
        
	fprintf(file, "%sEnd of EVO_FlowNode %s DebugDump\n",
		EV_NS(Indent(indent)), EV_NS(Id()));
}

void EVO_FlowNode::
InitTPCache__vtl(evc_prog_reset_t)
{
    EntryMcl.SetNeedsEval();
    ExitMcl.SetNeedsEval();
    MarkSetupMclNeedsEval();
}

void EVO_FlowNode::
SetChange__vtl (const EVO_Status & status)
{
    if (status.IsChangeBitSet (EVO_Status::ChangedExpr)) {
        EntryMcl.SetNeedsEval();
        ExitMcl.SetNeedsEval();
	MarkSetupMclNeedsEval();
	EVO_SharedFlowNode* shared_flow_node = GetSharedFlowNode();
        if (shared_flow_node)
            shared_flow_node->MarkMidsAsDirty(); // test method args might change
    }
}

void EVO_FlowNode::
SetAncChange__vtl(BaseStatusObj* childobj, const EVO_Status& status,
		  EVO_StatusData* data)
{
    TR_DEBUG1(FLOW_NODE, BIT_26, FALSE, "Enter EVO_FlowNode::SetAncChange__vtl(): "
			      "this = %s", Id());

    EVO_SharedFlowNode* shared_flow_node = GetSharedFlowNode();
    if (shared_flow_node)
    {
	boolean update_pointer = FALSE;
	if (status.IsChangeBitSet(EVO_Status::DeletedSubObj))
	    update_pointer = TRUE;
	if (status.IsChangeBitSet(EVO_Status::ChangedSubObj))
	    update_pointer = TRUE;
	if (status.IsChangeBitSet(EVO_Status::RenameSubObj))
	    update_pointer = TRUE;
        if (status.IsChangeBitSet(EVO_Status::ChangedExpr) || update_pointer)
        {
            EntryMcl.SetNeedsEval();
            ExitMcl.SetNeedsEval();
	    MarkSetupMclNeedsEval();
            shared_flow_node->MarkMidsAsDirty(); // test method args might change
            MarkMethodsAsDirty();                // flag param check / initialize to run
            SetParamCheckStatus(EVT_NoParamCheckFails); // clear param check failed flag
            EV_CURTP->SetNeedsParamCheck();      // set global flag triggering param check on next run
        }
        if (status.IsChangeBitSet(EVO_Status::ChangedCalSetup))
        {
            CalTransactionCount.Reset(); // force a recheck on the calibration
	    MarkSetupMclNeedsEval();
        }
                     
    
	if (update_pointer == TRUE)
	{
	    if (data != NULL)
	    {
		if (data->GetType() == EVO_StatusData::SubObjChange)
		{
		    EVO_SubObjChangeData* real_data = (EVO_SubObjChangeData *)data;
		    const BaseSymbol* old_symbol = real_data->GetOldSymbol();
			// this is the sub-object that changed
		    const BaseSymbol* new_symbol = real_data->GetNewSymbol();
			// any reference to old_symbol should be changed to
			// reference new_symbol
		    EV_ASSERT0(old_symbol != NULL, "NULL old symbol");
		    EV_ASSERT0(new_symbol != NULL, "NULL new symbol");

		    TR_DEBUG3(FLOW_NODE, BIT_26, FALSE,
			      "EVO_FlowNode::SetAncChange__vtl(): "
			      "old_symbol = %s, new_symbol = %s, this = %s",
			      old_symbol->Id(), new_symbol->Id(), Id());

		    BaseSymbol* exec_obj = ExecuteObj.dref();
		    
		    if ((exec_obj != NULL) && (exec_obj == old_symbol))
			PutExecuteObj((BaseSymbol *)new_symbol);
                    else if ((!Calibration.IsNull())&& (Calibration.dref() == old_symbol) &&
                             ((new_symbol -> GetType() == EV_CALIBRATION) || new_symbol->GetType()== EV_NULL_SYMBOL))
                        PutCalObj ((EVO_Calibration *) new_symbol);
		}
	    } else {
		if (status.IsChangeBitSet(EVO_Status::DeletedSubObj)) {
		    const BaseStatusObj* exec_obj = ExecuteObj.dref();
		    if (exec_obj == childobj) {
		        TR_DEBUG1(FLOW_NODE, BIT_26, FALSE,
			      "EVO_FlowNode::SetAncChange__vtl(): "
			      "Resetting ExecuteObj this = %s",
			      Id());

			ExecuteObj = BaseSymbolPtr();
		    }

		    const BaseStatusObj* susp_obj = (BaseStatusObj *) GetSuspendObj();
		    if (susp_obj == childobj) {
		        TR_DEBUG1(FLOW_NODE, BIT_26, FALSE,
			      "EVO_FlowNode::SetAncChange__vtl(): "
			      "Resetting SuspendObj this = %s",
			      Id());

			SuspendObj = BaseSymbolPtr();
		    }
		    const BaseStatusObj* cal_obj = Calibration.dref();
		    if (cal_obj == childobj) {
		      ClearCalObj();
		    }
		}

		if (status.IsChangeBitSet(EVO_Status::RenameSubObj)) {
		    TR_DEBUG1(FLOW_NODE, BIT_26, FALSE,
			      "EVO_FlowNode::SetAncChange__vtl(): "
			      "Pass on the Rename change to Ancestors for ExecuteObj this = %s",
			      Id());

            // If the BaseSymbol is anything but an EV_SUBFLOW, reset the exit expression.
            
            BaseSymbol* rval = ExecuteObj.dref();
            if (rval != NULL && rval->GetType() != EV_FLOWNODE)
                SetPortSelect(0); // default

		    for (int ii = 0; ii < NumAncestors(); ii++)
		    {
		        const BaseStatusObj* exec_obj = (BaseStatusObj *) GetExecuteObj();
		        if (exec_obj == childobj) {
			    GetAncestor(ii) -> SetAncChange(this, status);
			}
			else {
			    GetAncestor(ii) -> SetAncChange(childobj, status);
			}
		    }
		}
	    }
	}
    }

    TR_DEBUG1(FLOW_NODE, BIT_26, FALSE, "Leaving EVO_FlowNode::SetAncChange__vtl(): "
			      "this = %s", Id());
}

const char *EVO_FlowNode::GetDisplayName__vtl() const
{
    return (SharedFlowNode->IsTempObj() ? 0 : SharedFlowNode->GetName());
}

stgcore::Privacy EVO_FlowNode::GetDerivedPrivacy__vtl() const
{
    return SharedFlowNode->GetDerivedPrivacy();
}

int EVO_FlowNode::GetNumDerivedPrivacyTrail__vtl() const
{
    return SharedFlowNode->GetNumDerivedPrivacyTrail();
}

std::vector<const char*> EVO_FlowNode::GetDerivedPrivacyTrail__vtl() const
{
    return SharedFlowNode->GetDerivedPrivacyTrail();
}

void EVO_FlowNode::
UpdateRunData() const
{
    if (SubFlowParent.IsNull())
        return;

    // 2/2013, SPR144623, diana
    // Comparing the node RunNumber to the parent SubFlow does not handle many
    // situations and leaves stale arc coloring from the previous run. 
    // Updated to compare to a global RunNumber. Note that this is not really a
    // RunNumber since it will be set to match the Global number even when it did not
    // run. It is really more like a transaction count. 
    if (RunNumber != EV_CURTP->GetRunNumber())
    {
	EVO_FlowNode* This = (EVO_FlowNode*)this; 
	This->LastExitedPort.Zap();
			// Make sure that all the info in LastExitedPort is back
			// to its default value.
	
	This->RunNumber = EV_CURTP->GetRunNumber(); 
    }
}

const char *EVO_FlowNode::CreateNewName(const char *name)
{
    int count = -1;
    return GenerateNewName(name, count);
}


// SPR145643 - added enable expr to FlowNode
void EVO_FlowNode::SetEnableExpr(const char *enableVal)
{
  SharedFlowNode->SetEnableExpr(enableVal);
}

const Expr& EVO_FlowNode::GetEnableExpr()
{
  return SharedFlowNode->GetEnableExpr();
}


/***************************************************************************
                  class EVO_SharedFlowNode
 ***************************************************************************/

EVO_SharedFlowNodeArray::
EVO_SharedFlowNodeArray(const EVO_SharedFlowNodeArray& array,
			const EVO_FlowNodeArray* flownode_array,
			EVO_SharedSubFlow* parent,
			const ev_ShmDebugInfo &debugInfo) :
  EVO_SharedFlowNodeShallowArray(debugInfo)
{
    for (int i = flownode_array->LargestDefined(); i >= 0; i--)
    {
	if (!array[i].IsNull())
	{
	    EV_ASSERT2(!(*flownode_array)[i].IsNull(),
		      "EVO_SharedFlowNodeArray::EVO_SharedFlowNodeArray: "
		      "!array[%d].IsNull() but flownode_array[%d].SetNull()",
		       i, i);
	    (*this)[i] = *(*flownode_array)[i]->GetSharedFlowNode();
	    (*this)[i]->PutSharedSubFlowParent(parent, i);
	}
    }
}

EVO_SharedFlowNode::
EVO_SharedFlowNode(EVO_FlowNode* first_instance, const char* name, ev_type type)
  : BaseSymbol((IsSharedFlowNodeType(type) ? type : EV_SHARED_FLOWNODE), name),
    SharedSubFlowParent(),
    FlowNodeInstance(BASE_SYMBOL_SHMINFO),
    FreeInstance(BASE_SYMBOL_SHMINFO),
    NumberOfInstance(0),
    State(-1),
    ExitPortMap(BASE_SYMBOL_SHMINFO),
    ParentNode(BASE_SYMBOL_SHMINFO),
    SpecCat(BASE_SYMBOL_SHMINFO),
    SpecCatExprStatus((ExprStatusType)0),
    PortSelectStr(),
    BasePeriodExpr(*this, GetSharedString(FLOWNODE_BASEPERIOD_EXPR)),
    TCList(BASE_SYMBOL_SHMINFO, 1, 1, MAX_FN_TC_ITEM),
    TransactionCount(1),
    PortNumber(-1),
    ExecuteObj(),
    SuspendObj(),
    Calibration(),
    TMMidArray(BASE_SYMBOL_SHMINFO),
    SyncPoint(FALSE),
    AlignmentAnchor(FALSE),
    portX(-1),
    portY(-1),
    UIFGraphicalValue(NO_UIF_PREFERENCE),
    ParamCheckStatus(EVT_NoParamCheckFails),
    temporary(false),
    keepInstances(false),
    EnableExpr(*this, GetSharedString(FLOWNODE_ENABLE_EXPR)),
    SyncPointId(-1)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(first_instance != NULL,
	       "EVO_SharedFlowNode::EVO_SharedFlowNode: "
	       "first_instance = NULL");
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_SharedFlowNode::EVO_SharedFlowNode"
	      "(first_instance = %s): this = %s",
	      first_instance->Id(), Id());

    const Expr *expr = first_instance->GetTestIDExpr();
    if (expr) {
        const char *testid_str = expr->GetString();
        if (testid_str == NULL) testid_str = "";
        PutTestIDStr(testid_str);
    }
    PutFlowNode(first_instance);

    PutCalObj(NULL); // force to StandardCal

    EnableExpr.FixType(EXPR_BOOLEAN);
    EnableExpr.Change("TRUE");

    TR_DEBUG0(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_SharedFlowNode::EVO_SharedFlowNode(first_instance)");
}

EVO_SharedFlowNode::
EVO_SharedFlowNode(const EVO_SharedFlowNode& shared,
		   EVO_FlowNode* first_instance, boolean doNotify, const FlowNodeMap *nodeMap)
  : BaseSymbol(shared, doNotify),
    SharedSubFlowParent(),
    FlowNodeInstance(BASE_SYMBOL_SHMINFO),
    FreeInstance(BASE_SYMBOL_SHMINFO),
    NumberOfInstance(0),
    State(-1),
    ExitPortMap(BASE_SYMBOL_SHMINFO),
    ParentNode(shared.ParentNode, BASE_SYMBOL_SHMINFO),
    SpecCat(shared.SpecCat, this, BASE_SYMBOL_SHMINFO),
    SpecCatExprStatus((ExprStatusType)0),
    PortSelectStr(),
    BasePeriodExpr(*this, GetSharedString(FLOWNODE_BASEPERIOD_EXPR)),
    TCList(BASE_SYMBOL_SHMINFO, 0, 1, MAX_FN_TC_ITEM),  
    TransactionCount(0),
    PortNumber(shared.PortNumber),
    ExecuteObj(shared.ExecuteObj),
    SuspendObj(), // handled below
    Calibration(), // handled below
    TMMidArray(shared.TMMidArray, BASE_SYMBOL_SHMINFO),
    SyncPoint(shared.SyncPoint),
    AlignmentAnchor(shared.AlignmentAnchor),
    portX(shared.portX),
    portY(shared.portY),
    UIFGraphicalValue(shared.UIFGraphicalValue),
    ParamCheckStatus(EVT_NoParamCheckFails),
    temporary(false),
    keepInstances(false),
    EnableExpr(*this, GetSharedString(FLOWNODE_ENABLE_EXPR)),
    SyncPointId(-1)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    EV_ASSERT0(first_instance != NULL,
	       "EVO_SharedFlowNode::EVO_SharedFlowNode: first_instance = NULL");
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "EVO_SharedFlowNode::EVO_SharedFlowNode"
	      "(shared = %s, first_instance = %s): this = %s",
	      shared.Id(), first_instance->Id(), Id());
    
    PutFlowNode(first_instance);

    PutSuspendObj(shared.SuspendObj.dref());
    PutCalObj(shared.Calibration.dref());
    
    if ((!ExecuteObj.IsNull() ) && (ExecuteObj->GetName() == NULL))
    {
	TR_DEBUG1(SHARED_FLOW_NODE, BIT_0, FALSE,
		  "\tExecuteObj = %s",
		  ExecuteObj->Id()); 

	switch(ExecuteObj->GetType())
	{
	  case EV_ETEST:
	    ExecuteObj->DelAncestor(this);
	    ExecuteObj = *((EVO_Test *)ExecuteObj.dref())->Clone();
	    break;
	  case EV_CTEST:
	    ExecuteObj->DelAncestor(this);
	    ExecuteObj = *((EVO_CTest *)ExecuteObj.dref())->CloneCTest(this, nodeMap);
	    break;
	  case EV_UTEST:
	    ExecuteObj->DelAncestor(this);
	    ExecuteObj = *((EVO_Test *)ExecuteObj.dref())->Clone(this);
	    break;
	  case EV_SUBFLOW:
	    ExecuteObj->DelAncestor(this);
	    ExecuteObj = *new(BASE_SYMBOL_SHMINFO) EVO_SubFlow(*(EVO_SubFlow *)ExecuteObj.dref());
	    break;
	  case EV_BIN:
	    ExecuteObj->DelAncestor(this);
	    ExecuteObj = *new(BASE_SYMBOL_SHMINFO) EVO_Bin(*(EVO_Bin *)ExecuteObj.dref());
	    break;
	  default:
	    break;
	}
	ExecuteObj->AddAncestor(this);

        // diana, 2/8/2012
        // We were seeing a crash when making a new TestGroup from another, and then
        // modifying one of its parameters -- ParamCheck was crashing because it was
        // getting a NULL TMFamily pointer.
        // So added this to increment this transaction count so that FlowNode::Resync
        // will sync up its evm_MethodPtrRec array.  
        IncTransactionCount(FN_TMMID_TC);
    }
    else if (ExecuteObj.dref () != NULL) {
        // LTXun18813 -- add EV_TEST to this check to fix flowTool copy/paste bug
	switch(ExecuteObj->GetType())
	{
	  case EV_SHARED_SUBFLOW:
	  case EV_CTEST:
	  case EV_ETEST:
	  case EV_UTEST:
	  case EV_BIN:
	    ExecuteObj->AddAncestor(this);
	    break;
	  default:
	    break;
	}
    }

    if (!ExecuteObj.IsNull())
        IncTransactionCount(FN_EXECUTEOBJ_TC);

    const char *testid_str = NULL; // calculate new one
    if ((ExecuteObj.IsNull()) || !EVT_OBJ_IS_TEST(ExecuteObj))
    {
      testid_str = shared.GetTestIDStr(); // use existing one
      if (testid_str == NULL) testid_str = ""; // default
    }
    PutTestIDStr(testid_str);

    EnableExpr.FixType(EXPR_BOOLEAN);
    EnableExpr.Change(shared.EnableExpr.GetString());

    TR_DEBUG0(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_SharedFlowNode::EVO_SharedFlowNode"
	      "(shared, first_instance)");
}

// this is used to translate the old utest/ctest ascii syntax to the new test group
// prepares to replace the given share flow node with the utest or ctest group
EVO_SharedFlowNode::
EVO_SharedFlowNode(EVO_SharedFlowNode& shared, ev_type type)
  : BaseSymbol(shared, type),
    FlowNodeInstance(BASE_SYMBOL_SHMINFO),
    FreeInstance(BASE_SYMBOL_SHMINFO),
    NumberOfInstance(0),
    State(-1),
    ExitPortMap(BASE_SYMBOL_SHMINFO),
    ParentNode(shared.ParentNode, BASE_SYMBOL_SHMINFO),
    SpecCat(shared.SpecCat, this, BASE_SYMBOL_SHMINFO),
    SpecCatExprStatus((ExprStatusType)0),
    BasePeriodExpr(*this, GetSharedString(FLOWNODE_BASEPERIOD_EXPR)),
    TCList(BASE_SYMBOL_SHMINFO, 0, 1, MAX_FN_TC_ITEM),  
    TransactionCount(0),
    PortNumber(shared.PortNumber),
    ExecuteObj(shared.ExecuteObj),
    TMMidArray(shared.TMMidArray, BASE_SYMBOL_SHMINFO),
    SyncPoint(shared.SyncPoint),
    AlignmentAnchor(shared.AlignmentAnchor),
    portX(shared.portX),
    portY(shared.portY),
    UIFGraphicalValue(shared.UIFGraphicalValue),
    ParamCheckStatus(EVT_NoParamCheckFails),
    temporary(false),
    keepInstances(false),
    EnableExpr(*this, GetSharedString(FLOWNODE_ENABLE_EXPR)),
    SyncPointId(-1)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    PutSuspendObj(shared.SuspendObj.dref());
    PutCalObj(shared.Calibration.dref());
    PutTestIDStr(shared.GetTestIDStr());
    PutPortSelectStr(shared.GetPortSelectStr());

    // copy exit port map
    int num = shared.NumOfChildren();
    for (int idx = 0; idx < num; ++idx)
        ObtainExitPortMap(idx, &shared);

    // add flow node instance and replace shared flow node in the instance
    int numNodes = shared.NumFlowNodes();
    for (int idx = 0; idx < numNodes; ++idx) {
        EVO_FlowNode *flownode = shared.GetFlowNode(idx);
        if (flownode) {
            PutFlowNode(flownode);
            flownode->SetSharedFlowNode(this);

            // update exit ports
            int num = flownode->NumOfChildren();
            for (int port = 0; port < num; ++port) {
	        flownode->ObtainExitPort(port)->PutSharedExitPort(GetExitPortMap(port));
                IncTransactionCount(FN_EXITPORT_TC);
            }
        }
    }

    // replace shared flow node in the shared subflow parent
    EVO_SharedSubFlow *subflow = shared.GetSharedSubFlowParent();
    if (subflow)
        subflow->PutSharedFlowNode(this, shared.GetState(), true);

    if (!ExecuteObj.IsNull()) {
        IncTransactionCount(FN_TMMID_TC);
        IncTransactionCount(FN_EXECUTEOBJ_TC);
    }

    EnableExpr.FixType(EXPR_BOOLEAN);
    EnableExpr.Change(shared.EnableExpr.GetString());
}

EVO_SharedFlowNode::
~EVO_SharedFlowNode()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG1(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_SharedFlowNode::~EVO_SharedFlowNode(): this = %s",
	      Id());

    BaseSymbol * subflowParent = SharedSubFlowParent.dref();
    DelAncestor(subflowParent);
    if (subflowParent)
        static_cast<EVO_SharedSubFlow*>(subflowParent)->NotifyChildrenChanged();

    int i = 0;
    for (i = 0; i <= FlowNodeInstance.LargestDefined(); i++)
    {
        EVO_FlowNode* flownode = FlowNodeInstance[i].dref();
        if (flownode != NULL)
        {
            if (keepInstances)
                DelAncestor(flownode);
            else
                flownode->Destruct();
//	    flownode->DestructFlowNode();
//	    FlowNodeInstance.Zap(i);
        }
    }
    if (!keepInstances)
        FlowNodeInstance.Compress();

    for (i = 0; i <= SpecCat.LargestDefined(); i++)
    {
	ev_SpecPair* spec_pair = SpecCat[i].dref();
	if (spec_pair != NULL)
	{
	    delete spec_pair;
	    SpecCat.Zap(i);
	}
    }
    SpecCat.Compress();

    for (i = 0; i <= ExitPortMap.LargestDefined(); i++)
    {
	ev_SharedExitPort* exit_port = ExitPortMap[i].dref();
	if (exit_port != NULL)
	{
	    delete exit_port;
	    ExitPortMap.Zap(i);
	}
    }
    ExitPortMap.Compress();

    
    BaseSymbol* exec_obj = ExecuteObj.dref();
    if (exec_obj != NULL) {
	exec_obj->DelAncestor(this);
        if (IsTestGroupType())
            exec_obj->Destruct();
    }

    TestIDStr.free();

    if (!PortSelectStr.IsNull())
	PortSelectStr.free();
    
    if (!Calibration.IsNull())
        Calibration->DelAncestor(this);

    int num = TMMidArray.LargestDefined();
    for (int idx = 0; idx <= num; ++idx) {
        if (!TMMidArray[idx].IsNull())
            TMMidArray[idx]->DelAncestor(this);
    }

    TR_DEBUG0(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_SharedFlowNode::~EVO_SharedFlowNode()");
}

void EVO_SharedFlowNode::PrepareSubFlowOverlay()
{
    // prepare for overlaying subflow which destructs all flow nodes

    // delete exec object to remove the test ancestor of EVO_FlowNode null obj
    BaseSymbol *exec = ExecuteObj.dref();
    if (exec && (exec->GetType() == EV_CTEST || exec->GetType() == EV_UTEST)) {
	exec->DelAncestor(this);
        exec->Destruct();
        ExecuteObj.SetNull();
    }

    // remove all ancestors
    for (int idx = NumAncestors() - 1; idx >= 0; --idx)
        DelAncestor(GetAncestor(idx));

    // remove flow node instances
    FlowNodeInstance.Zap();
}

boolean EVO_SharedFlowNode::
Rename__vtl(const char* name, const char *special_chars)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_SharedFlowNode::Rename__vtl(name = %s): this = %s",
	      EV_NS(name), Id());
    
    if (name == NULL) return FALSE;

    const char *oldName = GetFullName();
    if (oldName != NULL  &&  strcmp(name, oldName) == 0) return TRUE;

    bool ret = BaseSymbol::Rename__vtl(name);
    if (ret) {
        // BaseSymbol::Rename__vtl() calls append_to_eva_list() and
        // need to remove from the eva list if not a standalone test group
        // to not save as the top level object.
        // do if not in ObjectProcess as done in BaseSymbol::append_to_eva_list()
        if (IsTestGroupType() && GetSharedSubFlowParent() && !ObjectProcess::instance())
            EVO_ExternalRef::removing_object(this);

        for (int i = 0; i <= FlowNodeInstance.LargestDefined(); i++)
	  {
  	     EVO_FlowNode* flownode = FlowNodeInstance[i].dref();
	     if (flownode != NULL)
	         flownode->RenameFlowNode();
	  }

        // if this is a concurrent test, tell it we have been renamed
        EVO_CTest *ctest = GetCTestGroupExecObj();
        if (ctest != NULL)
          ctest->TestGroupRenamed(name);
    }

    TR_DEBUG1(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "EXIT EVO_SharedFlowNode::Rename__vtl(): this = %s",
	      Id());
    return ret;
}

EVO_SharedFlowNode::NameResult EVO_SharedFlowNode::
UpdateName(const char* format)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_0, FALSE,
	      "ENTER EVO_SharedFlowNode::UpdateName(format = %s): this = %s",
	      EV_NS(format), Id());

    if (format == NULL)
	return UniqueName;

    char newName[1024];
    bool hasCounter = false;

    // loop to generate an unique name:
    // if a duplicate name is generated and format does not have LCounter nor GCounter
    // return DuplicateName to regenerate all the names again with GCounter
    // if the first character is invalid not starting with alphabet or '_'
    // return InvalidName to regenerate names with a valid prefix

    do {
	newName[0] = '\0';
        const char *cur = format;

	// process each keyword
	while (1) {
	    char *lbrace = (char *) strchr(cur, '{');
	    if (lbrace == NULL) {
		strcat(newName, cur); // copy remaining characters
		break;
	    }

	    // copy non-keyword characters
	    strncat(newName, cur, lbrace - cur);

	    // update current pointer to after '}'
	    cur = strchr(lbrace, '}') + 1;

	    // replace keyword
	    if (strncmp(lbrace, EVO_SharedSubFlow::GetKeywordSubFlow(),
		       	strlen(EVO_SharedSubFlow::GetKeywordSubFlow())) == 0) {
		if (GetSharedSubFlowParent()->GetName() != NULL)
		    strcat(newName, GetSharedSubFlowParent()->GetName());
	    }
	    else if (strncmp(lbrace, EVO_SharedSubFlow::GetKeywordTestId(),
		       	     strlen(EVO_SharedSubFlow::GetKeywordTestId())) == 0) {
		if (!emptyStr(GetTestIDStr()))
		    CopyValidChars(newName + strlen(newName), GetTestIDStr());
	    }
	    else if (strncmp(lbrace, EVO_SharedSubFlow::GetKeywordExec(),
		             strlen(EVO_SharedSubFlow::GetKeywordExec())) == 0) {
		BaseSymbol* symbol = GetExecuteObj();
		if (symbol == NULL)
		    strcat(newName, FlowNodeStr);
		else if (symbol->GetType() == EV_SUBFLOW) {
		    EVO_SharedSubFlow* shared = ((EVO_SubFlow *)symbol)->GetSharedSubFlow();
		    const char *name = shared->GetName();
		    strcat(newName, name ? name : ev_GetTypeStr(shared->GetType()));
		}
		else {
		    const char *name = symbol->GetName();
		    strcat(newName, name ? name : ev_GetTypeStr(symbol->GetType()));
		}
	    }
	    else if (strncmp(lbrace, EVO_SharedSubFlow::GetKeywordPortNum(),
		             strlen(EVO_SharedSubFlow::GetKeywordPortNum())) == 0) {
		if (PortNumber >= 0)
		    CopyNumber(newName, PortNumber, PortStr);
	    }
	    else if (strncmp(lbrace, EVO_SharedSubFlow::GetKeywordLCounter(),
		             strlen(EVO_SharedSubFlow::GetKeywordLCounter())) == 0) {
		CopyNumber(newName, GetSharedSubFlowParent()->GetLCounter());
	        hasCounter = true;
	    }
	    else if (strncmp(lbrace, EVO_SharedSubFlow::GetKeywordGCounter(),
		             strlen(EVO_SharedSubFlow::GetKeywordGCounter())) == 0) {
		CopyNumber(newName, EV_CURTP->GetSymbolTable().IncCurrentTempSymbol());
	        hasCounter = true;
	    }
	}

	// check if the first character is valid
	if (newName[0] != '\0' && !isalpha(newName[0]) && newName[0] != '_')
	    return InvalidName;
    } while (TR_FindSymbol(newName) && hasCounter);

    if (TR_FindSymbol(newName) != NULL) // duplicate name
        return DuplicateName;

    Rename(newName);
    return UniqueName;
}

void EVO_SharedFlowNode::
UpdateName(BaseSymbol *execObj, BaseSymbol *prevExecObj)
{
  EVO_SharedSubFlow *parent = GetSharedSubFlowParent();
  if (parent == NULL || parent->GetNameFormat() == NULL)
    return;

  const char *format = parent->GetNameFormat();

  // if has no name assign one
  if (GetName() == NULL && UpdateName(format) != UniqueName)
      UpdateName(EVO_SharedSubFlow::GetDefaultNameFormat());
}


void EVO_SharedFlowNode::UpdateName()
{
  // SPR146483, New API for GUI to update names of empty nodes
  UpdateName(EVO_SharedSubFlow::GetDefaultNameFormat());
}


void EVO_SharedFlowNode::
PutSharedSubFlowParent(EVO_SharedSubFlow* parent, int state)
{
    EV_ASSERT0(parent != NULL,
	       "EVO_SharedFlowNode::PutSharedSubFlowParent: parent = NULL");
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_1, FALSE,
	      "EVO_SharedFlowNode::PutSharedSubFlowParent"
	      "(parent = %s, state = %d): this = %s",
	      parent->Id(), state, Id());

    SharedSubFlowParent	= *parent;
    AddAncestor(parent);
    SetState(state);

    // remove from the eva list so it's not saved as the top level object
    // do if not in ObjectProcess as done in BaseSymbol::append_to_eva_list()
    if (IsTestGroupType() && !ObjectProcess::instance())
        EVO_ExternalRef::removing_object(this);
}

EVO_SharedSubFlow* EVO_SharedFlowNode::
GetSharedSubFlowParent()
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_1, FALSE,
	      "EVO_SharedFlowNode::GetSharedSubFlowParent(): "
	      "returning %08x, this = %s",
	      SharedSubFlowParent.dref(), Id() );
    
    return SharedSubFlowParent.dref();
}

void EVO_SharedFlowNode::
PutFlowNode(EVO_FlowNode* instance)
{
    EV_ASSERT0(instance != NULL,
	       "EVO_SharedFlowNode::PutFlowNode(instance = NULL)");
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_2, FALSE,
	      "ENTER EVO_SharedFlowNode::PutFlowNode"
	      "(instance = %s): this = %s",
	      instance->Id(), Id());

    int where = FreeInstance.Pop();
    if (where == INT_MIN)
	where = NumberOfInstance++;
    
    FlowNodeInstance[where] = *instance;
    instance->SetInstanceIndex(where);
    AddAncestor(instance);
    
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_2, FALSE,
	      "EXIT EVO_SharedFlowNode::PutFlowNode(): "
	      "instance %s put into FlowNodeInstance[%d]",
	      instance->Id(), where);
}

void EVO_SharedFlowNode::
DeleteFlowNode(int which)
{
    if ((which >= 0) && (which < FlowNodeInstance.GetSize()))
    {
	DelAncestor(FlowNodeInstance[which].dref());
	FlowNodeInstance.Zap(which);
	FreeInstance.Push(which);

        if (!SharedSubFlowParent.IsNull()  &&  
            SharedSubFlowParent->GetStartState() == State) {
          SharedSubFlowParent->SetStartState(-1);
        }

    }
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_2, FALSE,
	      "EVO_SharedFlowNode::DeleteFlowNode(which = %d): "
	      "this = %s",
	      which, Id());
}

int EVO_SharedFlowNode::
NumFlowNodes () const
{
    int ret = 0;
    for (int ii = 0; ii < FlowNodeInstance.GetSize (); ii++)
	if (FlowNodeInstance[ii].dref () != NULL)
	    ret++;
    return ret;
}

EVO_FlowNode* EVO_SharedFlowNode::
GetFlowNode(int which)
{
    EVO_FlowNode* rval = NULL; 
    if ((which >= 0) && (which < FlowNodeInstance.GetSize()))
	rval = FlowNodeInstance[which].dref();

    TR_DEBUG3(SHARED_FLOW_NODE, BIT_2, FALSE,
	      "EVO_SharedFlowNode::GetFlowNode(which = %d): "
	      "returning %s, this = %s",
	      which, rval->Id(), Id());
    return rval;
}

void EVO_SharedFlowNode::
SetState(int state)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_3, FALSE,
	      "EVO_SharedFlowNode::SetState(state = %d): this = %s",
	      state, Id());

    State = state;
}

int EVO_SharedFlowNode::
GetState() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_3, FALSE,
	      "EVO_SharedFlowNode::GetState(): returning %d, this = %s",
	      State, Id());

    return State;
}

int EVO_SharedFlowNode::
GetExitPortMapLargestDefined() const
{
    int rval = ExitPortMap.LargestDefined(); 
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_4, FALSE,
	      "EVO_SharedFlowNode::GetExitPortMapLargestDefined(): "
	      "returning %d, this = %s",
	      rval, Id());    
    return rval;
}

ev_SharedExitPort* EVO_SharedFlowNode::
ObtainExitPortMap(int port_index, const EVO_SharedFlowNode *node)
{
    ev_SharedExitPort* rval = NULL; 
    if (port_index >= 0)
    {
	if (ExitPortMap[port_index].IsNull())
	    // copy from the given shared flow node if port exists
	    if (node && (port_index < node->NumOfChildren()) && !node->ExitPortMap[port_index].IsNull())
	        ExitPortMap[port_index] = *new(BASE_SYMBOL_SHMINFO) ev_SharedExitPort(*node->ExitPortMap[port_index].dref(), this);
	    else
	        ExitPortMap[port_index] = *new(BASE_SYMBOL_SHMINFO) ev_SharedExitPort(this);
	
	rval = ExitPortMap[port_index].dref();
    }

    TR_DEBUG4(SHARED_FLOW_NODE, BIT_4, FALSE,
	      "EVO_SharedFlowNode::ObtainExitPortMap(port_index = %d, node = %s): "
	      "returning %s, this = %s",
	      port_index, (node ? node->Id() : "NULL"), ExitPortMap[port_index]->Id(), Id());
    return rval;
}

ev_SharedExitPort* EVO_SharedFlowNode::
GetExitPortMap(int port_index)
{
    ev_SharedExitPort* rval = NULL;
    if (port_index >= 0)
	rval =  ExitPortMap[port_index].dref();
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_4, FALSE,
	      "EVO_SharedFlowNode::GetExitPortMap(port_index = %d): "
	      "returning %08x, this = %s",
	      port_index, ExitPortMap[port_index].dref(), Id());

    return rval;
}

void EVO_SharedFlowNode::
DeleteExitPortMap(int port_index)
{
    if ((port_index >= 0) && (port_index < ExitPortMap.GetSize()))
    {
	if (!ExitPortMap[port_index].IsNull())
	{
	    delete ExitPortMap[port_index].dref();
	    ExitPortMap.Zap(port_index);
	}
    }
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_4, FALSE,
	      "EVO_SharedFlowNode::DeleteExitPortMap(port_index = %d): "
	      "this = %s",
	      port_index, Id());

}

EVO_SharedFlowNode* EVO_SharedFlowNode::
GetSharedFlowNode(int state)
{
    EV_ASSERT1(state >= 0,
	       "EVO_SharedFlowNode::GetSharedFlowNode: "
	       "Illegal state = %d, has to be >= 0",
	       state);

    EVO_SharedFlowNode* rval  = NULL;
    if (state >= 0)
    {
	EVO_SharedSubFlow* parent = GetSharedSubFlowParent();
	EV_ASSERT0(parent != NULL,
		   "EVO_SharedFlowNode::GetSharedFlowNode: parent = NULL");

	rval = parent->GetSharedFlowNode(state);
    }
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_5, FALSE,
	      "EVO_SharedFlowNode::GetSharedFlowNode(state = %d): "
	      "returning %08x, this = %s",
	      state, rval, Id());
	      
    return rval;
}

int EVO_SharedFlowNode::
GetChildState(int port_index)
{
    int rval = -1;
    if ((port_index >= 0)
	&& (port_index < ExitPortMap.GetSize()))
    {
	ev_SharedExitPort* exit_port_map = ExitPortMap[port_index].dref();
	if (exit_port_map != NULL)
	    rval = exit_port_map->GetChildState();
    }
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_6, FALSE,
	      "EVO_SharedFlowNode::GetChildState(port_index = %d): "
	      "returning %d, this = %s",
	      port_index,  rval,Id());
    return rval;
}
    
int EVO_SharedFlowNode::
NumOfChildren() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    int rval = ExitPortMap.LargestDefined() + 1;
    
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_6, FALSE,
	      "EVO_SharedFlowNode::NumOfChildren(): returning %d, this = %s",
	      rval, Id());
    return rval;
}


void EVO_SharedFlowNode::
Connect(int child_state)
{
    EVO_SharedFlowNode* child = GetSharedFlowNode(child_state);

#if defined(PHASE_EV_LIB)
    // Already did give an error message in the Loading, dont want to crash
    if(( child == NULL ) && ObjectProcess::instance() ) return;
#endif
    
    EV_ASSERT0(child != NULL,
	       "EVO_SharedFlowNode::Connect: child = NULL");

    TR_DEBUG2(SHARED_FLOW_NODE, BIT_7, FALSE,
	      "EVO_SharedFlowNode::Connect(): child = %s, this = %s",
	      child->Id(), Id());

    child->PutParent(GetState());
}

void EVO_SharedFlowNode::
Disconnect(int child_state)
{
    EVO_SharedFlowNode* child = GetSharedFlowNode(child_state);
    
//    EV_ASSERT0(child != NULL,
//	       "EVO_SharedFlowNode::Disconnect: child = NULL");

    TR_DEBUG2(SHARED_FLOW_NODE, BIT_7, FALSE,
	      "EVO_SharedFlowNode::Disconnect(): child = %s, this = %s",
	      child?child->Id():"NULL", Id());
    
    if (child != NULL)
        child->CutParent(GetState());
}

void EVO_SharedFlowNode::ClearChildState()
{
    int num = NumOfChildren();
    for (int idx = 0; idx < num; ++idx) {
	ev_SharedExitPort *port = ExitPortMap[idx].dref();
        if (port)
            port->ClearChildState();
    }
}

void EVO_SharedFlowNode::
PutParent(int parent_state)
{
    if (parent_state >= 0)
    {
	int size	 = ParentNode.GetSize(); 
	ParentNode[size] = parent_state;
    }
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_8, FALSE,
	      "EVO_SharedFlowNode::PutParent(parent_state = %d): "
	      "this = %s",
	      parent_state, Id());   
}

void EVO_SharedFlowNode::
CutParent(int parent_state)
{
    if ((parent_state >= 0) && (parent_state < ParentNode.GetSize()))
    {
	for (int i = 0; i < ParentNode.GetSize(); i++)
	{
	    if (ParentNode[i] = parent_state)
	    {
		ParentNode.Squeeze(i);
		TR_DEBUG1(SHARED_FLOW_NODE, BIT_8, FALSE,
			  "\tDone deleting Parent node at index %d",
			  i);
		return;
	    }
	}
	TR_DEBUG1(SHARED_FLOW_NODE, BIT_8, FALSE,
		  "\tNo parent state %d found in ParentNode array",
		  parent_state);
    }
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_8, FALSE,
	      "EVO_SharedFlowNode::CutParent(parent_state = %d): "
	      "this = %s",
	      parent_state, Id());

}


int EVO_SharedFlowNode::
GetParentState(int which) const
{
    int rval = -1;
    if ((which >= 0)
	&& (which < ParentNode.GetSize()))
    {
	rval = ParentNode[which]; 
    }
    return rval;
}
    
int EVO_SharedFlowNode::
NumOfParents() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    int rval = ParentNode.GetSize();
    
    TR_DEBUG2(FLOW_SUPPORT, BIT_8, FALSE,
	      "EVO_SharedFlowNode::NumOfParents(): returning %d, this = %s",
	      rval, Id());
    return rval;
}

boolean EVO_SharedFlowNode::
AnyParents() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    boolean rval=FALSE;
    if (NumOfParents() > 0)
	rval = TRUE;
    else
	rval = FALSE;
    
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_8, FALSE,
	      "EVO_SharedFlowNode::AnyParents(): "
	      "returning %s, this = %s",
	      BooleanName(rval), Id());	        
    return rval;
}

void EVO_SharedFlowNode::
AddSpecPair(EVO_Spec* spec, const char* cat)
{
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_9, FALSE,
	      "EVO_SharedFlowNode::AddSpecPair"
	      "(spec = %08x, cat = %s): this = %s",
	      spec, EV_NS(cat), Id());

    int numNodes = NumFlowNodes();
    for (int idx = 0; idx < numNodes; ++idx) {
      EVO_FlowNode *flownode = GetFlowNode(idx);
      if (flownode)
        LTXC::UBI::Events::SendChangedEvent(flownode, LTXC::UBI::Events::ChangeType::Data);
    }

    SpecCat.AddSpecPair(spec, cat, this);
    IncTransactionCount(FN_MCL_TC);
}

void EVO_SharedFlowNode::
DeleteSpecPair(EVO_Spec* spec)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_9, FALSE,
	      "EVO_SharedFlowNode::DeleteSpecPair(spec = %08x): this = %s",
	      spec, Id());

    int numNodes = NumFlowNodes();
    for (int idx = 0; idx < numNodes; ++idx) {
      EVO_FlowNode *flownode = GetFlowNode(idx);
      if (flownode)
        LTXC::UBI::Events::SendChangedEvent(flownode, LTXC::UBI::Events::ChangeType::Data);
    }

    SpecCat.DeleteSpecPair(spec);
    IncTransactionCount(FN_MCL_TC);    
}

int EVO_SharedFlowNode::
ExecSpec()
{
   Region_Timer rt( "EVO_SharedFlowNode::ExecSpec", __FILE__, __LINE__, this );
    TR_DEBUG1(SHARED_FLOW_NODE, BIT_9, FALSE,
	      "EVO_SharedFlowNode::ExecSpec(): this = %s",
	      Id());
    
#ifdef PHASE_EV_LIB
    // Moved this here from EVO_FlowNode::ExecSpec so it also happens if this
    // function is call directly from the tool instead of going through EVO_FlowNode
    EVO_FlowNode *firstNode = GetFirstFlowNode();
    if (firstNode != NULL)
      firstNode->SetAsActiveFlowNode();
#endif

    return SpecCat.ExecSpec(SpecCatExprStatus);
}

boolean EVO_SharedFlowNode::
IsSpecCatRunTimeVariant() const
{
    TR_DEBUG1(SHARED_FLOW_NODE, BIT_9, FALSE,
	      "EVO_SharedFlowNode::IsSpecCatRunTimeVariant(): this = %s",
	      Id());

    return ((SpecCatExprStatus & (VOLATILE_EXPR|RUN_TIME_VARIANT)) != 0);
}

int EVO_SharedFlowNode::
GetCatNum(EVO_Spec* spec) const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_9, FALSE,
	      "EVO_SharedFlowNode::GetCatNum(spec = %08x): this = %s",
	      spec, Id());
    
    return SpecCat.GetCatNum(spec);
}

Expr* EVO_SharedFlowNode::
GetCatNumExpr(EVO_Spec* spec)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_9, FALSE,
	      "EVO_SharedFlowNode::GetCatNumExpr(spec = %08x): this = %s",
	      spec, Id());
    
    return SpecCat.GetCatNumExpr(spec);
}
   
void EVO_SharedFlowNode::
PutExecuteObj(BaseSymbol* exec_obj, bool update_name)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    if (exec_obj != NULL)
    {
	EV_ASSERT0(exec_obj != NULL,
		   "EVO_SharedFlowNode::PutExecuteObj: exec_obj = NULL");
	TR_DEBUG2(SHARED_FLOW_NODE, BIT_11, FALSE,
		  "ENTER EVO_SharedFlowNode::PutExecuteObj"
		  "(exec_obj = %s): this = %s",
		  exec_obj->Id(), Id());

	if (ExecuteObj.dref() != NULL)
	    ExecuteObj->DelAncestor(this);

			/* We need to keep the shared sub flow, not the instance */
        if (exec_obj -> GetType () == EV_SUBFLOW)
        {
            exec_obj = ((EVO_SubFlow *) exec_obj) -> GetSharedSubFlow ();
        }
        else if (EVT_OBJ_IS_TEST(exec_obj))
        {
            if (emptyStr(GetTestIDStr()))
              PutTestIDStr(NULL); // calculates new one
        }
        BaseSymbol *prevExecObj = ExecuteObj.dref();
	ExecuteObj = *exec_obj;
	exec_obj->AddAncestor(this);

        // The UTest object has a clipboard for the tool to copy/paste and the
        // FlowNode it uses as its parent needs to stay anonymous. So it passes in
        // false for update_name.
	if (update_name) UpdateName(exec_obj, prevExecObj); // update name with exec object
    }
    else
    {
	if (ExecuteObj.dref() != NULL)
	    ExecuteObj->DelAncestor(this);

	ExecuteObj.SetNull();
    }
    SyncMidsToTest();
    IncTransactionCount(FN_EXECUTEOBJ_TC);
    
    TR_DEBUG0(SHARED_FLOW_NODE, BIT_11, FALSE,
	      "EXIT EVO_SharedFlowNode::PutExecuteObj()");
}

void EVO_SharedFlowNode::SetTempObj()
{
    temporary = true;
    EVO_ExternalRef::removing_object(this); // remove from the eva list
}

void EVO_SharedFlowNode::CreateTestGroup(const char *midName)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    // as part of the initial TestGroup work, we no longer allow the exec object to be
    // changed, so if we already have one ignore the request as this is an internal error
    if (!ExecuteObj.IsNull())
      return;

    if (GetType() != EV_TESTGROUP) {
      tr_error_handler(ERR_EVERROR, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                       "CreateTestGroup() is allowed only if the flow node is "
                       "a test group type");
      return;
    }

    UTL_UTest *utest = new(BASE_SHMINFO) UTL_UTest(this);
    ExecuteObj = *utest;
    utest->AddAncestor(this);

    if (emptyStr(GetTestIDStr()))
      PutTestIDStr(0); // calculates new one

    if (!emptyStr(midName)) {
      UUT_Block *block = utest->InsertBlock(0);
      if (block)
        block->PutExecObject(midName);
    }

    SyncMidsToTest();
    IncTransactionCount(FN_EXECUTEOBJ_TC);
}

void EVO_SharedFlowNode::CreateCTestGroup()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    // as part of the initial TestGroup work, we no longer allow the exec object to be
    // changed, so if we already have one ignore the request as this is an internal error
    if (!ExecuteObj.IsNull())
      return;

    if (GetType() != EV_CTESTGROUP) {
      tr_error_handler(ERR_EVERROR, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                       "CreateCTestGroup() is allowed only if the flow node is "
                       "a ctest group type");
      return;
    }

    EVO_CTest *ctest = new(BASE_SHMINFO) EVO_CTest(this);
    ExecuteObj = *ctest;
    ctest->AddAncestor(this);

    if (emptyStr(GetTestIDStr()))
      PutTestIDStr(0); // calculates new one

    SyncMidsToTest();
    IncTransactionCount(FN_EXECUTEOBJ_TC);
}


UTL_UTest* EVO_SharedFlowNode::GetTestGroupExecObj()
{
  UTL_UTest *utest = NULL;

  if (!ExecuteObj.IsNull()  &&  ExecuteObj->GetType() == EV_UTEST)
    utest = (UTL_UTest*)ExecuteObj.dref();

  return utest;
}


EVO_CTest* EVO_SharedFlowNode::GetCTestGroupExecObj()
{
  EVO_CTest *ctest = NULL;

  if (!ExecuteObj.IsNull()  &&  ExecuteObj->GetType() == EV_CTEST)
    ctest = (EVO_CTest*)ExecuteObj.dref();

  return ctest;
}


EVO_FlowNode *EVO_SharedFlowNode::GetFirstFlowNode() const
{
    int numFlowNodes = FlowNodeInstance.GetSize();
    for (int idx = 0; idx < numFlowNodes; ++idx) {
	EVO_FlowNode *node = FlowNodeInstance[idx].dref();
        if (node)
            return node;
    }
    return 0;
}

EVO_SharedFlowNode *EVO_SharedFlowNode::CloneTestGroup(const char *name, bool addToSubFlow)
{
    EVO_FlowNode *node = GetFirstFlowNode();
    if (node) {
        EVO_FlowNode *newNode = node->CloneTestGroup(name, addToSubFlow);
        if (newNode)
            return newNode->GetSharedFlowNode();
    }

    return 0;
}

BaseSymbol* EVO_SharedFlowNode::
GetExecuteObj()
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_11, FALSE,
	      "EVO_SharedFlowNode::GetExecuteObj(): "
	      "returning %08x, this = %s",
	      ExecuteObj.dref(), Id());

    return ExecuteObj.dref();
}

void EVO_SharedFlowNode::
PutSuspendObj(BaseSymbol* suspend_obj)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_11, FALSE,
	      "ENTER EVO_SharedFlowNode::PutSuspendObj"
	      "(suspend_obj = 0x%X): this = %s",
	      suspend_obj, Id());

    if (SuspendObj.dref() != NULL)
	SuspendObj->DelAncestor(this);

    if (suspend_obj != NULL) {
	SuspendObj = *suspend_obj;
	suspend_obj->AddAncestor(this);
    } else {
	SuspendObj.SetNull();
    }
    IncTransactionCount(FN_SUSPENDOBJ_TC);
    
    TR_DEBUG0(SHARED_FLOW_NODE, BIT_11, FALSE,
	      "EXIT EVO_SharedFlowNode::PutSuspendObj()");
}

BaseSymbol* EVO_SharedFlowNode::
GetSuspendObj()
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_11, FALSE,
	      "EVO_SharedFlowNode::GetSuspendObj(): "
	      "returning %08x, this = %s",
	      SuspendObj.dref(), Id());

    return SuspendObj.dref();
}

void EVO_SharedFlowNode::
PutCalObj(EVO_Calibration* cal_obj)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);

    if (cal_obj == NULL)
        cal_obj = EVO_Calibration::GetStandardCalObject();

    if (!Calibration.IsNull())
    {
        Calibration->DelAncestor(this);
    }
    Calibration = *cal_obj;
    cal_obj->AddAncestor(this);

    IncTransactionCount(FN_CAL_OBJ_TC);
}

EVO_Calibration* EVO_SharedFlowNode::
GetCalObj()
{
    return Calibration.dref();
}

void EVO_SharedFlowNode::ClearCalObj()
{
  Calibration.SetNull();
}

void EVO_SharedFlowNode::
PutTMMid(BaseSymbol* mid, int index)
{
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_12, FALSE,
	      "EVO_SharedFlowNode::PutTMMid(mid = %s, index = %d): this = %s",
              mid?mid->Id():"NULL", index, Id());
    if (!TMMidArray[index].IsNull()) TMMidArray[index]->DelAncestor(this);

    if (mid != NULL  &&
        (mid->GetType() == EV_MID_TEST_METHOD ||
         mid->GetType() == EV_MID_TM_FAMILY))
    {
	mid->AddAncestor(this);
        TMMidArray[index] = *mid;
    }
    else
        // Note that this treats incorrect types as if they were null and 
        // clears the stored mid - we could leave the previous mid instead but since
        // either way it is an internal error, will go with this for now.
        TMMidArray.Zap(index);

    IncTransactionCount(FN_TMMID_TC);

#if PHASE_EXEC_LIB 
    for( int i = 0; i <= FlowNodeInstance.LargestDefined(); i++ )
    {
       EVO_FlowNode* flownode = FlowNodeInstance[i].dref();
       if( flownode != NULL )
       {
          // GetTestMethodPtr() will return a null ptr if this is a unison process
          // That is ok in this context because this is only used here to make sure
          // it is not a cadence method and that won't be possible in unison
          const EVO_BaseMidPtr& bm  = flownode->GetTestMethodPtr(index).GetMidPtr();
	  if( !bm.IsNull()  &&  EV_CURTP->GetState() == EV_TP_RUNNING )
 	  {  // Big Note: we do NOT want to delete the ICadStk when we are in
	     // the middle of executing the ICadStk.  This case happen when
	     // enVision calls Cadence to execute a Cadence test method and in
	     // the middle of the execution, there's a break (which can be
	     // caused by an error of a statement in the ctm), then the user
	     // modifies the definition of the ctm (the same ctm that is
	     // executing) causes a MTP_PROC_INFO_DEL and MTP_PROC_INFO_ADD to
	     // be sent to enVision immediately.  The MTP_PROC_INFO_DEL just
	     // updates the user revision, but with the MTP_PROC_INFO_ADD, the
	     // procedure is checked.  If the ICadStk needs to be changed, it
	     // ResyncToMid.  This will finally come here to delete the method
	     // pointer which will delete the ICadStk.  Since we are in the
	     // middle of executing this ICadStk, we cannot delete it or Ev_exec
	     // will crash (VERY VERY difficult to catch, the crash will happen
	     // later -- that's why a Big Note).  So if it's executing, do
	     // nothing if the method pointer is Cadence.  In other word, just
	     // delete if the method pointer is not Cadence.  Otherwise, delete
	     // the method pointer as before.  This only applies to when we are
	     // in the MIDDLE of executing.

 		flownode->GetTestMethodPtr(index).DeleteMethodPtr();
 	  }
	  else
	      flownode->GetTestMethodPtr(index).DeleteMethodPtr();
       }
    }
#endif
}

BaseSymbolPtr& EVO_SharedFlowNode::
GetTMMid(int index)
{
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_12, FALSE,
	      "EVO_SharedFlowNode::GetTMMid(index = %d): returning %08x, this = %s",
	      index, TMMidArray[index].dref(), Id());
    return TMMidArray[index];
}

void EVO_SharedFlowNode::
SyncMidsToTest()
{
    BaseSymbol *exec = GetExecuteObj();
    if (exec)
    {
        if (EVT_OBJ_IS_ETEST(exec))
        {
	    int count = 0;
	    int last = 0;
            EVO_ETest *test = (EVO_ETest *)exec;
            for (last=test->GetLastBlock(); count <= last; count++)
                PutTMMid (test->GetBlock(count)->GetMid(), count);
	    // clear out the extra/old TMMids if any.
	    for (last=TMMidArray.LargestDefined(); count <= last; count++)
		PutTMMid (NULL, count);
        }
        else if (EVT_OBJ_IS_UTEST(exec))
        {
          UTL_UTest *utest = (UTL_UTest *)exec;
          int numBlocks = utest->GetNumBlocks() ;
          int numPrevMids = TMMidArray.LargestDefined() + 1;
          for (int blockIdx = 0; blockIdx < numBlocks; blockIdx++) {
            UUT_Block *block = utest->GetBlock(blockIdx);
            if (block != NULL) {
              UTL_BaseMid *mid = block->GetExecObject();

              // make sure exec object is a test method -- the function exec objects
              // don't have a method ptr stored here
              if (mid != NULL  &&  mid->GetType() == EV_MID_TM_FAMILY)
                PutTMMid(mid, blockIdx);
            }
          }
          // null out any entries we don't have anymore
          for (int lastIdx = numBlocks; lastIdx < numPrevMids; lastIdx++)
            PutTMMid(NULL, lastIdx);
        }
    }
    else {
	int num_blocks = TMMidArray.LargestDefined();
	for (int block_idx = 0; block_idx <= num_blocks; block_idx++) {
          PutTMMid (NULL, block_idx);
	}
    }
}

void EVO_SharedFlowNode::
MarkMidsAsDirty()
{
    IncTransactionCount(FN_TMMID_ARGS_TC);
}


void EVO_SharedFlowNode::
PutTestIDStr(const char* testid_str)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_13, FALSE,
	      "EVO_SharedFlowNode::PutTestIDStr(testid_str = %s): this = %s",
	      EV_NS(testid_str), Id());

    char tmp_str[512];
    tmp_str[0] = '\0';
    
    if (testid_str == NULL)
    {
        int count = 0;
        bool foundAnUnusedId = false;
        while ( count <= 1000 &&  !foundAnUnusedId) 
        {
            EV_CURTP->FormatNextMajorIdDefault(tmp_str, sizeof(tmp_str));

            if (!EVO_FlowNode::FoundTestID(tmp_str)) {
              // FoundTestId looks at all the nodes in all the subflows
              // but at load time, this is called before the node being loaded is put
              // into the subflow, so have to be sure to check my own ids too
              const char *str = GetTestIDStr();
              bool isMyId = (str && strcmp(tmp_str, str) == 0);
              if (!isMyId) foundAnUnusedId = true;
            }
             
            count++;
        }
        if (!foundAnUnusedId)                   
            tr_error_handler (ERR_ADVISORY, NEW_FLOW, TR,
                              "ERROR_2_STR", 0, __FILE__, __LINE__,
                              "Could not find a test id that was not in use", 
                              EV_NS(EV_CURTP->GetActiveNewFlow() ->GetDisplayName()) );
        testid_str = tmp_str;
    }
    TestIDStr.strcpy(testid_str, BASE_SYMBOL_SHMINFO);
    IncTransactionCount(FN_TESTID_TC);    
    MarkMidsAsDirty();
}

const char* EVO_SharedFlowNode::GetTestIDStr() const
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    TR_DEBUG2(SHARED_FLOW_NODE, BIT_13, FALSE,
	      "EVO_SharedFlowNode::GetTestIDStr(): returning %s, this = %s",
	      EV_NS(TestIDStr.dref()), Id());

    return TestIDStr.dref();
}


void EVO_SharedFlowNode::
PutPortSelectStr(const char* portselect_str)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_17, FALSE,
	      "EVO_SharedFlowNode::PutPortSelectStr(portselect_str = %s): "
	      "this = %s",
	      EV_NS(portselect_str), Id());

    if (portselect_str == NULL) portselect_str = GetPortSelectDefault();
    BaseSymbol *symb = GetExecuteObj();
    char buff[8192];
    if ((symb != NULL) && (symb -> GetType () == EV_SHARED_SUBFLOW)) {
					/* If string is SubFlow instance name, strip it off */
	const char *sub_name = symb -> GetName ();
	if (sub_name != NULL) {
	    int len = strlen (sub_name);
	    if ((len > 0) && (strncmp (sub_name, portselect_str, len) == 0)) {
		strcpy (buff, sub_name);
		const char *dot = strstr (portselect_str, ".");
		if (dot != NULL)
		    strcat (buff, dot);
		else
		    strcat (buff, ".ExecResult");
		portselect_str = buff;
	    }
	}
    }

    PortSelectStr.strcpy(portselect_str, BASE_SYMBOL_SHMINFO);
    IncTransactionCount(FN_PORTSELECT_TC);        
}

const char* EVO_SharedFlowNode::
GetPortSelectStr() const
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_17, FALSE,
	      "EVO_SharedFlowNode::GetPortSelectStr(): returning %s, this = %s",
	      EV_NS((const char *)PortSelectStr), Id());

    return PortSelectStr;
}

const char* EVO_SharedFlowNode::
GetPortSelectDefault()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    BaseSymbol *symb = GetExecuteObj();
    if (symb) {
        EV_String portSelect;
        ev_type type = symb->GetType();
        portSelect.sprintf("%s.ExecResult", (type == EV_UTEST || type == EV_CTEST ?
                                             GetName() : symb->GetFullName()));
        return EV_Buffer::Submit(portSelect.getString());
    }
    return NULL;
}

const char* EVO_SharedFlowNode::
GetPortSelectSaveStr()
{
    const char *port_str = GetPortSelectStr();
    const char *port_def = GetPortSelectDefault();
    return (port_str && port_def && (strcmp(port_str, port_def) == 0))
            ? NULL : port_str;
}

void EVO_SharedFlowNode::
IncTransactionCount(evo_flownode_tc_list tc)
{
    EV_ASSERT2(tc >= FN_TC && tc < MAX_FN_TC_ITEM,
	       "EVO_SharedFlowNode::IncTransactionCount: "
	       "Invaild transaction count %d: legal range is -1..%d",
	       tc, MAX_FN_TC_ITEM-1);
    
    TransactionCount++;
    if (tc == FN_TC)
    {
	for (int i = FN_TESTID_TC; i < MAX_FN_TC_ITEM; i++)
	    TCList[i]++;
    }
    else
	TCList[tc]++;

    TR_DEBUG2(SHARED_FLOW_NODE, BIT_18, FALSE,
	      "EVO_SharedFlowNode::IncTransactionCount(): "
	      "TransactionCount after increment = %d , this = %s",    
	      TransactionCount, Id());    
}


int EVO_SharedFlowNode::
GetTransactionCount(evo_flownode_tc_list tc) const
{
    EV_ASSERT2(tc >= FN_TC && tc < MAX_FN_TC_ITEM,
	       "EVO_SharedFlowNode::GetTransactionCount: "
	       "Invaild transaction count %d: legal range is -1..%d",
	       tc, MAX_FN_TC_ITEM-1);    

    int rval=0;
    if (tc == FN_TC)
	rval = TransactionCount;
    else
	rval = TCList[tc]; 

    TR_DEBUG3(FLOW_NODE, BIT_18, FALSE,
	      "EVO_SharedFlowNode::GetTransactionCount(tc = %d): "
	      "returning %d, this = %s",
	      tc, rval, Id());
    
    return rval;

}

void EVO_SharedFlowNode::
SetPortNumber(int port_number)
{
    // Note : Calling SetPortNumber with any -ve number would reset the PortNumber
    //        to its default value (which happens to be -1).
    if (port_number < -1) {
	port_number = -1;
    }
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_19, FALSE,
	      "EVO_SharedFlowNode::SetPortNumber(port_number = %d): this = %s",
	      port_number, Id());
    
    PortNumber = port_number;
}

int EVO_SharedFlowNode::
GetPortNumber() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_19, FALSE,
	      "EVO_SharedFlowNode::GetPortNumber(): returning %d, this = %s",
	      PortNumber, Id());
    return PortNumber;
}

void EVO_SharedFlowNode::
SetSyncPoint(boolean sync_point)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_20, FALSE,
	      "EVO_SharedFlowNode::SetSyncPoint(sync_point = %s): this = %s",
	      BooleanName(sync_point), Id());    

    if (sync_point == SyncPoint)
      return;


    int numNodes = NumFlowNodes();
    for (int idx = 0; idx < numNodes; ++idx) {
      EVO_FlowNode *flownode = GetFlowNode(idx);
      if (flownode)
        LTXC::UBI::Events::SendChangedEvent(flownode, LTXC::UBI::Events::ChangeType::Data);
    }

    if (sync_point == TRUE) {

      bool syncOk = true;

      // At load time, the flow nodes are created first and then added to the subflow
      // So we can't do the SharedSubFlowParent updates here for that case.
      // Added code in  EVO_SharedSubFlow::PutSharedFlowNode to handle that case.
      if (!SharedSubFlowParent.IsNull()) {
        // AddSyncNode needs this id so set it first and if AddSyncNode fails then
        // reset it back to -1 below
        SyncPointId = SharedSubFlowParent->GetNextSyncPointId();

        // AddSyncNode issues an error and returns false if there is a circular path
        // between this node and any other sync point
        syncOk = SharedSubFlowParent->AddSyncNode(State);
      }

      if (syncOk)
        SyncPoint = TRUE;
      else
        SyncPointId = -1;
    }
    else {
      // If this is load time, the only reason the SyncPoint would be getting turned
      // off is if a circular connection was detected between SyncNodes in 
      // EVO_SharedSubFlow::PutSharedFlowNode, in which case the SyncNode is not in 
      // the SharedSubFlow's table
      //extern int ev_i_am_object_mgr;
      //if (!ev_i_am_object_mgr) 
        SharedSubFlowParent->RemoveSyncNode(State);

      SyncPointId = -1;
      SyncPoint = FALSE;
    }
}

void EVO_SharedFlowNode::
SetAlignmentAnchor(boolean alignment_anchor)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_20, FALSE,
	      "EVO_SharedFlowNode::SetAlignmentAnchor(alignment_anchor = %s): this = %s",
	      BooleanName(alignment_anchor), Id());    

    if (alignment_anchor == AlignmentAnchor)
      return;


    int numNodes = NumFlowNodes();
    for (int idx = 0; idx < numNodes; ++idx) {
      EVO_FlowNode *flownode = GetFlowNode(idx);
      if (flownode)
        LTXC::UBI::Events::SendChangedEvent(flownode, LTXC::UBI::Events::ChangeType::Data);
    }

    AlignmentAnchor = alignment_anchor;
}

boolean EVO_SharedFlowNode::
IsSyncPoint() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_20, FALSE,
	      "EVO_SharedFlowNode::IsSyncPoint(): returning %s, this = %s",
	      BooleanName(SyncPoint), Id());        
    return SyncPoint;
}

boolean EVO_SharedFlowNode::
IsAlignmentAnchor() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_20, FALSE,
	      "EVO_SharedFlowNode::IsAlignmentAnchor(): returning %s, this = %s",
	      BooleanName(AlignmentAnchor), Id());        
    return AlignmentAnchor;
}

void EVO_SharedFlowNode::
Move(int nx, int ny)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__,__LINE__);
    TR_DEBUG3(SHARED_FLOW_NODE, BIT_21, FALSE,
	      "EVO_SharedFlowNode:: Move(new_x = %d, new_y = %d): this = %s",
	      nx, ny, Id());

    portX = nx;
    portY = ny;
}

int EVO_SharedFlowNode::
GetX() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_21, FALSE,
	      "EVO_SharedFlowNode::GetX(): returning %d, this = %s",
	      portX, Id());
    
    return portX;
}

int EVO_SharedFlowNode::
GetY() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_21, FALSE,
	      "EVO_SharedFlowNode::GetY(): returning %d, this = %s",
	      portY, Id());
    
    return portY;
}

void EVO_SharedFlowNode::
PutUIF(int value)
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_22, FALSE,
	      "EVO_SharedFlowNode::PutUIF(value = %d): this = %s",
	      value, Id());
    
    UIFGraphicalValue = value;
}

int EVO_SharedFlowNode::
GetUIF() const
{
    TR_DEBUG2(SHARED_FLOW_NODE, BIT_22, FALSE,
	      "EVO_SharedFlowNode::GetUIF(): returning %d, this = %s",
	      UIFGraphicalValue, Id());
    
    return UIFGraphicalValue;
}

void EVO_FlowNode::UpdateName()
{
  SharedFlowNode->UpdateName();
}

void EVO_SharedFlowNode::
DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
	BaseSymbol::DebugDump__vtl(file, indent);
	fprintf(file, "%sDebugDump: %s at (%d, %d)\n",
		EV_NS(Indent(indent)), EV_NS(Id()), portX, portY);

	int i = 0;
	for (i = 0; i <= FlowNodeInstance.LargestDefined(); i++)
	{
	    EVO_FlowNode* flownode = FlowNodeInstance[i].dref();
	    if (flownode != NULL)
		fprintf(file, "%sFlowNodeInstance[%d] = %s\n",
			EV_NS(Indent(indent+1)), i, EV_NS(flownode->Id()));
	}
	
	for (i = 0; i <= SpecCat.LargestDefined(); i++)
	{
	    fprintf(file, "%sSpecCat[%d]:\n",
		    EV_NS(Indent(indent+1)), i);
	    SpecCat[i]->DebugDump(file, indent+2);
	}

	for (i = 0; i<= ExitPortMap.LargestDefined(); i++)
	{
	    fprintf(file, "%sExitPortMap[%d]:\n",
		    EV_NS(Indent(indent+1)), i);
	    ExitPortMap[i]->DebugDump(file, indent+2);
	}

	for (i = 0; i < ParentNode.GetSize(); i++)
	    fprintf(file, "%sParentNode[%d] = %d\n",
		    EV_NS(Indent(indent+1)), i, ParentNode[i]);

	fprintf(file, "%sState = %d\n",
			EV_NS(Indent(indent+1)), State);

        fprintf(file, "%sTestIDStr = %s at %s\n",
                      EV_NS(Indent(indent+1)), EV_NS(TestIDStr.dref()),
                      EV_NS(TestIDStr.to_cmd_line()));

	fprintf(file, "%sPortSelectStr = %s at %s\n",
		EV_NS(Indent(indent+1)), EV_NS((char *)PortSelectStr),
		EV_NS(PortSelectStr.to_cmd_line()));

	fprintf(file, "%sBasePeriodExpr = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(BasePeriodExpr.Id()));

            fprintf(file, "%sPortNumber = %d\n",
                EV_NS(Indent(indent+1)), PortNumber);

        if (!ExecuteObj.IsNull())
            fprintf(file, "%sExecuteObj = %s\n",
                    EV_NS(Indent(indent+1)), EV_NS(ExecuteObj->Id()));

        if (!SuspendObj.IsNull())
            fprintf(file, "%sSuspendObj = %s\n",
                    EV_NS(Indent(indent+1)),
                    EV_NS(SuspendObj->Id()));
        
        if (!Calibration.IsNull())
            fprintf(file, "%sCalibration = %s\n",
                    EV_NS(Indent(indent+1)),
                    EV_NS(Calibration->Id()));

	int num_blocks = NumBlocksInTMMidArray();
	for (int i = 0; i <= num_blocks; ++i) {
          BaseSymbol* mid = TMMidArray[i].dref();
          if (mid != NULL)
            fprintf(file, "%sTMMidArray[%d] = %s\n",
                    EV_NS(Indent(indent+1)), i, EV_NS(mid->Id()));
	}
	
	fprintf(file, "%sSyncPoint = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(BooleanName(SyncPoint)));
	
	fprintf(file, "%sAlignPoint = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(BooleanName(AlignmentAnchor)));

	fprintf(file, "%sUIFGraphicalValue = %d\n",
		EV_NS(Indent(indent+1)), UIFGraphicalValue);

	fprintf(file, "%sTransactionCount = %d\n",
		EV_NS(Indent(indent+1)), TransactionCount);

	for (i = FN_TESTID_TC; i < MAX_FN_TC_ITEM; i++)
	    fprintf(file, "%sTCList[%d] = %d\n",
		    EV_NS(Indent(indent+1)), i, TCList[i]);

	fprintf(file, "%stemporary = %s\n",
		EV_NS(Indent(indent+1)), EV_NS(BooleanName(temporary)));
	
        fprintf(file, "%sEnable Expr value(input string) = %s(%s)\n", Indent(indent+1), 
                EnableExpr.DisplayCell(ev_ShowMultiValue), EnableExpr.GetString());
	
	fprintf(file, "%sEnd of EVO_SharedFlowNode %s DebugDump\n",
		EV_NS(Indent(indent)), EV_NS(Id()));	
}

void EVO_SharedFlowNode::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                            const EVO_Status& the_status,
                                            EVO_StatusData*   the_data  )
{
    if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         newobj = data->GetNewSymbol();
      }

      boolean found = FALSE;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();

      if( !found && ( GetExecuteObj() == oldobj ))
      {
         PutExecuteObj(( BaseSymbol* )newobj );
         found = TRUE;
      }

      if( !found && ( atype == EV_SUSPEND ) && ( GetSuspendObj() == oldobj ))
      {
         PutSuspendObj(( BaseSymbol* )newobj );
         found = TRUE;
      }

      if( !found && ( atype == EV_SPEC ))
      {
         found = TRUE;

         // get the category from the spec pair being deleted so we can use it to
         // set the category in the new pair being created - also creating the new
         // one first because after deleting the old one its expr string will be gone
         Expr *catExpr = GetCatNumExpr(( EVO_Spec* )oldobj);
         const char *catExprStr = (catExpr == NULL) ? NULL : catExpr->GetString();
         if( newobj ) AddSpecPair(( EVO_Spec* )newobj, catExprStr);
         
         DeleteSpecPair(( EVO_Spec* )oldobj );
      }

      if( !found && ( atype == EV_CALIBRATION ))
      {
	  if (newobj == NULL)
	      ClearCalObj();
	  else
	      PutCalObj ((EVO_Calibration *) newobj);
	  found = TRUE;
      }
   }
}


void EVO_SharedFlowNode::SetExprChange__vtl (const EVO_Status &stat, const Expr *expr)
{
  // if this SharedFlowNode is a TestGroup, then pass the expr change along to the
  // test object
  UTL_UTest *test = GetTestGroupExecObj();
  if (test != NULL)
    test->SetExprChange(stat, expr);
}


/*
void EVO_SharedFlowNode::SetDoNotify__vtl(boolean notify_flag)
{
  // Added for LTXun18813 so flowTool could turn off notification for its paste buffer
  // First trun off my own notify flag.
  // IS THIS RIGHT?? Maybe not if I'm in a subflow??
  BaseSymbol::SetDoNotify__vtl(notify_flag);

  // Now turn off the notify flag on all my flow node instances.
  for (int i = 0; i <= FlowNodeInstance.LargestDefined(); i++) {
    EVO_FlowNode* flownode = FlowNodeInstance[i].dref();
    if (flownode != NULL)
      flownode->SetDoNotify(notify_flag);
  }

  // If our execute object is a subflow, then turn off notify there too
  BaseSymbol* exec_obj = GetExecuteObj(); 
  if (exec_obj != NULL && exec_obj -> GetType () == EV_SHARED_SUBFLOW) {
    EVO_SharedSubFlow *sharedSubFlow = (EVO_SharedSubFlow *) exec_obj;
    sharedSubFlow->SetDoNotify(notify_flag);
  }
}
*/

ev_SpecPairArray& EVO_SharedFlowNode::
GetSpecCatArray()
{
    return SpecCat;
}


void EVO_SharedFlowNode::SetEnableExpr(const char *enableVal)
{
  if (enableVal == NULL  ||  *enableVal == '\0')
    // return the enable expr to its default
    EnableExpr.Change("TRUE");
  else
    EnableExpr.Change(enableVal);
  
  int numNodes = NumFlowNodes();
  for (int idx = 0; idx < numNodes; ++idx) {
    EVO_FlowNode *flownode = GetFlowNode(idx);
    if (flownode)
      LTXC::UBI::Events::SendChangedEvent(flownode, LTXC::UBI::Events::ChangeType::Data);
  }  
}

const Expr& EVO_SharedFlowNode::GetEnableExpr()
{
  return EnableExpr;
}

// Get the privacy flag for the TestBlock in which this expression is found
stgcore::Privacy EVO_SharedFlowNode::GetPrivacyForExpression(const Expr* ee)
{
    try
    {
        if (IsTestGroup())
        {
            UTL_UTest* utest = GetTestGroupExecObj();
            // throws an exception if not found
            if (utest)
                return utest->GetPrivacyForExpression(ee);
        }
    }
    catch (std::exception&)
    {
    }
    return GetDerivedPrivacy();
}


/* ***************************************************************************** */
/* EVf_PerColumnSetup class */
/* ***************************************************************************** */

EVf_PerColumnSetup::
EVf_PerColumnSetup()
  : BaseSharedObject(),
    Objects (BASE_SHARED_SHMINFO),
    Mcl (EV_MclLStatus::ParallelSS)
{
}

EVf_PerColumnSetup::
~EVf_PerColumnSetup ()
{
    Reset ();
}

void EVf_PerColumnSetup::
Reset ()
{
    Objects.Zap ();
    Mcl.Reset ();
}

EV_Mcl *EVf_PerColumnSetup::
GetMcl () const
{
    return &(((EVf_PerColumnSetup *) this) -> Mcl);
}

int EVf_PerColumnSetup::
LastObject() const
{
    return Objects.LargestDefined();
}

BaseSymbol *EVf_PerColumnSetup::
GetObject (int index) const
{
    return (BaseSymbol *) Objects[index].dref ();
}

void EVf_PerColumnSetup::
DebugDump (FILE *file, unsigned int indent) const
{
    fprintf (file, "%sDebugDump of EVf_PerColumnSetup (%p)\n", EV_NS(Indent(indent)), this);
    int num_objects = LastObject () + 1;
    fprintf (file, "%sNumObjects = %d\n", EV_NS(Indent(indent + 1)), num_objects);
    for (int ii = 0; ii < num_objects; ii++) {
	BaseSymbol *obj_ptr = GetObject (ii);
	if (obj_ptr != NULL) {
	    fprintf (file, "%sObjects[%d] : (%p) Name - %s\n", EV_NS(Indent(indent + 1)), ii, obj_ptr, EV_NS(obj_ptr -> GetName ()));
	}
    }
    fprintf (file, "%sMcl:\n", EV_NS(Indent(indent + 1)));
    Mcl.DebugDump (file, indent + 2);
}

/* ***************************************************************************** */

// SPR145836: As part of new UTL_MomentoGroup work, moved flownode_momento into
// UTL_MomentoGroup.hxx and UTL_MomentoGroup.cxx
void EVO_FlowNode::GetCopy ( flownode_momento *flownode_blank ) // fill a momento, feel the joy.
{
    if ( flownode_blank ) // did we reference at least an existing object ?
    {
        flownode_blank->set_state( GetState() ); // collect the single item infos first
        flownode_blank->set_uif ( GetUIF() );
        flownode_blank->set_x ( GetX() );
        flownode_blank->set_y ( GetY() );
        flownode_blank->set_port_number ( GetPortNumber() ); 
        flownode_blank->set_is_sync ( (int)IsSyncPoint() );
        flownode_blank->set_is_align ( (int)IsAlignmentAnchor() );
        const char *execObjName = (!ExecuteObj.IsNull() ? ExecuteObj->GetFullName() : 0);
        BaseSymbol *symbol      = TR_FindSymbol(execObjName);

        ev_type type;
        if( symbol != NULL )               // LTXun16054
            type = symbol->GetType();
        else
            type = EV_NOTHING;

        switch (type) {
          case EV_UTEST:
          case EV_CTEST:
              flownode_blank->setName(GetDisplayName());
              flownode_blank->copyTest(type, (EVO_Test *)GetExecuteObj());
              flownode_blank->setSubflow(false);
              break;

          case EV_SUBFLOW: {
              EVO_SubFlow       *subflow = (EVO_SubFlow *)symbol;
              EVO_SharedSubFlow *shared  = subflow->GetSharedSubFlow();
              flownode_blank->setName(shared->GetFullName());
              flownode_blank->setCopy(new(BASE_SYMBOL_SHMINFO) EVO_SubFlow(*subflow, false));
              flownode_blank->setSubflow(true);

              // save flow node names
              int num = shared->GetFlowNodeLargestDefined() + 1;
              for (int idx = 0; idx < num; ++idx) {
                  EVO_SharedFlowNode *node = shared->GetSharedFlowNode(idx);
                  const char         *name = node ? node->GetFullName() : "";
                  flownode_blank->addFlowNodeName(name);
              }

              // If subflow is in a uno, save the name of its ExternalRef
              // I don't want to save a pointer to the ExteranlRef because the user
              // could delete it out from under me
              // ExternalRefs are anonymous, but that is ok
              BaseSymbol *extRef = shared->GetExternalRef();
              if (extRef != NULL  &&  extRef->GetType() == EV_EXTERNAL_REF) {
                const char *refName = ((EVO_ExternalRef*)extRef)->GetFullName();
                flownode_blank->setExtRefName(refName);
              }

              break;
          }
          case EV_NOTHING: {
              // SPR146385, this is an empty node, save its name so cut/copy/paste works
              flownode_blank->setName(GetDisplayName());
              break;
          }

          default:
              flownode_blank->set_exec_name(execObjName);
              break;
        }

        flownode_blank->set_suspend_name ( GetSuspendObj() ? GetSuspendObj()->GetName() : NULL );
        flownode_blank->set_cal_name ( GetCalObj() ? GetCalObj()->GetName() : NULL );

        const Expr *expr = GetPortSelectExpr();
        if (expr) {
          const char *exprStr = expr->GetString();
          if (exprStr)
            flownode_blank->set_port_select(exprStr);
        }

        // set all the test ids - iterate backwards so the array only gets resized once
        expr = GetTestIDExpr();
        if (expr)
          flownode_blank->set_test_id(expr->GetString());

        // I don't know if momentos get reused or not, so do this just in case
        // this will clear out any test ids that may have existed in the array
        // beyond what we have now
        flownode_blank->zap_test_id();
        
        // flownode_blank->set_port_name ( );  // is this needed ???
        // flownode_blank->set_calsel_name (); // is this needed ???
        flownode_blank->make_ports ( NumOfChildren() );  // now collect port info
        for ( int np = 0; np< flownode_blank->get_num_ports(); np++)
        {
            flownode_blank->set_port ( np, GetPortUIF(np),  
                                       GetActionExpr(np) ? GetActionExpr(np)->GetString() : NULL ); // action
        }

        // collect the spec pair info
        ev_SpecPairArray &arr    = GetSharedFlowNode()->GetSpecCatArray();
        int               numArr = arr.GetNumPairs();
        flownode_blank->make_specs(numArr);
        for (int idx = 0; idx < numArr; ++idx) {
            EVO_Spec *spec = arr.GetSpec(idx);
            Expr     *expr = arr.GetCatNumExpr(idx);
            if (expr)
                flownode_blank->set_spec(idx, spec->GetName(), expr->GetString());
        }

        // keep track of whether this node is the start
        // note that UTL_MomentoGroup::PasteGroup is the consumer of this data
        EVO_SubFlow *parent = SubFlowParent.dref();
        if (parent != NULL) 
          flownode_blank->set_is_start_point(GetState() == parent->GetStartState());
    }
}

// SPR145836: As part of new UTL_MomentoGroup work, moved flownode_momento into
// UTL_MomentoGroup.hxx and UTL_MomentoGroup.cxx
void EVO_FlowNode::PutCopy ( flownode_momento *flownode_copy, boolean clone_exec ) // apply momento to the flownode.
{
    BaseSymbol *symbol;
    if (flownode_copy->getCopy()) { // test group or sub flow
        symbol     = flownode_copy->getCopy();
        clone_exec = true;
    }
    else
        symbol = TR_FindSymbol (flownode_copy->get_exec_name() );
    
    ev_type type;
    if( symbol != NULL )               // LTXun16054
        type = symbol->GetType();
    else
        type = EV_NOTHING;
       
    if ( flownode_copy ) // did we reference at least an existing object ?
    {
        if ( symbol || flownode_copy->get_exec_name() ) // exec_obj
        {
            if ( clone_exec )
            {
                switch (type) {
                  case EV_UTEST:
                  case EV_CTEST: {
                    EVO_Test *clonetest = NULL, *loco = (EVO_Test *)symbol;
                    if ( loco ) clonetest = loco->Clone(GetSharedFlowNode());
                    PutExecuteObj( clonetest );
                    break;
                  }

                  case EV_ETEST: {
                    EVO_Test *clonetest = NULL, *loco = (EVO_Test *)symbol;
                    if ( loco ) clonetest = loco->Clone();
                    PutExecuteObj( clonetest );
                    break;
                  }
                  case EV_SUBFLOW: {
                    EVO_SubFlow *clonesf = NULL, *sflow = (EVO_SubFlow*)symbol ; 
                    if ( sflow ) clonesf = new(BASE_SYMBOL_SHMINFO) EVO_SubFlow(*sflow, false);
                    EVO_SharedSubFlow *shared = clonesf->GetSharedSubFlow();
                    shared->Rename(flownode_copy->getNewName(true));
                    PutExecuteObj( clonesf );

                    // rename flow nodes using saved original names
                    // rename ctests first for expressions
                    int num = clonesf->GetNumberOfNodes();
                    for (int idx = 0; idx < num; ++idx) {
                        EVO_FlowNode *node = clonesf->GetFlowNode(idx);
                        if (node && node->IsCTestGroup())
                            node->Rename(flownode_copy->getNewName(idx));
                    }
                    for (int idx = 0; idx < num; ++idx) {
                        EVO_FlowNode *node = clonesf->GetFlowNode(idx);
                        if (node && !node->IsCTestGroup())
                            node->Rename(flownode_copy->getNewName(idx));
                    }

                    // If the subflow we copied was in a uno, put the new one in that
                    // same ExternalRef
                    const char *refName = flownode_copy->getExtRefName();
                    if (refName != NULL) {
                      EVO_ExternalRef *extRef = 
                        (EVO_ExternalRef*)TR_FindSymbol(refName, EV_EXTERNAL_REF);
                      if (extRef != NULL)
                        extRef->MoveObject(shared, extRef);
                    }

                    break;
                  }

                  case EV_BIN:
                    PutExecuteObj( symbol ); // were gonna ignore anything else
                    break;
                }
            }
            else PutExecuteObj( symbol );
        }

        // diana, updated this for spr 108501
        // note that it was calling Change on the expr instead of calling SetTestID,
        // so that's what I did for the new array below too
        // but it seems to me that this could leave the shared flownode out of sync
        // and it won't know it because the FN_TESTID_TC transaction count isn't
        // updated either -- but I don't want to change that behavior unless I can
        // prove that it is a problem
        std::string &test_id = flownode_copy->get_test_id();
        if (!test_id.empty())
        {
            Expr *idExpr = AllocateTestIDExpr();
            idExpr->Change(test_id.c_str());
        }

        if ( flownode_copy->get_suspend_name() ) // suspend obj
        {
            BaseSymbol *suspended = TR_FindSymbol ( flownode_copy->get_suspend_name(), EV_SUSPEND );
            PutSuspendObj( suspended );
        }
        if ( flownode_copy->get_cal_name() ) // cal
        {
            EVO_Calibration *calobj = (EVO_Calibration *)TR_FindSymbol ( flownode_copy->get_cal_name(), EV_CALIBRATION );
            PutCalObj(calobj );
        }
        // calid ?

        // do the rest...
        if ( flownode_copy->get_port_number() >= 0 ) // bang! hit a tr_assert, otherwise leave it alone.
	  SetPortNumber( flownode_copy->get_port_number() );
        PutUIF ( flownode_copy->get_uif() );
        Move( flownode_copy->get_x(), flownode_copy->get_y() );
        SetSyncPoint ( (boolean)flownode_copy->get_is_sync() );
        SetAlignmentAnchor ( (boolean)flownode_copy->get_is_align() );

        // and ports
        int np = 0;
        for ( np = 0; np<flownode_copy->get_num_ports(); np++ )
        {
            ObtainExitPort(np); // create the port, if not already created
            PutPortUIF( np, flownode_copy->get_port_uif(np) );
            if ( flownode_copy->get_port_action(np) )
                SetAction( np, flownode_copy->get_port_action(np) );
        }
        if (EVT_IS_TEST(type))
        {
           // and specpairs
           EVO_Spec *specx = NULL;
           for ( np = 0; np<flownode_copy->get_num_specs(); np++ )
           {
               if ( flownode_copy->get_spec_name(np) )
               {
                   specx = (EVO_Spec*)TR_FindSymbol (flownode_copy->get_spec_name(np), EV_SPEC );
                   if ( specx )
                       AddSpecPair ( specx, flownode_copy->get_cat_name(np) );
               }
           }
        }
    }
}

const char *flownode_momento::getExtRefName() const
{
  if (extRefName.empty())
    return NULL;
  else
    return extRefName.c_str();
}



void EVO_FlowNode::
#ifdef PHASE_EXEC_LIB
CustomAction__vtl(ev_ObjectDataTransport &obdt)
#else
CustomAction__vtl(ev_ObjectDataTransport &)
#endif
{
#ifdef PHASE_EXEC_LIB
    switch( obdt.GetAction() ) {
	case CA_ProgramVaidate: {
	    ProgramValidateTransport &tdata = (ProgramValidateTransport&) obdt;
	    // Validate the same channel assignment in Adapterboard
	    EVC_ProgramValidation validate = tdata.validate;
	    EVC_HeaderType header_type = tdata.header_type;
	    if (validate & EVC_PKG_SAMEPIN_ASSIGN) {
	      Loadboard *ALB = (Loadboard *)EV_CURTP -> GetActiveLoadboard();
	      if (ALB)
		ALB->ReportDupTCAssignment(header_type);
	    }

	    // Register tdata as virtual pointer in RunTimeData object
	    ev_RunTime.RegisterTransportObject(&tdata);
	    // Save the current TestProgram status
	    EV_TESTPROGSTATE SaveState = EV_CURTP -> GetState ();
	    // Notify the start of Validation process
	    EV_CURTP -> NotifyState (EV_TP_VALIDATING);
	    EVO_SubFlow *sub_flow = GetSubFlowParent();
	    if (sub_flow != NULL) {
		// Flow Walk to make sure all Waveforms are resolved and compiled
		sub_flow->Walk(EVg_GENERATE_WAVEFORM);
	    }

	    // Keep track of Patterns that have gone thru validate
	    VIntArray PatternIdArray (-1, 50);
	    (void) PatternIdArray[50];
	    evH_PatternIdArray = &PatternIdArray;

	    // Call Program Validation
	    tdata.result = ProgramValidate(&tdata);
	    // Restore back the current TestProgram status
	    if (EV_CURTP -> GetState () != SaveState)
		EV_CURTP -> NotifyState (SaveState);
	    // Clear tdata as virtual pointer from RunTimeData object
	    ev_RunTime.RegisterTransportObject(NULL);
	    // Send notification to the flowTool and testTool that Validation process is over
	    EV_CURTP->GlobalUpdate(EV_GLOBAL_REFRESH, EV_END_ACTIONS + 1);

	    // clear global
	    evH_PatternIdArray = NULL;
	}
	break;
	default:
	    EV_ASSERT1 (FALSE, "Transport of unknown action ID %d.", obdt.GetAction());
	    break;
   }
#endif
}

boolean EVO_FlowNode::
ProgramValidate (ProgramValidateTransport *trans_obj)
{
    Region_Timer rt( "EVO_FlowNode::ProgramValidate", __FILE__, __LINE__, this );
#if defined(PHASE_EXEC_LIB)
    boolean return_val = FALSE;
    // Save the current FlowNode context
    EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
    // Clear the flag which indicates ProgramValidateHeader is displayed
    // First Validation service main header will also display ProgramValidateHeader.
    ProgramValidateHeaderDisplayed = FALSE;
    // Set current flow node as the active flownode in TestProgram.
    EV_CURTP->SetActiveEVOFlowNode(this);
    ExecSpec();

    BaseSymbol *symb = GetExecuteObj();
    if (symb != NULL)
	switch (symb -> GetType ()) {
	  case EV_CTEST:
	  case EV_ETEST:
	  case EV_UTEST:
	    ((EVO_Test *) symb)->ExecMasks();
	    trans_obj->result &= ((EVO_Test *) symb)->ProgramValidate(trans_obj);
	    break;
// 	  case EV_FLOW:
// 	    trans_obj->result &= ((EVO_Flow *) symb)->ProgramValidate(trans_obj);
// 	    break;
// 	  case EV_SUBFLOW:
// 	    trans_obj->result &= ((EVO_SubFlow*) symb)->ProgramValidate(trans_obj);
// 	    break;
	  default:
	    break;
	}

    // Restore the FlowNode context
    EV_CURTP->SetActiveEVOFlowNode(curr_flow);
    if (trans_obj->abort == TRUE) {
	return_val = FALSE;
    } else {
	return_val = trans_obj->result;
    }
    return return_val;
#elif defined(PHASE_EV_LIB)
    // Temporary storage for the return value
    boolean return_val = FALSE;
    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores it had)
    SharedMemory::reverse_lock reverseShmMutex;
    if (trans_obj->ExecuteSync() == FALSE) {
	return_val = FALSE;
    } else {
	return_val = trans_obj->result;
    }
    return return_val;
#endif
}

#if defined(PHASE_EXEC_LIB)
void EVO_FlowNode::
DisplayProgramValidateHeader (FILE *efile, unsigned int indent)
{
    if (ProgramValidateHeaderDisplayed == FALSE) {
	ProgramValidateHeaderDisplayed = TRUE;
	BaseSymbol *symb = GetExecuteObj();
	if (symb != NULL)
	    switch (symb -> GetType ()) {
		case EV_CTEST:
		case EV_ETEST:
		case EV_UTEST:
		{
		    EVO_Test *test = (EVO_Test *)symb;
		    fprintf(efile, "\n%sTest Object Name : %s\n", EV_NS(Indent(indent)), EV_NS(GetExecuteObjName()));
		    for (int tt = EVT_ON_ENTRY; tt <= EVT_MASK; tt++) {
			switch((evt_object_type)tt) {
			    case EVT_ON_ENTRY:
				fprintf(efile, "%sON_ENTRY  Objects : ", EV_NS(Indent(indent+1)));
				break;
			    case EVT_ON_EXIT:
				fprintf(efile, "%sON_EXIT   Objects : ", EV_NS(Indent(indent+1)));
				break;
			    case EVT_MASK:
				fprintf(efile, "%sMASK      Objects : ", EV_NS(Indent(indent+1)));
				break;
			    default:
				tr_assert(0);
			} /* switch((evt_object_type)tt) { */
			int num = test->GetNumOfSetupObjects((evt_object_type)tt);
			boolean lObjectFound = FALSE;
			for (int ii = 0; ii < num; ii++) {
			    BaseSymbol *symb1 = test->GetSetupObject((evt_object_type)tt, ii);
			    if (symb1 != NULL) {
				fprintf(efile, "%s%s [%s]", ((lObjectFound == FALSE) ? "" : ", "), EV_NS(symb1->GetName()), EV_NS(ev_GetTypeStr(symb1->GetType())));
				lObjectFound = TRUE;
			    } /* if (symb1 != NULL) { */
			} /* for (int ii = 0; ii < num; ii++) { */
			if (lObjectFound == FALSE) {
			    fprintf(efile, "None");
			} /* if (lObjectFound == FALSE) { */
			fprintf(efile, "\n");
		    } /* for (int tt = EVT_ON_ENTRY; ...) { */
		}
		break;
// 		case EV_FLOW:
// 		    break;
// 		case EV_SUBFLOW:
// 		    break;
		default:
		    break;
	    }
	EVO_SharedFlowNode* shared_flow_node = GetSharedFlowNode();
	if (shared_flow_node != NULL) {
	    fprintf(efile, "%sCategory selected : ", EV_NS(Indent(indent+1)));
	    ev_SpecPairArray& SpecCatArray = shared_flow_node->GetSpecCatArray();
	    int num_category = SpecCatArray.LargestDefined() + 1;
	    if (num_category <= 0) {
		fprintf(efile, "None\n");
	    } /* if (num_category <= 0) { */
	    else {
		for (int cat = 0; cat < num_category; cat++) {
		    ev_SpecPair* spec_pair = SpecCatArray[cat].dref();
		    if (spec_pair != NULL) {
			Expr* cat_expr = spec_pair->GetCatNumExpr();
			if (cat_expr != NULL)
			    fprintf(efile, "%s%s", ((cat == 0) ? "" : ", "), EV_NS(cat_expr->GetString()));
		    }
		} /* for (int cat = 0; ...) { */
		fprintf(efile, "\n");
	    } /* else { */
	} /* if (shared_flow_node != NULL) { */
    } /* if (ProgramValidateHeaderDisplayed == FALSE) { */
}
#endif


boolean EVO_FlowNode::
GetCompileInfo (GetCompileInfoTransport *trans_obj)
{
    Region_Timer rt( "EVO_FlowNode::GetCompileInfo", __FILE__, __LINE__, this );
#if defined(PHASE_EXEC_LIB)
    boolean return_val = FALSE;
    // Save the current FlowNode context
    EVO_FlowNode* curr_flow = EV_CURTP->GetActiveEVOFlowNode();
    // Clear the flag which indicates ProgramValidateHeader is displayed
    // First Validation service main header will also display ProgramValidateHeader.
    ProgramValidateHeaderDisplayed = FALSE;
    // Set current flow node as the active flownode in TestProgram.
    EV_CURTP->SetActiveEVOFlowNode(this);
    ExecSpec();

    BaseSymbol *symb = GetExecuteObj();
    if (symb != NULL)
	switch (symb -> GetType ()) {
	  case EV_CTEST:
	  case EV_ETEST:
	  case EV_UTEST:
	    ((EVO_Test *) symb)->ExecMasks();
	    trans_obj->result &= ((EVO_Test *) symb)->GetCompileInfo(trans_obj);
	    break;
	  default:
	    break;
	}

    // Restore the FlowNode context
    EV_CURTP->SetActiveEVOFlowNode(curr_flow);
    return_val = trans_obj->result;
    return return_val;
#elif defined(PHASE_EV_LIB)
    // Temporary storage for the return value
    boolean return_val = FALSE;
    // Clear out all semaphores so that Ghost can get them for the other side
    //   (when it passes out of scope, it will re-allocate all the semaphores it had)
    SharedMemory::reverse_lock reverseShmMutex;
    if (trans_obj->ExecuteSync() == FALSE) {
	return_val = FALSE;
    } else {
	return_val = trans_obj->result;
    }
    return return_val;
#endif
}



void EVO_FlowNode::getObjectDescription__vtl(ErrorBody& errorBody)
{
  if (IsTestGroupType()) {
    BaseSymbol *exec = ExecuteObj.dref();
    errorBody.add((exec->GetType() == EV_CTEST ? "ConcurrentTestGroup" : "TestGroup"),
                  exec->GetDisplayName());
    return;
  }

  const char* typeStg;
  const Expr* expr;
  const char* id;
  char*       lbl;
  char*       endptr;
  char        stg[128];

  typeStg = ev_GetTypeStr(EVType);
  expr = GetTestIDExpr(); id = expr ? expr->GetString() : 0;
  lbl = (char *)((id && strtol(id, &endptr, 10) && !*endptr) ? " ID" : "");
  sprintf(stg, "%s%s", typeStg ? typeStg : "", lbl); errorBody.add(stg, id);
}



bool EVO_FlowNode::InputParamsAreInContext(const UTL_UTest *utest) const
{
  bool inContext = false;

  // 7/2009, diana added for UTL:
  // The input params of my exec object are in context if my exec object is the UTest
  // that was passed in and if I am the Active FlowNode.
  // Note that this would be a valid check for the legacy tests as well, but 
  //   1) no one is going to call this for those, and
  //   2) there is a separate OutputParamsAreInContext() which returns the value of
  //   the member variable outParamsInContext and that is only set by the UTest
  //   object, i.e. it will not be set by the legacy tests. So it would be
  //   inconsistent to return a true in context for legacy inputs, but not outputs.
  BaseSymbol* exec_obj = ExecuteObj.dref();
  if (exec_obj != NULL  &&  EVT_OBJ_IS_UTEST(exec_obj)) {
    UTL_UTest *utestExec = (UTL_UTest*)exec_obj;
    if (utestExec == utest  &&  EV_CURTP->GetActiveEVOFlowNode() == this)
      inContext = true;
  }

  return inContext;
}

    
bool EVO_FlowNode::OutputParamsAreInContext(const UTL_UTest *utest) const 
{ 
  bool inContext = false;

  // 7/2009, diana added for UTL:
  // The output params of my exec object are in context if my exec object is the
  // UTest that was passed in and my outParamsInContext is true. That flag was set to 
  // true by the utest when it was executed last on its flow node ancestor that was
  // active at the time, and it sets the flag to false for all the rest of its
  // flownode ancestors. 
  BaseSymbol* exec_obj = ExecuteObj.dref();
  if (exec_obj != NULL  &&  EVT_OBJ_IS_UTEST(exec_obj)) {
    UTL_UTest *utestExec = (UTL_UTest*)exec_obj;
    if (utestExec == utest)
      inContext = outParamsInContext;
  }

  return inContext;
}

// for FlowTool to call for new Execute menu entry on the FlowNode
bool EVO_FlowNode::DoExecute()
{
  bool stat = false;

  if (IsTestGroupType()) {
    BaseSymbol *exec_obj = ExecuteObj.dref();
    EVO_Test *test = (EVO_Test*)exec_obj;
    stat = test->DoExecute(this);
  }

  return stat;
}





