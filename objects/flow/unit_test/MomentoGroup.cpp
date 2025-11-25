//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MomentoGroup.cpp
// Created: Apr 10, 2013
// Description:
//
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <NewFlow.hxx>
#include <UTL_MidData.h>
#include <object_load.hxx>

#include <dlfcn.h>

using namespace std;


TEST(MomentoGroup)
{
  EVO_FlowNode *FirstTest = (EVO_FlowNode*)TR_FindDisplaySymbol("FirstTest", EV_UTEST);
  CHECK(FirstTest);
  EVO_FlowNode *SecondTest = (EVO_FlowNode*)TR_FindDisplaySymbol("SecondTest", EV_UTEST);
  CHECK(SecondTest);
  EVO_FlowNode *ThirdTest = (EVO_FlowNode*)TR_FindDisplaySymbol("ThirdTest_3", EV_UTEST);
  CHECK(ThirdTest);
  EVO_FlowNode *FlowNode_4 = (EVO_FlowNode*)TR_FindDisplaySymbol("FlowNode_4", EV_UTEST);
  CHECK(FlowNode_4);
  EVO_FlowNode *FlowNode_79 = (EVO_FlowNode*)TR_FindDisplaySymbol("FlowNode_79", EV_FLOWNODE);
  CHECK(FlowNode_79);
  EVO_FlowNode *FailBin = (EVO_FlowNode*)TR_FindSymbol("Fail_Node__0", EV_FLOWNODE);
  CHECK(FailBin);
  EVO_FlowNode *PassBin = (EVO_FlowNode*)TR_FindSymbol("Pass_Node__0", EV_FLOWNODE);
  CHECK(PassBin);

  EVO_SharedSubFlow *MySubFlow = (EVO_SharedSubFlow*)TR_FindSymbol("MySubFlow", EV_SHARED_SUBFLOW);
  CHECK(MySubFlow);
  int numSubFlowAnc = MySubFlow->NumAncestors();
  EVO_SharedFlowNode *MySharedSubFlowNode = NULL;
  for (int i = 0; i < numSubFlowAnc; i++) {
    BaseStatusObj *anc = MySubFlow->GetAncestor(i);
    if (anc->GetType() == EV_SHARED_FLOWNODE) {
      MySharedSubFlowNode = (EVO_SharedFlowNode*)anc;
      break;
    }
  }
  CHECK(MySharedSubFlowNode);
  EVO_FlowNode *MySubFlowNode = MySharedSubFlowNode->GetFirstFlowNode();


  EVO_SubFlow *newFlow = new(BASE_SHMINFO) EVO_SubFlow("NewSubFlow");
  CHECK(newFlow);

  UTL_MomentoGroup::FlowNodeVector nodes;
  nodes.push_back(FirstTest);
  nodes.push_back(SecondTest);
  nodes.push_back(ThirdTest);
  nodes.push_back(FlowNode_4);
  nodes.push_back(FlowNode_79);
  nodes.push_back(FailBin);
  nodes.push_back(PassBin);
  nodes.push_back(MySubFlowNode);

  UTL_MomentoGroup group;
  group.AddGroup(nodes,false);
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes = group.PasteGroup(newFlow);

  // Check exit expr on new SecondTest_0(its 0) 
  // and action expression on FlowNode_79_0, port 0 (its 'foo')
  EVO_FlowNode *SecondTest_0 = (EVO_FlowNode*)TR_FindDisplaySymbol("SecondTest_0", EV_UTEST);
  CHECK(SecondTest_0);
  const Expr *exitExpr = SecondTest_0->GetPortSelectExpr();
  CHECK(exitExpr);
const char *exprStr = exitExpr->GetString();
  CHECK(exprStr);
  CHECK_EQUAL(exprStr, "0");

  EVO_FlowNode *FlowNode_79_0 = (EVO_FlowNode*)TR_FindDisplaySymbol("FlowNode_79_0", EV_FLOWNODE);
  CHECK(FlowNode_79_0);
  const Expr *actionExpr = FlowNode_79_0->GetActionExpr(0);
  CHECK(actionExpr);
  exprStr = actionExpr->GetString();
  CHECK(exprStr);
  CHECK_EQUAL(exprStr, "'foo'");

  ObjectProcess::StandAloneSaving("MomentoCopy.uno", newFlow->GetSharedSubFlow(), true);

  // Compare with Gold file ignoring the first line
  int diffStat = system("diff -I Unison: MomentoCopyGold.uno MomentoCopy.uno");
  CHECK_EQUAL(0, diffStat);
}

TEST(CutCopyPasteStartNode)
{
  EVO_FlowNode *FirstTest = (EVO_FlowNode*)TR_FindDisplaySymbol("FirstTest", EV_UTEST);
  CHECK(FirstTest);
  EVO_FlowNode *SecondTest = (EVO_FlowNode*)TR_FindDisplaySymbol("SecondTest", EV_UTEST);
  CHECK(SecondTest);

  // verify that FirstTest is the start node
  EVO_SubFlow *subFlow = FirstTest->GetSubFlowParent();
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

  // put first two nodes in the momento group for a copy action
  UTL_MomentoGroup::FlowNodeVector nodes;
  nodes.push_back(FirstTest);
  nodes.push_back(SecondTest);

  UTL_MomentoGroup group;
  group.AddGroup(nodes,false);  // false means this is a copy

  // the group should know it has a start point in it
  CHECK(group.HasStartPoint());

  // the subflow should still have it start point set
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

  // paste the nodes and verify start point is still the original one
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes0 = group.PasteGroup(subFlow);
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

  // now do a cut of those nodes
  group.Clear();
  group.AddGroup(nodes,true);  // true means this is a cut

  // now delete the nodes as Cut would do
  subFlow->DeleteFlowNode(FirstTest);
  subFlow->DeleteFlowNode(SecondTest);

  // paste nodes back in the same flow and we should get back the start point
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes1 = group.PasteGroup(subFlow);

  // FirstTest is new, so look it up again
  FirstTest = (EVO_FlowNode*)TR_FindDisplaySymbol("FirstTest", EV_UTEST);
  CHECK(FirstTest);
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

  // Now paste them into the subflow again, the first paste should retain the start
  // node and this one should not change it
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes2 = group.PasteGroup(subFlow);
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

  // now paste the nodes into a new subflow and make sure the start node is not set
  EVO_SubFlow *newFlow = new(BASE_SHMINFO) EVO_SubFlow("AnotherNewSubFlow");
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes3 = group.PasteGroup(newFlow);
  CHECK(newFlow->GetStartState() < 0);

  // now cut and paste nodes that do not contain the start and make sure the start
  // node is still the same
  EVO_FlowNode *ThirdTest = (EVO_FlowNode*)TR_FindDisplaySymbol("ThirdTest_3", EV_UTEST);
  CHECK(ThirdTest);
  EVO_FlowNode *FourthTest = (EVO_FlowNode*)TR_FindDisplaySymbol("FlowNode_4", EV_UTEST);
  CHECK(FourthTest);
  UTL_MomentoGroup::FlowNodeVector nodes2;
  nodes2.push_back(ThirdTest);
  nodes2.push_back(FourthTest);

  group.Clear();
  group.AddGroup(nodes2,true);
  CHECK(!group.HasStartPoint());

  subFlow->DeleteFlowNode(ThirdTest);
  subFlow->DeleteFlowNode(FourthTest);
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes4 = group.PasteGroup(subFlow);
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

  // now copy the start point, make sure the start point is still the original, 
  // then delete the start node as if the user came and did that, then paste it and//
  // it should becode the start point again
  UTL_MomentoGroup::FlowNodeVector nodes3;
  nodes3.push_back(FirstTest);

  group.Clear();
  group.AddGroup(nodes3,false);
  CHECK(group.HasStartPoint());

  const UTL_MomentoGroup::FlowNodeVector &pastedNodes5 = group.PasteGroup(subFlow);
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());
  subFlow->DeleteFlowNode(FirstTest);
  CHECK(subFlow->GetStartState() < 0);  // subflow should have no start now

  // now it should be back
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes6 = group.PasteGroup(subFlow);
  // FirstTest is new, so look it up again
  FirstTest = (EVO_FlowNode*)TR_FindDisplaySymbol("FirstTest", EV_UTEST);
  CHECK(FirstTest);
  CHECK_EQUAL(FirstTest->GetState(), subFlow->GetStartState());

}

TEST(NullSubFlow)
{
  UTL_MomentoGroup group;
  const UTL_MomentoGroup::FlowNodeVector &pastedNodes = group.PasteGroup(NULL);

  // I should get back an empty list
  CHECK(pastedNodes.empty());
}

//-----------------------------------------------------------------------------
bool LoadMyUnso()
{
  // load my .un.so
  const char *unso = "./libTestFunc.un.so";
  bool dlstat = true;
  if (access(unso, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(unso, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso << ", F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat)
    return UTL_MidData::InstallTableIntoSharedMemory();

  return dlstat;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("MomentoGroup.uno", LoadMyUnso);
