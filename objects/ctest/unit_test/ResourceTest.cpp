////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "EVO_CTest.hxx"
#include "UTL_MidData.h"
#include "dlfcn.h"
#include "UNO_WaveformTable.h"

// Verify values changed in EVO_PatSetup are propagated
// to the EVO_CTest timing tables for the resource panel.

namespace {
  EVO_CTest    *ctest   = 0;
  EVO_PatSetup *psetup1 = 0;
  EVO_PatSetup *psetup  = 0;
  EVO_PatSetup *psetup2 = 0;
  EVO_FlowNode *testGrp = 0;

  inline const char *getExprVal(const Expr *expr) { return expr->DisplayCell(ev_ShowValue); }
  inline const char *getPeriod(CTestDigitalRow *row)
                     { return row->GetPeriodExpr()->DisplayCell(ev_ShowValue); }
}

//-----------------------------------------------------------------------------
TEST(WaveformRefRow)
{
  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();
  CHECK_EQUAL(3, timingSupport.GetNumDigitalRows()); // 1-psetup1, 2-psetup

  // add a waveform ref
  // this adds row 3 to ctest (T0)
  psetup->SetWaveformRef(1, "WFRef1");
  CTestDigitalRow *row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  CHECK_EQUAL(4,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFRef1",                 row3->GetWaveformRefName());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row3->GetRowType());
  CHECK_EQUAL(false,                    row3->GetPrimaryPeriod());
  CHECK_EQUAL("Section3",               row3->GetSectionName());

  // add a waveform table to the waveform ref
  // this add row 4 to ctest (C1)
  CHECK(psetup->SetWaveformTable(1, 0, "WaveformTable2"));
  CTestDigitalRow *row4 = timingSupport.GetDigitalRow(4); CHECK(row4);
  CHECK_EQUAL(5,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFRef1",                 row4->GetWaveformRefName());
  CHECK_EQUAL(CTestDigitalRow::Type_C1, row4->GetRowType());
  CHECK_EQUAL(false,                    row4->GetPrimaryPeriod());
  CHECK_EQUAL("Section3",               row4->GetSectionName());

  // insert an empty row
  // this just updates the index to patsetup of rows in ctest
  CHECK(psetup->InsertWaveformRef(0));
  CTestDigitalRow *row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  CHECK_EQUAL(5,        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFT0",   row1->GetWaveformRefName());
  CHECK_EQUAL("WFRef1", row3->GetWaveformRefName());

  // change waveform ref name of the inserted row
  // this inserts to ctest row 1 (T0)
  psetup->SetWaveformRef(0, "WFRef2");
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  CHECK_EQUAL(6,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFRef2",                 row1->GetWaveformRefName());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL(false,                    row1->GetPrimaryPeriod());
  CHECK_EQUAL("Section3",               row1->GetSectionName());

  // add a waveform table to the waveform ref
  // this inserts row 2 & 3 to ctest (C2 C3)
  CHECK(psetup->SetWaveformTable(0, 0, "WaveformTable3"));
  CTestDigitalRow *row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
                   row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  CHECK_EQUAL(8,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFRef2",                 row2->GetWaveformRefName());
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row2->GetRowType());
  CHECK_EQUAL(false,                    row2->GetPrimaryPeriod());
  CHECK_EQUAL("Section3",               row2->GetSectionName());
  CHECK_EQUAL("WFRef2",                 row3->GetWaveformRefName());
  CHECK_EQUAL(CTestDigitalRow::Type_C3, row3->GetRowType());
  CHECK_EQUAL(false,                    row3->GetPrimaryPeriod());
  CHECK_EQUAL("Section3",               row3->GetSectionName());

  // check existing rows are still valid
  CTestDigitalRow *row0 = timingSupport.GetDigitalRow(0); CHECK(row0);
                   row4 = timingSupport.GetDigitalRow(4); CHECK(row4);
  CTestDigitalRow *row6 = timingSupport.GetDigitalRow(6); CHECK(row6);
  CHECK_EQUAL("WFT1",   row0->GetWaveformRefName());
  CHECK_EQUAL(true,     row0->GetPrimaryPeriod());
  CHECK_EQUAL("WFT0",   row4->GetWaveformRefName());
  CHECK_EQUAL(true,     row4->GetPrimaryPeriod());
  CHECK_EQUAL("WFRef1", row6->GetWaveformRefName());
  CHECK_EQUAL(false,    row6->GetPrimaryPeriod());

  // remove new rows
  CHECK(psetup->RemoveWaveformRef(0)); // WFRef2
  CHECK(psetup->RemoveWaveformRef(1)); // WFRef1
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  CHECK_EQUAL(3,      timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFT0", row1->GetWaveformRefName());
  CHECK_EQUAL(true,   row1->GetPrimaryPeriod());

  // change waveform ref name
  psetup->SetWaveformRef(0, "WFRef3");
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  CHECK_EQUAL(3,          timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFRef3",   row1->GetWaveformRefName());
  CHECK_EQUAL("Section3", row1->GetSectionName());
  CHECK_EQUAL("WFRef3",   row2->GetWaveformRefName());
  CHECK_EQUAL("Section3", row2->GetSectionName());
}

//-----------------------------------------------------------------------------
TEST(WaveformRefMultiWaveformTable)
{
  // test last defined clocks are displayed when multiple waveform tables
  // are defined in the PatSetup WaveformRef

  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();
  CHECK_EQUAL(3, timingSupport.GetNumDigitalRows()); // 1-psetup1, 2-psetup

  // append a waveform table: this adds two rows
  CHECK(psetup->SetWaveformTable(0, 1, "WaveformTable3"));
  CTestDigitalRow *row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  CTestDigitalRow *row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  CTestDigitalRow *row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  CTestDigitalRow *row4 = timingSupport.GetDigitalRow(4); CHECK(row4);
  CHECK_EQUAL(5,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("100ns",                  getPeriod(row1)); // WaveformTable3
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row2)); // WaveformTable0
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row3->GetRowType());
  CHECK_EQUAL("50ns",                   getPeriod(row3)); // WaveformTable3
  CHECK_EQUAL(CTestDigitalRow::Type_C3, row4->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row4)); // WaveformTable3

  // append a waveform table: same # of rows
  CHECK(psetup->SetWaveformTable(0, 2, "WaveformTable4"));
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  row4 = timingSupport.GetDigitalRow(4); CHECK(row4);
  CHECK_EQUAL(5,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("150ns",                  getPeriod(row1)); // WaveformTable4
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("100ns",                  getPeriod(row2)); // WaveformTable4
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row3->GetRowType());
  CHECK_EQUAL("50ns",                   getPeriod(row3)); // WaveformTable3
  CHECK_EQUAL(CTestDigitalRow::Type_C3, row4->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row4)); // WaveformTable3

  // replace WaveformTable4: same # of rows
  CHECK(psetup->SetWaveformTable(0, 2, "WaveformTable5"));
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  row4 = timingSupport.GetDigitalRow(4); CHECK(row4);
  CHECK_EQUAL(5,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("250ns",                  getPeriod(row1)); // WaveformTable5
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row2)); // WaveformTable0
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row3->GetRowType());
  CHECK_EQUAL("120ns",                  getPeriod(row3)); // WaveformTable5
  CHECK_EQUAL(CTestDigitalRow::Type_C3, row4->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row4)); // WaveformTable3

  // remove WaveformTable3: this removes a row
  CHECK(psetup->RemoveWaveformTable(0, 1));
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  CHECK_EQUAL(4,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("250ns",                  getPeriod(row1)); // WaveformTable5
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row2)); // WaveformTable0
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row3->GetRowType());
  CHECK_EQUAL("120ns",                  getPeriod(row3)); // WaveformTable5

  // remove WaveformTable5: this removes a row
  CHECK(psetup->RemoveWaveformTable(0, 1));
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  CHECK_EQUAL(3,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL("WFRef3",                 row1->GetWaveformRefName());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("50ns",                   getPeriod(row1)); // WaveformTable0
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row2)); // WaveformTable0
}

//-----------------------------------------------------------------------------
TEST(WaveformTableChange)
{
   // verify changing periods in UNO_WaveformTable is propagated to
   // EVO_CTest digital timing table

  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();
  CHECK_EQUAL(3, timingSupport.GetNumDigitalRows()); // 1-psetup1, 2-psetup

  // add WaveformTable
  CHECK(psetup->SetWaveformTable(0, 1, "WaveformTable5"));
  CTestDigitalRow *row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  CTestDigitalRow *row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  CTestDigitalRow *row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  CHECK_EQUAL(4,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("250ns",                  getPeriod(row1)); // WaveformTable5
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row2)); // WaveformTable0
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row3->GetRowType());
  CHECK_EQUAL("120ns",                  getPeriod(row3)); // WaveformTable5

  UNO_WaveformTable *waveformTable5 =
    static_cast<UNO_WaveformTable *>(TR_FindSymbol("WaveformTable5", EV_UWAVEFORM_TABLE));
  CHECK(waveformTable5);

  // change T0 value in WaveformTable and check the value from ctest
  CHECK(waveformTable5->SetPeriodValue(Clocking::T0, "120ns"));
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  CHECK_EQUAL("120ns", getPeriod(row1));

  // clear C2 value from WaveformTable and check it's removed from ctest
  CHECK(waveformTable5->SetPeriodValue(Clocking::C2, ""));
  CHECK_EQUAL(3, timingSupport.GetNumDigitalRows());

  // set C2 value back in WaveformTable and check it's added to ctest after value is set
  CHECK(waveformTable5->SetPeriodValue(Clocking::C2, "30ns"));
  CHECK_EQUAL(4, timingSupport.GetNumDigitalRows()); // added now
  row3 = timingSupport.GetDigitalRow(3); CHECK(row3);
  CHECK_EQUAL(CTestDigitalRow::Type_C2, row3->GetRowType());
  CHECK_EQUAL("30ns",                   getPeriod(row3));

  // destroy WaveformTable and check a clock is removed from ctest
  waveformTable5->Destruct();
  row1 = timingSupport.GetDigitalRow(1); CHECK(row1);
  row2 = timingSupport.GetDigitalRow(2); CHECK(row2);
  CHECK_EQUAL(3,                        timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(CTestDigitalRow::Type_T0, row1->GetRowType());
  CHECK_EQUAL("50ns",                   getPeriod(row1)); // WaveformTable0
  CHECK_EQUAL(CTestDigitalRow::Type_C0, row2->GetRowType());
  CHECK_EQUAL("25ns",                   getPeriod(row2)); // WaveformTable0
}

//-----------------------------------------------------------------------------
TEST(InstrumentRow)
{
  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();
  CHECK_EQUAL(3, timingSupport.GetNumInstrRows()); // 2-psetup1, 1-psetup

  // add a row
  // this adds row 3 to ctest
  CHECK(psetup->SetInstrumentRowCell(1, EV_IR_PINS, "Abus"));
  CTestInstrRow *row3 = timingSupport.GetInstrRow(3); CHECK(row3);
  CHECK_EQUAL(4,          timingSupport.GetNumInstrRows());
  CHECK_EQUAL("Abus",     getExprVal(row3->GetInstrPins()));
  CHECK_EQUAL("Row1",     row3->GetTag()); // auto generated
  CHECK_EQUAL(false,      row3->GetPrimaryPeriod());
  CHECK_EQUAL("Section3", row3->GetSectionName());

  // insert an empty row
  // this just updates the index to psetup of rows in ctest
  CHECK(psetup->InsertInstrumentRow(0));
  CTestInstrRow *row2 = timingSupport.GetInstrRow(2); CHECK(row2);
  CHECK_EQUAL(4,           timingSupport.GetNumInstrRows());
  CHECK_EQUAL("InstrRow1", row2->GetTag());

  // change timeset of the inserted row
  // this inserts to ctest row 2
  CHECK(psetup->SetInstrumentRowCell(0, EV_IR_PINS, "Bbus"));
  row2 = timingSupport.GetInstrRow(2); CHECK(row2);
  CHECK_EQUAL(5,          timingSupport.GetNumInstrRows());
  CHECK_EQUAL("Bbus",     getExprVal(row2->GetInstrPins()));
  CHECK_EQUAL("Row0",     row2->GetTag()); // auto generated
  CHECK_EQUAL(false,      row2->GetPrimaryPeriod());
  CHECK_EQUAL("Section3", row2->GetSectionName());

  // check existing rows are still valid
  CTestInstrRow *row0 = timingSupport.GetInstrRow(0); CHECK(row0);
  CTestInstrRow *row1 = timingSupport.GetInstrRow(1); CHECK(row1);
                 row3 = timingSupport.GetInstrRow(3); CHECK(row3);
  CTestInstrRow *row4 = timingSupport.GetInstrRow(4); CHECK(row4);
  CHECK_EQUAL("Row0",      row0->GetTag());           // psetup1
  CHECK_EQUAL(false,       row0->GetPrimaryPeriod());
  CHECK_EQUAL("IRow1",     row1->GetTag());           // psetup1
  CHECK_EQUAL(true,        row1->GetPrimaryPeriod());
  CHECK_EQUAL("InstrRow1", row3->GetTag());           // psetup
  CHECK_EQUAL(true,        row3->GetPrimaryPeriod());
  CHECK_EQUAL("Row1",      row4->GetTag());           // psetup
  CHECK_EQUAL(false,       row4->GetPrimaryPeriod());

  // remove two new rows
  CHECK(psetup->RemoveInstrumentRow(0));
  CHECK(psetup->RemoveInstrumentRow(1));
  row2 = timingSupport.GetInstrRow(2); CHECK(row2);
  CHECK_EQUAL(3,           timingSupport.GetNumInstrRows());
  CHECK_EQUAL("InstrRow1", row2->GetTag());
  CHECK_EQUAL(true,        row2->GetPrimaryPeriod());

  // change tag & pins
  CHECK(psetup->SetInstrumentRowCell(0, EV_IR_TAG,  "PSetupTag"));
  CHECK(psetup->SetInstrumentRowCell(0, EV_IR_PINS, "B01"));
  CHECK_EQUAL(3,           timingSupport.GetNumInstrRows());
  CHECK_EQUAL("PSetupTag", row2->GetTag());
  CHECK_EQUAL("B01",       getExprVal(row2->GetInstrPins()));
}

//-----------------------------------------------------------------------------
TEST(SyncTimeSet)
{
  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();
  CHECK_EQUAL(1, timingSupport.GetNumSyncRefRows()); // 1-psetup

  // add a row
  // this adds row 1 to ctest
  psetup->SetSyncTimeSet(1, "Sync2");
  CTestSyncRefRow *row1 = timingSupport.GetSyncRefRow(1); CHECK(row1);
  CHECK_EQUAL(2,          timingSupport.GetNumSyncRefRows());
  CHECK_EQUAL("Sync2",    row1->GetSyncName());
  CHECK_EQUAL(false,      row1->GetPrimaryPeriod());
  CHECK_EQUAL("Section3", row1->GetSectionName());

  // insert an empty row
  // this just updates the index to psetup of rows in ctest
  psetup->InsertSyncTimeSet(0);
  CTestSyncRefRow *row0 = timingSupport.GetSyncRefRow(0); CHECK(row0);
  CHECK_EQUAL(2,          timingSupport.GetNumSyncRefRows());
  CHECK_EQUAL("SyncRow1", row0->GetSyncName());

  // change timeset of the inserted row
  // this inserts to ctest row 0
  psetup->SetSyncTimeSet(0, "Sync0");
  row0 = timingSupport.GetSyncRefRow(0); CHECK(row0);
  CHECK_EQUAL(3,          timingSupport.GetNumSyncRefRows());
  CHECK_EQUAL("Sync0",    row0->GetSyncName());
  CHECK_EQUAL(false,      row0->GetPrimaryPeriod());
  CHECK_EQUAL("Section3", row0->GetSectionName());

  // check existing rows are still valid
                   row1 = timingSupport.GetSyncRefRow(1); CHECK(row1);
  CTestSyncRefRow *row2 = timingSupport.GetSyncRefRow(2); CHECK(row2);
  CHECK_EQUAL("SyncRow1", row1->GetSyncName());
  CHECK_EQUAL(true,       row1->GetPrimaryPeriod());
  CHECK_EQUAL("Sync2",    row2->GetSyncName());
  CHECK_EQUAL(false,      row2->GetPrimaryPeriod());

  // remove two new rows
  psetup->RemoveSyncTimeSet(0);
  psetup->RemoveSyncTimeSet(1);
  row0 = timingSupport.GetSyncRefRow(0); CHECK(row0);
  CHECK_EQUAL(1,          timingSupport.GetNumSyncRefRows());
  CHECK_EQUAL("SyncRow1", row0->GetSyncName());
  CHECK_EQUAL(true,       row0->GetPrimaryPeriod());

  // change sync name
  psetup->SetSyncTimeSet(0, "NewSync");
  CHECK_EQUAL(1,         timingSupport.GetNumSyncRefRows());
  CHECK_EQUAL("NewSync", row0->GetSyncName());
}

//-----------------------------------------------------------------------------
TEST(EntryObjectAdd)
{
  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();
  int numDigitalRows = timingSupport.GetNumDigitalRows() + 2;
  int numInstrRows   = timingSupport.GetNumInstrRows() + 1;
  int numSyncRows    = timingSupport.GetNumSyncRefRows() + 1;

  // add a new entry object
  EVO_Test *utest = (EVO_Test *)testGrp->GetTestGroupExecObj(); CHECK(utest);
  CHECK(utest->PutSetupObject(EVT_ON_ENTRY, psetup2, 1));

  CHECK_EQUAL(numDigitalRows, timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(numInstrRows,   timingSupport.GetNumInstrRows());
  CHECK_EQUAL(numSyncRows,    timingSupport.GetNumSyncRefRows());

  { // check digital rows
    CTestDigitalRow *row;
    row = timingSupport.GetDigitalRow(0); CHECK(row);
    CHECK_EQUAL("WFT1",                   row->GetWaveformRefName());
    CHECK_EQUAL(true,                     row->GetPrimaryPeriod());
    row = timingSupport.GetDigitalRow(1); CHECK(row);
    CHECK_EQUAL("WFRef3",                 row->GetWaveformRefName());
    CHECK_EQUAL(true,                     row->GetPrimaryPeriod());
    row = timingSupport.GetDigitalRow(2); CHECK(row);
    CHECK_EQUAL("WFRef3",                 row->GetWaveformRefName());
    CHECK_EQUAL(true,                     row->GetPrimaryPeriod());

    // new rows
    row = timingSupport.GetDigitalRow(3); CHECK(row);
    CHECK_EQUAL("WFT2",                   row->GetWaveformRefName());
    CHECK_EQUAL(false,                    row->GetPrimaryPeriod());
    CHECK_EQUAL(CTestDigitalRow::Type_T0, row->GetRowType());
    CHECK_EQUAL("150ns",                  getPeriod(row));
    CHECK_EQUAL("Section3",               row->GetSectionName());
    row = timingSupport.GetDigitalRow(4); CHECK(row);
    CHECK_EQUAL("WFT2",                   row->GetWaveformRefName());
    CHECK_EQUAL(false,                    row->GetPrimaryPeriod());
    CHECK_EQUAL(CTestDigitalRow::Type_C0, row->GetRowType());
    CHECK_EQUAL("Section3",               row->GetSectionName());
  }

  { // check instrument rows
    CTestInstrRow *row;
    row = timingSupport.GetInstrRow(0); CHECK(row);
    CHECK_EQUAL("Row0",      row->GetTag());
    CHECK_EQUAL(false,       row->GetPrimaryPeriod());
    row = timingSupport.GetInstrRow(1); CHECK(row);
    CHECK_EQUAL("IRow1",     row->GetTag());
    CHECK_EQUAL(true,        row->GetPrimaryPeriod());
    row = timingSupport.GetInstrRow(2); CHECK(row);
    CHECK_EQUAL("PSetupTag", row->GetTag());
    CHECK_EQUAL(true,        row->GetPrimaryPeriod());

    // new row
    row = timingSupport.GetInstrRow(3); CHECK(row);
    CHECK_EQUAL("InstrRow2", row->GetTag());
    CHECK_EQUAL(false,       row->GetPrimaryPeriod());
    CHECK_EQUAL("Abus",      getExprVal(row->GetInstrPins()));
    CHECK_EQUAL("200MHz",    getExprVal(row->GetUserValue()));
    CHECK_EQUAL("Section3",  row->GetSectionName());
  }

  { // check sync ref rows
    CTestSyncRefRow *row;
    row = timingSupport.GetSyncRefRow(0); CHECK(row);
    CHECK_EQUAL("NewSync",   row->GetSyncName());
    CHECK_EQUAL(true,        row->GetPrimaryPeriod());

    // new row
    row = timingSupport.GetSyncRefRow(1); CHECK(row);
    CHECK_EQUAL("SyncRow2",  row->GetSyncName());
    CHECK_EQUAL(false,       row->GetPrimaryPeriod());
    CHECK_EQUAL("20MHz",     getExprVal(row->GetUserValue()));
    CHECK_EQUAL("Section3",  row->GetSectionName());
  }
}

//-----------------------------------------------------------------------------
TEST(AutoComputeBase)
{
  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();

  CHECK(!ctest->AutoComputeBase());
  CHECK(timingSupport.HasPrimaryPeriod());

  // turn all primary period off and see auto config is still off
  ctest->SetAllDigitalPrimary(false);
  ctest->SetAllInstrPrimary(false);
  ctest->SetAllSyncPrimary(false);
  CHECK(!ctest->AutoComputeBase());
  CHECK(!timingSupport.HasPrimaryPeriod());

  // setting auto compute should reset the primary period
  ctest->SetAutoComputeBase(true);
  CHECK(ctest->AutoComputeBase());
  CHECK(!timingSupport.HasPrimaryPeriod());

  // setting digital primary period should reset the auto config to off
  ctest->SetDigitalRowPrimaryPeriod(0, true);
  CHECK(!ctest->AutoComputeBase());
  CHECK(timingSupport.HasPrimaryPeriod());

  // setting auto compute should reset the digital primary period
  ctest->SetAutoComputeBase(true);
  CHECK(ctest->AutoComputeBase());
  CHECK(!timingSupport.HasPrimaryPeriod());

  // setting instrument primary period should reset the auto config to off
  ctest->SetInstrRowPrimaryPeriod(1, true);
  CHECK(!ctest->AutoComputeBase());
  CHECK(timingSupport.HasPrimaryPeriod());

  // setting auto compute should reset the instrument primary period
  ctest->SetAutoComputeBase(true);
  CHECK(ctest->AutoComputeBase());
  CHECK(!timingSupport.HasPrimaryPeriod());

  // setting syncref primary period should reset the auto config to off
  ctest->SetSyncRefRowPrimaryPeriod(0, true);
  CHECK(!ctest->AutoComputeBase());
  CHECK(timingSupport.HasPrimaryPeriod());

  // setting auto compute should reset the syncref primary period
  ctest->SetAutoComputeBase(true);
  CHECK(ctest->AutoComputeBase());
  CHECK(!timingSupport.HasPrimaryPeriod());

  // HasPrimaryPeriod() returns false only when all primary periods are set to off
  ctest->SetDigitalRowPrimaryPeriod(0, true);
  ctest->SetDigitalRowPrimaryPeriod(1, true);
  CHECK(timingSupport.HasPrimaryPeriod());
  ctest->SetDigitalRowPrimaryPeriod(0, false);
  CHECK(timingSupport.HasPrimaryPeriod());
  ctest->SetDigitalRowPrimaryPeriod(1, false);
  CHECK(!timingSupport.HasPrimaryPeriod());
  CHECK(!ctest->AutoComputeBase());
}

//-----------------------------------------------------------------------------
TEST(Delete)
{
  const CTestTimingSupport &timingSupport = ctest->GetTimingSupport();

  // remove psetup2 from the entry object list
  EVO_Test *utest = (EVO_Test *)testGrp->GetTestGroupExecObj(); CHECK(utest);
  CHECK(utest->DelSetupObject(EVT_ON_ENTRY, 1));
  CHECK_EQUAL(3, timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(3, timingSupport.GetNumInstrRows());
  CHECK_EQUAL(1, timingSupport.GetNumSyncRefRows());

  // remove UTest_0 from the section
  ctest->RemoveTestFromSection(0, 0);
  CHECK_EQUAL(2, timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(1, timingSupport.GetNumInstrRows());
  CHECK_EQUAL(1, timingSupport.GetNumSyncRefRows());

  // add back UTest_0 to the section
  ctest->AddTestToSection(0, "UTest_0");
  CHECK_EQUAL(3, timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(3, timingSupport.GetNumInstrRows());
  CHECK_EQUAL(1, timingSupport.GetNumSyncRefRows());

  // destroy UTest_1
  EVO_SubFlow *subflow = testGrp->GetSubFlowParent(); CHECK(subflow);
  subflow->DeleteFlowNode(testGrp);
  CHECK_EQUAL(1, timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(2, timingSupport.GetNumInstrRows());
  CHECK_EQUAL(0, timingSupport.GetNumSyncRefRows());

  // check remaining rows
  CTestDigitalRow *digRow = timingSupport.GetDigitalRow(0); CHECK(digRow);
  CHECK_EQUAL("WFT1",  digRow->GetWaveformRefName());
  CTestInstrRow *instrRow = timingSupport.GetInstrRow(0);   CHECK(instrRow);
  CHECK_EQUAL("Row0",  instrRow->GetTag());
  instrRow = timingSupport.GetInstrRow(1);                  CHECK(instrRow);
  CHECK_EQUAL("IRow1", instrRow->GetTag());

  // destroy PatSetup1
  psetup1->Destruct();
  CHECK_EQUAL(0, timingSupport.GetNumDigitalRows());
  CHECK_EQUAL(0, timingSupport.GetNumInstrRows());
  CHECK_EQUAL(0, timingSupport.GetNumSyncRefRows());
}


//-----------------------------------------------------------------------------
bool init()
{
  // load my .un.so
  const char *unso = "./libCTestLib.un.so";
  void *uptr = dlopen(unso, RTLD_NOW);
  if (!uptr) {
    std::cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << std::endl;
    return false;
  }

  if (!UTL_MidData::InstallTableIntoSharedMemory()) {
    std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
bool findSymbols()
{
  ctest = TR_FindTestGroupCTest("CTest_1");
  if (!ctest)
    std::cout << "Cannot find 'CTest_1'" << std::endl;

  psetup1 = static_cast<EVO_PatSetup *>(TR_FindSymbol("PatSetup1", EV_PAT_SETUP));
  if (!psetup1)
    std::cout << "Cannot find 'PatSetup1'" << std::endl;

  psetup = static_cast<EVO_PatSetup *>(TR_FindSymbol("MSDI_OddEven", EV_PAT_SETUP));
  if (!psetup)
    std::cout << "Cannot find 'MSDI_OddEven'" << std::endl;

  psetup2 = static_cast<EVO_PatSetup *>(TR_FindSymbol("PatSetup2", EV_PAT_SETUP));
  if (!psetup2)
    std::cout << "Cannot find 'PatSetup2'" << std::endl;

  testGrp = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("UTest_1", EV_UTEST));
  if (!testGrp)
    std::cout << "Cannot find 'UTest_1'" << std::endl;

  return (ctest && psetup1 && psetup);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ctest.uno", init, findSymbols);
