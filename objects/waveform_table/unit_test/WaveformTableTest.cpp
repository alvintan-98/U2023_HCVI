////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation   2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <UNO_WaveformTable.h>
#include <object_load.hxx>
#include <TestProg.hxx>

#include <utl_PinML.h>

using namespace std;

namespace {
    const string wtbl1name = "WaveformTable_1";
    const string wtbl2name = "WaveformTable_2";
    FILE *file = 0;

    UNO_WaveformTable *wtbl3 = 0;
    const char *Events = UNO_WaveformRow::EventBasedFormat();
    const char *Entry  = UNO_WaveformRow::EntryEvent();
    const UNO_WaveformRow::WS_Component Drv = UNO_WaveformRow::WSC_DRV;
    const UNO_WaveformRow::WS_Component Cmp = UNO_WaveformRow::WSC_CMP;

    inline UNO_WaveformTable *findObj(const char *wtblName) {
        return static_cast<UNO_WaveformTable *>(TR_FindSymbol(wtblName, EV_UWAVEFORM_TABLE));
    }

    inline const char *displayExpr(const Expr *expr)
        { return (expr ? expr->DisplayCell(ev_ShowValue) : 0); }
}

//-----------------------------------------------------------------------------
TEST(WaveformTable1Testing)
{
    UNO_WaveformTable *wtbl1 = findObj(wtbl1name.c_str());
    CHECK (wtbl1 != NULL);
    if (!wtbl1) return;

    std::cout<<"Got here WSet1"<<std::endl;
    std::cout<<" numRows ="<<wtbl1->GetNumRows()<<std::endl;
    std::cout<<" mainRows="<<wtbl1->GetNumMainRows()<<std::endl;
    std::cout<<" maxMarkEvent"<<wtbl1->GetMaxMarkerEvents()<<std::endl;
    std::cout<<" numClocks"<<wtbl1->GetNumClocks()<<std::endl;
    CHECK_EQUAL (wtbl1->GetNumMainRows(), 3);
    CHECK_EQUAL (wtbl1->GetMaxMarkerEvents(), 4);
    CHECK_EQUAL (wtbl1->GetNumClocks(),1);

    int outPin = utl_PinMCast(UTL::PinM("P000")).GetPgid();
    int p4Pin  = utl_PinMCast(UTL::PinM("P004")).GetPgid();
    int inPin  = utl_PinMCast(UTL::PinM("P008")).GetPgid();
    int bidPin = utl_PinMCast(UTL::PinM("P016")).GetPgid();

    CHECK(wtbl1->ContainsPgid(outPin));
    CHECK(wtbl1->ContainsPgid(p4Pin));
    CHECK(wtbl1->ContainsPgid(inPin));
    CHECK(wtbl1->ContainsPgid(bidPin));

    const UNO_WaveformRow *wrow;
    CHECK((wrow = wtbl1->FindRow(outPin)) != 0);
    if (wrow) std::cout<<" Row: P000 = "<<wrow<<" "<<wrow->GetRowName()<<","<<wrow->GetPinsName()<<std::endl;
    CHECK((wrow = wtbl1->FindRow(p4Pin)) != 0);
    if (wrow) std::cout<<" Row: P004 = "<<wrow<<" "<<wrow->GetRowName()<<","<<wrow->GetPinsName()<<std::endl;
    CHECK((wrow = wtbl1->FindRow(inPin)) != 0);
    if (wrow) std::cout<<" Row: P008 = "<<wrow<<" "<<wrow->GetRowName()<<","<<wrow->GetPinsName()<<std::endl;
    CHECK((wrow = wtbl1->FindRow(bidPin)) != 0);
    if (wrow) std::cout<<" Row: P008 = "<<wrow<<" "<<wrow->GetRowName()<<","<<wrow->GetPinsName()<<std::endl;

    std::cout<<" Row: P000,a = "<<wtbl1->FindRow(outPin,'0')<<std::endl;
    std::cout<<" Row: P004,b = "<<wtbl1->FindRow(p4Pin,'1')<<std::endl;
    std::cout<<" Row: P008,c = "<<wtbl1->FindRow(inPin,'0')<<std::endl;
    std::cout<<" Row: P016,d = "<<wtbl1->FindRow(bidPin,'1')<<std::endl;
}

//-----------------------------------------------------------------------------
TEST(WaveformTable2Testing)
{
    UNO_WaveformTable *wtbl2 = findObj(wtbl2name.c_str());
    CHECK (wtbl2 != NULL);
    if (!wtbl2) return;

	std::cout<<"Got here WSet2"<<std::endl;
	std::cout<<" numRows ="<<wtbl2->GetNumRows()<<std::endl;
	std::cout<<" mainRows="<<wtbl2->GetNumMainRows()<<std::endl;
	std::cout<<" maxMarkEvent"<<wtbl2->GetMaxMarkerEvents()<<std::endl;
	std::cout<<" numClocks"<<wtbl2->GetNumClocks()<<std::endl;

    CHECK_EQUAL (wtbl2->GetNumMainRows(), 0);
    CHECK_EQUAL (wtbl2->GetMaxMarkerEvents(), 0);
    CHECK_EQUAL (wtbl2->GetNumClocks(), 3);

    int inPin = utl_PinMCast(UTL::PinM("P008")).GetPgid();
    int outPin = utl_PinMCast(UTL::PinM("P000")).GetPgid();
    int bidPin = utl_PinMCast(UTL::PinM("P016")).GetPgid();
}

//-----------------------------------------------------------------------------
TEST(BasicAllocation)	 // Simple Allocation test.
{
	int nWSets  = EV_CURTP->GetNumWaveformTables();
    UNO_WaveformTable *wtbl1 = new(BASE_SHMINFO) UNO_WaveformTable("wavesetAllocTest");
	int nWSets1 = EV_CURTP->GetNumWaveformTables();
    UNO_WaveformTable *wtbl2 = new(BASE_SHMINFO) UNO_WaveformTable("wavesetAllocTest2");
	int nWSets2 = EV_CURTP->GetNumWaveformTables();
    CHECK (wtbl1 != 0);
    CHECK (nWSets1 > nWSets);
    if (wtbl1 == 0) return;

    CHECK (wtbl2 != 0);
    CHECK (nWSets2 > nWSets1);
    if (wtbl2 == 0) return;

    int allocId1 (wtbl1->GetUid());
    int allocId2 (wtbl2->GetUid());
	std::cout<<"WaveSets:"<<nWSets<<", "<<nWSets1<<", "<<nWSets2<<", id="<<allocId1<<", "<<allocId2<<std::endl;
    CHECK (nWSets1+1 == nWSets2);
    CHECK (wtbl1 == EV_CURTP->GetWaveformTable(allocId1));
    CHECK (wtbl2 == EV_CURTP->GetWaveformTable(allocId2));
    CHECK (allocId1 == EV_CURTP->AllocateWaveformTableId(*wtbl1));
    CHECK (allocId2 == EV_CURTP->AllocateWaveformTableId(*wtbl2));
    CHECK (nWSets2 == EV_CURTP->GetNumWaveformTables());

    UNO_WaveformRow *wrows1r1 = wtbl1->AppendMainRow();
    wrows1r1->SetRowName("TestRow1");

    CHECK_EQUAL("TestRow1", wrows1r1->GetRowName());
    wrows1r1->SetRowName(0); // generate default name
    CHECK_EQUAL("WTR1",     wrows1r1->GetRowName());

    wrows1r1->SetIOFormat(0); // clear
    CHECK_EQUAL(UNWF_IO_INVALID, wrows1r1->GetIOVariation(false));
}

//-----------------------------------------------------------------------------
TEST(Ascii)
{
    BaseSymbol *wtbl1 = findObj(wtbl1name.c_str());
    CHECK(wtbl1);
    if (!wtbl1) return;

    // remove the previous file
    unlink("save.uno");

    // save to a file
    ObjectProcess::StandAloneSaving("save.uno", wtbl1);

    // compare the saved file ignoring the first line
    CHECK(system("diff -I Unison: tc_waveformtable.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(CopyConstructor)
{
    // copy WaveformTable_3
    wtbl3 = findObj("WaveformTable_3"); CHECK(wtbl3);
    UNO_WaveformTable *copy3 = new(BASE_SHMINFO) UNO_WaveformTable(*wtbl3); CHECK(copy3);
    copy3->Rename("WaveformTable_3_Copy");

    // copy WaveformTable_5
    UNO_WaveformTable *wtbl5 = findObj("WaveformTable_5"); CHECK(wtbl5);
    UNO_WaveformTable *copy5 = new(BASE_SHMINFO) UNO_WaveformTable(*wtbl5); CHECK(copy5);
    copy5->Rename("WaveformTable_5_Copy");

    // remove the previous file
    unlink("savecopy.uno");

    // save & compare the saved file ignoring the first line
    ObjectProcess::StandAloneSaving("savecopy.uno", copy3);
    CHECK(system("diff -I Unison: copygold.uno savecopy.uno") == 0);
    
    file = fopen("dump.out", "w");
    copy3->DebugDump(file, 0, 0);

    copy3->Destruct();
    copy5->Destruct();
}

//-----------------------------------------------------------------------------
TEST(FormatSet)
{
    wtbl3 = findObj("WaveformTable_3"); CHECK(wtbl3);
    UNO_FormatSet *fset1 = (UNO_FormatSet *)TR_FindSymbol("FormatSet_1", EV_FORMAT_SET);
    CHECK(fset1);
    if (!wtbl3 || !fset1) return;

    CHECK_EQUAL("LTXC_Formats", wtbl3->GetDefaultFormatSet()->GetName());
    CHECK_EQUAL(2,              wtbl3->GetNumFormatSets());
    CHECK_EQUAL(fset1,          wtbl3->GetFormatSet(0));
    CHECK_EQUAL("AllIns",       displayExpr(wtbl3->GetFormatSetPins(0)));
    CHECK_EQUAL(fset1,          wtbl3->GetFormatSet(1));
    CHECK_EQUAL("AllOuts",      displayExpr(wtbl3->GetFormatSetPins(1)));

    CHECK(wtbl3->DeleteFormatSet(0));
    CHECK_EQUAL(1,              wtbl3->GetNumFormatSets());
    CHECK_EQUAL(fset1,          wtbl3->GetFormatSet(0));
    CHECK_EQUAL("AllOuts",      displayExpr(wtbl3->GetFormatSetPins(0)));

    ConstCharPtrArray names;
    CHECK_EQUAL(UNO_WaveformTable::Valid,
                wtbl3->GetFormatSelections(0, wtbl3->GetSectionFormatType(Drv), EV_ALL_FORMATS, names));
    CHECK(names.LargestDefined() >= 4);
    CHECK_EQUAL("NRZ",  names[0]);
    CHECK_EQUAL("RZ",   names[1]);
    CHECK_EQUAL("RO",   names[2]);
    CHECK_EQUAL("Low",  names[3]);
    CHECK_EQUAL("High", names[4]);

    wtbl3->SetDefaultFormatSet(""); // clear default: gets no default FormatSet warning
    CHECK(!wtbl3->GetDefaultFormatSet());

    names.Zap();
    CHECK_EQUAL(UNO_WaveformTable::NotDefined,
                wtbl3->GetFormatSelections(0, wtbl3->GetSectionFormatType(Drv), EV_ALL_FORMATS, names));
    CHECK_EQUAL(0, names.LargestDefined() + 1);

    const char *dflt = "LTXC_Formats";
    wtbl3->SetDefaultFormatSet(dflt);
    CHECK_EQUAL(dflt, wtbl3->GetDefaultFormatSetName());

    int index = 1;
    CHECK_EQUAL(index,          wtbl3->AddFormatSet("FormatSet_1"));
    CHECK_EQUAL(true,           wtbl3->SetFormatSetPins(index, "AllIns"));
    CHECK_EQUAL(2,              wtbl3->GetNumFormatSets());
    CHECK_EQUAL(fset1,          wtbl3->GetFormatSet(index));
    CHECK_EQUAL("AllIns",       displayExpr(wtbl3->GetFormatSetPins(index)));

    const UNO_WaveformRow *row = wtbl3->GetWaveformRow(0); CHECK(row);
    CHECK_EQUAL(dflt, row->GetFormatSet()->GetName());
}

//-----------------------------------------------------------------------------
TEST(AliasMap)
{
    UNO_AliasMap *amap1 = (UNO_AliasMap *)TR_FindSymbol("AliasMap_1", EV_ALIAS_MAP);
    CHECK(amap1);
    if (!wtbl3 || !amap1) return;

    CHECK_EQUAL("LTXC_DigMap", wtbl3->GetDefaultAliasMap()->GetName());
    CHECK_EQUAL(1,             wtbl3->GetNumAliasMaps());
    CHECK_EQUAL(amap1,         wtbl3->GetAliasMap(0));
    CHECK_EQUAL("AllIns",      displayExpr(wtbl3->GetAliasMapPins(0)));

    CHECK(wtbl3->DeleteAliasMap(0));
    CHECK_EQUAL(0,             wtbl3->GetNumAliasMaps());

    wtbl3->SetDefaultAliasMap(""); // clear default: gets no default AliasMap warning
    CHECK(!wtbl3->GetDefaultAliasMap());

    bool multiple;
    CHECK(!wtbl3->GetRowAliasMap(0, multiple));
    CHECK(!multiple);

    const char *dflt = "LTXC_DigMap";
    wtbl3->SetDefaultAliasMap(dflt);
    CHECK_EQUAL(dflt, wtbl3->GetDefaultAliasMapName());

    int index = 0;
    CHECK_EQUAL(index,         wtbl3->AddAliasMap("AliasMap_1"));
    CHECK_EQUAL(true,          wtbl3->SetAliasMapPins(index, "AllIns"));
    CHECK_EQUAL(1,             wtbl3->GetNumAliasMaps());
    CHECK_EQUAL(amap1,         wtbl3->GetAliasMap(index));
    CHECK_EQUAL("AllIns",      displayExpr(wtbl3->GetAliasMapPins(index)));

    const UNO_WaveformRow *row = wtbl3->GetWaveformRow(0); CHECK(row);
    CHECK_EQUAL(dflt, row->GetAliasMap()->GetName());

    CHECK_EQUAL(dflt,     wtbl3->GetRowAliasMap(0, multiple)->GetName());
    CHECK_EQUAL(multiple, false);
    CHECK_EQUAL(amap1,    wtbl3->GetRowAliasMap(1, multiple));
    CHECK_EQUAL(multiple, false);
}

//-----------------------------------------------------------------------------
TEST(MultipleFormatSetAliasMap)
{
    UNO_WaveformTable *wtbl = findObj("WaveformTable_Multi"); CHECK(wtbl);
    if (!wtbl) return;
    
    // test GetFormatSelections
    UNO_WaveformTable::RowFormatSetStatus status;
    ConstCharPtrArray names;
    status = wtbl->GetFormatSelections(0, wtbl->GetSectionFormatType(Drv), EV_ALL_FORMATS, names);
    CHECK_EQUAL(UNO_WaveformTable::MultipleDefined, status);
    CHECK_EQUAL(0,                                  names.LargestDefined() + 1);

    // test GetRowAliasMap
    bool multiple;
    CHECK(!wtbl->GetRowAliasMap(0, multiple));
    CHECK(multiple);
}

//-----------------------------------------------------------------------------
TEST(PeriodData)
{
    UNO_WaveformTable *wtbl2 = findObj(wtbl2name.c_str()); CHECK(wtbl2);
    if (!wtbl2) return;

    // Get
    CHECK_EQUAL("60ns",         displayExpr(wtbl2->GetPeriodExpr(Clocking::T0, UNO_WaveformTable::PeriodInfo::Base)));
    CHECK_EQUAL("60ns",         displayExpr(wtbl2->GetPeriodExpr(Clocking::T0, UNO_WaveformTable::PeriodInfo::Period)));
    CHECK_EQUAL("16.666667MHz", displayExpr(wtbl2->GetPeriodExpr(Clocking::T0, UNO_WaveformTable::PeriodInfo::Freq)));
    CHECK_EQUAL("25ns",         displayExpr(wtbl2->GetPeriodExpr(Clocking::C0, UNO_WaveformTable::PeriodInfo::Base)));
    CHECK_EQUAL("25ns",         displayExpr(wtbl2->GetPeriodExpr(Clocking::C0, UNO_WaveformTable::PeriodInfo::Period)));
    CHECK_EQUAL("40MHz",        displayExpr(wtbl2->GetPeriodExpr(Clocking::C0, UNO_WaveformTable::PeriodInfo::Freq)));
    CHECK_EQUAL("40ns",         displayExpr(wtbl2->GetPeriodExpr(Clocking::C3, UNO_WaveformTable::PeriodInfo::Base)));
    CHECK_EQUAL("40ns",         displayExpr(wtbl2->GetPeriodExpr(Clocking::C3, UNO_WaveformTable::PeriodInfo::Period)));
    CHECK_EQUAL("25MHz",        displayExpr(wtbl2->GetPeriodExpr(Clocking::C3, UNO_WaveformTable::PeriodInfo::Freq)));

    // SetValue
    CHECK(wtbl2->SetPeriodValue(Clocking::T0, "50ns"));
    CHECK_EQUAL("50ns", displayExpr(wtbl2->GetPeriodExpr(Clocking::T0, UNO_WaveformTable::PeriodInfo::Base)));
    CHECK(wtbl2->SetPeriodValue(Clocking::C0, "40ns"));
    CHECK_EQUAL("40ns", displayExpr(wtbl2->GetPeriodExpr(Clocking::C0,  UNO_WaveformTable::PeriodInfo::Base)));

    // Has
    CHECK( wtbl2->HasPeriodValue(Clocking::T0));
    CHECK( wtbl2->HasPeriodValue(Clocking::C0));
    CHECK( wtbl2->HasPeriodValue(Clocking::C1));
    CHECK(!wtbl2->HasPeriodValue(Clocking::C2));
    CHECK( wtbl2->HasPeriodValue(Clocking::C3));
    CHECK(!wtbl2->HasPeriodValue(Clocking::Clock(5)));

    // clear and check value
    CHECK(wtbl2->SetPeriodValue(Clocking::C1, 0));
    CHECK(!wtbl2->HasPeriodValue(Clocking::C1));
    CHECK(wtbl2->SetPeriodValue(Clocking::T0, ""));
    CHECK(!wtbl2->HasPeriodValue(Clocking::T0));

    // check exprs before change
    const Expr *user = wtbl2->GetPeriodExpr(Clocking::C0, UNO_WaveformTable::PeriodInfo::Base);   CHECK(user);
    const Expr *freq = wtbl2->GetPeriodExpr(Clocking::C0, UNO_WaveformTable::PeriodInfo::Freq);   CHECK(freq);
    const Expr *per  = wtbl2->GetPeriodExpr(Clocking::C0, UNO_WaveformTable::PeriodInfo::Period); CHECK(per);
    CHECK_EQUAL("WaveformTable_2.C0",                       user->GetName());
    CHECK_EQUAL("WaveformTable_2.C0Freq",                   freq->GetName());
    CHECK_EQUAL("WaveformTable_2.C0Per",                    per->GetName());
    CHECK_EQUAL("evConvertToFrequency(WaveformTable_2.C0)", freq->GetString());
    CHECK_EQUAL("evConvertToPeriod(WaveformTable_2.C0)",    per->GetString());
}

//-----------------------------------------------------------------------------
TEST(GetRowCell)
{
    UNO_WaveformTable *wtbl1 = findObj(wtbl1name.c_str()); CHECK(wtbl1);
    if (!wtbl1) return;

    int main = 0;
    int sub  = -1;
    CHECK_EQUAL("AllIns",     wtbl1->GetRowCell(UNO_WaveformRow::WS_PINS, main));
    CHECK_EQUAL("AllIns",     displayExpr(wtbl1->GetPinsExpr(main, sub)));
    CHECK_EQUAL("WSR1",       wtbl1->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main));
    CHECK_EQUAL("Unidirect",  wtbl1->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("0, 1, L, -", wtbl1->GetRowCell(UNO_WaveformRow::WS_ALIAS, main));
    CHECK_EQUAL("NRZ",        wtbl1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("EDGE",       wtbl1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL("0s",         displayExpr(wtbl1->GetTimingExpr(main, sub, Drv, 0)));
    CHECK_EQUAL("0ns",        wtbl1->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));
    CHECK_EQUAL("22ns",       displayExpr(wtbl1->GetTimingExpr(main, sub, Drv, 1)));
    CHECK_EQUAL("22.0ns",     wtbl1->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 1));
    CHECK_EQUAL("20ns",       displayExpr(wtbl1->GetTimingExpr(main, sub, Cmp, 0)));
    CHECK_EQUAL("25ns",       displayExpr(wtbl1->GetTimingExpr(main, sub, Cmp, 1)));
    CHECK(!wtbl1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, 0));

    main = 2;
    sub  = 7; // this subrow gets main row's drive section data
    evPS_CellStatus stat;
    CHECK_EQUAL("P023",     wtbl1->GetRowCell(UNO_WaveformRow::WS_PINS, main, sub));
    CHECK_EQUAL("P023",     displayExpr(wtbl1->GetPinsExpr(main, sub)));
    CHECK_EQUAL("WSR3_1",   wtbl1->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main, sub));
    CHECK_EQUAL("Bidirect", wtbl1->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main, sub, &stat));
    CHECK_EQUAL(EV_PS_CELL_VIRGIN,       stat);
    CHECK_EQUAL("H, M, V",  wtbl1->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, sub, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK_EQUAL("RTO",      wtbl1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv, -1, &stat));
    CHECK_EQUAL(EV_PS_CELL_VIRGIN,       stat);
    CHECK_EQUAL("EDGE",     wtbl1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp, -1, &stat));
    CHECK_EQUAL(EV_PS_CELL_USER_DEFINED, stat);
    CHECK_EQUAL("15ns",     displayExpr(wtbl1->GetTimingExpr(main, sub, Drv, 0, &stat)));
    CHECK_EQUAL(EV_PS_CELL_VIRGIN,       stat);
    CHECK_EQUAL("40ns",     displayExpr(wtbl1->GetTimingExpr(main, sub, Drv, 1)));
    CHECK_EQUAL("10ns",     displayExpr(wtbl1->GetTimingExpr(main, sub, Cmp, 0, &stat)));
    CHECK_EQUAL(EV_PS_CELL_USER_DEFINED, stat);
    CHECK_EQUAL("25ns",     displayExpr(wtbl1->GetTimingExpr(main, sub, Cmp, 1)));

    if (!wtbl3) return;
    main = 0;
    sub  = -1;
    CHECK_EQUAL("On",    wtbl3->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, 0));
    CHECK_EQUAL("Data",  wtbl3->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, 1));
    CHECK_EQUAL("Off",   wtbl3->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Cmp, 0));
    CHECK_EQUAL("Data",  wtbl3->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Cmp, 1));
}

//-----------------------------------------------------------------------------
TEST(SetRowCell)
{
    UNO_WaveformTable *wtbl1 = findObj(wtbl1name.c_str()); CHECK(wtbl1);
    if (!wtbl1) return;

    int main = 2;

    CHECK_EQUAL(16, wtbl1->GetNumSubRows(main)); // before pins change
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_PINS, "AllIns", main));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_ROW_NAME, "NewRow", main));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "IOUnidirect", main));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_ALIAS, "MV", main));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_FORMAT, "LOW", main, -1, Drv));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_FORMAT, "Edge", main, -1, Cmp));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "5ns", main, -1, Drv, 0));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "30ns", main, -1, Drv, 1));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "1ns", main, -1, Cmp, 0));
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "10ns", main, -1, Cmp, 1));

    CHECK_EQUAL(8,         wtbl1->GetNumSubRows(main)); // after pins change
    CHECK_EQUAL("AllIns",  wtbl1->GetRowCell(UNO_WaveformRow::WS_PINS, main));
    CHECK_EQUAL("NewRow",  wtbl1->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main));
    CHECK_EQUAL("Unidirect",wtbl1->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("M, V",    wtbl1->GetRowCell(UNO_WaveformRow::WS_ALIAS, main));
    CHECK_EQUAL("LOW",     wtbl1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, -1, Drv));
    CHECK_EQUAL("Edge",    wtbl1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, -1, Cmp));
    CHECK_EQUAL("5ns",     displayExpr(wtbl1->GetTimingExpr(main, -1, Drv, 0)));
    CHECK_EQUAL("30ns",    displayExpr(wtbl1->GetTimingExpr(main, -1, Drv, 1)));
    CHECK_EQUAL("1ns",     displayExpr(wtbl1->GetTimingExpr(main, -1, Cmp, 0)));
    CHECK_EQUAL("10ns",    displayExpr(wtbl1->GetTimingExpr(main, -1, Cmp, 1)));

    // check commas, spaces and duplicates are ignored
    CHECK(wtbl1->SetRowCell(UNO_WaveformRow::WS_ALIAS, "HM, V, MV,", main));
    CHECK_EQUAL("H, M, V", wtbl1->GetRowCell(UNO_WaveformRow::WS_ALIAS, main));
}

//-----------------------------------------------------------------------------
TEST(EventBased)
{
    UNO_WaveformTable *evts1 = findObj("Event_TS1"); CHECK(evts1);
    if (!evts1) return;

    int main  = 0;
    int sub   = -1;
    int entry = 0;
    evPS_CellStatus stat;

    CHECK_EQUAL("AllPins", evts1->GetRowCell(UNO_WaveformRow::WS_PINS, main));
    CHECK      (!evts1->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main, sub, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK_EQUAL(Entry,             evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, entry));
    CHECK_EQUAL("UnknownPrevious", evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, entry));
    CHECK      (!evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Drv, entry, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK_EQUAL(Entry,             evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Cmp, entry));
    CHECK_EQUAL("UnknownPrevious", evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, entry));
    CHECK      (!evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Cmp, entry, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK_EQUAL(Events, evts1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL(Events, evts1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL("D1",   evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Drv, 1));
    CHECK_EQUAL("On",   evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, 1));
    CHECK_EQUAL("0s",   displayExpr(evts1->GetTimingExpr(main, sub, Drv, 1)));
    CHECK_EQUAL("D2",   evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Drv, 2));
    CHECK_EQUAL("Data", evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, 2));
    CHECK_EQUAL("10ns", displayExpr(evts1->GetTimingExpr(main, sub, Drv, 2)));
    CHECK_EQUAL("C1",   evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Cmp, 1));
    CHECK_EQUAL("Off",  evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 1));
    CHECK_EQUAL("0s",   displayExpr(evts1->GetTimingExpr(main, sub, Cmp, 1)));
    CHECK_EQUAL("C2",   evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Cmp, 2));
    CHECK_EQUAL("Data", evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 2));
    CHECK_EQUAL("50ns", displayExpr(evts1->GetTimingExpr(main, sub, Cmp, 2)));

    sub = 16; // this subrow gets main row's drive section data
    CHECK_EQUAL("P016",  evts1->GetRowCell(UNO_WaveformRow::WS_PINS, main, sub));
    CHECK      (!evts1->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main, sub, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK_EQUAL(Entry,             evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, entry));
    CHECK_EQUAL("UnknownPrevious", evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, entry));
    CHECK      (!evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Drv, entry, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK      (!evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Cmp, entry, &stat));
    CHECK_EQUAL(EV_PS_CELL_NONEDITABLE, stat);
    CHECK_EQUAL(Events,            evts1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL(Events,            evts1->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL(Entry,             evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Cmp, 0));
    CHECK_EQUAL("UnknownPrevious", evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 0));
    CHECK_EQUAL("D1",              evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Drv, 1));
    CHECK_EQUAL("On",              evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, 1));
    CHECK_EQUAL("0s",              displayExpr(evts1->GetTimingExpr(main, sub, Drv, 1)));
    CHECK_EQUAL("D2",              evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Drv, 2));
    CHECK_EQUAL("Data",            evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, 2));
    CHECK_EQUAL("10ns",            displayExpr(evts1->GetTimingExpr(main, sub, Drv, 2)));
    CHECK_EQUAL("C1",              evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Cmp, 1));
    CHECK_EQUAL("Data",            evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 1));
    CHECK_EQUAL("60ns",            displayExpr(evts1->GetTimingExpr(main, sub, Cmp, 1)));

    // change entry state
    sub = 0;
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "0s", main, sub, Cmp, 0)); // not allowed
    CHECK(evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, "On", main, sub, Cmp, 0));
    CHECK_EQUAL("On",   evts1->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 0));
    CHECK_EQUAL("P000", evts1->GetRowCell(UNO_WaveformRow::WS_PINS, main, sub));

    // clear default format set does not get an error for only event based is used
    CHECK(evts1->SetDefaultFormatSet(""));
    CHECK(!evts1->HasErrors());
}

//-----------------------------------------------------------------------------
TEST(APIsForGUI)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4"); CHECK(wtbl4);
    if (!wtbl4) return;

    int main = 0;
    CHECK(wtbl4->ContainsPinGroup(main));
    CHECK(wtbl4->HasSection(main, 0, Drv));
    CHECK(wtbl4->HasSection(main, 0, Cmp));
    CHECK_EQUAL(3,         wtbl4->GetMaxMarkerEvents());
    CHECK_EQUAL(2,         wtbl4->GetNumMarkerEvents(main, -1, Drv));
    CHECK_EQUAL(2,         wtbl4->GetNumMarkerEvents(main, -1, Cmp));
    CHECK_EQUAL(2,         wtbl4->GetNumMarkerEvents(main,  0, Cmp));
    CHECK_EQUAL(2,         wtbl4->GetNumMarkerEvents(main,  1, Cmp));
    CHECK_EQUAL(16,        wtbl4->GetNumSubRows(main));
    CHECK_EQUAL("0, 1, D", wtbl4->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, -1, Drv));
    CHECK_EQUAL("L, H, R", wtbl4->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, -1, Cmp));

    BaseSymbol   *obj    = TR_FindSymbol("MPSA", EV_PAT_SETUP); CHECK(obj);
    EVO_PatSetup *psetup = (EVO_PatSetup *)obj;

    WaveformData wave;
    wtbl4->GetWaveform(0, -1, Drv, psetup, wave);
    CHECK_EQUAL(3,            wave.GetNumDrive());
    CHECK_EQUAL(0,            wave.GetNumCompare());
    CHECK(                   !wave.GetDriveTiming(0));
    CHECK_EQUAL("0s",         wave.GetDriveTiming(1));
    CHECK_EQUAL("10ns",       wave.GetDriveTiming(2));
    CHECK_EQUAL(UTL_XCARE,    wave.GetDriveEvent(0)); // entry
    CHECK_EQUAL(UTL_DR_P,     wave.GetDriveEvent(1));
    CHECK_EQUAL(UTL_DR_D,     wave.GetDriveEvent(2));
    CHECK(                   !wave.GetT0());
    CHECK_EQUAL("200ns",      wave.GetCn());
    CHECK_EQUAL(TR_NO_FLOAT,  wave.GetDriveValue(0));
    CHECK_EQUAL(0.0,          wave.GetDriveValue(1));
    CHECK_CLOSE(1.0e-8,       wave.GetDriveValue(2), 0.00001);
    CHECK_CLOSE(TR_NO_FLOAT,  wave.GetT0Value(),     0.00001);
    CHECK_CLOSE(2.0e-7,       wave.GetCnValue(),     0.00001);

    wtbl4->GetWaveform(0, -1, Cmp, psetup, wave);
    CHECK_EQUAL(2,            wave.GetNumDrive());
    CHECK_EQUAL(2,            wave.GetNumCompare());
    CHECK(                   !wave.GetDriveTiming(0));
    CHECK_EQUAL("0s",         wave.GetDriveTiming(1));
    CHECK(                   !wave.GetCompareTiming(0));
    CHECK_EQUAL("50ns",       wave.GetCompareTiming(1));
    CHECK_EQUAL(UTL_XCARE,    wave.GetDriveEvent(0));   // entry
    CHECK_EQUAL(UTL_DR_OFF,   wave.GetDriveEvent(1));
    CHECK_EQUAL(UTL_NO_STATE, wave.GetCompareEvent(0)); // entry
    CHECK_EQUAL(UTL_CP_D,     wave.GetCompareEvent(1));
    CHECK(                   !wave.GetT0());
    CHECK_EQUAL("200ns",      wave.GetCn());
    CHECK_EQUAL(TR_NO_FLOAT,  wave.GetDriveValue(0));
    CHECK_EQUAL(0.0,          wave.GetDriveValue(1));
    CHECK_EQUAL(TR_NO_FLOAT,  wave.GetCompareValue(0));
    CHECK_CLOSE(5.0e-8,       wave.GetCompareValue(1), 0.00001);
    CHECK_CLOSE(TR_NO_FLOAT,  wave.GetT0Value(),       0.00001);
    CHECK_CLOSE(2.0e-7,       wave.GetCnValue(),       0.00001);

    if (file) wave.DebugDump(file);

    // has T0
    UNO_WaveformTable *wtbl5 = findObj("WaveformTable_5"); CHECK(wtbl5);
    wtbl5->GetWaveform(0, -1, Drv, psetup, wave);
    CHECK_EQUAL("100ns",      wave.GetT0());
    CHECK      (             !wave.GetCn());
    CHECK_CLOSE(1.0e-7,       wave.GetT0Value(),     0.00001);
    CHECK_CLOSE(TR_NO_FLOAT,  wave.GetCnValue(),     0.00001);

    CHECK_CLOSE(1.0e-7,       wtbl5->GetMaxPeriod(psetup, 1), 0.00001);
}

//-----------------------------------------------------------------------------
TEST(TimingExprName)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4"); CHECK(wtbl4);
    if (!wtbl4) return;

    int main = 0;
    UNO_WaveformRow::EventExprArr drvArr, cmpArr;
    const UNO_WaveformRow *row = wtbl4->GetWaveformRow(main); CHECK(row);
    row->GetEventExprs(Drv, drvArr);
    row->GetEventExprs(Cmp, cmpArr);
    CHECK_EQUAL(3,                                   drvArr.size());
    CHECK_EQUAL(3,                                   cmpArr.size());
    CHECK_EQUAL("WaveformTable_4.Row1.Drive.On",     drvArr[1].second->GetLastAliasName());
    CHECK_EQUAL("0s",                                drvArr[1].second->DisplayCell(ev_ShowValue));
    CHECK_EQUAL("WaveformTable_4.Row1.Drive.Data",   drvArr[2].second->GetLastAliasName());
    CHECK_EQUAL("10ns",                              drvArr[2].second->DisplayCell(ev_ShowValue));
    CHECK_EQUAL("WaveformTable_4.Row1.Compare.Off",  cmpArr[1].second->GetLastAliasName());
    CHECK_EQUAL("0s",                                cmpArr[1].second->DisplayCell(ev_ShowValue));
    CHECK_EQUAL("WaveformTable_4.Row1.Compare.Data", cmpArr[2].second->GetLastAliasName());
    CHECK_EQUAL("50ns",                              cmpArr[2].second->DisplayCell(ev_ShowValue));

    // changing IOType keeps the matching event timing exprs
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "IONone", main));
    CHECK_EQUAL("Unidirect",wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main, -1, Drv));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main, -1, Cmp));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main,  0, Cmp));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main,  1, Cmp));
    CHECK_EQUAL("10ns",   displayExpr(wtbl4->GetTimingExpr(main, -1, Drv, 0)));
    CHECK_EQUAL("50ns",   displayExpr(wtbl4->GetTimingExpr(main, -1, Cmp, 0)));
    CHECK_EQUAL("25ns",   displayExpr(wtbl4->GetTimingExpr(main, 0, Cmp, 0)));

    // change row name & check expr names are updated
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_ROW_NAME, "Row100", main));
    Expr *expr = new(BASE_SHMINFO) Expr;
    expr->Change("WaveformTable_4.Row100.Drive.On");
    CHECK_EQUAL("0s",   expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Row100.Drive.Data");
    CHECK_EQUAL("10ns", expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Row100.Compare.Off");
    CHECK_EQUAL("0s",   expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Row100.Compare.Data");
    CHECK_EQUAL("50ns", expr->DisplayCell(ev_ShowValue));

    // check changing back IOType reuses the previous exprs
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "IOBidirect", main));
    CHECK_EQUAL("Bidirect", wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL(2,            wtbl4->GetNumMarkerEvents(main, -1, Drv));
    CHECK_EQUAL(2,            wtbl4->GetNumMarkerEvents(main, -1, Cmp));
    CHECK_EQUAL(2,            wtbl4->GetNumMarkerEvents(main,  0, Cmp));
    CHECK_EQUAL(2,            wtbl4->GetNumMarkerEvents(main,  1, Cmp));
    expr->Change("WaveformTable_4.Row100.Drive.On");
    CHECK_EQUAL("0s",   expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Row100.Drive.Data");
    CHECK_EQUAL("10ns", expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Row100.Compare.Off");
    CHECK_EQUAL("0s",   expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Row100.Compare.Data");
    CHECK_EQUAL("50ns", expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Sub1.Compare.Off");
    CHECK_EQUAL("10ns", expr->DisplayCell(ev_ShowValue));
    expr->Change("WaveformTable_4.Sub1.Compare.Data");
    CHECK_EQUAL("25ns", expr->DisplayCell(ev_ShowValue));

    // change back the row name & iotype for next tests
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_ROW_NAME, "Row1",   main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "IONone", main));
}

//-----------------------------------------------------------------------------
TEST(GetWaveformEventBased)
{
    UNO_WaveformTable *evts1 = findObj("Event_TS1"); CHECK(evts1);
    if (!evts1) return;

    WaveformData wave;
    int main = 0;
    int sub  = -1;

    evts1->GetWaveform(main, sub, Drv, 0, wave);
    CHECK_EQUAL(3,            wave.GetNumDrive());
    CHECK_EQUAL(0,            wave.GetNumCompare());
    CHECK(                   !wave.GetDriveTiming(0));
    CHECK_EQUAL("0s",         wave.GetDriveTiming(1));
    CHECK_EQUAL("10ns",       wave.GetDriveTiming(2));
    CHECK_EQUAL(UTL_XCARE,    wave.GetDriveEvent(0));   // entry
    CHECK_EQUAL(UTL_DR_P,     wave.GetDriveEvent(1));
    CHECK_EQUAL(UTL_DR_D,     wave.GetDriveEvent(2));
    CHECK_EQUAL("100ns",      wave.GetT0());
    CHECK(                   !wave.GetCn());

    evts1->GetWaveform(main, sub, Cmp, 0, wave);
    CHECK_EQUAL(2,            wave.GetNumDrive());
    CHECK_EQUAL(2,            wave.GetNumCompare());
    CHECK(                   !wave.GetDriveTiming(0));
    CHECK_EQUAL("0s",         wave.GetDriveTiming(1));
    CHECK(                   !wave.GetCompareTiming(0));
    CHECK_EQUAL("50ns",       wave.GetCompareTiming(1));
    CHECK_EQUAL(UTL_XCARE,    wave.GetDriveEvent(0));   // entry
    CHECK_EQUAL(UTL_DR_OFF,   wave.GetDriveEvent(1));
    CHECK_EQUAL(UTL_NO_STATE, wave.GetCompareEvent(0)); // entry
    CHECK_EQUAL(UTL_CP_D,     wave.GetCompareEvent(1));
    CHECK_EQUAL("100ns",      wave.GetT0());
    CHECK(                   !wave.GetCn());

    sub = 16; // P016

    evts1->GetWaveform(main, sub, Drv, 0, wave); // drive is from the main row
    CHECK_EQUAL(3,            wave.GetNumDrive());
    CHECK_EQUAL(0,            wave.GetNumCompare());
    CHECK(                   !wave.GetDriveTiming(0));
    CHECK_EQUAL("0s",         wave.GetDriveTiming(1));
    CHECK_EQUAL("10ns",       wave.GetDriveTiming(2));
    CHECK_EQUAL(UTL_XCARE,    wave.GetDriveEvent(0));   // entry
    CHECK_EQUAL(UTL_DR_P,     wave.GetDriveEvent(1));
    CHECK_EQUAL(UTL_DR_D,     wave.GetDriveEvent(2));
    CHECK_EQUAL("100ns",      wave.GetT0());
    CHECK(                   !wave.GetCn());

    evts1->GetWaveform(main, sub, Cmp, 0, wave);
    CHECK_EQUAL(1,            wave.GetNumDrive());
    CHECK_EQUAL(2,            wave.GetNumCompare());
    CHECK(                   !wave.GetDriveTiming(0));
    CHECK(                   !wave.GetCompareTiming(0));
    CHECK_EQUAL("60ns",       wave.GetCompareTiming(1));
    CHECK_EQUAL(UTL_XCARE,    wave.GetDriveEvent(0));   // entry
    CHECK_EQUAL(UTL_NO_STATE, wave.GetCompareEvent(0)); // entry
    CHECK_EQUAL(UTL_CP_D,     wave.GetCompareEvent(1));
    CHECK_EQUAL("100ns",      wave.GetT0());
    CHECK(                   !wave.GetCn());
}

//-----------------------------------------------------------------------------
TEST(GetEventExprsFormatBased)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4"); CHECK(wtbl4);
    if (!wtbl4) return;

    int main = 0;
    UNO_WaveformRow::EventExprArr arr;
    const UNO_WaveformRow *row = wtbl4->GetWaveformRow(main); CHECK(row);

    row->GetEventExprs(Drv, arr);
    CHECK_EQUAL(2,          arr.size());
    CHECK_EQUAL(UTL_DR_P,   arr[0].first); // entry
    CHECK      (           !arr[0].second);
    CHECK_EQUAL(UTL_DR_D,   arr[1].first);
    CHECK_EQUAL("10ns",     arr[1].second->DisplayCell(ev_ShowValue));

    row->GetEventExprs(Cmp, arr);
    CHECK_EQUAL(2,          arr.size());
    CHECK_EQUAL(UTL_DR_OFF, arr[0].first); // entry
    CHECK      (           !arr[0].second);
    CHECK_EQUAL(UTL_CP_D,   arr[1].first);
    CHECK_EQUAL("50ns",     arr[1].second->DisplayCell(ev_ShowValue));

    int sub = 0; // P016
    row = wtbl4->GetWaveformRow(main, sub); CHECK(row);
    row->GetEventExprs(Cmp, arr);
    CHECK_EQUAL(2, arr.size());
    int edge = 0;
    for (UNO_WaveformRow::EventExprArr::iterator itr = arr.begin(); itr != arr.end(); ++itr) {
      switch (edge++) {
          case 0: CHECK_EQUAL(UTL_DR_OFF, (*itr).first); // entry
                  CHECK      (           !(*itr).second); break;
          case 1: CHECK_EQUAL(UTL_CP_H,   (*itr).first);
                  CHECK_EQUAL("25ns",     (*itr).second->DisplayCell(ev_ShowValue)); break;
      }
    }

    sub = 1; // P017
    row = wtbl4->GetWaveformRow(main, sub); CHECK(row);
    row->GetEventExprs(Cmp, arr);
    CHECK_EQUAL(2, arr.size());
    edge = 0;
    for (UNO_WaveformRow::EventExprArr::iterator itr = arr.begin(); itr != arr.end(); ++itr) {
      switch (edge++) {
          case 0: CHECK_EQUAL(UTL_DR_OFF, (*itr).first); // entry
                  CHECK      (           !(*itr).second); break;
          case 1: CHECK_EQUAL(UTL_CP_D,   (*itr).first);
                  CHECK_EQUAL("50ns",     (*itr).second->DisplayCell(ev_ShowValue)); break;
      }
    }
}

//-----------------------------------------------------------------------------
TEST(GetEventExprsEventBased)
{
    UNO_WaveformTable *evts1 = findObj("Event_TS1"); CHECK(evts1);
    if (!evts1) return;

    int main = 0;
    UNO_WaveformRow::EventExprArr drvArr, cmpArr;
    const UNO_WaveformRow *row = evts1->GetWaveformRow(main); CHECK(row);

    // add an event name without an event to check it's ignored
    CHECK(const_cast<UNO_WaveformRow *>(row)->SetCell(UNO_WaveformRow::WS_TIMING_NAME, "D3", Drv, 3));

    row->GetEventExprs(Drv, drvArr);
    CHECK_EQUAL(3,              drvArr.size());
    CHECK_EQUAL(UTL_XCARE,      drvArr[0].first);
    CHECK      (               !drvArr[0].second);
    CHECK_EQUAL(UTL_DR_P,       drvArr[1].first);
    CHECK_EQUAL("0s",           drvArr[1].second->DisplayCell(ev_ShowValue));
    CHECK_EQUAL(UTL_DR_D,       drvArr[2].first);
    CHECK_EQUAL("10ns",         drvArr[2].second->DisplayCell(ev_ShowValue));

    row->GetEventExprs(Cmp,     cmpArr);
    CHECK_EQUAL(3,              cmpArr.size());
    CHECK_EQUAL(UTL_XCARE,      cmpArr[0].first);
    CHECK      (               !cmpArr[0].second);
    CHECK_EQUAL(UTL_DR_OFF,     cmpArr[1].first);
    CHECK_EQUAL("0s",           cmpArr[1].second->DisplayCell(ev_ShowValue));
    CHECK_EQUAL(UTL_CP_D,       cmpArr[2].first);
    CHECK_EQUAL("50ns",         cmpArr[2].second->DisplayCell(ev_ShowValue));

    int sub = 1; // P001 (same as main row)
    UNO_WaveformRow::EventExprArr drvArr1, cmpArr1;
    row = evts1->GetWaveformRow(main, sub); CHECK(row);
    row->GetEventExprs(Drv, drvArr1);
    row->GetEventExprs(Cmp, cmpArr1);
    CHECK(drvArr1 == drvArr);
    CHECK(cmpArr1 == cmpArr);

    sub = 16; // P016
    row = evts1->GetWaveformRow(main, sub); CHECK(row);
    row->GetEventExprs(Drv, drvArr);
    CHECK_EQUAL(3,              drvArr.size());
    CHECK_EQUAL(UTL_XCARE,      drvArr[0].first);
    CHECK      (               !drvArr[0].second);
    CHECK_EQUAL(UTL_DR_P,       drvArr[1].first);
    CHECK_EQUAL("0s",           drvArr[1].second->DisplayCell(ev_ShowValue));
    CHECK_EQUAL(UTL_DR_D,       drvArr[2].first);
    CHECK_EQUAL("10ns",         drvArr[2].second->DisplayCell(ev_ShowValue));

    row->GetEventExprs(Cmp, cmpArr);
    CHECK_EQUAL(2,              cmpArr.size());
    CHECK_EQUAL(UTL_XCARE,      cmpArr[0].first); // entry
    CHECK      (               !cmpArr[0].second);
    CHECK_EQUAL(UTL_CP_D,       cmpArr[1].first);
    CHECK_EQUAL("60ns",         cmpArr[1].second->DisplayCell(ev_ShowValue));
}

//-----------------------------------------------------------------------------
TEST(GetNumFormatDataFormatBased)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4"); CHECK(wtbl4);
    if (!wtbl4) return;

    int main = 0;
    const UNO_WaveformRow *row = wtbl4->GetWaveformRow(main); CHECK(row);
    std::string name;
    CHECK_EQUAL(1,          row->GetNumFormatData(Drv, name));
    CHECK_EQUAL("NRZ",      name);
    CHECK_EQUAL(1,          row->GetNumFormatData(Cmp, name));
    CHECK_EQUAL("Edge",     name);

    int sub = 0; // P016
    row = wtbl4->GetWaveformRow(main, sub); CHECK(row);
    CHECK_EQUAL(1,          row->GetNumFormatData(Drv, name));
    CHECK_EQUAL("NRZ",      name);
    CHECK_EQUAL(0,          row->GetNumFormatData(Cmp, name));
    CHECK_EQUAL("EdgeHigh", name);

    sub = 1; // P017 (same as main row)
    row = wtbl4->GetWaveformRow(main, sub); CHECK(row);
    CHECK_EQUAL(1,          row->GetNumFormatData(Drv, name));
    CHECK_EQUAL("NRZ",      name);
    CHECK_EQUAL(1,          row->GetNumFormatData(Cmp, name));
    CHECK_EQUAL("Edge",     name);
}

//-----------------------------------------------------------------------------
TEST(GetNumFormatDataEventBased)
{
    UNO_WaveformTable *evts1 = findObj("Event_TS1"); CHECK(evts1);
    if (!evts1) return;

    int main = 0;
    const UNO_WaveformRow *row = evts1->GetWaveformRow(main); CHECK(row);
    std::string name;
    CHECK_EQUAL(1,                     row->GetNumFormatData(Drv, name));
    CHECK_EQUAL("Event_TS1.Row1",      name);
    CHECK_EQUAL(1,                     row->GetNumFormatData(Cmp, name));
    CHECK_EQUAL("Event_TS1.Row1",      name);

    int sub = 1; // P001
    row = evts1->GetWaveformRow(main, sub); CHECK(row);
    CHECK_EQUAL(1,                     row->GetNumFormatData(Drv, name));
    CHECK_EQUAL("Event_TS1.Row1_1",    name);
    CHECK_EQUAL(1,                     row->GetNumFormatData(Cmp, name));
    CHECK_EQUAL("Event_TS1.Row1_1",    name);

    sub = 16; // P016
    row = evts1->GetWaveformRow(main, sub); CHECK(row);
    CHECK_EQUAL(1,                     row->GetNumFormatData(Drv, name));
    CHECK_EQUAL("Event_TS1.EventSub1", name);
    CHECK_EQUAL(1,                     row->GetNumFormatData(Cmp, name));
    CHECK_EQUAL("Event_TS1.EventSub1", name);
}

//-----------------------------------------------------------------------------
TEST(Inherit)
{
    UNO_WaveformTable *wtbl5 = findObj("WaveformTable_5"); CHECK(wtbl5);
    if (!wtbl5) return;

    CHECK_EQUAL(2,     wtbl5->GetNumMainRows());
    CHECK_EQUAL(3,     wtbl5->GetMaxMarkerEvents());
    CHECK_EQUAL(true,  wtbl5->IsLocal(0));
    CHECK_EQUAL(false, wtbl5->IsLocal(1));
    CHECK_EQUAL(8,     wtbl5->GetNumSubRows(0));
    CHECK_EQUAL(16,    wtbl5->GetNumSubRows(1));

    // verify all data is coming from the row it's inheriting

    int main = 1; // inherited row
    CHECK(wtbl5->ContainsPinGroup(main));
    CHECK(wtbl5->HasSection(main, 0, Drv));
    CHECK(wtbl5->HasSection(main, 0, Cmp));
    CHECK_EQUAL("WaveformTable_4.Row1", wtbl5->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main));
    CHECK_EQUAL("WaveformTable_4.Sub1", wtbl5->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main, 0));
    CHECK_EQUAL("Unidirect", wtbl5->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL(1,        wtbl5->GetNumMarkerEvents(main, -1, Drv));
    CHECK_EQUAL(1,        wtbl5->GetNumMarkerEvents(main, -1, Cmp));
    CHECK_EQUAL(1,        wtbl5->GetNumMarkerEvents(main,  0, Cmp));
    CHECK_EQUAL(1,        wtbl5->GetNumMarkerEvents(main,  1, Cmp));
    CHECK_EQUAL("10ns",   displayExpr(wtbl5->GetTimingExpr(main, -1, Drv, 0)));
    CHECK_EQUAL("50ns",   displayExpr(wtbl5->GetTimingExpr(main, -1, Cmp, 0)));
    CHECK_EQUAL("25ns",   displayExpr(wtbl5->GetTimingExpr(main, 0, Cmp, 0)));

    WaveformData wave;
    wtbl5->GetWaveform(0, -1, Drv, 0, wave);
    CHECK_EQUAL(3, wave.GetNumDrive());
    CHECK_EQUAL(0, wave.GetNumCompare());

    // can not change the inherited row
    CHECK(!wtbl5->SetRowCell(UNO_WaveformRow::WS_ROW_NAME, "NewName", main));

    std::string wftable;
    int         mainRow;
    CHECK(wtbl5->GetInheritedRowInfo(main, wftable, mainRow));
    CHECK_EQUAL("WaveformTable_4", wftable);
    CHECK_EQUAL(0,                 mainRow);

    std::string mainRowName;
    CHECK(wtbl5->GetInheritedRowInfo(main, wftable, mainRowName));
    CHECK_EQUAL("WaveformTable_4", wftable);
    CHECK_EQUAL("Row1",            mainRowName);
}

//-----------------------------------------------------------------------------
TEST(GetInheritableRowsAndSetInherit)
{
    UNO_WaveformTable *wtbl10 = new (BASE_SHMINFO) UNO_WaveformTable("WaveformTable_10");
    CHECK(wtbl10);
    if (!wtbl10)
       return;

    CHECK(wtbl10->SetDefaultFormatSet("LTXC_Formats"));
    CHECK(wtbl10->SetDefaultAliasMap("LTXC_DigMap"));

    // all rows are inheritable
    UNO_WaveformTable::MainRows rows;
    CHECK(wtbl10->GetInheritableRows("WaveformTable_8", rows));
    CHECK_EQUAL(4, rows.size());
    CHECK_EQUAL(0, rows[0]);
    CHECK_EQUAL(1, rows[1]);
    CHECK_EQUAL(2, rows[2]);
    CHECK_EQUAL(3, rows[3]);

    // inheritable row names
    UNO_WaveformTable::MainRowNames rowNames;
    CHECK(wtbl10->GetInheritableRows("WaveformTable_8", rowNames));
    CHECK_EQUAL(4,                      rowNames.size());
    CHECK_EQUAL("WaveformTable_4.Row1", rowNames[0]);
    CHECK_EQUAL("WaveformTable_5.Row2", rowNames[1]);
    CHECK_EQUAL("WaveformTable_7.Row2", rowNames[2]);
    CHECK_EQUAL("Row3",                 rowNames[3]);

    // inherit row 0 & 3 and check they excluded from the inheritable list
    rowNames.clear();
    rowNames.push_back("WaveformTable_4.Row1");
    rowNames.push_back("Row3");
    CHECK(wtbl10->InsertInherit(0, "WaveformTable_8", rowNames));
    CHECK(wtbl10->GetInheritableRows("WaveformTable_8", rows));
    CHECK_EQUAL(2, rows.size());
    CHECK_EQUAL(1, rows[0]);
    CHECK_EQUAL(2, rows[1]);

    // change to inherit row 1 & check it's is excluded from the inheritable list
    CHECK(wtbl10->SetInherit(0, "WaveformTable_8", 1)); // set inherited row
    CHECK(wtbl10->GetInheritableRows("WaveformTable_8", rows));
    CHECK_EQUAL(2, rows.size());
    CHECK_EQUAL(0, rows[0]);
    CHECK_EQUAL(2, rows[1]);

    // make row 0 local & check it's inheritable
    CHECK(wtbl10->MakeLocal(0));
    CHECK(wtbl10->GetInheritableRows("WaveformTable_8", rows));
    CHECK_EQUAL(3, rows.size());
    CHECK_EQUAL(0, rows[0]);
    CHECK_EQUAL(1, rows[1]);
    CHECK_EQUAL(2, rows[2]);

    // inherit row 0 and 1 & check they are excluded from the inheritable list
    CHECK(wtbl10->InsertRow(0));
    CHECK(wtbl10->SetInherit(0, "WaveformTable_8", "WaveformTable_4.Row1")); // set empty row
    CHECK(wtbl10->SetInherit(1, "WaveformTable_8", "WaveformTable_5.Row2")); // set local row
    CHECK(wtbl10->GetInheritableRows("WaveformTable_8", rows));
    CHECK_EQUAL(1, rows.size());
    CHECK_EQUAL(2, rows[0]);

    wtbl10->Destruct(); // cleanup
}

//-----------------------------------------------------------------------------
TEST(MakeLocal)
{
    UNO_WaveformTable *wtbl6 = new (BASE_SHMINFO) UNO_WaveformTable("WaveformTable_6");
    CHECK(wtbl6);
    if (!wtbl6) return;

    // inherit all rows
    UNO_WaveformTable::MainRows rows;
    rows.push_back(0);
    rows.push_back(1);
    CHECK(wtbl6->SetDefaultFormatSet("LTXC_Formats"));
    CHECK(wtbl6->SetDefaultAliasMap("LTXC_DigMap"));
    CHECK(wtbl6->InsertInherit(0, "WaveformTable_5", rows));
    CHECK_EQUAL(2,                      wtbl6->GetNumMainRows());
    CHECK_EQUAL(false,                  wtbl6->IsLocal(0));
    CHECK_EQUAL(false,                  wtbl6->IsLocal(1));
    CHECK_EQUAL("WaveformTable_5.Row2", wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, 0));
    CHECK_EQUAL("WaveformTable_4.Row1", wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, 1));

    // get the row it's inheriting from
    bool inherit;
    const UNO_WaveformRow *row = wtbl6->GetWaveformRow(inherit, 0);
    CHECK(row); CHECK(inherit);
    const UNO_WaveformTable &parent = row->GetWaveformTable();

    // make local
    CHECK(wtbl6->MakeLocal(0));
    CHECK(wtbl6->IsLocal(0));

    // get the local row
    const UNO_WaveformRow *local = wtbl6->GetWaveformRow(0); CHECK(local);

    // check a local copy is made
    CHECK(strcmp(row->GetRowName(),           local->GetRowName()) == 0);
    CHECK(strcmp(row->GetAliasChars(),        local->GetAliasChars()) == 0);
    CHECK(strcmp(row->GetPinsName(),          local->GetPinsName()) == 0);
    CHECK(strcmp(row->GetIOFormat(),          local->GetIOFormat()) == 0);
    CHECK_EQUAL(row->HasSection(Drv),         local->HasSection(Drv));
    CHECK_EQUAL(row->HasSection(Cmp),         local->HasSection(Cmp));
    CHECK_EQUAL(row->GetNumMarkerEvents(Drv), local->GetNumMarkerEvents(Drv));
    CHECK_EQUAL(row->GetNumMarkerEvents(Cmp), local->GetNumMarkerEvents(Cmp));
    CHECK_EQUAL(parent.GetNumSubRows(0),      wtbl6->GetNumSubRows(0));
    CHECK_EQUAL(parent.GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0, -1, Drv, 0),
                wtbl6->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0, -1, Drv, 0));
    CHECK_EQUAL(parent.GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0, -1, Cmp, 0),
                wtbl6->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0, -1, Cmp, 0));
    CHECK_EQUAL(parent.GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0,  0, Drv, 0),
                wtbl6->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0,  0, Drv, 0));
    CHECK_EQUAL(parent.GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0,  0, Drv, 1),
                wtbl6->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, 0,  0, Drv, 1));
    CHECK(local->Compare(*row));

    // inherit a row
    int main = 2;
    rows.clear();
    rows.push_back(0);
    CHECK(wtbl6->InsertInherit(main, "WaveformTable_7", rows));
    CHECK_EQUAL(3,                      wtbl6->GetNumMainRows());
    CHECK_EQUAL("WaveformTable_7.Row2", wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main));

    // make local and check new name is generated due to duplicate
    CHECK(wtbl6->MakeLocal(main));
    CHECK_EQUAL("Row2_1",               wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, main));
}

//-----------------------------------------------------------------------------
TEST(DisinheritAndDelete)
{
    UNO_WaveformTable *wtbl6 = findObj("WaveformTable_6"); CHECK(wtbl6);
    UNO_WaveformTable *wtbl5 = findObj("WaveformTable_5"); CHECK(wtbl5);
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4"); CHECK(wtbl4);

    // check the row with descentdants
    const UNO_WaveformRow *row = wtbl4->GetWaveformRow(0); CHECK(row);
    CHECK_EQUAL(3, row->NumInheritsFromMe());

    // disinherit
    wtbl6->Disinherit(1);
    CHECK_EQUAL(2, row->NumInheritsFromMe());
    CHECK_EQUAL(2, wtbl6->GetNumMainRows());

    // reinherit
    UNO_WaveformTable::MainRows rows;
    rows.push_back(1);
    wtbl6->InsertInherit(1, "WaveformTable_5", rows);
    CHECK(!wtbl6->IsLocal(1));
    CHECK_EQUAL(3,                      row->NumInheritsFromMe());
    CHECK_EQUAL(3,                      wtbl6->GetNumMainRows());
    CHECK_EQUAL("WaveformTable_4.Row1", wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, 1));

    // delete the row and check rows inheriting from it are also deleted
    CHECK(wtbl4->DeleteRow(0));
    CHECK_EQUAL(1,        wtbl5->GetNumMainRows());
    CHECK_EQUAL(2,        wtbl6->GetNumMainRows());
    CHECK_EQUAL("Row2",   wtbl5->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, 0));
    CHECK_EQUAL("Row2",   wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, 0));
    CHECK_EQUAL("Row2_1", wtbl6->GetRowCell(UNO_WaveformRow::WS_ROW_NAME, 1));
}

//-----------------------------------------------------------------------------
TEST(InsertRow)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4");
    if (!wtbl4) return;

    // alias direction is input
    int main = 1;
    int sub  = -1;
    CHECK(wtbl4->InsertRow(main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_PINS, "P008", main));
    CHECK(!wtbl4->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "1ns", main, sub, Drv, 0)); // no section yet
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_ALIAS,    "01", main)); // section created
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "Bidirect", main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT,   "NRZ", main, -1, Drv));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "1ns", main, sub, Drv, 0));
    CHECK(!wtbl4->ContainsPinGroup(main));
    CHECK(wtbl4->HasSection(main, sub, Drv));
    CHECK(!wtbl4->HasSection(main, sub, Cmp));
    CHECK_EQUAL(2,            wtbl4->GetNumMainRows());
    CHECK_EQUAL(0,            wtbl4->GetNumSubRows(main));
    CHECK_EQUAL(2,            wtbl4->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL("Bidirect", wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("0, 1",       wtbl4->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, sub, Drv));
    CHECK_EQUAL("NRZ",        wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("On",         wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, 0));
    CHECK_EQUAL("1ns",        wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));

    // alias direction is output
    main = 2;
    CHECK(wtbl4->InsertRow(main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_PINS,  "P000", main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_ALIAS, "LH",   main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "Unidirect", main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT,   "Edge", main, -1, Cmp));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "2ns", main, sub, Cmp, 0));
    CHECK(!wtbl4->ContainsPinGroup(main));
    CHECK(!wtbl4->HasSection(main, sub, Drv));
    CHECK(wtbl4->HasSection(main, sub, Cmp));
    CHECK_EQUAL(3,         wtbl4->GetNumMainRows());
    CHECK_EQUAL(0,         wtbl4->GetNumSubRows(main));
    CHECK_EQUAL(1,         wtbl4->GetNumMarkerEvents(main, sub, Cmp));
    CHECK_EQUAL("Unidirect", wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("L, H",    wtbl4->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, sub, Cmp));
    CHECK_EQUAL("Edge",    wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL("Data",    wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Cmp, 0));
    CHECK_EQUAL("2ns",     wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Cmp, 0));

    // alias direction is both
    main = 3;
    CHECK(wtbl4->InsertRow(main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_PINS,  "P016", main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_ALIAS, "01LH", main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_IOFORMAT, "Unidirect", main));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT,   "NRZ", main, -1, Drv));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT,   "Edge", main, -1, Cmp));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "1ns", main, sub, Drv, 0));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, "2ns", main, sub, Cmp, 0));
    CHECK(!wtbl4->ContainsPinGroup(main));
    CHECK(wtbl4->HasSection(main, sub, Drv));
    CHECK(wtbl4->HasSection(main, sub, Cmp));
    CHECK_EQUAL(4,        wtbl4->GetNumMainRows());
    CHECK_EQUAL(0,        wtbl4->GetNumSubRows(main));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main, sub, Cmp));
    CHECK_EQUAL("Unidirect", wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("0, 1",   wtbl4->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, sub, Drv));
    CHECK_EQUAL("L, H",   wtbl4->GetRowCell(UNO_WaveformRow::WS_ALIAS, main, sub, Cmp));
    CHECK_EQUAL("NRZ",    wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("Edge",   wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL("Data",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, 0));
    CHECK_EQUAL("1ns",    wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));
    CHECK_EQUAL("Data",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Cmp, 0));
    CHECK_EQUAL("2ns",    wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Cmp, 0));
}

//-----------------------------------------------------------------------------
TEST(FormatToEventBased)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4");
    if (!wtbl4) return;

    int main = 3;
    int sub  = -1;

    // change both sections to event based
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT, Events, main, sub, Drv));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT, Events, main, sub, Cmp));

    // check previous format based events are copied
    CHECK_EQUAL(2,       wtbl4->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL(2,       wtbl4->GetNumMarkerEvents(main, sub, Cmp));
    CHECK(              !wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL(Events,  wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL(Events,  wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL(Entry,   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Drv, 0));
    CHECK_EQUAL("Data",  wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Drv, 1));
    CHECK_EQUAL(Entry,   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Cmp, 0));
    CHECK_EQUAL("Data",  wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME,  main, sub, Cmp, 1));
    CHECK_EQUAL("On",    wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, 0));
    CHECK_EQUAL("Data",  wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Drv, 1));
    CHECK_EQUAL("Off",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 0));
    CHECK_EQUAL("Data",  wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, main, sub, Cmp, 1));
    CHECK(              !wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Drv, 0));
    CHECK_EQUAL("1ns",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Drv, 1));
    CHECK(              !wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Cmp, 0));
    CHECK_EQUAL("2ns",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE,  main, sub, Cmp, 1));
}

//-----------------------------------------------------------------------------
TEST(EventToFormatBased)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4");
    if (!wtbl4) return;

    int main = 3;
    int sub  = -1;

    // change both sections to format based
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT, "High", main, sub, Drv));
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT, "Edge", main, sub, Cmp));

    // check the other section gets the default format from PatSetup
    // and the same name event exprs are kept
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL(1,        wtbl4->GetNumMarkerEvents(main, sub, Cmp));
    CHECK_EQUAL("Unidirect", wtbl4->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("High",   wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("Edge",   wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Cmp));
    CHECK_EQUAL("Data",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Drv, 0));
    CHECK_EQUAL("Data",   wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_NAME, main, sub, Cmp, 0));
    CHECK_EQUAL("1ns",    wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));
    CHECK_EQUAL("2ns",    wtbl4->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Cmp, 0));
}

//-----------------------------------------------------------------------------
TEST(FormatToFormatBased)
{
    UNO_WaveformTable *wtbl = findObj("WaveformTable_Clk");
    if (!wtbl) return;

    evPS_CellStatus stat;
    int main = 0;
    int sub  = -1;

    // check current values
    CHECK_EQUAL(4,         wtbl->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL("Unidirect", wtbl->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("CLK2",    wtbl->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("0nS",     wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));
    CHECK_EQUAL("10nS",    wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 1));
    CHECK_EQUAL("20nS",    wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 2));
    CHECK_EQUAL("30nS",    wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 3));

    // change format and check same name exprs are reordered correctly
    CHECK(wtbl->SetRowCell(UNO_WaveformRow::WS_FORMAT, "CLK2C", main, sub, Drv));
    CHECK_EQUAL(4,         wtbl->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL("Unidirect", wtbl->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("CLK2C",   wtbl->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("10nS",    wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));
    CHECK_EQUAL("0nS",     wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 1));
    CHECK_EQUAL("30nS",    wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 2));
    CHECK_EQUAL("20nS",    wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 3, &stat));
    CHECK_EQUAL(EV_PS_CELL_USER_DEFINED, stat);

    // change format and check the same name expr is reordered
    // and unused exprs are deleted
    CHECK(wtbl->SetRowCell(UNO_WaveformRow::WS_FORMAT, "CLK", main, sub, Drv));
    CHECK_EQUAL(2,         wtbl->GetNumMarkerEvents(main, sub, Drv));
    CHECK_EQUAL("Unidirect", wtbl->GetRowCell(UNO_WaveformRow::WS_IOFORMAT, main));
    CHECK_EQUAL("CLK",      wtbl->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, sub, Drv));
    CHECK_EQUAL("0nS",      wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 0));
    CHECK_EQUAL("10nS",     wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 1, &stat));
    CHECK_EQUAL(EV_PS_CELL_USER_DEFINED, stat);
    CHECK      (!wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 2, &stat));
    CHECK_EQUAL(EV_PS_CELL_VIRGIN,       stat);
    CHECK      (!wtbl->GetRowCell(UNO_WaveformRow::WS_TIMING_EDGE, main, sub, Drv, 3, &stat));
    CHECK_EQUAL(EV_PS_CELL_VIRGIN,       stat);
}

//-----------------------------------------------------------------------------
TEST(DeleteSection)
{
    UNO_WaveformTable *wtbl4 = findObj("WaveformTable_4");
    if (!wtbl4) return;

    // change pins to create subrows
    int main = 3;
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_PINS, "AllBids", main));
    CHECK(wtbl4->HasSection(main, -1, Drv));
    CHECK(wtbl4->HasSection(main,  0, Drv));
    CHECK(wtbl4->HasSection(main, -1, Cmp));
    CHECK(wtbl4->HasSection(main,  0, Cmp));

    // delete drive section
    CHECK(wtbl4->DeleteSection(main, -1, Drv));
    CHECK(!wtbl4->HasSection(main, -1, Drv));
    CHECK(!wtbl4->HasSection(main,  0, Drv));
    CHECK( wtbl4->HasSection(main, -1, Cmp));
    CHECK( wtbl4->HasSection(main,  0, Cmp));

    // check input direction alias chars are deleted
    const UNO_WaveformRow *row = wtbl4->GetWaveformRow(main); CHECK(row);
    CHECK_EQUAL("LH", row->GetAliasChars());

    // change compare section to event-based
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_FORMAT, Events, main, -1, Cmp));

    // add back Input aliases and check event-based drive sections are added
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_ALIAS, "01LH", main));
    CHECK_EQUAL("01LH", row->GetAliasChars());
    CHECK(wtbl4->HasSection(main, -1, Drv));
    CHECK(wtbl4->HasSection(main,  0, Drv));
    CHECK(wtbl4->HasSection(main, -1, Cmp));
    CHECK(wtbl4->HasSection(main,  0, Cmp));
    CHECK_EQUAL(Events, wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main, -1, Drv));
    CHECK_EQUAL(Events, wtbl4->GetRowCell(UNO_WaveformRow::WS_FORMAT, main,  0, Drv));

    // change pins to create subrows
    main = 2;
    CHECK(wtbl4->SetRowCell(UNO_WaveformRow::WS_PINS, "AllOuts", main));
    CHECK(!wtbl4->HasSection(main, -1, Drv));
    CHECK(!wtbl4->HasSection(main,  0, Drv));
    CHECK( wtbl4->HasSection(main, -1, Cmp));
    CHECK( wtbl4->HasSection(main,  0, Cmp));

    // delete compare section
    CHECK(wtbl4->DeleteSection(main, -1, Cmp));
    CHECK(!wtbl4->HasSection(main, -1, Drv));
    CHECK(!wtbl4->HasSection(main,  0, Drv));
    CHECK(!wtbl4->HasSection(main, -1, Cmp));
    CHECK(!wtbl4->HasSection(main,  0, Cmp));
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
    if (!wtbl3) return;

    UNO_WaveformRow *row = const_cast<UNO_WaveformRow *>(wtbl3->GetWaveformRow(0));
    CHECK(row);
    CHECK(!row->SetAliasChars("V"));              // alias not defined in AliasMap
    CHECK(!row->SetAliasChars("012"));            // alias not in the same group
    CHECK(!row->SetRowName("Row 1"));             // invalid row name

    UNO_WaveformRow *subrow = const_cast<UNO_WaveformRow *>(wtbl3->GetWaveformRow(0, 0));
    CHECK(subrow);
    CHECK(!subrow->SetAliasChars("01"));          // cannot change alias char of SubRows

    CHECK(!row->SetCell(UNO_WaveformRow::WS_FORMAT, "EDGE", Drv));   // format not defined
    CHECK(!row->SetCell(UNO_WaveformRow::WS_FORMAT, "Window", Drv)); // different format type
    CHECK(!row->SetCell(UNO_WaveformRow::WS_FORMAT, "Edge3", Cmp));  // different NumData

    CHECK(!row->SetIOFormat("Input"));            // invalid IOType

    CHECK_EQUAL(1, wtbl3->AddAliasMap("AliasMap_1"));
    CHECK(!wtbl3->SetAliasMapPins(1, "AllIns"));  // duplicate pins
    CHECK(wtbl3->SetAliasMapPins(1, "P016"));     // not same AliasMap (changed with warning)

    CHECK(!wtbl3->SetFormatSetPins(0, "AllIns")); // duplicate pins
    CHECK(wtbl3->SetFormatSetPins(0, "P016"));    // not same FormatSet (changed with warning)

    // duplicate pin defitions with alias chars in the same alias group
    CHECK(wtbl3->InsertRow(3));
    CHECK(wtbl3->SetRowCell(UNO_WaveformRow::WS_PINS,  "AllIns", 3));
    CHECK(wtbl3->SetRowCell(UNO_WaveformRow::WS_ALIAS, "M", 3));
    CHECK(wtbl3->HasErrors());

    UNO_WaveformRow *row1 = const_cast<UNO_WaveformRow *>(wtbl3->GetWaveformRow(1));
    UNO_AliasMap *amap = (UNO_AliasMap *)TR_FindSymbol("LTXC_DigMap", EV_ALIAS_MAP);
    CHECK(amap);
    CHECK(row1->SetAliasChars(0));        // clear
    CHECK(!row1->ValidAliasChars(*amap)); // alias not defined

    // inheritance

    CHECK(!wtbl3->InsertInherit(0, "WaveformTable10", "Row1"));  // invalid waveform table
    CHECK(!wtbl3->InsertInherit(0, "WaveformTable_5", "Row10")); // invalid row name

    CHECK(wtbl3->DeleteRow(1)); // delete Row2 for the next test
    CHECK(!wtbl3->InsertInherit(0, "WaveformTable_5", "Row2"));  // different formatSet

    CHECK(wtbl3->DeleteFormatSet(0)); // delete P016 for the next test
    CHECK(wtbl3->DeleteFormatSet(0)); // delete AllIns for the next test
    CHECK(!wtbl3->InsertInherit(0, "WaveformTable_5", "Row2"));  // different aliasMap

    CHECK(wtbl3->DeleteAliasMap(1)); // delete P016 for the next test
    CHECK(wtbl3->DeleteAliasMap(0)); // delete AllIns for the next test
    CHECK(wtbl3->InsertRow(1));      // add a row for the next test
    CHECK(wtbl3->SetRowCell(UNO_WaveformRow::WS_PINS,  "AllIns", 1));
    CHECK(wtbl3->SetRowCell(UNO_WaveformRow::WS_ALIAS, "0L", 1));
    CHECK(!wtbl3->InsertInherit(0, "WaveformTable_5", "Row2"));  // duplicate pins

    CHECK(wtbl3->InsertInherit(0, "WaveformTable_7", "Row2"));
    CHECK(!wtbl3->InsertInherit(0, "WaveformTable_7", "Row2"));  // duplicate row name

    UNO_WaveformTable::MainRows rows;
    CHECK(!wtbl3->GetInheritableRows("WaveformTable11", rows));  // invalid waveform table

    CHECK(!wtbl3->SetInherit(0, "WaveformTable12", 0));          // undefined waveform table
    CHECK(wtbl3->SetInherit(0, "WaveformTable_5", 10));          // undefined main row num
    CHECK(wtbl3->SetInherit(0, "WaveformTable_5", "Row111"));    // undefined main row name
}

//-----------------------------------------------------------------------------
TEST(Negative2)
{
    // event based
    UNO_WaveformTable *evts1 = findObj("Event_TS1");
    if (!evts1) return;

    // invalid event type
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, "Data100", 0, -1, Drv, 0));
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, "Float", 0, -1, Drv, 1));
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, "OpenData3", 0, -1, Cmp, 1));

    // invalid entry name
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_NAME, "Data2", 0, -1, Drv, 0));

    // duplicate event name
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_NAME, "D1", 0, -1, Drv, 2));

    // different NumData
    CHECK(!evts1->SetRowCell(UNO_WaveformRow::WS_TIMING_EVENT, "Data2", 0, -1, Cmp, 2));

    // tag names should be unique
    UNO_WaveformRow *evrow1 = evts1->AppendMainRow(); CHECK(evrow1);
    CHECK(evrow1->SetRowName("Row1", true));

    // duplicate pin definitions not allowed
    CHECK(evrow1->SetRowName("Row2"));
    CHECK(evts1->SetRowCell(UNO_WaveformRow::WS_ALIAS, "01LH", 1));
    CHECK(evts1->SetRowCell(UNO_WaveformRow::WS_PINS, "AllPins", 1));

    // clear test (no err msg)
    CHECK(evts1->SetRowCell(UNO_WaveformRow::WS_FORMAT, "", 0, -1, Drv));
    CHECK(!evts1->GetRowCell(UNO_WaveformRow::WS_FORMAT, 0, 0, Drv));

    // ValidateAgainstAliasMap
    const UNO_WaveformRow *row  = evts1->GetWaveformRow(0);
    UNO_AliasMap          *amap = (UNO_AliasMap *)TR_FindSymbol("AliasMap_1", EV_ALIAS_MAP);
    EV_Pgid                pgid = row->GetPgid();
    CHECK(!evts1->ValidateAgainstAliasMap(EV_Pgid(), 0)); // no pins
    CHECK(!evts1->ValidateAgainstAliasMap(pgid, 0));      // no alias map
    CHECK(!evts1->ValidateAgainstAliasMap(pgid, amap));   // different alias map
}

//-----------------------------------------------------------------------------
TEST(InsertFormatSetAndAliasMap)
{
    if (!wtbl3) return;

    wtbl3->InsertFormatSet(0);
    wtbl3->InsertFormatSet(0);
    CHECK_EQUAL(2, wtbl3->GetNumFormatSets());
    CHECK      (!wtbl3->GetFormatSetName(0));
    CHECK      (!wtbl3->GetFormatSetPins(0));
    CHECK      (!wtbl3->GetFormatSetName(1));
    CHECK      (!wtbl3->GetFormatSetPins(1));

    wtbl3->InsertAliasMap(0);
    wtbl3->InsertAliasMap(0);
    CHECK_EQUAL(2, wtbl3->GetNumAliasMaps());
    CHECK      (!wtbl3->GetAliasMapName(0));
    CHECK      (!wtbl3->GetAliasMapPins(0));
    CHECK      (!wtbl3->GetAliasMapName(1));
    CHECK      (!wtbl3->GetAliasMapPins(1));

    // clear pin test
    CHECK      (wtbl3->SetFormatSetPins(1, "AllPins"));
    CHECK_EQUAL("AllPins", displayExpr(wtbl3->GetFormatSetPins(1)));
    CHECK      (wtbl3->SetFormatSetPins(1, "")); // clear
    CHECK      (!displayExpr(wtbl3->GetFormatSetPins(1)));
}

//-----------------------------------------------------------------------------
TEST(DestructFormatSetAndAliasMap)
{
    // to add WaveformTable ancestor to AliasMap and also add aliases
    int main = 1;
    CHECK      (wtbl3->SetAliasMap(0, "AliasMap_1"));
    CHECK      (wtbl3->SetAliasMapPins(0, "AllBids"));
    CHECK_EQUAL("AliasMap_1",  wtbl3->GetAliasMapName(0));
    CHECK_EQUAL("0, 1, L, H",  wtbl3->GetRowCell(UNO_WaveformRow::WS_ALIAS, main));

    // to add WaveformTable ancestor to FormatSet
    CHECK      (wtbl3->SetFormatSet(0, "FormatSet_1"));
    CHECK_EQUAL("FormatSet_1", wtbl3->GetFormatSetName(0));

    // destruct AliasMap and check it's removed from WaveformTable
    // alias chars using the AliasMap are removed generating an error
    UNO_AliasMap *amap = (UNO_AliasMap *)TR_FindSymbol("AliasMap_1", EV_ALIAS_MAP);
    CHECK(amap);
    amap->Destruct(); // gets alias not defined error
    CHECK(!wtbl3->GetAliasMap(0));
    CHECK(!wtbl3->GetRowCell(UNO_WaveformRow::WS_ALIAS, main));

    // destruct FormatSet and check it's removed from WaveformTable
    UNO_FormatSet *fset = (UNO_FormatSet *)TR_FindSymbol("FormatSet_1", EV_FORMAT_SET);
    CHECK(fset);
    fset->Destruct();
    CHECK(!wtbl3->GetFormatSet(0));
}

//-----------------------------------------------------------------------------
TEST(DestroyAliasMap)
{
    // test here for it needs patterns

    UNO_AliasMap *amap1 = (UNO_AliasMap *)TR_FindSymbol("LTXC_MSDMap", EV_ALIAS_MAP);
    CHECK(amap1);
    CHECK(!amap1->Destructible());

    UNO_AliasMap *amap2 = (UNO_AliasMap *)TR_FindSymbol("LTXC_DigMap", EV_ALIAS_MAP);
    CHECK(amap2);
    CHECK(amap2->Destructible());
}

// *****************************************************************************
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
    CompilePatterns("tc.una", "D96");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", PresetupPattern, SetupForTests);

//==============================================================================
