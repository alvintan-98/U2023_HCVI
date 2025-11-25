////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      EVCT_ExecuteTable.cxx
// Created:     Friday February 3, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              2/3/06         Split this class into own file (was in EVO_CTest.cxx)
//
////////////////////////////////////////////////////////////////////////////////

#include <EVO_CTest.hxx>
#include <UTL_UTest.h>

//------------------------------------------------------------------------------
//
//               class EVCT_ExecuteEntry 
//
//------------------------------------------------------------------------------
EVCT_ExecuteEntry::EVCT_ExecuteEntry(const EVO_CTest *parent,
                                     EVO_SharedFlowNode &testGrp,
                                     int sIndex, int tIndex, 
                                     int blkIndex, const char *blkName, int phase)
  : parentPtr(parent),
    testPtr(testGrp),
    sectionIndex(sIndex),
    testIndex(tIndex),
    blockIndex(blkIndex),
    blockName(blkName, BASE_SHARED_SHMINFO),
    phaseNum(phase), 
    waitTime(-1),
    duration(-1),
    elapsedTime(-1),
    statusFlag(NO_STATUS),
    nextEntry(),
    prevEntry()
{
  // it doesn't make sense to do this here because the table has to be complete for
  // this to work properly - so resync (among others) needs to call
  // ReinitializeStatusFlags on the table when it is finished
  //  InitStatusFlag();
}


EVCT_ExecuteEntry::EVCT_ExecuteEntry(const EVO_CTest *parent,
                                     const EVCT_ExecuteEntry &entry,
                                     const FlowNodeMap *nodeMap)
  : parentPtr(parent),
    testPtr(entry.testPtr),
    sectionIndex(entry.sectionIndex),
    testIndex(entry.testIndex),
    blockIndex(entry.blockIndex),
    blockName(entry.blockName, BASE_SHARED_SHMINFO),
    phaseNum(entry.phaseNum), 
    waitTime(entry.waitTime),
    duration(entry.duration),
    elapsedTime(entry.elapsedTime),
    statusFlag(entry.statusFlag),
    nextEntry(),
    prevEntry()
{
  // This is called by the EVCT_ExecuteTable copy ctor which is called when a
  // concurrent test is cloned
  //
  // Note: we cannot copy the prev/next pointers because that would point to the
  // wrong execute entries. The EVCT_ExecuteTable copy ctor has to recreate the links
  // after it has made its own copies of the entries

  // replace the test group if doing subflow cloning
  if (nodeMap) {
    FlowNodeMap::const_iterator itr = nodeMap->find(testPtr.dref());
    if (itr != nodeMap->end())
      testPtr = itr->second;
  }
}

EVCT_ExecuteEntry::EVCT_ExecuteEntry(const EVO_CTest *parent, EVO_SharedFlowNode &testGrp,
                                     const EVCT_ExecuteEntry &entry)
  : parentPtr(parent),
    testPtr(testGrp),
    sectionIndex(entry.sectionIndex),
    testIndex(entry.testIndex),
    blockIndex(entry.blockIndex),
    blockName(entry.blockName, BASE_SHARED_SHMINFO),
    phaseNum(entry.phaseNum), 
    waitTime(entry.waitTime),
    duration(entry.duration),
    elapsedTime(entry.elapsedTime),
    statusFlag(NO_STATUS),
    nextEntry(),
    prevEntry()
{
  // This is called by EVCT_ExecuteTable::ReinsertEntry, which is called when one of
  // the tests contained in the CTest is overlayed
  //
  // Again Note: we cannot copy the prev/next pointers because that would point to the
  // wrong execute entries. EVCT_ExecuteTable::ReinsertEntry takes care of fixing 
  // these links
  //
  // Also, unlike the copy ctor, we cannot copy the status flag from the entry
  // being copied, because in this case the internals of the test might have changed.
  //
  // it doesn't make sense to do this here because the table has to be complete for
  // this to work properly - so resync (among others) needs to call
  // ReinitializeStatsFlags on the table when it is finished - so overlay also needs
  // to call ReinitializeStatusFlags on the table when it is finished
  //  InitStatusFlag();
}


void EVCT_ExecuteEntry::InitStatusFlag()
{
  // Our parent CTest pointer and our test pointer should never be null
  // If either of them are, then just return.
  // Also, might as well just return if the block index is -1 (block does not exist)
  // as that is a out-of-sync and we will come back through here for this entry if
  // that is later resolved.
  if (parentPtr.IsNull()  ||  testPtr.IsNull()  ||  blockIndex < 0) return;

  // use an unsigned so that I can start with 0 and or in the bits and then
  // cast the result and assign it to the enum
  unsigned tempFlag = 0;

  EVO_SharedFlowNode *testGrp = testPtr.dref();

  // If the phase number is 0 or 1, then this is the first entry of the block.
  // If it is the last phase, i.e. equal to numPhases, it is the last entry in the block.
  // Since all phases for a given block are always in the table, I don't need to look
  // at the other entries in the table to determine this status.
  EVO_Test *test = GetTest();
  int numPhases = (test ? test->NumPhases(blockIndex) : 0);
  if (phaseNum == 0  ||  phaseNum == 1)
    tempFlag |= FIRST_IN_BLOCK;
  if (phaseNum == numPhases)
    tempFlag |= LAST_IN_BLOCK;
  
  // walk backwards until I find another entry in the same section
  EVCT_ExecuteEntry *prevInSection = GetPrevious();
  while (prevInSection != NULL  &&  prevInSection->sectionIndex != sectionIndex)
    prevInSection = prevInSection->GetPrevious();

  if (prevInSection == NULL)
    // this is the first entry in this section, so it must also be first in test
    tempFlag |= FIRST_IN_SECTION | FIRST_IN_TEST;
  else if (prevInSection->GetTestGroupShared() != testGrp)
    // first in test because the previous entry in this section is a different test
    tempFlag |= FIRST_IN_TEST;
  
  // walk forwards until I find another entry in the same section
  EVCT_ExecuteEntry *nextInSection = GetNext();
  while (nextInSection != NULL  &&  nextInSection->sectionIndex != sectionIndex)
    nextInSection = nextInSection->GetNext();
  
  if (nextInSection == NULL)
    // this is the last entry in this section, so it must also be last in test
    tempFlag |= LAST_IN_SECTION | LAST_IN_TEST;
  else if (nextInSection->GetTestGroupShared() != testGrp)
    // last in test because the next entry in this section is a different test
    tempFlag |= LAST_IN_TEST;

  statusFlag = (EntryStatus)tempFlag;
}


const char* EVCT_ExecuteEntry::GetName() const
{
  static EV_String nameStr;
  
  EVO_SharedFlowNode *testGrp = testPtr.dref();
  if (testGrp) {

    // Removed code that retrieved name from test and checked for consistency.
    // If the block is good, then the name we have stored is correct because we keep
    // it updated for name changes (the test notifies us of these). If the block is
    // not good, then we definitely want the name we have stored, because that is
    // what we need to save.
    const char *myName = blockName.dref();

    // myName should never be NULL
    // But if it is, we don't need an error -- just return the test name by itself
    // this is wrong but is good enough to provide a visual that something is wrong
    nameStr.sprintf("%s.%s", testGrp->GetName(), (myName == NULL) ? "" : myName);

  }
  else {
    // test is NULL -- this isn't suppose to happen either
    // but again I don't want an error for this - just return an empty string
    // getSafeString will do that for us    
  }

  return nameStr.getSafeString();
}


void EVCT_ExecuteEntry::UpdateBlockName()
{
  if (blockIndex >= 0) {
    const char* blkName = GetTest()->GetTitle(blockIndex);
    blockName.strcpy(blkName, BASE_SHARED_SHMINFO);
  }
}

EVO_FlowNode *EVCT_ExecuteEntry::GetTestGroup() const
{
  return (!testPtr.IsNull() ? testPtr->GetFirstFlowNode() : 0);
}

EVO_Test *EVCT_ExecuteEntry::GetTest() const
{
  return (EVO_Test *)(!testPtr.IsNull() ? testPtr->GetExecuteObj() : 0);
}


void EVCT_ExecuteEntry::
ResetMetricsTimes ()
{
    waitTime = -1;
    duration = -1;
    elapsedTime = -1;
}


void EVCT_ExecuteEntry::DebugDump(FILE *file, int indent) const
{
  fprintf(file, "%s%s, phase %d [sIdx = %d, tIdx = %d, bIndx = %d, stat = 0x%08x]\n",
          Indent(indent), GetName(), GetPhaseNumber(), GetSectionIndex(),
          GetTestIndex(), GetBlockIndex(), GetStatusFlag());
}



//------------------------------------------------------------------------------
//
//               class EVCT_ExecuteEntryTable
//
//------------------------------------------------------------------------------
EVCT_ExecuteTable::EVCT_ExecuteTable(const EVO_CTest *parent)
  : EVCT_ExecuteEntryArray(BASE_SHARED_SHMINFO),
    parentPtr(parent),
    numEntries(0),
    serialHead()
{
}

EVCT_ExecuteTable::EVCT_ExecuteTable(const EVO_CTest *parent,
                                     const EVCT_ExecuteTable &table,
                                     const FlowNodeMap *nodeMap)
  : EVCT_ExecuteEntryArray(BASE_SHARED_SHMINFO, 1, table.numEntries),
    parentPtr(parent),
    numEntries(table.numEntries),
    serialHead()
{
  for (int i = 0; i < numEntries; i++) {
    EVCT_ExecuteEntry *otherEntry = table[i].dref();
    (*this)[i] = new(BASE_SHARED_SHMINFO) EVCT_ExecuteEntry(parent, *otherEntry, nodeMap);
  }
  CreateSerialLinks();
}


EVCT_ExecuteTable::~EVCT_ExecuteTable()
{
  EmptyTheTable();
}


const EVCT_ExecuteEntry* EVCT_ExecuteTable::GetEntry(int which) const
{
  return (ValidEntry(which) ? (*this)[which].dref() : NULL);
}

EVCT_ExecuteEntry* EVCT_ExecuteTable::GetEntry(int which)
{
  return (ValidEntry(which) ? (*this)[which].dref() : NULL);
}


void EVCT_ExecuteTable::AddEntry(EVCT_ExecuteEntry *entry)
{
  // This is called at load time and can result in tests/blocks being ordered in a
  // way that we would not have allowed the user to do from the tool.  We decided to
  // let them do it but call it out-of-sync -- CheckForNeedsResync handles this.
  (*this)[numEntries++] = entry;
}


void EVCT_ExecuteTable::ReinsertEntry(EVO_SharedFlowNode *newTestGrp,
                                      EVCT_ExecuteEntry *oldEntry,
                                      int atIndex)
{
  if (newTestGrp == NULL  ||  oldEntry == NULL) return;

  // this is called to reinsert entries during test overlay
  // if anything is inconsistent with the current version of the test, then the
  // conflict checkers will find this so just put the entry back

  EVCT_ExecuteEntry *newEntry =
    new(BASE_SHARED_SHMINFO) EVCT_ExecuteEntry(parentPtr.dref(), *newTestGrp, *oldEntry);

  Skootch(atIndex);
  (*this)[atIndex] = newEntry;
  numEntries++;

  // there is no way to use the old prev/next serial links to set the new ones and
  // even if there was the entries pointed to might not even exist now
  // so just have to do them from scratch - this could be streamlined to do this only
  // once after all the entries are reinserted, but for now this will do
  CreateSerialLinks();
}


int EVCT_ExecuteTable::FindTestFirstEntry(EVO_Test *test, int block) const
{
  // walk forward from the beginning of the table looking for the tests's first entry
  // for the given block -- passing in a negative block number means find the first
  // entry for the test regardless of which block it is
  int firstEntry = -1;
  for (int i = 0; i < numEntries  &&  firstEntry == -1; i++) {
    EVCT_ExecuteEntry *entry = (*this)[i].dref();
    if (entry->GetTest() == test  &&
        (block < 0  ||  entry->GetBlockIndex() == block))
      firstEntry = i;
  }
  
  return firstEntry;
}


int EVCT_ExecuteTable::FindTestLastEntry(EVO_Test *test, int block) const
{
  // walk backward from the end of the table looking for the last entry for the test
  // for the given block -- passing in a negative block number means find the last
  // entry for the test regardless of which block it is
  int lastEntry = -1;
  for (int j = numEntries - 1; j >= 0  &&  lastEntry == -1; j--) {
    EVCT_ExecuteEntry *entry = (*this)[j].dref();
    if (entry->GetTest() == test  &&
        (block < 0  ||  entry->GetBlockIndex() == block))
      lastEntry = j;
  }
  
  return lastEntry;
}


bool EVCT_ExecuteTable::IsTestInSync(EVO_Test *test, EV_String& errorString) const
{
  if (test == NULL) return false;
  
  // Find the first entry for this test.
  int firstEntryIndex = FindTestFirstEntry(test, -1);
  EVCT_ExecuteEntry *firstEntry = NULL;
  
  int sectionIndex = -1;
  int testIndex = -1;
  if (firstEntryIndex >= 0) {
    firstEntry = (*this)[firstEntryIndex].dref();
    sectionIndex = firstEntry->GetSectionIndex();
    testIndex = firstEntry->GetTestIndex();
  }
  else {
    // the test is not in the table -- assume that we are only being passed in tests
    // that are in our sections, so that's out of sync
    errorString.concatSprintf("TestGroup %s does not have any entries in the "
                              "ExecutionTable.\nIt has probably been added to the "
                              "ConcurrentTestGroup since it was last resynced.\n", 
                              test->GetDisplayName());
    return false;
  }
  
  bool inSync = true;

  // walk backward in the table from the first entry and make sure there are no
  // entries for tests that are after this one in the same section
  for (int i = firstEntryIndex - 1; i >= 0  &&  inSync; i--) {
    EVCT_ExecuteEntry *entry = (*this)[i].dref();
    if (entry->GetSectionIndex() == sectionIndex && entry->GetTestIndex() > testIndex) {
      
      EVO_Test *testAtEntry = entry->GetTest();
      errorString.concatSprintf("TestGroup %s is after TestGroup %s in Section %s,\n"
                                "but it has an entry in the ExectionTable\n"
                                "that is before the first entry for TestGroup %s.\n"
                                "The TestGroups in that Section of the ConcurrentTestGroup\n"
                                "have probably been reordered since it was last resynced.\n",
                                testAtEntry->GetDisplayName(), test->GetDisplayName(), 
                                parentPtr->GetSectionName(sectionIndex),
                                test->GetDisplayName());
      inSync = false;
    }
  }

  // walk forward in the table from the first entry and make sure 1) there are no
  // entries for tests before this one in the same section and 2) that all the blocks
  // within the test are sequential
  if (firstEntry != NULL  && inSync) {
    int prevBlkIndex = firstEntry->GetBlockIndex();
    //int prevEntryIndex = firstEntryIndex;
    for (int j = firstEntryIndex+1; j < numEntries && inSync; j++) {
      EVCT_ExecuteEntry *entry = (*this)[j].dref();
      if (entry->GetSectionIndex() == sectionIndex) {
        if (entry->GetTestIndex() == testIndex) {
          int blkIndex = entry->GetBlockIndex();
          if (blkIndex < prevBlkIndex) {
            // we are out-of-sync because this block index is less than the previous one
            errorString.concatSprintf("TestGroup %s has an entry in the ExectionTable "
                                      "for its block named %s\nthat is after the entry "
                                      "for its block named %s.\n"
                                      "But block %s is before block %s in the TestGroup.\n"
                                      "The blocks have probably been reordered since\n"
                                      "the ConcurrentTestGroup was last resynced.\n",
                                      test->GetDisplayName(), 
                                      test->GetTitle(prevBlkIndex),
                                      test->GetTitle(blkIndex),
                                      test->GetTitle(blkIndex),
                                      test->GetTitle(prevBlkIndex));
            inSync = false;
          }
          else {
            prevBlkIndex = blkIndex;
            //prevEntryIndex = j;
          }
        }
        else if (entry->GetTestIndex() < testIndex) {
          // we are out-of-sync because a test before this one in the same section is
          // out of sequence
          EVO_Test *testAtEntry = entry->GetTest();
          errorString.concatSprintf("TestGroup %s is before TestGroup %s in Section %s,\n"
                                    "but it has an entry in the ExectionTable\n"
                                    "that is after the first entry for TestGroup %s.\n"
                                    "The TestGroups in that Section of the ConcurrentTestGroup\n"
                                    "have probably been reordered since it was last resynced.\n",
                                    testAtEntry->GetDisplayName(), test->GetDisplayName(), 
                                    parentPtr->GetSectionName(sectionIndex),
                                    test->GetDisplayName());

          inSync = false;
        }
      }
    }
  }

  
  // Make sure that there is at least one entry for every block. I am not checking
  // that there is an entry for each phase of each block here because
  // CheckTestPhasesForConflict takes care of that.
  int numBlocks = test->NumBlocks();
  for (int block = 0; block < numBlocks; block++) {    
    if (FindTestFirstEntry(test, block) < 0) {
      // we only allow UTEST for now check it anyway
      if (test->GetType() == EV_UTEST) {
        errorString.concatSprintf("There are no entries for Block %s in TestGroup %s.\n"
                                  "This block was probably added since the last resync.\n",
                                  ((UTL_UTest*)test)->GetBlock(block)->GetTitle(),  
                                  test->GetDisplayName());
      }
      else
        errorString.concatSprintf("TestGroup %s has entries missing.\n",
                                  test->GetDisplayName());

      inSync = false;
    }
  }


  return inSync;
}

  
bool EVCT_ExecuteTable::CheckTestPhasesForConflict(EVO_Test *test, 
                                                   EV_String &errorStr) const
{
  if (test == NULL) return false;

  bool hasConflict = false;
  
  int numBlocks = test->NumBlocks();
  for (int block = 0; block < numBlocks; block++) {
    
    int firstEntryIndex = FindTestFirstEntry(test, block);
  
    if (firstEntryIndex >= 0) {
      EVCT_ExecuteEntry *firstEntry = (*this)[firstEntryIndex].dref();
      
      int lastEntryIndex = FindTestLastEntry(test, block);
      EVCT_ExecuteEntry *lastEntry = (*this)[lastEntryIndex].dref();

      int firstEntryPhase = firstEntry->GetPhaseNumber();
      int lastEntryPhase = lastEntry->GetPhaseNumber();

      // if there is only one phase, there should be one entry with phase equal to 0
      // otherwise, the first entry should be for phase 1, the last for phase equal to
      // numPhases, and everything in between should increment by 2
      int numPhases = test->NumPhases(block);
      if (numPhases <= 1) {
        if (lastEntryIndex != firstEntryIndex) {
          hasConflict = true;
          errorStr.concatSprintf("Block %s in TestGroup %s has only %d phases, so there "
                                 "should be only one execution entry for this. But "
                                 "it has entries at both index %d and %d.\n",
                                 firstEntry->GetBlockName(), test->GetDisplayName(), 
                                 numPhases, firstEntryIndex, lastEntryIndex);
        }
        else if (firstEntryPhase != 0) {
          hasConflict = true;
          errorStr.concatSprintf("Block %s in TestGroup %s has only %d phases, so there "
                                 "should be only one execution entry for it with "
                                 "a phase number of 0. But entry at index %d "
                                 "specifies phase number %d.\n",
                                 firstEntry->GetBlockName(), test->GetDisplayName(),
                                 numPhases, firstEntryIndex, firstEntryPhase);
        }
      }
      else if (firstEntryPhase != 1) {
        hasConflict = true;
        errorStr.concatSprintf("The first execution entry for Block %s in TestGroup %s "
                               "should have phase number 1, but it specifies phase "
                               "number %d.\n",
                               firstEntry->GetBlockName(), test->GetDisplayName(),
                               firstEntryPhase);
      }
      else if (lastEntryPhase != numPhases) {
        hasConflict = true;
        errorStr.concatSprintf("The last execution entry for Block %s in TestGroup %s "
                               "should have phase number %d, but it specifies phase "
                               "number %d.\n",
                               firstEntry->GetBlockName(), test->GetDisplayName(),
                               numPhases, lastEntryPhase);
      }
      else {
        int sectionIndex = firstEntry->GetSectionIndex();
        int testIndex = firstEntry->GetTestIndex();
        int nextPhaseNum = 3;
        for (int j = firstEntryIndex + 1; j < lastEntryIndex && !hasConflict; j++) {
          EVCT_ExecuteEntry *entry = (*this)[j].dref();
          int phaseNum = entry->GetPhaseNumber();
          if (entry->GetSectionIndex() == sectionIndex &&
              entry->GetTestIndex() == testIndex  &&
              entry->GetBlockIndex() == block) {
            if (phaseNum != nextPhaseNum) {
              hasConflict = true;
              errorStr.concatSprintf("Execute entry at index %d for Block %s in TestGroup %s, "
                                     "specifies phase number %d. Phases must be executed "
                                     "in order, this entry should be phase %d.\n",
                                     j, entry->GetBlockName(), test->GetDisplayName(),
                                     phaseNum, nextPhaseNum);
            }
            else
              nextPhaseNum += 2;
          }
        }
      }
    }
  }  

  return hasConflict;
}

bool EVCT_ExecuteTable::HasMissingBlocks() const
{
  bool missing = false;

  for (int i = 0; i < numEntries  &&  !missing; i++) {
    EVCT_ExecuteEntry *entry = (*this)[i].dref();
    if (entry->GetBlockIndex() == -1)
      missing = true;
  }
  
  return missing;
}


bool EVCT_ExecuteTable::AddTest(EVO_SharedFlowNode &testGrp, int sectionIndex, int testIndex)
{
  // In legacy, this function was only called for reconstructing the table at resync
  // time and so always added to the end of the table checking to make sure that was
  // the correct location for the given test.
  // But in Unison, when a test is added, its rows are auto-inserted to an initial
  // location so now this function can either be inserting or adding at the end.

  EVO_Test *test = (EVO_Test *)testGrp.GetExecuteObj();
  if (!test)
    return false;

  int numBlocks = test->NumBlocks();

  // if there aren't any blocks something it wrong - just return
  if (numBlocks <= 0)
    return false;
  
  // Calculate the max number of new entries and make room in the array for them
  // Note that I know that the number of phases is either 0 or odd because 
  // EVO_CTest::AddTestToSection enforces that
  int numNewEntries = 0;
  for (int block = 0; block < numBlocks; block++) {
    int numPhases = test->NumPhases(block);
    numNewEntries += numPhases == 0 ? 1 : (numPhases + 1)/2;
  }
  PreSize(numEntries + numNewEntries);
  
  // We need to find the insertion point.
  // If the test index is 0, then insert at index 0 if this is the first section, and 
  // if not then we need to find the first entry for the given section and insert
  // before that. 
  // Otherwise, walk backwards from the end of the table and find the last entry for
  // the test previous to this one in its section, and insert after that.
  int insertAtIndex = -1;
  if (numEntries == 0 || (testIndex == 0  &&  sectionIndex == 0))
    insertAtIndex = 0;
  else if (testIndex == 0) {
    // find the first entry in the section and insert before that
    for (int i = 0; i < numEntries  &&  insertAtIndex == -1; i++) {
      EVCT_ExecuteEntry *entry = GetEntry(i);
      if (entry->GetSectionIndex() == sectionIndex)
        insertAtIndex = i;
    }
    if (insertAtIndex == -1) {
      // there are no entries for this section yet, and this is not section 0
      // iterate backwards and look for the last entry in the previous section
      // there has to be a previous section because if we are here this is not section 0
      for (int i = numEntries-1; i >= 0  &&  insertAtIndex == -1; i--) {
        EVCT_ExecuteEntry *entry = GetEntry(i);
        if (entry->GetSectionIndex() == sectionIndex - 1)
          insertAtIndex = i + 1;
      }
    }
    if (insertAtIndex == -1) {
      // no entries in previous section either so put this at index 0
      // we know there are entries in one of the sections after us and putting this
      // before any of them that is consistent with resync  
      // we know there are entries in at least one of the next sections, because if
      // we are here, then are entries and there are none in the previous section
      insertAtIndex = 0;

    }
  }
  else {
    // test index is not 0, walk backwards and find the last entry for the previous
    // test in this section
    for (int i = numEntries-1; i >= 0  &&  insertAtIndex == -1; i--) {
      EVCT_ExecuteEntry *entry = GetEntry(i);
      if (entry->GetSectionIndex() == sectionIndex && 
          entry->GetTestIndex() == testIndex - 1)
        insertAtIndex = i + 1;
    }
    if (insertAtIndex == -1)
      // this can't happen except under very unusual circumstances -- we know there
      // is a previous test in this section so the only way we didn't find entries
      // for it is if they deleted all the blocks after inserting the test and then
      // resync'd -- so I am not going to auto-insert this at all
      return false;
  }

  // if insertAtIndex is equal to numEntries we are appending to the end
  // if it is less than numEntries then we are inserting and we need to do a skootch 
  if (insertAtIndex < numEntries)
    Skootch(insertAtIndex, numNewEntries);

  // finally ready to add new entries
  int execIndex = insertAtIndex;
  for (int block = 0; block < numBlocks; block++) {
      // in legacy, we only added the blocks that were enabled
      // changed in Unison so all the blocks are always added, and if some are not
      // enabled, they will simply not execute just like in non-CTest execution
      int numPhases = test->NumPhases(block);
      
      const char* blkName = test->GetTitle(block);
      if (blkName == NULL) {
        EV_String errorStr;
        errorStr.sprintf("Cannot add block number %d in test %s to the"
                         " execute table - it must have a have a name",
                         block, test->GetDisplayName());
        tr_error_handler(ERR_EVERROR, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, errorStr.getString());
        break;
      }
      
      if (numPhases == 0) {
        EVCT_ExecuteEntry *newEntry =
          new(BASE_SHARED_SHMINFO) EVCT_ExecuteEntry(parentPtr.dref(), testGrp,
                                                     sectionIndex, testIndex,
                                                     block, blkName, 0);
        (*this)[execIndex++] = newEntry;
      }
      else {
        for (int phase = 1; phase <= numPhases; phase += 2) {
          EVCT_ExecuteEntry *newEntry =
            new(BASE_SHARED_SHMINFO) EVCT_ExecuteEntry(parentPtr.dref(), testGrp,
                                                       sectionIndex, testIndex,
                                                       block, blkName, phase);
          (*this)[execIndex++] = newEntry;
        }
      }
  }
 
  // update numEntries
  numEntries += numNewEntries;

  // now increment the test index for all the tests after the new one in the same section
  for (int i = execIndex; i < numEntries; i++) {
    EVCT_ExecuteEntry *entry = GetEntry(i);
    if (entry->GetSectionIndex() == sectionIndex)
      entry->IncrTestIndex();
  }

  // set links in new nodes
  EVCT_ExecuteEntry *firstEntry = GetEntry(insertAtIndex);
  EVCT_ExecuteEntry *lastEntry = firstEntry;
  EVCT_ExecuteEntry *nextNode = NULL;
  for (int i = insertAtIndex + 1; i < insertAtIndex + numNewEntries; i++) {
    nextNode = GetEntry(i);
    lastEntry->SetNext(nextNode);
    nextNode->SetPrevious(lastEntry);
    lastEntry = nextNode;
  }

  // now insert links for the new entries into the serial linked list
  if (serialHead.IsNull()) {
    // this is the first test added
    serialHead = firstEntry;
  }
  else if (testIndex == 0  &&  sectionIndex == 0) {
    EVCT_ExecuteEntry *head = serialHead.dref();
    head->SetPrevious(lastEntry);
    lastEntry->SetNext(head);
    serialHead = firstEntry;
  }
  else {
    // get the previous test
    EVO_CTest *parent = parentPtr.dref();
    EVO_SharedFlowNode *prevTG = NULL;
    if (testIndex == 0) {
      // get last test in previous section
      prevTG = parent->GetTestGroupShared(sectionIndex - 1, 
                                    parent->GetNumTestsInSection(sectionIndex - 1) - 1);
    }
    else {
      // get previous test in this section
      prevTG = parent->GetTestGroupShared(sectionIndex, testIndex - 1);
    }
    
    // now find the last entry for previous test in the serial list
    bool foundPrevTG = false;
    EVCT_ExecuteEntry *nodeToInsertBefore = NULL;
    nextNode = serialHead.dref();
    EVCT_ExecuteEntry *lastNode = nextNode;
    for (EVCT_ExecuteEntry *nextNode = serialHead.dref(); 
         nextNode != NULL  &&  nodeToInsertBefore == NULL;
         nextNode = nextNode->GetNext()) {
      if (!foundPrevTG && nextNode->GetTestGroupShared() == prevTG)
        foundPrevTG = true;
      else if (foundPrevTG && nextNode->GetTestGroupShared() != prevTG)
        nodeToInsertBefore = nextNode;

      // keep track of this because it will be the lastNode if we iterate the entire
      // list which is the case if prevTG is the last node in the serial list
      lastNode = nextNode;
    }
    
    if (foundPrevTG && nodeToInsertBefore == NULL) {
      // this is the case when prevTG is the last node in the serial list
      lastNode->SetNext(firstEntry);
      firstEntry->SetPrevious(lastNode);
    }
    // if we didn't find it then something is broken but not sure what to do about it
    else if (nodeToInsertBefore != NULL) {
      EVCT_ExecuteEntry *nodeToInsertAfter = nodeToInsertBefore->GetPrevious();
      nodeToInsertAfter->SetNext(firstEntry);
      firstEntry->SetPrevious(nodeToInsertAfter);

      lastEntry->SetNext(nodeToInsertBefore);
      nodeToInsertBefore->SetPrevious(lastEntry);
    }
  }

  return true;
}


EVCT_ExecuteEntry* EVCT_ExecuteTable::RemoveEntry(int entryIndex,
                                                  bool deleteEntry,
                                                  bool squeeze)
{
  EVCT_ExecuteEntry *entry = NULL;

  if (entryIndex >= 0  &&  entryIndex < numEntries) {
    entry = (*this)[entryIndex].dref();

    if (squeeze) {
      Squeeze(entryIndex);
      numEntries--;
      
      // Assume that if squeeze is true, then this is only being called for one
      // entry, so we should recompute the statusFlags now. When multiple entries
      // are being removed, the statusFlags are recomputed after all are removed
      // (see RemoveEntries below).
      // Note that the only call I can find that passes in true, is the one from the
      // other version of RemoveEntry below, and I don't think that is being called.
      ReinitializeStatusFlags();
    }
    else
      (*this)[entryIndex].SetNull();

    // fix the serial execution linked list
    if (serialHead.dref() == entry)
      serialHead = entry->GetNext();
    if (entry->GetNext() != NULL)
      entry->GetNext()->SetPrevious(entry->GetPrevious());
    if (entry->GetPrevious() != NULL)
      entry->GetPrevious()->SetNext(entry->GetNext());

    if (deleteEntry) {
      delete entry;
      entry = NULL;
    }
  }
  
  return entry;
}


void EVCT_ExecuteTable::RemoveEntries(const VIntArray &indices,
                                      int numEntriesToRemove,
                                      bool deleteEntries)
{
  // I think this is called with the indices in ascending order, but it doesn't need
  // to be - so track it just in case - need to use this to recompute the
  // statusFlags below.
  int smallestIndex = 0;
  
  int numEntriesRemoved = 0;
  for (int i = 0; i < numEntriesToRemove; i++) {
    int entryIndex = indices[i];
    if (entryIndex > 0 && entryIndex < smallestIndex)
      smallestIndex = entryIndex;
    
    EVCT_ExecuteEntry* entry = RemoveEntry(entryIndex, false, false);
    if (entry != NULL) {
      numEntriesRemoved++;
      if (deleteEntries)
        delete entry;
    }
  }
  numEntries -= numEntriesRemoved;
  Compress();

  // recompute the statusFlag for all entries 
  ReinitializeStatusFlags();
}

 
int EVCT_ExecuteTable::RemoveEntriesForTest(int sectionIndex, int testIndex)
{
  // Iterate the execute entries, find all entries for this test and add them
  // to the entriesToRemove (we remove them after the iteration is complete), and
  // decrement the test indices for all the tests after this one in this section.
  // If test index is -1, then remove all the entries for the section and decrement
  // the section index for all the ones after this
  VIntArray entriesToRemove(-1, 1, numEntries);
  int numEntriesToRemove = 0;
  for (int execIndex = 0; execIndex < numEntries; execIndex++) {
    EVCT_ExecuteEntry *entry = GetEntry(execIndex);
    if (testIndex == -1) {
      if (entry->GetSectionIndex() == sectionIndex)
        // keep track of all the indices that need to be removed
        entriesToRemove[numEntriesToRemove++] = execIndex;
      else if (entry->GetSectionIndex() > sectionIndex)
        entry->DecrSectionIndex();
    }
    else {
      if (entry->GetSectionIndex() == sectionIndex) {
        if (entry->GetTestIndex() == testIndex)
          // keep track of all the indices that need to be removed
          entriesToRemove[numEntriesToRemove++] = execIndex;
        else if (entry->GetTestIndex() > testIndex)
          entry->DecrTestIndex();
      }
    }
    
  }

  if (numEntriesToRemove > 0)
    RemoveEntries(entriesToRemove, numEntriesToRemove, true);

  return numEntriesToRemove;
}


void EVCT_ExecuteTable::ReinitializeStatusFlags()
{
  for (int i = 0; i < numEntries; i++)
    (*this)[i].dref()->InitStatusFlag();
}


void EVCT_ExecuteTable::EmptyTheTable()
{
  for (int i = 0; i < numEntries; i++) {
    delete (*this)[i].dref();
    (*this)[i].SetNull();
  }
  numEntries = 0;
  serialHead.SetNull();
}


int EVCT_ExecuteTable::FindNextSection(int afterSection) const
{
  // find the first entry whose section index is greater than the given section
  int currentSection = -1;
  int execIndex = -1;
  for (int i = 0; i < numEntries  &&  execIndex == -1; i++) {
    EVCT_ExecuteEntry *entry = (*this)[i].dref();
    int thisSection = entry->GetSectionIndex();
    if (entry->GetSectionIndex() > afterSection) {
      currentSection = thisSection;
      execIndex = i;
    }
  }

  // now make sure that section is really the next one
  if (execIndex >= 0) {
    for (int i = execIndex + 1; i < numEntries; i++) {
      EVCT_ExecuteEntry *entry = (*this)[i].dref();
      int thisSection = entry->GetSectionIndex();
      if (thisSection > afterSection  &&  thisSection < currentSection) {
        currentSection = thisSection;
        execIndex = i;
      }
    }
  }

  return execIndex;
}


void EVCT_ExecuteTable::CreateSerialLinks()
{
  // I expect this to be called at load time after the table entries are all added
  // so there should not be any links yet - but if there are then go ahead and clear
  // them first (this will also allow me to verify this in my ART test)
  EVCT_ExecuteEntry *next = serialHead.dref();
  while (next) {
    EVCT_ExecuteEntry *entry = next;
    next = entry->GetNext();
    entry->ResetNext();
  }
  serialHead.SetNull();

  if (numEntries == 0) return;

  // find the entries for each section in turn
  // Note that there is the rule that the first entry has to be the first test in the
  // first section, but that is a runtime constraint, so I cannot count on that.
  bool firstSection = true;
  EVCT_ExecuteEntry *prevEntry = NULL;
  int execIndex = FindNextSection(-1);
  
  while (execIndex >= 0) {
    
    EVCT_ExecuteEntry *firstEntryInSection = (*this)[execIndex].dref();
    int sectionIndex = firstEntryInSection->GetSectionIndex();

    // if this is the first section then initialize the head of the list
    // otherwise we need to link the last test in the previous section
    // to the first test in this section
    if (firstSection) {
      serialHead = firstEntryInSection;
      firstSection = false;
    }
    else {
      prevEntry->SetNext(firstEntryInSection);
      firstEntryInSection->SetPrevious(prevEntry);
    }

    prevEntry = firstEntryInSection;

    // now link all the tests in that section
    // Note that I am assuming that all the entries for a given section are already
    // in their proper order since that is one of the rules for ordering the table 
    for (int i = execIndex + 1; i < numEntries; i++) {
      EVCT_ExecuteEntry *entry = (*this)[i].dref();
      int thisSection = entry->GetSectionIndex();
      if (thisSection == sectionIndex) {
        prevEntry->SetNext(entry);
        entry->SetPrevious(prevEntry);
        prevEntry = entry;
      }
    }

    execIndex = FindNextSection(sectionIndex);
  }
}


bool EVCT_ExecuteTable::IsMovableAfter(int startIndex, int numRows,
                                       int afterIndex, bool issueError, 
                                       EV_String *returnedErrStr) const
{
  // start index must be within our indices 
  if (startIndex < 0  ||  startIndex >= numEntries)
    return false;

  // can't move more rows than we have
  if ((startIndex + numRows) > numEntries)
    return false;

  // afterIndex must be within our indices 
  if (afterIndex < 0  ||  afterIndex >= numEntries)
    return false;

  // where we are moving them after cannot be in the range of rows being moved
  // and it also cannot be the row before the ones being moved (the latter is a noop)
  if (afterIndex >= (startIndex - 1)  &&  afterIndex <= (startIndex + numRows - 1))
    return false;

  // this is the range of rows being crossed 
  int topRowCrossed = 0;
  int bottomRowCrossed = 0;
  if (afterIndex > startIndex) {      // moving rows down
    topRowCrossed = startIndex + numRows;
    bottomRowCrossed = afterIndex;
  }
  else {                              // moving rows up
    topRowCrossed = afterIndex + 1;
    bottomRowCrossed = startIndex - 1;
  }
    
  // the entries being moved are not allowed to cross over any other tests in the
  // same section, i.e. test order within a section cannot be changed via this move
  for (int i = startIndex; i < (startIndex + numRows); i++) {
    EVCT_ExecuteEntry *entryMoving = (*this)[i].dref();
    int sectionMoving = entryMoving->GetSectionIndex();
    
    for (int j = topRowCrossed; j <= bottomRowCrossed; j++) {
      EVCT_ExecuteEntry *entryCrossing = (*this)[j].dref();
      if (entryCrossing->GetSectionIndex() == sectionMoving) {
        if (issueError) {
          EV_String errorMsg;
          // Note that in general we don't want to put an index in the exec table error
          // messages because since the row numbers are not displayed we decided it was
          // not really helpful and could be confusing. Made an exception in this case
          // because 1) they have just made the move and should know what rows we are
          // referring to, and 2) I don't have anything else I can refer to.
          errorMsg.sprintf("Attempt to move rows %d - %d after row %d is invalid: "
                           "Rows may not be moved across tests in the same section.",
                           startIndex+1, startIndex + numRows, afterIndex+1);
          tr_error_handler(ERR_ADVISORY, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                           __FILE__, __LINE__, errorMsg.getString());

          if (returnedErrStr != NULL)
            *returnedErrStr = errorMsg;
        }
        return false;
      }
    }
  }
  
  return true;
}


bool EVCT_ExecuteTable::MoveRowsAfter(int startIndex, int numRows,
                                      int afterIndex, bool issueError)
{
  if (!IsMovableAfter(startIndex, numRows, afterIndex, issueError, NULL))
    return false;

  // cache the pointers for the rows being moved
  EVCT_ExecuteEntryArray temp(BASE_SHMINFO, 1, numRows);
  for (int i = 0, j = startIndex;  i < numRows;  i++, j++)
    temp[i] = (*this)[j];

  Squeeze(startIndex, numRows);

  int newAfter = afterIndex;
  if (afterIndex > startIndex)
    newAfter = afterIndex - numRows;
  
  Skootch(newAfter + 1, numRows);

  for (int i = 0, j = newAfter + 1;  i < numRows;  i++, j++)
    (*this)[j] = temp[i];

  return true;
}


bool EVCT_ExecuteTable::IsMovableBefore(int startIndex, int numRows,
                                        int beforeIndex, bool issueError, 
                                        EV_String *returnedErrStr) const
{
  // start index must be within our indices 
  if (startIndex < 0  ||  startIndex >= numEntries)
    return false;

  // can't move more rows than we have
  if ((startIndex + numRows) > numEntries)
    return false;

  // beforeIndex must be within our indices 
  if (beforeIndex < 0  ||  beforeIndex >= numEntries)
    return false;
  
  // where we are moving them before cannot be in the range of rows being moved
  // and it can also not be the row after the ones being moved (the latter is a noop)
  if (beforeIndex >= startIndex  &&  beforeIndex <= (startIndex + numRows))
    return false;

  // this is the range of rows being crossed 
  int topRowCrossed = 0;
  int bottomRowCrossed = 0;
  if (beforeIndex > startIndex) {       // moving rows down
    topRowCrossed = startIndex + numRows;
    bottomRowCrossed = beforeIndex - 1;
  }
  else {                                // moving rows up
    topRowCrossed = beforeIndex;
    bottomRowCrossed = startIndex - 1;
  }
    
  // the entries being moved are not allowed to cross over any other tests in the
  // same section, i.e. test order within a section cannot be changed via this move
  for (int i = startIndex; i < (startIndex + numRows); i++) {
    EVCT_ExecuteEntry *entryMoving = (*this)[i].dref();
    int sectionMoving = entryMoving->GetSectionIndex();
    
    for (int j = topRowCrossed; j <= bottomRowCrossed; j++) {
      EVCT_ExecuteEntry *entryCrossing = (*this)[j].dref();
      if (entryCrossing->GetSectionIndex() == sectionMoving) {
        if (issueError) {
          EV_String errorMsg;
          // Note that in general we don't want to put an index in the exec table error
          // messages because since the row numbers are not displayed we decided it was
          // not really helpful and could be confusing. Made an exception in this case
          // because 1) they have just made the move and should know what rows we are
          // referring to, and 2) I don't have anything else I can refer to.
          errorMsg.sprintf("Attempt to move rows %d - %d before row %d is invalid: "
                           "Rows may not be moved across tests in the same section.",
                           startIndex+1, startIndex + numRows, beforeIndex+1);
          tr_error_handler(ERR_ADVISORY, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                           __FILE__, __LINE__, errorMsg.getString());

          if (returnedErrStr != NULL)
            *returnedErrStr = errorMsg;
        }
        return false;
      }
    }
  }

  return true;
}


bool EVCT_ExecuteTable::MoveRowsBefore(int startIndex, int numRows,
                                       int beforeIndex, bool issueError)
{
  if (!IsMovableBefore(startIndex, numRows, beforeIndex, issueError, NULL))
    return false;

  // cache the pointers for the rows being moved
  EVCT_ExecuteEntryArray temp(BASE_SHMINFO, 1, numRows);
  for (int i = 0, j = startIndex;  i < numRows;  i++, j++)
    temp[i] = (*this)[j];

  Squeeze(startIndex, numRows);

  int newBefore = beforeIndex;
  if (beforeIndex > startIndex)
    newBefore = beforeIndex - numRows;
  
  Skootch(newBefore, numRows);

  for (int i = 0, j = newBefore;  i < numRows;  i++, j++)
    (*this)[j] = temp[i];

  return true;
}




void EVCT_ExecuteTable::DebugDump(FILE *file, int indent, const char*) const
{
  fprintf(file, "\n%sThere are %d entries in the execute table:\n", Indent(indent),
          NumEntries());
  for (int execIndex = 0; execIndex < NumEntries(); execIndex++) {
    const EVCT_ExecuteEntry *entry = GetEntry(execIndex);
    entry->DebugDump(file, indent+1);
  }
}

// ---------------------------------------------------------------------------

bool EVCT_ExecuteTable::CheckExecuteEntryForAutoSort () const
{
    // the entries should not have cross over across all the same sections.
    int currentSectionIndex = -2;
    for (int i = 0; i < numEntries; i++) {
	const EVCT_ExecuteEntry *entry = (*this)[i].dref();
	if (entry != NULL) {
	    int entrySectionIndex = entry->GetSectionIndex();
	    if (currentSectionIndex > entrySectionIndex) {
		// Found entry which has larger SectionIndex as compared to earlier one
		return false;
	    }
	    else {
		currentSectionIndex = entrySectionIndex;
	    }
	}
    }
    return true;
}

// ---------------------------------------------------------------------------

enum EVCT_Sort_State {
    NonWaiting,
    Waiting,
    Done
};

class ConcurrentTestSortInfo {
    EVO_CTest *ParentCTestPtr;
    EVCT_ExecuteTable *EntryTablePtr;
    int NumSections;
    int SectionCurrentRowIndex[ev_MaxSegment];
    EVCT_Sort_State SectionState[ev_MaxSegment];
    VIntArray SortedEntryIndexArray;

    ConcurrentTestSortInfo (const ConcurrentTestSortInfo&);		// Not implemented
    ConcurrentTestSortInfo &operator= (const ConcurrentTestSortInfo&);	// Not implemented
public:
    ConcurrentTestSortInfo (EVCT_ExecuteTable *entry_table_ptr, EVO_CTest *parentPtr);
    ~ConcurrentTestSortInfo ();
    int GetNumSections () const {
	return NumSections;
    }
    void SetSectionState (int section_index, EVCT_Sort_State state) {
	SectionState[section_index] = state;
    }
    EVCT_Sort_State GetSectionState (int section_index) const {
	return (SectionState[section_index]);
    }
    void SetSectionCurrentRow (int section_index, int row_index) {
	SectionCurrentRowIndex[section_index] = row_index;
    }
    int GetSectionCurrentRow (int section_index) const {
	return (SectionCurrentRowIndex[section_index]);
    }
    void IncSectionCurrentRow (int section_index) {
	SectionCurrentRowIndex[section_index]++;
    }
    bool IsSectionDone (int section_index) const {
	return ((SectionState[section_index] == Done) ? true : false);
    }
    double GetSectionNextWaitTime (int section_index) const {
	if (!IsSectionDone (section_index)) {
	    int current_section_row = GetSectionCurrentRow (section_index);
	    const EVCT_ExecuteEntry *Entry = EntryTablePtr -> GetEntry (current_section_row);
	    if (Entry != NULL) {
		return (Entry -> GetWaitTime ());
	    }
	}
	return (TR_NO_FLOAT);
    }
    void CopytoSortedRows (int unsorted_index, int sorted_index);
    void Sort ();
};

ConcurrentTestSortInfo::
ConcurrentTestSortInfo (EVCT_ExecuteTable *entry_table_ptr, EVO_CTest *parentPtr) :
    ParentCTestPtr (parentPtr),
    EntryTablePtr (entry_table_ptr),
    NumSections (0),
    SortedEntryIndexArray (-1)
{
    if ((EntryTablePtr != NULL) && (ParentCTestPtr != NULL)) {
	// Before sorting, set the LastEntrySetupTime with EntrySetupTime for 1st entry
	ParentCTestPtr -> SetLastElapsedTime (ParentCTestPtr -> GetEntrySetupTime ());
	for (int section_index = 0; section_index < ev_MaxSegment; section_index++) {
	    SectionCurrentRowIndex[section_index] = -1;
	    SectionState[section_index] = Done;
	}
	int num_entries = EntryTablePtr -> NumEntries ();
	SortedEntryIndexArray.PreSize (num_entries);
	for (int entry_index = 0; entry_index < num_entries; entry_index++) {
	    SortedEntryIndexArray[entry_index] = entry_index;
	    EVCT_ExecuteEntry *Entry = EntryTablePtr -> GetEntry (entry_index);
	    if (Entry != NULL) {
		int entry_section_index = Entry -> GetSectionIndex ();
		if (entry_section_index >= NumSections) {
		    NumSections = entry_section_index + 1;
		}
		if (IsSectionDone (entry_section_index)) {	// Initial value is Done
		    SetSectionCurrentRow (entry_section_index, entry_index);
		    SetSectionState (entry_section_index, NonWaiting);
		}
		double currentElapsedTime = ParentCTestPtr -> GetLastElapsedTime () + Entry -> GetWaitTime () + Entry -> GetDuration ();
		Entry -> SetElapsedTime (currentElapsedTime);
		ParentCTestPtr -> SetLastElapsedTime (currentElapsedTime);
	    }
	}
    }
}

ConcurrentTestSortInfo::
~ConcurrentTestSortInfo ()
{
    // At present nothing to do
}

void ConcurrentTestSortInfo::
CopytoSortedRows (int unsorted_index, int sorted_index)
{
    SortedEntryIndexArray[sorted_index] = unsorted_index;
    EVCT_ExecuteEntry *currentSortedEntry = EntryTablePtr -> GetEntry (unsorted_index);
    if (currentSortedEntry != NULL) {
	// Step 1. Update the ElapsedTime for the currentSortedEntry
	double currentElapsedTime = ParentCTestPtr -> GetLastElapsedTime () + currentSortedEntry -> GetWaitTime () + currentSortedEntry -> GetDuration ();
	currentSortedEntry -> SetElapsedTime (currentElapsedTime);
	ParentCTestPtr -> SetLastElapsedTime (currentElapsedTime);
	int currentSortedEntrySectionIndex = currentSortedEntry -> GetSectionIndex ();
	// Step 2. Reduce the wait time from all the other sections by the amount
	//         spend (WaitTime + DurationTime)
	for (int section_index = 0; section_index < NumSections; section_index++) {
	    if (currentSortedEntrySectionIndex != section_index) {
		if (GetSectionState (section_index) == Waiting) {
		    int section_current_index = GetSectionCurrentRow (section_index);
		    EVCT_ExecuteEntry *waitingEntry = EntryTablePtr -> GetEntry (section_current_index);
		    if (waitingEntry != NULL) {
			double new_wait_time = waitingEntry -> GetWaitTime () - (currentSortedEntry -> GetWaitTime () + currentSortedEntry -> GetDuration ());
			if (new_wait_time < 0) {
			    new_wait_time = 0;
			}
			waitingEntry -> SetWaitTime (new_wait_time);
		    }
		}
	    }
	}
	// Step 3. Update the current row for currentSortedEntry section
	IncSectionCurrentRow (currentSortedEntrySectionIndex);
	// Step 4. Update the status of toEntry section
	int currentSortedEntrySectionNextIndex = GetSectionCurrentRow (currentSortedEntrySectionIndex);
	const EVCT_ExecuteEntry *nextEntry = EntryTablePtr -> GetEntry (currentSortedEntrySectionNextIndex);
	if ((nextEntry == NULL) || (nextEntry -> GetSectionIndex () != currentSortedEntrySectionIndex)) {
	    SetSectionState (currentSortedEntrySectionIndex, Done);
	}
	else {
	    if (nextEntry -> GetPhaseNumber () != 0) {
		SetSectionState (currentSortedEntrySectionIndex, Waiting);
	    }
	    else {
		SetSectionState (currentSortedEntrySectionIndex, NonWaiting);
	    }
	}
    }
}

void ConcurrentTestSortInfo::
Sort ()
{
    // Before sorting, set the LastEntrySetupTime with EntrySetupTime for 1st entry
    ParentCTestPtr -> SetLastElapsedTime (ParentCTestPtr -> GetEntrySetupTime ());
    int sorted_index = 0;
    int largest_section_start_index = 0;	// Always start with first section
    CopytoSortedRows (largest_section_start_index, sorted_index++);
    bool done = false;
    while (!done) {
	done = true;
	// Find the next row to be added (Smallest of Wait + Duration for WAITING test/phases and Duration only for NON-WAITING test/phases)
	double smallest_section_wait_time = TR_NO_FLOAT;
	int smallest_section_index = 0;
	for (int section_index = 0; section_index < NumSections; section_index++) {
	    double section_wait_time = GetSectionNextWaitTime (section_index);
	    if (section_wait_time < smallest_section_wait_time) {
		smallest_section_wait_time = section_wait_time;
		smallest_section_index = section_index;
		done = false;
	    }
	}
	if (!done) {
	    int next_from_index = GetSectionCurrentRow (smallest_section_index);
	    CopytoSortedRows (next_from_index, sorted_index++);
	}
    }
    // Update the TotalCTestTime in parent CTest object
    ParentCTestPtr -> SetTotalCTestTime (ParentCTestPtr -> GetLastElapsedTime () + ParentCTestPtr -> GetExitSetupTime ());
    // Resort the ExecuteTable based on SortedEntryIndexArray
    EVCT_ExecuteEntryArray temp (BASE_SHMINFO, 1, sorted_index);
    int num_entries = EntryTablePtr -> NumEntries ();
    temp.PreSize (num_entries);
    for (int entry_index = 0; entry_index < num_entries; entry_index++) {
	temp[entry_index] = EntryTablePtr -> GetEntry (entry_index);
    }
    for (int sort_index = 0; sort_index < sorted_index; sort_index++) {
	int new_sorted_index = SortedEntryIndexArray[sort_index];
	(*EntryTablePtr)[sort_index] = temp[new_sorted_index];
    }
}

// ---------------------------------------------------------------------------

void EVCT_ExecuteTable::AutomaticSort (EVO_CTest *parent)
{
    ConcurrentTestSortInfo SortInfo (this, parent);
    SortInfo.Sort ();
}

// ---------------------------------------------------------------------------

void EVCT_ExecuteTable::ResetMetricsTimes ()
{
    for (int i = 0; i < numEntries; i++) {
	EVCT_ExecuteEntry *entry = (*this)[i].dref();
	if (entry != NULL) {
	    entry -> ResetMetricsTimes ();
	}
    }
}




//------------------------------------------------------------------------------
//
//                  class EVCT_ExecTableIterator
//
//------------------------------------------------------------------------------

EVCT_ExecTableIterator::
EVCT_ExecTableIterator(const EVCT_ExecuteTable *table, int num_sections, bool serial_mode):
    exec_entry_table(table),
    current_index(-1),
    current_entry(NULL),
    OrigActiveSites (EV_CURTP->GetActiveSites()),
    PerSectionActiveSites (sizeof(ev_SiteInfo), 1, (serial_mode ? 1 : num_sections)),
    PerSectionCumulativeTestBlockResult (sizeof(ev_multi_int32), 1, (serial_mode ? 1 :num_sections)),
    PerSectionLastTest (sizeof(EVO_Test*), 1, (serial_mode ? 1 : num_sections)),
    PerSectionTestExecSites (sizeof(ev_SiteInfo), 1, (serial_mode ? 1 : num_sections)),
    SerialMode(serial_mode)
{
    int num_secs = SerialMode ? 1 : num_sections;
    for (int sec_idx = 0; sec_idx < num_secs; sec_idx++) {
	(*(ev_SiteInfo *)&PerSectionActiveSites[sec_idx]) = OrigActiveSites;
	(*(ev_multi_int32 *)&PerSectionCumulativeTestBlockResult[sec_idx]) = UTL::TM_NOTEST;
	(*(EVO_Test **) &PerSectionLastTest[sec_idx]) = NULL;
	(*(ev_SiteInfo *)&PerSectionTestExecSites[sec_idx]) = OrigActiveSites;
    }
    
}

EVCT_ExecTableIterator::
~EVCT_ExecTableIterator()
{
}

void EVCT_ExecTableIterator::
Start()
{
    if (SerialMode) {
	current_entry = exec_entry_table->serialHead.dref();
    }
    else {
	current_index = 0;
	current_entry = exec_entry_table->GetEntry(current_index);
    }
}

void EVCT_ExecTableIterator::
Next()
{
    if (SerialMode) {
	if (current_entry != NULL)
	    current_entry = current_entry->GetNext(); 
    }
    else {
	++current_index;
	current_entry = exec_entry_table->GetEntry(current_index);
    }
}

bool EVCT_ExecTableIterator::
Done() const
{
    if (SerialMode) {
	return (current_entry == NULL);
    }
    else {
	return (current_index >= exec_entry_table->NumEntries()) ? true : false;
    }
}

const EVCT_ExecuteEntry* EVCT_ExecTableIterator::
CurrentEntry() const
{
    return current_entry;
}

int EVCT_ExecTableIterator::
GetSectionIndex() const
{
    if (SerialMode)
	return 0;
    else 
	return current_entry->GetSectionIndex();
}

// returns ActiveSites for the current entry/section.
ev_SiteInfo& EVCT_ExecTableIterator::
GetActiveSites() 
{
    const int sec_idx = GetSectionIndex();
    return *(ev_SiteInfo *) &PerSectionActiveSites[sec_idx];
}

void EVCT_ExecTableIterator::
SetTestExecSites(ev_SiteInfo& exec_sites) 
{
    const int sec_idx = GetSectionIndex();
    (*(ev_SiteInfo *) &PerSectionTestExecSites[sec_idx]) = exec_sites;
}

// returns TestExecSites for the current entry/section.
ev_SiteInfo& EVCT_ExecTableIterator::
GetTestExecSites() 
{
    const int sec_idx = GetSectionIndex();
    return *(ev_SiteInfo *) &PerSectionTestExecSites[sec_idx];
}

ev_multi_int32& EVCT_ExecTableIterator::
GetCumulativeTestBlockResult() 
{
    const int sec_idx = GetSectionIndex();
    return *(ev_multi_int32 *) &PerSectionCumulativeTestBlockResult[sec_idx];
}

// Cache the test object for previous entry of current section.
void EVCT_ExecTableIterator::
SetLastTest(EVO_Test *test)
{
    const int sec_idx = GetSectionIndex();
    (*(EVO_Test **) &PerSectionLastTest[sec_idx]) = test;
}

// Returns the test object in previous entry for current section.
EVO_Test* EVCT_ExecTableIterator::
GetLastTest()
{
    const int sec_idx = GetSectionIndex();
    return *(EVO_Test **) &PerSectionLastTest[sec_idx];
}

// ---------------------------------------------------------------------------

// current_index is cached as part of CCTest TriggerManagement object, when
// a trigger is allocated for a given test. This is used later for displaying
// error message when resource conflicts are found.
int EVCT_ExecTableIterator::
GetCurrentEntryIndex() const
{
    int return_index = -1;
    if (SerialMode) {
	// Under SerialMode, current_index is not updated, hence locate the current_entry
	// and return that index position.
	if (current_entry != NULL) {
	    const int num_exec_entries = exec_entry_table -> NumEntries ();
	    for (int idx = 0; idx < num_exec_entries; idx++) {
		const EVCT_ExecuteEntry* entry = exec_entry_table -> GetEntry (idx);
		if ((entry != NULL) && (entry == current_entry)) {
		    return_index = idx;
		    break;
		}
	    }
	}
    }
    else {
	return_index = current_index;
    }
    return (return_index);
}

// ---------------------------------------------------------------------------
// Returns true, if its last phase of the current block.
bool EVCT_ExecTableIterator::
IsBlockLastPhase () const
{
  return current_entry->IsStatusFlagSet(EVCT_ExecuteEntry::LAST_IN_BLOCK);
}

// ---------------------------------------------------------------------------
