////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "PatSetup.hxx"

namespace {
  EVO_PatSetup *patSetup     = 0;
  const char   *expected     = 0;
  const char   *defaults     = "InstrumentA:FieldA:ValA_1, "
                               "InstrumentB:FieldB:ValB_2, "
                               "InstrumentB:FieldC:ValC_1";
  const char   *defaultChars = "'InstrumentA:FieldA:ValA_1', "
                               "'InstrumentB:FieldB:ValB_2', "
                               "'InstrumentB:FieldC:ValC_1'";
}

static int num_dr_modes = 0;
static std::string dr_defaults;
static std::string dr_default_chars;

//-----------------------------------------------------------------------------
TEST(GetDriverModes)
{
  num_dr_modes = EV_CURTP->GetNumInstrumentModes();
  patSetup = new(BASE_SHMINFO) EVO_PatSetup("__Anon1"); CHECK(patSetup);
  int row = 0;
  patSetup->ObtainPinModesRow(row);
  patSetup->SetPinModesRowCell(row, -1, EV_PM_BUSPIN, "AllIns");
  dr_defaults = patSetup->GetPinModesRowCell(row, -1, EV_PM_INSTR_MODE, ev_ShowValue);
  if (dr_defaults.size() > 0)
    dr_defaults += ", ";
  evPS_CellStatus stat;
  dr_default_chars = patSetup->GetPinModesRowCellChar(row, -1, EV_PM_INSTR_MODE, &stat);
  if (dr_default_chars.size() > 0)
    dr_default_chars += ", ";
}

//-----------------------------------------------------------------------------
TEST(AddInstrumentModes)
{
  std::set<int> hwTypes;
  hwTypes.insert(1000);
  hwTypes.insert(1001);

  std::vector<std::string> values, valueTooltips;
  values.push_back("ValA_1"); valueTooltips.push_back("ValTooltipA_1");
  values.push_back("ValA_2"); valueTooltips.push_back("ValTooltipA_2");
  values.push_back("ValA_3"); valueTooltips.push_back("ValTooltipA_3");

  EV_CURTP->AddInstrumentMode("InstrumentA", hwTypes, "FieldA", 10,
                              "FieldTooltipA", "ValA_1", values, valueTooltips);

  hwTypes.clear();
  hwTypes.insert(2000);

  values.clear(); valueTooltips.clear();
  values.push_back("ValB_1"); valueTooltips.push_back("ValTooltipB_1");
  values.push_back("ValB_2"); valueTooltips.push_back("ValTooltipB_2");

  EV_CURTP->AddInstrumentMode("InstrumentB", hwTypes, "FieldB", 10,
                              "FieldTooltipB", "ValB_2", values, valueTooltips);

  values.clear(); valueTooltips.clear();
  values.push_back("ValC_1"); valueTooltips.push_back("ValTooltipC_1");
  values.push_back("ValC_2");

  EV_CURTP->AddInstrumentMode("InstrumentB", hwTypes, "FieldC", 11,
                              "FieldTooltipC", "ValC_1", values, valueTooltips);

  // case insensitive search
  int fieldId, valueIdx;
  CHECK(EV_CURTP->FindInstrumentMode("instrumentB:fieldC:valC_2", hwTypes, fieldId, valueIdx));
  CHECK_EQUAL(1,    hwTypes.size());
  CHECK_EQUAL(2000, *hwTypes.begin());
  CHECK_EQUAL(11,   fieldId);
  CHECK_EQUAL(1,    valueIdx);

  CHECK_EQUAL("InstrumentB:FieldB:ValB_2", EV_CURTP->GetInstrumentModeFullStr(2000, 10, 1));

  // negative
  CHECK(!EV_CURTP->FindInstrumentMode("InstrumentB:FieldC:ValC_3", hwTypes, fieldId, valueIdx));
  CHECK(!EV_CURTP->GetInstrumentMode(3+num_dr_modes));
  CHECK_EQUAL(1,  hwTypes.size());
  CHECK_EQUAL(11, fieldId);
  CHECK_EQUAL(-1, valueIdx);
  CHECK_EQUAL("", EV_CURTP->GetInstrumentModeFullStr(2000, 10, 2));
  CHECK_EQUAL("", EV_CURTP->GetInstrumentModeFullStr(2000, 20, 1));
  CHECK_EQUAL("", EV_CURTP->GetInstrumentModeFullStr(3000, 10, 1));
}

//-----------------------------------------------------------------------------
TEST(TestProgInstrMode)
{
  CHECK_EQUAL(3+num_dr_modes, EV_CURTP->GetNumInstrumentModes());

  const UTL_InstrumentMode *mode = EV_CURTP->GetInstrumentMode(num_dr_modes);
  CHECK(mode);
  CHECK_EQUAL("InstrumentA",   mode->GetInstrument());
  CHECK_EQUAL("FieldA",        mode->GetField());
  CHECK_EQUAL(10,              mode->GetFieldId());
  CHECK_EQUAL("FieldTooltipA", mode->GetFieldTooltip());
  CHECK_EQUAL("ValA_1",        mode->GetDefaultVal());
  CHECK_EQUAL(2,               mode->GetNumHwTypes());
  CHECK_EQUAL(1000,            mode->GetHwType(0));
  CHECK_EQUAL(1001,            mode->GetHwType(1));
  CHECK_EQUAL(3,               mode->GetNumValOptions());
  CHECK_EQUAL("ValA_1",        mode->GetValOption(0));
  CHECK_EQUAL("ValA_2",        mode->GetValOption(1));
  CHECK_EQUAL("ValA_3",        mode->GetValOption(2));
  CHECK_EQUAL(3,               mode->GetNumValTooltips());
  CHECK_EQUAL("ValTooltipA_1", mode->GetValTooltip(0));
  CHECK_EQUAL("ValTooltipA_2", mode->GetValTooltip(1));
  CHECK_EQUAL("ValTooltipA_3", mode->GetValTooltip(2));

  typedef std::set<int> IntArr;
  IntArr hwTypes;
  mode->GetHwTypes(hwTypes);
  CHECK_EQUAL(2, hwTypes.size());
  IntArr::iterator itr = hwTypes.begin();
  CHECK_EQUAL(1000, *itr++);
  CHECK_EQUAL(1001, *itr);

  CHECK(mode->HasHwType(1001));
  CHECK_EQUAL(0, mode->FindValOption("ValA_1"));
  CHECK_EQUAL(1, mode->FindValOption("ValA_2"));
  CHECK_EQUAL(2, mode->FindValOption("ValA_3"));
  CHECK_EQUAL("InstrumentA:FieldA:ValA_1", mode->GetFullStr()); // default
  CHECK_EQUAL("InstrumentA:FieldA:ValA_1", mode->GetFullStr(0));
  CHECK_EQUAL("InstrumentA:FieldA:ValA_2", mode->GetFullStr(1));
  CHECK_EQUAL("InstrumentA:FieldA:ValA_3", mode->GetFullStr(2));

  // negative
  std::string instr, field, val;
  CHECK(!mode->ParseFullStr("Instrument", instr, field, val));
  CHECK(mode->ParseFullStr("Instrument:Field", instr, field, val));
  CHECK(!mode->HasHwType(100000));
  CHECK_EQUAL(-1, mode->FindValOption("ValA_10"));
  CHECK_EQUAL("", mode->GetFullStr(10));

  // debug dump
  FILE *file = fopen("dump.txt", "w"); CHECK(file);
  mode->DebugDump(file, 0, 0);
  mode = EV_CURTP->GetInstrumentMode(1); CHECK(mode); mode->DebugDump(file, 0, 1);
  mode = EV_CURTP->GetInstrumentMode(2); CHECK(mode); mode->DebugDump(file, 0, 2);
  fclose(file);
}

//-----------------------------------------------------------------------------
TEST(PinModesRowCell)
{
  patSetup = new(BASE_SHMINFO) EVO_PatSetup("PatSetup2"); CHECK(patSetup);

  // create row 0
  int row = 0;
  patSetup->ObtainPinModesRow(row);
  patSetup->SetPinModesRowCell(row, -1, EV_PM_BUSPIN, "AllIns");

  std::string xdefaults = dr_defaults + defaults;
  // check the defaults
  CHECK_EQUAL(xdefaults, patSetup->GetPinModesRowCell(row, -1, EV_PM_INSTR_MODE, ev_ShowValue));
  CHECK_EQUAL(xdefaults, patSetup->GetPinModesRowCell(row,  0, EV_PM_INSTR_MODE, ev_ShowValue));

  // change main row
  CHECK(patSetup->SetPinModesRowCell(row, -1, EV_PM_INSTR_MODE,
         "InstrumentA:FieldA:ValA_1  , InstrumentB:FieldB:ValB_1, InstrNew:FieldNew:ValNew"));
  expected = "InstrumentA:FieldA:ValA_1, InstrumentB:FieldB:ValB_1, "
             "InstrumentB:FieldC:ValC_1, InstrNew:FieldNew:ValNew";
  std::string xexpected = dr_defaults + expected;
  CHECK_EQUAL(xexpected, patSetup->GetPinModesRowCell(row, -1, EV_PM_INSTR_MODE, ev_ShowValue));
  CHECK_EQUAL(xexpected, patSetup->GetPinModesRowCell(row,  1, EV_PM_INSTR_MODE, ev_ShowValue));

  evPS_CellStatus stat;
  patSetup->GetPinModesRowCellChar(row, -1, EV_PM_INSTR_MODE, &stat); CHECK_EQUAL(0x1, stat);
  patSetup->GetPinModesRowCellChar(row,  0, EV_PM_INSTR_MODE, &stat); CHECK_EQUAL(0x0, stat);
  patSetup->GetPinModesRowCellChar(row,  1, EV_PM_INSTR_MODE, &stat); CHECK_EQUAL(0x0, stat);

  // change subrow
  CHECK(patSetup->SetPinModesRowCell(row, 1, EV_PM_INSTR_MODE,
                               "InstrumentA:FieldA:ValA_2, InstrSub:FieldS:ValS"));
  CHECK_EQUAL(xexpected, patSetup->GetPinModesRowCell(row, -1, EV_PM_INSTR_MODE, ev_ShowValue));
  expected = "InstrumentA:FieldA:ValA_2, InstrumentB:FieldB:ValB_1, "
             "InstrumentB:FieldC:ValC_1, InstrNew:FieldNew:ValNew, InstrSub:FieldS:ValS";
  xexpected = dr_defaults + expected;
  CHECK_EQUAL(xexpected, patSetup->GetPinModesRowCell(row,  1, EV_PM_INSTR_MODE, ev_ShowValue));

  patSetup->GetPinModesRowCellChar(row, -1, EV_PM_INSTR_MODE, &stat); CHECK_EQUAL(0x3, stat);
  patSetup->GetPinModesRowCellChar(row,  0, EV_PM_INSTR_MODE, &stat); CHECK_EQUAL(0x0, stat);
  patSetup->GetPinModesRowCellChar(row,  1, EV_PM_INSTR_MODE, &stat); CHECK_EQUAL(0x1, stat);

  // clear main row
  CHECK(patSetup->SetPinModesRowCell(row, -1, EV_PM_INSTR_MODE, ""));
  CHECK_EQUAL(xdefaults, patSetup->GetPinModesRowCell(row, -1, EV_PM_INSTR_MODE, ev_ShowValue));
  CHECK_EQUAL(xdefaults, patSetup->GetPinModesRowCell(row,  0, EV_PM_INSTR_MODE, ev_ShowValue));
  CHECK_EQUAL(xexpected, patSetup->GetPinModesRowCell(row,  1, EV_PM_INSTR_MODE, ev_ShowValue));

  // clear subrow
  CHECK(patSetup->SetPinModesRowCell(row, 1, EV_PM_INSTR_MODE, ""));
  CHECK_EQUAL(xdefaults, patSetup->GetPinModesRowCell(row,  1, EV_PM_INSTR_MODE, ev_ShowValue));

  std::string xdefaultChars = dr_default_chars + defaultChars;
  CHECK_EQUAL(xdefaultChars, patSetup->GetPinModesRowCellChar(row, -1, EV_PM_INSTR_MODE, &stat));
  CHECK_EQUAL(0x1, stat);

  CHECK_EQUAL(xdefaultChars, patSetup->GetPinModesRowCellChar(row,  1, EV_PM_INSTR_MODE, &stat));
  CHECK_EQUAL(0x0, stat);
}

//-----------------------------------------------------------------------------
TEST(PinModesInstrModes)
{
  int        row = 0;
  PMStrArray arr, subarr;

  // check the defaults
  CHECK(patSetup->GetPinModesInstrModes(row, -1, arr));
  CHECK_EQUAL(num_dr_modes+3, arr.size());
  CHECK_EQUAL("InstrumentA:FieldA:ValA_1", arr[num_dr_modes+0]);
  CHECK_EQUAL("InstrumentB:FieldB:ValB_2", arr[num_dr_modes+1]);
  CHECK_EQUAL("InstrumentB:FieldC:ValC_1", arr[num_dr_modes+2]);
  CHECK(patSetup->GetPinModesInstrModes(row, 1, subarr));
  CHECK(arr == subarr);

  // change main row
  CHECK(patSetup->SetPinModesRowCell(row, -1, EV_PM_INSTR_MODE,
        "InstrumentA:FieldA:ValA_2,InstrumentB:FieldB:ValB_2,InstrumentB:FieldC:ValC_1"));

  CHECK(patSetup->GetPinModesInstrModes(row, -1, arr));
  CHECK_EQUAL(num_dr_modes+3, arr.size());
  CHECK_EQUAL("InstrumentA:FieldA:ValA_2", arr[num_dr_modes+0]); // changed
  CHECK_EQUAL("InstrumentB:FieldB:ValB_2", arr[num_dr_modes+1]);
  CHECK_EQUAL("InstrumentB:FieldC:ValC_1", arr[num_dr_modes+2]);
  CHECK(patSetup->GetPinModesInstrModes(row, 1, subarr));
  CHECK(arr == subarr);

  // change subrow
  CHECK(patSetup->SetPinModesRowCell(row, 1, EV_PM_INSTR_MODE,
        "InstrumentA:FieldA:ValA_2,InstrumentB:FieldB:ValB_1,InstrumentB:FieldC:ValC_1"));

  CHECK(patSetup->GetPinModesInstrModes(row, -1, arr));
  CHECK_EQUAL(num_dr_modes+3, arr.size());
  CHECK_EQUAL("InstrumentA:FieldA:ValA_2", arr[num_dr_modes+0]);
  CHECK_EQUAL("InstrumentB:FieldB:ValB_2", arr[num_dr_modes+1]);
  CHECK_EQUAL("InstrumentB:FieldC:ValC_1", arr[num_dr_modes+2]);

  CHECK(patSetup->GetPinModesInstrModes(row, 1, subarr));
  CHECK_EQUAL(num_dr_modes+3, subarr.size());
  CHECK_EQUAL("InstrumentA:FieldA:ValA_2", subarr[num_dr_modes+0]);
  CHECK_EQUAL("InstrumentB:FieldB:ValB_1", subarr[num_dr_modes+1]); // changed
  CHECK_EQUAL("InstrumentB:FieldC:ValC_1", subarr[num_dr_modes+2]);
}

//-----------------------------------------------------------------------------
TEST(GetPinModesInstrMode)
{
  PMStrArray arr;

  // field tooptips
  CHECK(patSetup->GetPinModesInstrModeFieldTooltips(arr));
  CHECK_EQUAL(num_dr_modes+3, arr.size());
  CHECK_EQUAL("FieldTooltipA",             arr[num_dr_modes+0]);
  CHECK_EQUAL("FieldTooltipB",             arr[num_dr_modes+1]);
  CHECK_EQUAL("FieldTooltipC",             arr[num_dr_modes+2]);

  // value options
  int mode = num_dr_modes+0;
  CHECK(patSetup->GetPinModesInstrModeValOptions(mode, arr));
  CHECK_EQUAL(3, arr.size());
  CHECK_EQUAL("ValA_1",                    arr[0]);
  CHECK_EQUAL("ValA_2",                    arr[1]);
  CHECK_EQUAL("ValA_3",                    arr[2]);

  mode = num_dr_modes+1;
  CHECK(patSetup->GetPinModesInstrModeValOptions(mode, arr));
  CHECK_EQUAL(2, arr.size());
  CHECK_EQUAL("ValB_1",                    arr[0]);
  CHECK_EQUAL("ValB_2",                    arr[1]);

  mode = num_dr_modes+2;
  CHECK(patSetup->GetPinModesInstrModeValOptions(mode, arr));
  CHECK_EQUAL(2, arr.size());
  CHECK_EQUAL("ValC_1",                    arr[0]);
  CHECK_EQUAL("ValC_2",                    arr[1]);

  // value tooltips
  mode = num_dr_modes+0;
  CHECK(patSetup->GetPinModesInstrModeValTooltips(mode, arr));
  CHECK_EQUAL(3,                           arr.size());
  CHECK_EQUAL("ValTooltipA_1",             arr[0]);
  CHECK_EQUAL("ValTooltipA_2",             arr[1]);
  CHECK_EQUAL("ValTooltipA_3",             arr[2]);

  mode = num_dr_modes+1;
  CHECK(patSetup->GetPinModesInstrModeValTooltips(mode, arr));
  CHECK_EQUAL(2,                           arr.size());
  CHECK_EQUAL("ValTooltipB_1",             arr[0]);
  CHECK_EQUAL("ValTooltipB_2",             arr[1]);

  mode = num_dr_modes+2;
  CHECK(patSetup->GetPinModesInstrModeValTooltips(mode, arr));
  CHECK_EQUAL(1,                           arr.size());
  CHECK_EQUAL("ValTooltipC_1",             arr[0]);
}

//-----------------------------------------------------------------------------
TEST(GetInstrModeValue)
{
  const EVM_PinModesRow *row = patSetup->GetPinModesRow(0, -1); CHECK(row);
  CHECK_EQUAL("InstrumentA:FieldA:ValA_2", row->GetInstrModeValue("InstrumentA:FieldA"));
  CHECK_EQUAL(1,                           row->GetInstrModeValue(1001, 10));

  row = patSetup->GetPinModesRow(0, 1); CHECK(row);
  CHECK_EQUAL("InstrumentB:FieldB:ValB_1", row->GetInstrModeValue("InstrumentB:FieldB"));
  CHECK_EQUAL(0,                           row->GetInstrModeValue(2000, 10));

  // negative
  CHECK_EQUAL("", row->GetInstrModeValue("InstrumentB:FieldT"));
  CHECK_EQUAL(-1, row->GetInstrModeValue(2000, 100));
}

//-----------------------------------------------------------------------------
TEST(CopyInstrModes)
{
  const EVM_PinModesRow *row    = patSetup->GetPinModesRow(0, -1); CHECK(row);
  const EVM_PinModes    *parent = row->GetParent();
  EVM_PinModesRow copy(*row, parent);

  CHECK_EQUAL(row->GetNumInstrModeLocalExprs(), copy.GetNumInstrModeLocalExprs());
  CHECK_EQUAL(row->GetInstrModeLocalExpr(0)->GetString(),
              copy.GetInstrModeLocalExpr(0)->GetString());
  CHECK_EQUAL(row->GetInstrModeLocalExpr(1)->GetString(),
              copy.GetInstrModeLocalExpr(1)->GetString());
  CHECK_EQUAL(row->GetInstrModeLocalExpr(1)->GetString(),
              copy.GetInstrModeLocalExpr(1)->GetString());

  const EVM_PinModesRow *subrow  = patSetup->GetPinModesRow(0, 1); CHECK(subrow);
  const EVM_PinModesRow *copysub = parent->GetRow(0, 1);           CHECK(copysub);
  CHECK_EQUAL(subrow->GetInstrModeLocalExpr(0)->GetString(),
              copysub->GetInstrModeLocalExpr(0)->GetString());
  CHECK_EQUAL(subrow->GetInstrModeLocalExpr(1)->GetString(),
              copysub->GetInstrModeLocalExpr(1)->GetString());
  CHECK_EQUAL(subrow->GetInstrModeLocalExpr(2)->GetString(),
              copysub->GetInstrModeLocalExpr(2)->GetString());

  CHECK_EQUAL(0, patSetup->GetPinModesRow(0, 0)->GetNumInstrModeLocalExprs());
  CHECK_EQUAL(0, parent->GetRow(0, 0)->GetNumInstrModeLocalExprs());
}

//-----------------------------------------------------------------------------
TEST(RenameInstrModeExprs)
{
  EVM_PinModesRow *row    = patSetup->GetPinModesRow(0, -1); CHECK(row);
  EVM_PinModesRow *subrow = patSetup->GetPinModesRow(0,  1); CHECK(subrow);
  CHECK_EQUAL(num_dr_modes+3, row->GetNumInstrModeLocalExprs());
  CHECK_EQUAL(num_dr_modes+3, subrow->GetNumInstrModeLocalExprs());

  // check befor change
  CHECK_EQUAL("PatSetup2.Row0.Instr_0",   row->GetInstrModeLocalExpr(0)->GetName());
  CHECK_EQUAL("PatSetup2.Row0.Instr_1",   row->GetInstrModeLocalExpr(1)->GetName());
  CHECK_EQUAL("PatSetup2.Row0.Instr_2",   row->GetInstrModeLocalExpr(2)->GetName());
  CHECK_EQUAL("PatSetup2.Row0_1.Instr_0", subrow->GetInstrModeLocalExpr(0)->GetName());
  CHECK_EQUAL("PatSetup2.Row0_1.Instr_1", subrow->GetInstrModeLocalExpr(1)->GetName());
  CHECK_EQUAL("PatSetup2.Row0_1.Instr_2", subrow->GetInstrModeLocalExpr(2)->GetName());

  // change row index to rename exprs
  row->SetRowIndex(3);

  // check for change
  CHECK_EQUAL("PatSetup2.Row3.Instr_0",   row->GetInstrModeLocalExpr(0)->GetName());
  CHECK_EQUAL("PatSetup2.Row3.Instr_1",   row->GetInstrModeLocalExpr(1)->GetName());
  CHECK_EQUAL("PatSetup2.Row3.Instr_2",   row->GetInstrModeLocalExpr(2)->GetName());
  CHECK_EQUAL("PatSetup2.Row3_1.Instr_0", subrow->GetInstrModeLocalExpr(0)->GetName());
  CHECK_EQUAL("PatSetup2.Row3_1.Instr_1", subrow->GetInstrModeLocalExpr(1)->GetName());
  CHECK_EQUAL("PatSetup2.Row3_1.Instr_2", subrow->GetInstrModeLocalExpr(2)->GetName());

  // negative: invalid pinmodes setting
  SetUnitTestCheckAdvisory(true); // turn on advisory checking
  CHECK(!row->FindInstrModeExpr("'FindInstrModeExprErr'"));
}


//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("InstrMode.uno")
