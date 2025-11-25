////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      EVO_CTest.hxx
// Created:     Tuesday November 29, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/29/05       Initial implementation, diana_PMOS_105201
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/CTest/EVO_CTest.cxx
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <set>
#include <vector>
#include <Test.hxx>
#include <ObjectArray.hxx>
#include <WFTid.hxx>

#ifndef POINTER_TYPEDEFS_HXX
#include <pointer_typedefs.hxx>
#endif
#include "InstrumentRowData.hxx" // for EV_IR_DataFields
#include <PatSetup.hxx>
#include <ExprEnums.0>
#include <Segments.hxx>
#include <UTL_ToolCellMatrix.h>

class EVO_CTest;

const int ev_MaxSection = ev_MaxSegment;

class EVCT_Section : public BaseSharedObject {

public:
  enum SharedResourceAttr {     // bit-filed enumeration for shared resource attribute
    NO_ATTRIBUTE       = 0x0000,
    HFI_MASTER_TRIGGER = 0x0001,    // Token : "MasterTrigger:HFi"
    FX_VX_TRIGGER      = 0x0002,    // Token : "VxTrigger:FX"
    ALL_ATTRIBUTES     = (HFI_MASTER_TRIGGER | FX_VX_TRIGGER)
  };
  
  EVCT_Section();
  EVCT_Section(const EVCT_Section&, const EVO_CTest *parent, const FlowNodeMap *nodeMap);
  EVCT_Section(const char *nm);
  ~EVCT_Section();

  void SetName(const char *nm) { name.strcpy(nm, BASE_SHMINFO); }
  const char* GetName() const { return name.dref(); }

  int NumTests() const { return numTests; }

  bool IsEnabled() const { return enabled; }
  void SetEnabled(bool enbl) { enabled = enbl; }
  
  EVO_Test           *GetTest(int index) const;
  EVO_FlowNode       *GetTestGroup(int index) const;
  EVO_SharedFlowNode *GetTestGroupShared(int index) const;

  // add test at end of list, return index
  int AddTest(EVO_SharedFlowNode &testGrp);

  // insert test before the given index, for consistency return its index
  int InsertTest(int beforeIndex, EVO_SharedFlowNode &testGrp);

  // if replace/remove succeeded, then the old test is returned
  // otherwise NULL is returned
  EVO_SharedFlowNode* ReplaceTest(int index, EVO_SharedFlowNode &testGrp);
  
  EVO_SharedFlowNode* RemoveTest(int index);

  // iterates the tests in this section and removes the given CTest from their ancestors
  void RemoveAncestorFromTests(EVO_CTest *anc);
  
  SharedResourceAttr SetAttributes(const EVO_CTest *ctest, const char* attr);  // Returns the change attribute enumeration
  const char* GetAttributes() const { return Attributes.dref(); }

  int GetTestGroupIndex(int test_idx) const;
  void SetTestGroupIndex(int test_idx, int test_group_idx);
  
  void DebugDump(FILE *fout = stderr, int indent=0) const;

  SharedResourceAttr GetSharedResourceAttr() const { return SharedAttributes; }
  bool HasSharedResourceAttr (SharedResourceAttr attr) const;
  bool HasMasterSectionAttr () const;
  bool UpdateSharedResourceAttr(const EVO_CTest *ctest, const char *attr);

  int GetSectionProgramSectionId() const;
  void SetSectionProgramSectionId(int program_section_id);

  // static methods for supporting trigger attributes
  static const char         *GetAttributeTokenString (int index);
  static SharedResourceAttr  GetAttributeTokenEnum (int index);
  static const char         *GetAttributeTokenString (SharedResourceAttr attr_enum);

private:
  sm_chrptr name;
  EVO_SharedFlowNodeShallowArray tests; // TestGroup flow nodes
  int numTests;
  sm_chrptr Attributes;
  bool enabled;
  IntArray testGroupIndexArray;  // parallel to "tests" array

  // Enumerated Trigger attributes defined for the current section
  SharedResourceAttr SharedAttributes;
  int sectionProgramSectionId;

  // The assignment operator is not implemented
  // Declare it private to make sure it cannot be used
  EVCT_Section& operator=(const EVCT_Section &section);

  void AddAncestorToTests(const EVO_CTest *anc);
};

class EVO_CTest;
class EVCT_TestIterator {
public:
  EVCT_TestIterator(const EVO_CTest &ct, bool updateRTD = false);

  void operator++();

  bool Done() const { return (currentSection == NULL); }

  EVO_Test     *GetTest()      { return (currentSection && numTests > 0 ?
                                         currentSection->GetTest(testIndex) : 0); }
  EVO_FlowNode *GetTestGroup() { return (currentSection && numTests > 0 ?
                                         currentSection->GetTestGroup(testIndex) : 0); }
  EVO_SharedFlowNode *GetTestGroupShared()
                               { return (currentSection && numTests > 0 ?
                                         currentSection->GetTestGroupShared(testIndex) : 0); }

  int GetSectionIndex() { return sectionIndex; }
  int GetTestIndex() { return testIndex; }
  
  void Reset();
  
private:
  const EVO_CTest &ctest;
  const EVCT_Section *currentSection;
  int numSections;
  int sectionIndex;
  int numTests;
  int testIndex;
  bool updateRunTimeData;

  void updateSectionInRuntime(int);
};


class EVCT_Status {

public:
  // These are for the overall State
  enum State { READY_TO_EXECUTE,
               GOOD,
               PINS_CONFLICT,
               SPEC_CONFLICT,
               OUT_OF_SYNC,
               ATTR_CONFLICT };
  
  static const char* GetStateString(State);
  EVCT_Status() : state(READY_TO_EXECUTE) {}
  
  State GetState() const { return state; }

  bool NeedsResync() const { return TranslateBitsToFlag(syncFlag) == NEEDS_RESYNC; }

  // These are for the state of the individual status flags
  // For most of the flags, HAS_ERROR means that attribute has a conflict,
  // but in the case of the syncFlag, HAS_ERROR means it is out-of-sync.
  // So I made the const NEEDS_RESYNC to make the code more readable for this case.
  enum FlagState { NO_ERROR = 0x00,
                   DIRTY = 0x01,
                   HAS_ERROR = 0x02 };
  static const FlagState NEEDS_RESYNC;  // an alias for HAS_ERROR
  static const char* GetFlagString(FlagState, bool isSyncFlag = false);
  
  FlagState GetPinsFlag() const { return TranslateBitsToFlag(pinsFlag); }
  void SetPinsFlag(FlagState val);
  FlagState GetAttrFlag() const { return TranslateBitsToFlag(attrFlag); }
  void SetAttrFlag(FlagState val);
  FlagState GetSpecFlag() const { return TranslateBitsToFlag(specFlag); }
  void SetSpecFlag(FlagState val);
  FlagState GetSyncFlag() const { return TranslateBitsToFlag(syncFlag); }
  void SetSyncFlag(FlagState val);

  // returns true if all the conflict flags are in the NO_ERROR state
  // note the resync flag is not included in this check
  bool HasNoConflicts() const;
  
  // by default sets all the flags dirty
  // if the sync flag should not be changed, then pass in false
  void SetAllFlagsDirty(bool alsoSync = true);

  void DebugDump(FILE *file, unsigned int indent) const;
  
private:
  // We know the compiler will always use a minimum of 4-bytes and we want to
  // make sure that that is what this object fits in (don't want any unnecessary
  // padding added to the EVO_CTest object)
  // So arbitrarily set state to half of those 4-bytes and leave the other half for
  // the flag bit fields - that leaves plenty of room for either to grow.
  // Just be sure to readjust as needed later to keep this in 32 bits.
  State state:16;

  unsigned pinsFlag:2;
  unsigned specFlag:2;
  unsigned syncFlag:2;
  unsigned attrFlag:2;

  FlagState TranslateBitsToFlag(unsigned flag) const;

  void SetStateFromFlag(unsigned flag, State errorState);
};


class EVCT_ExecuteEntry;
typedef ShmP<EVCT_ExecuteEntry> EVCT_ExecuteEntryPtr;

class EVCT_ExecuteEntry : public BaseSharedObject {

public:
  enum EntryStatus {  // Bitfield enumeration for entry status
    NO_STATUS              = 0x0000,
    FIRST_IN_SECTION       = 0x0001,
    LAST_IN_SECTION        = 0x0002,
    FIRST_IN_TEST          = 0x0004,
    LAST_IN_TEST           = 0x0008,
    FIRST_IN_BLOCK         = 0x0010,
    LAST_IN_BLOCK          = 0x0020
  };
  
  EVCT_ExecuteEntry(const EVO_CTest *parent, EVO_SharedFlowNode &testGrp,
                    int sIndex, int tIndex,
                    int blkIndex, const char *blkName, int phase);

  // this is called by the EVCT_ExecuteTable copy ctor which is called when a
  // concurrent test is cloned
  EVCT_ExecuteEntry(const EVO_CTest *parent, const EVCT_ExecuteEntry&, const FlowNodeMap *nodeMap);

  // this is called by EVCT_ExecuteTable::ReinsertEntry, which is called when one of
  // the tests contained in the CTest is overlayed
  EVCT_ExecuteEntry(const EVO_CTest *parent, EVO_SharedFlowNode &testGrp, const EVCT_ExecuteEntry&);

  ~EVCT_ExecuteEntry() { blockName.free(); }

  // this is <test-name>.<block-name>
  const char* GetName() const;
  
  EVO_SharedFlowNode *GetTestGroupShared() const { return testPtr.dref(); }
  EVO_FlowNode       *GetTestGroup() const;
  EVO_Test           *GetTest() const;

  int GetSectionIndex() const { return sectionIndex; }
  int GetTestIndex() const { return testIndex; }
  int GetBlockIndex() const { return blockIndex; }
  const char* GetBlockName() const { return blockName.dref(); }
  int GetPhaseNumber() const { return phaseNum; }

  // this is called when the test has notified us that the block name changed
  void UpdateBlockName();

  // this is needed for setting and resolving test conflict of missing blocks
  void SetBlockIndex(int index) { blockIndex = index; }

  // these are called when sections/tests/blocks are added/removed from the CTest
  // to keep the execute entry's index references in sync
  void IncrBlockIndex() { blockIndex++; }
  void DecrBlockIndex() { blockIndex--; }
  void IncrTestIndex() { testIndex++; }
  void DecrTestIndex() { testIndex--; }
  void IncrSectionIndex() { sectionIndex++; }
  void DecrSectionIndex() { sectionIndex--; }
  
  double GetWaitTime() const { return waitTime; }
  void SetWaitTime(double t) { waitTime = t; }
  
  double GetDuration() const { return duration; }
  void SetDuration(double t) { duration = t; }
  
  double GetElapsedTime() const { return elapsedTime; }
  void SetElapsedTime(double t) { elapsedTime = t; }

  void ResetMetricsTimes ();

  // This needs to be called for all the entries in the table whenever entries are
  // added or removed. EVCT_ExecuteTable::ReinitializeStatusFlags does that and it is
  // called from EVO_CTest at Resync and overlay time.
  void InitStatusFlag();
  
  EntryStatus GetStatusFlag() const { return statusFlag; }

  // returns true if any of the bits in val are set in the statusFlag
  bool IsStatusFlagSet(EntryStatus val) const { return (val & statusFlag) != 0; }

  EVCT_ExecuteEntry* GetNext() const { return nextEntry.dref(); }
  void SetNext(EVCT_ExecuteEntry *entry) { nextEntry = entry; }
  void ResetNext() { nextEntry.SetNull(); }

  EVCT_ExecuteEntry* GetPrevious() { return prevEntry.dref(); }
  void SetPrevious(EVCT_ExecuteEntry *entry) { prevEntry = entry; }
  void ResetPrevious() { prevEntry.SetNull(); }

  void DebugDump(FILE *file, int indent) const;

private:

  EVO_CTestPtr parentPtr;
  EVO_SharedFlowNodePtr testPtr;
  int sectionIndex;
  int testIndex;
  int blockIndex;
  sm_chrptr blockName;
  int phaseNum;
  double waitTime;
  double duration;
  double elapsedTime;
  EntryStatus statusFlag;

  // this pointer is used to facilitate serial execution
  // So the next pointer points to the location in the execute table of the next
  // entry in the same section, or to the first entry in the next section if this is 
  // the last entry in this section
  EVCT_ExecuteEntryPtr nextEntry;

  // we need the previous pointer for adjusting the pointers when removing a test
  // which is done if the test is deleted
  EVCT_ExecuteEntryPtr prevEntry;

  // these are not implemented 
  // so declare them private to make sure they don't get called
  EVCT_ExecuteEntry(const EVCT_ExecuteEntry&);
  EVCT_ExecuteEntry& operator=(const EVCT_ExecuteEntry&);

};


typedef Shm1D<EVCT_ExecuteEntry> EVCT_ExecuteEntryArray;
class VIntArray;

class EVCT_ExecuteTable : public EVCT_ExecuteEntryArray {
public:
  EVCT_ExecuteTable(const EVO_CTest *parent);
  EVCT_ExecuteTable(const EVO_CTest *parent, const EVCT_ExecuteTable&, const FlowNodeMap *nodeMpa);
  
  ~EVCT_ExecuteTable();

  int NumEntries() const { return numEntries; }
  bool ValidEntry(int which) const { return (which >= 0 && which < NumEntries()); }
  const EVCT_ExecuteEntry* GetEntry(int which) const;
  EVCT_ExecuteEntry* GetEntry(int which);

  bool IsTestInSync(EVO_Test *test, EV_String& errorString) const;
  bool CheckTestPhasesForConflict(EVO_Test *test, EV_String& errorString) const;
  bool HasMissingBlocks() const;
  
  // this function always adds the test to the end of the table and assumes that this
  // is the construction of the resync'd table
  bool AddTest(EVO_SharedFlowNode &testGrp, int sectionIndex, int testIndex);

  // this function adds the given entry to the end of the table
  // it is only called from ObjectProcessor to add the entries specified in the eva file
  void AddEntry(EVCT_ExecuteEntry *entry);

  // this function is called from EVO_CTest::SetAncChange during the overlay process
  void ReinsertEntry(EVO_SharedFlowNode *testGrp, EVCT_ExecuteEntry *entry, int atIndex);

  // The VIntArray is the list of indices that should be removed
  void RemoveEntries(const VIntArray &indices, int numEntriesToRemove,
                     bool deleteEntries);

  // Removes all the entries for the given test and adjusts the test indices for all
  // the test after that one.  If testIndex is -1, then it removes all the entries
  // for the given section and adjust the section index for all the ones after that. 
  // Returns number of entries removed.
  int RemoveEntriesForTest(int sectionIndex, int testIndex);
  
  void EmptyTheTable();
  void CreateSerialLinks();

  bool IsMovableAfter(int startIndex, int numRows, int afterIndex,
                      bool issueError, EV_String *returnedErrStr) const;
  bool MoveRowsAfter(int startIndex, int numRows, int afterIndex, bool issueError);
  bool IsMovableBefore(int startIndex, int numRows, int beforeIndex,
                       bool issueError, EV_String *returnedErrStr) const;
  bool MoveRowsBefore(int startIndex, int numRows, int beforeIndex, bool issueError);

  typedef void (EVCT_ExecuteEntry::*SetTimeFunc)(double);
  void ResetMetricsTimes ();

  bool CheckExecuteEntryForAutoSort () const;
  void AutomaticSort (EVO_CTest *parent);

  void ReinitializeStatusFlags();
  
  // I have to add both of these to avoid hiding the base class versions
  void DebugDump(FILE *file, int indent) const { DebugDump(file, indent, NULL); }
  void DebugDump(FILE *file, int indent, const char*) const;

private:
  EVO_CTestPtr parentPtr;
  int numEntries;
  EVCT_ExecuteEntryPtr serialHead;

  // return the index of the first entry for the section after the given one
  // returns -1 if there are no entries with a section index greater that the given one
  int FindNextSection(int afterSection) const;

  // returns index of first/last entry in table for given block in the given test,
  // a block index of -1 means to find the first/last entry for the test regardless
  // of which block it is
  // returns -1 if requested entry is not found
  int FindTestFirstEntry(EVO_Test *test, int block) const;
  int FindTestLastEntry(EVO_Test *test, int block) const;
  
  // this internal version of RemoveEntry can be told whether or not to Squeeze the
  // array so we can call it from RemoveEntries where we need to postpone compression
  // until we are finished
  EVCT_ExecuteEntry* RemoveEntry(int entryIndex, bool deleteEntry, bool squeeze);

  // these are not implemented, make them private so no one can call them
  EVCT_ExecuteTable(const EVCT_ExecuteTable&);
  EVCT_ExecuteTable& operator=(const EVCT_ExecuteTable&);

  friend class EVCT_ExecTableIterator;
};



class EVCT_ExecTableIterator
{
private:
    const EVCT_ExecuteTable * const exec_entry_table;
    int current_index;                  // current index into the ExecuteTable
    const EVCT_ExecuteEntry *current_entry;  // pointer to the current entry.
    const ev_SiteInfo OrigActiveSites;
    VFlatArray PerSectionActiveSites;
    VFlatArray PerSectionCumulativeTestBlockResult;
    VFlatArray PerSectionLastTest;
    VFlatArray PerSectionTestExecSites;
    bool SerialMode;
    int GetSectionIndex() const;
public:
    EVCT_ExecTableIterator(const EVCT_ExecuteTable *table, int num_sections, bool serial_mode);
    ~EVCT_ExecTableIterator();
    
    void Start();
    void Next();
    bool Done() const;
    
    const EVCT_ExecuteEntry* CurrentEntry() const;
    const ev_SiteInfo& GetOrigActiveSites() const { return OrigActiveSites; }
    ev_SiteInfo& GetActiveSites();
    void SetTestExecSites(ev_SiteInfo& exec_sites);
    ev_SiteInfo& GetTestExecSites();
    ev_multi_int32& GetCumulativeTestBlockResult();
    void SetLastTest(EVO_Test *test);
    EVO_Test* GetLastTest();
    int GetCurrentEntryIndex() const;
    bool IsBlockLastPhase() const;

#if defined (PHASE_EXEC_LIB)
    void SetContext(bool referenced_test = false);
#endif
};

class CTestDigitalRow : public BaseSharedObject
{
public:
    enum RowType { Type_T0, Type_C0, Type_C1, Type_C2, Type_C3 };

    CTestDigitalRow(RowType type, const EVO_CTest *parent,
                    const EVO_PatSetup *patSetup, int secIndex, int idx);
    CTestDigitalRow(const CTestDigitalRow &row, const EVO_CTest *parent);
    ~CTestDigitalRow();

    RowType       GetRowType() const           { return type; }
    EVO_CTest    *GetParent() const            { return parent.dref(); }
    EVO_PatSetup *GetPatSetup() const          { return patSetup.dref(); }
    int           GetSectionIndex() const      { return sectionIndex; }
    int           GetIndex() const             { return index; }
    bool          GetPrimaryPeriod() const     { return primaryPeriod; }

    void          IncSectionIndex()            { ++sectionIndex; }
    void          DecSectionIndex()            { --sectionIndex; }
    void          IncIndex()                   { ++index; }
    void          DecIndex()                   { --index; }
    void          SetPrimaryPeriod(bool value) { primaryPeriod = value; }

    const char   *GetSectionName() const;
    const char   *GetWaveformRefName() const;
    const char   *GetClkType() const;
    const Expr   *GetPeriodExpr() const;
    const Expr   *GetActualPeriodExpr() const;
    const Expr   *GetPeriodErrorExpr() const;
    bool          SetUserValue(const char *val);

    void DebugDump(FILE *file = stderr, int indent = 0) const;

private:
    // disallow implicit methods
    CTestDigitalRow(const CTestDigitalRow &);
    CTestDigitalRow &operator=(const CTestDigitalRow &);

    RowType          type;
    EVO_CTestPtr     parent;
    EVO_PatSetupPtr  patSetup;
    int              index; // TBD:timeSetIdx
    int              sectionIndex;
    bool             primaryPeriod;
};

class CTestInstrRow : public BaseSharedObject
{
public:
    CTestInstrRow(const EVO_CTest *parent,
                  const EVO_PatSetup *patSetup, int sectionIdx, int rowIdx);
    CTestInstrRow(const CTestInstrRow &row, const EVO_CTest *parent);
    ~CTestInstrRow();

    EVO_CTest    *GetParent() const        { return parent.dref(); }
    EVO_PatSetup *GetPatSetup() const      { return patSetup.dref(); }
    int           GetRowIndex() const      { return rowIndex; }
    int           GetSectionIndex() const  { return sectionIndex; }
    bool          GetPrimaryPeriod() const { return primaryPeriod; }

    const Expr   *GetUserValue() const     { return GetExpr(EV_IR_T0_USER); }
    const Expr   *GetActual() const        { return GetExpr(EV_IR_T0_ACTUAL, true); }
    const Expr   *GetError() const         { return GetExpr(EV_IR_T0_ERROR, true); }
    const Expr   *GetInstrPins() const     { return GetExpr(EV_IR_PINS); }
    const char   *GetClkType() const       { return GetString(EV_IR_CLKTYPE); }
    const char   *GetTag() const           { return GetString(EV_IR_TAG); }
    const char   *GetSectionName() const;

    void          IncSectionIndex()            { ++sectionIndex; }
    void          DecSectionIndex()            { --sectionIndex; }
    void          IncRowIndex()                { ++rowIndex; }
    void          DecRowIndex()                { --rowIndex; }
    void          SetPrimaryPeriod(bool value) { primaryPeriod = value; }
    bool          SetUserValue(const char *val);

    void DebugDump(FILE *file = stderr, int indent = 0) const;

private:
    // disallow implicit methods
    CTestInstrRow(const CTestInstrRow &);
    CTestInstrRow &operator=(const CTestInstrRow &);

    const Expr *GetExpr(EV_IR_DataFields field, bool getDisp = false) const;
    const char *GetString(EV_IR_DataFields field) const;

    EVO_CTestPtr    parent;
    EVO_PatSetupPtr patSetup;
    int             rowIndex; // index to instrument row in EVO_PatSetup
    int             sectionIndex;
    bool            primaryPeriod;
};

class CTestSyncRefRow : public BaseSharedObject
{
public:
    CTestSyncRefRow(const EVO_CTest *parent,
                    const EVO_PatSetup *patSetup, int sectionIdx, int rowIdx);
    CTestSyncRefRow(const CTestSyncRefRow &row, const EVO_CTest *parent);
    ~CTestSyncRefRow();

    EVO_CTest    *GetParent() const        { return parent.dref(); }
    EVO_PatSetup *GetPatSetup() const      { return patSetup.dref(); }
    int           GetRowIndex() const      { return rowIndex; }
    int           GetSectionIndex() const  { return sectionIndex; }
    bool          GetPrimaryPeriod() const { return primaryPeriod; }

    const Expr   *GetUserValue() const     { return GetExpr(EV_TS_USER); }
    const Expr   *GetActual() const        { return GetExpr(EV_TS_ACTUAL, true); }
    const Expr   *GetError() const         { return GetExpr(EV_TS_ERROR, true); }
    const Expr   *GetA0Period() const;
    const char   *GetSectionName() const;
    const char   *GetSyncName() const;
    const char   *GetClkType() const;

    void          IncSectionIndex()            { ++sectionIndex; }
    void          DecSectionIndex()            { --sectionIndex; }
    void          IncRowIndex()                { ++rowIndex; }
    void          DecRowIndex()                { --rowIndex; }
    void          SetPrimaryPeriod(bool value) { primaryPeriod = value; }
    bool          SetUserValue(const char *val);

    void DebugDump(FILE *file = stderr, int indent = 0) const;

private:
    // disallow implicit methods
    CTestSyncRefRow(const CTestSyncRefRow &);
    CTestSyncRefRow &operator=(const CTestSyncRefRow &);

    const Expr *GetExpr(EV_TS_DisplayFields field, bool getDisp = false) const;

    EVO_CTestPtr    parent;
    EVO_PatSetupPtr patSetup;
    int             rowIndex; // index to sync ref row in EVO_PatSetup
    int             sectionIndex;
    bool            primaryPeriod;
};

typedef BaseSharedShm1D<CTestDigitalRow> CTestDigitalRowArray;
typedef BaseSharedShm1D<CTestInstrRow>   CTestInstrRowArray;
typedef BaseSharedShm1D<CTestSyncRefRow> CTestSyncRefRowArray;

class CTestTimingSupport : public BaseSharedObject
{
public:
    enum TimingType { AllTypes, Digital, Instrument, SyncRef };

    CTestTimingSupport(const EVO_CTest *parent);
    CTestTimingSupport(const CTestTimingSupport &timing, const EVO_CTest *parent);
    ~CTestTimingSupport();

    void UpdateRows();
    void UpdateRows(TimingType type, const EVO_Test *test,
                    const BaseSymbol *setup, int row, TableChangeType changeType);
    void UpdateRows(const EVO_Test *test, const BaseSymbol *setup, bool add);

    void AddRows(int sectionIndex);
    void RemoveRows(int sectionIndex);
    void AddRows(const EVO_Test *test, int sectionIndex);
    void RemoveRows(const EVO_Test *test, int sectionIndex);

    void ClearAllPrimaryPers();
    bool HasPrimaryPeriod() const;

    // Digital Timing Rows
    int              GetNumDigitalRows() const;
    CTestDigitalRow *GetDigitalRow(int row) const;

    // Instrument Timing Rows
    int              GetNumInstrRows() const;
    CTestInstrRow   *GetInstrRow(int row) const;

    // Sync Reference Timing Rows
    int              GetNumSyncRefRows() const;
    CTestSyncRefRow *GetSyncRefRow(int row) const;

    
    // Primary Period
    bool SetDigitalPrimaryPeriod(const BaseSymbol *patSetup, const char *waveformRef,
                                 CTestDigitalRow::RowType rowType);
    bool SetInstrPrimaryPeriod(const BaseSymbol *patSetup, const char *row);
    bool SetSyncRefPrimaryPeriod(const BaseSymbol *patSetup, const char *row);

    void DebugDump(FILE *file = stderr, int indent = 0) const;

private:
    // disallow implicit methods
    CTestTimingSupport(const CTestTimingSupport &);
    CTestTimingSupport &operator=(const CTestTimingSupport &);

    EVO_CTest *GetParent() const { return parent.dref(); }

    CTestDigitalRow *AddDigitalRow(CTestDigitalRow::RowType  type,
                                   const EVO_CTest          *parent,
                                   const EVO_PatSetup       *patSetup,
                                   int                       secIndex,
                                   int                       index,
                                   int                       pos);
    void RemoveDigitalRow(CTestDigitalRow::RowType  type,
                          const EVO_PatSetup       *patSetup,
                          int                       secIndex,
                          int                       index);

    void AddInstrRow(const EVO_CTest      *parent,
                     const EVO_PatSetup   *patSetup,
                     int                   sectionIdx,
                     int                   rowIdx,
                     int                   pos);

    void AddSyncRefRow(const EVO_CTest    *parent,
                       const EVO_PatSetup *patSetup,
                       int                 sectionIdx,
                       int                 rowIdx,
                       int                 pos);

    void RemoveRows(int secIdx, const BaseSymbol *setup);
    void RemoveRows(TimingType type, const BaseSymbol *setup, int rowIdx);

    void AddRows(TimingType type, const EVO_Test *test, const BaseSymbol *setup,
                 int rowIdx, bool insert);
    void AddRows(const EVO_PatSetup *psetup, int secIdx, const EVO_CTest *ctest,
                 TimingType type = AllTypes, int rowIndex = -1, int pos = -1);

    EVO_CTestPtr         parent;
    CTestDigitalRowArray digitalRows;
    CTestInstrRowArray   instrRows;
    CTestSyncRefRowArray syncRefRows;
};

class EVO_CTest : public EVO_Test  {
    
public:
  enum Metrics { METRICS_OFF, METRICS_ON, METRICS_AVERAGE };
  static const char* GetMetricsString(Metrics);

  static const char* GetStateString(EVCT_Status::State state)
  { return EVCT_Status::GetStateString(state); }
  
  enum SortStatus {
    VIRGIN             = 0X0000,
    AUTO_SORT_READY    = 0X0001,
    METRICS_COLLECTED  = 0X0002,
    INITIAL            = VIRGIN
  };

  // various user edit events that need to be sent to interested
  // tools.
  enum UI_EVENTS {    ADD_SECTION_EVENT, 
                      ADD_TEST_EVENT, 
                      AUTO_COMPUTE_EVENT, 
                      AUTO_SORT_EVENT,
                      ENABLE_SECTION_EVENT,
                      INSERT_SECTION_EVENT,
                      INSERT_TEST_EVENT, 
                      MOVE_ROW_EVENT, 
                      REMOVE_SECTION_EVENT, 
                      REMOVE_TEST_EVENT,
                      RENAME_SECTION_EVENT,
                      REPLACE_TEST_EVENT, 
                      RESYNC_TABLE_EVENT,
                      SET_METRICS_EVENT,
                      SET_SERIAL_EVENT, 
                      SET_STATE_EVENT, 
                      TEST_CHANGED_EVENT,
                      WAVE_PERIOD_EVENT, 
                      WAVE_PP_EVENT,
                      ATTR_CHANGE_EVENT,
                      DISPLAY_PERIOD_CHANGED,
                      RESOURCE_ROW_CHANGED,
                      RESOURCE_TABLE_CHANGED };
  
  EVO_CTest(const EVO_SharedFlowNode *parent = 0);
  EVO_CTest(const char* name);

  // temporarily move the copy ctor to private because the implementation is not
  // complete and I don't want anyone external calling it for now
  //EVO_CTest(const EVO_CTest &test);

  // this function should be called whenever an EVO_CTest is being loaded in test tool
  void IsBeingLoadedByTestTool();
  
  bool SerialEnabled() const { return serialEnable; }
  void SetSerialEnable(bool enable);

  Metrics GetMetricsMode() const { return metricsMode; }
  void SetMetricsMode(Metrics m);

  EVCT_Status::State GetState() const { return status.GetState(); }

  // by default sets all the flags dirty
  // if the sync flag should not be changed, then pass in false
  void SetStatusFlagsDirty(bool alsoSync = true)
  { status.SetAllFlagsDirty(alsoSync); }

  bool AutoComputeBase() const { return autoComputeBase; }
  void SetAutoComputeBase(bool autoCompute);
  
  int NumSections() const { return sections.LargestDefined() + 1; }
  const char* GetSectionName(int sectionIndex) const;
  bool ChangeSectionName(int sectionIndex, const char* newName);

  // adds new section to the end and returns the section index of the new section
  int AddSection(const char* name);
  
  void InsertSection(int beforeIndex, const char* name);
  void RemoveSection(int sectionIndex);

  void EnableSection(int sectionIndex, bool enableIt);
  bool IsSectionEnabled(int sectionIndex) const;

  int GetNumTestsInSection(int sectionIndex) const;
  const char* GetTestName(int sectionIndex, int testIndex) const;
  EVO_Test           *GetTest(int sectionIndex, int testIndex) const;
  EVO_FlowNode       *GetTestGroup(int sectionIndex, int testIndex) const;
  EVO_SharedFlowNode *GetTestGroupShared(int sectionIndex, int testIndex) const;
  
  void AddTestToSection(int sectionIndex, const char* testName, 
                        bool updateTimingRows = true, bool addTestToExecTable = false);
  void InsertTestInSection(int sectionIndex, int beforeIndex, const char* testName,
                           bool addTestToExecTable = false);
  bool ReplaceTestInSection(int sectionIndex, int testIndex, const char* newTestName,
                            bool addTestToExecTable = false);
  bool RemoveTestFromSection(int sectionIndex, int testIndex,
                             bool removeExecEntries = true);

  bool FindTest(const EVO_SharedFlowNode *testGrp, int &sectionIndex, int &testIndex) const;

  void SetAttributes (int sectionIndex, const char* attr);
  const char* GetAttributes (int sectionIndex) const;

  Expr *GetTestResult(int sectionIndex, int testIndex) const;
  Expr *GetExecEntryResult(int which) const;
  const char* GetExecEntryResultStr(int which,
                                    ev_ExprDisplayMode dm = Expr::GetDisplayMode());

  // these "ExecSection" functions provide the number of sections actually present in
  // the ExecuteTable 
  int GetNumExecEntries() const { return executeEntries.NumEntries(); }
  const char* GetExecEntryName(int which) const; // this is <test-name>.<block-name>
  int GetExecEntrySectionIndex(int which) const;
  int GetExecEntryPhaseNum(int which) const;
  const char* GetExecEntryWaitTime(int which) const;
  const char* GetExecEntryDuration(int which) const;
  const char* GetExecEntryElapsedTime(int which) const;
  const EVO_FlowNode *GetExecEntryTestGroup(int which) const;
  int                 GetExecEntryBlockIndex(int which) const;

  bool IsExecMovableAfter(int startIndex, int numRows, int afterIndex, 
                          bool issueError = true, EV_String *returnedErrStr = NULL) const;
  bool MoveExecRowsAfter(int startIndex, int numRows, int afterIndex, 
                         bool issueError = true);
  bool IsExecMovableBefore(int startIndex, int numRows, int beforeIndex, 
                           bool issueError = true, EV_String *returnedErrStr = NULL) const;
  bool MoveExecRowsBefore(int startIndex, int numRows, int beforeIndex, 
                          bool issueError = true);

  void ResyncExecuteTable(bool warnUser = true);
  
  // This is used by test objects to notify their CTest ancestors about changes to
  // themselves. When called for any of the block changes, the changeData should be
  // the block index. 
  void TestChanged(EVO_Test *test, EVO_Test::WhatChanged change, int changeData,
                   const BaseSymbol *obj, int row, int type);
  void TestGroupRenamed(const char *newName);

  void UpdateTimingRows();
  void UpdateTimingRows(CTestTimingSupport::TimingType type, const EVO_Test *test,
                        const BaseSymbol *setup, int row, TableChangeType changeType);
  void UpdateTimingRows(int sectionIndex, bool add);
  void UpdateTimingRows(const EVO_Test *test, int sectionIndex, bool add);
  void UpdateTimingRows(const EVO_Test *test, const BaseSymbol *setup, bool add);
  int  FindSectionIndex(const BaseSymbol *test) const;

  void RecomputeBasePeriod();
  bool SetDigitalRowPrimaryPeriod(int row, bool on);
  bool SetInstrRowPrimaryPeriod(int row, bool on);
  bool SetSyncRefRowPrimaryPeriod(int row, bool on);

  static void SetActiveSites (const ev_SiteInfo& sites);
  
  void AutomaticSort ();
  
  int GetTestGroupIndex(int sectionIndex, int testIndex);

                    
  SortStatus GetSortStatus() const;
  void SetSortStatus(SortStatus stat);
  void ResetSortStatus(SortStatus stat);
  bool IsSortStatusSet(SortStatus stat) const;

  void ResetMetricsTimes ();
  int GetMetricsAverageCounter () const { return metricsAverageCount; }
  void IncMetricsAverageCounter () { metricsAverageCount++; }
  void ResetMetricsAverageCounter () { metricsAverageCount = 0; }
  void SetEntrySetupTime (double t) { entrySetupTime = t; }
  double GetEntrySetupTime () const { return entrySetupTime; }
  void SetExitSetupTime (double t) { exitSetupTime = t; }
  double GetExitSetupTime () const { return exitSetupTime; }
  void SetTotalCTestTime (double t) { totalCTestTime = t; }
  double GetTotalCTestTime () const { return totalCTestTime; }
  const char *GetTotalCTestTimeStr () const;
  void SetLastElapsedTime (double t) { lastElapsedTime = t; }
  double GetLastElapsedTime () const { return lastElapsedTime; }
  void SetEntryExitStartTime (double t) { entryExitStartTime = t; }
  double GetEntryExitStartTime () const { return entryExitStartTime; }
  // EV_MultiSSMcl &GetSSMcl () const { return ((EVO_CTest *) this) -> SSMcl; }; Not exported since its to be used. Used only for creation of parallel timing SS

  const CTestTimingSupport &GetTimingSupport() const { return timingSupport; }

  bool GetDisplayPeriod() const { return displayPeriod; }
  void SetDisplayPeriod(bool period);

  bool SetDigitalPrimaryPeriod(const BaseSymbol *patSetup, const char *wfRef,
                               CTestDigitalRow::RowType type);
  bool SetInstrPrimaryPeriod(const BaseSymbol *patSetup, const char *row);
  bool SetSyncRefPrimaryPeriod(const BaseSymbol *patSetup, const char *row);

  //// for Unison GUI support:
  //// every row has the same # of columns and the 1st row is column titles

  // Sections Table CellMatrix

  int              GetNumSectionCellRows() const;
  int              GetMaxNumSectionCellCols() const;
  UTL_ToolCellData GetSectionCellData(int row, int col);
  bool             SetSectionCellValue(int row, int col, const char *newValue);

  void             InsertSectionCellCol(int col, const char *section);
  void             DeleteSectionCellCol(int col);
  void             InsertSectionCellRow(int row, int col, const char *testGrp);
  void             DeleteSectionCellRow(int row, int col);
  
  // Attributes Table CellMatrix

  int              GetNumAttrCellRows() const;
  int              GetMaxNumAttrCellCols() const;
  UTL_ToolCellData GetAttrCellData(int row, int col);
  bool             SetAttrCellValue(int row, int col, const char *newValue);

  // Timing Tables CellMatrix

  int              GetNumDigitalCellRows() const;
  int              GetMaxNumDigitalCellCols() const;
  UTL_ToolCellData GetDigitalCellData(int row, int col);
  bool             SetDigitalCellValue(int row, int col, const char *newValue);
  bool             IsPrimaryDigitalCell(int col) const;
  bool             IsUserValDigitalCell(int col) const;

  int              GetNumInstrCellRows() const;
  int              GetMaxNumInstrCellCols() const;
  UTL_ToolCellData GetInstrCellData(int row, int col);
  bool             SetInstrCellValue(int row, int col, const char *newValue);
  bool             IsPrimaryInstrCell(int col) const;
  bool             IsUserValInstrCell(int col) const;

  int              GetNumSyncCellRows() const;
  int              GetMaxNumSyncCellCols() const;
  UTL_ToolCellData GetSyncCellData(int row, int col);
  bool             SetSyncCellValue(int row, int col, const char *newValue);
  bool             IsPrimarySyncCell(int col) const;
  bool             IsUserValSyncCell(int col) const;

  void             SetAllDigitalPrimary(bool on) { SetDigitalRowPrimaryPeriod(-1, on); }
  void             SetAllInstrPrimary(bool on)   { SetInstrRowPrimaryPeriod(-1, on); }
  void             SetAllSyncPrimary(bool on)    { SetSyncRefRowPrimaryPeriod(-1, on); }

  // Execution Table CellMatrix

  int              GetNumExecCellRows() const;
  int              GetMaxNumExecCellCols() const;
  UTL_ToolCellData GetExecCellData(int row, int col);
  int              GetNumExecCellSectionCols() const;
  bool             SetExecCellSectionEnable(int col, bool enable);

  bool             MoveUpExecCellRows(int startRow, int numRows)
                       { return MoveExecRowsBefore(startRow - 1, numRows, startRow - 2); }
  bool             MoveDownExecCellRows(int startRow, int numRows)
                       { return MoveExecRowsAfter(startRow - 1, numRows, startRow - 1 + numRows); }
  bool             MoveBeforeExecCellRows(int startRow, int numRows, int toRow)
                       { return MoveExecRowsBefore(startRow - 1, numRows, toRow - 1); }
  bool             MoveAfterExecCellRows(int startRow, int numRows, int toRow)
                       { return MoveExecRowsAfter(startRow - 1, numRows, toRow - 1); }

  typedef std::vector<const char *> Options;
  void             GetSerialOptions(Options &options) const;
  void             GetMetricsOptions(Options &options) const;

  bool             DoExecute(); // for execution from tool

  EVO_Test *CloneCTest(const EVO_SharedFlowNode *parent, const FlowNodeMap *nodeMap);

  // ART test
  void Test();

  // Helper function to notify registered tools that something
  // has changed. 02-16-2006 MEM
  void DoNotify(int msg1 = 0, int msg2 = 0, int msg3 = 0);

  enum EXEC_BUTTONS { RESYNC, METRICS, AUTO_SORT, SERIAL };
  bool IsButtonEnabled(EXEC_BUTTONS button) const;

  static bool SupportsConcurrentExec();
  void ForceReconfig ();

  // Need to Execute with Breakpoints in context.  There's a if statement that sets context and Execute
  // needs to happen inside that if to remain in context.
  boolean ExecuteInContext();

  EVO_FlowNode* GetActiveTestGroup() { return activeTestGroup.dref(); }

#if PHASE_EXEC_LIB
  // Methods to support the trigger resource management
  bool IsTriggerValid (evST_trigger_t trig_type, boolean display_error, const char *forced_resource_name) const;
#endif

  // make public for BaseSymbolLoadVisitor
  EVCT_ExecuteTable& GetExecuteEntries() { return executeEntries; }
  bool CheckForNonRuntimeConflicts(bool issueError);
  void AddExecuteEntry(EVCT_ExecuteEntry *entry) { executeEntries.AddEntry(entry); }
  void CreateExecTableSerialLinks() { executeEntries.CreateSerialLinks(); }
  bool HasPrimaryPeriod() const;

protected:
  ~EVO_CTest();
  virtual boolean ParseAndLoad__vtl();
  virtual void    SetAncChange__vtl(BaseStatusObj*    obj,
                                    const EVO_Status& status,
                                    EVO_StatusData*   statData);
  virtual void    DebugDump__vtl(FILE*        file   = stderr,
                                 unsigned int indent = 0,
                                 const char*  select = NULL) const;
  virtual EVO_Test* Clone__vtl(const EVO_SharedFlowNode *parent);
  virtual void Init__vtl() { Init(); }

  virtual const ev_type* GetSetupObjectTypes__vtl(evt_object_type) const;
  virtual bool IsValidSetupObjectType__vtl(evt_object_type, ev_type) const;

private:
  bool initialized;
  bool portsInitialized;

  bool serialEnable;    // enables serial execution
  Metrics metricsMode;  // determines if/how to collect execution metrics
  EVCT_Status status;
  bool autoComputeBase;
  
  EVCT_SectionArray sections;
  EVCT_ExecuteTable executeEntries;
  CTestTimingSupport timingSupport;

  int basePeriodCatIndex; // the category index for this CTest in EV_BasePeriodSpec

  int testMethodIndex;
  int metricsAverageCount;
  double entrySetupTime;
  double exitSetupTime;
  double totalCTestTime;
  double lastElapsedTime;
  double entryExitStartTime;
  SortStatus sortStatus;
  ExprPtr ActualBasePer;
  EVs_BasePeriodModes BasePeriodMode; // mode in which baseperiod is currently configured

  EVO_TestPtr activeTest;
  EVO_FlowNodePtr activeTestGroup;

  bool globalEntryLevelDefined;
  bool globalExitLevelDefined;

  bool displayPeriod; // true = Period, false = Frequency

  // for Unison GUI support
  UTL_ToolCellMatrix sectionCellMatrix;
  UTL_ToolCellMatrix attrCellMatrix;
  UTL_ToolCellMatrix digitalCellMatrix;
  UTL_ToolCellMatrix instrCellMatrix;
  UTL_ToolCellMatrix syncCellMatrix;
  UTL_ToolCellMatrix execCellMatrix;
  IntArray           execSectionMap; // section to column map
  
  // temporarily move the copy ctor to private because the implementation is not
  // complete and I don't want anyone external calling it for now
  EVO_CTest(const EVO_CTest &test, const EVO_SharedFlowNode *parent, const FlowNodeMap *nodeMap = 0);
  
  void Init();
  void UpdateMCLs (evt_object_type otype);
  
  EVO_SharedFlowNode* LookupTest(const char* testName) const;
  bool IsTestValidForCTest(EVO_SharedFlowNode &testGrp) const;
  void DoNewTestUpdates(EVO_SharedFlowNode &testGrp, int sectionIndex, int testIndex,
                        UI_EVENTS uiEvent, bool updateTimingRows = true,
                        bool addTestToExecTable = false);

  // This version should be called only when adding a new test to a section.
  void SetBasePeriodParam(int sectionIndex);
  // This version should be called for removing tests and for all other changes
  // related to the updating of a PSeq in a test
  void SetBasePeriodParams();
  
  friend class EVCT_TestIterator;  // make this a friend so it can access the sections
  EVCT_Section* GetSection(int index);
  const EVCT_Section* GetSection(int index) const;

  bool SectionNameExists(const char *sectName) const;

  // These functions perform the indicated check if their corresponding flag is dirty.
  // After that, they return true if their flag is in its error state.
  // Note that these functions reside in either EVCT_Status.cxx or in
  // EVO_CTest_Stage3.cxx if they need tester dependent code.
  // If returnedErrStr is not NULL, then this is set with the error string.
  bool CheckForSpecConflict(bool issueError, EV_String *returnedErrStr = NULL);
  bool CheckForNeedsResync(bool issueError, EV_String *returnedErrStr = NULL);
  bool CheckForAttrConflict();

  // CheckForPinsConflict checks for pins conflicts within the PSeqs, and
  // sets the PINS_CONFLICT flag if there is a conflict
  bool CheckForPinsConflict();

  // This function checks all the conflicts and returns true if any conflicts exist.
  bool CheckForAllConflicts(bool issueError);

  // Some conflicts can only be checked for at runtime, others can be done anytime.
  // These two functions split them up so the non-runtime ones can be checked at load 
  // time. CheckForAllConflicts calls both of these.
  //bool CheckForNonRuntimeConflicts(bool issueError);
  bool CheckForRuntimeConflicts(bool issueError);

  void ConfigActualBase(EVs_BasePeriodModes mode, bool force_resolve = false);

  // for Unison GUI support

  typedef std::set<int> SectionSet;
  void CreateExecCellMatrix(int numCols, const SectionSet &sections);
  int  GetExecCellMatrixRow(int row) const;
  int  FindExecSection(int sectionIdx) const;

  static const UTL_StaticCellRow *GetStaticSectionCellMatrix();
  static const UTL_StaticCellRow *GetStaticAttrCellMatrix();
  static const UTL_StaticCellRow *GetStaticDigitalCellMatrix();
  static const UTL_StaticCellRow *GetStaticInstrCellMatrix();
  static const UTL_StaticCellRow *GetStaticSyncCellMatrix();
  
  // helpers for accessing the status flags
  bool IsSpecFlagDirty() const { return (status.GetSpecFlag() == EVCT_Status::DIRTY); }
  bool HasSpecConflict() const { return (status.GetSpecFlag() == EVCT_Status::HAS_ERROR); }
  void SetSpecFlagDirty() { status.SetSpecFlag(EVCT_Status::DIRTY); }
  void SetSpecConflict() { status.SetSpecFlag(EVCT_Status::HAS_ERROR); }
  void ClearSpecFlag() { status.SetSpecFlag(EVCT_Status::NO_ERROR); }

  bool IsPinsFlagDirty() const { return (status.GetPinsFlag() == EVCT_Status::DIRTY); }
  bool HasPinsConflict() const { return (status.GetPinsFlag() == EVCT_Status::HAS_ERROR); }
  void SetPinsFlagDirty() { status.SetPinsFlag(EVCT_Status::DIRTY); }
  void SetPinsConflict() { status.SetPinsFlag(EVCT_Status::HAS_ERROR); }
  void ClearPinsFlag() { status.SetPinsFlag(EVCT_Status::NO_ERROR); }

  bool IsAttrFlagDirty() const { return (status.GetAttrFlag() == EVCT_Status::DIRTY); }
  bool HasAttrConflict() const { return (status.GetAttrFlag() == EVCT_Status::HAS_ERROR); }
  void SetAttrFlagDirty() { status.SetAttrFlag(EVCT_Status::DIRTY); }
  void SetAttrConflict() { status.SetAttrFlag(EVCT_Status::HAS_ERROR); }
  void ClearAttrFlag() { status.SetAttrFlag(EVCT_Status::NO_ERROR); }

  bool IsSyncFlagDirty() const { return (status.GetSyncFlag() == EVCT_Status::DIRTY); }
  bool NeedsResync() const { return (status.GetSyncFlag() == EVCT_Status::NEEDS_RESYNC); }
  void SetSyncFlagDirty() { status.SetSyncFlag(EVCT_Status::DIRTY); }
  void SetNeedsResync() { status.SetSyncFlag(EVCT_Status::NEEDS_RESYNC); }
  void ClearSyncFlag() { status.SetSyncFlag(EVCT_Status::NO_ERROR); }

  virtual void GenericWalk__vtl ();
  virtual int ExecMasks__vtl (boolean);
  virtual void SetEntryPoint__vtl (evm_BaseTestMethod::TMFunction entrypoint);
  virtual boolean PutSetupObject__vtl (evt_object_type, const char *, ev_type, int);
  virtual boolean PutSetupObject__vtl (evt_object_type, BaseSymbol *, int);
  virtual boolean DelSetupObject__vtl (evt_object_type, int);
  virtual int GetBasePeriodCategoryIndex__vtl();

  // for Concurrent Test, this return the title of the given block in the
  // activeTest, which is the currently executing test 
  virtual const char *GetTitle__vtl (int) const;
  virtual void MarkTimingSetupDirty__vtl ();

  void RegisterMajorIdForTest(EVO_FlowNode *fn);
  
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
  void SetActiveTestIndex (int test_index);
#endif

  virtual const char *GetDisplayName__vtl() const; // return shared flow node name it resides

  virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);
  virtual void SetupTestSegmentConfig__vtl ();
  virtual void UnSetFlowNodeExecutionContext__vtl ();
  virtual void StartSetupTimer__vtl (evt_object_type);
  virtual void StopSetupTimer__vtl (evt_object_type);
  virtual void ReadyEntryObjects__vtl (boolean);
  virtual boolean NeedReadyEntryObjects__vtl ();
  virtual boolean IsTimingSetupDirty__vtl ();
  virtual boolean SetupEntryObjects__vtl (evTestSetupContext);
  virtual void SetupExitObjects__vtl (boolean, boolean);
  virtual void ExecEntryObjects__vtl (boolean, boolean);
  virtual void ExecExitObjects__vtl (boolean, boolean);
  virtual void SubmitPWTObjectsForFlowNode__vtl(EVO_FlowNode*);
  virtual void PatternResync__vtl (boolean);
  virtual boolean Execute__vtl();
  virtual void InitResults__vtl();
  virtual boolean EnableTestSegmentContext__vtl ();

  // SPR146739: Virtual side of the API for calling execute on a TestGroup in FlowTool
  virtual bool DoExecute__vtl (EVO_FlowNode *) { return DoExecute(); }

  void UpdateResult(const ev_SiteInfo&, const ev_multi_int32 &);

  friend class EVA_CTest;
  void ClearExecuteTable()  { executeEntries.EmptyTheTable(); }
  //void AddExecuteEntry(EVCT_ExecuteEntry *entry)
  //{ executeEntries.AddEntry(entry); }
  //void CreateExecTableSerialLinks() { executeEntries.CreateSerialLinks(); }
  
  typedef double (EVCT_ExecuteEntry::*ExecTimeFunc)() const;
  const char* FormatExecTime(int, ExecTimeFunc, bool waitTime = false) const;

  int AllocateTestGroupIndex();
  Expr *ObtainActualBasePerExpr();
  bool IsExecModeSerial();
  void CheckExecuteEntryForAutoSort ();

  void UpdatePrimPerMode(bool setPrimPerMode, bool turnOnPrimPer);
  void SavePrimaryPeriods(FILE *file, const char *indent) const;
};
