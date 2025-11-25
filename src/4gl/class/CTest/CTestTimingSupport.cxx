////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "EVO_CTest.hxx"

namespace {
    inline bool isEmpty(const char *str) { return (!str || !str[0]); }

    bool isClockDefined(const EVO_PatSetup *psetup, int idx, CTestDigitalRow::RowType rowType)
    {
        Clocking::Clock clk;
        switch (rowType) {
            case CTestDigitalRow::Type_T0: clk = Clocking::T0; break;
            case CTestDigitalRow::Type_C0: clk = Clocking::C0; break;
            case CTestDigitalRow::Type_C1: clk = Clocking::C1; break;
            case CTestDigitalRow::Type_C2: clk = Clocking::C2; break;
            case CTestDigitalRow::Type_C3: clk = Clocking::C3; break;
            default: return false;
        }
        return (psetup->GetWaveformRefExpr(idx, clk, EV_TS_USER) != 0);
    }
}


//------------------------------------------------------------------------------
// Class : CTestDigitalRow
//------------------------------------------------------------------------------

CTestDigitalRow::CTestDigitalRow(RowType            rtype,
                                 const EVO_CTest    *ctest,
                                 const EVO_PatSetup *psetup,
                                 int                 secIndex,
                                 int                 idx)
    : type(rtype),
      parent(*ctest),
      patSetup(psetup),
      index(idx),
      sectionIndex(secIndex),
      primaryPeriod(false)
{
}

//------------------------------------------------------------------------------
CTestDigitalRow::CTestDigitalRow(const CTestDigitalRow &row, const EVO_CTest *ctest)
    : type(row.type),
      parent(*ctest),
      patSetup(row.patSetup),
      index(row.index),
      sectionIndex(row.sectionIndex),
      primaryPeriod(row.primaryPeriod)
{
}

//------------------------------------------------------------------------------
CTestDigitalRow::~CTestDigitalRow()
{
}

//------------------------------------------------------------------------------
const char *CTestDigitalRow::GetSectionName() const
{
    EVO_CTest *ctest = GetParent();
    return (ctest ? ctest->GetSectionName(sectionIndex) : 0);
}

//------------------------------------------------------------------------------
const Expr *CTestDigitalRow::GetPeriodExpr() const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    if (!psetup)
        return 0;

    switch (type) {
        case Type_T0: return psetup->GetWaveformRefExpr(index, Clocking::T0, EV_TS_USER);
        case Type_C0: return psetup->GetWaveformRefExpr(index, Clocking::C0, EV_TS_USER);
        case Type_C1: return psetup->GetWaveformRefExpr(index, Clocking::C1, EV_TS_USER);
        case Type_C2: return psetup->GetWaveformRefExpr(index, Clocking::C2, EV_TS_USER);
        case Type_C3: return psetup->GetWaveformRefExpr(index, Clocking::C3, EV_TS_USER);
    }

    return 0;
}

//------------------------------------------------------------------------------
const Expr *CTestDigitalRow::GetActualPeriodExpr() const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    if (!psetup)
        return 0;

    EV_TS_DisplayFields field    = EV_TS_ACTUAL;
    bool                dispFreq = !parent->GetDisplayPeriod();
    switch (type) {
        case Type_T0: return psetup->GetWaveformRefExpr(index, Clocking::T0, field, dispFreq);
        case Type_C0: return psetup->GetWaveformRefExpr(index, Clocking::C0, field, dispFreq);
        case Type_C1: return psetup->GetWaveformRefExpr(index, Clocking::C1, field, dispFreq);
        case Type_C2: return psetup->GetWaveformRefExpr(index, Clocking::C2, field, dispFreq);
        case Type_C3: return psetup->GetWaveformRefExpr(index, Clocking::C3, field, dispFreq);
    }

    return 0;
}

//------------------------------------------------------------------------------
const Expr *CTestDigitalRow::GetPeriodErrorExpr() const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    if (!psetup)
        return 0;

    EV_TS_DisplayFields field     = EV_TS_ERROR;
    bool                dispFreq  = !parent->GetDisplayPeriod();
    switch (type) {
        case Type_T0: return psetup->GetWaveformRefExpr(index, Clocking::T0, field, dispFreq);
        case Type_C0: return psetup->GetWaveformRefExpr(index, Clocking::C0, field, dispFreq);
        case Type_C1: return psetup->GetWaveformRefExpr(index, Clocking::C1, field, dispFreq);
        case Type_C2: return psetup->GetWaveformRefExpr(index, Clocking::C2, field, dispFreq);
        case Type_C3: return psetup->GetWaveformRefExpr(index, Clocking::C3, field, dispFreq);
    }

    return 0;
}

//------------------------------------------------------------------------------
const char *CTestDigitalRow::GetWaveformRefName() const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    return (psetup ? const_cast<EVO_PatSetup *>(psetup)->GetWaveformRef(index) : 0);
}

//------------------------------------------------------------------------------
const char *CTestDigitalRow::GetClkType() const
{
    switch (type) {
      case Type_T0: return "T0";
      case Type_C0: return "C0";
      case Type_C1: return "C1";
      case Type_C2: return "C2";
      case Type_C3: return "C3";
    }
    return 0;
}

//------------------------------------------------------------------------------
bool CTestDigitalRow::SetUserValue(const char *val)
{
    EVO_PatSetup *psetup = GetPatSetup();
    if (!psetup)
        return false;

    switch (type) {
      case Type_T0: return psetup->SetWaveformRefClockUserString(index, Clocking::T0, val);
      case Type_C0: return psetup->SetWaveformRefClockUserString(index, Clocking::C0, val);
      case Type_C1: return psetup->SetWaveformRefClockUserString(index, Clocking::C1, val);
      case Type_C2: return psetup->SetWaveformRefClockUserString(index, Clocking::C2, val);
      case Type_C3: return psetup->SetWaveformRefClockUserString(index, Clocking::C3, val);
    }

    return false;
}

//------------------------------------------------------------------------------
void CTestDigitalRow::DebugDump(FILE *file, int indent) const
{
    if (!file)
        return;

    const char *ind = EV_NS(Indent(indent+1));
    fprintf(file, "%sDebugDump of CTestDigitalRow:\n", EV_NS(Indent(indent)));
    fprintf(file, "%sType          = %s\n", ind, GetClkType());
    fprintf(file, "%sSectionName   = %s\n", ind, EV_NS(GetSectionName()));
    fprintf(file, "%sPatSetup      = %s\n", ind, EV_NS(patSetup->Id()));
    fprintf(file, "%sIndex         = %d\n", ind, index);
    fprintf(file, "%sPrimaryPeriod = %s\n", ind, primaryPeriod ? "TRUE" : "FALSE");
    fprintf(file, "%sWaveformRef   = %s\n", ind, EV_NS(GetWaveformRefName()));
    fprintf(file, "%sPeriodRef     = %s\n", ind, EV_NS(GetPeriodExpr()->Id()));
    fprintf(file, "%sActualPeriod  = %s\n", ind, EV_NS(GetActualPeriodExpr()->Id()));
    fprintf(file, "%sPeriodError   = %s\n", ind, EV_NS(GetPeriodErrorExpr()->Id()));
}


//------------------------------------------------------------------------------
// Class : CTestInstrRow
//------------------------------------------------------------------------------

CTestInstrRow::CTestInstrRow(const EVO_CTest    *ctest,
                             const EVO_PatSetup *psetup,
                             int                 sectionIdx,
                             int                 rowIdx)
    : parent(*ctest),
      patSetup(psetup),
      rowIndex(rowIdx),
      sectionIndex(sectionIdx),
      primaryPeriod(false)
{
}

//------------------------------------------------------------------------------
CTestInstrRow::CTestInstrRow(const CTestInstrRow &row, const EVO_CTest *ctest)
    : parent(*ctest),
      patSetup(row.patSetup),
      rowIndex(row.rowIndex),
      sectionIndex(row.sectionIndex),
      primaryPeriod(row.primaryPeriod)
{
}

//------------------------------------------------------------------------------
CTestInstrRow::~CTestInstrRow()
{
}

//------------------------------------------------------------------------------
const char *CTestInstrRow::GetSectionName() const
{
    EVO_CTest *ctest = GetParent();
    return (ctest ? ctest->GetSectionName(sectionIndex) : 0);
}

//------------------------------------------------------------------------------
bool CTestInstrRow::SetUserValue(const char *val)
{
    EVO_PatSetup *psetup = GetPatSetup();
    return (psetup && psetup->SetInstrumentRowCell(rowIndex, EV_IR_T0_USER, val));
}

//------------------------------------------------------------------------------
const Expr *CTestInstrRow::GetExpr(EV_IR_DataFields field, bool getDisp) const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    return (psetup ? psetup->GetInstrumentRowExpr(rowIndex, field,
                             getDisp && !parent->GetDisplayPeriod()) : 0);
}

//------------------------------------------------------------------------------
const char *CTestInstrRow::GetString(EV_IR_DataFields field) const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    return (psetup ? psetup->GetInstrumentRowCell(rowIndex, field) : 0);
}

//------------------------------------------------------------------------------
void CTestInstrRow::DebugDump(FILE *file, int indent) const
{
    if (!file)
        return;

    const char *ind = EV_NS(Indent(indent + 1));
    fprintf(file, "%sDebugDump of CTestInstrRow:\n", EV_NS(Indent(indent)));
    fprintf(file, "%sSectionName   = %s\n", ind, EV_NS(GetSectionName()));
    fprintf(file, "%sPatSetup      = %s\n", ind, EV_NS(patSetup->Id()));
    fprintf(file, "%sRowIndex      = %d\n", ind, rowIndex);
    fprintf(file, "%sPrimaryPeriod = %s\n", ind, primaryPeriod ? "TRUE" : "FALSE");
    fprintf(file, "%sUserValue     = %s\n", ind, EV_NS(GetUserValue()->Id()));
    fprintf(file, "%sActualPeriod  = %s\n", ind, EV_NS(GetActual()->Id()));
    fprintf(file, "%sPeriodError   = %s\n", ind, EV_NS(GetError()->Id()));
    fprintf(file, "%sInstrPins     = %s\n", ind, EV_NS(GetInstrPins()->Id()));
    fprintf(file, "%sClkType       = %s\n", ind, EV_NS(GetClkType()));
    fprintf(file, "%sTag           = %s\n", ind, EV_NS(GetTag()));
}


//------------------------------------------------------------------------------
// Class : CTestSyncRefRow
//------------------------------------------------------------------------------

CTestSyncRefRow::CTestSyncRefRow(const EVO_CTest    *ctest,
                                 const EVO_PatSetup *psetup,
                                 int                 sectionIdx,
                                 int                 rowIdx)
    : parent(*ctest),
      patSetup(psetup),
      rowIndex(rowIdx),
      sectionIndex(sectionIdx),
      primaryPeriod(false)
{
}

//------------------------------------------------------------------------------
CTestSyncRefRow::CTestSyncRefRow(const CTestSyncRefRow &row, const EVO_CTest *ctest)
    : parent(*ctest),
      patSetup(row.patSetup),
      rowIndex(row.rowIndex),
      sectionIndex(row.sectionIndex),
      primaryPeriod(row.primaryPeriod)
{
}

//------------------------------------------------------------------------------
CTestSyncRefRow::~CTestSyncRefRow()
{
}

//------------------------------------------------------------------------------
const char *CTestSyncRefRow::GetSectionName() const
{
    EVO_CTest *ctest = GetParent();
    return (ctest ? ctest->GetSectionName(sectionIndex) : 0);
}

//------------------------------------------------------------------------------
const char *CTestSyncRefRow::GetSyncName() const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    return (psetup ? psetup->GetSyncTimeSetName(rowIndex) : 0);
}

//------------------------------------------------------------------------------
const char *CTestSyncRefRow::GetClkType() const
{
    return "A0";
}

//------------------------------------------------------------------------------
bool CTestSyncRefRow::SetUserValue(const char *val)
{
    EVO_PatSetup *psetup = GetPatSetup();
    return (psetup && psetup->SetSyncTimeSetA0UserString(rowIndex, val));
}

//------------------------------------------------------------------------------
const Expr *CTestSyncRefRow::GetExpr(EV_TS_DisplayFields field, bool getDisp) const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    return (psetup ? psetup->GetSyncTimeSetExpr(rowIndex, field,
                             getDisp && !parent->GetDisplayPeriod()) : 0);
}

//------------------------------------------------------------------------------
const Expr *CTestSyncRefRow::GetA0Period() const
{
    const EVO_PatSetup *psetup = GetPatSetup();
    return (psetup ? psetup->GetA0PeriodExpr(rowIndex) : 0);
}

//------------------------------------------------------------------------------
void CTestSyncRefRow::DebugDump(FILE *file, int indent) const
{
    if (!file)
        return;

    const char *ind = EV_NS(Indent(indent + 1));
    fprintf(file, "%sDebugDump of CTestSyncRefRow:\n", EV_NS(Indent(indent)));
    fprintf(file, "%sSectionName   = %s\n", ind, EV_NS(GetSectionName()));
    fprintf(file, "%sPatSetup      = %s\n", ind, EV_NS(patSetup->Id()));
    fprintf(file, "%sRowIndex      = %d\n", ind, rowIndex);
    fprintf(file, "%sPrimaryPeriod = %s\n", ind, primaryPeriod ? "TRUE" : "FALSE");
    fprintf(file, "%sUserValue     = %s\n", ind, EV_NS(GetUserValue()->Id()));
    fprintf(file, "%sActualPeriod  = %s\n", ind, EV_NS(GetActual()->Id()));
    fprintf(file, "%sPeriodError   = %s\n", ind, EV_NS(GetError()->Id()));
    fprintf(file, "%sSyncName      = %s\n", ind, EV_NS(GetSyncName()));
    fprintf(file, "%sClkType       = %s\n", ind, EV_NS(GetClkType()));
}


//------------------------------------------------------------------------------
// Class : CTestTimingSupport
//------------------------------------------------------------------------------

CTestTimingSupport::CTestTimingSupport(const EVO_CTest *parent)
    : parent(*parent),
      digitalRows(BASE_SHARED_SHMINFO),
      instrRows(BASE_SHARED_SHMINFO),
      syncRefRows(BASE_SHARED_SHMINFO)
{
}

//------------------------------------------------------------------------------
CTestTimingSupport::CTestTimingSupport(const CTestTimingSupport &timing,
                                       const EVO_CTest          *parent)
    : parent(*parent),
      digitalRows(BASE_SHARED_SHMINFO, 1, timing.GetNumDigitalRows()),
      instrRows(BASE_SHARED_SHMINFO, 1, timing.GetNumInstrRows()),
      syncRefRows(BASE_SHARED_SHMINFO, 1, timing.GetNumSyncRefRows())
{
    int num = timing.GetNumDigitalRows();
    for (int idx = 0; idx < num; ++idx)
       digitalRows[idx] = new(BASE_SHARED_SHMINFO)
                              CTestDigitalRow(*timing.GetDigitalRow(idx), parent);

    num = timing.GetNumInstrRows();
    for (int idx = 0; idx < num; ++idx)
       instrRows[idx] = new(BASE_SHARED_SHMINFO)
                            CTestInstrRow(*timing.GetInstrRow(idx), parent);

    num = timing.GetNumSyncRefRows();
    for (int idx = 0; idx < num; ++idx)
       syncRefRows[idx] = new(BASE_SHARED_SHMINFO)
                              CTestSyncRefRow(*timing.GetSyncRefRow(idx), parent);
}

//------------------------------------------------------------------------------
CTestTimingSupport::~CTestTimingSupport()
{
    int numRows = GetNumDigitalRows();
    for (int row = 0; row < numRows; ++row)
        delete digitalRows[row].dref();
    digitalRows.Zap();

    numRows = GetNumInstrRows();
    for (int row = 0; row < numRows; ++row)
        delete instrRows[row].dref();
    instrRows.Zap();

    numRows = GetNumSyncRefRows();
    for (int row = 0; row < numRows; ++row)
        delete syncRefRows[row].dref();
    syncRefRows.Zap();
}

//------------------------------------------------------------------------------
void CTestTimingSupport::UpdateRows()
{
    EVO_CTest *ctest = GetParent();
    if (!ctest)
        return;

    // for each section
    int numSections = ctest->NumSections();
    for (int secIdx = 0; secIdx < numSections; ++secIdx) {
        // for each test in the section
        int numTests = ctest->GetNumTestsInSection(secIdx);
        for (int testIdx = 0; testIdx < numTests; ++testIdx) {
            EVO_Test *test = ctest->GetTest(secIdx, testIdx);
            if (test)
                AddRows(test, secIdx);
        }
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::UpdateRows(TimingType        type,
                                    const EVO_Test   *test,
                                    const BaseSymbol *setup,
                                    int               rowIdx,
                                    TableChangeType   changeType)
{
    // called when a row is added, inserted or removed from psetup
    //  type   = the type of the changed timing table
    //  test   = test which psetup belongs to
    //  rowIdx = the index to the table in psetup

    // check if the given setup is an entry object of the given test
    EVO_Test *testPtr = const_cast<EVO_Test *>(test);
    int idx, num = testPtr->GetNumOfSetupObjects(EVT_ON_ENTRY);
    for (idx = 0; idx < num; ++idx) {
        const BaseSymbol *symb = testPtr->GetSetupObject(EVT_ON_ENTRY, idx);
        if (symb && symb == setup) // found
            break;
    }
    if (idx == num) // not found
        return;

    if (changeType == RowRemoved)
        RemoveRows(type, setup, rowIdx);
    else
        AddRows(type, test, setup, rowIdx, changeType == RowInserted);
}

//------------------------------------------------------------------------------
void CTestTimingSupport::UpdateRows(const EVO_Test   *test,
                                    const BaseSymbol *setup,
                                    bool              add)
{
    // called when psetup is added or removed from the entry objects of the test

    EVO_CTest *ctest = GetParent();
    if (!ctest)
        return;

    int secIdx = ctest->FindSectionIndex(test);
    if (secIdx < 0)
        return;

    if (add)
        AddRows(static_cast<const EVO_PatSetup *>(setup), secIdx, ctest);
    else
        RemoveRows(secIdx, setup);
}

//------------------------------------------------------------------------------
void CTestTimingSupport::AddRows(int sectionIndex)
{
    // called when a new section is added to the section table

    int num = GetNumDigitalRows();
    for (int idx = 0; idx < num; ++idx) {
        CTestDigitalRow *row = digitalRows[idx].dref();
        if (row && row->GetSectionIndex() >= sectionIndex)
            row->IncSectionIndex(); 
    }

    num = GetNumInstrRows();
    for (int idx = 0; idx < num; ++idx) {
        CTestInstrRow *row = instrRows[idx].dref();
        if (row && row->GetSectionIndex() >= sectionIndex)
            row->IncSectionIndex(); 
    }

    num = GetNumSyncRefRows();
    for (int idx = 0; idx < num; ++idx) {
        CTestSyncRefRow *row = syncRefRows[idx].dref();
        if (row && row->GetSectionIndex() >= sectionIndex)
            row->IncSectionIndex(); 
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::RemoveRows(int sectionIndex)
{
    // called when a section is removed from the section table

    int num = GetNumDigitalRows();
    for (int idx = num - 1; idx >= 0; --idx) {
        CTestDigitalRow *row = digitalRows[idx].dref();
        if (row) {
            if (row->GetSectionIndex() == sectionIndex) {
                digitalRows.Squeeze(idx);
                delete row;
            }
            else if (row->GetSectionIndex() > sectionIndex)
                row->DecSectionIndex(); 
        }
    }

    num = GetNumInstrRows();
    for (int idx = num - 1; idx >= 0; --idx) {
        CTestInstrRow *row = instrRows[idx].dref();
        if (row) {
            if (row->GetSectionIndex() == sectionIndex) {
                instrRows.Squeeze(idx);
                delete row;
            }
            else if (row->GetSectionIndex() > sectionIndex)
                row->DecSectionIndex(); 
        }
    }

    num = GetNumSyncRefRows();
    for (int idx = num - 1; idx >= 0; --idx) {
        CTestSyncRefRow *row = syncRefRows[idx].dref();
        if (row) {
            if (row->GetSectionIndex() == sectionIndex) {
                syncRefRows.Squeeze(idx);
                delete row;
            }
            else if (row->GetSectionIndex() > sectionIndex)
                row->DecSectionIndex(); 
        }
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::AddRows(const EVO_Test *test, int sectionIndex)
{
    // called when a test is added to the section

    EVO_CTest *ctest = GetParent();
    if (!ctest || !test)
        return;

    // for each entry setup object of the test
    EVO_Test *testPtr   = const_cast<EVO_Test *>(test);
    int       numSetups = testPtr->GetNumOfSetupObjects(EVT_ON_ENTRY);
    for (int idx = 0; idx < numSetups; ++idx) {
        const BaseSymbol *symb = testPtr->GetSetupObject(EVT_ON_ENTRY, idx);
        if (symb && symb->GetType() == EV_PAT_SETUP)
            AddRows(static_cast<const EVO_PatSetup *>(symb), sectionIndex, ctest);
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::RemoveRows(const EVO_Test *test, int sectionIndex)
{
    // called when a test is removed from the section

    EVO_CTest *ctest = GetParent();
    if (!ctest || !test)
        return;

    // remove the entry object in test if not found in any other test
    EVO_Test *testPtr   = const_cast<EVO_Test *>(test);
    int       numTests  = ctest->GetNumTestsInSection(sectionIndex);
    int       numSetups = testPtr->GetNumOfSetupObjects(EVT_ON_ENTRY);
    for (int idx = 0; idx < numSetups; ++idx) {
        const BaseSymbol *setup = testPtr->GetSetupObject(EVT_ON_ENTRY, idx);
        if (!setup)
            continue;

        // check if entry setup object exists in any other test
        bool found = false;
        for (int testIdx = 0; !found && testIdx < numTests; ++testIdx) {
            EVO_Test *secTest = ctest->GetTest(sectionIndex, testIdx);
            if (!secTest)
                continue;

            // for each entry setup object of the test
            int num = secTest->GetNumOfSetupObjects(EVT_ON_ENTRY);
            for (int idx = 0; idx < num; ++idx) {
                const BaseSymbol *symb = secTest->GetSetupObject(EVT_ON_ENTRY, idx);
                if (symb && symb == setup) { // found
                    found = true;
                    break;
                }
            }
        }

        // remove from timing rows if not found
        if (!found)
            RemoveRows(sectionIndex, setup);
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::ClearAllPrimaryPers()
{
    int numRows = GetNumDigitalRows();
    for (int row = 0; row < numRows; ++row) {
	CTestDigitalRow *digRow = GetDigitalRow(row);
	if (digRow)
	    digRow->SetPrimaryPeriod(false);
    }

    numRows = GetNumInstrRows();
    for (int row = 0; row < numRows; ++row) {
	CTestInstrRow *instrRow = GetInstrRow(row);
	if (instrRow)
	    instrRow->SetPrimaryPeriod(false);
    }

    numRows = GetNumSyncRefRows();
    for (int row = 0; row < numRows; ++row) {
	CTestSyncRefRow *syncRow = GetSyncRefRow(row);
	if (syncRow)
	    syncRow->SetPrimaryPeriod(false);
    }
}

//------------------------------------------------------------------------------
bool CTestTimingSupport::HasPrimaryPeriod() const
{
    int numRows = GetNumDigitalRows();
    for (int row = 0; row < numRows; ++row) {
	CTestDigitalRow *digRow = GetDigitalRow(row);
	if (digRow && digRow->GetPrimaryPeriod())
            return true;
    }

    numRows = GetNumInstrRows();
    for (int row = 0; row < numRows; ++row) {
	CTestInstrRow *instrRow = GetInstrRow(row);
	if (instrRow && instrRow->GetPrimaryPeriod())
            return true;
    }

    numRows = GetNumSyncRefRows();
    for (int row = 0; row < numRows; ++row) {
	CTestSyncRefRow *syncRow = GetSyncRefRow(row);
	if (syncRow && syncRow->GetPrimaryPeriod())
            return true;
    }

    return false;
}

//------------------------------------------------------------------------------
int CTestTimingSupport::GetNumDigitalRows() const
{
    return (digitalRows.LargestDefined() + 1);
}

//------------------------------------------------------------------------------
CTestDigitalRow *CTestTimingSupport::GetDigitalRow(int row) const
{
    return (row >= 0 && row < GetNumDigitalRows() ? digitalRows[row].dref() : 0);
}

//------------------------------------------------------------------------------
int CTestTimingSupport::GetNumInstrRows() const
{
    return (instrRows.LargestDefined() + 1);
}

//------------------------------------------------------------------------------
CTestInstrRow *CTestTimingSupport::GetInstrRow(int row) const
{
    return (row >= 0 && row < GetNumInstrRows() ? instrRows[row].dref() : 0);
}

//------------------------------------------------------------------------------
int CTestTimingSupport::GetNumSyncRefRows() const
{
    return (syncRefRows.LargestDefined() + 1);
}

//------------------------------------------------------------------------------
CTestSyncRefRow *CTestTimingSupport::GetSyncRefRow(int row) const
{
    return (row >= 0 && row < GetNumSyncRefRows() ? syncRefRows[row].dref() : 0);
}

//------------------------------------------------------------------------------
bool CTestTimingSupport::SetDigitalPrimaryPeriod(const BaseSymbol        *digSetup,
                                                 const char              *waveformRef,
                                                 CTestDigitalRow::RowType rowType)
{
    if (!digSetup || !waveformRef || digSetup->GetType() != EV_PAT_SETUP)
        return false;

    // set primary period of matching rows if found in psetup
    EVO_PatSetup *psetup    = (EVO_PatSetup *)digSetup;
    int           numWFRefs = psetup->GetNumWaveformRefs();
    for (int idx = 0; idx < numWFRefs; ++idx) {
        // find the matching waveformRef in PatSetup
        const char *wfRef = psetup->GetWaveformRef(idx);
        if (!wfRef || strcmp(wfRef, waveformRef) != 0)
            continue;

        // found the matching waveformRef in PatSetup
        // set the primary period if a matching digital row exists
        int num = GetNumDigitalRows();
        for (int ridx = 0; ridx < num; ++ridx) {
            CTestDigitalRow *row = digitalRows[ridx].dref();
            if (row && row->GetPatSetup() == digSetup
                    && strcmp(row->GetWaveformRefName(), waveformRef) == 0
                    && row->GetRowType() == rowType)
                row->SetPrimaryPeriod(true);
        }
        return true;
    }

    return false;
}

//------------------------------------------------------------------------------
bool CTestTimingSupport::SetInstrPrimaryPeriod(const BaseSymbol *digSetup, const char *row)
{
    if (!digSetup || !row || digSetup->GetType() != EV_PAT_SETUP)
        return false;

    const EVO_PatSetup *obj = 0;
    int index = -1;
    const EVO_PatSetup *psetup  = static_cast<const EVO_PatSetup *>(digSetup);
    int                 numRows = psetup->GetNumInstrumentRows();
    for (int idx = 0; idx < numRows; ++idx) {
        const char *name = psetup->GetInstrumentRowCell(idx, EV_IR_TAG);
        if (name && strcmp(name, row) == 0) {
            obj   = psetup;
            index = idx;
            break;
        }
    }

    // set primary period matching rows if row name found in digSetup
    if (obj) {
        int num = GetNumInstrRows();
        for (int idx = 0; idx < num; ++idx) {
            CTestInstrRow *row = instrRows[idx].dref();
            if (row && row->GetPatSetup() == obj && row->GetRowIndex() == index)
                row->SetPrimaryPeriod(true);
        }
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
bool CTestTimingSupport::SetSyncRefPrimaryPeriod(const BaseSymbol *digSetup, const char *row)
{
    if (!digSetup || !row || digSetup->GetType() != EV_PAT_SETUP)
        return false;

    const EVO_PatSetup *obj = 0;
    int index = -1;
    const EVO_PatSetup *psetup = static_cast<const EVO_PatSetup *>(digSetup);
    int                 num    = psetup->GetNumSyncTimeSets();
    for (int idx = 0; idx < num; ++idx) {
        const char *name = psetup->GetSyncTimeSetName(idx);
        if (name && strcmp(name, row) == 0) {
            obj   = psetup;
            index = idx;
            break;
        }
    }

    // set primary period matching rows if row name found in digSetup
    if (obj) {
        int num = GetNumSyncRefRows();
        for (int idx = 0; idx < num; ++idx) {
            CTestSyncRefRow *row = syncRefRows[idx].dref();
            if (row && row->GetPatSetup() == digSetup && row->GetRowIndex() == index)
                row->SetPrimaryPeriod(true);
        }
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
CTestDigitalRow *CTestTimingSupport::AddDigitalRow(CTestDigitalRow::RowType  type,
                                                   const EVO_CTest          *parent,
                                                   const EVO_PatSetup       *digSetup,
                                                   int                       secIndex,
                                                   int                       index,
                                                   int                       pos)
{
    // return if row already exists
    int num = GetNumDigitalRows();
    for (int idx = 0; idx < num; ++idx) {
	CTestDigitalRow *row = digitalRows[idx].dref();
        if (pos < 0 && row->GetSectionIndex() > secIndex) // find a position to add
            pos = idx;

	if (row && row->GetRowType() == type
                && row->GetSectionIndex() == secIndex
                && row->GetPatSetup() == digSetup
                && row->GetIndex() == index)
            return 0;
    }

    if (pos < 0)
        pos = GetNumDigitalRows();
    else
        digitalRows.Skootch(pos); // make a space

    // add a new row
    CTestDigitalRow *row = new(BASE_SHARED_SHMINFO)
                           CTestDigitalRow(type, parent, digSetup, secIndex, index);
    digitalRows[pos] = *row;

    return row;
}

//------------------------------------------------------------------------------
void CTestTimingSupport::RemoveDigitalRow(CTestDigitalRow::RowType  type,
                                          const EVO_PatSetup       *digSetup,
                                          int                       secIndex,
                                          int                       index)
{
    // delete the matching row if found
    int num = GetNumDigitalRows();
    for (int idx = 0; idx < num; ++idx) {
	CTestDigitalRow *row = digitalRows[idx].dref();
	if (row && row->GetRowType() == type
                && row->GetSectionIndex() == secIndex
                && row->GetPatSetup() == digSetup
                && row->GetIndex() == index) {
            digitalRows.Squeeze(idx);
            delete row;
            return;
        }
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::AddInstrRow(const EVO_CTest    *parent,
                                     const EVO_PatSetup *digSetup,
                                     int                 sectionIdx,
                                     int                 rowIdx,
                                     int                 pos)
{
    // return if row already exists
    int num = GetNumInstrRows();
    for (int idx = 0; idx < num; ++idx) {
	CTestInstrRow *row = instrRows[idx].dref();
        if (pos < 0 && row->GetSectionIndex() > sectionIdx) // find a position to add
            pos = idx;

	if (row && row->GetSectionIndex() == sectionIdx
                && row->GetPatSetup() == digSetup
                && row->GetRowIndex() == rowIdx)
            return;
    }

    if (pos < 0)
        pos = GetNumInstrRows();
    else
        instrRows.Skootch(pos); // make a space

    // add a new row
    instrRows[pos] = new(BASE_SHARED_SHMINFO)
                     CTestInstrRow(parent, digSetup, sectionIdx, rowIdx);
}

//------------------------------------------------------------------------------
void CTestTimingSupport::AddSyncRefRow(const EVO_CTest    *parent,
                                       const EVO_PatSetup *digSetup,
                                       int                 sectionIdx,
                                       int                 rowIdx,
                                       int                 pos)
{
    // return if row already exists
    int num = GetNumSyncRefRows();
    for (int idx = 0; idx < num; ++idx) {
	CTestSyncRefRow *row = syncRefRows[idx].dref();
        if (pos < 0 && row->GetSectionIndex() > sectionIdx) // find a position to add
            pos = idx;

	if (row && row->GetSectionIndex() == sectionIdx
                && row->GetPatSetup() == digSetup
                && row->GetRowIndex() == rowIdx)
            return;
    }

    if (pos < 0)
        pos = GetNumSyncRefRows();
    else
        syncRefRows.Skootch(pos); // make a space

    // add a new row
    syncRefRows[pos] = new(BASE_SHARED_SHMINFO)
                       CTestSyncRefRow(parent, digSetup, sectionIdx, rowIdx);
}

//------------------------------------------------------------------------------
void CTestTimingSupport::RemoveRows(int secIdx, const BaseSymbol *setup)
{
    int num = GetNumDigitalRows();
    for (int idx = num - 1; idx >= 0; --idx) {
        CTestDigitalRow *row = digitalRows[idx].dref();
        if (row && row->GetSectionIndex() == secIdx && row->GetPatSetup() == setup) {
            digitalRows.Squeeze(idx);
            delete row;
        }
    }

    num = GetNumInstrRows();
    for (int idx = num - 1; idx >= 0; --idx) {
        CTestInstrRow *row = instrRows[idx].dref();
        if (row && row->GetSectionIndex() == secIdx && row->GetPatSetup() == setup) {
            instrRows.Squeeze(idx);
            delete row;
        }
    }

    num = GetNumSyncRefRows();
    for (int idx = num - 1; idx >= 0; --idx) {
        CTestSyncRefRow *row = syncRefRows[idx].dref();
        if (row && row->GetSectionIndex() == secIdx && row->GetPatSetup() == setup) {
            syncRefRows.Squeeze(idx);
            delete row;
        }
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::RemoveRows(TimingType type, const BaseSymbol *setup, int rowIdx)
{
    if (type == AllTypes || type == Digital) {
        int num = GetNumDigitalRows();
        for (int idx = num - 1; idx >= 0; --idx) {
            CTestDigitalRow *row = digitalRows[idx].dref();
            if (row && row->GetPatSetup() == setup) {
                if (row->GetIndex() == rowIdx) {
                    digitalRows.Squeeze(idx);
                    delete row;
                }
                else if (row->GetIndex() > rowIdx)
                    row->DecIndex(); 
            }
        }
    }

    if (type == AllTypes || type == Instrument) {
        int num = GetNumInstrRows();
        for (int idx = num - 1; idx >= 0; --idx) {
            CTestInstrRow *row = instrRows[idx].dref();
            if (row && row->GetPatSetup() == setup) {
                if (row->GetRowIndex() == rowIdx) {
                    instrRows.Squeeze(idx);
                    delete row;
                }
                else if (row->GetRowIndex() > rowIdx)
                    row->DecRowIndex(); 
            }
        }
    }

    if (type == AllTypes || type == SyncRef) {
        int num = GetNumSyncRefRows();
        for (int idx = num - 1; idx >= 0; --idx) {
            CTestSyncRefRow *row = syncRefRows[idx].dref();
            if (row && row->GetPatSetup() == setup) {
                if (row->GetRowIndex() == rowIdx) {
                    syncRefRows.Squeeze(idx);
                    delete row;
                }
                else if (row->GetRowIndex() > rowIdx)
                    row->DecRowIndex(); 
            }
        }
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::AddRows(TimingType        type,
                                 const EVO_Test   *test,
                                 const BaseSymbol *setup,
                                 int               rowIdx,
                                 bool              insert)
{
    int pos = -1;
    int num = 0;

    switch (type) {
        case Digital:
            num = GetNumDigitalRows();
            for (int idx = 0; idx < num; ++idx) {
                CTestDigitalRow *row = digitalRows[idx].dref();
                if (row && row->GetPatSetup() == setup && row->GetIndex() >= rowIdx) {
                    if (insert)
                        row->IncIndex(); 
                    else if (pos < 0)
                        pos = idx;
                }
            }
            break;

        case Instrument:
            num = GetNumInstrRows();
            for (int idx = 0; idx < num; ++idx) {
                CTestInstrRow *row = instrRows[idx].dref();
                if (row && row->GetPatSetup() == setup && row->GetRowIndex() >= rowIdx) {
                    if (insert)
                        row->IncRowIndex(); 
                    else if (pos < 0)
                        pos = idx;
                }
            }
            break;

         case SyncRef:
            num = GetNumSyncRefRows();
            for (int idx = 0; idx < num; ++idx) {
                CTestSyncRefRow *row = syncRefRows[idx].dref();
                if (row && row->GetPatSetup() == setup && row->GetRowIndex() >= rowIdx) {
                    if (insert)
                        row->IncRowIndex(); 
                    else if (pos < 0)
                        pos = idx;
                }
            }
            break;

         default:
            return;
    }

    // insert only inserts an empty row
    if (insert)
        return;

    EVO_CTest *ctest  = GetParent();
    int        secIdx = ctest->FindSectionIndex(test);
    AddRows(static_cast<const EVO_PatSetup *>(setup), secIdx, ctest, type, rowIdx, pos);
}

//------------------------------------------------------------------------------
void CTestTimingSupport::AddRows(const EVO_PatSetup *psetup,
                                 int                 secIdx,
                                 const EVO_CTest    *ctest,
                                 TimingType          type,
                                 int                 rowIndex,
                                 int                 pos)
{
    // digital rows
    if (type == AllTypes || type == Digital) {
        int numWaveformRefs = psetup->GetNumWaveformRefs();
        for (int idx = 0; idx < numWaveformRefs; ++idx) {
            if (rowIndex >= 0 && rowIndex != idx || !psetup->HasWaveformRefData(idx))
                continue;

            std::vector<CTestDigitalRow::RowType> undefined; // undefined clocks

            // always add T0
            AddDigitalRow(CTestDigitalRow::Type_T0, ctest, psetup, secIdx, idx, pos);

            // add rows for defined Cn clocks
            for (int clk = CTestDigitalRow::Type_C0; clk <= CTestDigitalRow::Type_C3; ++clk) {
                CTestDigitalRow::RowType rowType = static_cast<CTestDigitalRow::RowType>(clk);
                if (isClockDefined(psetup, idx, rowType)) {
                    if (pos >= 0) ++pos;
                    AddDigitalRow(rowType, ctest, psetup, secIdx, idx, pos);
                }
                else
                    undefined.push_back(rowType);
            }

            // delete Cn clock rows if not defined in psetup
            // this can happen when WaveformTable is deleted/changed from psetup wfref
            std::vector<CTestDigitalRow::RowType>::iterator itr = undefined.begin();
            for ( ; itr != undefined.end(); ++itr)
                RemoveDigitalRow(*itr, psetup, secIdx, idx);
        }
    }

    // instrument rows
    if (type == AllTypes || type == Instrument) {
        int numInstrRows = psetup->GetNumInstrumentRows();
        for (int idx = 0; idx < numInstrRows; ++idx) {
            if ((rowIndex < 0 || rowIndex == idx) && psetup->HasInstrumentRowData(idx))
                AddInstrRow(ctest, psetup, secIdx, idx, pos); // add a row
        }
    }

    // sync ref rows
    if (type == AllTypes || type == SyncRef) {
        int numSyncRows = psetup->GetNumSyncTimeSets();
        for (int idx = 0; idx < numSyncRows; ++idx) {
            if ((rowIndex < 0 || rowIndex == idx) && psetup->HasSyncTimeSetData(idx))
                AddSyncRefRow(ctest, psetup, secIdx, idx, pos); // add a row
        }
    }
}

//------------------------------------------------------------------------------
void CTestTimingSupport::DebugDump(FILE *file, int indent) const
{
    if (!file)
      return;

    fprintf(file, "%sDebugDump of CTestTimingSupport(this = %p):\n", Indent(indent), this);
    int numRows = GetNumDigitalRows();
    fprintf(file, "%sNumDigitalRows = %d\n", Indent(indent), numRows);
    for (int row = 0; row < numRows; row++) {
        CTestDigitalRow *digRow = GetDigitalRow(row);
        if (digRow) {
            fprintf(file, "%sDigitalRows[%d]:\n", Indent(indent), row);
            digRow->DebugDump(file, indent + 1);
        }
    }

    numRows = GetNumInstrRows();
    fprintf(file, "%sNumInstrRows = %d\n", Indent(indent), numRows);
    for (int row = 0; row < numRows; row++) {
        CTestInstrRow *instrRow = GetInstrRow(row);
        if (instrRow) {
            fprintf(file, "%sInstrRows[%d]:\n", Indent(indent), row);
            instrRow->DebugDump(file, indent + 1);
        }
    }

    numRows = GetNumSyncRefRows();
    fprintf(file, "%sNumSyncRefRows = %d\n", Indent(indent), numRows);
    for (int row = 0; row < numRows; row++) {
        CTestSyncRefRow *syncRow = GetSyncRefRow(row);
        if (syncRow) {
            fprintf(file, "%sSyncRefRows[%d]:\n", Indent(indent), row);
            syncRow->DebugDump(file, indent + 1);
        }
    }
}

//------------------------------------------------------------------------------
