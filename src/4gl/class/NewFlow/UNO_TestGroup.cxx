////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include <string>
#include "UNO_TestGroup.hxx"
#include "EVO_CTest.hxx"
#include "UTL_UTest.h"

//------------------------------------------------------------------------------
// Class : UNO_TestGroup
//------------------------------------------------------------------------------

UNO_TestGroup::UNO_TestGroup(EVO_FlowNode *first, const char *name)
        : EVO_SharedFlowNode(first, name, EV_TESTGROUP)
{
}

//------------------------------------------------------------------------------
UNO_TestGroup::UNO_TestGroup(const UNO_TestGroup &grp, EVO_FlowNode *first,
                             bool doNotify, const FlowNodeMap *nodeMap)
        : EVO_SharedFlowNode(grp, first, doNotify, nodeMap)
{
}

//------------------------------------------------------------------------------
// this constructor is used to translate the old ascii syntax to the new
UNO_TestGroup::UNO_TestGroup(EVO_SharedFlowNode &shared)
        : EVO_SharedFlowNode(shared, EV_TESTGROUP)
{
}

//------------------------------------------------------------------------------
void UNO_TestGroup::IsBeingLoadedByTestTool()
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (utest)
    utest->IsBeingLoadedByTestTool();
}

//------------------------------------------------------------------------------
bool UNO_TestGroup::IsInherited() const
{
  const UTL_UTest *utest = GetExecObj();
  return (utest && utest->IsInherited());
}

//------------------------------------------------------------------------------
UNO_TestGroup *UNO_TestGroup::GetInheritsFrom() const
{
  const UTL_UTest *utest = GetExecObj();
  if (utest) {
    EVO_Test *test = utest->GetInheritsFrom();
    if (test)
      return static_cast<UNO_TestGroup *>(test->GetTestGroupSharedFlowNodeParent());
  }

  return 0;
}

//------------------------------------------------------------------------------
void UNO_TestGroup::Inherit(UNO_TestGroup *testGrp)
{
  Notify(EV_INTERTOOL, INHERIT_STARTED);
  DoInherit(testGrp);
  Notify(EV_INTERTOOL, INHERIT_COMPLETED);
}

//------------------------------------------------------------------------------
void UNO_TestGroup::DoInherit(UNO_TestGroup *testGrp)
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (!testGrp || !utest)
    return;

  // save inherits-from-me list
  std::vector<EVO_Test *> inheritsFromMe;
  int num = utest->NumInheritsFromMe();
  for (int idx = 0; idx < num; ++idx) {
    EVO_Test *test = utest->GetInheritsFromMe(idx);
    if (test)
      inheritsFromMe.push_back(test);
  }

  // if the current obj is inherited or has any block data, delete it and
  // create a new one to prepare for inheritance
  if (utest->IsInherited() || utest->GetNumBlocks(false) > 0) {
    // destroy the current exec obj
    EVO_FlowNode *flownode = GetFirstFlowNode();
    if (flownode) flownode->PutExecuteObj(0);
    utest->Destruct();

    // create a new exec obj
    utest = new(BASE_SHMINFO) UTL_UTest(this);
    if (flownode) flownode->PutExecuteObj(utest);
  }
  else { // clear all setup objects
    utest->DelAllSetupObjects(EVT_MASK);
    utest->DelAllSetupObjects(EVT_ON_ENTRY);
    utest->DelAllSetupObjects(EVT_ON_EXIT);
  }

  // inherit
  utest->Inherit(testGrp->GetTestGroupExecObj());

  // propagate to inherits-from-me
  for (std::vector<EVO_Test *>::iterator itr = inheritsFromMe.begin();
       itr != inheritsFromMe.end(); ++itr) {
    EVO_SharedFlowNode *shared = (*itr)->GetTestGroupSharedFlowNodeParent();
    if (shared)
      static_cast<UNO_TestGroup *>(shared)->DoInherit(this);
  }
}

//------------------------------------------------------------------------------
void UNO_TestGroup::MakeLocal()
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (utest)
    utest->MakeLocal();
}

//------------------------------------------------------------------------------
bool UNO_TestGroup::IsLocal(evt_object_type type) const
{
  const UTL_UTest *utest = GetExecObj();
  return (utest && utest->IsLocal(type));
}

//------------------------------------------------------------------------------
bool UNO_TestGroup::IsPortDefinitionLocal() const
{
  const UTL_UTest *utest = GetExecObj();
  return (utest && utest->IsPortDefinitionLocal());
}

//------------------------------------------------------------------------------
bool UNO_TestGroup::IsGlobalResultLocal() const
{
  const UTL_UTest *utest = GetExecObj();
  return (utest && utest->IsGlobalResultLocal());
}

//------------------------------------------------------------------------------
bool UNO_TestGroup::IsAllBlocksLocal() const
{
  const UTL_UTest *utest = GetExecObj();
  return (utest && utest->BlocksAreLocal());
}

//------------------------------------------------------------------------------
void UNO_TestGroup::MakeSetupObjectLocal(evt_object_type type)
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (utest)
    utest->MakeSetupObjectLocal(type);
}

//------------------------------------------------------------------------------
void UNO_TestGroup::MakePortDefinitionLocal()
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (utest)
    utest->MakePortDefinitionLocal();
}

//------------------------------------------------------------------------------
void UNO_TestGroup::MakeGlobalResultLocal()
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (utest)
    utest->MakeGlobalResultLocal();
}

//------------------------------------------------------------------------------
void UNO_TestGroup::MakeAllBlocksLocal()
{
  UTL_UTest *utest = GetTestGroupExecObj();
  if (utest)
    utest->MakeAllInheritedBlocksLocal();
}

//------------------------------------------------------------------------------
int UNO_TestGroup::NumInheritsFromMe() const
{
  const UTL_UTest *utest = GetExecObj();
  return (utest ? utest->NumInheritsFromMe() : 0);
}

//------------------------------------------------------------------------------
UNO_TestGroup *UNO_TestGroup::GetInheritsFromMe(int index) const
{
  const UTL_UTest *utest = GetExecObj();
  if (utest) {
    const EVO_Test *test = utest->GetInheritsFromMe(index);
    if (test)
      return static_cast<UNO_TestGroup *>(test->GetTestGroupSharedFlowNodeParent());
  }

  return 0;
}

//------------------------------------------------------------------------------
int UNO_TestGroup::GetInheritableNameList(char **names, int listLen, int strLen) const
{
  // get all test group names using TR_GetDisplayNameList() to have the same sorting
  TR_GetDisplayNameList(names, listLen, strLen, EV_TESTGROUP);

  // list for the name list
  typedef std::vector<std::string> NameList;
  NameList namelist;
  namelist.reserve(listLen);

  const EVO_Test *mytest = GetExecObj();
  if (!mytest)
    return listLen;

  // find tests I can inherit from
  for (int idx = 0; idx < listLen; ++idx) {
    const char *name = names[idx];
    if (!name || !*name)
      continue;

    const UNO_TestGroup *testGrp = static_cast<UNO_TestGroup *>(TR_FindSymbol(name));
    if (testGrp && testGrp != this) {
      const EVO_Test *test = testGrp->GetExecObj();
      if (test && mytest->Inheritable(test))
        namelist.push_back(names[idx]);
    }
  }

  // copy the new list to names
  int idx = 0;
  for (NameList::const_iterator itr = namelist.begin(); itr != namelist.end(); ++itr, ++idx)
    strcpy(names[idx], (*itr).c_str());

  // clear unused entries
  for ( ; idx < listLen; ++idx)
    names[idx][0] = 0;

  return namelist.size();
}

//------------------------------------------------------------------------------
UNO_TestGroup::~UNO_TestGroup()
{
}

//------------------------------------------------------------------------------
const UTL_UTest *UNO_TestGroup::GetExecObj() const
{
  return const_cast<UNO_TestGroup *>(this)->GetTestGroupExecObj();
}


//------------------------------------------------------------------------------
// Class : UNO_CTestGroup
//------------------------------------------------------------------------------

UNO_CTestGroup::UNO_CTestGroup(EVO_FlowNode *first, const char *name)
        : EVO_SharedFlowNode(first, name, EV_CTESTGROUP)
{
}

//------------------------------------------------------------------------------
UNO_CTestGroup::UNO_CTestGroup(const UNO_CTestGroup &grp, EVO_FlowNode *first,
                               bool doNotify, const FlowNodeMap *nodeMap)
        : EVO_SharedFlowNode(grp, first, doNotify, nodeMap)
{
}

//------------------------------------------------------------------------------
void UNO_CTestGroup::IsBeingLoadedByTestTool()
{
  EVO_CTest *ctest = GetCTestGroupExecObj();
  if (ctest)
    ctest->IsBeingLoadedByTestTool();
}

//------------------------------------------------------------------------------
UNO_CTestGroup::~UNO_CTestGroup()
{
}
