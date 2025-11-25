//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: TestSpace.cxx
// Created: May 03, 1995
// Description:
//

#include <Plot.hxx>
//#include <Flow.hxx>
#include <object_load.hxx>

const char *EVP_DataGenStatus::
Print() const
{
    char buf[1000];
    sprintf(buf,"%08x [",StatusBits);
    if (IsBitSet(NoDataGenExpr))
	strcat(buf," NotDataGenExpr");
    if (IsBitSet(Writable))
	strcat(buf," Writable");
    strcat(buf," ]");

    return EV_Buffer::Submit(buf);
}

const char *EVP_TestSpaceStatus::
Print() const
{
    char buf[1000];
    sprintf(buf,"%08x [",StatusBits);
    if (IsBitSet(UseLastTestRtls))
	strcat(buf," UseLastTestRtls");
    if (IsBitSet(Executable))
	strcat(buf," Executable");
    if (IsBitSet(DimResize))
	strcat(buf," DimResize");
    if (IsBitSet(ExprChanged))
	strcat(buf," ExprChanged");
    strcat(buf," ]");

    return EV_Buffer::Submit(buf);
}

void EVO_TestSpaceExpr::
DebugDump(FILE *file, int indent)
{
    fprintf(file,"%sDataGen: %s\n", EV_NS(Indent(indent)),EV_NS(DataGen.Id()));
    fprintf(file,"%sStatus: %s\n",EV_NS(Indent(indent)),EV_NS(DataGenStatus.Print()));
}

EVO_TestSpace::
EVO_TestSpace(BaseSymbol *parent)
  : BaseSharedObject(),
    Parent(*parent),
    TestGroup(),
    TestMethods(BASE_SHARED_SHMINFO),
    TestSpaceExpr(BASE_SHARED_SHMINFO),
    Title(),
    TestSpaceStatus(EVP_TestSpaceStatus::UseLastTestRtls),
    DataHolder(parent),
    EntryMcl(EV_MclLStatus::KeepSequential),
    ExitMcl(EV_MclLStatus::KeepSequential), 
    NumTestSpaceExprs(0)
{
    TR_DEBUG3(PLOT, BIT_4, FALSE,
	      "ENTER EVO_TestSpace::EVO_TestSpace(parent = %08x), this = %08x,%s",
	      parent,this,Id());

    EV_ASSERT0(parent != NULL,"Can't have a NULL parent in TestSpace");
    EV_ASSERT1(parent->GetType() == EV_PLOT,
	       "Illegal parent type %s for TestSpace",
	       ev_GetTypeStr(parent->GetType()));

    (void)GetTestSpaceExprPtr(0);

    TR_DEBUG2(PLOT, BIT_4, FALSE,
	      "EXIT  EVO_TestSpace::EVO_TestSpace(), this = %08x, %s",
	      this,Id());
}

EVO_TestSpace::
EVO_TestSpace(const EVO_TestSpace &test_space, BaseSymbol *parent)
  : BaseSharedObject(),
    Parent(*parent),
    TestGroup(test_space.TestGroup),
    TestMethods(BASE_SHARED_SHMINFO),
    Title(test_space.Title, BASE_SHARED_SHMINFO),
    TestSpaceStatus(test_space.TestSpaceStatus), 
    NumTestSpaceExprs(test_space.NumTestSpaceExprs),
    TestSpaceExpr(test_space.TestSpaceExpr,parent,BASE_SHARED_SHMINFO),
    DataHolder(test_space.DataHolder, parent),
    EntryMcl(EV_MclLStatus::KeepSequential),
    ExitMcl(EV_MclLStatus::KeepSequential)
{
}

EVO_TestSpace::
~EVO_TestSpace()
{
    TR_DEBUG2(PLOT, BIT_4, FALSE, "ENTER EVO_TestSpace::~EVO_TestSpace(), this = %08x,%s",
	      this,Id());

    BaseSymbol *testgrp = TestGroup.dref();
    if (testgrp != NULL)
    {
	testgrp->DelAncestor(Parent.dref());
	//if (testgrp->GetName() == NULL)
	//    testgrp->Destruct();
    }

    int ii;
    for (ii = 0; ii <= TestMethods.LargestDefined(); ii++)
        if (!TestMethods[ii].IsNull()) delete TestMethods[ii].dref();

    for (ii = 0; ii < NumTestSpaceExprs; ii++)
    {
	delete TestSpaceExpr[ii].dref();
	TestSpaceExpr[ii].SetNull(); 
    }

    if ((char *)Title != NULL)
	Title.free();

    TR_DEBUG2(PLOT, BIT_4, FALSE, "EXIT  EVO_TestSpace::~EVO_TestSpace(), this = %08x, %s",
	      this,Id());
}

void EVO_TestSpace::
SetNumTestSpaceExprs()
{
    TR_DEBUG2(PLOT, BIT_4, FALSE,
	      "ENTER EVO_TestSpace::SetNumTestSpaceExprs(), this = %08x,%s",
	      this,Id());

    TestSpaceExpr.Compress();
    NumTestSpaceExprs = TestSpaceExpr.LargestDefined() + 1;
    TestSpaceStatus.SetBit(EVP_TestSpaceStatus::ExprChanged);

    TR_DEBUG2(PLOT, BIT_4, FALSE,
	      "EXIT  EVO_TestSpace::SetNumTestSpaceExprs(), this = %08x,%s",
	      this,Id());
}

void EVO_TestSpace::
SetCheckParam( int data_space, const EVO_Coord& coord, boolean set )
{
    EVO_DataSpace& ds = DataHolder.GetDataSpace( data_space );
    ds.SetParameterCheck( set ? 1 : 0, coord );
}

void EVO_TestSpace::
ClearCheckParam( const EVO_Coord& coord )
{
    int num_data_spaces = GetNumDataSpaces();
    for (int data_space = 0; data_space < num_data_spaces; data_space++)
    {
       SetCheckParam( data_space, coord, FALSE );
    }
}


EVO_TestSpaceExpr *EVO_TestSpace::
GetTestSpaceExprPtr(int which)
{

    tr_assert(which >= 0);

    EVO_TestSpaceExpr *rval = TestSpaceExpr[which].dref();
    if (rval == NULL)
    {
	rval = new(BASE_SHARED_SHMINFO) EVO_TestSpaceExpr(Parent.dref());
	tr_assert(rval != NULL);
	TestSpaceExpr[which] = *rval;
	SetNumTestSpaceExprs();
    }
    tr_assert(rval != NULL);
    return rval;
}

void EVO_TestSpace::
SetTestGroup(const BaseSymbol *testgrp)
{
    TR_DEBUG3(PLOT, BIT_4, FALSE,
	      "ENTER EVO_TestSpace::SetTestGroup(testgrp = %08x), this = %08x,%s",
	      testgrp,this,Id());

    EVO_FlowNode *tt = GetTestGroup();
    if (tt != NULL)
    {
	tt->DelAncestor(Parent.dref());
	TestGroup.SetNull(); 
    }
    if (testgrp != NULL)
    {
       EVO_FlowNode *testgrpNode = (EVO_FlowNode *)testgrp;
       if( !((testgrp->GetType() == EV_FLOWNODE &&
              (!GetTestGroup() || GetTest(testgrpNode))) ||
             (testgrp->GetType() == EV_NULL_SYMBOL &&
              (( EVO_NullSymbol* )testgrp)->GetOldType() == EV_FLOWNODE)))
       {
          EV_String err( "Expected Test group when setting TestSpace, " );
          err.concatSprintf( "%s, for %s object, %s.\nHowever, %s object, %s "
                             "is being given instead.\n",
                             EV_NS( GetTitle() ),
                             EV_NS( ev_GetTypeStr( Parent->GetType() )),
                             EV_NS( Parent->GetName() ),
                             EV_NS( ev_GetTypeStr( testgrp->GetType() )),
                             EV_NS( testgrp->GetDisplayName() ));

          if( ObjectProcess::instance() )
             err.concatSprintf( "\n"
                                "File: %s\n"
                                "Line: %d\n",
                                EV_NS( Parent->GetAioLoadFromFile() ),
                                Parent->GetEvaLineNumber() );

          tr_error_handler( EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                            __FILE__, __LINE__, err.getSafeString() );
          return;
       }
	TestGroup = *testgrp;
	tt        = testgrpNode;
	
	// D. Snitily, LTXsj20430: code had DelAncestor above but never added the
	// ancestor in the first place -- add it so the Parent gets notified if
	// the Test is deleted.
	tt->AddAncestor(Parent.dref());
    }
    TestSpaceStatus.ResetBit(EVP_TestSpaceStatus::UseLastTestRtls);
    TR_DEBUG2(PLOT, BIT_4, FALSE,
	      "EXIT  EVO_TestSpace::SetTestGroup(), this = %08x,%s",
	      this,Id());
}

ExprType &EVO_TestSpace::
GetDataGenType(int data_space)
{
    TR_DEBUG3(PLOT, BIT_4, FALSE,
	      "ENTER EVO_TestSpace::GetDataGenType(data_space = %d), "
	      "this = %08x,%s",
	      data_space,this,Id());

    TR_DEBUG2(PLOT, BIT_4, FALSE,
	      "EXIT  EVO_TestSpace::GetDataGenType(), this = %08x,%s",
	      this,Id());
    return GetDataGen(data_space).GetExprType();
}

void EVO_TestSpace::
DebugDump(FILE *file, int indent)
{
    fprintf(file,"%sTitle: \"%s\"\n",EV_NS(Indent(indent)),EV_NS((char *)Title));
    fprintf(file,"%sStatus: %s\n",EV_NS(Indent(indent)),EV_NS(TestSpaceStatus.Print()));
    if (TestGroup.dref() != NULL)
	fprintf(file,"%sTestGroup: %s\n",EV_NS(Indent(indent)),EV_NS(TestGroup.dref()->Id()));

    for (int ii = 0; ii < NumTestSpaceExprs; ii++)
    {
	fprintf(file,"%s\tResult[%d]:\n",EV_NS(Indent(indent)),ii);
	TestSpaceExpr[ii]->DebugDump(file,indent+3);
    }

    fprintf(file,"%sEntryMcl:\n",EV_NS(Indent(indent+1)));
    EntryMcl.DebugDump(file,indent+2);
    fprintf(file,"%sExitMcl:\n",EV_NS(Indent(indent+1)));
    ExitMcl.DebugDump(file,indent+2);

    DataHolder.DebugDump(file,indent+1);
}


