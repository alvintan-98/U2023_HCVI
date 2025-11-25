////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  FlowNodeTest.cpp
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation, rajanee_UTL_118654
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <dlfcn.h>
#include <unistd.h>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <UTL_UTest.h>
#include <UTL_MidData.h>
#include <Unison.h>

using namespace std;

// TESTINT IMPLEMENTATION ******************************************************
const char* Port1[] = 
{
   "MyFlowNode2",
   "MyFlowNode1"
};

const char* Port2[] = 
{
   "MyFlowNode3",
   "MyFlowNode4"
};

struct FLOW_NODE_NAME
{
      const char*  s_name;
      const char*  i_name;
      const char*  major_str;
      int          major;
      int          n_port;
      double       exec;
      const char** port;
      bool         test;
      bool         sflow;
      bool         bin;
};

FLOW_NODE_NAME FNinfo[] =
{
   { "MyFlowNode0", "MyFlowNode0_0", "1e+06", 1000000, 2, 0, Port1, true, false, false },
   { "MyFlowNode1", "MyFlowNode1_0", "2e+06", 2000000, 2, 0, Port2, true, false, false },
   { "MyFlowNode2", "MyFlowNode2_0", "Bin", -1, 0, 0, 0, false, false, true },
   { "MyFlowNode3", "MyFlowNode3_0", "Bin", -1, 0, 0, 0, false, false, true },
   { "MyFlowNode4", "MyFlowNode4_0", "Bin", -1, 0, 0, 0, false, false, true }
};

struct WALK_FLOW_INFO
{
      const char* f_name;
      const char* o_name;
      bool        test;
      bool        sflow;
      bool        bin;
};

WALK_FLOW_INFO WFinfo[] =
{
   { "MyFlowNode0", "MyFlowNode0", true, false, false },
   { "MyFlowNode2", "MyBin", false, false, true },
   { "MyFlowNode1", "MyFlowNode1", true, false, false },
   { "MyFlowNode3", "Pass_High_Speed", false, false, true },
   { "MyFlowNode4", "Fail_High_Speed", false, false, true },
   { "MyFlowNode0", "MyFlowNode0", true, false, false },
   { "MyFlowNode2", "MyBin", false, false, true },
   { "MyFlowNode1", "MyFlowNode1", true, false, false },
   { "MyFlowNode3", "Pass_High_Speed", false, false, true },
   { "MyFlowNode4", "Fail_High_Speed", false, false, true },
};
   
TEST(InstallTable)
{
  CHECK(UTL_MidData::InstallTableIntoSharedMemory());
}
EVO_Flow * ev_mf = NULL;
TEST(CreateEVO_FlowNode)
{
   ev_mf = new(BASE_SHMINFO) EVO_Flow("MyMainflow");
   EVO_SubFlow* sf = new(BASE_SHMINFO) EVO_SubFlow( "MySubFlow" );
   EVO_SubFlow* sf2 = new(BASE_SHMINFO) EVO_SubFlow( "MySubFlow2" );

   ev_mf->PutEntryPoint( sf, EVOF_ON_START );
   ev_mf->PutEntryPoint( sf2, EVOF_ON_LOAD );

   EVO_FlowNodeArray fn_array( BASE_SHMINFO, 1 );
   for( int ii = 0; ii < 5; ii++ )
   {
      if (ii > 1)
         fn_array[ii] = new(BASE_SHMINFO) EVO_FlowNode( FNinfo[ii].s_name );
      else
         fn_array[ii] = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, FNinfo[ii].s_name);
      
      sf->PutFlowNode( fn_array[ii].dref() );
      CHECK_EQUAL( fn_array[ii]->GetSubFlowParent(), sf );
   }
   sf->SetStartState( 0 );

   for( int ii = 5; ii < 10; ii++ )
   {
      fn_array[ii] = new(BASE_SHMINFO) EVO_FlowNode( NULL, (EVO_SharedFlowNode*)TR_FindSymbol( FNinfo[ii-5].s_name ));

      sf2->PutFlowNode( fn_array[ii].dref() );
      CHECK_EQUAL( fn_array[ii]->GetSubFlowParent(), sf2 );
   }
   sf2->SetStartState( 0 );

   fn_array[0]->CreateTestGroup(0);
   CHECK_EQUAL( FNinfo[0].s_name, fn_array[0]->GetExecuteObj()->GetDisplayName() );

   fn_array[1]->CreateTestGroup(0);
   CHECK_EQUAL( FNinfo[1].s_name, fn_array[1]->GetExecuteObj()->GetDisplayName() );
   
   EVO_Bin* fb1 = new(BASE_SHMINFO) EVO_Bin( "MyBin" );
   fb1->SetBinType( EVB_FAIL );
   fb1->PutSoftBinNumber( 1 );
   fn_array[2]->PutExecuteObj( fb1 );
   CHECK_EQUAL( fn_array[2]->GetExecuteObjName(), "MyBin" );

   EVO_Bin* fb2 = new(BASE_SHARED_SHMINFO) EVO_Bin( "Pass_High_Speed" );
   fb2->SetBinType( EVB_PASS );
   fb2->PutSoftBinNumber( 2 );
   fn_array[3]->PutExecuteObj( fb2 );
   CHECK_EQUAL( fn_array[3]->GetExecuteObjName(), "Pass_High_Speed" );

   EVO_Bin* fb3 = new(BASE_SHARED_SHMINFO) EVO_Bin( "Fail_High_Speed" );
   fb3->SetBinType( EVB_FAIL );
   fb3->PutSoftBinNumber( 3 );
   fn_array[4]->PutExecuteObj( fb3 );
   CHECK_EQUAL( fn_array[4]->GetExecuteObjName(), "Fail_High_Speed" );

   fn_array[2]->SetTestID( "\'Bin\'" );
   CHECK_EQUAL( fn_array[2]->GetTestIDExpr()->GetValue(NATURAL_FORMAT), "Bin" );
   fn_array[3]->SetTestID( "\'Bin\'" );
   CHECK_EQUAL( fn_array[3]->GetTestIDExpr()->GetValue(NATURAL_FORMAT), "Bin" );
   fn_array[4]->SetTestID( "\'Bin\'" );
   CHECK_EQUAL( fn_array[4]->GetTestIDExpr()->GetValue(NATURAL_FORMAT), "Bin" );

   fn_array[0]->SetPortNumber( 1 );
   fn_array[1]->SetPortNumber( 1 );

   fn_array[0]->PutNode( 0, fn_array[2]->GetState() );
   fn_array[0]->PutNode( 1, fn_array[1]->GetState() );
   
   fn_array[1]->PutNode( 0, fn_array[3]->GetState() );
   fn_array[1]->PutNode( 1, fn_array[4]->GetState() );
}

TEST(FlowNode)
{
   for( int ii = 0; ii < 5; ++ii )
   {
      StringS name( FNinfo[ii].s_name );
      FlowNode fn( name );
      CHECK( fn.Valid() );

      CHECK_EQUAL( FNinfo[ii].major_str, fn.GetMajorIdString() );
      CHECK_EQUAL( FNinfo[ii].major, fn.GetMajorId() );

      if( FNinfo[ii].major > -1 )
      {
         fn.SetMajorId( 2 );
         CHECK_EQUAL( "2", fn.GetMajorIdString() );
         CHECK_EQUAL( 2, fn.GetMajorId() );
         fn.SetMajorId( FNinfo[ii].major );
      }

      CHECK_EQUAL( -1, fn.GetPortSelection() );

      int num = fn.GetNumberOfPorts();
      CHECK_EQUAL( FNinfo[ii].n_port, num );
      for( int jj = 0; jj < num; ++jj )
      {
         FlowNode fnn = fn.GetPortConnection( jj );
         CHECK( fnn.Valid() );
         CHECK_EQUAL( FNinfo[ii].port[jj], fnn.GetName() );
      }

      CHECK_EQUAL( FNinfo[ii].exec, fn.GetExecuteTime() );

      UTL::TestGroup tt = fn.GetTest();
      CHECK_EQUAL( FNinfo[ii].test, tt.Valid() );

      SubFlow ss = fn.GetSubFlow();
      CHECK_EQUAL( FNinfo[ii].sflow, ss.Valid() );

      Bin bb = fn.GetBin();
      CHECK_EQUAL( FNinfo[ii].bin, bb.Valid() );
   }
}

TEST(SubFlow)
{
   StringS name( "MySubFlow" );
   SubFlow sf( name );
   CHECK( sf.Valid() );

   int num = sf.GetNumberOfFlowNodes();
   CHECK_EQUAL( 5, num );
   for( int ii = 0; ii < num; ++ii )
      CHECK_EQUAL( FNinfo[ii].s_name, sf.GetFlowNode(ii).GetName() );
   CHECK_EQUAL( FNinfo[0].s_name, sf.GetStartFlowNode().GetName() );


   StringS name2( "MySubFlow2" );
   SubFlow sf2( name2 );
   CHECK( sf2.Valid() );

   int num2 = sf2.GetNumberOfFlowNodes();
   CHECK_EQUAL( 5, num2 );
   for( int ii = 0; ii < num2; ++ii )
      CHECK_EQUAL( FNinfo[ii].s_name, sf2.GetFlowNode(ii).GetName() );
   CHECK_EQUAL( FNinfo[0].s_name, sf2.GetStartFlowNode().GetName() );

   CHECK_CLOSE( 0, sf.GetExecuteTime(), 0.0001 );

   {
       EVO_SubFlow* ev_sf = (EVO_SubFlow*)TR_FindSymbol( "MySubFlow__0" );
       ev_FlowTimers* timer = ev_sf->GetSubFlowTimer();
       Expr *expr = timer->GetLastExecTimeExpr();
       expr->Jam(100);

       CHECK_CLOSE( 100, sf.GetExecuteTime(), 0.0001 );

       expr->UnJam();
   }
}

void MyCallback1()
{
   static int ii = 0;
   FlowNode node = RunTime.GetActiveFlowNode();
   if( node.Valid() )
   {
      if( strcmp( WFinfo[ii].f_name, node.GetName() ) != 0 )
         cout << "Error in the walk" << endl;

      TestGroup tt = node.GetTest();
      if( WFinfo[ii].test != tt.Valid() )
         cout << "Error: Test should be " << WFinfo[ii].test << endl;

      if( tt.Valid() )
         if( strcmp( WFinfo[ii].o_name, tt.GetName() ) != 0 )
            cout << "Error execute object isn't " << WFinfo[ii].o_name 
                 << ", it should be " << tt.GetName() << endl;

      SubFlow ss = node.GetSubFlow();
      if( WFinfo[ii].sflow != ss.Valid() )
         cout << "Error: Subflow should be " << WFinfo[ii].sflow << endl;

      if( ss.Valid() )
         if( strcmp( WFinfo[ii].o_name, ss.GetName() ) != 0 )
            cout << "Error execute object isn't " << WFinfo[ii].o_name 
                 << ", it should be " << ss.GetName() << endl;


      Bin bb = node.GetBin();
      if( WFinfo[ii].bin != bb.Valid() )
         cout << "Error: Bin should be " << WFinfo[ii].bin << endl;

      if( bb.Valid() )
         if( strcmp( WFinfo[ii].o_name, bb.GetName() ) != 0 )
            cout << "Error execute object isn't " << WFinfo[ii].o_name 
                 << ", it should be " << bb.GetName() << endl;
   }
   else
      cout << "no active node" << endl;
   ++ii;
}

TEST(Flow)
{
   Flow mf( "MyMainflow" );
   CHECK( mf.Valid() );
   SubFlow sf = mf.GetSubFlow( FLOW_ON_START );
   CHECK( sf.Valid() );
   CHECK_EQUAL( "MySubFlow", sf.GetName() );
   CHECK_EQUAL( 5, sf.GetNumberOfFlowNodes() );
   
   SubFlow sf2 = mf.GetSubFlow( FLOW_ON_LOAD );
   CHECK( sf2.Valid() );
   CHECK_EQUAL( "MySubFlow2", sf2.GetName() );
   CHECK_EQUAL( 5, sf2.GetNumberOfFlowNodes() );

   CHECK_EQUAL( 0, mf.GetExecuteTime() );

   mf.WalkFlow( MyCallback1 );

// this would give an error from Flow.cpp
//   mf.WalkFlow( NULL );

   mf.SetSubFlow( FLOW_USER_1, sf );
   CHECK_EQUAL(sf, mf.GetSubFlow(FLOW_USER_1) );
   CHECK_EQUAL(mf.GetSubFlow(FLOW_USER_1).Valid(), true );
   mf.SetSubFlow( FLOW_USER_1, SubFlow() );
   CHECK_EQUAL(mf.GetSubFlow(FLOW_USER_1).Valid(), false );
   mf.SetSubFlow( FLOW_USER_1, sf );
   CHECK_EQUAL(mf.GetSubFlow(FLOW_USER_1).Valid(), true );
}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "MyFlowNode0";
    const StringS s1(name);
    FlowNode o1;
    FlowNode o2(name);
    FlowNode o3(s1);
    Object obj("MyFlowNode0__0"); // EVO_FlowNode name should be used because Object always
                                  // returns TestGroup when EVO_SharedFlowNode name is given
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    FlowNode o4(FlowNode::Find(name));
    FlowNode o5(FlowNode::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    FlowNode o6(UTL_VOID);
    CHECK(!o6.Valid());
}

// Bin Execute tested here as it needs an active flow
TEST(BinExecute)
{
   EV_CURTP->SetActiveNewFlow(ev_mf);
   Bin bin( "MyBin" );
   IntM count1 = bin.GetBinCount();
   EV_RUNMODE mode = EV_CURTP->GetRunMode();
   EV_CURTP->SetRunMode(EV_TP_TEST);
   try
   {
      bin.Execute(UTL::LoadedSites);
   }
   catch(...)
   {
      CHECK(false);
   }
   EV_CURTP->SetRunMode(mode);
   IntM count2 = bin.GetBinCount();
   CHECK_EQUAL(count2, count1+1);
   EV_CURTP->UnSetActiveFlow(ev_mf);
}

// *****************************************************************************

#include "expr/unit_test/getUNSOFile.h"
bool LoadUnso() // should be in PreSetup()
{
    bool status = true;
    const char* sourceFile = getUnso();

    if (access(sourceFile, F_OK) == 0) {
        void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL) {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                 << dlerror() << endl;
            status = false;
        }
    }
    else {
        cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
        status = false;
    }

    if (status)
        status = UTL_MidData::InstallTableIntoSharedMemory();

    return status;
}

LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("spec.uno", LoadUnso);
