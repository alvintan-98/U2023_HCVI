////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      EVO_CTest.cxx
// Created:     Tuesday November 29, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/29/05       Initial implementation, diana_PMOS_105201
//
////////////////////////////////////////////////////////////////////////////////

#include <EVO_CTest.hxx>

#include <unistd.h>  // 106407 02-16-2006 MEM 
#include <Profiler/Region_Timer.hxx>

#include <Levels.hxx>
#include <PinState.hxx>
#include <GhostExec.hxx>

#include <UTL_UTest.h>

#if PHASE_EXEC_LIB
#include <RunTimeData.hxx>
#include <UtlDatalogMethod.h>
extern boolean evtc_is_resetting;
#include <alloca.h>
#include <RestoreActiveSites.h>
#include <UTLProgramSection.h>
#include <UTL_ModelInterface.h>
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLProgramSectionSupport.h"
#endif




//------------------------------------------------------------------------------
//
//                         class EVO_CTest
//


//------------------------------------------------------------------------------
const char* EVO_CTest::GetMetricsString(Metrics m)
{
  switch (m) {
    case METRICS_OFF:     return "Off";
    case METRICS_ON:      return "On";
    case METRICS_AVERAGE: return "Average";
  }
  return "";
}


//------------------------------------------------------------------------------

EVO_CTest::EVO_CTest(const EVO_SharedFlowNode *parent)
  : EVO_Test(EV_CTEST, parent),
    initialized(false),
    portsInitialized(false),
    serialEnable(false),
    metricsMode(METRICS_OFF),
    status(),    
    autoComputeBase(false),
    sections(BASE_SYMBOL_SHMINFO, 4),
    executeEntries(this),
    timingSupport(this),
    basePeriodCatIndex(-1),
    testMethodIndex(-1),
    metricsAverageCount (0),
    entrySetupTime (-1),
    exitSetupTime (-1),
    totalCTestTime (-1),
    lastElapsedTime (-1),
    entryExitStartTime (-1),
    sortStatus (INITIAL),
    ActualBasePer (),
    BasePeriodMode (EVs_PeriodAddrMode),
    activeTest(),
    activeTestGroup(),
    globalEntryLevelDefined (false),
    globalExitLevelDefined (false),
    displayPeriod(false),
    sectionCellMatrix(GetStaticSectionCellMatrix()),
    attrCellMatrix(GetStaticAttrCellMatrix()),
    digitalCellMatrix(GetStaticDigitalCellMatrix()),
    instrCellMatrix(GetStaticInstrCellMatrix()),
    syncCellMatrix(GetStaticSyncCellMatrix()),
    execSectionMap(BASE_SHARED_SHMINFO, -1) // default value -1
{
  if (parent)
    Init();

}


EVO_CTest::EVO_CTest(const char* name)
  : EVO_Test(name, EV_CTEST),
    initialized(false),
    portsInitialized(false),
    serialEnable(false),
    metricsMode(METRICS_OFF),
    status(),    
    autoComputeBase(false),
    sections(BASE_SYMBOL_SHMINFO, 4),
    executeEntries(this),
    timingSupport(this),
    basePeriodCatIndex(-1),
    testMethodIndex(-1),
    metricsAverageCount (0),
    entrySetupTime (-1),
    exitSetupTime (-1),
    totalCTestTime (-1),
    lastElapsedTime (-1),
    entryExitStartTime (-1),
    sortStatus (INITIAL),
    ActualBasePer (),
    BasePeriodMode (EVs_PeriodAddrMode),
    activeTest(),
    activeTestGroup(),
    globalEntryLevelDefined (false),
    globalExitLevelDefined (false),
    displayPeriod(false),
    sectionCellMatrix(GetStaticSectionCellMatrix()),
    attrCellMatrix(GetStaticAttrCellMatrix()),
    digitalCellMatrix(GetStaticDigitalCellMatrix()),
    instrCellMatrix(GetStaticInstrCellMatrix()),
    syncCellMatrix(GetStaticSyncCellMatrix()),
    execSectionMap(BASE_SHARED_SHMINFO, -1) // default value -1
{
  //Init();
}


EVO_CTest::EVO_CTest(const EVO_CTest &test, const EVO_SharedFlowNode *parent,
                     const FlowNodeMap *nodeMap)
  : EVO_Test(test, parent),
    initialized(false),
    portsInitialized(true), // EVO_Test copy ctor already copied these what we are cloning
    serialEnable(test.serialEnable),
    metricsMode(test.metricsMode),
    status(test.status),
    autoComputeBase(test.autoComputeBase),
    sections(BASE_SYMBOL_SHMINFO, 1, test.NumSections()), 
    executeEntries(this, test.executeEntries, nodeMap),
    timingSupport(test.timingSupport, this),
    basePeriodCatIndex(-1),
    testMethodIndex(test.testMethodIndex),
    metricsAverageCount (test.metricsAverageCount),
    entrySetupTime (test.entrySetupTime),
    exitSetupTime (test.exitSetupTime),
    totalCTestTime (test.totalCTestTime),
    lastElapsedTime (test.lastElapsedTime),
    entryExitStartTime (test.entryExitStartTime),
    sortStatus (test.sortStatus),
    ActualBasePer(), // don't copy this, it is specific to each CTest, Init creates it
    BasePeriodMode (test.BasePeriodMode),
    activeTest(),
    activeTestGroup(),
    globalEntryLevelDefined (test.globalEntryLevelDefined),
    globalExitLevelDefined (test.globalExitLevelDefined),
    displayPeriod(test.displayPeriod),
    sectionCellMatrix(GetStaticSectionCellMatrix()),
    attrCellMatrix(GetStaticAttrCellMatrix()),
    digitalCellMatrix(GetStaticDigitalCellMatrix()),
    instrCellMatrix(GetStaticInstrCellMatrix()),
    syncCellMatrix(GetStaticSyncCellMatrix()),
    execSectionMap(test.execSectionMap, BASE_SHARED_SHMINFO)
{
  // Set the TestStatus in the base class to segment out of date.
  // and do not copy the domainId in the Section.
  
  // copy the sections
  for (int i = 0; i < test.NumSections(); i++)
    sections[i] = new(BASE_SYMBOL_SHMINFO) EVCT_Section(*test.GetSection(i), this, nodeMap);

  // Make all the BasePeriodSpec params for this test.
  // This copy constructor is called from FlowTool when making a new CTest from an
  // existing one.  In that context, the newly being made SharedFlowNode of that
  // CTest does not have its name yet.  It is copy constructed anonymously and then
  // renamed. We need its name to make the BasePeriod expr, so don't do this if it
  // does not have its name yet.  When the rename happens, the BasePeriod Params will 
  // be updated.  I don't think there is any context where this constructor is called 
  // when the parent is already named, but just in case check it and get the
  // BasePeriod params set up now if it is named.
  //
  // We have the same issue when calling Init because it makes the Result expr and
  // needs the name.
  if (parent  &&  parent->GetName() != NULL) {
    Init();
    SetBasePeriodParams();
  }
}


void EVO_CTest::Init()
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  if (initialized) return;

  // create result expression if we don't have one already
  // we will already have one when we come in through the clone logic
  Expr *result = GetResultPtr();
  if (result == NULL) {
    result = NewArgExpr(EXPR_ENUM, "TM_RESULT:", FALSE,
                        GetSharedString(EVT_RESULT_EXPR));
    result->FixType(ExprType("TM_RESULT:")); // don't allow type to change
    result->Jam("TM_RESULT:TM_NOTEST"); // MEM 136312 09/20/2011
    PutResultPtr(result);
  }

  // create default port expressions - note that we don't do this when cloning
  // that constructor sets portsInitialized to true
  if (!portsInitialized) {
    Expr *port0 = AllocPort(0);
    if (port0)
      port0->Change (".Result = TM_RESULT:TM_PASS");
    Expr *port1 = AllocPort(1);
    if (port1)
      port1->Change ("TRUE" );
    portsInitialized = true;
  }
  
  // create a category for this CTest in the EV_BasePeriodSpec
  // 
  // diana, 10/06 - note that I removed a tr_assert - I thought we were not suppose
  // to be adding those in new code and the AddCCTestCat can only fail
  // if this or our name is NULL and that is not possible except under extreme failures
  basePeriodCatIndex = EV_BasePeriodSpec::AddCCTestCat(GetTestGroupExprParent()->GetDisplayName());

  // configure our ActualBasePer expression
  ConfigActualBase(BasePeriodMode, true);

  // mark the attribute dirty, so as its validation is called
  SetAttrFlagDirty ();

  // Mark the flag in TestProg to indicate that program has Concurrent Test usage
  EV_CURTP -> SetConcurrentTestUsed (TRUE);

  // Force user mode to 'Serial' - if tester cannot support ConcurrentTest
  if (EVO_CTest::SupportsConcurrentExec() == false) {
      serialEnable = true;
  }

  initialized = true;
}


EVO_CTest::~EVO_CTest()
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  // The base class should really just handle this, but instead it has a tr_assert if
  // the result expr is not null - not sure why so better just go with it
  ClearResultPtr();
  
  int num_sections = NumSections ();
  for (int sectionIndex = 0; sectionIndex < num_sections; sectionIndex++) {
    EVCT_Section *section = GetSection (sectionIndex);
    if (section != NULL) {
      // tell the section to remove this CTest from the ancestor list of all of its
      // tests - note that I cannot do this in the section destructor without adding
      // the CTest as a member variable and I'd rather not do that just for this
      section->RemoveAncestorFromTests(this);
      
      delete section;
    }
  }

  // NOTE -- I am specifically NOT removing the category in the EV_BasePeriodSpec
  // that was created for this CTest. I am only clearing the entries so that they no
  // longer reference the ActualBasePer expr in this CTest, which will no longer
  // exist by the time this destructor is done.  I am not deleting the category
  // because that would change the indices for all the categories after this one, and
  // the CTests that reference those indices would need to be notified. There is no
  // harm in leaving the category because no one will select it once this test no
  // longer exists, and when the test program is reloaded, it will not be recreated.
  EV_BasePeriodSpec::ClearCCBasePeriod(basePeriodCatIndex);

  if (!ActualBasePer.IsNull())
    delete ActualBasePer.dref();

}


// Function to determine whether or not the object is valid for the given sessionType

boolean 
EVO_CTest::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
   // this class is updated for unison
   return ((sessionType == EVX_UNISON_SESSION_TYPE) ? true : false);
}

EVO_Test* EVO_CTest::Clone__vtl(const EVO_SharedFlowNode *parent)
{
  return new(BASE_SYMBOL_SHMINFO) EVO_CTest(*this, parent);
}

EVO_Test *EVO_CTest::CloneCTest(const EVO_SharedFlowNode *parent, const FlowNodeMap *nodeMap)
{
  return new(BASE_SYMBOL_SHMINFO) EVO_CTest(*this, parent, nodeMap);
}


static ev_type EntryTypes[] = 
{ 
  EV_LEVELS, 
  EV_FUNCTION_CALL, 
  EV_NOTHING 
};

static ev_type ExitTypes[] = 
{ 
  EV_LEVELS, 
  EV_FUNCTION_CALL,
  EV_NOTHING 
};

static bool TypeIsInList(ev_type *typeList, ev_type eType)
{
  bool found = false;
  if (typeList != NULL) {
    for (int i = 0; typeList[i] != EV_NOTHING; i++)
      if (typeList[i] == eType)
        found = true;
  }
  return found;
}

const ev_type* EVO_CTest::GetSetupObjectTypes__vtl(evt_object_type setupType) const
{
  static ev_type noTypes[] = { EV_NOTHING };
  ev_type *validTypes = noTypes;

  switch (setupType) {
    case EVT_ON_ENTRY:
      validTypes = EntryTypes;
      break;
    case EVT_ON_EXIT:
      validTypes = ExitTypes;
      break;
    case EVT_MASK:
      // there are no mask setup objects in CTest
      break;
  }

  return validTypes;
}


bool EVO_CTest::IsValidSetupObjectType__vtl(evt_object_type setupType, 
                                            ev_type eType) const
{
  bool validType = false;

  switch (setupType) {
    case EVT_ON_ENTRY:
      validType = TypeIsInList(EntryTypes, eType);
      break;
    case EVT_ON_EXIT:
      validType = TypeIsInList(ExitTypes, eType);
      break;
    case EVT_MASK:
      // there are no mask setup objects in CTest
      break;
  }

  return validType;}


void EVO_CTest::TestGroupRenamed(const char *newName)
{
  // If we are being renamed because this CTest was just cloned, then the copy
  // constructor did not Init because Init needs to have the name to create expressions.
  if (!initialized)
    Init();
  else
    // First change the name of our category in the BasePeriodSpec -- note that this is
    // not completely necessary because we always reference it by index but will make
    // it nicer for debug purposes. 
    // Note we don't do this if we called initialize because it did this already.
    EV_BasePeriodSpec::ChangeCatName(basePeriodCatIndex, newName);

  // now redo all the expressions in the BasePeriodSpec for this CTest
  SetBasePeriodParams();
}


// Helper function to notify registered tools that something
// has changed. 106407 02-16-2006 MEM
void EVO_CTest::DoNotify(int msg1, int msg2, int msg3)
{
    // Notify can only send 4 items. We are using the 4th
    // item so that the tool can know if it was the reason 
    // this message was sent. The tool will compare the pids.
    Notify(msg1, msg2, msg3, (int16)getpid());
}


bool EVO_CTest::IsButtonEnabled(EXEC_BUTTONS button) const
{
  bool enabled = false;

  switch (button) {
    case RESYNC: 
      enabled = true;
      break;
    case METRICS: 
      enabled = true;
      break;
    case AUTO_SORT: 
      if (IsSortStatusSet (AUTO_SORT_READY))
        enabled = true;
      break;
    case SERIAL:
      if (SupportsConcurrentExec())
        enabled = true;
      break;
  }

  return enabled;
}


void EVO_CTest::IsBeingLoadedByTestTool()
{
  // for now the only thing we need to do is compare the current test enables against
  // the entries in the execute table when the sync flag is dirty
  CheckForNeedsResync(false);
}


void EVO_CTest::SetSerialEnable(bool enable) 
{ 
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    bool change = false;
    if (enable != serialEnable) {
	change = true;
    }
    serialEnable = enable;
    if (change) { // going from serial-to-concurrent or concurrent-to-serial
	SetPinsFlagDirty();
    }

    // 106407 02-16-2006 MEM
    // Notify any interested tools that an SetSerialEnable event
    // has occurred. 
    DoNotify(EV_INTERTOOL, SET_SERIAL_EVENT, (int)serialEnable);
}


void EVO_CTest::SetMetricsMode(Metrics m) 
{ 
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
    metricsMode = m; 

    // 106407 02-16-2006 MEM
    // Notify any interested tools that an SetMetricsMode event
    // has occurred. 
    DoNotify(EV_INTERTOOL, SET_METRICS_EVENT, (int)metricsMode);
}


void EVO_CTest::SetAutoComputeBase(bool autoCompute)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  autoComputeBase = autoCompute;

  if (autoComputeBase) {
    timingSupport.ClearAllPrimaryPers();
    ConfigActualBase(EVs_AutoConfigMode);
  }
  else {
    ConfigActualBase(EVs_PeriodAddrMode); // switch back to default base period.
  }

  // 106407 02-16-2006 MEM
  // Notify any interested tools that an SetAutoComputeBase event
  // has occurred. have the tool figure out what to do
  DoNotify(EV_INTERTOOL, AUTO_COMPUTE_EVENT, 0);
}


EVCT_Section* EVO_CTest::GetSection(int index)
{
  EVCT_Section *section = NULL;
  if (index >= 0  &&  index < NumSections())
    section = sections[index].dref();

  return section;
}


const EVCT_Section* EVO_CTest::GetSection(int index) const
{
  EVCT_Section *section = NULL;
  if (index >= 0  &&  index < NumSections())
    section = sections[index].dref();

  return section;
}


bool EVO_CTest::SectionNameExists(const char *sectName) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  if (sectName == NULL) return false;

  // see if we have a section with this name in this test
  for (int i = 0; i < NumSections(); i++)
    if (strcmp(GetSectionName(i), sectName) == 0) {
      EV_String errorStr;
      errorStr.sprintf("Concurrent Test %s already has a section named %s.\n"
                       "Duplicate section names are not permitted.",
                       GetDisplayName(), sectName);
      tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                       __FILE__, __LINE__, errorStr.getString());
      return true;
    }

  // also make sure the given name is not a reserved word
  BaseSymbol *bb = TR_FindSymbol (sectName, EV_RESERVED_WORD);
  if (bb != NULL) {
    tr_error_handler(CONTINUE, SYMBOL_TABLE, TR, "OBJEXIST", 0,
                     __FILE__, __LINE__, sectName, "ConcurrentTest Section",
                     sectName, ev_GetTypeStr(bb->GetType()));
    return true;
  }

  // check name syntax
  std::string err;
  if (!EV_CheckNameSyntax(sectName, err)) {
    tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, err.c_str());
    return true;
  }
  
  return false;
}


const char* EVO_CTest::GetSectionName(int sectionIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    return section->GetName();

  return NULL;
}

bool EVO_CTest::ChangeSectionName(int sectionIndex, const char* newName)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  if (SectionNameExists(newName)) return false;
    
  EVCT_Section *section = GetSection(sectionIndex);
  if (section)
  {
      section->SetName(newName);

      // 106407 02-16-2006 MEM
      // Notify any interested tools that an AddSection event
      // has occurred. sectionIndex is where the renamed section lives
      DoNotify(EV_INTERTOOL, RENAME_SECTION_EVENT, sectionIndex);
      return true;
  }

  return false;
}


int EVO_CTest::AddSection(const char* name)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  if (SectionNameExists(name))
    return -1;
  
  int sectionIndex = NumSections();
  EVCT_Section *section = new(BASE_SYMBOL_SHMINFO) EVCT_Section(name);
  sections[sectionIndex] = *section;

  // 106407 02-16-2006 MEM
  // Notify any interested tools that an AddSection event
  // has occurred. sectionIndex is where the new section lives
  DoNotify(EV_INTERTOOL, ADD_SECTION_EVENT, sectionIndex);
  
  return sectionIndex;
}


void EVO_CTest::InsertSection(int beforeIndex, const char* name)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  if (beforeIndex < 0  ||  SectionNameExists(name)) return;
  
  // if the given index is beyond the end of the array, the this will add the new
  // section to the end
  int newIndex = NumSections();
  
  if (beforeIndex < NumSections()) {
    sections.Skootch(beforeIndex);
    newIndex = beforeIndex;
  }

  EVCT_Section *section = new(BASE_SYMBOL_SHMINFO) EVCT_Section(name);
  sections[newIndex] = *section;

  // iterate the execute entries and increment the section indices for all the
  // sections after this one 
  for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++) {
    EVCT_ExecuteEntry *entry = executeEntries.GetEntry(execIndex);
    if (entry->GetSectionIndex() >= beforeIndex)
      entry->IncrSectionIndex();
  }

  if (newIndex < NumSections() - 1)
    UpdateTimingRows(newIndex, true);

  // 106407 02-16-2006 MEM
  // Notify any interested tools that an InsertSection event
  // has occurred. newIndex is where the new section lives
  DoNotify(EV_INTERTOOL, INSERT_SECTION_EVENT, newIndex);

  // I am not doing a needs resync here because it is not needed until a test
  // is added to this new section
}


void EVO_CTest::RemoveSection(int sectionIndex)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  if (sectionIndex >= 0  &&  sectionIndex < NumSections()) {
    bool sectionWasEmpty = true;
    
    // this operation requires a resync  and a mask check if the section contained tests
    EVCT_Section *section = GetSection(sectionIndex);
    if (section != NULL) {
      if (section->NumTests() > 0) {
        sectionWasEmpty = false;
        
        // removing tests can clear mask conflicts, so set this to dirty
        if (HasSpecConflict())
          SetSpecFlagDirty();

	// removing tests can clear pin conflicts, so set this to dirty
        if (HasPinsConflict())
	  SetPinsFlagDirty();

        // set to re-evaluate segment config
        SetTestStatus(EVT_SegmentOutofDate);

        // removal of a section requires resync
        SetNeedsResync();

        // tell the section to remove this CTest from the ancestor list of all of its
        // tests - note that I cannot do this in the section destructor without adding
        // the CTest as a member variable and I'd rather not do that just for this
        section->RemoveAncestorFromTests(this);
      }
      
      delete section;
    }
    sections.Squeeze(sectionIndex);   

    // Remove all the entries for this section from the exec table. The -1 passed to
    // RemoveEntriesForTest tells it to remove all the entries for the section.
    // Note that we need to do this even if the section was empty -- we won't find
    // any entries for it but we still need to adjust the section indices.
    int numEntriesRemoved = executeEntries.RemoveEntriesForTest(sectionIndex, -1);
    if (numEntriesRemoved > 0) {
      // Any Removal of Test/Section should reset/clear the metrics collected. 
      // User needs to execute test again to collect the new metrics information.
      ResetMetricsTimes ();
    }

    if (!sectionWasEmpty) {
      // if the section contained any test with a PatSetup in it, then we need to redo all
      // the params in the BasePeriodSpec - we could make this a little more efficient
      // by checking for that, but for now just call it - read more about why we have
      // to redo all the params in the comments of the SetBasePeriodParams function 
      SetBasePeriodParams();
    }
    
    // remove section from timing rows
    UpdateTimingRows(sectionIndex, false);

    // 106407 02-16-2006 MEM
    // Notify any interested tools that an RemoveSection event
    // has occurred. sectionIndex is where the removed section was
    DoNotify(EV_INTERTOOL, REMOVE_SECTION_EVENT, sectionIndex);

  }
}


void EVO_CTest::EnableSection(int sectionIndex, bool enableIt)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  EVCT_Section *section = GetSection(sectionIndex);
  if (section)
  {
      section->SetEnabled(enableIt);

      // 106407 02-16-2006 MEM
      // Notify any interested tools that an EnableSection event
      // has occurred. sectionIndex is the section being enabled/disabled
      DoNotify(EV_INTERTOOL, ENABLE_SECTION_EVENT, sectionIndex);
  }
}


bool EVO_CTest::IsSectionEnabled(int sectionIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    return section->IsEnabled();
  
  return false;
}



int EVO_CTest::GetNumTestsInSection(int sectionIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    return section->NumTests();

  return 0;
}

const char* EVO_CTest::GetTestName(int sectionIndex, int testIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section) {
    EVO_Test* test = section->GetTest(testIndex);
    if (test)
      return test->GetDisplayName(); // name of the shared flow node it belongs to
  }
  
  return NULL;
}

EVO_Test* EVO_CTest::GetTest(int sectionIndex, int testIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    return section->GetTest(testIndex);
  
  return NULL;
}

EVO_FlowNode *EVO_CTest::GetTestGroup(int sectionIndex, int testIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    return section->GetTestGroup(testIndex);
  
  return NULL;
}

EVO_SharedFlowNode *EVO_CTest::GetTestGroupShared(int sectionIndex, int testIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    return section->GetTestGroupShared(testIndex);
  
  return NULL;
}


EVO_SharedFlowNode* EVO_CTest::LookupTest(const char* testName) const
{
  // return flow node utest belongs to
  BaseSymbol *baseSymbol = TR_FindDisplaySymbol(testName, EV_UTEST);
  return (baseSymbol ? ((EVO_FlowNode *)baseSymbol)->GetSharedFlowNode() : 0);
}


bool EVO_CTest::IsTestValidForCTest(EVO_SharedFlowNode &testGrp) const
{
  // set up error string
  EV_String errorStr;
  errorStr.sprintf("TestGroup object %s is not valid for use in Concurrent Test %s.\n",
                   testGrp.GetName(), GetDisplayName());

  // first make sure this test is not already used in this CTest
  int dummy1 = -1;
  int dummy2 = -1;
  if (FindTest(&testGrp, dummy1, dummy2)) { // found
    errorStr.sprintf("TestGroup object %s is already contained in Concurrent Test %s,\n"
                     "and cannot be used multiple times in the same Concurrent Test.",
                     testGrp.GetName(), GetDisplayName());
    tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, errorStr.getString());
    return false;
  }

  EVO_Test *test = (EVO_Test *)testGrp.GetExecuteObj();
  
  // make sure it is the correct type of test
  if (!test || test->GetType() != EV_UTEST) {
    errorStr += "It must be a TestGroup.";
    tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, errorStr.getString());
    return false;
  }

  bool testOk    = true;
  int  numBlocks = test->NumBlocks();
  
  // make sure NumPhases for all the blocks is either 0 or odd
  for (int block = 0; block < numBlocks; block++) { 
    int numPhases = test->NumPhases(block);
    if (testOk && numPhases != 0 && (numPhases & 0x1) == 0) { // check if odd
      testOk = false;
      errorStr.concatSprintf("Block number %d has %d phases.\n"
                             "It must have either no phases or an odd number of phases.",
                             block, numPhases);
    }
  }

  // make sure that there is at least 1 block
  if (testOk && numBlocks <= 0) {
    testOk = false;
    errorStr += "It contains no blocks.";
  }
  
  // make sure all the blocks are named and are not anonymous
  for (int i = 0; i < numBlocks  &&  testOk; i++) {
    const char* title = test->GetTitle(i);
    if (title == NULL  ||  EV_IsAnonymous(title)) {
      testOk = false;
      errorStr += "It must not have any unnamed blocks.";
    }
  }

  if (!testOk)
    tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, errorStr.getString());

  return testOk;
}


void EVO_CTest::DoNewTestUpdates(EVO_SharedFlowNode &testGrp,
                                 int sectionIndex, int testIndex,
                                 UI_EVENTS uiEvent, bool updateTimingRows,
                                 bool addTestToExecTable)
{
  // NOTE: the dirty flags are set first so that the conflicts win with regard to
  // state changes
  // set the segment flag dirty as this may be the first test in this section to
  // have a PatternSequence !!
  
  // check for spec conflicts
  SetSpecFlagDirty();
  CheckForSpecConflict(true);

  // check for PatSetup conflicts - we tell this function not to reset the dirty flag so
  // that we will check the runtime conflicts during next execution - if there is a
  // conflict it will set the conflict flag, but if there is no conflict it will
  // leave the flag dirty instead of moving it to no error
  SetPinsFlagDirty();

  // set to re-evaluate segment config
  SetTestStatus(EVT_SegmentOutofDate);

  // adding or replacing a test requires a resync
  // I want this to win with regard to overall status - that is why it is last
  SetNeedsResync();

  // SPR142152: add new rows to the exec table for this test
  // AddTest will find the last entry of the previous test and put all the entries
  // for this test after that one. 
  // Note that we only want to do this if new test is being added from the tool,
  // so only the cell matrix code passes in true.
  // We don't want to do this at load time, or when copy constructing or overlaying.
  if (addTestToExecTable) {
    executeEntries.AddTest(testGrp, sectionIndex, testIndex); 
    executeEntries.ReinitializeStatusFlags();
  }

  // update test ancestors
  // we need the Test object to be an ancestor so it know it is used in a CTest and
  // notifies of to changes in setup objects, etc.
  // for now make us an ancestor of the FlowNode too (not sure if we need that or not)
  testGrp.AddAncestor(this);
  UTL_UTest *test = testGrp.GetTestGroupExecObj();
  if (test != NULL)
    test->AddAncestor(this);

  // add section to timing rows
  if (updateTimingRows)
    UpdateTimingRows(test, sectionIndex, true);

  // update the Entry/Exit MCL's
  UpdateMCLs(EVT_ON_ENTRY);
  UpdateMCLs(EVT_ON_EXIT);

  // Set the value for BasePeriodParam for the PatSetup used by the test.
  SetBasePeriodParam(sectionIndex);
  
  // Add breakpints from the UTest into this CTest
  EVCT_Section *section = GetSection(sectionIndex);
  EVO_Test* utest = section->GetTest(testIndex);
  if (EV_UTEST == utest->GetType()) {
      UTL_BreakpointSet *bpset = utest->GetTestBreakpointSet();
      UpdateTestBreakpointSet(*bpset);
  }

  // 106407 02-16-2006 MEM
  // Notify any interested tools that an AddTestToSection event
  // has occurred. sectionIndex is the section containing
  // the newly added test
  DoNotify(EV_INTERTOOL, uiEvent, sectionIndex);
}


void EVO_CTest::SetBasePeriodParam(int sectionIndex)
{
  //
  // This version is called when a new test is added to a section.
  //
  // Note: There could be multiple DigitalSetup per section, hence we need to iterate
  //       over all the TestGroups and set BasePeriodIndex for each.
  //
  // If none of the tests have a PatSetup then there is nothing to do.
  //
  // All other changes to the CTest or its tests that effect which PatSetups are being
  // used is handled by SetBasePeriodParams() below.
  //

  EVCT_Section *section = GetSection(sectionIndex);
  if (section == NULL) return;

  // set the parameter for the PatSetup to use this CTest's ActualBasePer expr
  EV_String basePeriodExpr;
  basePeriodExpr.sprintf("%s.%s", GetDisplayName(), EVt_ACTUAL_BASE_NAME);
  int numTests = section->NumTests();
  for (int i = 0; i < numTests; i++) {
    EVO_Test *test = section->GetTest(i);
    int num_setups = test->GetNumOfSetupObjects (EVT_ON_ENTRY);
    for (int ii = 0; ii < num_setups; ii++) {
      BaseSymbol *symb = test->GetSetupObject (EVT_ON_ENTRY, ii);
      if ((symb != NULL) && (symb -> GetType () == EV_PAT_SETUP)) {
        const EVO_PatSetup *PatSetup = (const EVO_PatSetup *) symb;
        int basePeriodParamIndex = PatSetup->GetBasePeriodParamIndex();
        if (basePeriodParamIndex >= 0)
          EV_BasePeriodSpec::SetCCBasePeriod(basePeriodParamIndex, basePeriodCatIndex, basePeriodExpr);
      }
    }
  }
}


void EVO_CTest::SetBasePeriodParams()
{
  //
  // If a new test is being added to a section, then the function:
  //     SetBasePeriodParams(sectionIndex)
  // should be called because it does a much simpler update.
  //
  // This version is called for all other changes that effect what PatSetups are being
  // used in this CTest. That includes: 1) removing a test, 2) replacing a test, and
  // 3) adding/removing a PSeq to/from a test in this CTest
  //
  // It is necessary to clear all the params, traverse all of the sections and set a
  // new param value for each of them because of the following scenario. Suppose we
  // remove a test from a section, do we see what PSeq/PatSetup it was using and reset just
  // the parameter corresponding to that? If the CTest is configured properly
  // (meaning there are no PSeq/PatSetup conflicts), then that would be correct if no other
  // test in the section is using a PSeq/PatSetup.  But for the various incorrectly configured
  // scenarios, there is no easy way to decide if the parameter for the PSeq/PatSetup should
  // be updated or not.  Also, with the current messaging scheme, a call to
  // TestChanged with a PINS_CHANGED flag, we don't know if a PSeq/PatSetup was added,
  // removed, or merely modified. That information could be included, but it is much
  // easier to just clear all the parameters and reset them. That is much less
  // efficient, but seems acceptable to me because this only happens in GUI time.

  // First clear all the params in the category for this CTest. This will revert them
  // to inheriting from the default category in the BasePeriodSpec.
  EV_BasePeriodSpec::ClearCCBasePeriod(basePeriodCatIndex);

  // now iterate the sections and set the param for the PSeq/PatSetup used in that section
  int numSections = NumSections();
  for (int i = 0; i < numSections; i++)
    SetBasePeriodParam(i);
}


void EVO_CTest::AddTestToSection(int sectionIndex, const char* testName, 
                                 bool updateTimingRows, bool addTestToExecTable)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  // this makes sure the test group is an UTest, makes sure it has 
  // either no phases or an odd number of phases, makes sure that it has at least one
  // block, and makes sure that all the blocks are named
  EVO_SharedFlowNode *testGrp = LookupTest(testName);
  if (!testGrp || !IsTestValidForCTest(*testGrp))
    return;

  EVCT_Section *section = GetSection(sectionIndex);
  if (section)
    DoNewTestUpdates(*testGrp, sectionIndex, section->AddTest(*testGrp), ADD_TEST_EVENT,
                     updateTimingRows, addTestToExecTable);
}


void EVO_CTest::InsertTestInSection(int sectionIndex, int beforeIndex,
                                    const char* testName, bool addTestToExecTable)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  // this makes sure the test group is an UTest, makes sure it has 
  // either no phases or an odd number of phases, makes sure that it has at least one
  // block, and makes sure that all the blocks are named
  EVO_SharedFlowNode *testGrp = LookupTest(testName);
  if (!testGrp || !IsTestValidForCTest(*testGrp))
    return;

  EVCT_Section *section = GetSection(sectionIndex);
  if (section) {
    int testIndex = section->InsertTest(beforeIndex, *testGrp);

    // if beforeIndex is not valid, then the insertion won't be done
    // and -1 will be returned - that's why this check is here
    // if the insert was successful, then it requires a resync and a spec check
    if (testIndex >= 0)
      DoNewTestUpdates(*testGrp, sectionIndex, testIndex, INSERT_TEST_EVENT, true, 
                       addTestToExecTable);

    // if we did not add the test to the exec table, then we need to increment the
    // index of the test index for all its entries that are tests after this one in
    // this section 
    // if we added the test to the exec table, then it takes care of this because
    // in that case we need to know where it was inserted -- it is not good enough to
    // compare test indices because the test immediately after this one will still
    // have its index set to the new one
    if (!addTestToExecTable) {
      for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++) {
        EVCT_ExecuteEntry *entry = executeEntries.GetEntry(execIndex);
        if (entry->GetSectionIndex() == sectionIndex  &&
            entry->GetTestIndex() >= testIndex)
          entry->IncrTestIndex();
      }  
    }
  }
}


bool EVO_CTest::ReplaceTestInSection(int sectionIndex, int testIndex,
                                     const char* newTestName, bool addTestToExecTable)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  // this makes sure the test group type is utest, makes sure it has 
  // either no phases or an odd number of phases, and makes sure that all the
  // blocks are named
  EVO_SharedFlowNode *testGrp = LookupTest(newTestName);
  if (!testGrp || !IsTestValidForCTest(*testGrp))
    return false;

  EVCT_Section *section = GetSection(sectionIndex);
  if (section) {
    EVO_SharedFlowNode *oldTest = section->ReplaceTest(testIndex, *testGrp);
    if (oldTest) {
      // update oldtest ancestors (DoNewTestUpdates updates the new test)
      oldTest->DelAncestor(this);
      UTL_UTest *oldTestObj = oldTest->GetTestGroupExecObj();
      if (oldTestObj != NULL)
        oldTestObj->DelAncestor(this);

      // remove the old test from timing rows
      UpdateTimingRows(oldTestObj, sectionIndex, false);

      // since we have effectively removed a test, we need to redo all the params
      // in the BasePeriodSpec -- DoNewTestUpdates only calls a simplified version
      // of this, and this will result in doing a little bit of work twice, but I'm
      // ok with that
      SetBasePeriodParams();

      // Remove the entries for this test from the exec table
      int numEntriesRemoved = executeEntries.RemoveEntriesForTest(sectionIndex, testIndex);
      if (numEntriesRemoved > 0)
        // Any Removal of Test should reset/clear the metrics collected. User needs to
        // execute test again to collect the new metrics information.
        ResetMetricsTimes ();
      
      DoNewTestUpdates(*testGrp, sectionIndex, testIndex, REPLACE_TEST_EVENT, true, 
                       addTestToExecTable);
    }
    return true;
  }

  return false;
}


bool EVO_CTest::RemoveTestFromSection(int sectionIndex, int testIndex,
                                      bool removeExecEntries)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  EVCT_Section *section = GetSection(sectionIndex);
  if (section) {
    EVO_SharedFlowNode *testGrp = section->RemoveTest(testIndex);
    if (testGrp) {

      // removing a test could clear a spec conflict, so set it dirty so that we will
      // rerun the check later
      if (HasSpecConflict())
        SetSpecFlagDirty();

      // removing a test could clear a pin conflict, so set it dirty so that we will
      //rerun the check later
      if (HasPinsConflict())
	SetPinsFlagDirty();

      // set to re-evaluate segment config
      SetTestStatus(EVT_SegmentOutofDate);

      // removing a test from a section requires resync
      SetNeedsResync();

      testGrp->DelAncestor(this);
      UTL_UTest *test = testGrp->GetTestGroupExecObj();
      if (test != NULL)
        test->DelAncestor(this);

      // removing a test requires that we redo all the params in the BasePeriodSpec
      // read more about that in the comments of the SetBasePeriodParams function
      SetBasePeriodParams();
      
      // remove test from timing rows
      UpdateTimingRows(test, sectionIndex, false);

      // update the Entry/Exit MCL's
      UpdateMCLs(EVT_ON_ENTRY);
      UpdateMCLs(EVT_ON_EXIT);

      // Remove the exec entries for this test if removeExecEntries is true.
      // Note that we don't do this when called from SetAncChange for overlay because
      // that function needs to manage the updating of these.
      if (removeExecEntries) {
        int numEntriesRemoved = executeEntries.RemoveEntriesForTest(sectionIndex, testIndex);

        if (numEntriesRemoved > 0) {
          // Any Removal of Test should reset/clear the metrics collected. User needs to
          // execute test again to collect the new metrics information.
          ResetMetricsTimes ();
        }
      }
      
      // 106407 02-16-2006 MEM
      // Notify any interested tools that an InsertTestInSection event
      // has occurred. sectionIndex is the section containing
      // the removed test
      DoNotify(EV_INTERTOOL, REMOVE_TEST_EVENT, sectionIndex);
    }
    return true;
  }
  return false;
}


bool EVO_CTest::FindTest(const EVO_SharedFlowNode *testGrp,
                         int &sectionIndex, int &testIndex) const
{
  if (!testGrp) return false;
  
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
    if (iter.GetTestGroupShared() == testGrp) {
      sectionIndex = iter.GetSectionIndex();
      testIndex    = iter.GetTestIndex();
      return true;
    }
  }

  return false;
}

const char* EVO_CTest::GetAttributes (int sectionIndex) const
{
  tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);

  const EVCT_Section *section = GetSection (sectionIndex);
  if (section != NULL) {
    return section->GetAttributes ();
  }
  return NULL;
}

Expr *EVO_CTest::GetTestResult(int sectionIndex, int testIndex) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  EVO_Test *test = GetTest(sectionIndex, testIndex);
  return (test ? test->GetResultPtr() : 0);
}

Expr *EVO_CTest::GetExecEntryResult(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

  const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(which);
  if (entry) {
    EVO_Test *test = entry->GetTest();
    if (test) {
      int block = entry->GetBlockIndex();
      // we only want to display the test result on the entry for the last phase
      if (entry->GetPhaseNumber() == test->NumPhases(block))
        return test->GetBlockResult(block);
    }
  }
  
  return 0;
}

const char* EVO_CTest::GetExecEntryResultStr(int which, ev_ExprDisplayMode dm)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  const EVCT_ExecuteEntry* entry = executeEntries.GetEntry(which);

  const char *result = "";
  if (entry != NULL) {
    EVO_Test *test = entry->GetTest();
    if (test != NULL) {
      int block = entry->GetBlockIndex();
      // we only want to display the test result on the entry for the last phase
      if (entry->GetPhaseNumber() == test->NumPhases(block))
        result = test->GetBlockResultStr(block, dm);
    }
  }
  
  return result;
}


const char* EVO_CTest::GetExecEntryName(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const char *nm = NULL;

  if (which >= 0  &&  which < GetNumExecEntries()) {
    const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(which);
    if (entry)
      nm = entry->GetName();
  }

  return nm;
}

const EVO_FlowNode *EVO_CTest::GetExecEntryTestGroup(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(which);
  return (entry ? entry->GetTestGroup() : 0);
}

int EVO_CTest::GetExecEntryBlockIndex(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(which);
  return (entry ? entry->GetBlockIndex() : -1);
}


int EVO_CTest::GetExecEntrySectionIndex(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  int section = -1;
  
  if (which >= 0  &&  which < GetNumExecEntries()) {
    const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(which);
    if (entry)
      section = entry->GetSectionIndex();
  }

  return section;
}


int EVO_CTest::GetExecEntryPhaseNum(int which) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  int phase = 0;
  
  if (which >= 0  &&  which < GetNumExecEntries()) {
    const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(which);
    if (entry)
      phase = entry->GetPhaseNumber();
  }
  
  return phase;
}


// The following function is used before making string for display by tool
// as Tool needs to display with 1mS resolution. The internal members are
// still kept with full resolution.
static double RoundTo1mS (double t)
{
    if (t > 0) {
	int value = (int)((t / 1.0e-3) + 0.5);
	t = (double)(value * 1.0e-3);
    }
    return (t);
}


const char* EVO_CTest::FormatExecTime(int whichEntry, ExecTimeFunc fptr, bool waitTime) const
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  const char *returnTime = NULL;
  static EV_String timeStr;
  if (whichEntry >= 0  &&  whichEntry < GetNumExecEntries()) {
    const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(whichEntry);
    if ((waitTime == false) || ((waitTime == true) && (entry -> GetPhaseNumber () > 1))) {
      double timeVal = -1;
      if (entry)
        timeVal = (entry->*fptr)();
      if (timeVal >= 0) {
	  timeVal = RoundTo1mS (timeVal);
          timeStr.sprintf("%sS", feng(timeVal));
          returnTime = timeStr.getString();
      }
    }
  }

  return returnTime;
}

const char *EVO_CTest::GetTotalCTestTimeStr () const
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    const char *returnTime = NULL;
    static EV_String timeStr;
    if (totalCTestTime >= 0) {
	double timeVal = RoundTo1mS (totalCTestTime);
	timeStr.sprintf("%sS", feng(timeVal));
	returnTime = timeStr.getString();
    }
    return returnTime;
}

const char* EVO_CTest::GetExecEntryWaitTime(int which) const
{
  return FormatExecTime(which, &EVCT_ExecuteEntry::GetWaitTime, true);
}

const char* EVO_CTest::GetExecEntryDuration(int which) const
{
  return FormatExecTime(which, &EVCT_ExecuteEntry::GetDuration);
}

const char* EVO_CTest::GetExecEntryElapsedTime(int which) const
{
  return FormatExecTime(which, &EVCT_ExecuteEntry::GetElapsedTime);
}

bool EVO_CTest::IsExecMovableAfter(int startIndex, int numRows, int afterIndex,
                                   bool issueError, EV_String *returnedErrStr) const
{
  return executeEntries.IsMovableAfter(startIndex, numRows, afterIndex, issueError, 
                                       returnedErrStr);
}


bool EVO_CTest::MoveExecRowsAfter(int startIndex, int numRows, int afterIndex,
                                  bool issueError)
{
  if (executeEntries.MoveRowsAfter(startIndex, numRows, afterIndex, issueError))
  {
      ResetSortStatus(AUTO_SORT_READY);
      // Any move of rows should reset/clear the metrics collected. User needs to
      // execute test again to collect the new metrics information.
      ResetMetricsTimes();
      // 106407 02-16-2006 MEM
      // Notify any interested tools that an MoveExecRowsAfter event
      // has occurred. let the tool figure out what moved
      DoNotify(EV_INTERTOOL, MOVE_ROW_EVENT, 0);
      return true;
  }
  return false;
}


bool EVO_CTest::IsExecMovableBefore(int startIndex, int numRows, int beforeIndex,
                                    bool issueError, EV_String *returnedErrStr) const
{
  return executeEntries.IsMovableBefore(startIndex, numRows, beforeIndex, issueError, 
                                        returnedErrStr);
}


bool EVO_CTest::MoveExecRowsBefore(int startIndex, int numRows, int beforeIndex,
                                   bool issueError)
{
  if (executeEntries.MoveRowsBefore(startIndex, numRows, beforeIndex, issueError))
  {
      ResetSortStatus(AUTO_SORT_READY);
      // Any move of rows should reset/clear the metrics collected. User needs to
      // execute test again to collect the new metrics information.
      ResetMetricsTimes();
      // 106407 02-16-2006 MEM
      // Notify any interested tools that an MoveExecRowsBefore event
      // has occurred. let the tool figure out what moved
      DoNotify(EV_INTERTOOL, MOVE_ROW_EVENT, 0);
      return true;
  }
  return false;
}

// ---------------------------------------------------------------------------

void EVO_CTest::ResetMetricsTimes ()
{
    entrySetupTime = -1;
    exitSetupTime = -1;
    totalCTestTime = -1;
    lastElapsedTime = -1;
    entryExitStartTime = -1;
    executeEntries.ResetMetricsTimes ();
    ResetMetricsAverageCounter ();
}

// ---------------------------------------------------------------------------

EVO_CTest::SortStatus EVO_CTest::GetSortStatus() const
{
  return sortStatus;
}

// ---------------------------------------------------------------------------

void EVO_CTest::SetSortStatus(SortStatus stat)
{
  sortStatus = (SortStatus) (sortStatus | stat);
}

// ---------------------------------------------------------------------------

void EVO_CTest::ResetSortStatus(SortStatus stat)
{
  sortStatus = (SortStatus) (sortStatus & ~stat);
}

// ---------------------------------------------------------------------------

bool EVO_CTest::IsSortStatusSet (SortStatus stat) const
{
  return (((sortStatus & stat) != VIRGIN) ? true : false);
}

// ---------------------------------------------------------------------------

void EVO_CTest::CheckExecuteEntryForAutoSort()
{
  if ((executeEntries.CheckExecuteEntryForAutoSort() == true) &&
      (IsSortStatusSet(METRICS_COLLECTED) == true)) {
    SetSortStatus(AUTO_SORT_READY);
  }
  else {
    ResetSortStatus(AUTO_SORT_READY);
  }
}

// ---------------------------------------------------------------------------

void EVO_CTest::AutomaticSort ()
{
    // Ensure the ExecuteTable is in ReSync state
    CheckExecuteEntryForAutoSort ();
    if (IsSortStatusSet (AUTO_SORT_READY) == true) {
	executeEntries.AutomaticSort (this);
	ResetSortStatus ((SortStatus)(AUTO_SORT_READY | METRICS_COLLECTED));

        // Notify any interested tools that an AutomaticSort event
        // has occurred. have the tool figure out what to do
        DoNotify(EV_INTERTOOL, AUTO_SORT_EVENT, 0);
    }
    else {
	// Error : Execute Entries are not in the ReSync state
	EV_String errorMsg;
	errorMsg.sprintf ("Attempt to automatic sort failed: Either entries are not in ReSync state or Metrics have not been collected.");
	tr_error_handler (ERR_ADVISORY, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorMsg.getString());
    }
}

// ---------------------------------------------------------------------------

int EVO_CTest::GetTestGroupIndex(int sec_idx, int test_idx)
{
    int test_group_idx = -1;
    EVCT_Section *section = GetSection(sec_idx);
    if (section != NULL) {
	test_group_idx = section->GetTestGroupIndex(test_idx);
	if (test_group_idx == -1) {
	    test_group_idx = AllocateTestGroupIndex();
	    section->SetTestGroupIndex(test_idx, test_group_idx);
	}
    }
    return test_group_idx;
}

int EVO_CTest::AllocateTestGroupIndex()
{
    if (testMethodIndex == -1) 
	testMethodIndex = 0;
    else
	++testMethodIndex;
    return testMethodIndex;
}

void EVO_CTest::ResyncExecuteTable(bool warnUser)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  // if we are out-of-sync then a resync is required in
  // order to execute so don't ask the question in that case
  int answer = 1;
  if (warnUser  &&  !NeedsResync())
    answer =
      tr_error_handler(ERR_YES_NO, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                       __LINE__, "The Resync operation will return the Execute "
                       "Table to its default state and it cannot be undone.\n\n"
                       "Do you still want to perform the Resync?");
  
  if (answer == 1) {
    ClearExecuteTable();
    // Any ReSync should reset/clear the metrics collected. User needs to
    // execute test again to collect the new metrics information.
    ResetMetricsTimes();

    EV_String errorMsg("The Resync operation has failed because this "
                       "ConcurrentTestGroup contains the following empty tests:\n");
    bool foundEmptyTest = false;
    int prevNumExecEntries = 0;
    for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
      EVO_SharedFlowNode *test = iter.GetTestGroupShared();
      if (test) {
        executeEntries.AddTest(*test, iter.GetSectionIndex(), iter.GetTestIndex());
        int numExecEntries = executeEntries.NumEntries();
        if (numExecEntries == prevNumExecEntries) {
          // then this test has no blocks and is not permitted
          foundEmptyTest = true;
          errorMsg.concatSprintf("     %s\n", test->GetDisplayName());
        }
        else
          prevNumExecEntries = numExecEntries;
      }
    }

    executeEntries.ReinitializeStatusFlags();
    
    if (foundEmptyTest) {
      errorMsg.concat("Empty tests are not permitted in the ConcurrentTestGroup.\n");
      tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR", 0, 
                        __FILE__, __LINE__,  errorMsg.getString());
    }
    else
      ClearSyncFlag();

    // 106407 02-16-2006 MEM
    // Notify any interested tools that an ResyncExecuteTable event
    // has occurred. 
    DoNotify(EV_INTERTOOL, RESYNC_TABLE_EVENT, 0);
  }
  
}


//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
static inline bool IsaTestObject(const BaseStatusObj *obj)
{
  return (obj && obj->GetType() == EV_UTEST);
}

static bool IsaNullSymbol(const BaseStatusObj *obj)
{
  ev_type objtype = ( obj ? obj->GetType() : EV_NOTHING );
  if (objtype == EV_NULL_SYMBOL)
    return true;

  return false;
}

void EVO_CTest::SetAncChange__vtl(BaseStatusObj *obj, const EVO_Status& stat,
                                  EVO_StatusData *statData)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
  // This is either being called because one of our tests is being deleted (this is
  // the simple case) or one of our tests is being overlayed.
  // Overlay is a 2-step process - first replace the test with an EVO_NullSymbol
  // place holder, and then replace the EVO_NullSymbol with the new version of the test.
  //
  // I don't want to store the interim EVO_NullSymbol as a test in my section data
  // because that would mean using a EVO_TestPtr to point to an EVO_NullSymbol and if
  // it doesn't get replaced and it gets referenced later as a test then that's
  // crash code - yes we do this in most of the other overlay code but it often
  // causes problems and I don't want to do that here.  So I am going to take a
  // different approach -- I am going to always remove the test being deleted, and in
  // the overlay case, I will store the NullSymbol and the indices of the test
  // statically here. That way I never have to worry about treating an EVO_NullSymbol
  // as if it is a EVO_Test and crashing because of it.
  //
  // Note that this does assume that overlays cannot be nested, i.e. I never need to
  // store more than one EVO_NullSymbol, and the replacement of a EVO_NullSymbol with
  // a new test will always be the next call to this function. This is a reasonable
  // assumption given the way overlay works.

  static EVO_NullSymbol *lastNullSym = NULL;
  static int sectIndex = -1;
  static int testIndex = -1;
  static EVCT_ExecuteEntryArray execTableCache(BASE_SYMBOL_SHMINFO);

  bool found = false;
  
  if (stat.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      stat.IsChangeBitSet(EVO_Status::ChangedSubObj)) {

    EVO_SharedFlowNode *testToRemove = NULL;
    bool isOverlay = false;
    
    if (statData  &&  statData->GetType() == EVO_StatusData::SubObjChange) {
      
      // This is the overlay case - first need to replace oldobject (that is what is
      // being overlayed) with the given EVO_NullSymbol, then we'll get called again
      // to replace the EVO_NullSymbol with the new version of the object
      // READ THE COMMENT ABOVE about how I am accomplishing this.
      EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )statData;
      const BaseSymbol* oldobj = data->GetOldSymbol();
      const BaseSymbol* newobj = data->GetNewSymbol();
      
      if (oldobj->GetType() == EV_TESTGROUP &&  IsaNullSymbol(newobj)) {
        testToRemove = (EVO_SharedFlowNode *)oldobj;
        lastNullSym = (EVO_NullSymbol *)newobj;

        // this tells the code below to cache the exec entries
        isOverlay = true;
        execTableCache.Clear();
      }
      else if (IsaNullSymbol(oldobj)  &&  newobj->GetType() == EV_TESTGROUP) {
        EVO_NullSymbol *oldNullSymbol = (EVO_NullSymbol *)oldobj;
        EVO_SharedFlowNode *newTest = (EVO_SharedFlowNode *)newobj;
        
        // make sure it is the null symbol we have stored and the null symbol and
        // test have the same name, otherwise don't add the test back
        if (oldNullSymbol == lastNullSym  &&
            strcmp(oldNullSymbol->GetFullName(), newTest->GetFullName()) == 0) {
          found = true;

          // I can't call this because at this point in time the new test object is
          // being constructed, but it has not been loaded yet - so e.g. it doesn't
          // have its entry objects, its test method, etc. So will have to do
          // manually those pieces that can be done now, let the dirty flags find the
          // conflicts later and CHECK WITH RAVI about TM index and zipper updates
          //InsertTestInSection(sectIndex, testIndex, *newTest);
          EVCT_Section *section = GetSection(sectIndex);
          section->InsertTest(testIndex, *newTest);
          newTest->AddAncestor(this);
          UTL_UTest *testObj = newTest->GetTestGroupExecObj();
          if (testObj != NULL)
            testObj->AddAncestor(this);
          for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++) {
            EVCT_ExecuteEntry *entry = executeEntries.GetEntry(execIndex);
            if (entry->GetSectionIndex() == sectIndex  &&
                entry->GetTestIndex() >= testIndex)
              entry->IncrTestIndex();
          }      

          // reinsert the cached execute table entries
          int numEntries = execTableCache.LargestDefined();
          for (int i = 0; i <= numEntries; i++) {
            EVCT_ExecuteEntry *entry = execTableCache[i].dref();
            if (entry != NULL)
              executeEntries.ReinsertEntry(newTest, entry, i);
          }

          executeEntries.ReinitializeStatusFlags();
        }

        // even if this wasn't a match, reset our statics because the calls to do the
        // 2 overlay steps should always be the 2 consequtive calls to this function
        int numEntries = execTableCache.LargestDefined();
        for (int i = 0; i <= numEntries; i++) {
          EVCT_ExecuteEntry *entry = execTableCache[i].dref();
          if (entry != NULL)
            delete entry;
        }
        // delete the array entirely so that we don't leave any dangling pointers to
        // possibly old shared memory in our static variable
        execTableCache.Zap();
        lastNullSym = NULL;
        sectIndex = -1;
        testIndex = -1;
      }
    }
    else if (statData == NULL  && stat.IsChangeBitSet(EVO_Status::DeletedSubObj)) {
      
      // this is the simple delete case called from the BaseSymbol::Destruct function
      // when we are not in overlay mode 
      if (obj->GetType() == EV_TESTGROUP)
        testToRemove = (EVO_SharedFlowNode *)obj;
    }

    if (testToRemove != NULL) {
      sectIndex = -1;
      testIndex = -1;
      found = FindTest(testToRemove, sectIndex, testIndex);
      if (found) {
        // if we are doing an overlay, then the last arg says not to remove the exec
        // entries because we need to cache those below before we remove them
        RemoveTestFromSection(sectIndex, testIndex, !isOverlay);

        // find all the entries in the execute table associated with this test
        // if we are doing an overlay, then cache these entries for reinsertion
        // when we are called with the new version of the test
        VIntArray entriesToRemove(-1, 1, GetNumExecEntries());
        int numEntriesToRemove = 0;
        for (int i = 0; i < GetNumExecEntries(); i++) {
          const EVCT_ExecuteEntry *entry = executeEntries.GetEntry(i);
          if (entry != NULL  &&  entry->GetSectionIndex() == sectIndex  &&
              entry->GetTestIndex() == testIndex) {
            entriesToRemove[numEntriesToRemove++] = i;
            if (isOverlay)
              execTableCache[i] = entry;
          }
        }

        // remove all entries in the execute table associated with this test
        // the last arg tells RemoveEntries if it should delete the entries,
        // and for overlay we do not want to do that
        if (numEntriesToRemove > 0)
          executeEntries.RemoveEntries(entriesToRemove, numEntriesToRemove, !isOverlay);

        // If this is overlay, then mark all the conflict flags dirty so that we
        // rerun all the conflict checkers. If this is a simple delete then
        // RemoveTestFromSection took care of the checking and conflict setting which
        // we want to be the same as if the user removed the test from the CTest.
        if (isOverlay)
          SetStatusFlagsDirty(true);  // yes, set the sync flag dirty too
      }
    }
  }

  if (!found)
    // call the base class to handle the entry objects, etc.
    EVO_Test::SetAncChange__vtl(obj, stat, statData); 
}

//------------------------------------------------------------------------------

void EVO_CTest::
MarkTimingSetupDirty__vtl ()
{
    // Mark each SubTestGroup setup dirty by calling MarkTimingSetupDirty() on them.
    for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
	EVO_Test *test = iter.GetTest();
	if (test != NULL) {
	    test -> MarkTimingSetupDirty ();
	}
    }
}

//------------------------------------------------------------------------------
void EVO_CTest::DebugDump__vtl( FILE *file, unsigned int indent, const char*) const
{
  fprintf(file, "%sDebugDump of %s, %s:\n", Indent(indent), ev_GetTypeStr(GetType()),
          GetFullName());


  EVO_Test::DebugDump__vtl(file,indent);
  fprintf(file,"%sEVO_CTest::DebugDump(): %s %s\n", Indent(indent), GetFullName(),
          to_cmd_line());

  fprintf(file, "\n%sSerial Mode %s enabled, Metrics Mode is %s. metricsAverageCount = %d\n",
          Indent(indent+1), SerialEnabled() ? "is" : "is not",
          GetMetricsString(GetMetricsMode()), GetMetricsAverageCounter ());
  fprintf(file, "%ssortStatus = 0x%08x\n", Indent(indent+1), (int)GetSortStatus());
  fprintf(file, "%sentrySetupTime = %sS, exitSetupTime = %sS, totalCTestTime = %sS, lastElapsedTime = %sS\n",
	  Indent(indent+1), feng(GetEntrySetupTime ()), feng(GetExitSetupTime ()),
          feng(GetTotalCTestTime ()), feng(GetLastElapsedTime ()));
  fprintf(file, "%sglobalEntryLevelDefined = %s, globalExitLevelDefined = %s\n",
	  Indent(indent+1), (globalEntryLevelDefined ? "True" : "False"), (globalExitLevelDefined ? "True" : "False"));
  fprintf(file, "%sdisplayPeriod = %s\n", Indent(indent+1), displayPeriod ? "True" : "False");
  status.DebugDump(file, indent+1);

  fprintf(file, "\n%sAutoComputeBase is %s\n", Indent(indent+1),
                AutoComputeBase() ? "True" : "False");
  
  fprintf(file, "\n%sThere are %d sections:\n", Indent(indent+1), NumSections());
  for (int sectionIndex = 0; sectionIndex < NumSections(); sectionIndex++) {
    const EVCT_Section *section = GetSection(sectionIndex);
    fprintf(file, "%sSection[%d] = %p\n", Indent(indent+2), sectionIndex, section);
    if (section != NULL) {
      section->DebugDump(file, indent+3);
    }
  }

  executeEntries.DebugDump (file, indent+1);
  
  fprintf(file, "\n%sThis is the serial execution order of the execute table:\n",
            Indent(indent+1));
  EVCT_ExecTableIterator sIter(&executeEntries, NumSections(), true);
  for (sIter.Start(); (!sIter.Done()) && (tr_sp -> reset_flag == EVs_RUN_MODE); sIter.Next()) {
      const EVCT_ExecuteEntry *entry = sIter.CurrentEntry();
      EVO_Test* test = entry->GetTest();
      bool firstInSection = entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_SECTION);
      bool lastInSection = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_SECTION);
      bool firstInTest = entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_TEST);
      bool lastInTest = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_TEST);
      bool firstInBlock = entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_BLOCK);
      bool lastInBlock = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_BLOCK);
      fprintf(file, "%s%s, phase %d %s %s %s %s %s %s\n", Indent(indent+2), 
              entry->GetName(), entry->GetPhaseNumber(),
	      firstInSection ? "FirstInSection" : "", firstInTest ? "FirstInTest" : "", 
              firstInBlock ? "FirstInBlock" : "", lastInSection ? "lastInSection" : "",
              lastInTest ? "LastInTest" : "", lastInBlock ? "LastInBlock" : "");
  }
  
  fprintf(file, "\n%sThis is the concurrent execution order of the execute table:\n",
	  Indent(indent+1));
  EVCT_ExecTableIterator cIter(&executeEntries, NumSections(), false);
  for (cIter.Start(); (!cIter.Done()) && (tr_sp -> reset_flag == EVs_RUN_MODE); cIter.Next()) {
      const EVCT_ExecuteEntry *entry = cIter.CurrentEntry();
      bool firstInSection = entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_SECTION);
      bool lastInSection = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_SECTION);
      bool firstInTest = entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_TEST);
      bool lastInTest = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_TEST);
      bool firstInBlock = entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_BLOCK);
      bool lastInBlock = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_BLOCK);
      fprintf(file, "%s%s, phase %d section %d test index %d %s %s %s %s %s %s\n", 
              Indent(indent+2), entry->GetName(), entry->GetPhaseNumber(),
              entry->GetSectionIndex(), entry->GetTestIndex(),
	      firstInSection ? "FirstInSection" : "", firstInTest ? "FirstInTest" : "", 
              firstInBlock ? "FirstInBlock" : "", lastInSection ? "lastInSection" : "",
              lastInTest ? "LastInTest" : "", lastInBlock ? "LastInBlock" : "");

  }
  
  timingSupport.DebugDump (file, indent+1);
  
  fprintf(file, "\n%sbasePeriodCatIndex: %d\n", Indent(indent + 1), basePeriodCatIndex);

  EVO_CTest *non_const_this = (EVO_CTest*) this;
  for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
      EVO_Test *test = iter.GetTest();
      if (test != NULL) {
	  int test_group_index = non_const_this->GetTestGroupIndex(iter.GetSectionIndex(), iter.GetTestIndex());
	  fprintf(file, "\n%sSectionIndex: %d, TestIndex: %d, TestGroupIndex: %d, TestName: %s", 
                  Indent(indent + 1),  iter.GetSectionIndex(), iter.GetTestIndex(), 
                  test_group_index, test->GetDisplayName());
      }
  }

  fprintf(file, "\n");
  fprintf(file, "\n%sEnd of EVO_CTest::DebugDump of %s\n", Indent(indent),
          GetFullName());
}


//------------------------------------------------------------------------------
boolean EVO_CTest::ParseAndLoad__vtl()
{
  // Is here just in case, wrapper is not used.
  return FALSE;
}

//------------------------------------------------------------------------------

void EVO_CTest::
GenericWalk__vtl ()
{
    Region_Timer rt( "EVO_CTest::GenericWalk__vtl", __FILE__, __LINE__, this );
    // Step 1 : Process the Entry/Exit objects of the CTest
    for (int zz = EVT_ON_ENTRY; zz <= EVT_ON_EXIT; zz++) {
	int num_setups = GetNumOfSetupObjects ((evt_object_type) zz);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *symb = GetSetupObject ((evt_object_type) zz, ii);
	    if (symb != NULL) {
		EV_CURTP -> GenericWalkProcessObject (symb);
	    } // if (symb != NULL)
	} // for (int ii = 0; ...)
    } // for (int zz = EVT_ON_ENTRY; ...)
    // Step 2 : do GenericWalk () of the per section test objects for their Entry/Exit objects
    for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
	EVO_Test *test = iter.GetTest ();
	if (test != NULL) {
	    test -> GenericWalk ();
	} // if (test != NULL)
    } // for (EVCT_TestIterator iter(*this); ...)
}


//------------------------------------------------------------------------------
int EVO_CTest::ExecMasks__vtl (boolean)
{
  // Note: I had originally removed this in the Unison implementation because it was
  // exec'ing all the masks of all the tests here, i.e. before any execution.
  // But our mask conflict checking became less strict in Unison -- we allow
  // different masks to be used in test within the same section so long as that spec
  // object is not used in any other section. So the mask needs to be exec'd before
  // the first block is executed for each test.
  //
  // But we do want the both the categories and masks of the first test in each
  // section to be exec'd here because those are the categories/masks that should be
  // in effect when the entry objects of the CTest are executed.
  //
  int count = 0;
  int num_sections = NumSections ();
  for (int sectionIndex = 0; sectionIndex < num_sections; sectionIndex++) {
    EVCT_Section *section = GetSection (sectionIndex);
    if (section != NULL) {
      for (int testIndex = 0; testIndex < section->NumTests(); testIndex++) {
        EVO_Test *test = section->GetTest(testIndex);
        EVO_FlowNode *testGroup = section->GetTestGroup(testIndex);

        // I don't know if we can have empty entries in the section, but if there is
        // an entry then we have to have both a test group and a test. So don't
        // complicate this with logic that handles one being null and the other not.
        if (test != NULL  &&  testGroup != NULL) {
          testGroup->ExecSpec();
          count += test->ExecMasks();

          // stop iterating the section as soon as we find the first test group
          break;
        }
      }
    }
  }

  return count;
}


//------------------------------------------------------------------------------

void EVO_CTest::
SetEntryPoint__vtl (evm_BaseTestMethod::TMFunction entrypoint)
{
  // do SetEntryPoint () of the per section entry object
  for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
    EVO_Test *test = iter.GetTest();
    if (test != NULL)
      test->SetEntryPoint(entrypoint);
  }
}


//------------------------------------------------------------------------------

int EVO_CTest::
GetBasePeriodCategoryIndex__vtl() 
{
    return basePeriodCatIndex;
}

//------------------------------------------------------------------------------

const char *EVO_CTest::GetTitle__vtl (int which) const
{
  const char *title = NULL;
    
  EVO_Test *test = activeTest.dref();
  if (test != NULL)
    title = test->GetTitle(which);

  return title;
}

//------------------------------------------------------------------------------
const char *EVO_CTest::GetDisplayName__vtl() const
{
  const char *displayName = NULL;

  // return name of the shared flow node ancestor
  const EVO_SharedFlowNode *sfn = GetTestGroupSharedFlowNodeParent();
  if (sfn != NULL && !sfn->IsTempObj())
    displayName = sfn->GetName();

  return displayName;
}


//------------------------------------------------------------------------------
void EVO_CTest::
RegisterMajorIdForTest(EVO_FlowNode *fn)
{
  if (fn == NULL) return;

  const Expr *idExpr = fn->GetTestIDExpr();
  if (idExpr->IsIntegerScalar())
    EV_CURTP->SetMajorId(idExpr->GetIntValue());
  else
    EV_CURTP->SetMajorId(idExpr->GetValue(NATURAL_FORMAT));
}

#if PHASE_EXEC_LIB

//------------------------------------------------------------------------------
// Note: Purpose of this method is to set the global test context information.
//       It needs to set the ActiveTest context in FlowNode for the block to
//       get the correct TM from FlowNode.
//       Also need to set the MCL Test Context in TestProg, which is used by
//       Search/Plot and other objects when calling Reduce()

void EVO_CTest::
SetActiveTestIndex (int test_index)
{
    EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode ();
    if (fn != NULL) {
	if (test_index < 0) { // -ve test_index, indicate reset condition
	    // Reset Mcl ContextId in TestProg.
	    EV_CURTP -> SetMclExecutionContextId (0);
	}
	else { // test_index >= 0, indicates valid test context
	    // Set the Mcl ContextId in TestProg (it has +1 offset due to 0 entry being used for global flownode MCL context)
	    EV_CURTP -> SetMclExecutionContextId (test_index + 1);
	}
    }
}
//------------------------------------------------------------------------------

static bool AllowResultCumulation(int result)
{
    switch (result) {
        case UTL::TM_PASS:
        case UTL::TM_NOTEST: return true;
    }
    return false;
}

static bool ValidTestResult(int result)
{
    switch (result) {
        case UTL::TM_PASS:
        case UTL::TM_FAIL:
        case UTL::TM_NOTEST:
        case UTL::TM_PARAM_FAIL:
        case UTL::TM_REPAIRABLE:
        case UTL::TM_TIMEOUT:    return true;
    }
    return false;
}

static const char *Get_tm_rslt_Name(int result)
{
    switch (result) {
        case UTL::TM_PASS:       return "TM_PASS";
        case UTL::TM_FAIL:       return "TM_FAIL";
        case UTL::TM_NOTEST:     return "TM_NOTEST";
        case UTL::TM_PARAM_FAIL: return "TM_PARAM_FAIL";
        case UTL::TM_REPAIRABLE: return "TM_REPAIRABLE";
        case UTL::TM_TIMEOUT:    return "TM_TIMEOUT";
    }
    return "UNKNOWN";
}

static const char *GetValidTestResult()
{
    static char buffer[1024];

    sprintf(buffer, "(%s, %s, %s, %s, %s, %s)",
	    EV_NS(Get_tm_rslt_Name(UTL::TM_PASS)),
	    EV_NS(Get_tm_rslt_Name(UTL::TM_FAIL)),
	    EV_NS(Get_tm_rslt_Name(UTL::TM_NOTEST)),
	    EV_NS(Get_tm_rslt_Name(UTL::TM_PARAM_FAIL)),
	    EV_NS(Get_tm_rslt_Name(UTL::TM_REPAIRABLE)),
	    EV_NS(Get_tm_rslt_Name(UTL::TM_TIMEOUT)));
    return buffer;

}

//------------------------------------------------------------------------------

static void StartMatricsCollection (double &BlockStartTime)
{
    ev_RunTime.ResetWaitTime();
    ev_RunTime.EnableMeasureWaitTime(true);
    BlockStartTime = ev_GetTime ();
}

//------------------------------------------------------------------------------
// BlockStartTime < 0, flags that Block is not executed, hence reset the
// waitTime and DurationTime for the Block.

static void FinishMatricsCollection (double BlockStartTime, EVO_CTest *ctest, EVCT_ExecuteEntry *non_const_entry)
{
    if ((ctest != NULL) && (non_const_entry != NULL)) {
	double BlockEndTime = ev_GetTime ();
	double BlockWaitTime = ev_RunTime.GetWaitTime();
	if ((BlockWaitTime < 0) || (non_const_entry -> GetPhaseNumber () <= 1)) {
	    BlockWaitTime = 0;
	}
	double BlockDurationTime = (BlockEndTime - BlockStartTime) - BlockWaitTime;
	if (BlockDurationTime < 0) {
	    BlockDurationTime = 0;
	}
	if (BlockStartTime < 0) {	// -ve StartTime, indicate no execution of Block
	    BlockWaitTime = 0;
	    BlockDurationTime = 0;
	}
	if (ctest -> GetMetricsMode () == EVO_CTest::METRICS_AVERAGE) {
	    double prevBlockWaitTime = non_const_entry -> GetWaitTime ();
	    int average_count = ctest -> GetMetricsAverageCounter ();
	    if (prevBlockWaitTime >= 0) {
		BlockWaitTime = (BlockWaitTime + (average_count * prevBlockWaitTime)) / (average_count + 1);
	    }
	    double prevBlockDurationTime = non_const_entry -> GetDuration ();
	    if (prevBlockDurationTime >= 0) {
		BlockDurationTime = (BlockDurationTime + (average_count * prevBlockDurationTime)) / (average_count + 1);
	    }
	}
	non_const_entry -> SetWaitTime (BlockWaitTime);
	non_const_entry -> SetDuration (BlockDurationTime);

        // If we have this debug bit set then we want the accumulated time to
        // include everything, otherwise it should only be the accumulation of
        // the duration of the method/function execution in the TestGroup blocks
        double currentElapsedTime = 0;
        if (TR_DEBUG (TEST_SUPPORT, BIT_29, 0))
          currentElapsedTime = BlockEndTime - ctest->GetEntryExitStartTime();
        else {
          double lastElapsedTime = ctest -> GetLastElapsedTime ();
          // GetLastElapsedTime () for 1st entry is setup at start of Execute__vtl()
          currentElapsedTime = lastElapsedTime + BlockWaitTime + BlockDurationTime;
          //printf("In FinishMatricsCollection, lastElapsedTime = %f, BlockWaitTime =  %f, BlockDurationTime = %f, currentElapsedTime = %f\n"
          //       lastElapsedTime,BlockWaitTime,BlockDurationTime,currentElapsedTime);
        }

	non_const_entry -> SetElapsedTime (currentElapsedTime);
	ctest -> SetLastElapsedTime (currentElapsedTime);
	TR_DEBUG3 (TEST_SUPPORT, BIT_16, 0, "BlockWaitTime = %sS, BlockDurationTime = %sS, currentElapsedTime = %sS",
		   feng (BlockWaitTime), feng (BlockDurationTime), feng (currentElapsedTime));
    }
}

//------------------------------------------------------------------------------

#endif

//------------------------------------------------------------------------------

void EVO_CTest::
ReadyEntryObjects__vtl (boolean /* section */)
{
#ifdef PHASE_EXEC_LIB
    // HELP, Niraj: Each individual TestGroup will do their LoadTiming.
    //              Hence as part of setup of CTest, it should ignore this call.
    //              But this call will be made by PatternDebugTool, PlotTool after change of some parameter from a breakpoint
    //              Under that circumstances only, we need to find the SubTestGroup in context
    //              and call its ReadyEntryObjects.
    // subTestGroupPtr -> ReadyEntryObjects (true);
#endif
}

boolean EVO_CTest::
NeedReadyEntryObjects__vtl ()
{
    boolean need_update = FALSE;
#ifdef PHASE_EXEC_LIB
    Region_Timer rt( "EVO_CTest::ReadyEntryObjects__vtl", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE) {
	EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode ();
	if (fn != NULL) {
	    // HELP, Niraj : Need to identify which test group / section timing should be checked
	    //               Identify its usage / caller and decide whether it should be called on all its
	    //               sections SubTestGroups or one in the current context.
	    // Find the active test group for current section and check whether it needs to ReadyEntryObjects.
	    // need_update = subTestGroupPtr -> NeedReadyEntryObjects ();
	}
    }
#endif
    return need_update;
}

boolean EVO_CTest::
IsTimingSetupDirty__vtl ()
{
    boolean need_update = FALSE;
    for (EVCT_TestIterator iter(*this); ((!iter.Done()) && (need_update == FALSE)); ++iter) {
	EVO_Test *test = iter.GetTest();
	if (test != NULL) {
	    need_update = test -> IsTimingSetupDirty ();
	}
    }
    return need_update;
}


//------------------------------------------------------------------------------

void EVO_CTest::
SetupTestSegmentConfig__vtl ()
{
#ifdef PHASE_EXEC_LIB
    if (IsTestStatusSet (EVT_SegmentOutofDate)) {
	UTLProgramSection CTestProgSec (GetProgramSectionId ());
	if (CTestProgSec.Valid () == false) {
	    CTestProgSec.AllocId ();
        CTestProgSec.AddAdditionalUsage ();
        CTestProgSec.SetType (UTLProgramSection::PST_CTestGroup);
	    CTestProgSec.SetSParam ("CTestName", GetDisplayName());	// Save the Test Name
	    SetProgramSectionId (CTestProgSec.GetId ());
	} // if (CTestProgSec.Valid () == false)
	CTestProgSec.RemoveAllSubSection ();

	boolean domains_found = FALSE;
	int num_master_sections = 0;
	ev_TestSectionInfo TestSection;
	int num_sections = NumSections ();
	for (int sec_index = 0; sec_index < num_sections; sec_index++) {
	    EVCT_Section *section = GetSection (sec_index);
	    if (section != NULL) {
		UTLProgramSection SectionProgSec (section -> GetSectionProgramSectionId ());
		if (SectionProgSec.Valid () == false) {
		    SectionProgSec.AllocId ();
            SectionProgSec.AddAdditionalUsage ();
            SectionProgSec.SetType (UTLProgramSection::PST_CSection);
	            SectionProgSec.SetSParam ("SectionName", section->GetName());	// Save the Section Name
		    section -> SetSectionProgramSectionId (SectionProgSec.GetId ());
		} // if (SectionProgSec.Valid () == false)
		SectionProgSec.RemoveAllSubSection ();
		CTestProgSec.AddSubSection (SectionProgSec);

		ev_RunTime.SetActiveSection (sec_index);	// Set the Active Section in RunTime object
		int section_domain_id = -1;
		int num_tests_in_sec = section -> NumTests ();
		for (int test_index = 0; test_index < num_tests_in_sec; test_index++) {
		    EVO_Test *test = section -> GetTest (test_index);
		    if (test != NULL) {
			test -> SetupTestSegmentConfig ();
			if (test -> IsTestStatusSet (EVT_SegmentOutofDate) == FALSE) {
			    UTLProgramSection SubTestProgSec (test -> GetProgramSectionId ());
			    SectionProgSec.AddSubSection (SubTestProgSec);
			    int num_setups = test -> GetNumOfSetupObjects (EVT_ON_ENTRY);
			    for (int ii = 0; ii < num_setups; ii++) {
				BaseSymbol *symb = test -> GetSetupObject (EVT_ON_ENTRY, ii);
				if (symb != NULL) {
				    switch (symb -> GetType ()) {
					case EV_MSD_OBJ: {
					    EVO_MSD *Msd = (EVO_MSD *) symb;
					    int msd_domain_id = Msd -> GetMSDId ();
					    if (section_domain_id == -1) {
						section_domain_id = msd_domain_id;
					    }
					}
					break;
					case EV_PAT_SETUP: {
					    EVO_PatSetup *pat_setup = (EVO_PatSetup *) symb;
					    int pat_setup_domain_id = pat_setup -> GetPatSetupId ();
					    if (section_domain_id == -1) {
						section_domain_id = pat_setup_domain_id;
					    }
					}
					break;
					default:
					    break;
				    } // switch (symb -> GetType ())
				} // if (symb != NULL)
			    } // for (int ii = 0; ...)
			} // if (test -> IsTestStatusSet (...))
		    } // if (test != NULL)
		} // for (int test_index = 0; ...)
		if (section_domain_id != -1) {
		    domains_found = TRUE;
		    if (section -> HasMasterSectionAttr () == true) {
			if (num_master_sections == 0) {
			    TestSection.AddMasterSectionId (section_domain_id);
			}
			else {
			    // add current section as normal section
			    // another section already defined as master section
			    TestSection.AddSectionId (section_domain_id);
			}
			num_master_sections++;
		    }
		    else {
			TestSection.AddSectionId (section_domain_id);
		    }
		} // if (section_domain_id != -1)
	    } // if (section != NULL)
	} // for (int sec_index = 0; ...)
	ev_RunTime.SetActiveSection (-1);	// Reset the Active Section in RunTime object
	if (domains_found == TRUE) {
	    // Get unique test domain set id.
	    int test_domain_id = EV_CURTP -> GetTestDomainSetId (TestSection, TRUE);
	    CTestProgSec.SetIParam ("TestDomainId", test_domain_id);	// Save the test_domain_id at IParam[0]
	    SetTestDomainId (test_domain_id);
	    ResetTestStatus (EVT_SegmentOutofDate);
	}
	else {
	    // No domains found, reset the flag for test object.
	    CTestProgSec.SetIParam ("TestDomainId", -1);	// Save invalid test_domain_id at IParam[0]
	    ResetTestStatus (EVT_SegmentOutofDate);
	}
    }
#endif
}

//------------------------------------------------------------------------------

boolean EVO_CTest::
SetupEntryObjects__vtl (evTestSetupContext context)
{
    boolean rval = TRUE;

#if !defined(PHASE_EXEC_LIB)
    //context;
#else
    if (tr_sp->reset_flag == EVs_RUN_MODE) {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 0 : Ensure current test context is set and enabled
	SetTestSegmentContext ();
	}
	// Step 1 : do setup of the global entry object
	int num_setups = GetNumOfSetupObjects (EVT_ON_ENTRY);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *bb = GetSetupObject (EVT_ON_ENTRY, ii);
	    if (bb != NULL) {
		switch (bb -> GetType ()) {
		    case EV_PIN_STATE:
			bb -> Execute ();
			break;
		    case EV_LEVELS:
			(void) ((Levels *) bb) -> ExecPrep ();
			break;
		    case EV_NULL_SYMBOL:
			tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT", 0, __FILE__, __LINE__, "Entry", EV_NS(bb->GetName()), EV_NS(GetDisplayName()));
			break;
		    default:
			break;
		} // switch (bb -> GetType ())
	    } // if (bb != NULL)
	} // for (int ii = 0; ...)
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 2 : Release the current test context
	ReleaseTestSegmentContext ();
	}
    } // if (tr_sp->reset_flag == EVs_RUN_MODE)
#endif
    return rval;
}

//------------------------------------------------------------------------------

void EVO_CTest::
SetupExitObjects__vtl (boolean /* section */, boolean skip_digital_base)
{
#if !defined(PHASE_EXEC_LIB)
  //skip_digital_base;
#else
  
    if (tr_sp->reset_flag == EVs_RUN_MODE) {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 0 : Ensure current test context is set and enabled
	SetTestSegmentContext ();
	}
	// Step 1 : do setup of the global exit object
	int num_setups = GetNumOfSetupObjects (EVT_ON_EXIT);
	for (int ii = 0; ii < num_setups; ii++) {
	    BaseSymbol *bb = GetSetupObject (EVT_ON_EXIT, ii);
	    if (bb != NULL) {
		switch (bb -> GetType ()) {
		    case EV_PIN_STATE:
			bb -> Execute ();
			break;
		    case EV_LEVELS:
			(void) ((Levels *) bb) -> ExecPrep ();
			break;
		    case EV_NULL_SYMBOL:
			tr_error_handler (ERR_EVERROR, TEST_TOOL,ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT", 0, __FILE__, __LINE__, "Exit", EV_NS(bb->GetName()), EV_NS(GetDisplayName()));
			break;
		    default:
			break;
		} // switch (bb -> GetType ())
	    } // if (bb != NULL)
	} // for (int ii = 0; ...)
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 2 : Release the current test context
	ReleaseTestSegmentContext ();
	}
    } // if (tr_sp->reset_flag == EVs_RUN_MODE)
#endif
}

//------------------------------------------------------------------------------

void EVO_CTest::
ExecEntryObjects__vtl (boolean /* section */, boolean skip_digital_base)
{
#if !defined(PHASE_EXEC_LIB)
  //skip_digital_base;
#else
  
    Region_Timer rt( "EVO_CTest::ExecEntryObjects", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE) {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 0 : Ensure current test context is set and enabled
	SetTestSegmentContext ();
	}

        // do setup needed for proper datalogging
        ev_RunTime.SetActiveSectionTest(-1);
        EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode();
        RegisterMajorIdForTest(fn); // register myself

	// Step 1 : do execute of the global entry object
	int num_setups = GetNumOfSetupObjects (EVT_ON_ENTRY);
	boolean stat = ev_True;
	BaseSymbol *bb = NULL;
	for (int ii = 0; ii < num_setups; ii++) {
	    bb = GetSetupObject (EVT_ON_ENTRY, ii);
	    if (bb != NULL) {
		switch (bb -> GetType ()) {
		    // Any other object types should go here if they need to
		    // be executed 
		    case EV_MICRO_FLOW:
		    case EV_SYNC_REFERENCE:
		    case EV_FUNCTION_CALL:
			// To prevent execution of Microflow object when flow walking is done on POST_ON_LOAD; LTXun19575
			if ( evm_BaseTestMethod::current_stage != evm_BaseTestMethod::EVt_POST_ON_LOAD )
			    stat = bb->Execute();
			break;
		    default:
			break;
		} // switch (bb -> GetType ())
	    } // if (bb != NULL)
	    if (stat == ev_False)
		break;
	} // for (int ii = 0; ...)
	if (stat == ev_False) {
	    EV_WARNING2(stat,
			"Entry object %s %s was unable to execute properly,\n"
			"Halting execution and resetting the device",
			ev_GetTypeStr(bb->GetType()), EV_NS(bb->GetName()));
	    extern void BasicSoftReset();
	    BasicSoftReset();
	} // if (stat == ev_False)

	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 2 : Release the current test context
	ReleaseTestSegmentContext ();
	}
    } // if (tr_sp->reset_flag == EVs_RUN_MODE)
#endif
}

//------------------------------------------------------------------------------

void EVO_CTest::
ExecExitObjects__vtl (boolean /* section */, boolean skip_digital_base)
{
#if !defined(PHASE_EXEC_LIB)
  //skip_digital_base;
#else
  
    Region_Timer rt( "EVO_CTest::ExecExitObjects", __FILE__, __LINE__, this );
    if (tr_sp->reset_flag == EVs_RUN_MODE) {
	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 0 : Ensure current test context is set and enabled
	SetTestSegmentContext ();
	}

        // do setup needed for proper datalogging
        EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode();
        ev_RunTime.SetActiveSectionTest(-1);
        RegisterMajorIdForTest(fn); // register myself
        
        // for global exit datalog header
        UTLDatalogMethod::DoCollection("StartTestNode");
	
	// Step 1 : do execute of the global exit object
	int num_setups = GetNumOfSetupObjects (EVT_ON_EXIT);
	boolean stat = ev_True;
	BaseSymbol *bb = NULL;
	for (int ii = 0; ii < num_setups; ii++) {
	    bb = GetSetupObject (EVT_ON_EXIT, ii);
	    if (bb != NULL) {
		switch (bb -> GetType ()) {
		    // Any other object types should go here if they need to
		    // be executed 
		    case EV_MICRO_FLOW:
		    case EV_SYNC_REFERENCE:
		    case EV_FUNCTION_CALL:
			// To prevent execution of Microflow object when flow walking is done on POST_ON_LOAD; LTXun19575
			if ( evm_BaseTestMethod::current_stage != evm_BaseTestMethod::EVt_POST_ON_LOAD )
			    stat = bb->Execute();
			break;
		    default:
			break;
		} // switch (bb -> GetType ())
	    } // if (bb != NULL)
	    if (stat == ev_False)
		break;
	} // for (int ii = 0; ...)
	if (stat == ev_False) {
	    EV_WARNING2(stat,
			"Exit object %s %s was unable to execute properly,\n"
			"Halting execution and resetting the device",
			ev_GetTypeStr(bb->GetType()), EV_NS(bb->GetName()));
	    extern void BasicSoftReset();
	    BasicSoftReset();
	} // if (stat == ev_False)

	if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
	// Step 2 : Release the current test context
	ReleaseTestSegmentContext ();
	}
    } // if (tr_sp->reset_flag == EVs_RUN_MODE)
#endif
}

void EVO_CTest::
SubmitPWTObjectsForFlowNode__vtl(EVO_FlowNode* flowNode)
{
#ifdef PHASE_EXEC_LIB
    Region_Timer rt("EVO_CTest::SubmitPWTObjectsForFlowNode__vtl", __FILE__, __LINE__, this);

    for (EVCT_TestIterator iter(*this, true); !iter.Done(); ++iter)
    {
        EVO_Test *test = iter.GetTest();
        if (test != NULL)
            test->SubmitPWTObjectsForFlowNode(flowNode);
    }
#endif
}


//------------------------------------------------------------------------------

void EVO_CTest::
PatternResync__vtl (boolean /* section */)
{
#ifdef PHASE_EXEC_LIB
    Region_Timer rt( "EVO_CTest::PatternResync", __FILE__, __LINE__, this );
    if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
    // Step 1 : Ensure current test context is set and enabled
    SetTestSegmentContext ();
    }
    // Step 2 : do PatternResync () of the per section entry object
    //
    // Note, the true being passed to the EVCT_TestIterator will set the Active
    // Section in RunTime object whenever it transitions to a new section
    // And it resets it when the iteration is complete
    for (EVCT_TestIterator iter(*this, true); !iter.Done(); ++iter) {
      EVO_Test *test = iter.GetTest();
      if (test != NULL)
        test->PatternResync (TRUE);	// TRUE to ensure referenced test objects scope down to their segments only
    }

    if (TR_DEBUG (TEST_SUPPORT, BIT_30, 0)) {
    // Step 3 : Release the current test context
    ReleaseTestSegmentContext ();
    }
#endif
}

#ifdef PHASE_EXEC_LIB
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

static EV_Pgid GetDigitalSetupPgid (EVO_Test *test)
{
    EV_Pgid digital_pgid;
    if (test != NULL) {
        int num_setups = test->GetNumOfSetupObjects (EVT_ON_ENTRY);
        for (int ii = 0; ii < num_setups; ii++) {
            BaseSymbol *symb = test->GetSetupObject (EVT_ON_ENTRY, ii);
            if ((symb != NULL) && (symb -> GetType () == EV_PAT_SETUP)) {
                const EVO_PatSetup *PatSetup = (const EVO_PatSetup *) symb;
                digital_pgid = PatSetup -> GetPatSetupPgid ();
            }
        }
    }
    return (digital_pgid);
} // GetDigitalSetupPgid ()
#endif // PHASE_EXEC_LIB

//------------------------------------------------------------------------------

// The following class is responsible for setting the Concurrent Test context setup.
// As part of the destructor of this class, it will unset the correcponsing context setup.
// At present following enable/disable is done by this class.
// 1. UTL_CTestValidationContext (true, ...) in construction
//    which also calls UTL_PROPERTY::InitConcurrentCache ()
//    UTL_CTestValidationContext (false) in  destruction
//    which also calls UTL_PROPERTY::SetSectionNum (-1)
class CTestContextSetup {
public:
    CTestContextSetup (const EVO_CTest *ctest);
    ~CTestContextSetup ();
private:
    CTestContextSetup (const CTestContextSetup &);             // No default copy constructor
    CTestContextSetup &operator= (const CTestContextSetup &);  // No default assignment operator
};

//------------------------------------------------------------------------------

CTestContextSetup::
CTestContextSetup (const EVO_CTest *ctest)
{
    if (ctest != NULL) {
#ifdef PHASE_EXEC_LIB
        int num_sections = ctest -> NumSections ();
	std::vector<const char *> sectionNames (num_sections);
        for (int sec_index = 0; sec_index < num_sections; sec_index++) {
            sectionNames[sec_index] = ctest -> GetSectionName (sec_index);
        } // for (int sec_index = 0; ...)
        // Enable dynamic pin validation in PropertyManager for Concurrent Test
        UTL_CTestValidationContext (true, 0, ctest -> GetDisplayName (), num_sections, sectionNames);
#endif
    } // if (ctest != NULL)
} // CTestContextSetup::CTestContextSetup ()

//------------------------------------------------------------------------------

CTestContextSetup::
~CTestContextSetup ()
{
#ifdef PHASE_EXEC_LIB
    // Disable dynamic pin validation in PropertyManager for Concurrent Test
    UTL_CTestValidationContext (false);
#endif
} // CTestContextSetup::~CTestContextSetup ()

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

boolean EVO_CTest::
Execute__vtl()
{
    boolean result = FALSE;
#ifdef PHASE_EXEC_LIB
    UTL_BreakpointSet* bpset = GetTestBreakpointSet();
    if (bpset != NULL) {
	UTL_BreakpointContext breakpoint_context( *bpset );
	result = ExecuteInContext();
    }
#endif
    return result;

}

//------------------------------------------------------------------------------

boolean EVO_CTest::
ExecuteInContext()
{
#ifdef PHASE_EXEC_LIB
    Region_Timer rt( "EVO_CTest::Execute", __FILE__, __LINE__, this );
    boolean rval = TRUE;
    
    // when RestoreActiveSites is destructed, it restores active sites to the sites
    // it passed -- it is needed here because if a critical error happens, then an
    // exception is thrown and we want activeSites set back to the sites that were
    // enabled at the start of this test execution
    ev_SiteInfo enabledSites(EV_CURTP->GetEnabledSites());
    RestoreActiveSites sites(enabledSites);

    EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode();
    tr_assert(fn != NULL);
    // Reset the MidArray index in the FlowNode, as well as Mcl ContextId in TestProg.
    SetActiveTestIndex (-1);

    ev_RunTime.SetActiveSectionTest(-1);

    // clear ctest minor id map
    extern void UTL_ResetCTestMinorIds();
    UTL_ResetCTestMinorIds();

    if (GetEntryPoint() == evm_BaseTestMethod::EXECUTE) { // Only execution happens in phases !!
	// Initialize the test/block results, ConcurrentTest result and any other 
	// initialization which needs to happen at start of CTest executive
	// diana, spr113488, 5/9/07 - moved this before the conflicts are checked so
        // that test status is properly set to NO_TEST in the event that a conflict
        // prevents continuing with test execution.
	InitResults();

	// Check for conflicts and show details for all the conflicts.
	// Note that CheckForAllConflicts() will run all the conflict checkers
        // because anything with a dirty flag needs to be checked. If everything is
        // good, then all the dirty flags will be reset and the state will go to GOOD
        // unless we are OUT_OF_SYNC.  The true flag will issue errors about all the
        // conflicts that exist.
	if (CheckForAllConflicts(true)) {
	    EV_String errorString;
	    errorString.sprintf ("ConcurrentTest \"%s\" has invalid setup. Test will not be executed."
				 "\nAll the Conflicts must be resolved before the test can be executed." 
                                 "\nSee the previous Advisory messages for the conflict details.",
                                 EV_NS(GetDisplayName()));
	    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,  errorString.getString());

            // Set ConcurrentTest Result to PARAM_FAIL
            UpdateResult(EV_CURTP->GetActiveSites(), UTL::TM_PARAM_FAIL);
            
	    return FALSE;
	}
	
	boolean reset_matrics_collection = FALSE;
	if (GetMetricsMode () != METRICS_OFF) {
	    reset_matrics_collection = TRUE;
            // If we have this debug bit set then we want the accumulated time to
            // include everything, otherwise it should only be the accumulation of
            // the duration of the method/function execution in the TestGroup blocks
            if (TR_DEBUG (TEST_SUPPORT, BIT_29, 0))
              // Set the LastEntrySetupTime with EntrySetupTime for 1st entry
              SetLastElapsedTime (GetEntrySetupTime ());
            else
              SetLastElapsedTime (0);
	    SetSortStatus (METRICS_COLLECTED);
            CheckExecuteEntryForAutoSort ();
	}

	CTestContextSetup ctestCxt (this); // Set the context of ConcurrentTest
	int LocalSectionDomainIdArray [ev_MaxSection];	// Local array to check for change in the DomainId per section
	memset (LocalSectionDomainIdArray, (int) EVr_INVALID_SEGCXT_ID, sizeof (LocalSectionDomainIdArray));
	ev_multi_int32 cumulative_test_result = UTL::TM_NOTEST;
	ev_BlockExecInfo exec_info;
	EVCT_ExecTableIterator Iter(&executeEntries, NumSections(), IsExecModeSerial());
	//const EVCT_ExecuteEntry* last_entry = NULL;
	for (Iter.Start(); (!Iter.Done()) && (tr_sp -> reset_flag == EVs_RUN_MODE); Iter.Next()) {
	    const EVCT_ExecuteEntry* entry = Iter.CurrentEntry();
	    if (entry != NULL) {
		EVO_Test* test = entry->GetTest();
		if (test != NULL) {
		    const int sec_idx = entry->GetSectionIndex();
		    const int test_idx = entry->GetTestIndex();
		    // Set the ActiveTest context in FlowNode for the block to get the correct TM from FlowNode,
		    // Also set the MCL Test Context, which is used by Search/Plot and other objects when calling Reduce()
		    int test_group_index = GetTestGroupIndex (sec_idx, test_idx);
		    SetActiveTestIndex (test_group_index);

		    // For every first entry of a test within a secion, excecute the Entry setup of the Test
		    if (entry -> IsStatusFlagSet (EVCT_ExecuteEntry::FIRST_IN_TEST) == true) {
			bool change_in_section_domain_id = false;
			if ((test -> GetSectionDomainId () != EVr_INVALID_SEGCXT_ID) && (LocalSectionDomainIdArray [sec_idx] != test -> GetSectionDomainId ())) {
			    change_in_section_domain_id = true;
			    LocalSectionDomainIdArray [sec_idx] = test -> GetSectionDomainId ();
			}
			// Register the TestDomainId for tracking
			// Execution of Entry/Exit object should happens for the EnabledSites of the FlowNode
			ProfilerTimer pt( "Execute Entry Objects", __FILE__, __LINE__, test );
			EVO_CTest::SetActiveSites (EV_CURTP -> GetEnabledSites ());
			// set the context
			Iter.SetContext (true);
			// Report the TestGroup from Dynamic pin validation
			UTL_CTestStartOfTestGroup (test -> GetDisplayName (), (int)GetDigitalSetupPgid(test));
			// Ensure test context is set and enabled at the beginning
			test -> SetTestSegmentContext (true);

                        // Setup the Spec Category and Mask for the TestGroup
                        // If this is the first test in the sction, then we already
                        // did this in ExecMasks__vtl, so don't bother to do it again
                        if (!entry->IsStatusFlagSet(EVCT_ExecuteEntry::FIRST_IN_SECTION)) {

                          entry->GetTestGroup()->ExecSpec();
                          test->ExecMasks();
                        }

			if (change_in_section_domain_id == true) {
			    // Do the Entry object setup for the test (including any DigitalBase [PSeq/MSD/PatSetup])
			    test -> SetupEntryObjects (EVT_SETUP_SECTION_VALID);	// Ensure referenced test objects scope down to their segments only
			    // Timing loaded by direct call to ReadyEntryObjects
			    test -> ReadyEntryObjects (true);
			}
			else {
			    // Do the Entry object setup for the test (excluding any DigitalBase [PSeq/MSD/PatSetup])
			    test -> SetupEntryObjects ((evTestSetupContext)(EVT_SETUP_SECTION_VALID | EVT_SETUP_SKIP_DIGITAL_BASE));	// Ensure referenced test objects scope down to their segments only
			    // Report the Entry object to run-time object (as SetupEntryObject is going to skip reporting Entry objects)
			    test -> ReportEntryObjects (false /* skip reporting SyncTable */);
			}
			// Execute the StoredState/RTV of the entry objects (excluding any DigitalBase [PSeq/MSD/PatSetup])
			fn -> ExecuteReferencedTestSetup (test_group_index, TRUE, test -> GetSectionDomainId (), test -> Entry, globalEntryLevelDefined, TRUE);
			RegisterMajorIdForTest(entry->GetTestGroup());
			ev_RunTime.SetActiveSectionTest(test_idx);  // set
			UTLDatalogMethod::DoCollection("StartTestNode"); // for section datalog header
			test -> ExecEntryObjects (TRUE, TRUE);	// TRUE to ensure referenced test objects scope down to their segments only
			ev_RunTime.SetActiveSectionTest(-1);        // clear
		    } // if (entry -> IsStatusFlagSet (EVCT_ExecuteEntry::FIRST_IN_TEST) == true)

                    activeTest = test;

                    // diana added for RestoreFlowNodeContext to use to restore
                    // context after a breakpoint 
                    activeTestGroup = entry->GetTestGroup();

		    exec_info.Reset(); // clear the ev_BlockExecInfo data structure
		    if (IsSectionEnabled (sec_idx)) {
			ev_multi_int32& cumulative_test_block_result = Iter.GetCumulativeTestBlockResult();
			ev_SiteInfo& SectionActiveSites = Iter.GetActiveSites();
			// Check if there is a test object change coming from the previous entry.
			if (Iter.GetLastTest() != test) {
			    // Initialize the CumulativeTestBlockResult.
			    cumulative_test_block_result = UTL::TM_NOTEST;
			    // Set the TestExecSites for the current section.
			    Iter.SetTestExecSites(SectionActiveSites);
			    // Set the CurrentTest as LastTest being processed for this section.
			    Iter.SetLastTest(test);
			    // This is the first phase of first block to be executed in this test.
			    exec_info.FirstBlock = TRUE;
			}

                        // Set flag indicating if this is the last phase of the current block.
                        exec_info.LastPhase = Iter.IsBlockLastPhase();

                        // Set flag indicating if this is the last phase of last block to be executed in this test.
                        exec_info.LastBlock = entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_TEST) && entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_BLOCK);
			    
			// Execute Block if there are some passing sites.
			if (SectionActiveSites.NumberOfSites() > 0) {
			    // set the context
			    Iter.SetContext();
			    test -> EnableTestSegmentContext ();
			    exec_info.BlockIndex = entry->GetBlockIndex();
			    exec_info.PhaseNumber = entry->GetPhaseNumber();
                            RegisterMajorIdForTest(entry->GetTestGroup());
                            
			    // Start the timer for metrics collection (if not OFF)
			    double BlockStartTime;
			    if (GetMetricsMode () != METRICS_OFF) {
				reset_matrics_collection = TRUE;
				StartMatricsCollection (BlockStartTime);
			    }
                            {
                                ProfilerTimer pt( "Execute Block", __FILE__, __LINE__, test, entry->GetBlockName(),  exec_info.PhaseNumber );
			        test->ExecuteBlock(exec_info, SectionActiveSites, cumulative_test_block_result);
			    }
			    // Finish the timer for metrics collection (if not OFF)
			    if (GetMetricsMode () != METRICS_OFF) {
				FinishMatricsCollection (BlockStartTime, this, (EVCT_ExecuteEntry *)entry);
			    }

			    // Stop further execution of failing sites - we only process results for the last phase
                            if (exec_info.LastPhase) {
                              ev_SiteInfo SectionExecSites = SectionActiveSites; // sites for which the block was executed.
                              ev_SiteIterator lIter (SectionExecSites);
                              for (int site = lIter.Start (); !lIter.Done (); site = lIter.Next ()) {

                                // these defaults are set so that if somehow we do not
                                // have a UTest, we treat that as a failure and don't continue
                                bool blockFailedSite = true;
                                bool continueOnFail = false;

                                // we only allow UTEST for now check it anyway
                                if (test->GetType() == EV_UTEST) {
                                  UUT_Block *block = ((UTL_UTest*)test)->GetBlock(exec_info.BlockIndex);
                                  
                                  switch  ((UTL::TM_RESULT)block->GetResultExpr()->GetIntValue(site)) {
                                    case UTL::TM_NOTEST :
                                    case UTL::TM_PASS :
                                      blockFailedSite = false;
                                    default: break;
                                  }

                                  if (block->GetContinueOnFailExpr()->GetIntValue(site) == 1)
                                    continueOnFail = true;
                                }

                                if (blockFailedSite && !continueOnFail)
                                  SectionActiveSites.RemoveSite(site);
                              }
			    }
			}
			else {
			    if (GetMetricsMode () != METRICS_OFF) {
				reset_matrics_collection = TRUE;
                                ev_RunTime.ResetWaitTime();
				// Passing -ve BlockStartTime would treat the Wait/Duration time for current Block as 0 for current execution
				FinishMatricsCollection (-1, this, (EVCT_ExecuteEntry *)entry);
			    }
			}

			// Update the Test Result if all the blocks have been processed/executed OR the block wants to force reset
			if ((exec_info.LastBlock == TRUE) || (exec_info.ForceReset == TRUE)) {
			    test->UpdateResult(Iter.GetTestExecSites(), cumulative_test_block_result);

			    // Update the CTest cumulative result from the result of the executed UTest
			    Expr *cpp_test_result = test -> GetResultPtr ();
			    tr_assert (cpp_test_result != NULL);
			    ev_SiteIterator sIter (Iter.GetTestExecSites());
			    for (int site = sIter.Start (); !sIter.Done (); site = sIter.Next ()) {
				// Get the tm_rslt for the site
				int cpp_site_result = cpp_test_result -> GetIntValue (site);
				if (cpp_site_result != UTL::TM_NOTEST) { // NO_TEST is a valid test result but should not be cumulated.
				    if (ValidTestResult (cpp_site_result)) {
					if (AllowResultCumulation (cumulative_test_result[site])) {
					    cumulative_test_result[site] = cpp_site_result;
					}
					// If the cpp_test_result is PASS, means its been overwritten by its global result expression
					// Hence re-enable the PASSing sites for sub-sequent test execution within the section.
					if (cpp_site_result == UTL::TM_PASS) {
					    if (SectionActiveSites.IsSiteSet (site) == FALSE) {
						SectionActiveSites.AddSite (site);
					    }
					}
				    }
				    else {
					// Give error message for bad result returned from the UTest and mark the current site failed
					char msg[512];
					snprintf( msg, sizeof(msg), "ConcurrentTest: %s, Section: %s, Test: %s, Site: %d "
						 "returned invalid %s as TM_RESULT: enumeration. Valid values for return result are %s. Marking the ConcurrentTest/site as failed",
						 EV_NS(GetDisplayName()), EV_NS(GetSectionName(sec_idx)), EV_NS(test->GetDisplayName ()), site,
						 EV_NS(Get_tm_rslt_Name (cpp_site_result)), EV_NS(GetValidTestResult ()));
				    
					tr_error_handler (ERR_CONTINUE, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, EV_NS(msg));
					cumulative_test_result[site] = UTL::TM_FAIL;
				    }
				}
			    }

			    // Now check whether we want to force reset due to ParamCheck error
			    // Note: This needs to happen after test result has been updated and before the port expressions are evaluated.
			    if ((exec_info.ForceReset == TRUE) && (!evtc_is_resetting)) {
				// HELP - there could be some tests which are partially and the result has not been updated for those tests !!
				// Update ConcurrentTest Result
				UpdateResult(Iter.GetOrigActiveSites(), cumulative_test_result);
				EV_WARNING3 (FALSE, "ConcurrentTest: %s, Section: %s, Test: %s - Test fails run-time parameter check, Halting execution and resetting the device ...",
					     EV_NS(GetDisplayName()), EV_NS(GetSectionName(sec_idx)) ,EV_NS(test->GetDisplayName()));
				extern void BasicSoftReset();
				BasicSoftReset ();
			    }
			} // if ((exec_info.LastBlock == TRUE) ...)
		    } // if (IsSectionEnabled (sec_idx))

		    // For every last entry of a test within a secion, excecute the Exit setup of the Test
		    if (entry -> IsStatusFlagSet (EVCT_ExecuteEntry::LAST_IN_TEST) == true) {
			// Each individual TestGroup will do their setup/report/exec of their exit objects as they go out of scope. No exceptions for 1st/last TestGroup.
			// Execution of Entry/Exit object should happens for the EnabledSites of the FlowNode
			ProfilerTimer pt( "Execute Exit Objects", __FILE__, __LINE__, test );
			EVO_CTest::SetActiveSites (EV_CURTP -> GetEnabledSites ());
			// set the context
			Iter.SetContext (true);
			test -> EnableTestSegmentContext ();
			// Do the Exit object setup for the test (excluding any DigitalBase [PSeq/MSD/PatSetup])
			test -> SetupExitObjects (TRUE, TRUE);	// TRUE to ensure referenced test objects scope down to their segments only
			// Execute the StoredState/RTV of the exit objects (excluding any DigitalBase [PSeq/MSD/PatSetup])
			fn -> ExecuteReferencedTestSetup (test_group_index, FALSE, test -> GetSectionDomainId (), test -> Exit, globalExitLevelDefined, TRUE);
			RegisterMajorIdForTest(entry->GetTestGroup());
			ev_RunTime.SetActiveSectionTest(test_idx);  // set
			test -> ExecExitObjects (TRUE, TRUE);	    // TRUE to ensure referenced test objects scope down to their segments only
			ev_RunTime.SetActiveSectionTest(-1);        // clear
			test -> UpdateExitedPorts ();		    // Does nothing for old test objects, which update exit ports above (Note 1 (ExitPort))
			// Unreport the Entry object from the run-time object
			test -> UnreportEntryObjects ();
			// Unreport the TestGroup for Dynamic pin validation
			UTL_CTestEndOfTestGroup ();
			// Release the test context at the end
			test -> ReleaseTestSegmentContext (true);
		    } // if (entry -> IsStatusFlagSet (EVCT_ExecuteEntry::LAST_IN_TEST) == true)
		} // if (test != NULL)
		//last_entry = entry;
	    } // if (entry != NULL)
	} // for (Iter.Start(); ...)

	// Update ConcurrentTest Result
	UpdateResult(Iter.GetOrigActiveSites(), cumulative_test_result);
	
	SetActiveSites(Iter.GetOrigActiveSites());
	ev_RunTime.SetActiveSection (-1);	// Reset the ActiveSection in RunTime object
	if (reset_matrics_collection == TRUE) {
	    ev_RunTime.ResetWaitTime();
	}
    }
    else { // execute the tests serially
	int num_sections = NumSections ();
	for (int sec_index = 0; sec_index < num_sections; sec_index++) {
	    EVCT_Section *section = GetSection (sec_index);
	    if (section != NULL) {
		ev_RunTime.SetActiveSection (sec_index);	// Set the Active Section in RunTime object
		int num_tests_in_sec = section -> NumTests ();
		for (int test_index = 0; test_index < num_tests_in_sec; test_index++) {
		    EVO_Test *test = section -> GetTest (test_index);
		    if (test != NULL) {
                        ProfilerTimer pt( "Execute block", __FILE__, __LINE__, test );
			activeTest = test;

                        // diana added for RestoreFlowNodeContext to use to restore
                        // context after a breakpoint 
                        activeTestGroup = section->GetTestGroup(test_index);

			int test_group_index = GetTestGroupIndex (sec_index, test_index);
			// Set the ActiveTest context in FlowNode for the block to get the correct TM from FlowNode,
			// Also set the MCL Test Context, which is used by Search/Plot and other objects when calling Reduce()
			SetActiveTestIndex (test_group_index);
			// Report the Entry object to the run-time object
			test -> ReportEntryObjects (false /* skip reporting SyncTable */);
			test -> Execute ();
			// Unreport the Entry object from the run-time object
			test -> UnreportEntryObjects ();
		    } // if (test != NULL)
		} // for (int test_index = 0; ...)
	    } // if (section != NULL)
	} // for (int sec_index = 0; ...)
	ev_RunTime.SetActiveSection (-1);	// Reset the Active Section in RunTime object
    }
    
    activeTest.SetNull();
    activeTestGroup.SetNull();
    
    SetTestCount ();
    // Reset the MidArray index in the FlowNode, as well as Mcl ContextId in TestProg.
    SetActiveTestIndex (-1);

    // merge all section data to the main datalog queue
    UTLDatalogMethod::DoEndCTest();

    return rval;
#else
    return FALSE;
#endif
}

void EVO_CTest::
UpdateResult(const ev_SiteInfo& active_sites, const ev_multi_int32 &cumulative_test_result) 
{
#if !defined(PHASE_EXEC_LIB)
  //active_sites; cumulative_test_result; 
#else
  
    // Update the test result from Cumulative Test Object Result.
    Expr *test_result = GetResultPtr ();
    tr_assert (test_result != NULL);
    if ((GetEntryPoint() == evm_BaseTestMethod::EXECUTE) && (tr_sp -> reset_flag == EVs_RUN_MODE)) {
	// Since global result expression is not supported for CTest, the overall test result should
	// be based on the cumulative test results
	test_result -> Jam (cumulative_test_result, active_sites);
    }
#endif
}

void EVO_CTest::
InitResults__vtl()
{
#if defined(PHASE_EXEC_LIB)
    // Step 1: First initialize the test/block results.
    for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
	EVO_Test *test = iter.GetTest();
	if (test != NULL) {
	    test->InitResults();
	}
    }
    // Step 2: Next initialize the ConcurrentTest result.
    Expr *test_result = GetResultPtr ();
    tr_assert (test_result != NULL);
    test_result -> Jam (UTL::TM_NOTEST);
#endif
}


//------------------------------------------------------------------------------

void EVO_CTest::
UnSetFlowNodeExecutionContext__vtl ()
{
#ifdef PHASE_EXEC_LIB
    Region_Timer rt( "EVO_CTest::UnSetFlowNodeExecutionContext", __FILE__, __LINE__, this );
    // Step 1 : do UnSetFlowNodeExecutionContext () per valid section
    int num_sections = NumSections ();
    for (int sec_index = 0; sec_index < num_sections; sec_index++) {
	EVCT_Section *section = GetSection (sec_index);
	if (section != NULL) {
	    ev_RunTime.SetActiveSection (sec_index);	// Set the Active Section in RunTime object
	    // HELP, Niraj: Need to identify how to unset the FlowNode execution context from EV_CURTP
// 	    int section_domain_id = section -> GetDomainId ();
// 	    if (section_domain_id != EVr_INVALID_SEGCXT_ID) {
		EV_CURTP -> UnSetFlowNodeExecutionContext ();
// 	    }
	} // if (section != NULL)
    } // for (int sec_index = 0; ...)
    ev_RunTime.SetActiveSection (-1);	// Reset the Active Section in RunTime object
    ev_RunTime.Zap (TRUE);		// Need to reset the LastDigitalArray coming out of CTest, to have next test re-execute its low-speed setup
#endif
}

//------------------------------------------------------------------------------

void EVO_CTest::
StartSetupTimer__vtl (evt_object_type type)
{
#if !defined(PHASE_EXEC_LIB)
  //type; 
#else
  
    switch (type) {
	case EVT_ON_ENTRY:
	    {
		switch (GetMetricsMode ()) {
		    case METRICS_AVERAGE:
			IncMetricsAverageCounter ();
			break;	// out of switch (GetMetricsMode ())
		    case METRICS_OFF:
		    case METRICS_ON:
		    default:
			ResetMetricsAverageCounter ();
			break;	// out of switch (GetMetricsMode ())
		}
	    }
	    // Note : break for EVT_ON_ENTRY has been commented out, as it needs to drop
	    //        to the same logic as EVT_ON_EXIT for starting of time collection
	    // break;
	case EVT_ON_EXIT:
	    {
		if (GetMetricsMode () != METRICS_OFF) {
		    SetEntryExitStartTime (ev_GetTime ());
		}
	    }
	    break;
	default:
	    break;
    }
#endif
}

//------------------------------------------------------------------------------

void EVO_CTest::
StopSetupTimer__vtl (evt_object_type type)
{
#if !defined(PHASE_EXEC_LIB)
  //type; 
#else
  
    switch (type) {
	case EVT_ON_ENTRY:
	    {
		if (GetMetricsMode () != METRICS_OFF) {
		    double EntryTime = ev_GetTime () - GetEntryExitStartTime ();
		    if (GetMetricsMode () == METRICS_AVERAGE) {
			double PrevEntryTime = GetEntrySetupTime ();
			int average_count = GetMetricsAverageCounter ();
			if (PrevEntryTime >= 0) {
			    EntryTime = (EntryTime + (average_count * PrevEntryTime)) / (average_count + 1);
			}
		    }
		    SetEntrySetupTime (EntryTime);
		}
	    }
	    break;
	case EVT_ON_EXIT:
		if (GetMetricsMode () != METRICS_OFF) {
		    double ExitTime = ev_GetTime () - GetEntryExitStartTime ();
		    if (GetMetricsMode () == METRICS_AVERAGE) {
			double PrevExitTime = GetExitSetupTime ();
			int average_count = GetMetricsAverageCounter ();
			if (PrevExitTime >= 0) {
			    ExitTime = (ExitTime + (average_count * PrevExitTime)) / (average_count + 1);
			}
		    }
		    SetExitSetupTime (ExitTime);
		    // Also update the Total CTest Time (ExitSetupTime + ElapsedTime of last ExecuteTable entry)

                    if (TR_DEBUG (TEST_SUPPORT, BIT_29, 0))
                      // Only add the ExitTime in if this debug bit is on, otherwise
                      // we only want to accumulation the duration of the
                      // method/function execution in the TestGroup blocks 
                      SetTotalCTestTime (ExitTime + GetLastElapsedTime ());
                    else
                      SetTotalCTestTime (GetLastElapsedTime ());
		}
	    break;
	default:
	    break;
    }
#endif
}


//------------------------------------------------------------------------------
void EVO_CTest::UpdateTimingRows()
{
    timingSupport.UpdateRows();
    RecomputeBasePeriod();
}

//------------------------------------------------------------------------------
void EVO_CTest::UpdateTimingRows(CTestTimingSupport::TimingType  type,
                                 const EVO_Test                 *test,
                                 const BaseSymbol               *setup,
                                 int                             row,
                                 TableChangeType                 changeType)
{
    timingSupport.UpdateRows(type, test, setup, row, changeType);
    RecomputeBasePeriod();
}

//------------------------------------------------------------------------------
void EVO_CTest::UpdateTimingRows(int sectionIndex, bool add)
{
    if (add) timingSupport.AddRows(sectionIndex);
    else     timingSupport.RemoveRows(sectionIndex);
    RecomputeBasePeriod();
}

//------------------------------------------------------------------------------
void EVO_CTest::UpdateTimingRows(const EVO_Test *test, int sectionIndex, bool add)
{
    if (add) timingSupport.AddRows(test, sectionIndex);
    else     timingSupport.RemoveRows(test, sectionIndex);
    RecomputeBasePeriod();
}

//------------------------------------------------------------------------------
void EVO_CTest::UpdateTimingRows(const EVO_Test *test, const BaseSymbol *setup, bool add)
{
    timingSupport.UpdateRows(test, setup, add);
    RecomputeBasePeriod();
}

//------------------------------------------------------------------------------
int EVO_CTest::FindSectionIndex(const BaseSymbol *test) const
{
    if (!test)
        return -1;

    // find section index of the given test 
    int numSections = NumSections();
    for (int secIdx = 0; secIdx < numSections; ++secIdx) {
        // for each test in the section
        int numTests = GetNumTestsInSection(secIdx);
        for (int testIdx = 0; testIdx < numTests; ++testIdx) {
            if (GetTest(secIdx, testIdx) == test) // found the test
                return secIdx;
        }
    }
    return -1;
}

//------------------------------------------------------------------------------

void EVO_CTest::
RecomputeBasePeriod ()
{
    if (autoComputeBase == true) {
	ConfigActualBase(EVs_AutoConfigMode, true);
    }
    else if (HasPrimaryPeriod()) {
	ConfigActualBase(EVs_PrimaryPerMode, true);
    }
    else {
	ConfigActualBase(EVs_PeriodAddrMode, true);
    }
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetDigitalRowPrimaryPeriod(int row, bool on)
{
    int idx, max;
    if (row < 0) { // update all rows
        idx = 0;
        max = timingSupport.GetNumDigitalRows();
    }
    else {
        idx = row;
        max = row + 1;
    }

    bool ret            = false;
    bool setPrimPerMode = false;
    for ( ; idx < max; ++idx) {
        CTestDigitalRow *digRow = timingSupport.GetDigitalRow(idx);
        if (digRow && digRow->GetPrimaryPeriod() != on) {
            ret = true;
            digRow->SetPrimaryPeriod(on);
            if (on)
                setPrimPerMode = true;
        }
    }

    if (ret)
        UpdatePrimPerMode(setPrimPerMode, on);

    return (ret);
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetInstrRowPrimaryPeriod(int row, bool on)
{
    int idx, max;
    if (row < 0) { // update all rows
        idx = 0;
        max = timingSupport.GetNumInstrRows();
    }
    else {
        idx = row;
        max = row + 1;
    }

    bool ret            = false;
    bool setPrimPerMode = false;
    for ( ; idx < max; ++idx) {
        CTestInstrRow *instrRow = timingSupport.GetInstrRow(idx);
        if (instrRow && instrRow->GetPrimaryPeriod() != on) {
            ret = true;
	    instrRow->SetPrimaryPeriod(on);
            if (on)
                setPrimPerMode = true;
        }
    }

    if (ret)
        UpdatePrimPerMode(setPrimPerMode, on);

    return ret;
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetSyncRefRowPrimaryPeriod(int row, bool on)
{
    int idx, max;
    if (row < 0) { // update all rows
        idx = 0;
        max = timingSupport.GetNumSyncRefRows();
    }
    else {
        idx = row;
        max = row + 1;
    }

    bool ret            = false;
    bool setPrimPerMode = false;
    for ( ; idx < max; ++idx) {
        CTestSyncRefRow *syncRow = timingSupport.GetSyncRefRow(idx);
        if (syncRow && syncRow->GetPrimaryPeriod() != on) {
            ret = true;
	    syncRow->SetPrimaryPeriod(on);
            if (on)
                setPrimPerMode = true;
        }
    }

    if (ret)
        UpdatePrimPerMode(setPrimPerMode, on);

    return ret;
}

//------------------------------------------------------------------------------
bool EVO_CTest::HasPrimaryPeriod() const
{
    return (timingSupport.HasPrimaryPeriod());
}

//------------------------------------------------------------------------------
void EVO_CTest::UpdatePrimPerMode(bool setPrimPerMode, bool turnOnPrimPer)
{
    bool anyPrimaryPeriod = HasPrimaryPeriod();
    // set to primary period mode
    if ((setPrimPerMode) || (anyPrimaryPeriod)) {
        if (autoComputeBase)
            SetAutoComputeBase(false);
        ConfigActualBase(EVs_PrimaryPerMode);
    }
    else if (!turnOnPrimPer && !autoComputeBase && !anyPrimaryPeriod)
        // set to default mode if no primary period is set in any timing row
        ConfigActualBase(EVs_PeriodAddrMode); // default

    DoNotify(EV_INTERTOOL, AUTO_COMPUTE_EVENT, 0);
}

//------------------------------------------------------------------------------
void EVO_CTest::SetDisplayPeriod(bool period)
{
    if (displayPeriod != period) {
        displayPeriod = period;
        DoNotify(EV_INTERTOOL, DISPLAY_PERIOD_CHANGED);
    }
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetDigitalPrimaryPeriod(const BaseSymbol        *digSetup,
                                        const char              *waveformRef,
                                        CTestDigitalRow::RowType rowType)
{
    return timingSupport.SetDigitalPrimaryPeriod(digSetup, waveformRef, rowType);
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetInstrPrimaryPeriod(const BaseSymbol *digSetup, const char *row)
{
    return timingSupport.SetInstrPrimaryPeriod(digSetup, row);
}

//------------------------------------------------------------------------------
bool EVO_CTest::SetSyncRefPrimaryPeriod(const BaseSymbol *digSetup, const char *row)
{
    return timingSupport.SetSyncRefPrimaryPeriod(digSetup, row);
}

//------------------------------------------------------------------------------
bool EVO_CTest::DoExecute()
{
  EVO_FlowNode *flownode = GetTestGroupFlowNode();
  if (flownode)
    return EV_Command(EXEC_OBJECT, *flownode, -1, evm_BaseTestMethod::EXECUTE);
  return false;
}

//------------------------------------------------------------------------------

void EVO_CTest::
UpdateMCLs (evt_object_type otype)
{
    if (otype == EVT_ON_ENTRY) {
	// Update the EntryMcl
	EV_Mcl &TestEntryMcl = GetEntryMcl ();
	TestEntryMcl.DelAllChildMcl ();
	// Connect the MCL with Entry objects in CTest
	globalEntryLevelDefined = false;
	BasePtrArray *array = GetObjectArray (otype);
	int size = array -> GetSize ();
        for (int index = 0; index < size; index++) {
	    BaseSymbol *temp = (*array)[index].dref();
	    if (temp != NULL) {
		switch (temp -> GetType ()) {
		    case EV_LEVELS:
			globalEntryLevelDefined = true;
			((Levels *)temp)->GetMcl().AddParent(TestEntryMcl);
			break;
		    case EV_PIN_STATE:
			((EVO_PinState *)temp)->GetMcl().AddParent(TestEntryMcl);
			break;
		    case EV_MSD_OBJ:
		    case EV_PAT_SETUP:
			// Not expecting MSD/PatSetup objects as CTest Entry object
			break;
		    default:
			TestEntryMcl.SetNeedsEval ();
			break;
		}
	    }
	}
    }
    else if (otype == EVT_ON_EXIT) {
	// Update the ExitMcl
	EV_Mcl &TestExitMcl = GetExitMcl ();
	TestExitMcl.DelAllChildMcl ();
	// Check whether global levels object is present in the Exit objects of the CTest
	globalExitLevelDefined = false;
	BasePtrArray *array = GetObjectArray (otype);
	int size = array -> GetSize ();
        for (int index = 0; index < size; index++) {
	    BaseSymbol *temp = (*array)[index].dref();
	    if (temp != NULL) {
		switch (temp -> GetType ()) {
		    case EV_LEVELS:
			globalExitLevelDefined = true;
			break;
		    case EV_PIN_STATE:
			break;
		    case EV_MSD_OBJ:
		    case EV_PAT_SETUP:
			// Not expecting MSD/PatSetup objects as CTest Exit object
			break;
		    default:
			TestExitMcl.SetNeedsEval ();
			break;
		}
	    }
	}
	// After connecting the each section's MCL, now connect the global exit object MCL
        for (int index = 0; index < size; index++) {
	    BaseSymbol *temp = (*array)[index].dref();
	    if (temp != NULL) {
		switch (temp -> GetType ()) {
		    case EV_LEVELS:
			((Levels *)temp)->GetMcl().AddParent(TestExitMcl);
			break;
		    case EV_PIN_STATE:
			((EVO_PinState *)temp)->GetMcl().AddParent(TestExitMcl);
			break;
		    case EV_MSD_OBJ:
		    case EV_PAT_SETUP:
			// Not expecting MSD/PatSetup objects as CTest Exit object
			break;
		    default:
			TestExitMcl.SetNeedsEval ();
			break;
		}
	    }
	}
    }
    else if (otype == EVT_MASK) {
	// Not expecting any Mask objects for CTest
    }
}

//------------------------------------------------------------------------------

boolean EVO_CTest::
PutSetupObject__vtl (evt_object_type otype, const char *name, ev_type type, int where)
{
    tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);

    boolean valid_type = TRUE;
    switch (otype) {
	case EVT_ON_ENTRY:
	    {
	        if ((type == EV_MSD_OBJ) || (type == EV_PAT_SETUP) || (type == EV_SYNC_REFERENCE)) {
		    valid_type = FALSE;
		    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT2", 0, __FILE__, __LINE__,
				      "Entry", EV_NS (name), EV_NS(ev_GetTypeStr (type)), EV_NS (GetDisplayName ()));
		}
	    }
	    break;
	case EVT_ON_EXIT:
	    {
	        if ((type == EV_MSD_OBJ) || (type == EV_PAT_SETUP) || (type == EV_SYNC_REFERENCE)) {
		    valid_type = FALSE;
		    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT2", 0, __FILE__, __LINE__,
				      "Exit", EV_NS (name), EV_NS(ev_GetTypeStr (type)), EV_NS (GetDisplayName ()));
		}
	    }
	    break;
	case EVT_MASK:
	    valid_type = FALSE;
	    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT2", 0, __FILE__, __LINE__,
			      "Mask", EV_NS (name), EV_NS(ev_GetTypeStr (type)), EV_NS (GetDisplayName ()));
	    break;
    }
    boolean return_value = FALSE;
    if (valid_type == TRUE) {
	// Call the actual base class method
	return_value = EVO_Test::PutSetupObject__vtl (otype, name, type, where);
	if (return_value == TRUE) {
	    UpdateMCLs (otype);
	}
    }
    return (return_value);
}

//------------------------------------------------------------------------------

boolean EVO_CTest::
PutSetupObject__vtl (evt_object_type otype, BaseSymbol *object, int where)
{
    tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);
    if (object == NULL) {
	return FALSE;
    }
    boolean valid_type = TRUE;
    ev_type type = object -> GetType ();
    switch (otype) {
	case EVT_ON_ENTRY:
	    {
	        if ((type == EV_MSD_OBJ) || (type == EV_PAT_SETUP) || (type == EV_SYNC_REFERENCE)) {
		    valid_type = FALSE;
		    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT2", 0, __FILE__, __LINE__,
				      "Entry", EV_NS (object -> GetName ()), EV_NS(ev_GetTypeStr (type)), EV_NS (GetDisplayName ()));
		}
	    }
	    break;
	case EVT_ON_EXIT:
	    {
	        if ((type == EV_MSD_OBJ) || (type == EV_PAT_SETUP) || (type == EV_SYNC_REFERENCE)) {
		    valid_type = FALSE;
		    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT2", 0, __FILE__, __LINE__,
				      "Exit", EV_NS (object -> GetName ()), EV_NS(ev_GetTypeStr (type)), EV_NS (GetDisplayName ()));
		}
	    }
	    break;
	case EVT_MASK:
	    valid_type = FALSE;
	    tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "TESTTOOL_INVALID_SETUP_OBJECT2", 0, __FILE__, __LINE__,
			      "Mask", EV_NS (object -> GetName ()), EV_NS(ev_GetTypeStr (type)), EV_NS (GetDisplayName ()));
	    break;
    }
    boolean return_value = FALSE;
    if (valid_type == TRUE) {
	// Call the actual base class method
	return_value = EVO_Test::PutSetupObject__vtl (otype, object, where);
	if (return_value == TRUE) {
	    UpdateMCLs (otype);
	}
    }
    return (return_value);
}

//------------------------------------------------------------------------------

boolean EVO_CTest::
DelSetupObject__vtl (evt_object_type otype, int which)
{
    boolean return_value = EVO_Test::DelSetupObject__vtl (otype, which);
    if (return_value == TRUE) {
	UpdateMCLs (otype);
    }
    return (return_value);
}

//------------------------------------------------------------------------------

void EVO_CTest::
ConfigActualBase (EVs_BasePeriodModes mode, bool force_resolve)
{
    char buff[32768];
    switch(mode) {
    case EVs_PrimaryPerMode: {
	/* Walk the timingSupport class and for each ZipperRow that has a valid PP assignment,
	   add a reference to that period expression. */
	int n_pers = 0;
        std::vector<const Expr*> pers;
	
	int num_rows = timingSupport.GetNumDigitalRows ();
	for (int row_index = 0; row_index < num_rows; row_index++) {
	    CTestDigitalRow *ZipRow = timingSupport.GetDigitalRow (row_index);
	    if ((ZipRow != NULL) && (ZipRow->GetPrimaryPeriod() == TRUE)) {
		if (ZipRow->GetPeriodExpr() != NULL) {
		    pers.push_back(ZipRow->GetPeriodExpr());
		}
	    }
	}

	int numRows = timingSupport.GetNumSyncRefRows();
	for (int idx = 0; idx < numRows; ++idx) {
	    CTestSyncRefRow *syncRow = timingSupport.GetSyncRefRow(idx);
	    if (syncRow && syncRow->GetPrimaryPeriod()) {
                const Expr *per = syncRow->GetA0Period();
                if (per)
	            pers.push_back(per);
            }
	}
	
	Expr *act_ee = ObtainActualBasePerExpr();
	if (act_ee != NULL) {
	    if (pers.size() > 0) {
		sprintf(buff, "MasterClock%s%s", EV_LPAR, EV_NS(pers[0]->GetName(0,TRUE)));
		for (int ii = 1; ii < pers.size(); ii++) {
		    strcat(buff, ",");
		    strcat(buff, EV_NS(pers[ii]->GetName(0,TRUE)));
		}
		strcat(buff, EV_RPAR);
		act_ee->Change(buff);
		TR_DEBUG2(TEST_SUPPORT, BIT_6, 0, "%s : PrimaryPeriod : %s", EV_NS(GetDisplayName()), buff);
	    }
	    else {
		act_ee->Change("MasterClock(0s)");
		TR_DEBUG1(TEST_SUPPORT, BIT_6, 0, "%s : PrimaryPeriod : 0s", EV_NS(GetDisplayName()));
	    }
	}
    }
    break;
    case EVs_PeriodAddrMode: {
	if ((BasePeriodMode != mode) || (force_resolve)) {
	    Expr *act_ee = ObtainActualBasePerExpr();
	    if (act_ee != NULL)
		act_ee->Change("MasterClock(0s)");
	    TR_DEBUG1(TEST_SUPPORT, BIT_6, 0, "%s : PeriodAdder", EV_NS(GetDisplayName()));
	}
    }
    break;
    default:
    case EVs_AutoConfigMode: {
	if ((BasePeriodMode != mode) || (force_resolve)) {
	    /* walk the Zipper rows, get each period, and build a big expression. */
	    vector<const Expr *> pers;

	    int num_rows = timingSupport.GetNumDigitalRows ();
	    for (int row_index = 0; row_index < num_rows; row_index++) {
		CTestDigitalRow *ZipRow = timingSupport.GetDigitalRow (row_index);
		if (ZipRow != NULL) {
		    if (ZipRow->GetPeriodExpr() != NULL) {
			pers.push_back(ZipRow->GetPeriodExpr());
		    }
		}
	    }

            int numRows = timingSupport.GetNumSyncRefRows();
            for (int idx = 0; idx < numRows; ++idx) {
                CTestSyncRefRow *syncRow = timingSupport.GetSyncRefRow(idx);
                if (syncRow) {
                    const Expr *expr = syncRow->GetUserValue();
                    const char *str  = (expr ? expr->GetString() : 0);
                    if (str && *str) {
                        const Expr *per = syncRow->GetA0Period();
                        if (per)
                            pers.push_back(per);
                    }
                }
            }
	    
	    Expr *act_ee = ObtainActualBasePerExpr();
	    if (act_ee != NULL) {
		if (pers.size() > 0) {
		    sprintf(buff, "MasterClock%s%s", EV_LPAR, EV_NS(pers[0]->GetName(0,TRUE)));
		    for (int ii = 1; ii < pers.size(); ii++) {
			strcat(buff, ",");
			strcat(buff, EV_NS(pers[ii]->GetName(0,TRUE)));
		    }
		    strcat(buff, EV_RPAR);
		    act_ee->Change(buff);
		    TR_DEBUG2(TEST_SUPPORT, BIT_6, 0, "%s : AutoBasePeriod : %s", EV_NS(GetDisplayName()), buff);
		}
		else {
		    act_ee->Change("MasterClock(0s)");
		    TR_DEBUG1(TEST_SUPPORT, BIT_6, 0, "%s : AutoBasePeriod : 0s", EV_NS(GetDisplayName()));
		}
	    }
	}
    }
    break;
    }
    BasePeriodMode = mode;
}

//------------------------------------------------------------------------------

void EVO_CTest::
ForceReconfig ()
{
    // Mark the current Test object's SegmentOutOfDate
    // This will force the first use of SetTestSegmentContext () reconfigure the Segments for all its sections/tests.
    SetTestStatus (EVT_SegmentOutofDate);
    // Also mark the PinsFlag dirty, so as it does revalidation of exclusive Sections pins
    SetPinsFlagDirty ();
}

//------------------------------------------------------------------------------

boolean EVO_CTest::
EnableTestSegmentContext__vtl ()
{
    boolean return_value = TRUE;
#if PHASE_EXEC_LIB
    TR_DEBUG1(TEST_SUPPORT, BIT_4, FALSE, "EnableTestSegmentContext()__vtl called on %s", GetDisplayName ());
    EVO_Test *test = activeTest.dref();
    if (test != NULL) {
	return_value = activeTest -> EnableTestSegmentContext__vtl();
    }
    else {
	// Enable the Section Segment Context (SEGCXT) for current test object in TPA.
	UTL_SegmentContextEvent (UTL_ENABLE_DOMAIN_SEGMENT_CXT_EVENT, GetSectionDomainId ());
	UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_ENABLE_CONTEXT_EVENT, GetProgramSectionId ());
    }
#endif
    return (return_value);
}

//------------------------------------------------------------------------------


#if PHASE_EXEC_LIB

bool EVO_CTest::
IsTriggerValid (evST_trigger_t trig_type, boolean display_error, const char *forced_resource_name) const
{
    // No code for Unison
    return (true);
}


#endif // of PHASE_EXEC_LIB

//------------------------------------------------------------------------------
