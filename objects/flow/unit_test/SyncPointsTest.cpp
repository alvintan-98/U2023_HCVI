//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: SyncPointsTest.cpp
// Created: May 17, 2013
// Description:
//
#include <unit_test/LtxSutMacros.h>
#include <UTL_BaseMid.h>
#include <object_load.hxx>
#include <UTL_UTest.h>

#include <iostream>
#include <stdio.h>

#include <dlfcn.h>



bool CheckArraysAreEqual(const Int2dArray &arr1, const Int2dArray &arr2)
{
  int arr1Size = arr1.LargestDefined() + 1;
  int arr2Size = arr2.LargestDefined() + 1;
  if (arr1Size != arr2Size)
    return false;

  for (int i = 0; i < arr1Size; i++) {
    if (arr1.IsNull(i) && !arr2.IsNull(i)) {
      // ok so long as arr2[i] has no elements
      if (arr2[i].LargestDefined() >= 0)
        return false;
    }
    if (!arr1.IsNull(i) && arr2.IsNull(i)) {
      if (arr1[i].LargestDefined() >= 0)
        return false;
    }
    if (!arr1.IsNull(i) && !arr2.IsNull(i)) {
      const IntArray &arr3 = arr1[i];
      const IntArray &arr4 = arr2[i];
      if (arr3 != arr4)
        return false;
    }
  }

  return true;
}


TEST(SimpleSyncPointsTest)
{
  // This test puts 2 sync points into simple 9 node flow, makes sure that sll the
  // sync point related tables are correct, and that the execution flow is correct.
  // Then it save out the flow, reads it back in (this ascii now has the sync point
  // settings in it already) and again makes sure all the tables are correct.
  EVO_FlowNode *Node5 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node5", EV_UTEST);
  CHECK(Node5);
  Node5->SetSyncPoint(TRUE);
  EVO_FlowNode *Node7 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node7", EV_UTEST);
  CHECK(Node7);
  Node7->SetSyncPoint(TRUE);

  EVO_SharedSubFlow *sharedSubFlow = (EVO_SharedSubFlow *)TR_FindSymbol("SubFlowForSyncTest",EV_SHARED_SUBFLOW);
  CHECK(sharedSubFlow);
  EVO_SubFlow *subFlow = sharedSubFlow->GetSubFlow(0);
  CHECK(subFlow);

  UTL_DirectedGraph expectedConnections;
  expectedConnections.AddEdge(0, 1);
  expectedConnections.AddEdge(1, 2);
  expectedConnections.AddEdge(1, 3);
  expectedConnections.AddEdge(1, 4);
  expectedConnections.AddEdge(2, 5);
  expectedConnections.AddEdge(3, 5);
  expectedConnections.AddEdge(4, 6);
  expectedConnections.AddEdge(5, 7);
  expectedConnections.AddEdge(6, 7);
  expectedConnections.AddEdge(7, 8);

  // call this so expectedConnections sizes itself up to 9 which it will do
  // when it is iterating the connections - this will have been called on the
  // subflow's connections when the sync points were added so if I don't do this then
  // the two tables will not be ==
  expectedConnections.HasPathTo(5, 5);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  Int2dArray expectedSyncConn(BASE_SHMINFO);
  expectedSyncConn[5][0] = 0;
  expectedSyncConn[5][1] = 0;
  expectedSyncConn[5][2] = 0;
  expectedSyncConn[5][3] = 0;
  expectedSyncConn[5][4] = 0;
  expectedSyncConn[5][5] = 0;
  expectedSyncConn[5][6] = 0;
  expectedSyncConn[5][7] = 1;
  expectedSyncConn[5][8] = 0;

  CHECK(CheckArraysAreEqual(expectedSyncConn,sharedSubFlow->GetSyncPointConnections()));

  IntArray expectedSyncNodes(BASE_SHMINFO);
  expectedSyncNodes[0] = 5;
  expectedSyncNodes[1] = 7;
  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes());

  //PrintSyncTables(sharedSubFlow, 9);

  subFlow->Execute();

  // I am pushing the nodes onto this stack in EVO_SubFlow::Execute__vtl when running
  // unit tests so that I can use it here to test that the execution order is correct
  //  Note that it is in reverse exec order, i.e. the bottom of the stack is the first
  //  node exec'd and the top is the last node.
  extern EV_FlowBranchStack dianas_branch_stack;

  EV_FlowBranchStack expectedBranchStack;
  ev_SiteInfo allSites(1, false);  // false means not a cacaded site info
  allSites.AddSite(2);
  allSites.AddSite(3);
  allSites.AddSite(4);
  ev_SiteInfo siteOne(1, false);
  ev_SiteInfo siteTwo(2);
  ev_SiteInfo siteOneAndTwo(1, false);
  siteOneAndTwo.AddSite(2);
  ev_SiteInfo siteThreeAndFour(3, false);
  siteThreeAndFour.AddSite(4);
  expectedBranchStack.Push(0, allSites);
  expectedBranchStack.Push(1, allSites);
  expectedBranchStack.Push(2, siteOne);
  expectedBranchStack.Push(3, siteTwo);
  expectedBranchStack.Push(4, siteThreeAndFour);
  expectedBranchStack.Push(6, siteThreeAndFour);
  expectedBranchStack.Push(5, siteOneAndTwo);
  expectedBranchStack.Push(7, allSites);
  expectedBranchStack.Push(8, allSites);

  while (!dianas_branch_stack.Empty()  &&  !expectedBranchStack.Empty()) {
    int state;
    int expectedState;
    ev_SiteInfo sites;
    ev_SiteInfo expectedSites;

    dianas_branch_stack.Pop(state, sites);
    expectedBranchStack.Pop(expectedState, expectedSites);
    CHECK_EQUAL(expectedState, state);

    // The sites in execution branch stack are the TestProg's enabled sites.
    // For some reason, that has the site setting duplicated across all the bits,
    // i.e. if sites 1 and 2 are set, I would expect to have 0x00000003 in the site
    // info bit field, but instead have 0x00003333.  I don't understand this but it
    // means I cannot do a simple == check on the site info. So do the check one site
    // at a time.
    for (int s = 1; s <= 4; s++)
      CHECK(expectedSites.IsSiteSet(s) == sites.IsSiteSet(s));
  }
  CHECK(dianas_branch_stack.Empty()  &&  expectedBranchStack.Empty());

  //printf("\n\nconnections before save:\n");
  //sharedSubFlow->GetFlowNodeConnections().DebugDump();
  //printf("\n\n");

  ObjectProcess::StandAloneSaving("SavedSubFlowForSyncTest.uno", subFlow->GetSharedSubFlow(), true);

  // Now destroy the subflow so we can load in the file we just wrote
  sharedSubFlow->DestroySubFlow();
  UTLoadEvoFile("SavedSubFlowForSyncTest.uno");
    
  sharedSubFlow = (EVO_SharedSubFlow *)TR_FindSymbol("SubFlowForSyncTest",EV_SHARED_SUBFLOW);

  //printf("\n\nconnections after load:\n");
  //sharedSubFlow->GetFlowNodeConnections().DebugDump();
  //printf("\n\n");

  // Make sure the sync points were loaded in properly
  Node5 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node5", EV_UTEST);
  CHECK(Node5);
  CHECK(Node5->IsSyncPoint());

  Node7 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node7", EV_UTEST);
  CHECK(Node7);
  CHECK(Node7->IsSyncPoint());

  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());
  CHECK(CheckArraysAreEqual(expectedSyncConn,sharedSubFlow->GetSyncPointConnections()));
  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes());

}


TEST(SyncPointTables)
{
  // This test makes various modifications to the subflow and makes sure all the sync
  // point related tables are updated properly.
  EVO_SharedSubFlow *sharedSubFlow = (EVO_SharedSubFlow *)TR_FindSymbol("SubFlowForSyncTest",EV_SHARED_SUBFLOW);
  CHECK(sharedSubFlow);

  // Delete Node7 (it's a sync node) and make sure all the tables are correct
  sharedSubFlow->DeleteSharedFlowNode(7);

  UTL_DirectedGraph expectedConnections;
  expectedConnections.AddEdge(0, 1);
  expectedConnections.AddEdge(1, 2);
  expectedConnections.AddEdge(1, 3);
  expectedConnections.AddEdge(1, 4);
  expectedConnections.AddEdge(2, 5);
  expectedConnections.AddEdge(3, 5);
  expectedConnections.AddEdge(4, 6);
  expectedConnections.AddEdge(5, 7);
  expectedConnections.AddEdge(6, 7);
  expectedConnections.AddEdge(7, 8);

  // call this so expectedConnections sizes itself up to 9 which it will do
  // when it is iterating the connections - this will have been called on the
  // subflow's connections when the sync points were added so if I don't do this then
  // the two tables will not be ==
  expectedConnections.HasPathTo(5, 5);

  // now remove the connections that are no longer there
  expectedConnections.RemoveNodeConnections(7);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  // the connections table is cleared and rebuilt and since there are no connections
  // between sync points now, it will be empty
  Int2dArray expectedSyncConn(BASE_SHMINFO);
  CHECK(CheckArraysAreEqual(expectedSyncConn,sharedSubFlow->GetSyncPointConnections()));

  // and Node5 is the only sync node now
  IntArray expectedSyncNodes(BASE_SHMINFO);
  expectedSyncNodes[0] = 5;
  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes());

  // Now destroy the subflow and load it back in so 
  // Node7 will be back and be a sync point
  sharedSubFlow->DestroySubFlow();
  UTLoadEvoFile("SavedSubFlowForSyncTest.uno");

  // Now remove the arc between node 5 and 7 and make sure the sync connections were
  // updated 
  EVO_FlowNode *Node5 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node5", EV_UTEST);
  CHECK(Node5);
  Node5->CutNode(0); // 0 is the port number 

  sharedSubFlow = (EVO_SharedSubFlow *)TR_FindSymbol("SubFlowForSyncTest",EV_SHARED_SUBFLOW);
  CHECK(sharedSubFlow);

  expectedConnections.AddEdge(6, 7);
  expectedConnections.AddEdge(7, 8);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  CHECK(CheckArraysAreEqual(expectedSyncConn,sharedSubFlow->GetSyncPointConnections()));

  expectedSyncNodes[1] = 7;  // still a sync node, 
  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes());


  // Add a node and connect 5 to it and it to 7, this means we have a connection
  // between 5 and 7 again
  EVO_FlowNode *newNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "NewTestNode");
  sharedSubFlow->GetFirstSubFlow()->PutFlowNode(newNode);

  // I'm expecting this to be 9, make sure
  int newState = newNode->GetState();
  CHECK_EQUAL(9, newState);

  Node5->PutNode(0, 9);
  newNode->PutNode(0, 7);

  // check the tables
  expectedSyncConn[5][0] = 0;
  expectedSyncConn[5][1] = 0;
  expectedSyncConn[5][2] = 0;
  expectedSyncConn[5][3] = 0;
  expectedSyncConn[5][4] = 0;
  expectedSyncConn[5][5] = 0;
  expectedSyncConn[5][6] = 0;
  expectedSyncConn[5][7] = 1;
  CHECK(CheckArraysAreEqual(expectedSyncConn,sharedSubFlow->GetSyncPointConnections()));

  expectedConnections.AddEdge(5, 9);
  expectedConnections.AddEdge(9, 7);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes()); // no change here


  // now remove the node and make sure the connection is gone
  sharedSubFlow->DeleteSharedFlowNode(9);

  Int2dArray expectedSyncConn2(BASE_SHMINFO); // empty again
  CHECK(CheckArraysAreEqual(expectedSyncConn2,sharedSubFlow->GetSyncPointConnections()));

  expectedConnections.RemoveNodeConnections(9);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes()); // no change here

  // Now add a connection that would cause a circular connection between the sync
  // point nodes and make sure it does not let me
  // First put back the connection between 5 and 7, then try to connect 7 to 5
  Node5->PutNode(0, 7);
  expectedConnections.AddEdge(5, 7);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  EVO_FlowNode *Node7 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node7", EV_UTEST);
  Node7->PutNode(1, 5);

  // there should be no change in this if the connection was refused
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  // Now try to connect Node7 to Node3 - this would also introduce a circular
  // connection to Node5 and should also be refused
  EVO_FlowNode *Node3 = (EVO_FlowNode*)TR_FindDisplaySymbol("Node3", EV_UTEST);
  Node7->PutNode(1, 3);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());


  // now add a sync node that would introduce a circular path
  // first turn off Node7 as a sync point, then connect it to Node4, which will
  // create a circular path back to Node7
  Node7->SetSyncPoint(FALSE);
  Node7->PutNode(1, 4);
  expectedConnections.AddEdge(7, 4);
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());

  // now it should not let me make Node7 a sync point
  Node7->SetSyncPoint(TRUE);
  CHECK(!Node7->IsSyncPoint());

  //  PrintSyncTables(sharedSubFlow, 8);
  /*
  // Here I just have three nodes, and all of them are sync nodes, and they all have
  // a circular connection to each other.  So at load time, when it saw the
  // connection that creates the circularity, it should have turned them all off as
  // sync points.
  // I got an error message at load time (it is in the .err file
  // Make sure they are still connected but none of them are sync nodes now.
  EVO_FlowNode *NewNodeA = (EVO_FlowNode*)TR_FindDisplaySymbol("NewNodeA", EV_UTEST);
  EVO_FlowNode *NewNodeB = (EVO_FlowNode*)TR_FindDisplaySymbol("NewNodeB", EV_UTEST);
  EVO_FlowNode *NewNodeC = (EVO_FlowNode*)TR_FindDisplaySymbol("NewNodeC", EV_UTEST);
  EVO_FlowNode *NewNodeD = (EVO_FlowNode*)TR_FindDisplaySymbol("NewNodeD", EV_UTEST);

  CHECK(NewNodeA);
  CHECK(NewNodeB);
  CHECK(NewNodeC);
  CHECK(NewNodeD);

  CHECK(!NewNodeA->IsSyncPoint());
  CHECK(!NewNodeB->IsSyncPoint());
  CHECK(!NewNodeC->IsSyncPoint());
  CHECK(!NewNodeD->IsSyncPoint());

  sharedSubFlow = (EVO_SharedSubFlow *)TR_FindSymbol("NewSubFlowForSyncTest",EV_SHARED_SUBFLOW);
  CHECK(sharedSubFlow);

  UTL_DirectedGraph expectedConnections2;
  expectedConnections2.AddEdge(0, 1);
  expectedConnections2.AddEdge(1, 2);
  expectedConnections2.AddEdge(2, 3);
  expectedConnections2.AddEdge(3, 1);
  CHECK(expectedConnections2 == sharedSubFlow->GetFlowNodeConnections());
  */
}



TEST(GenerateReallyBigSyncPointsTest)
{
  // make node using SyncTestFunction as the exec obj
  EVO_FlowNode *syncTestNode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, "SyncTestNode");  
  syncTestNode->CreateTestGroup();
  UTL_UTest *utest = syncTestNode->GetTestGroupExecObj();
  UUT_Block *block = utest->AppendBlock();

  UTL_FuncDescriptor *syncFunc =
    (UTL_FuncDescriptor*)TR_FindSymbol("SyncTestFunction", EV_MID_FUNC_DESCRIPTOR);
  CHECK(syncFunc != NULL);
  block->PutExecObject(*syncFunc);

  // make all the nodes clones of syncTestNode
  const int numNodes = 40;
  EVO_FlowNode *nodes[numNodes];
  EVO_SubFlow *fortyFlow = new(BASE_SHMINFO) EVO_SubFlow("FortyNodeSubFlow");
  for (int i = 0; i < numNodes; i++) {
    EVO_FlowNode *newNode = new(BASE_SHMINFO) EVO_FlowNode(*syncTestNode);
    nodes[i] = newNode;

    EV_String newName;
    newName.sprintf("%s%d", "NewNode", i);
    newNode->Rename(newName.getString());

    fortyFlow->PutFlowNode(newNode);
  }


  // get the x,y positions
  FILE *xdotFile = fopen("FlowNodeGraph.xdot", "r");
  CHECK(xdotFile);
  char line2[256];
  while (fgets(line2, 256, xdotFile) != NULL) {
    // the lines I want look like:
    //   <tab><digits>[pos = "x,y",..... 
    // and the digits are the node number
    // these are first in the file for the node positions
    // I can stop looking as soon as I hit a line different from this
    char *nodeNumPos = NULL;
    int nodeNum = strtol(line2, &nodeNumPos, 10);
    char *bracketPos = strchr(line2, '[');
    char *arrowPos = strchr(line2, '>');
    //printf("nodeNumPos %s, bracketPos %s\n", nodeNumPos == NULL ? "is null" : "is not null",
    //           bracketPos == NULL ? "is null" : "is not null");
    //printf("nodeNumPos is %d\n", nodeNumPos == NULL ? -1 : nodeNumPos-line2);
    if (arrowPos != NULL)
      // this is an arc so we are done with all the node positions
      break;
    else if (nodeNumPos != NULL  &&  bracketPos != NULL && 
             (strncmp(bracketPos +1, "pos", 3) == 0 || strncmp(bracketPos +1, "sha", 3) == 0)){
      //printf("found node %d\n", nodeNum);
      char *quotePos = strchr(bracketPos, '"');
      if (quotePos != NULL) {
        char *commaPos = strchr(quotePos, ',');
        if (commaPos != NULL) {
          // with these node positions drawing is upside down in flow tool
          // so invert drawing by subtracting positions from 1000 
          int x = 1000 - strtol(quotePos+1, NULL, 10);
          int y = 1000 - strtol(commaPos+1, NULL, 10);
          //printf("node %d, x=%d,y=%d\n", nodeNum, x, y);
          nodes[nodeNum]->Move(x,y);
        }
      }

    }
  }

  ObjectProcess::StandAloneSaving("FortyNodeSubFlowNoConn.uno", fortyFlow->GetSharedSubFlow(), true);


  // keep track of the number of connections
  int numConnectionsTo[numNodes];
  int numConnectionsFrom[numNodes];
  for (int i = 0; i < numNodes; i++) {
    numConnectionsTo[i] = 0;
    numConnectionsFrom[i] = 0;
  }

  // Read in the connections and connect the flow nodes
  FILE *gvFile = fopen("FlowNodeGraph.gv", "r");
  CHECK(gvFile);

  //int startNode = -1;
  int stopNode = -1;
  char line[80];
  UTL_DirectedGraph expectedConnections;
  while (fgets(line, 80, gvFile) != NULL) {
    // connections are formatted as 
    //   from -> to, e.g. 3 -> 1
    char *dashPos = strchr(line, '-');
    char *arrowPos = strchr(line, '>');
    if (dashPos != NULL && arrowPos != NULL) {
      signed int from = strtol(line, NULL, 10);
      signed int to = strtol(dashPos + 2, NULL, 10);

      //printf("connecting node %d to %d\n", from, to);
      // the first arg is which port to connect from and we want a separate port for
      // each connection
	  
      nodes[from]->PutNode(numConnectionsFrom[from], to);
      numConnectionsTo[to]++;
      numConnectionsFrom[from]++;

      expectedConnections.AddEdge(from, to);
    }
    else {
      // if there is an equal sign, then we are looking for a node number followed by
      //   [shape=Msquare] or [shape=Mdiamond]
      // where the diamond is the start node and the square is the end node
      char *equalPos = strchr(line, '=');
      if (equalPos != NULL) {
        signed int nodeNum = strtol(line, NULL, 10);
        if (strncmp(equalPos+2, "dia", 3) == 0) {
          fortyFlow->SetStartState(nodeNum);
          //startNode = nodeNum;
          //printf("start node is %d\n", startNode);
        }
        else if (strncmp(equalPos+2, "squ", 3) == 0) {
          stopNode = nodeNum;
          //printf("stop node is %d\n", stopNode);
        }
      }
    }
  }

  // Make any node with multiple inputs a sync point
  // Change port expressions on nodes with multiple outputs to branch the sites
  IntArray expectedSyncNodes(BASE_SHMINFO);
  for (int i = 0; i < numNodes; i++) {
     if (numConnectionsTo[i] > 1  &&  i != stopNode) {
       //printf("node %d is a sync point\n", i);
       nodes[i]->SetSyncPoint(TRUE);
       expectedSyncNodes[expectedSyncNodes.LargestDefined() + 1] = i;
     }
     else if (numConnectionsFrom[i] > 1) {
       UTL_UTest *test = nodes[i]->GetTestGroupExecObj();
       UUT_Block *block = test-> GetBlock(0);
       Expr *p0 = test->AllocPort(0);
       Expr *p1 = test->AllocPort(1);
       if (numConnectionsFrom[i] == 2) {
         block->ChangeArgExpr("2", 0);
         p0->Change(".Block1.port0");
         p1->Change("TRUE");
       }
       else { // there must be three
         block->ChangeArgExpr("3", 0);
         p0->Change(".Block1.port0");
         p1->Change(".Block1.port1");
         Expr *p2 = test->AllocPort(2);
         p2->Change("TRUE");
       }
     }
  }

  // Sync nodes are 1,2,3,5,8,9,12,15 and 17
  Int2dArray expectedSyncConn(BASE_SHMINFO);
  expectedSyncConn[2][0] = 0;
  expectedSyncConn[2][1] = 1;
  expectedSyncConn[3][0] = 0;
  expectedSyncConn[3][1] = 1;
  expectedSyncConn[5][0] = 0;
  expectedSyncConn[5][1] = 1;
  expectedSyncConn[5][2] = 1;
  expectedSyncConn[8][0] = 0;
  expectedSyncConn[8][1] = 1;
  expectedSyncConn[8][2] = 1;
  expectedSyncConn[8][3] = 0;
  expectedSyncConn[8][4] = 0;
  expectedSyncConn[8][5] = 1;
  expectedSyncConn[9][0] = 0;
  expectedSyncConn[9][1] = 1;
  expectedSyncConn[9][2] = 1;
  expectedSyncConn[9][3] = 1;
  expectedSyncConn[9][4] = 0;
  expectedSyncConn[9][5] = 1;
  expectedSyncConn[17][0] = 0;
  expectedSyncConn[17][1] = 1;
  expectedSyncConn[17][2] = 1;
  expectedSyncConn[17][3] = 0;
  expectedSyncConn[17][4] = 0;
  expectedSyncConn[17][5] = 1;
  expectedSyncConn[17][6] = 0;
  expectedSyncConn[17][7] = 0;
  expectedSyncConn[17][8] = 0;
  expectedSyncConn[17][9] = 0;
  expectedSyncConn[17][10] = 0;
  expectedSyncConn[17][11] = 0;
  expectedSyncConn[17][12] = 1;

  // call this so expectedConnections sizes itself up to 40 which it will do
  // when it is iterating the connections - this will have been called on the
  // subflow's connections when the sync points were added so if I don't do this then
  // the two tables will not be ==
  expectedConnections.HasPathTo(5, 5);

  EVO_SharedSubFlow *sharedSubFlow = fortyFlow->GetSharedSubFlow();
  CHECK(expectedConnections == sharedSubFlow->GetFlowNodeConnections());
  CHECK(CheckArraysAreEqual(expectedSyncConn,sharedSubFlow->GetSyncPointConnections()));
  CHECK(expectedSyncNodes == sharedSubFlow->GetSyncPointNodes());


  // Save the flow to a file
  ObjectProcess::StandAloneSaving("FortyNodeSubFlowForSyncTest.uno", fortyFlow->GetSharedSubFlow(), true);

  //PrintSyncTables(fortyFlow->GetSharedSubFlow(), 39);
}


struct SiteList
{
  int sites[16];
  int numSites;
};

ev_SiteInfo* CreateSiteInfo(SiteList &list)
{
  ev_SiteInfo *sites = 
    new ev_SiteInfo(list.sites[0], false);  // false means not a cacaded site info

  for (int i = 1; i < list.numSites; i++)
    sites->AddSite(list.sites[i]);

  return sites;
}

TEST(RunReallyBigSyncPointsTest)
{
  EVO_SharedSubFlow *sharedFortyFlow = 
    (EVO_SharedSubFlow *)TR_FindSymbol("FortyNodeSubFlow",EV_SHARED_SUBFLOW);
  CHECK(sharedFortyFlow);

  EVO_SubFlow *fortyFlow = sharedFortyFlow->GetFirstSubFlow();

  fortyFlow->Execute();

  SiteList list1 = { {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16}, 16};
  SiteList list2 = { {1,4,7,10,13,16}, 6};
  SiteList list3 = { {2,5,8,11,14}, 5};
  SiteList list4 = { {3,6,9,12,15}, 5};
  SiteList list5 = { {2,3,7,11,12,16}, 6};
  SiteList list6 = { {1,2,3,4,5,6,7,8,9,10,11,12,13,15,16}, 15};
  SiteList list7 = { {7,16}, 2};
  SiteList list8 = { {5,14}, 2};
  SiteList list9 = { {1,10}, 2};
  SiteList list10 = { {8}, 1};
  SiteList list11 = { {14}, 1};
  SiteList list12 = { {16}, 1};
  SiteList list13 = { {1,8,9,10}, 4};

  ev_SiteInfo *AllSites = CreateSiteInfo(list1);
  ev_SiteInfo *Sites_1_4_7_10_13_16 = CreateSiteInfo(list2);
  ev_SiteInfo *Sites_2_5_8_11_14 = CreateSiteInfo(list3);
  ev_SiteInfo *Sites_3_6_9_12_15 = CreateSiteInfo(list4);
  ev_SiteInfo *Sites_2_3_7_11_12_16 = CreateSiteInfo(list5);
  ev_SiteInfo *AllBut14 = CreateSiteInfo(list6);
  ev_SiteInfo *Sites_7_16 = CreateSiteInfo(list7);
  ev_SiteInfo *Sites_5_14 = CreateSiteInfo(list8);
  ev_SiteInfo *Sites_1_10 = CreateSiteInfo(list9);
  ev_SiteInfo *Site8 = CreateSiteInfo(list10);
  ev_SiteInfo *Site14 = CreateSiteInfo(list11);
  ev_SiteInfo *Site16 = CreateSiteInfo(list12);
  ev_SiteInfo *Site_1_8_9_10 = CreateSiteInfo(list13);

  EV_FlowBranchStack expectedBranchStack;
  expectedBranchStack.Push(38, *AllSites);
  expectedBranchStack.Push(28, *Sites_1_4_7_10_13_16);
  expectedBranchStack.Push(32, *Sites_7_16);
  expectedBranchStack.Push(34, *Site16);
  expectedBranchStack.Push(26, *Site16);
  expectedBranchStack.Push(21, *Site16);
  expectedBranchStack.Push(14, *Sites_2_5_8_11_14);
  expectedBranchStack.Push(18, *Sites_5_14);
  expectedBranchStack.Push(22, *Site14);
  expectedBranchStack.Push(13, *Site8);
  expectedBranchStack.Push(11, *Sites_3_6_9_12_15);
  expectedBranchStack.Push(17, *Sites_1_10);
  expectedBranchStack.Push(8, *Sites_7_16);
  expectedBranchStack.Push(6, *Sites_7_16);
  expectedBranchStack.Push(5, *Site_1_8_9_10);
  expectedBranchStack.Push(2, *Sites_2_3_7_11_12_16);
  expectedBranchStack.Push(12, *Site14);
  expectedBranchStack.Push(0, *Site14);
  expectedBranchStack.Push(1, *AllBut14);
  expectedBranchStack.Push(0, *AllBut14);

  delete AllSites;
  delete Sites_1_4_7_10_13_16;
  delete Sites_2_5_8_11_14;
  delete Sites_3_6_9_12_15;
  delete Sites_2_3_7_11_12_16;
  delete AllBut14;
  delete Sites_7_16;
  delete Sites_5_14;
  delete Sites_1_10;
  delete Site8;
  delete Site14;
  delete Site16;
  delete Site_1_8_9_10;

  // I am pushing the nodes onto this stack in EVO_SubFlow::Execute__vtl when running
  // unit tests so that I can use it here to test that the execution order is correct
  //  Note that it is in reverse exec order, i.e. the bottom of the stack is the first
  //  node exec'd and the top is the last node.
  extern EV_FlowBranchStack dianas_branch_stack;

  while (!dianas_branch_stack.Empty()  &&  !expectedBranchStack.Empty()) {
    int state;
    int expectedState;
    ev_SiteInfo sites;
    ev_SiteInfo expectedSites;

    dianas_branch_stack.Pop(state, sites);
    expectedBranchStack.Pop(expectedState, expectedSites);
    CHECK_EQUAL(expectedState, state);

    // The sites in execution branch stack are the TestProg's enabled sites.
    // For some reason, that has the site setting duplicated across all the bits,
    // i.e. if sites 1 and 2 are set, I would expect to have 0x00000003 in the site
    // info bit field, but instead have 0x00003333.  I don't understand this but it
    // means I cannot do a simple == check on the site info. So do the check one site
    // at a time.
    for (int s = 1; s <= 4; s++)
      CHECK(expectedSites.IsSiteSet(s) == sites.IsSiteSet(s));
  }
  CHECK(dianas_branch_stack.Empty()  &&  expectedBranchStack.Empty());

}

TEST(Huge)
{
  // This is for SPR182359.
  // If this test fails there's an issue in topological sorting of sync nodes
  // in EVO_SharedSubFlow::RenumberSyncPointIds().
  UTLoadEvoFile("SyncPointHuge.uno");

  EVO_SharedSubFlow *shared = (EVO_SharedSubFlow *)TR_FindSymbol("HugeSubFlow",EV_SHARED_SUBFLOW);
  CHECK(shared);

  const IntArray& syncNodes = shared->GetSyncPointNodes();
  int numSyncNodes = syncNodes.LargestDefined() + 1;
  auto syncArr     = syncNodes.GetArray();
  std::vector<std::string> sorted(numSyncNodes);
  for (int idx = 0; idx < numSyncNodes; idx++)
  {
      int syncNode = syncArr[idx];
      EVO_SharedFlowNode* node =  shared->GetSharedFlowNode(syncNode);
      if (node)
          //sorted[node->GetSyncPointId()] = syncNode;
          sorted[node->GetSyncPointId()] = node->GetName();
  }

  /* check the flow node names instead of ids just in case ids get changed in later releases
  std::vector<int> expected = {
      748, 740, 44, 46, 52, 55, 58, 60, 64, 66, 69, 73, 76, 78, 80, 82, 84, 89, 91, 94, 97,
      100, 104, 106, 110, 112, 115, 117, 120, 123, 126, 131, 134, 137, 140, 143, 146, 149,
      154, 156, 158, 160, 197, 205, 208, 211, 213, 217, 219, 222, 226, 229, 231, 233, 235,
      237, 242, 244, 247, 250, 253, 257, 259, 261, 263, 265, 268, 270, 273, 276, 279, 285,
      287, 290, 293, 296, 299, 302, 307, 309, 311, 754, 738, 313 };
  */
  std::vector<std::string> expected = {
      "ip01_pgm_ickbd_hi_T_0_1",
      "ip01_pgm_ckbd_2_arrays_hi_T_0_1",
      "ip01_rdM1_arrayff_nom_T_1",
      "ip01_gox_stress_nom_T_0",
      "ip01_ce_hi_1_T_0",
      "ip01_meo_even_1w_ff_T_1",
      "ip01_rdM1_odd_arrayff_T_0",
      "ip01_ce_hi_03_T_1",
      "ip01_rdM1_even_arrayff_2_T_0",
      "ip01_pgm_diag_nom_T_0",
      "ip01_meo_array00_nom_2_T_0",
      "ip01_pgm_ckbd_lo_T_0",
      "ip01_rd_LP_ckbd_hi_T_0",
      "ip01_rdM0_ckbd_nom_T_1",
      "ip01_rdM1_ckbd_nom_T_1",
      "ip01_rdM0_ckbd_cg3p5v_nom_T_0",
      "ip01_icc_rd_hi_T_2",
      "ip01_rdM1_ckbd_nom_2_T_1",
      "ip01_sol_ox_stress_nom_T_0",
      "ip01_rdist_stress_nom_T_0",
      "ip01_endu_nom_T_0",
      "ip01_ce_hi_6_T_0",
      "ip01_rd_LP_ickbd_lo_T_0",
      "ip01_rdM0_ickbd_nom_T_2",
      "ip01_rdM0_ickbd_cg3p5v_nom_T_0",
      "ip01_cox_stress_nom_2_T_0",
      "ip01_rdM1_ickbd_nom_2_T_0",
      "ip01_sol_ox_stress_nom_2_T_0",
      "ip01_rdist_stress_nom_2_T_0",
      "ip01_endu_nom_2_T_0",
      "ip01_ce_hi_7_T_0",
      "ip01_nvr6_pgm_rd_ra_hi_T_0",
      "ip01_ce_x50_hi_T_0",
      "ip01_pgm_1st_rc00_nom_T_0",
      "ip01_ce_x50_hi_2_T_0",
      "ip01_pgm_1st_rc00_nom_2_T_0",
      "ip01_ce_hi_9_T_0",
      "ip01_pgm_ckbd_2_arrays_hi_T_0",
      "ip01_rd_LP_ckbd_nom_T_0",
      "ip01_rdM0_ckbd_nom_5_T_0",
      "ip01_rdM1_ckbd_nom_4_T_0",
      "ip01_nvr6_pgm_rd_s1id_hi_T_0",
      "ip02_rdM1_arrayff_nom_T_1",
      "ip02_ce_hi_2_T_0",
      "ip02_meo_even_1w_ff_T_1",
      "ip02_rdM1_odd_arrayff_T_0",
      "ip02_ce_hi_03_T_1",
      "ip02_rdM1_even_arrayff_2_T_0",
      "ip02_pgm_diag_nom_T_0",
      "ip02_meo_array00_nom_2_T_0",
      "ip02_pgm_ckbd_lo_T_0",
      "ip02_rd_LP_ckbd_hi_T_0",
      "ip02_rdM0_ckbd_nom_T_1",
      "ip02_rdM1_ckbd_nom_T_1",
      "ip02_rdM0_ckbd_cg3p5v_nom_T_0",
      "ip02_icc_rd_hi_T_2",
      "ip02_rdM1_ckbd_nom_2_T_1",
      "ip02_sol_ox_stress_nom_T_0",
      "ip02_rdist_stress_nom_T_0",
      "ip02_endu_nom_T_0",
      "ip02_ce_hi_6_T_0",
      "ip02_rd_LP_ickbd_lo_T_0",
      "ip02_rdM0_ickbd_nom_T_2",
      "ip02_rdM1_ickbd_nom_T_2",
      "ip02_rdM0_ickbd_cg3p5v_nom_T_0",
      "ip02_cox_stress_nom_2_T_0",
      "ip02_rdM1_ickbd_nom_2_T_0",
      "ip02_sol_ox_stress_nom_2_T_0",
      "ip02_rdist_stress_nom_2_T_0",
      "ip02_endu_nom_2_T_0",
      "ip02_ce_hi_7_T_0",
      "ip02_reset_nom_3_T_0",
      "ip02_ce_x50_hi_T_0",
      "ip02_pgm_1st_rc00_nom_T_0",
      "ip02_ce_x50_hi_2_T_0",
      "ip02_pgm_1st_rc00_nom_2_T_0",
      "ip02_ce_hi_9_T_0",
      "ip02_pgm_ckbd_2_arrays_hi_T_0",
      "ip02_rd_LP_ckbd_nom_T_0",
      "ip02_rdM0_ckbd_nom_5_T_0",
      "ip02_rdM1_ckbd_nom_4_T_0",
      "ip02_self_ttrimming_T_0_0_0",
      "ip01_pgm_ckbd_2_arrays_hi_T_0_0",
      "ip021_nvr6_pgm_rd_s1id_hi_T_0"
  };
  CHECK_EQUAL(expected.size(), sorted.size());
  bool same = (expected.size() == sorted.size());
  if (same)
      for (int idx = 0; idx < sorted.size(); ++idx)
      {
          if (expected[idx] != sorted[idx])
              same = false;
      }

  CHECK(same);
  if (!same)
  {
      cout << "sorted:" << endl;
      for (auto itr = sorted.begin(); itr != sorted.end(); ++itr)
          cout << "  " << *itr << endl;
  }
}


//-----------------------------------------------------------------------------
bool LoadMyUnso()
{
  // I need to set this so that my error checking in
  // EVO_SharedSubFlow::AddFlowNodeConnection thinks it is being called from
  // ObjectProcessor so that I can test the load time versions of the circularity
  // error 
  extern int ev_i_am_object_mgr;
  ev_i_am_object_mgr = 1;

  // load my .un.so
  const char *unso = "./libSyncPoints.un.so";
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

bool MyPostSetup()
{
  // now set it back
  extern int ev_i_am_object_mgr;
  ev_i_am_object_mgr = 0;

  return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("SyncPoints.uno", LoadMyUnso, MyPostSetup);
//LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("SavedSubFlowForSyncTest.uno", LoadMyUnso);
