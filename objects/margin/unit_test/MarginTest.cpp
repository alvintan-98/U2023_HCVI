////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "UTL_ShmooAlgorithm.h"
#include "UNO_Margin.h"
#include "object_load.hxx"

namespace {
  UNO_Margin *margin1 = 0;
  UNO_Margin *margin2 = 0;
}

//-----------------------------------------------------------------------------
TEST(AsciiSave)
{
  // remove the previous file
  unlink("save.uno");

  // save to a file
  ObjectProcess::StandAloneSaving("save.uno", margin1);

  // compare the saved file ignoring the first line
  CHECK(system("diff -I Unison: margin.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(Basic)
{
  CHECK_EQUAL("Comment string", margin1->GetComment());
  CHECK_EQUAL(2,                margin1->GetNumRows());

  const UNO_Shmoo *shmoo1 = margin1->GetShmoo(0); CHECK(shmoo1);
  CHECK_EQUAL("Shmoo1",         shmoo1->GetName());
  CHECK_EQUAL("TRUE",           margin1->GetEnable(0)->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("Axis1",          margin1->GetAxis(0)->GetName());
  CHECK_EQUAL(true,             margin1->GetRowEnable(0));
  CHECK_EQUAL(1,                margin1->GetRowId(0));

  const UNO_Shmoo *shmoo2 = margin1->GetShmoo(1); CHECK(shmoo2);
  CHECK_EQUAL("Shmoo2",         shmoo2->GetName());
  CHECK_EQUAL("FALSE",          margin1->GetEnable(1)->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("Axis3",          margin1->GetAxis(1)->GetName());
  CHECK_EQUAL(false,            margin1->GetRowEnable(1));
  CHECK_EQUAL(2,                margin1->GetRowId(1));

  CHECK_EQUAL(false,            margin1->GetHalt());

  CHECK_EQUAL(false,            shmoo1->ByCharTool());
  CHECK_EQUAL(false,            shmoo2->ByCharTool());
  margin1->SetByCharTool(true);
  CHECK_EQUAL(true,             shmoo1->ByCharTool());
  CHECK_EQUAL(true,             shmoo2->ByCharTool());

  EVO_Axis *axis = static_cast<EVO_Axis *>(TR_FindSymbol("Axis6", EV_AXIS)); CHECK(axis);
  margin1->SetAxis(2, axis); // add a new shmoo
  const UNO_Shmoo *marginShmoo = margin1->GetShmoo(2);
  CHECK_EQUAL(3,                margin1->GetNumRows());
  CHECK_EQUAL("Margin1_Shmoo1", marginShmoo->GetName());
  CHECK_EQUAL("TRUE",           margin1->GetEnable(2)->GetValue(NATURAL_FORMAT));
  CHECK_EQUAL("Axis6",          margin1->GetAxis(2)->GetName());

  EVO_Axis *axis7 = static_cast<EVO_Axis *>(TR_FindSymbol("Axis7", EV_AXIS)); CHECK(axis7);
  margin1->SetAxis(2, axis7); // replace axis
  CHECK_EQUAL("Margin1_Shmoo1", marginShmoo->GetName());
  CHECK_EQUAL("Axis7",          margin1->GetAxis(2)->GetName());

  // SetAxis is supposed to be called only from object access
  CHECK_EQUAL(true,             marginShmoo->IsCreatedByObjectAccessor());
  CHECK_EQUAL(false,            shmoo1->IsCreatedByObjectAccessor());
  CHECK_EQUAL(false,            shmoo2->IsCreatedByObjectAccessor());

  margin1->SetAxis(2, 0);    // delete the new shmoo
  CHECK_EQUAL(2,                margin1->GetNumRows());
  CHECK_EQUAL(shmoo1,           margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo2,           margin1->GetShmoo(1));

  // invalid row ignored
  margin1->SetShmoo(-1, 0);
  margin1->InsertShmoo(-1, 0);
  margin1->SetAxis(-1, axis);
  margin1->AddRow(0);

  // DebugDump
  FILE *file = fopen("dump.out", "w"); CHECK(file);
  margin1->DebugDump(file, 0, 0);
  fclose(file);
}

//-----------------------------------------------------------------------------
TEST(CreateAndDelete)
{
  UNO_Margin *margin = new(BASE_SHMINFO) UNO_Margin("Margin_1");
  UNO_Shmoo  *shmoo1 = new(BASE_SHMINFO) UNO_Shmoo("Shmoo_1");
  UNO_Shmoo  *shmoo2 = new(BASE_SHMINFO) UNO_Shmoo("Shmoo_2");
  UNO_Shmoo  *shmoo3 = new(BASE_SHMINFO) UNO_Shmoo("Shmoo_3");

  margin->SetShmoo(0, shmoo1);
  margin->SetShmoo(1, shmoo3);
  margin->InsertShmoo(1, shmoo2);

  CHECK_EQUAL(3,      margin->GetNumRows());
  CHECK_EQUAL(shmoo1, margin->GetShmoo(0));
  CHECK_EQUAL(shmoo2, margin->GetShmoo(1));
  CHECK_EQUAL(shmoo3, margin->GetShmoo(2));

  unsigned id = margin->GetRowId(0);

  margin->SetShmoo(1, 0); // delete the row
  CHECK_EQUAL(2,      margin->GetNumRows());
  CHECK_EQUAL(shmoo1, margin->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin->GetShmoo(1));

  margin->SetShmoo(0, shmoo2); // change shmoo
  CHECK_EQUAL(2,      margin->GetNumRows());
  CHECK_EQUAL(shmoo2, margin->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin->GetShmoo(1));
  CHECK_EQUAL(id,     margin->GetRowId(0)); // id reused

  CHECK_EQUAL(true,   margin->GetRowEnable(0));
  margin->SetEnable(0, "FALSE");
  CHECK_EQUAL(false,  margin->GetRowEnable(0));
  margin->SetEnable(0, ""); // clear expr string
  CHECK_EQUAL(true,   margin->GetRowEnable(0));

  margin->SetHalt(true);
  CHECK_EQUAL(true,   margin->GetHalt());
  CHECK_EQUAL(true,   margin->GetShmoo(0)->GetHalt());
  CHECK_EQUAL(true,   margin->GetShmoo(1)->GetHalt());
}

//-----------------------------------------------------------------------------
TEST(Execute)
{
  EVO_FlowNode *flownode =
      static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("Continuity", EV_UTEST));
  CHECK(flownode);

  FILE *file = freopen("exec.txt", "w", stderr); // redirect execution output to a file

  // execute flow node: calls Margin2 Execute
  flownode->Execute();

  fclose(stderr); // close redirection

  // compare with the gold file ignoring the Time lines
  CHECK(system("diff -I Time exec.gold exec.txt") == 0);

  // check ShmooData is NOT cleanup after execution
  UNO_Shmoo *shmoo1 = margin2->GetShmoo(0); CHECK(shmoo1);
  UNO_Shmoo *shmoo2 = margin2->GetShmoo(2); CHECK(shmoo2);
  CHECK_EQUAL(1, shmoo1->GetData().GetResultCount());
  CHECK_EQUAL(1, shmoo2->GetData().GetResultCount());
}

//-----------------------------------------------------------------------------
TEST(Constructors)
{
  UNO_Margin *margin = new(BASE_SHMINFO) UNO_Margin; CHECK(margin);

  // save margin1 to a file
  unlink("copysrc.uno");
  ObjectProcess::StandAloneSaving("copysrc.uno", margin1, true);

  // make a copy and save to a file
  UNO_Margin *copy  = new(BASE_SHMINFO) UNO_Margin(*margin1); CHECK(copy);
  margin1->Destruct();
  copy->Rename("Margin1");
  unlink("copy.uno");
  ObjectProcess::StandAloneSaving("copy.uno", copy, true);

  // compare saved files
  CHECK(system("diff copysrc.uno copy.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(MoveShmoo)
{
  margin1 = static_cast<UNO_Margin *>(TR_FindSymbol("Margin1", EV_MARGIN)); CHECK(margin1);
  BaseSymbol *shmoo1 = TR_FindSymbol("Shmoo1", EV_SHMOO); CHECK(shmoo1);
  BaseSymbol *shmoo2 = TR_FindSymbol("Shmoo2", EV_SHMOO); CHECK(shmoo2);
  BaseSymbol *shmoo3 = TR_FindSymbol("Shmoo3", EV_SHMOO); CHECK(shmoo3);
  BaseSymbol *shmoo4 = TR_FindSymbol("Shmoo4", EV_SHMOO); CHECK(shmoo4);
  BaseSymbol *shmoo5 = TR_FindSymbol("Shmoo4", EV_SHMOO); CHECK(shmoo5);

  margin1->SetShmoo(0, static_cast<UNO_Shmoo *>(shmoo1));
  margin1->SetShmoo(1, static_cast<UNO_Shmoo *>(shmoo2));
  margin1->SetShmoo(2, static_cast<UNO_Shmoo *>(shmoo3));
  margin1->SetShmoo(3, static_cast<UNO_Shmoo *>(shmoo4));
  margin1->SetShmoo(4, static_cast<UNO_Shmoo *>(shmoo5));

  unsigned id1 = margin1->GetRowId(0);
  unsigned id2 = margin1->GetRowId(1);
  unsigned id3 = margin1->GetRowId(2);
  unsigned id4 = margin1->GetRowId(3);
  unsigned id5 = margin1->GetRowId(4);

  const bool Before = true;
  const bool After  = false;

  margin1->MoveShmoo(0, 4, Before);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(4));

  margin1->MoveShmoo(0, 4, After);
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(4));

  margin1->MoveShmoo(4, 0, Before);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(4));

  margin1->MoveShmoo(4, 0, After);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(4));

  margin1->MoveShmoo(1, 3, Before);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(4));

  margin1->MoveShmoo(1, 3, After);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(4));

  margin1->MoveShmoo(3, 1, Before);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(4));

  margin1->MoveShmoo(3, 1, After);
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(4));

  // check ids are moved correctly as well
  CHECK_EQUAL(id2, margin1->GetRowId(0));
  CHECK_EQUAL(id3, margin1->GetRowId(1));
  CHECK_EQUAL(id4, margin1->GetRowId(2));
  CHECK_EQUAL(id5, margin1->GetRowId(3));
  CHECK_EQUAL(id1, margin1->GetRowId(4));

  try { margin1->MoveShmoo(0, 5, Before); }
  catch (std::exception &ex) { CHECK_EQUAL("Invalid index to move", ex.what()); }
}

//-----------------------------------------------------------------------------
TEST(InsertAfter)
{
  margin1 = static_cast<UNO_Margin *>(TR_FindSymbol("Margin1", EV_MARGIN)); CHECK(margin1);
  UNO_Shmoo *shmoo1 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo1", EV_SHMOO)); CHECK(shmoo1);
  UNO_Shmoo *shmoo2 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo2", EV_SHMOO)); CHECK(shmoo2);
  UNO_Shmoo *shmoo3 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo3", EV_SHMOO)); CHECK(shmoo3);
  UNO_Shmoo *shmoo4 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo4", EV_SHMOO)); CHECK(shmoo4);
  UNO_Shmoo *shmoo5 = static_cast<UNO_Shmoo *>(TR_FindSymbol("Shmoo5", EV_SHMOO)); CHECK(shmoo5);

  // clear all shmoos
  margin1->SetShmoo(4, 0);
  margin1->SetShmoo(3, 0);
  margin1->SetShmoo(2, 0);
  margin1->SetShmoo(1, 0);
  margin1->SetShmoo(0, 0);

  margin1->InsertShmoo(0, shmoo1, false);
  CHECK_EQUAL(1,      margin1->GetNumRows());
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(0));
  unsigned id1 = margin1->GetRowId(0);

  margin1->InsertShmoo(0, shmoo2, false);
  CHECK_EQUAL(2,      margin1->GetNumRows());
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(1));
  unsigned id2 = margin1->GetRowId(1);

  margin1->InsertShmoo(0, shmoo3, false);
  CHECK_EQUAL(3,      margin1->GetNumRows());
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(2));
  unsigned id3 = margin1->GetRowId(1);

  margin1->InsertShmoo(1, shmoo4, false);
  CHECK_EQUAL(4,      margin1->GetNumRows());
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(3));
  unsigned id4 = margin1->GetRowId(2);

  margin1->InsertShmoo(1, shmoo5, false);
  CHECK_EQUAL(5,      margin1->GetNumRows());
  CHECK_EQUAL(shmoo1, margin1->GetShmoo(0));
  CHECK_EQUAL(shmoo3, margin1->GetShmoo(1));
  CHECK_EQUAL(shmoo5, margin1->GetShmoo(2));
  CHECK_EQUAL(shmoo4, margin1->GetShmoo(3));
  CHECK_EQUAL(shmoo2, margin1->GetShmoo(4));
  unsigned id5 = margin1->GetRowId(2);

  // check ids follow axes
  CHECK_EQUAL(id1, margin1->GetRowId(0));
  CHECK_EQUAL(id3, margin1->GetRowId(1));
  CHECK_EQUAL(id5, margin1->GetRowId(2));
  CHECK_EQUAL(id4, margin1->GetRowId(3));
  CHECK_EQUAL(id2, margin1->GetRowId(4));

  // check ids are unique
  std::set<unsigned> ids;
  ids.insert(id1);
  ids.insert(id2);
  ids.insert(id3);
  ids.insert(id4);
  ids.insert(id5);
  CHECK_EQUAL(5, ids.size());
}

//-----------------------------------------------------------------------------
TEST(Destruct)
{
  // to test SetAncChange

  CHECK_EQUAL(3,        margin2->GetNumRows());

  BaseSymbol *shmoo = margin2->GetShmoo(0);
  shmoo->Destruct();

  UNO_Shmoo *shmoo1 = margin2->GetShmoo(0); CHECK(shmoo1);
  UNO_Shmoo *shmoo2 = margin2->GetShmoo(1); CHECK(shmoo2);
  CHECK_EQUAL(2,        margin2->GetNumRows());
  CHECK_EQUAL("Shmoo1", shmoo1->GetName());
  CHECK_EQUAL("Shmoo5", shmoo2->GetName());

  shmoo1->Destruct();
  shmoo2->Destruct();

  // negative
  UNO_Margin *margin = new(BASE_SHMINFO) UNO_Margin;
  margin->SetAxis(0, static_cast<EVO_Axis *>(TR_FindSymbol("Axis1", EV_AXIS)));
}

//-----------------------------------------------------------------------------
bool init()
{
  Expr::SetProcessType(EXPR_PROC_EXEC); // for ExprVariance which does assignment

  margin1 = static_cast<UNO_Margin *>(TR_FindSymbol("Margin1", EV_MARGIN));
  if (!margin1)
    std::cout << "Cannot find 'Margin1'" << std::endl;

  margin2 = static_cast<UNO_Margin *>(TR_FindSymbol("Margin2", EV_MARGIN));
  if (!margin2)
    std::cout << "Cannot find 'Margin2'" << std::endl;

  return margin1;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("tc.uno", init);
