////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      EVCT_Status.cxx
// Created:     Friday February 3, 2006
//
// Description: This file contains the EVCT_Status class used by the EVO_CTest
//              object. It also contains some of the EVO_CTest related to status and
//              state variable updates.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              2/3/06         Initial implementation
//
////////////////////////////////////////////////////////////////////////////////


#include <EVO_CTest.hxx>


//------------------------------------------------------------------------------
//
//                  class EVCT_Status
//
const char* EVCT_Status::GetStateString(State s)
{
  switch (s) {
    default:
    case READY_TO_EXECUTE:  return "Ready To Execute";
    case GOOD:              return "Good";
    case PINS_CONFLICT:     return "Pins Conflict";
    case SPEC_CONFLICT:     return "Spec Conflict";
    case OUT_OF_SYNC:       return "Out of Sync";
    case ATTR_CONFLICT:     return "Attribute Conflict";
  }
}

const EVCT_Status::FlagState EVCT_Status::NEEDS_RESYNC = EVCT_Status::HAS_ERROR;

const char* EVCT_Status::GetFlagString(FlagState flag, bool isSyncFlag)
{
  switch (flag) {
  default:
  case NO_ERROR: return "NO ERROR";
  case DIRTY:    return "DIRTY";
  case HAS_ERROR:
    if (isSyncFlag)
      return "NEEDS RESYNC";
    else
      return "HAS ERROR";
  }
}



void EVCT_Status::SetPinsFlag(FlagState val)
{
  pinsFlag = val;
  SetStateFromFlag(pinsFlag, PINS_CONFLICT);
}

void EVCT_Status::SetSpecFlag(FlagState val)
{
  specFlag = val;
  SetStateFromFlag(specFlag, SPEC_CONFLICT);
}

void EVCT_Status::SetSyncFlag(FlagState val)
{
  syncFlag = val;
  SetStateFromFlag(syncFlag, OUT_OF_SYNC);
}

void EVCT_Status::SetAttrFlag(FlagState val)
{
  attrFlag = val;
  SetStateFromFlag(attrFlag, ATTR_CONFLICT);
}

bool EVCT_Status::HasNoConflicts() const
{
  bool noConflicts = ((GetPinsFlag() == NO_ERROR) && (GetAttrFlag() == NO_ERROR) && (GetSpecFlag() == NO_ERROR));

  return noConflicts;
}

void EVCT_Status::SetAllFlagsDirty(bool alsoSync)
{
  SetPinsFlag(DIRTY);
  SetSpecFlag(DIRTY);
  SetAttrFlag(DIRTY);

  if (alsoSync)
    SetSyncFlag(DIRTY);
}


EVCT_Status::FlagState
EVCT_Status::TranslateBitsToFlag(unsigned flag) const
{
  FlagState val = NO_ERROR;

  if (flag == DIRTY)
    val = DIRTY;
  else if (flag == HAS_ERROR)
    val = HAS_ERROR;

  return val;
}

void EVCT_Status::SetStateFromFlag(unsigned flag, State errorState)
{
  // all flag transitions to HAS_ERROR set the state to that error
  // all flag transitions to DIRTY set the state to READY_TO_EXECUTE
  // all flag transitions to NO_ERROR will check to see if we are now GOOD
  if (flag == HAS_ERROR)
    state = errorState;
  else if (flag == DIRTY)
    state = READY_TO_EXECUTE;
  else if (flag == NO_ERROR) {
    if (HasNoConflicts() && !NeedsResync())
      // if all the flags are now in the NO_ERROR state (including OUT_OF_SYNC)
      // then we transition to GOOD
      state = GOOD;
    else if (HasNoConflicts())
      // if there are no conflicts then we must need resync
      state = OUT_OF_SYNC;
    else {
      // there are conflicts -- we might be out of sync too, but I think a conflict
      // should take precedence over that
      //
      // I don't like this very much - it means if we add states/flags, this has to be
      // updated instead of just working seamlessly - but I don't have a good
      // solution
      //
      // I have ordered these somewhat intentionally -- spec is first because other
      // than OUT_OF_SYNC, it is the only other static check, all the
      // others are runtime checks and their order is arbitrary
      //
      if (GetSpecFlag() == HAS_ERROR)
        state = SPEC_CONFLICT;
      else if (GetPinsFlag() == HAS_ERROR)
        state = PINS_CONFLICT;
      else if (GetAttrFlag() == HAS_ERROR)
        state = ATTR_CONFLICT;
      else {
        // if we have no hard conflicts, but if we have any dirty flags then set our
        // state as ReadyToExecute
        if (GetSpecFlag() == DIRTY  ||  GetPinsFlag() == DIRTY  ||  GetAttrFlag() == DIRTY)
          state = READY_TO_EXECUTE;
      }
    }
  }
}


void EVCT_Status::DebugDump(FILE *file, unsigned int indent) const
{
  fprintf(file, "%sStatus flags: \n", BaseSharedObject::Indent(indent));
  fprintf(file, "%spins = %s, spec = %s, %sattr = %s, sync = %s\n",
          BaseSharedObject::Indent(indent+1),
          GetFlagString(TranslateBitsToFlag(pinsFlag)),
          GetFlagString(TranslateBitsToFlag(specFlag)),
          BaseSharedObject::Indent(indent+1),
          GetFlagString(TranslateBitsToFlag(attrFlag)),
          GetFlagString(TranslateBitsToFlag(syncFlag)));   //SPR 161389 
  fprintf(file, "%sOverall State is %s\n", BaseSharedObject::Indent(indent),
          GetStateString(state));
}



////////////////////////////////////////////////////////////////////////////////
//
//   Function EVO_CTest::HasConflicts
//
////////////////////////////////////////////////////////////////////////////////
bool EVO_CTest::CheckForAllConflicts(bool issueError)
{
  // Run all the conflict checkers -- these will run their checks if their state is
  // dirty and reset their dirty state if good, or set their conflict if bad.
  // When the last dirty flag is cleared the state will go to GOOD so long as we are
  // not OUT_OF_SYNC.
  //
  // Note it is important to run the non-runtime checkers first because it check for
  // out-of-sync which take precedence over the others
  bool nrtc = CheckForNonRuntimeConflicts(issueError);
  bool rtc = CheckForRuntimeConflicts(issueError);

  return (nrtc || rtc);
}


bool EVO_CTest::CheckForNonRuntimeConflicts(bool issueError)
{
  // This should be run whenever the sync flag is dirty so that we detect out of sync
  // conditions - do it first so that the other conflicts take precedence in the
  // state.
  bool rc = CheckForNeedsResync(issueError);

  bool mc = CheckForSpecConflict(issueError);

  return (rc || mc);
}


bool EVO_CTest::CheckForRuntimeConflicts(bool issueError)
{
  bool ac = CheckForAttrConflict();
  bool pc = CheckForPinsConflict();

  return (ac || pc);

}


////////////////////////////////////////////////////////////////////////////////
//
//   Classes EVCT_MaskEntry, EVCT_SpecEntry, and EVCT_SpecTracker
//
//   These are helper classes used only by the EVO_CTest::CheckForSpecConflict function
//   which is farther below in this file.  See comment in that function to understand
//   what their purpose is.
//
////////////////////////////////////////////////////////////////////////////////

class EVCT_MaskEntry {
public:
  EVCT_MaskEntry(const EVO_Mask *m, const EVO_Test *t) : mask(m), test(t) {}

  ~EVCT_MaskEntry() { }

  const EVO_Mask *GetMask() const { return mask; }
  const EVO_Test *GetTest() const { return test; }
  
private:
  const EVO_Mask *mask;
  const EVO_Test *test;  // test which contains this mask
};


class EVCT_CategoryEntry {
public:
  EVCT_CategoryEntry(int cNum, const EVO_SharedFlowNode *t) : catNum(cNum), testGroup(t) {}
  ~EVCT_CategoryEntry() {}

  int GetCategoryNumber() const { return catNum; }
  const EVO_SharedFlowNode* GetTestGroup() const { return testGroup; }

private:
  int catNum;
  const EVO_SharedFlowNode *testGroup;  // TestGroup which contains this category
};


class EVCT_SpecEntry {
public:
  EVCT_SpecEntry(const EVO_Spec *s, EVCT_MaskEntry *entry);
  EVCT_SpecEntry(const EVO_Spec *s, EVCT_CategoryEntry *entry);

  // the destructor doesn't have to clean up the maskEntries because PointerKeeper
  // will do that for me
  ~EVCT_SpecEntry() {}
  
  const EVO_Spec *GetSpec() const { return spec; }
  int GetNumMaskEntries() const { return maskEntries.get_last() + 1; }
  const EVCT_MaskEntry* GetMaskEntry(int which) const;
  void AddMaskEntry(EVCT_MaskEntry *entry) { maskEntries.add_pointer_address(entry); }

  int GetNumCategoryEntries() const { return catEntries.get_last() + 1; }
  const EVCT_CategoryEntry* GetCategoryEntry(int which) const;
  void AddCategoryEntry(EVCT_CategoryEntry *entry) { catEntries.add_pointer_address(entry); }
  
  // This is cleared at the beginning of EVCT_SpecTracker::HasConflict and set for
  // the specs it finds conflicts in. Since the specs are stored per-section they can 
  // appear more than once, and this is needed so we only issue the error message
  // once per spec.
  void SetHasMaskConflict(bool conflict) { hasMaskConflict = conflict; }
  bool HasMaskConflict() { return hasMaskConflict; }
  void SetHasCategoryConflict(bool conflict) { hasCategoryConflict = conflict; }
  bool HasCategoryConflict() { return hasCategoryConflict; }

private:
  const EVO_Spec *spec;
  PointerKeeper<EVCT_MaskEntry> maskEntries;
  PointerKeeper<EVCT_CategoryEntry> catEntries;

  bool hasMaskConflict;
  bool hasCategoryConflict;
};


EVCT_SpecEntry::EVCT_SpecEntry(const EVO_Spec *s, EVCT_MaskEntry *entry)
  : spec(s), hasMaskConflict(false), hasCategoryConflict(false)
{
  maskEntries.add_pointer_address(entry);
}


EVCT_SpecEntry::EVCT_SpecEntry(const EVO_Spec *s, EVCT_CategoryEntry *entry)
  : spec(s), hasMaskConflict(false), hasCategoryConflict(false)
{
  catEntries.add_pointer_address(entry);
}


const EVCT_MaskEntry* EVCT_SpecEntry::GetMaskEntry(int which) const
{
  if (which < 0  ||  which > GetNumMaskEntries())
    return NULL;

  return maskEntries[which];
}


const EVCT_CategoryEntry* EVCT_SpecEntry::GetCategoryEntry(int which) const
{
  if (which < 0  ||  which > GetNumCategoryEntries())
    return NULL;

  return catEntries[which];
}


class EVCT_SpecEntryList {
public:
  EVCT_SpecEntryList() {}
  ~EVCT_SpecEntryList() {}

  void PutMask(const EVO_Mask *mask, const EVO_Test *test);
  void PutCategories(EVO_SharedFlowNode *testGroup);

  int GetNumEntries() const { return specEntries.get_last() + 1; }
  EVCT_SpecEntry* GetSpecEntry(int which);

  void ClearConflicts();

private:
  PointerKeeper<EVCT_SpecEntry> specEntries;
};

void EVCT_SpecEntryList::PutMask(const EVO_Mask *mask, const EVO_Test *test)
{
  if (mask == NULL || test == NULL) return;
  
  // Get list of specs that this mask pertains to
  int numSpecs = mask->NumberOfSpecs();
  for (int i = 0; i < numSpecs; i++) {
    // see if this spec is in the list already
    const EVO_Spec *spec = mask->GetSpec(i);
    int specIndex = -1;
    int lastEntry = specEntries.get_last();    
    for (int j = 0; j <= lastEntry  &&  specIndex == -1; j++) {
      EVCT_SpecEntry *entry = specEntries[j];
      if (entry->GetSpec() == spec)
        specIndex = j;
    }

    // add entry for this mask
    EVCT_MaskEntry *maskEntry = new EVCT_MaskEntry(mask, test);
    if (specIndex == -1)
      // no entries yet for this spec, so just add this one
      specEntries.add_pointer_address(new EVCT_SpecEntry(spec, maskEntry));
    else
      specEntries[specIndex]->AddMaskEntry(maskEntry);
  }
}

void EVCT_SpecEntryList::PutCategories(EVO_SharedFlowNode *testGroup)
{
  if (testGroup == NULL) return;

  ev_SpecPairArray &specPairArray = testGroup->GetSpecCatArray();
  int numSpecs = specPairArray.GetNumPairs();
  for (int i = 0; i < numSpecs; i++) {
    EVO_Spec *spec = specPairArray.GetSpec(i);
    int catNum = specPairArray.GetCatNum(i);
    if (spec == NULL) continue;
    int specIndex = -1;
    int lastEntry = specEntries.get_last();    
    for (int j = 0; j <= lastEntry  &&  specIndex == -1; j++) {
      EVCT_SpecEntry *entry = specEntries[j];
      if (entry->GetSpec() == spec)
        specIndex = j;
    }

    // add entry for this category
    EVCT_CategoryEntry *catEntry = new EVCT_CategoryEntry(catNum, testGroup);
    if (specIndex == -1)
      // no entries yet for this spec, so just add this one
      specEntries.add_pointer_address(new EVCT_SpecEntry(spec, catEntry));
    else
      specEntries[specIndex]->AddCategoryEntry(catEntry);
  }
}


EVCT_SpecEntry* EVCT_SpecEntryList::GetSpecEntry(int which)
{
  if (which < 0  ||  which > GetNumEntries())
    return NULL;

  return specEntries[which];
}


void EVCT_SpecEntryList::ClearConflicts()
{
  int numEntries = GetNumEntries();    
  for (int j = 0; j < numEntries; j++) {
    specEntries[j]->SetHasMaskConflict(false);
    specEntries[j]->SetHasCategoryConflict(false);
  }
}


class EVCT_SpecTracker {
public:
  EVCT_SpecTracker(int numSections);
  
  // the destructor doesn't have to clean up the specEntries because PointerKeeper
  // will do that for me
  ~EVCT_SpecTracker() {}
  
  void PutMask(const EVO_Mask *mask, const EVO_Test *test, int section);
  void PutCategories(EVO_SharedFlowNode *testGroup, int section);
  bool HasConflict(EV_String& errorString);
  
private:
  PointerKeeper<EVCT_SpecEntryList> specEntriesPerSection;
};


EVCT_SpecTracker::EVCT_SpecTracker(int numSections)
{
  for (int section = 0; section < numSections; section++)
    specEntriesPerSection.add_pointer_address(new EVCT_SpecEntryList);
}


void EVCT_SpecTracker::PutMask(const EVO_Mask *mask, const EVO_Test *test, int section)
{
  int lastEntry = specEntriesPerSection.get_last();
  if (section < 0  ||  section > lastEntry) return;
  
  specEntriesPerSection[section]->PutMask(mask, test);
}


void EVCT_SpecTracker::PutCategories(EVO_SharedFlowNode *testGroup, int section)
{
  int lastEntry = specEntriesPerSection.get_last();
  if (section < 0  ||  section > lastEntry) return;
  
  specEntriesPerSection[section]->PutCategories(testGroup);
}


bool EVCT_SpecTracker::HasConflict(EV_String& errorString)
{
  bool hasConflict = false;
  
  EV_String myErrorString;

  // First, iterate through all the entries and clear the has conflict flag
  int numSections = specEntriesPerSection.get_last() + 1;
  for (int section = 0; section < numSections; section++)
    specEntriesPerSection[section]->ClearConflicts();

  // For each spec that is used in more than one section, all the masks have to be
  // the same, otherwise that's a conflict 
  // If different masks are used for a given spec and that spec is only used in one
  // section, then that is ok
  for (int sectionIndex1 = 0; sectionIndex1 < numSections; sectionIndex1++) {
    EVCT_SpecEntryList *sectionSpecs1 = specEntriesPerSection[sectionIndex1];
    int numSectionSpecs1 = sectionSpecs1->GetNumEntries();

    for (int specIndex1 = 0; specIndex1 < numSectionSpecs1; specIndex1++) {
      EVCT_SpecEntry *entry = sectionSpecs1->GetSpecEntry(specIndex1);
      if (entry->HasMaskConflict()) continue;

      const EVO_Spec *spec = entry->GetSpec();

      // if this spec is not used in any other section, then we have no conflict
      for (int sectionIndex2 = 0; sectionIndex2 < numSections; sectionIndex2++) {
        if (sectionIndex1 == sectionIndex2) continue;

        EVCT_SpecEntryList *sectionSpecs2 = specEntriesPerSection[sectionIndex2];
        int numSectionSpecs2 = sectionSpecs2->GetNumEntries();

        for (int specIndex2 = 0; specIndex2 < numSectionSpecs2; specIndex2++) {

          EVCT_SpecEntry *entry2 = sectionSpecs2->GetSpecEntry(specIndex2);
          if (spec == entry2->GetSpec()) {

            if (!entry->HasMaskConflict()  ||  !entry2->HasMaskConflict()) {
              // the spec is used in more than one section so the all the masks must be 
              // the same, otherwise we have a conflict
              int numSectionMasks = entry->GetNumMaskEntries();
              int numSectionMasks2 = entry2->GetNumMaskEntries();
              for (int mask = 0; mask < numSectionMasks; mask++) {
                for (int mask2 = 0; mask2 < numSectionMasks2; mask2++) {
                  if (entry->GetMaskEntry(mask)->GetMask() != entry2->GetMaskEntry(mask2)->GetMask()) {

                    if (!hasConflict)
                      myErrorString.concatSprintf("Spec %s is used in TestGroups across sections.\n"
                                                  "so all mask and category selections for it must be the same.\n",
                                                  spec->GetName());

                    myErrorString.concatSprintf("It is masked with %s in TestGroup %s,\n"
                                                "and is also masked with %s in TestGroup %s\n",
                                                entry->GetMaskEntry(mask)->GetMask()->GetName(),
                                                entry->GetMaskEntry(mask)->GetTest()->GetDisplayName(),
                                                entry2->GetMaskEntry(mask2)->GetMask()->GetName(),
                                                entry2->GetMaskEntry(mask2)->GetTest()->GetDisplayName());

                    // mark the entry HasConflict so we don't issue this error again in
                    // this set of interation loops
                    entry->SetHasMaskConflict(true);
                    entry2->SetHasMaskConflict(true);

                    hasConflict = true;
                  }
                }
              }
            }

            // likewise, all the categories must be the same
            if (!entry->HasCategoryConflict()  ||  !entry2->HasCategoryConflict()) {
              int numSectionCats = entry->GetNumCategoryEntries();
              int numSectionCats2 = entry2->GetNumCategoryEntries();
              for (int cat = 0; cat < numSectionCats; cat++) {
                for (int cat2 = 0; cat2 < numSectionCats2; cat2++) {
                  int catNum1 = entry->GetCategoryEntry(cat)->GetCategoryNumber();
                  int catNum2 = entry2->GetCategoryEntry(cat2)->GetCategoryNumber();
                  if (catNum1 != catNum2) {
                    if (!hasConflict)
                      myErrorString.concatSprintf("Spec %s is used in TestGroups across sections,\n"
                                                  "so all mask and category selections for it must be the same.\n",
                                                  spec->GetName());

                    // It is not possible to make a category selection in the panel for 
                    // the FlowNode for unnamed categories - so if they are not named
                    // that is some sort of bug. But I want to handle it so that the
                    // message at least gives us a clue.
                    const char *catName1 = spec->GetCategoryName(catNum1);
                    const char *catName2 = spec->GetCategoryName(catNum2);
                    myErrorString.concatSprintf("Its category selection in TestGroup %s is category ",
                                                entry->GetCategoryEntry(cat)->GetTestGroup()->GetDisplayName());
                    if (catName1 == NULL)
                      myErrorString.concatSprintf("%d,\n", catNum1);
                    else
                      myErrorString.concatSprintf("%s,\n", catName1);

                    myErrorString.concatSprintf("but its category selection in TestGroup %s is category ",
                                                entry2->GetCategoryEntry(cat2)->GetTestGroup()->GetDisplayName());
                    
                    if (catName2 == NULL)
                      myErrorString.concatSprintf("%d.\n", catNum2);
                    else
                      myErrorString.concatSprintf("%s.\n", catName2);
                    
                    entry->SetHasCategoryConflict(true);
                    entry2->SetHasCategoryConflict(true);
                    
                    hasConflict = true;
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  if (hasConflict)
    errorString.concat(myErrorString);

  return hasConflict;
}


////////////////////////////////////////////////////////////////////////////////
//
//   Function EVO_CTest::CheckForSpecConflict
//
////////////////////////////////////////////////////////////////////////////////
bool EVO_CTest::CheckForSpecConflict(bool issueError, EV_String *returnedErrStr)
{
  // If more than one TestGroup in our CTest uses the same spec, and tthose
  // TestGroups are in different sections, then both must select the same category
  // and mask it with the same mask. So we iterate the TestGroups and store the
  // information about all their spec selections. For each spec, we store a list of
  // each mask/test pair and each category/test pair. Then at the end, for the specs
  // used across sections all the masks/categories in each spec list had better be
  // the same, otherwise we found a conflict. 

  // if the spec flag is dirty, then do the check
  if (IsSpecFlagDirty() || (HasSpecConflict() && issueError)) {

    // first just build the SpecTracker
    EVCT_SpecTracker specTracker(NumSections());
    for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
      EVO_Test *test = iter.GetTest();
      int numMasks = test->GetNumOfSetupObjects(EVT_MASK);
      for (int i = 0; i < numMasks; i++) {
        BaseSymbol *bsym = test->GetSetupObject(EVT_MASK, i);
        if (bsym != NULL  && bsym->GetType() == EV_MASK) {
          specTracker.PutMask((EVO_Mask*)bsym, test, iter.GetSectionIndex());
        }
      }

      EVO_SharedFlowNode *testGroup = iter.GetTestGroupShared();
      if (testGroup != NULL)
        specTracker.PutCategories(testGroup, iter.GetSectionIndex());
    }

    // now check for conflicts
    EV_String errorString;
    const char *myName = GetDisplayName();
    errorString.sprintf("Concurrent Test, %s, has the following spec conflicts:\n",
                        myName == NULL ? "<an unnamed test>" : myName);
    if (specTracker.HasConflict(errorString)) {
      SetSpecConflict();
      if (issueError)
        tr_error_handler(ERR_ADVISORY, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, errorString.getString());

      if (returnedErrStr != NULL)
        // set this equal to the errorString (added so unit tests could get this)
        returnedErrStr->copy(errorString);
    }
    else
      ClearSpecFlag();
  }

  return (HasSpecConflict());
}




////////////////////////////////////////////////////////////////////////////////
//
//   Function EVO_CTest::CheckForNeedsResync
//
////////////////////////////////////////////////////////////////////////////////
bool EVO_CTest::CheckForNeedsResync(bool issueError, EV_String *returnedErrStr)
{
  EV_String errorString;
  errorString.sprintf("ConcurrentTestGroup \"%s\" is \"Out Of Sync\".\n",
                      GetDisplayName());

  // First make sure the execution table does not reference any blocks in the test 
  // that do not exist. Invalid block indices will make it impossible to do the
  // remaining checks.
  bool inSync = true;
  bool missingBlockReplaced = false;
  for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++) {
    EVCT_ExecuteEntry *entry = executeEntries.GetEntry(execIndex);
    EVO_Test *test = entry->GetTest();
    int blkIndex = entry->GetBlockIndex();
    const char *blkName = entry->GetBlockName();

    // I don't know what it means to find an entry with a NULL test or block name, 
    // that shouldn't happen but if it does then I guess I'll call that a conflict
    if (blkName == NULL  ||  test == NULL) {
      inSync = false;
      // Intentionally saying something vague because this is an internal error
      // Note that in general we don't want to put an index in the exec table error
      // messages because since the row numbers are not displayed we decided it was
      // not really helpfull and could be confusing. Made an exception in this case
      // because 1) this shouldn't happen, and 2) if it does I need some clue as to
      // what row has the problem.
      errorString.concatSprintf("Cannot resolve execute entry %d.\n", execIndex+1);
    }
    else if (blkIndex == -1) {
      // if the block index is -1, then either the block was deleted or it did not
      // exist at load time so go look for it and see if we can find it now
      int testBlkIndex = test->FindBlock(blkName);
      if (testBlkIndex >= 0) {
        // block is back -- sync back up with it -- note that its ordering and phase
        // numbers will be verified below if we don't have any other conflicts
        entry->SetBlockIndex(testBlkIndex);
        
        missingBlockReplaced = true;
      }
      else {
        // block still does not exist
        inSync = false;
        errorString.concatSprintf("TestGroup %s contains execution entry for phase %d\n"
                                  "of block %s, but that TestGroup has no block named %s.\n",
                                  test->GetDisplayName(), entry->GetPhaseNumber(),
                                  blkName,  blkName);
      }
    }
    else {
      // Otherwise we have a valid block index.
      // Note there use to be a check that made sure the block name matches what we
      // have but there is no way for this to happen because we keep our block indices
      // in sync with what is really there and renames are handled by updating the
      // name we have stored. The only way we can have a name that does not match is
      // to have one that does not exist, but then its index will be -1 and we took
      // care of that case above. 
    }
  }

  // if we replace any missing blocks then reinitialize the status flags in the exec
  // entries, e.g. first/last in test
  if (missingBlockReplaced)
    executeEntries.ReinitializeStatusFlags();

  // If the check above failed we have missing blocks so we don't want to do anymore.
  // If the sync flag is dirty or needs resync, then do the check.
  if (inSync  &&
      (IsSyncFlagDirty() || NeedsResync())) {
    for (EVCT_TestIterator iter(*this); !iter.Done(); ++iter) {
      EVO_Test *test = iter.GetTest();
      int numBlocks = test->NumBlocks();
      if (numBlocks <= 0) {
        errorString.concatSprintf("TestGroup %s does not contain any blocks.\n"
                                  "To clear this conflict you must either remove the "
                                  "empty TestGroup from the ConcurrentTestGroup or add "
                                  "one or more blocks to it.\n",
                                  test->GetDisplayName());
        inSync = false;
      }
      else {
        // this makes sure there are entries in the table for this test, that none of
        // them are before entries for tests after it in its section, or after tests
        // that are before it in its section, and that all its block entries are in the 
        // correct order
        bool thisTestInSync = executeEntries.IsTestInSync(test, errorString);

        // this make sure the phases for each block of each test are all there and in
        // the correct order
        bool thisTestHasPhaseConflict = false;        
        if (thisTestInSync)
          thisTestHasPhaseConflict = 
            executeEntries.CheckTestPhasesForConflict(iter.GetTest(), errorString); 

        if (!thisTestInSync  ||  thisTestHasPhaseConflict)
          inSync = false;
      }
    }
  }

  if (inSync)
    ClearSyncFlag();
  else {
    if (issueError) { // Display the error only if the user wants it 
      tr_error_handler (ERR_ADVISORY, TEST_TOOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,  errorString.getString());
    }
    SetNeedsResync();

    if (returnedErrStr != NULL)
      // set this equal to the errorString (added so unit tests could get this)
      returnedErrStr->copy(errorString);
  }

  return NeedsResync();
}



////////////////////////////////////////////////////////////////////////////////
//
//   Function EVO_CTest::TestChanged
//
////////////////////////////////////////////////////////////////////////////////

void EVO_CTest::TestChanged(EVO_Test *test, EVO_Test::WhatChanged change,
                            int changeData, const BaseSymbol *obj, int row, int type)
{
  // NOTES:
  //
  // 1. changeData is the block index whenever WhatChanged is block related
  //    That is the only changeData at this time
  //
  // 2. Test Deletion is handled by the SetAncChange__vtl function
  //
  // 3. Tool Notification is handled by DoNotify. There are two types of 
  //    messages to send to the tool: A) Drop all data/pointers/counts
  //    and redraw everything or B) Update the state widget display.
  //    
  int category = 1; // by default notification category is State Only
                    // 106407 02-16-2006 MEM

  switch (change) {
    case BLOCK_NAME:
      // if a previously deleted block was reinserted, then its index was set to -1
      // so if we have missing blocks, then set the sync flag dirty so we later make
      // sure that the block was put back in the same place
      if (executeEntries.HasMissingBlocks()) {
        SetSyncFlagDirty();
      }

      // now find the block entries in the execute table and update their names
      for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++) {
        EVCT_ExecuteEntry *entry = executeEntries.GetEntry(execIndex);
        if (entry->GetTest() == test && entry->GetBlockIndex() == changeData)
        {
            entry->UpdateBlockName();
            category = 0;// 106407 02-16-2006 MEM
        }
      }
      break;
    case BLOCK_DELETED:
    {
      bool entryFound = false;
      for (int i = 0; i < GetNumExecEntries(); i++) {
        EVCT_ExecuteEntry *entry = executeEntries.GetEntry(i);
        if (entry->GetTest() == test) {
          if (entry->GetBlockIndex() == changeData) {
            entryFound = true;
            entry->SetBlockIndex(-1);
          }
          else if (entry->GetBlockIndex() > changeData) {
            // we need to keep our indices for the other entries in sync with
            // what is really there
            entry->DecrBlockIndex();
          }
        }
      }
      if (entryFound) {
        SetNeedsResync();
        category = 1;  // state change only
      }
      break;
    }
    case BLOCK_INSERTED:
      // Increment all the indices of the blocks after this one
      for (int execIndex = 0; execIndex < GetNumExecEntries(); execIndex++) {
        EVCT_ExecuteEntry *entry = executeEntries.GetEntry(execIndex);
        if (entry->GetTest() == test && entry->GetBlockIndex() >= changeData)
        {
            entry->IncrBlockIndex();
            category = 0;// 106407 02-16-2006 MEM
        }
      }
      SetNeedsResync();
      break;
    case MASK_CHANGED: 
      SetSpecFlagDirty();
      CheckForSpecConflict(false);
      break;

    case PSETUP_CHANGED:
    {
      // This is from the test object when a PSetup object is added
      // or deleted from the entry objects. If the pins flag was already dirty, then
      // we do not want to reset it if there is no conflict because it could be dirty
      // because of pins changing instead of the PSetups
      SetPinsFlagDirty();
      SetTestStatus(EVT_SegmentOutofDate);
      SetBasePeriodParams();
      UpdateTimingRows(test, obj, changeData > 0);
      break;
    }

    case TIMING_TABLE_CHANGED:
      // Called when the test is notified by the PSetup that the
      // timing rows have been added or deleted from the PSetup.
      UpdateTimingRows(static_cast<CTestTimingSupport::TimingType>(changeData), test,
                       obj, row, static_cast<TableChangeType>(type));
      DoNotify(EV_INTERTOOL, RESOURCE_TABLE_CHANGED, changeData);
      return;

    case TIMING_ROW_CHANGED:
      // Called when the test is notified by the PSetup that the
      // timing rows of the PSetup have been changed.
      RecomputeBasePeriod();
      DoNotify(EV_INTERTOOL, RESOURCE_ROW_CHANGED, changeData);
      return;

    case ENTRY_OBJECTS_CHANGED:
      // Update the Entry MCL linkages
      UpdateMCLs(EVT_ON_ENTRY);
      break;
    case EXIT_OBJECTS_CHANGED:
      // Update the Exit MCL linkages
      UpdateMCLs(EVT_ON_EXIT);
      break;

    case BREAKPOINTS_CHANGED:
      if (EV_UTEST == test->GetType()) {
      	  UTL_BreakpointSet* bpset = test->GetTestBreakpointSet();
	  if (NULL != bpset)
	      UpdateTestBreakpointSet(*bpset);
      }
      break;

    case BLOCK_EXPR_CHANGED:
      // If any of our TestGroups failed ParamCheck then executing this CTest will
      // also set its result to PARAM_CHECK_FAIL and that will set the
      // ParamCheckStatus in this CTest's FlowNode to not allow execution until
      // something changes.  I added this status notification in
      // UUT_Block::ExprChangedValue so now tell our TestGroup FlowNode to reset our
      // ParamCheckStatus.
      EVO_FlowNode *fn = GetTestGroupFlowNode();
      if (fn != NULL)
        fn->SetParamCheckStatus(EVT_NoParamCheckFails);
      break;
  }

  // 106407 02-16-2006 MEM
  // Notify any interested tools that an TestChanged event
  // has occurred. category is what type of changed occurred.
  // currently, categories are 0 - Drop All, 1 - State Only
  DoNotify(EV_INTERTOOL, TEST_CHANGED_EVENT, category);
  
}


