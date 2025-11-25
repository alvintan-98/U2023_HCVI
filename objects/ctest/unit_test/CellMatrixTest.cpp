////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "EVO_CTest.hxx"
#include "UTL_MidData.h"
#include "dlfcn.h"

namespace {
  EVO_CTest    *ctest    = 0;
  EVO_PatSetup *psetup_1 = 0;
  EVO_PatSetup *psetup   = 0;

  const char *getSectionDisplayStr(int row, int col)
              { return ctest->GetSectionCellData(row, col).GetDisplayString(); }
  UTL_ToolCellInfo::CellType getSectionCellType(int row, int col)
              { return ctest->GetSectionCellData(row, col).GetCellType(); }
  ev_type getSectionCellObjType(int row, int col)
              { return ctest->GetSectionCellData(row, col).GetObjectType(); }
  Expr *getSectionExpr(int row, int col)
              { return ctest->GetSectionCellData(row, col).GetExpr(); }
  const ExprType &getSectionExprType(int row, int col)
              { return ctest->GetSectionCellData(row, col).GetExprType(); }
  
  const char *getAttrDisplayStr(int row, int col)
              { return ctest->GetAttrCellData(row, col).GetDisplayString(); }
  UTL_ToolCellInfo::CellType getAttrCellType(int row, int col)
              { return ctest->GetAttrCellData(row, col).GetCellType(); }

  const char *getDigitalDisplayStr(int row, int col, bool val = false)
              { return ctest->GetDigitalCellData(row, col).
                       GetDisplayString(val ? ev_ShowValue : ev_ShowExpr); }
  UTL_ToolCellInfo::CellType getDigitalCellType(int row, int col)
              { return ctest->GetDigitalCellData(row, col).GetCellType(); }
  ev_type getDigitalCellObjType(int row, int col)
              { return ctest->GetDigitalCellData(row, col).GetObjectType(); }

  const char *getInstrDisplayStr(int row, int col)
              { return ctest->GetInstrCellData(row, col).GetDisplayString(); }
  UTL_ToolCellInfo::CellType getInstrCellType(int row, int col)
              { return ctest->GetInstrCellData(row, col).GetCellType(); }
  ev_type getInstrCellObjType(int row, int col)
              { return ctest->GetInstrCellData(row, col).GetObjectType(); }

  const char *getSyncDisplayStr(int row, int col)
              { return ctest->GetSyncCellData(row, col).GetDisplayString(); }
  UTL_ToolCellInfo::CellType getSyncCellType(int row, int col)
              { return ctest->GetSyncCellData(row, col).GetCellType(); }
  ev_type getSyncCellObjType(int row, int col)
              { return ctest->GetSyncCellData(row, col).GetObjectType(); }

  const char *getExecDisplayStr(int row, int col)
              { return ctest->GetExecCellData(row, col).GetDisplayString(); }
}

//-----------------------------------------------------------------------------
TEST(GetSectionTable)
{
  CHECK_EQUAL(8, ctest->GetMaxNumSectionCellCols());
  CHECK_EQUAL(3, ctest->GetNumSectionCellRows());

  int row = 0; // title row
  int col = 0;
  CHECK_EQUAL(ctest->GetSectionName(0),  getSectionDisplayStr(row,   col)); // section 0
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getSectionCellType  (row, ++col));
  CHECK_EQUAL(ctest->GetSectionName(1),  getSectionDisplayStr(row, ++col)); // section 1
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getSectionCellType  (row, ++col));
  CHECK_EQUAL(ctest->GetSectionName(2),  getSectionDisplayStr(row, ++col)); // section 2
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getSectionCellType  (row, ++col));
  CHECK      (                          !getSectionDisplayStr(row, ++col)); // extra section
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getSectionCellType  (row, ++col));

  row = 1; col = 0;
  CHECK_EQUAL("UTest_0",                 getSectionDisplayStr (row,   col)); // section 0
  CHECK_EQUAL(EV_UTEST,                  getSectionCellObjType(row,   col));
  CHECK_EQUAL("TM_NOTEST",               getSectionDisplayStr (row, ++col));
  CHECK      (ExprType("TM_RESULT:") ==  getSectionExprType   (row,   col));
  CHECK      (                          !getSectionDisplayStr (row, ++col)); // section 1
  CHECK_EQUAL(EV_UTEST,                  getSectionCellObjType(row,   col));
  CHECK      (                          !getSectionDisplayStr (row, ++col));
  CHECK      (                          !getSectionExpr       (row,   col));
  CHECK_EQUAL("UTest_1",                 getSectionDisplayStr (row, ++col)); // section 2
  CHECK_EQUAL(EV_UTEST,                  getSectionCellObjType(row,   col));
  CHECK_EQUAL("TM_NOTEST",               getSectionDisplayStr (row, ++col));
  CHECK      (                          !getSectionDisplayStr (row, ++col)); // extra section
  CHECK_EQUAL(EV_UTEST,                  getSectionCellObjType(row,   col));
  CHECK      (                          !getSectionDisplayStr (row, ++col));

  row = 2; col = 0; // extra row
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT,  getSectionCellType  (row,   col)); // section 0
  CHECK      (                          !getSectionDisplayStr(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getSectionCellType  (row, ++col));
  CHECK      (                          !getSectionDisplayStr(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, getSectionCellType  (row, ++col)); // section 1
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, getSectionCellType  (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT,  getSectionCellType  (row, ++col)); // section 2
  CHECK      (                          !getSectionDisplayStr(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getSectionCellType  (row, ++col));
  CHECK      (                          !getSectionDisplayStr(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, getSectionCellType  (row, ++col)); // extra section
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, getSectionCellType  (row, ++col));
}

//-----------------------------------------------------------------------------
TEST(AttributeTable)
{
  CHECK_EQUAL(3, ctest->GetMaxNumAttrCellCols());
  CHECK_EQUAL(2, ctest->GetNumAttrCellRows());

  int row = 0; // title row
  int col = 0;
  CHECK_EQUAL(ctest->GetSectionName(0),  getAttrDisplayStr(row,   col)); // section 0
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getAttrCellType  (row,   col));
  CHECK_EQUAL(ctest->GetSectionName(1),  getAttrDisplayStr(row, ++col)); // section 1
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getAttrCellType  (row,   col));
  CHECK_EQUAL(ctest->GetSectionName(2),  getAttrDisplayStr(row, ++col)); // section 2
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL,   getAttrCellType  (row,   col));

  row = 1; col = 0;
  CHECK      (                          !getAttrDisplayStr(row,   col)); // section 0
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getAttrCellType  (row,   col));
  CHECK      (                          !getAttrDisplayStr(row, ++col)); // section 1
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getAttrCellType  (row,   col));
  CHECK      (                          !getAttrDisplayStr(row, ++col)); // section 2
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getAttrCellType  (row,   col));
}

//-----------------------------------------------------------------------------
TEST(DigitalTimingTable)
{
  CHECK_EQUAL(4,    ctest->GetNumDigitalCellRows());
  CHECK_EQUAL(8,    ctest->GetMaxNumDigitalCellCols());
  CHECK_EQUAL(true, ctest->GetDisplayPeriod());

  int row = 0; // title row
  int col = 0;
  CHECK_EQUAL("Section",        getDigitalDisplayStr(row,   col));
  CHECK_EQUAL("Digital Setup",  getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("Waveform Ref",   getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("Primary Period", getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("Clk Type",       getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("User Value",     getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("Actual",         getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("Error",          getDigitalDisplayStr(row, ++col));

  // PatSetup1 T0
  row = 1; col = 0;
  CHECK_EQUAL(ctest->GetSectionName(0),  getDigitalDisplayStr(row,   col));
  CHECK_EQUAL(psetup_1->GetName(),       getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("WFT1",                    getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("on",                      getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("T0",                      getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("200ns",                   getDigitalDisplayStr(row, ++col, true));
  CHECK_EQUAL(psetup_1->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ACTUAL)->DisplayCell(),
                                         getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL(psetup_1->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ERROR)->DisplayCell(),
                                         getDigitalDisplayStr(row, ++col));

  col = 0;
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getDigitalCellType   (row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT,  getDigitalCellType   (row, ++col));
  CHECK_EQUAL(EV_PAT_SETUP,              getDigitalCellObjType(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::BOOL,    getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getDigitalCellType   (row, ++col));

  // MSDI_OddEven T0
  row = 2; col = 0;
  CHECK_EQUAL(ctest->GetSectionName(2),  getDigitalDisplayStr(row,   col));
  CHECK_EQUAL(psetup->GetName(),         getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("WFT0",                    getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("on",                      getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("T0",                      getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("50ns",                    getDigitalDisplayStr(row, ++col, true));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ACTUAL)->DisplayCell(),
                                         getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ERROR)->DisplayCell(),
                                         getDigitalDisplayStr(row, ++col));
  col = 0;
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getDigitalCellType   (row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT,  getDigitalCellType   (row, ++col));
  CHECK_EQUAL(EV_PAT_SETUP,              getDigitalCellObjType(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::BOOL,    getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,  getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getDigitalCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    getDigitalCellType   (row, ++col));

  // MSDI_OddEven C0
  row = 3; col = 0;
  CHECK      (                           !getDigitalDisplayStr(row,   col));
  CHECK      (                           !getDigitalDisplayStr(row, ++col));
  CHECK      (                           !getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("on",                       getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("C0",                       getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL("25ns",                     getDigitalDisplayStr(row, ++col, true));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::C0, EV_TS_ACTUAL)->DisplayCell(),
                                          getDigitalDisplayStr(row, ++col));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::C0, EV_TS_ERROR)->DisplayCell(),
                                          getDigitalDisplayStr(row, ++col));
  col = 0;
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL,  getDigitalCellType(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL,  getDigitalCellType(row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL,  getDigitalCellType(row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::BOOL,     getDigitalCellType(row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING,   getDigitalCellType(row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,     getDigitalCellType(row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,     getDigitalCellType(row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,     getDigitalCellType(row, ++col));

  // set tests

  col = 3; // Prim
  CHECK      (ctest->SetDigitalCellValue(1, col, "off"));
  CHECK      (ctest->SetDigitalCellValue(2, col, "off"));
  CHECK      (ctest->SetDigitalCellValue(3, col, "off"));
  CHECK_EQUAL("off", getDigitalDisplayStr(1, col));
  CHECK_EQUAL("off", getDigitalDisplayStr(2, col));
  CHECK_EQUAL("off", getDigitalDisplayStr(3, col));

  ctest->SetAllDigitalPrimary(true);
  CHECK_EQUAL("on",  getDigitalDisplayStr(1, col));
  CHECK_EQUAL("on",  getDigitalDisplayStr(2, col));
  CHECK_EQUAL("on",  getDigitalDisplayStr(3, col));

  col = 5; // User Value
  CHECK      (ctest->SetDigitalCellValue(1, col, "20ns"));
  CHECK      (ctest->SetDigitalCellValue(2, col, "30ns"));
  CHECK      (ctest->SetDigitalCellValue(3, col, "40ns"));
  CHECK_EQUAL("20ns", getDigitalDisplayStr(1, col, true));
  CHECK_EQUAL("30ns", getDigitalDisplayStr(2, col, true));
  CHECK_EQUAL("40ns", getDigitalDisplayStr(3, col, true));

  // other APIs
  CHECK(ctest->IsPrimaryDigitalCell(3));
  CHECK(ctest->IsUserValDigitalCell(5));
}

//-----------------------------------------------------------------------------
TEST(InstrumentTimingTable)
{
  CHECK_EQUAL(4,    ctest->GetNumInstrCellRows());
  CHECK_EQUAL(9,    ctest->GetMaxNumInstrCellCols());
  CHECK_EQUAL(true, ctest->GetDisplayPeriod());

  int row = 0; // title row
  int col = 0;
  CHECK_EQUAL("Section",         getInstrDisplayStr(row,   col));
  CHECK_EQUAL("Digital Setup",   getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Tag",             getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Instrument Pins", getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Primary Period",  getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Clk Type",        getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("User Value",      getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Actual",          getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Error",           getInstrDisplayStr(row, ++col));

  // PatSetup1
  row = 1; col = 0;
  CHECK_EQUAL(ctest->GetSectionName(0), getInstrDisplayStr(row,   col));
  CHECK_EQUAL(psetup_1->GetName(),      getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Row0",                   getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("ABeven+ABodd",           getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("off",                    getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("T0",                     getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("2GHz",                   getInstrDisplayStr(row, ++col));
  CHECK_EQUAL(psetup_1->GetInstrumentRowExpr(0, EV_IR_T0_ACTUAL)->DisplayCell(),
                                        getInstrDisplayStr(row, ++col));
  CHECK_EQUAL(psetup_1->GetInstrumentRowExpr(0, EV_IR_T0_ERROR)->DisplayCell(),
                                        getInstrDisplayStr(row, ++col));
  col = 0;
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getInstrCellType   (row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, getInstrCellType   (row, ++col));
  CHECK_EQUAL(EV_PAT_SETUP,             getInstrCellObjType(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::BOOL,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));

  row = 2; col = 0;
  CHECK_EQUAL(ctest->GetSectionName(0), getInstrDisplayStr(row,   col));
  CHECK_EQUAL(psetup_1->GetName(),      getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("IRow1",                  getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("Abus+Bbus",              getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("on",                     getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("T0",                     getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("100MHz",                 getInstrDisplayStr(row, ++col));
  CHECK_EQUAL(psetup_1->GetInstrumentRowExpr(1, EV_IR_T0_ACTUAL)->DisplayCell(),
                                        getInstrDisplayStr(row, ++col));
  CHECK_EQUAL(psetup_1->GetInstrumentRowExpr(1, EV_IR_T0_ERROR)->DisplayCell(),
                                        getInstrDisplayStr(row, ++col));

  // MSDI_OddEven
  row = 3; col = 0;
  CHECK_EQUAL(ctest->GetSectionName(2), getInstrDisplayStr(row,   col));
  CHECK_EQUAL(psetup->GetName(),        getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("InstrRow1",              getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("ABeven+ABodd",           getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("on",                     getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("T0",                     getInstrDisplayStr(row, ++col));
  CHECK_EQUAL("100MHz",                 getInstrDisplayStr(row, ++col));
  CHECK_EQUAL(psetup->GetInstrumentRowExpr(0, EV_IR_T0_ACTUAL)->DisplayCell(),
                                        getInstrDisplayStr(row, ++col));
  CHECK_EQUAL(psetup->GetInstrumentRowExpr(0, EV_IR_T0_ERROR)->DisplayCell(),
                                        getInstrDisplayStr(row, ++col));
  col = 0;
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getInstrCellType   (row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, getInstrCellType   (row, ++col));
  CHECK_EQUAL(EV_PAT_SETUP,             getInstrCellObjType(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::BOOL,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getInstrCellType   (row, ++col));
  
  // set tests

  col = 4; // Prim
  CHECK      (ctest->SetInstrCellValue(1, col, "on"));
  CHECK      (ctest->SetInstrCellValue(2, col, "off"));
  CHECK      (ctest->SetInstrCellValue(3, col, "off"));
  CHECK_EQUAL("on",  getInstrDisplayStr(1, col));
  CHECK_EQUAL("off", getInstrDisplayStr(2, col));
  CHECK_EQUAL("off", getInstrDisplayStr(3, col));

  ctest->SetAllInstrPrimary(true);
  CHECK_EQUAL("on",  getInstrDisplayStr(1, col));
  CHECK_EQUAL("on",  getInstrDisplayStr(2, col));
  CHECK_EQUAL("on",  getInstrDisplayStr(3, col));

  col = 6; // User Value
  CHECK      (ctest->SetInstrCellValue(1, col, "20ns"));
  CHECK      (ctest->SetInstrCellValue(2, col, "30ns"));
  CHECK      (ctest->SetInstrCellValue(3, col, "40ns"));
  CHECK_EQUAL("20ns", getInstrDisplayStr(1, col));
  CHECK_EQUAL("30ns", getInstrDisplayStr(2, col));
  CHECK_EQUAL("40ns", getInstrDisplayStr(3, col));

  // other APIs
  CHECK(ctest->IsPrimaryInstrCell(4));
  CHECK(ctest->IsUserValInstrCell(6));
}

//-----------------------------------------------------------------------------
TEST(SyncRefTimingTable)
{
  CHECK_EQUAL(2,    ctest->GetNumSyncCellRows());
  CHECK_EQUAL(8,    ctest->GetMaxNumSyncCellCols());
  CHECK_EQUAL(true, ctest->GetDisplayPeriod());

  int row = 0; // title row
  int col = 0;
  CHECK_EQUAL("Section",        getSyncDisplayStr(row,   col));
  CHECK_EQUAL("Digital Setup",  getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("Sync Name",      getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("Primary Period", getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("Clk Type",       getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("User Value",     getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("Actual",         getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("Error",          getSyncDisplayStr(row, ++col));

  row = 1; col = 0;
  CHECK_EQUAL(ctest->GetSectionName(2), getSyncDisplayStr(row,   col));
  CHECK_EQUAL(psetup->GetName(),        getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("SyncRow1",               getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("on",                     getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("A0",                     getSyncDisplayStr(row, ++col));
  CHECK_EQUAL("10MHz",                  getSyncDisplayStr(row, ++col));
  CHECK_EQUAL(psetup->GetSyncTimeSetExpr(0, EV_TS_ACTUAL)->DisplayCell(),
                                        getSyncDisplayStr(row, ++col));
  CHECK_EQUAL(psetup->GetSyncTimeSetExpr(0, EV_TS_ERROR)->DisplayCell(),
                                        getSyncDisplayStr(row, ++col));
  col = 0;
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getSyncCellType   (row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, getSyncCellType   (row, ++col));
  CHECK_EQUAL(EV_PAT_SETUP,             getSyncCellObjType(row,   col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getSyncCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::BOOL,   getSyncCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, getSyncCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getSyncCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getSyncCellType   (row, ++col));
  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,   getSyncCellType   (row, ++col));
  
  // set tests

  col = 3; // Prim
  CHECK      (ctest->SetSyncCellValue(1, col, "off"));
  CHECK_EQUAL("off", getSyncDisplayStr(1, col));

  ctest->SetAllSyncPrimary(true);
  CHECK_EQUAL("on", getSyncDisplayStr(1, col));

  col = 5; // User Value
  CHECK      (ctest->SetSyncCellValue(1, col, "20ns"));
  CHECK_EQUAL("20ns", getDigitalDisplayStr(1, col));

  // other APIs
  CHECK(ctest->IsPrimarySyncCell(3));
  CHECK(ctest->IsUserValSyncCell(5));
}

//-----------------------------------------------------------------------------
TEST(DisplayFrequencyMode)
{
  ctest->SetDisplayPeriod(false);       // set CTest to Frequency mode
  psetup->SetClockingDisplayMode(true); // set PatSetup to Period mode

  // Digital Timing
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ACTUAL, true)->DisplayCell(),
              getDigitalDisplayStr(2, 6));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ERROR, true)->DisplayCell(),
              getDigitalDisplayStr(2, 7));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::C0, EV_TS_ACTUAL, true)->DisplayCell(),
              getDigitalDisplayStr(3, 6));
  CHECK_EQUAL(psetup->GetWaveformRefExpr(0, Clocking::C0, EV_TS_ERROR, true)->DisplayCell(),
              getDigitalDisplayStr(3, 7));

  // Instrument Timing
  CHECK_EQUAL(psetup->GetInstrumentRowExpr(0, EV_IR_T0_ACTUAL, true)->DisplayCell(),
              getInstrDisplayStr(3, 7));
  CHECK_EQUAL(psetup->GetInstrumentRowExpr(0, EV_IR_T0_ERROR, true)->DisplayCell(),
              getInstrDisplayStr(3, 8));

  // Sync Ref Timing
  CHECK_EQUAL(psetup->GetSyncTimeSetExpr(0, EV_TS_ACTUAL, true)->DisplayCell(),
              getSyncDisplayStr(1, 6));
  CHECK_EQUAL(psetup->GetSyncTimeSetExpr(0, EV_TS_ERROR, true)->DisplayCell(),
              getSyncDisplayStr(1, 7));

  psetup->SetClockingDisplayMode(false);
}

//-----------------------------------------------------------------------------
TEST(ExecutionTable)
{
  CHECK_EQUAL(8, ctest->GetMaxNumExecCellCols());
  CHECK_EQUAL(7, ctest->GetNumExecCellRows());
  
  int row = 0; // title row
  int col = 0;
  CHECK_EQUAL(ctest->GetSectionName(0), getExecDisplayStr(row,   col));
  CHECK_EQUAL("Phase",                  getExecDisplayStr(row, ++col));
  CHECK_EQUAL(ctest->GetSectionName(2), getExecDisplayStr(row, ++col));
  CHECK_EQUAL("Phase",                  getExecDisplayStr(row, ++col));
  CHECK_EQUAL("Free",                   getExecDisplayStr(row, ++col));
  CHECK_EQUAL("Duration",               getExecDisplayStr(row, ++col));
  CHECK_EQUAL("Time",                   getExecDisplayStr(row, ++col));
  CHECK_EQUAL("Result",                 getExecDisplayStr(row, ++col));

  row = 1; col = 0;
  CHECK_EQUAL("UTest_0.Block_0",        getExecDisplayStr(row,   col));
  CHECK_EQUAL("1",                      getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));

  row = 2; col = 0;
  CHECK_EQUAL("UTest_0.Block_0",        getExecDisplayStr(row,   col));
  CHECK_EQUAL("3",                      getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));

  row = 3; col = 0;
  CHECK_EQUAL("UTest_0.Block_1",        getExecDisplayStr(row,   col));
  CHECK_EQUAL("1",                      getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));

  row = 4; col = 0;
  CHECK_EQUAL("UTest_0.Block_1",        getExecDisplayStr(row,   col));
  CHECK_EQUAL("3",                      getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));
  CHECK      (                         !getExecDisplayStr(row, ++col));

  row = 5; col = 0;
  CHECK      (                         !getExecDisplayStr(row,   col));
  CHECK      (                         !getExecDisplayStr(row, ++col));
  CHECK_EQUAL("UTest_1.Block_0",        getExecDisplayStr(row, ++col));
  CHECK_EQUAL("1",                      getExecDisplayStr(row, ++col));

  row = 6; col = 0;
  CHECK      (                         !getExecDisplayStr(row,   col));
  CHECK      (                         !getExecDisplayStr(row, ++col));
  CHECK_EQUAL("UTest_1.Block_0",        getExecDisplayStr(row, ++col));
  CHECK_EQUAL("3",                      getExecDisplayStr(row, ++col));
}

//-----------------------------------------------------------------------------
TEST(ExecTableCellType)
{
  int numCols = ctest->GetMaxNumExecCellCols();
  int numRows = ctest->GetNumExecCellRows();

  // row 1 & 4
  for (int row = 1; row < 5; row += 3) {
    for (int col = 0; col < numCols; ++col) {
      UTL_ToolCellData           cellData = ctest->GetExecCellData(row, col);
      UTL_ToolCellInfo::CellType cellType = cellData.GetCellType();
      switch (col) {
        case 0:  // valid name cell
                 CHECK_EQUAL(UTL_ToolCellInfo::OBJECT_SUBOBJECT, cellType);
                 CHECK_EQUAL(EV_UTEST,           cellData.GetObjectType());
                 CHECK_EQUAL("UTest_0",          cellData.GetObject()->GetDisplayName());
                 CHECK_EQUAL((row == 1 ? 0 : 1), cellData.GetSubObjectIndex());
                 break;

        case 2:  // 2 & 3 are empty cells
        case 3:  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, cellType); break;
        case 7:  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    cellType); break;
        default: CHECK_EQUAL(UTL_ToolCellInfo::STRING,  cellType); break;
      }
    }
  }

  int row = 5;
  for (int col = 0; col < numCols; ++col) {
    UTL_ToolCellData           cellData = ctest->GetExecCellData(row, col);
    UTL_ToolCellInfo::CellType cellType = cellData.GetCellType();
    switch (col) {
      case 2:  // valid name cell
               CHECK_EQUAL(UTL_ToolCellInfo::OBJECT_SUBOBJECT, cellType);
               CHECK_EQUAL(EV_UTEST,  cellData.GetObjectType());
               CHECK_EQUAL("UTest_1", cellData.GetObject()->GetDisplayName());
               CHECK_EQUAL(0,         cellData.GetSubObjectIndex());
               break;

      case 0:  // 0 & 1 are empty cells
      case 1:  CHECK_EQUAL(UTL_ToolCellInfo::NO_CELL, cellType); break;
      case 7:  CHECK_EQUAL(UTL_ToolCellInfo::EXPR,    cellType); break;
      default: CHECK_EQUAL(UTL_ToolCellInfo::STRING,  cellType); break;
    }
  }
}

//-----------------------------------------------------------------------------
TEST(ExecTableSectionEnable)
{
  int numCols = ctest->GetMaxNumExecCellCols();
  int numRows = ctest->GetNumExecCellRows();

  for (int row = 0; row < numRows; ++row) {
    for (int col = 0; col < numCols; ++col)
      if (row == 0) // title row
        CHECK_EQUAL(UTL_ToolCellInfo::NO_ATTRIBUTES,
                    ctest->GetExecCellData(row, col).GetCellAttributes());
      else {
        UTL_ToolCellData cellData(ctest->GetExecCellData(row, col));
        switch (cellData.GetCellType()) {
          case UTL_ToolCellInfo::NO_CELL:
            CHECK_EQUAL(UTL_ToolCellInfo::NO_ATTRIBUTES, cellData.GetCellAttributes());
            break;
          case UTL_ToolCellInfo::EXPR:
            CHECK_EQUAL(UTL_ToolCellInfo::OUTPUT_VALUE | UTL_ToolCellInfo::NOT_EDITABLE,
                        cellData.GetCellAttributes());
            break;
          default: // STRING
            CHECK_EQUAL(UTL_ToolCellInfo::NOT_EDITABLE, cellData.GetCellAttributes());
            break;
        }
      }
  }

  CHECK(!ctest->SetExecCellSectionEnable(5, false)); // invalid column to disable
  CHECK( ctest->SetExecCellSectionEnable(2, false)); // disable column 2

  // check col 2 & 3 are disabled for rows not belong to the 2nd section (row 0 - 4)
  int row = 5;
  for (int r = 0; r < row; ++r) {
    for (int col = 0; col < numCols; ++col) {
      UTL_ToolCellData cellData(ctest->GetExecCellData(r, col));
      if (col == 2 || col == 3)
        CHECK(UTL_ToolCellInfo::DISABLED & cellData.GetCellAttributes());
      else
        CHECK((UTL_ToolCellInfo::DISABLED & cellData.GetCellAttributes()) == 0);
    }
  }

  // check all rows of the 2nd section are disabled (row 5 & 6)
  for (int r = row; r < numRows; ++r) {
    for (int col = 0; col < numCols; ++col)
      CHECK(UTL_ToolCellInfo::DISABLED & ctest->GetExecCellData(r, col).GetCellAttributes());
  }
}

//-----------------------------------------------------------------------------
TEST(ExecTableOptions)
{
  EVO_CTest::Options options;

  ctest->GetSerialOptions(options);
  CHECK_EQUAL(2,         options.size());
  CHECK_EQUAL("Off",     options[0]);
  CHECK_EQUAL("On",      options[1]);

  ctest->GetMetricsOptions(options);
  CHECK_EQUAL(3,         options.size());
  CHECK_EQUAL("Off",     options[0]);
  CHECK_EQUAL("On",      options[1]);
  CHECK_EQUAL("Average", options[2]);
}

//-----------------------------------------------------------------------------
TEST(SetSectionTable)
{
  int row = 0;
  int col = 2;
  CHECK      (ctest->SetSectionCellValue(row, col, "NewSection"));
  CHECK_EQUAL("NewSection", getSectionDisplayStr(row, col));

  row = 1; col = 0;
  CHECK      (ctest->SetSectionCellValue(row, col, "UTest_2"));
  CHECK_EQUAL("UTest_2",    getSectionDisplayStr(row, col));

  // setting name to the extra section col adds a new section
  row = 0; col = 6;
  CHECK      (ctest->SetSectionCellValue(row, col, "SectionAdd"));
  CHECK_EQUAL("SectionAdd", getSectionDisplayStr(row, col));
  CHECK_EQUAL(10,           ctest->GetMaxNumSectionCellCols());

  // setting test group to the extra row adds a new test to the section
  row = 2; col = 0;
  CHECK      (ctest->SetSectionCellValue(row, col, "UTest_0"));
  CHECK_EQUAL("UTest_0",    getSectionDisplayStr(row, col));
  CHECK_EQUAL(4,            ctest->GetNumSectionCellRows());
  CHECK_EQUAL("TM_NOTEST",  getSectionDisplayStr(row, col + 1));

  // delete SectionAdd
  col = 6;
  ctest->DeleteSectionCellCol(col);
  CHECK_EQUAL(8,            ctest->GetMaxNumSectionCellCols());
  CHECK      (             !getSectionDisplayStr(0, col));

  // insert SectionAdd2 to col 2
  row = 0; col = 2;
  ctest->InsertSectionCellCol(2, "SectionAdd2");
  CHECK_EQUAL(10,            ctest->GetMaxNumSectionCellCols());
  CHECK_EQUAL("SectionAdd2", getSectionDisplayStr(row, col));
  CHECK_EQUAL("NewSection",  getSectionDisplayStr(row, col + 2));

  // delete UTest_2
  row = 1; col = 0;
  ctest->DeleteSectionCellRow(row, col);
  CHECK_EQUAL(3,            ctest->GetNumSectionCellRows());
  CHECK_EQUAL("UTest_0",    getSectionDisplayStr(row, col));

  // insert UTest_2 to row 1
  ctest->InsertSectionCellRow(row, col, "UTest_2");
  CHECK_EQUAL(4,            ctest->GetNumSectionCellRows());
  CHECK_EQUAL("UTest_2",    getSectionDisplayStr(row,     col));
  CHECK_EQUAL("UTest_0",    getSectionDisplayStr(row + 1, col));
}

//-----------------------------------------------------------------------------
TEST(MoveSetupObject)
{
  CHECK_EQUAL(3,            ctest->GetNumOfSetupObjects(EVT_ON_ENTRY));
  CHECK_EQUAL(2,            ctest->GetNumOfSetupObjects(EVT_ON_EXIT));
  CHECK_EQUAL("EntryFunc0", ctest->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("EntryFunc1", ctest->GetSetupObjectName(EVT_ON_ENTRY, 1));
  CHECK_EQUAL("EntryFunc2", ctest->GetSetupObjectName(EVT_ON_ENTRY, 2));
  CHECK_EQUAL("ExitFunc0",  ctest->GetSetupObjectName(EVT_ON_EXIT, 0));
  CHECK_EQUAL("ExitFunc1",  ctest->GetSetupObjectName(EVT_ON_EXIT, 1));

  ctest->MoveUpSetupObject(EVT_ON_ENTRY, 1, 2);
  CHECK_EQUAL("EntryFunc1", ctest->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("EntryFunc2", ctest->GetSetupObjectName(EVT_ON_ENTRY, 1));
  CHECK_EQUAL("EntryFunc0", ctest->GetSetupObjectName(EVT_ON_ENTRY, 2));

  ctest->MoveDownSetupObject(EVT_ON_ENTRY, 0, 2);
  CHECK_EQUAL("EntryFunc0", ctest->GetSetupObjectName(EVT_ON_ENTRY, 0));
  CHECK_EQUAL("EntryFunc1", ctest->GetSetupObjectName(EVT_ON_ENTRY, 1));
  CHECK_EQUAL("EntryFunc2", ctest->GetSetupObjectName(EVT_ON_ENTRY, 2));

  ctest->MoveUpSetupObject(EVT_ON_EXIT, 1, 1);
  CHECK_EQUAL("ExitFunc1",  ctest->GetSetupObjectName(EVT_ON_EXIT, 0));
  CHECK_EQUAL("ExitFunc0",  ctest->GetSetupObjectName(EVT_ON_EXIT, 1));

  ctest->MoveDownSetupObject(EVT_ON_EXIT, 0, 1);
  CHECK_EQUAL("ExitFunc0",  ctest->GetSetupObjectName(EVT_ON_EXIT, 0));
  CHECK_EQUAL("ExitFunc1",  ctest->GetSetupObjectName(EVT_ON_EXIT, 1));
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

  psetup_1 = static_cast<EVO_PatSetup *>(TR_FindSymbol("PatSetup1", EV_PAT_SETUP));
  if (!psetup_1)
    std::cout << "Cannot find 'PatSetup1'" << std::endl;

  psetup = static_cast<EVO_PatSetup *>(TR_FindSymbol("MSDI_OddEven", EV_PAT_SETUP));
  if (!psetup)
    std::cout << "Cannot find 'MSDI_OddEven'" << std::endl;

  return (ctest && psetup_1 && psetup);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ctest.uno", init, findSymbols);
