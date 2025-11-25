////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      UTL_UTest.cpp
// Created:     Friday June 22, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/22/07       Initial implementation, diana_UTL_114520
//
////////////////////////////////////////////////////////////////////////////////


#include <UTL_UTest.h>
#include <GhostExec.hxx>
#include <TestProg.hxx>
#include "BaseSharedObject.hxx"
#include "pointer_typedefs.hxx"
#include "expr.hxx"
#include "UTL_MidData.h"
#include "Chrptr1dArray.hxx"
#include "EventsAPI.h"
#include "PrivacyEnum.h"


//------------------------------------------------------------------------------
UTL_UTest::UTL_UTest(const EVO_SharedFlowNode *parent)
  : EVO_Test(EV_UTEST, parent),
    blocks(BASE_SYMBOL_SHMINFO),
    execBlockIndex(EVT_EXEC_ALL_BLOCKS),
    showTagName(true),
    blocksAreLocal(true),
    execData(NULL),
    testNumberCacheIsDirty(false),
    needsToExecuteBlocks(false),
    testNumbers(BASE_SHARED_SHMINFO, -1, 1, 0),
    suppressRecreation(false)
{ 
  if (parent)
    Init__vtl(); 
}


//------------------------------------------------------------------------------
UTL_UTest::UTL_UTest(const char* name)
  : EVO_Test(name, EV_UTEST),
    blocks(BASE_SYMBOL_SHMINFO),
    execBlockIndex(EVT_EXEC_ALL_BLOCKS),
    showTagName(true),
    blocksAreLocal(true),
    execData(NULL),
    testNumberCacheIsDirty(false),
    needsToExecuteBlocks(false),
    testNumbers(BASE_SHARED_SHMINFO, -1, 1, 0),
    suppressRecreation(false)
{
  //Init();

  // if overlay tell ancestors to replace EV_NULL_SYMBOL with this one
  CheckNullReplace();
}

//------------------------------------------------------------------------------
UTL_UTest::UTL_UTest(const UTL_UTest& test, const EVO_SharedFlowNode *parent)
  : EVO_Test(test, parent),
    blocks(BASE_SYMBOL_SHMINFO, 1, test.GetNumBlocks()),
    execBlockIndex(EVT_EXEC_ALL_BLOCKS),
    showTagName(true),
    blocksAreLocal(test.blocksAreLocal),
    execData(NULL),
    testNumberCacheIsDirty(false),
    needsToExecuteBlocks(false),
    testNumbers(BASE_SHARED_SHMINFO, -1, 1, 0),
    suppressRecreation(false)
{
    EV_CURTP->DisableDerivedPrivacyUpdate();
  int numBlocks = test.GetNumBlocks(false);
  for (int b = 0; b < numBlocks; b++) {
    // the true says to maintain inherited expr in this context
    blocks[b] = new(BASE_SYMBOL_SHMINFO) UUT_Block(*test.blocks[b].dref(), *this, b,
                                                   NULL, false, true);

    // diana, 12/2012, SPR145911: When the block is constructing, it is not in the
    // block list yet, so its block number does not look valid, and the call to 
    // UTL_UTest::GetLookupIdForBlockIndex will return 0. Now that the block is in
    // the list, update the lookup ids.
    blocks[b]->UpdateLookupIds();
  }

  // Make the dummy block
  blocks[numBlocks] = UUT_Block::MakeDummyBlock(*this);

  // diana, 2/27/2012 -- I had code here that jammed TM_NOTEST into the result
  // because the legacy Test copy ctor was jamming the old tm_rslt. But I replaced
  // that code to jam TM_NOTEST. So I don't need it here anymore.
  // Also I'm not sure why I had the global result initialization here because the
  // Test copy ctor handles this correctly and it is not legacy specific, so removed
  // that too.cd 

  EV_CURTP->EnableDerivedPrivacyUpdate();
  EV_CURTP->UpdateDerivedPrivacy();
}

EVO_Test* UTL_UTest::Clone__vtl(const EVO_SharedFlowNode *node)
{
  return new (BASE_SYMBOL_SHMINFO) UTL_UTest(*this, node);
}

//------------------------------------------------------------------------------
void UTL_UTest::Init__vtl()
{
  // create result expression 
  Expr *result = NewArgExpr(EXPR_ENUM, "TM_RESULT:", FALSE,
                            GetSharedString(EVT_RESULT_EXPR));
  result->FixType(ExprType("TM_RESULT:")); // don't allow type to change
  result->Jam("TM_RESULT:TM_NOTEST");
  PutResultPtr(result);
  result->SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE |
                                       SYSTEM_DEFAULTED_VALUE));

  // make the ports
  Expr *port0 = AllocPort(0);
  if (port0)
    // NOTE: ETest sets this to 
    //    ".Result = tm_rslt:PASS OR NOT TestProgData.evFastBinning";
    // I asked Mark if I should do this here too... He said ask Ian, I did and he
    // said it was ok to do this unless I had a better solution to which I said not in
    // my area of expertise and cc'd Mark, who offered a solution to Ian but then Ian 
    // never confirmed that was what he had in mind -- need to follow up on that -
    // see last response from Mark in diana's email 4/18/08
    port0->Change (".Result = TM_RESULT:TM_PASS");   // SPR127693

  Expr *port1 = AllocPort(1);
  if (port1)
    port1->Change ("TRUE" );

  // add a dummy block which has only its first title row
  UUT_Block *dummyBlock = UUT_Block::MakeDummyBlock(*this);
  blocks[0] = dummyBlock;
  showTagName = EV_CURTP->GetShowTagName();
}

//------------------------------------------------------------------------------
UTL_UTest::~UTL_UTest()
{
  EV_CURTP->DisableDerivedPrivacyUpdate();
  DisinheritHelper();

  // The base class should really just handle this, but instead it has a tr_assert if
  // the result expr is not null - not sure why, but just like I did in CTest, 
  // just go with it
  ClearResultPtr();
  
  int numBlocks = GetNumBlocks();
  for (int b = 0; b < numBlocks; b++)
  {
      if (blocks[b].dref())
        blocks[b].dref()->Destruct();
      blocks[b].SetNull();
  }
  blocks.Zap();

  Cleanup();
  EV_CURTP->EnableDerivedPrivacyUpdate();
  EV_CURTP->UpdateDerivedPrivacy();
}

//------------------------------------------------------------------------------

int UTL_UTest::GetNumBlocks(bool includeDummyBlock) const
{
    int numBlocks = blocks.LargestDefined();  // exclude dummy block
    if (includeDummyBlock == true) 
        numBlocks += 1;
    return numBlocks;
}


bool UTL_UTest::ValidLookupId(int parentLookupId) const
{
  return (parentLookupId > 0);
}

int UTL_UTest::GetLookupIdForBlockIndex(int blockIndex) const
{
  if (ValidBlockIndex(blockIndex))
    return (blockIndex + 1);
  else
    return 0;
}

int UTL_UTest::GetBlockIndexFromLookupId(int parentLookupId) const
{
  // the lookup id is the block number + 1 because a 0 in the lookup id is treated as 
  // not having an id
  return (parentLookupId - 1);
}


//------------------------------------------------------------------------------
void UTL_UTest::IsBeingLoadedByTestTool()
{
  int numBlocks = GetNumBlocks(false);
  for (int b = 0; b < numBlocks; b++)
    blocks[b]->IsBeingLoadedByTestTool();

}


//------------------------------------------------------------------------------
bool UTL_UTest::InputParamsAreInContext(EVO_FlowNode *fn) const
{
  bool inContext = false;
  if (fn != NULL)
    inContext = fn->InputParamsAreInContext(this);

  return inContext;
}


//------------------------------------------------------------------------------
bool UTL_UTest::OutputParamsAreInContext(EVO_FlowNode *fn) const
{
  bool inContext = false;
  if (fn != NULL)
    inContext = fn->OutputParamsAreInContext(this);

  return inContext;
}


//------------------------------------------------------------------------------
const char* UTL_UTest::GetTitle__vtl(int index) const
{
    return GetBlockTitle (index);

}

//------------------------------------------------------------------------------
const char* UTL_UTest::GetBlockTitle(int index) const
{
    UUT_Block *block = GetBlock(index);
    if (block != NULL) {
	return block->GetTitle();
    }
    return "";
}

//------------------------------------------------------------------------------
UUT_Block* UTL_UTest::GetBlock(int index) const
{
  UUT_Block *block = NULL;
  if (ValidBlockIndex(index))
    block = blocks[index].dref();

  return block;
}


//------------------------------------------------------------------------------
UUT_Block* UTL_UTest::GetBlock(const char *title) const
{
  UUT_Block *foundBlock = NULL;

  if (title != NULL) {
    int numBlocks = GetNumBlocks(false);
    for (int b = 0; b < numBlocks; b++) {
      UUT_Block *block = blocks[b].dref();
      const char *blockTitle = block->GetTitle();
      if (blockTitle != NULL  &&  strcmp(blockTitle, title) == 0)
        foundBlock = block;
    }
  }

  return foundBlock;
}


//------------------------------------------------------------------------------
UUT_Block* UTL_UTest::InsertBlock(int index, UUT_Block *block,
                                  bool forInheritancePropagation)
{
  // ValidBlockIndex really is what we want here because an index of GetNumBlocks,
  // i.e. appending to the end, is not allowed because the last block is always the
  // dummy block.
  if (!ValidBlockIndex(index) || (forInheritancePropagation &&  BlocksAreLocal()))
    return NULL;

  UUT_Block *newBlock = NULL;
  if (block == NULL)
  {
    // create a new block
    if (forInheritancePropagation)
    {
      UTL_UTest *inheritsFrom = (UTL_UTest *)GetInheritsFrom();
      UUT_Block *inheritFromBlock = inheritsFrom->blocks[index].dref();
      newBlock = new (BASE_SYMBOL_SHMINFO) UUT_Block(*inheritFromBlock, *this,
                                                     index, NULL, true, true, false);
      newBlock->ReCreateCellMatrix(true);
    }
    else
      newBlock = new(BASE_SYMBOL_SHMINFO) UUT_Block(*this);
  }
  else
  {
    // we were handed a block -- that could mean it was cut/copied and pasted
    // and the parent of this block should be the same as blockclipboard testPtr; otherwise
    // dont' insert it, just return NULL
    //
    UTL_UTest *parentBlk = (UTL_UTest *)block->GetParent();
    if (parentBlk != UTL_UTestBlockClipboard::GetUTest())
        return NULL;

    // if Copy,cut, then block is already construct
    if (this == parentBlk)
    {
      // diana, 11/2012 during inheritance work
      // I believe this is 1) totally dead code as of the introduction of TestGroups
      // because the my UTest and the clipboard UTest will always be different since
      // they are unique tests within the TestGroup, and 2) I don't think it was
      // correct before anyway.
        newBlock = block;
    }
    else
    {   // if paste, need to construct the same block obj with newName
        // Search if *this object have any block with same blk name
        const char *blkTitle = block->GetTitle();
        EV_String newName;
        int counter = 1;
        bool found = false;
        while (!found)
        {
            newName.sprintf("%s_%d", blkTitle, counter++);
            // block name not found in testObj
            if (this->GetBlock(newName) == NULL)
                found = true;
        }
        // Make a copy before insert
        newBlock = new(BASE_SYMBOL_SHMINFO)UUT_Block(*block, *this, index, newName,
                                                     false, true, false);
        newBlock->CreateCellMatrix(UUT_Block::GetStaticNumRows());
    }
  }

  if (index < GetNumBlocks())
    blocks.Skootch(index);
  blocks[index] = newBlock;

  RenumberBlocks(index);

  // when NULL is passed to SetTitle it generates a title
  // the false passed to SetTitle says not to propagate the new title because we
  // propagate the block insertion below and that will take care of the title
  if ((newBlock->GetTitle() == NULL) || (*(newBlock->GetTitle()) == '\0')) 
    newBlock->SetTitle(NULL, false);

  // Add breakpoints to this test from newblock
  UTL_BreakpointSet* blk_set = newBlock->GetBlockBreakpointSet();
  UpdateTestBreakpointSet(*blk_set);

  // Propagate the insertion -- we don't need to do this at load time
  if (NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
  {
    int numInherits = NumInheritsFromMe();
    for (int fromMe = 0; fromMe < numInherits; fromMe++)
    {
      UTL_UTest *inheritsFromMe = (UTL_UTest*)GetInheritsFromMe(fromMe);
      inheritsFromMe->InsertBlock(index, NULL, true);
    }
  }


  // If we were not called to propagate inheritance, then inserting a block requires
  // making all blocks local in an inherited test 
  if (!forInheritancePropagation) 
    MakeAllInheritedBlocksLocal();

  NotifyCTestsOfChange(BLOCK_INSERTED, index);

  DoInterToolNotify(STRUCTURE_CHANGED);
  
  EV_CURTP->UpdateDerivedPrivacy();
  return newBlock;
}


//------------------------------------------------------------------------------
UUT_Block* UTL_UTest::AppendBlock(UUT_Block *block)
{
  // The last block is always the dummy block
  // So append is actualy an insert before that block
  return InsertBlock(GetNumBlocks(false), block);
}


//------------------------------------------------------------------------------
void UTL_UTest::DeleteBlock(int index, bool forInheritancePropagation)
{
  if (forInheritancePropagation &&  BlocksAreLocal())
    return;

  UUT_Block *block = GetBlock(index);
  if (block) {
    blocks.Squeeze(index);
    block->Destruct();

    RenumberBlocks(index);

    // if we are inherited and the last block was deleted we need to reinherit the blocks
    EVO_Test *inheritedFrom = GetInheritsFrom();
    if (GetNumBlocks(false) == 0  &&  inheritedFrom != NULL) {
      SetVPtr();

      // assume that DeleteBlock was called from the tool so pass true to get the cell
      // matrix recreated
      Inherit__vtl(inheritedFrom, true);
    }
    else if (!forInheritancePropagation) 
      // We did not just reinherit so if we were not called to propagate inheritance,
      // then deleting a block requires making all blocks local in an inherited test 
      MakeAllInheritedBlocksLocal();


    // Propagate the inheritance
    if (NumInheritsFromMe() > 0) {
      int numInherits = NumInheritsFromMe();
      for (int fromMe = 0; fromMe < numInherits; fromMe++) {
        UTL_UTest *inheritsFromMe = (UTL_UTest*)GetInheritsFromMe(fromMe);
        inheritsFromMe->DeleteBlock(index, true);
      } 
    } 

    NotifyCTestsOfChange(BLOCK_DELETED, index);
  }

  DoInterToolNotify(STRUCTURE_CHANGED); 
}


//------------------------------------------------------------------------------
void UTL_UTest::ReplaceExecObject(UTL_BaseMid &oldExec, UTL_BaseMid &newExec)
{
  int numBlocks = GetNumBlocks(false);
  for (int b = 0; b < numBlocks; b++)
    blocks[b]->ReplaceExecObject(oldExec, newExec);
}


//------------------------------------------------------------------------------
bool UTL_UTest::IsBlockEnabled(int index, ev_SiteNumber site) const
{
  bool isEnabled = false;

  UUT_Block *block = GetBlock(index);
  if (block) {
    isEnabled = block->IsEnabled(site);
  }

  return isEnabled;
}



//------------------------------------------------------------------------------
static bool SendEvCommand(EVO_FlowNode *fn, UUT_Block *block,
                          ev_action command, evm_BaseTestMethod::TMFunction entry)
{
  bool sent = false;

  if (fn != NULL) {
    BaseSharedObjectPtr ptr = *fn;
    sent = EV_Command (command, ptr, 
                       block != NULL ? block->GetBlockNumber() : EVET_EXEC_ALL_BLOCKS,
                       (int16)entry);
  }

  return sent;
}


bool UTL_UTest::DoInitialize (EVO_FlowNode *fn, UUT_Block *block)
{
  return SendEvCommand(fn, block, EXEC_OBJECT, evm_BaseTestMethod::STARTUP);
}


bool UTL_UTest::DoParamCheck (EVO_FlowNode *fn, UUT_Block *block)
{
  return SendEvCommand(fn, block, EXEC_PARAM_CHECK, evm_BaseTestMethod::PARAMCHECK);
}


bool UTL_UTest::DoExecute (EVO_FlowNode *fn, UUT_Block *block)
{
  return SendEvCommand(fn, block, EXEC_OBJECT, evm_BaseTestMethod::EXECUTE);
}


//------------------------------------------------------------------------------
void UTL_UTest::CallExecObjErrorHandler(int blockNum, EVO_FlowNode *flowNode)
{
  UUT_Block *block = GetBlock(blockNum);
  if (block)
    block->CallExecObjErrorHandler(flowNode);
}

//------------------------------------------------------------------------------
void UTL_UTest::RenumberBlocks(int startingIndex)
{
  if (!ValidBlockIndex(startingIndex)) return;
  
  int numBlocks = GetNumBlocks();
  for (int b = startingIndex; b < numBlocks; b++)
    blocks[b]->SetBlockNumber(b);
}

//------------------------------------------------------------------------------
void UTL_UTest::DoInterToolNotify(UI_EVENTS event)
{
  // Note that the BaseSymbol contains a WindowNotify member variable and its
  // Notify__vtl is calling WindowNotify::Notify on that member.  The WindowNotify
  // object has a pointer to the base symbol in it and it takes care of putting that
  // in the structure that is actually passed across to the tool. It also inserts the
  // process pid (that was newly added), so I don't have to pass that in from here.
  Notify(EV_INTERTOOL, event);
  LTXC::UBI::Events::SendChangedEvent(GetTestGroupSharedFlowNodeParent(), LTXC::UBI::Events::ChangeType::Data);
}


//------------------------------------------------------------------------------
//
//
//  Virtual Functions begin here...
//  These are inherited from various levels in the class hierarchy.
//
//
void UTL_UTest::SetExprChange__vtl (const EVO_Status &status, const Expr *ee)
{
  int lookupId = ee->GetParentLookupId();
  if (ee != NULL &&  ValidLookupId(lookupId)  &&
      (status.IsChangeBitSet(EVO_Status::ChangedExprValue) || 
       status.IsChangeBitSet(EVO_Status::ChangedExpr) || 
       status.IsChangeBitSet(EVO_Status::ChangedExprEquation))) {
    UUT_Block *block = GetBlock(GetBlockIndexFromLookupId(lookupId));
    if (block)
      block->ExprChangedValue(status, ee);
  }
}


// setup object support
// The other test objects allow EV_NULL_SYMBOL in this list probably because they
// call PutSetupObj to put null symbols in during overlay
// i don't want to add this type until I decide how to handle overlay for utests
static ev_type MaskTypes[] = { EV_MASK, EV_NOTHING };

static ev_type EntryTypes[] = 
{ 
  EV_LEVELS, 
  EV_PAT_SETUP,
  EV_PIN_STATE, 
  EV_FUNCTION_CALL, 
  EV_SYNC_REFERENCE,
  EV_NOTHING 
};

static ev_type ExitTypes[] = 
{ 
  EV_LEVELS, 
  EV_PIN_STATE, 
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

const ev_type*  UTL_UTest::GetSetupObjectTypes__vtl(evt_object_type setupType) const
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
      validTypes = MaskTypes;
      break;
  }
  return validTypes;
}

bool  UTL_UTest::IsValidSetupObjectType__vtl(evt_object_type setupType, 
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
      validType = TypeIsInList(MaskTypes, eType);
      break;
  }

  return validType;
}


//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UTL_UTest::SetAncChange__vtl(BaseStatusObj* obj, const EVO_Status& status, EVO_StatusData* data)
{
  bool found = false;

  // I don't have any references to other subobjects in the UTest or its blocks  at
  // this time.  The object references that can be arguments are stored in
  // expressions and the expression dependent system handles those.
  //
  // But leave this code here because eventually we will have references to limit
  // tables and then we will need this.
  if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
      status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
    // When doing a destruct (not overlay), obj is the object being deleted. 
    // For overlay, obj is a_NullSymbol replacing old object.
    const BaseSymbol* oldobj = (const BaseSymbol*)obj;
    //const BaseSymbol* newobj = NULL;
    if (data  &&  data->GetType() == EVO_StatusData::SubObjChange) {
      // This is the overlay case
      EVO_SubObjChangeData* real_data = (EVO_SubObjChangeData*)data;
      oldobj = real_data->GetOldSymbol();
      /*newobj =*/ real_data->GetNewSymbol();
    }
    else if (data == NULL  && status.IsChangeBitSet(EVO_Status::DeletedSubObj)) {
      // this is the simple delete case called from the BaseSymbol::Destruct function
      // when we are not in overlay mode
      int numBlocks = GetNumBlocks(false);
      for (int blk = 0; blk < numBlocks; ++blk) {
        UUT_Block *block = GetBlock(blk);
        if (!block)
            continue;
        if ((BaseSymbol *)block->GetExecObject() == oldobj) {
          block->PutExecObject(0);
          found = true;
        }

        if (!found)
        {
            int num = block->GetNumResultsProcessing();
            for (int idx = 0; idx < num; ++idx)
            {
                auto rsltProc = block->GetResultsProcessing(idx);
                if (!rsltProc)
                    continue;

                BaseSymbol* cur = (BaseSymbol*) rsltProc->GetFunction();
                if (cur == oldobj)
                    block->PutResultsProcessingFunction(idx, nullptr);
            }
        }
      }
    }
  }

  if (!found)    // call the base class to handle the entry objects, etc.
    EVO_Test::SetAncChange__vtl(obj, status, data); 
}


//------------------------------------------------------------------------------
void UTL_UTest::DebugDump__vtl(FILE *file, unsigned int indent, const char*) const
{
  fprintf(file, "%sDebugDump of %s, %s:\n", Indent(indent),
          ev_GetTypeStr(GetType()), GetFullName());

  EVO_Test::DebugDump__vtl(file, indent+1);

  // dnguyen_UTL_125834
  fprintf(file,"%sexecBlockIndex = %d\n", Indent(indent+1), execBlockIndex);

  // Dump the blocks excluding the dummy block
  int numBlocks = GetNumBlocks(false);
  fprintf(file, "%s%s has %d blocks with showTagName = %s:\n", Indent(indent+1), GetFullName(), numBlocks, BooleanName(showTagName));

  for (int b = 0; b < numBlocks; b++) {
    fprintf(file, "%sBlock[%d]: ", Indent(indent+2), b);
    UUT_Block *block = GetBlock(b);
    if (block != NULL) {
      fprintf(file, "\n");
      block->DebugDump(file, indent + 3);
      fprintf (file, "%sEnd of Block[%d]\n", Indent(indent+2), b);
    }
    else
      fprintf(file, "is NULL\n");
  } 

  int num = testNumbers.LargestDefined() + 1;
  fprintf(file,"%stestNumbers[%d] =", Indent(indent+1), num);
  for (int idx = 0; idx < num; ++idx)
    fprintf(file," %d", testNumbers[idx]);
  fprintf(file, "\n");

  fprintf(file, "%sEnd of DebugDump of %s, %s\n", Indent(indent),
          ev_GetTypeStr(GetType()), GetFullName());
}


boolean 
UTL_UTest::ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType)
{
  return ((sessionType == EVX_UNISON_SESSION_TYPE) ? true : false);
}

//------------------------------------------------------------------------------
const char *UTL_UTest::GetDisplayName__vtl() const
{
  const char *displayName = NULL;

  // return name of the shared flow node ancestor
  const EVO_SharedFlowNode *sfn = GetTestGroupSharedFlowNodeParent();
  if (sfn != NULL && !sfn->IsTempObj())
    displayName = sfn->GetNameSafe();

  return displayName;
}

//------------------------------------------------------------------------------
int UTL_UTest::NumPhases__vtl(int whichBlock) const
{
  UUT_Block *block = GetBlock(whichBlock);                
  if (block != NULL)                          
    return block->NumPhases();

  return 0;
}


//------------------------------------------------------------------------------
bool UTL_UTest::IsBlockEnabled__vtl(int which)
{
  // Return true if there is at least one site enabled for the given block
  // This is loaded sites, not active sites because it is used by the 
  // Concurrent Test's Execution Table when it is filling it out.
  ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
  for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next())
    if (IsBlockEnabled(which, site))
      return true;
  
  return false;
}


//------------------------------------------------------------------------------
void UTL_UTest::InitResults__vtl()
{
  int numBlocks = GetNumBlocks(false);
  for (int b = 0; b < numBlocks; b++) {   
    UUT_Block *block = GetBlock(b);                
    if (block != NULL) {                           
      block->ResetResult();                        
    }                                              
  }

  Expr *result = GetResultPtr();
  result->Jam((int)UTL::TM_NOTEST);
}



//------------------------------------------------------------------------------
const char* UTL_UTest::GetBlockResultStr__vtl(int which, ev_ExprDisplayMode dm)
{
  const char *resStr = NULL;

  UUT_Block *block = GetBlock(which);
  if (block != NULL) {
    Expr *expr = block->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::RESULT);
    if (expr)
      resStr = expr->GetEnumValueOnly(expr->GetDisplaySite());
  }

  return resStr;
}

//------------------------------------------------------------------------------
Expr *UTL_UTest::GetBlockResult__vtl(int which) const
{
  UUT_Block *block = GetBlock(which);
  return (block ? block->GetBuiltInArgExpr(UUTB_BuiltInArgInfo::RESULT) : 0);
}

//------------------------------------------------------------------------------
void UTL_UTest::Inherit__vtl(EVO_Test *test, bool makeCellMatrix)
{
  if (test == NULL  ||  test->GetType() != EV_UTEST)
    return;

  const UTL_UTest *utest = (const UTL_UTest *)test;

  // if this test has any blocks, issue warning? and nuke them and the cell matrix

  // make the inherited blocks
  int numBlocks = utest->GetNumBlocks(false);
  for(int block_index = 0; block_index < numBlocks; block_index++) {
    UUT_Block *inheritFromBlock = utest->blocks[block_index].dref();
    UUT_Block *block = new (BASE_SYMBOL_SHMINFO) UUT_Block(*inheritFromBlock, *this,
                                                           block_index, NULL, true);
    blocks[block_index] = block;

    // diana, 1/2013, SPR146345: When the block is constructing, it is not in the
    // block list yet, so its block number does not look valid, and the call to 
    // UTL_UTest::GetLookupIdForBlockIndex will return 0. Now that the block is in
    // the list, update the lookup ids.
    blocks[block_index]->UpdateLookupIds();
  }

  blocksAreLocal = false;

  if (makeCellMatrix) {
    // don't do this in loop above - I need the blocksAreLocal flag set first
      for(int block_index = 0; block_index < numBlocks; block_index++)
        blocks[block_index]->ReCreateCellMatrix(true);
  }

  // put back the dummy block at the end
  blocks[numBlocks] = UUT_Block::MakeDummyBlock(*this);
}

//------------------------------------------------------------------------------
void UTL_UTest::DisinheritHelper()
{
  blocksAreLocal = true;

  int numBlocks = GetNumBlocks(false);
  for(int block_index = 0; block_index < numBlocks; block_index++) {
    UUT_Block *block = blocks[block_index].dref();
    if (block != NULL) 
      block->Disinherit();
  }
}

void UTL_UTest::Disinherit__vtl()
{
  DisinheritHelper();
}

//------------------------------------------------------------------------------
void UTL_UTest::MakeAllInheritedBlocksLocal()
{
  // Nothing to do if not inherited
  if (!IsInherited()) return;

  blocksAreLocal = true;

  int numBlocks = GetNumBlocks(false);
  for(int block_index = 0; block_index < numBlocks; block_index++) {
    UUT_Block *block = blocks[block_index].dref();
    if (block != NULL) 
      block->MakeLocal();
  }


  Notify(EV_INTERTOOL, EVO_Test::LOCAL_BLOCK_MADE);
}

//------------------------------------------------------------------------------
void UTL_UTest::DeleteAllBlocks()
{
  // for ObjectProcessor: clear all inherited before loading local objects
  int numBlocks = GetNumBlocks(false);
  for (int idx = numBlocks - 1; idx >= 0; --idx) {
        if (blocks[idx].dref())
            blocks[idx].dref()->Destruct();

        blocks[idx].SetNull();
        blocks.Squeeze(idx);
  }
  RenumberBlocks(0);
}

//------------------------------------------------------------------------------
void UTL_UTest::InitPorts()
{
  // for ObjectProcessor: make the default port 0 or 1 if not defined

  if (!GetPortPtr(0)) {
    Expr *port0 = AllocPort(0);
    if (port0)
      port0->Change(".Result = TM_RESULT:TM_PASS");
  }

  if (!GetPortPtr(1)) {
    Expr *port1 = AllocPort(1);
    if (port1)
      port1->Change("TRUE");
  }
}


//------------------------------------------------------------------------------
boolean UTL_UTest::ParseAndLoad__vtl()
{
  // Is here just in case, wrapper is not used.
  return FALSE;
}


//------------------------------------------------------------------------------
bool UTL_UTest::LoadBreakpointsFromMethod()
{
    bool result = true;
    int numBlocks = GetNumBlocks(false);
    for(int block_index = 0; block_index < numBlocks; block_index++) {
	if (ValidBlockIndex(block_index)) {
	    UUT_Block *block = blocks[block_index].dref();
	    if (block != NULL) {
		// This block call will also notify the utest to update it's breakpoints.
		// That will notify ctest to update it's breakpoints.
		result = block->LoadBreakpointsFromMethod();
	    }
	}
    }
    return result;
}


//------------------------------------------------------------------------------
UTL_BreakpointList UTL_UTest::GetBlockBreakpointList(int block_index)
{
    UTL_BreakpointList bplist;
    if (ValidBlockIndex(block_index)) {
	UUT_Block *block = blocks[block_index].dref();
	if (block != NULL) {
	    bplist = block->GetBreakpointList();
	}
    }
    return bplist;
}


//------------------------------------------------------------------------------
bool UTL_UTest::SetBlockBreakpointList( int block_index, const UTL_BreakpointList &blist)
{
    //Take the given list and set the breakpoints according to the list if the breakpoints exist.
    bool result = false;
    if (ValidBlockIndex(block_index)) {
	UUT_Block *block = blocks[block_index].dref(); 
	if (block != NULL) {
	    result = block->SetBreakpointList(blist);
	}
    }
    return result;
}



//------------------------------------------------------------------------------
bool UTL_UTest::AddNewBlockBreakpoint(int block_index, const char *name)
{
    bool result = false;
    if (ValidBlockIndex(block_index)) {
	UUT_Block *block = blocks[block_index].dref(); 
	if (block != NULL) {
	    result = block->AddNewBreakpoint(name);
	}
    }
    return result;
}


//------------------------------------------------------------------------------
const char* UTL_UTest::GetBlockBreakpointState(int block_index)
{
    
    if (ValidBlockIndex(block_index)) {
	UUT_Block *block = blocks[block_index].dref(); 
	if (block != NULL) {
	    const char* bpstring = block->GetBreakpointState();
	    return bpstring;
	}
    }
    return "";
}

//------------------------------------------------------------------------------
bool UTL_UTest::parseBlockResultName(const char* resultName, std::string &blockName, std::string &resultEnableName)
{
    // resultName should be <blockName.resultEnableName>

    bool result = false;
    const std::string rname(resultName);
    size_t found = rname.find_first_of('.');
    if (found != std::string::npos) {
	blockName.assign(rname.c_str(), found);
	resultEnableName.assign(rname, found+1, std::string::npos);
	result = true;
    }
    return result;
}

//------------------------------------------------------------------------------
void  UTL_UTest::RegisterCharacterizationResultEnable(const char* resultName, bool enable)
{
    if (NULL == resultName) {
	return;
    }

    std::string blockName, resultEnableName;
    parseBlockResultName(resultName, blockName, resultEnableName);

    UUT_Block* block = GetBlock(blockName.c_str());
    if (NULL != block) {
      block->RegisterCharacterizationResultEnable(resultEnableName.c_str(), enable);
      LTXC::UBI::Events::SendChangedEvent(GetTestGroupSharedFlowNodeParent(), LTXC::UBI::Events::ChangeType::Data);
    }
}

//------------------------------------------------------------------------------
void  UTL_UTest::DeleteCharacterizationResultEnable(const char* resultName)
{
    if (NULL == resultName) {
      return;
    }
    
    std::string blockName, resultEnableName;
    parseBlockResultName(resultName, blockName, resultEnableName);

    UUT_Block* block = GetBlock(blockName.c_str());
    if (NULL != block) {
      block->DeleteCharacterizationResultEnable(resultEnableName.c_str());
      LTXC::UBI::Events::SendChangedEvent(GetTestGroupSharedFlowNodeParent(), LTXC::UBI::Events::ChangeType::Data);
    }
}

//------------------------------------------------------------------------------
bool  UTL_UTest::CharacterizationResultEnableNameExist(const char* resultName)
{
    bool result = false;
    if (NULL == resultName) {
	return result;
    }

    std::string blockName, resultEnableName;
    parseBlockResultName(resultName, blockName, resultEnableName);

    UUT_Block* block = GetBlock(blockName.c_str());
    if (NULL != block) {
	result = block->CharacterizationResultEnableNameExist(resultEnableName.c_str());
    }
    return result;
}

//------------------------------------------------------------------------------
bool  UTL_UTest::GetCharacterizationResultEnable(const char* resultName)
{
    bool result = false;
    if (NULL == resultName) {
	return result;
    }

    std::string blockName, resultEnableName;
    parseBlockResultName(resultName, blockName, resultEnableName);

    UUT_Block* block = GetBlock(blockName.c_str());
    if (NULL != block) {
	result = block->GetCharacterizationResultEnable(resultEnableName.c_str());
    }
    return result;

}

//------------------------------------------------------------------------------
std::vector<std::string> UTL_UTest::GetCharacterizationResultEnableNames()
{
    // This version needs to get the result names from all the blocks.
    // prepend the block name to the result name as blockName.resultName.
    // stuff the names in a vecotr and return the vector.

    std::vector<std::string> tempArray;
    tempArray.clear();

    int numBlocks = GetNumBlocks(false);
    for(int block_index = 0; block_index < numBlocks; block_index++) {
	if (ValidBlockIndex(block_index)) {
	    UUT_Block *block = blocks[block_index].dref();
	    if (block != NULL) {
		const char* block_name = block->GetTitle();
		const ShmStringArray& blkArray =  block->GetCharacterizationResultEnableNames();
		int csize = blkArray.LargestDefined() + 1;
		for (int ii=0; ii < csize; ii++) {
		    const char* name = blkArray[ii];
		    if (NULL != name) {
			std::string new_name(block_name);
			new_name.append(".");
			new_name.append(name);
			tempArray.push_back(new_name);
		    }
		}
	    }
	}	
    }
    return tempArray;
}

  // Get the privacy flag for the TestBlock in which this expression is found
stgcore::Privacy UTL_UTest::GetPrivacyForExpression(const Expr* ee)
{
    if (ee)
    {
        std::string exprName = ee->GetName() ?: "";
        string blockTitle = exprName.substr(exprName.find_first_of('.') + 1);
        blockTitle = blockTitle.substr(0, blockTitle.find_first_of('.'));
        const UUT_Block* block = GetBlock(blockTitle.c_str());
        if (block)
            return block->GetDerivedPrivacy();
    }
    // This will go back to the SharedFlowNode privacy flag
    return GetTestGroupExprParent()->GetDerivedPrivacy();
}

bool UTL_UTest::HasPrivateUserPrivacyBlock() const
{
    int num = GetNumBlocks();
    for (int idx = 0; idx < num; ++idx)
    {
        UUT_Block* block = GetBlock(idx);
        if (block && block->GetUserPrivacy() == stgcore::Privacy::Private)
            return true;
    }
    return false;
}

//------------------------------------------------------------------------------
void UTL_UTest::ClearBlocks()
{
    // remove all blocks except the dummy one
    int numBlocks = GetNumBlocks(false);
    for (int blk = 0; blk < numBlocks; ++blk)
    {
        if (!blocks[blk].IsNull())
            blocks[blk].dref()->Destruct();
        blocks[blk].SetNull();
    }
    blocks.Squeeze(0, numBlocks);
}



//==============================================================================
// UTL_UTestBlockClipboard
//
UTL_UTestBlockClipboard::UTL_UTestBlockClipboard() : BaseSharedObject(), testPtr(), numBlocks(0)
{
}


UTL_UTestBlockClipboard::~UTL_UTestBlockClipboard()
{
    if (!(testPtr.IsNull())){
        testPtr.dref()->Destruct();
        testPtr.SetNull();
    }
}

void UTL_UTestBlockClipboard::Initialize()
{
  // if we have a testPtr, then just return because we already initialized
  if (!(testPtr.IsNull())) return;
  
  // make the testPtr TestGroup
  // I have to give this a name or else the initialization of the port select expr
  // does not work. Just gonna have to hope this is unique enough that no user will
  // try to name something this way.
  const char *dummyParentName = "LTXC_UNISON_TEST_CLIPBOARD_FLOW_NODE_PARENT";
  EVO_FlowNode *dummyParent = new(BASE_SHARED_SHMINFO) EVO_FlowNode(EV_TESTGROUP, dummyParentName);
  dummyParent->SetTempObj(); // mark it as temp obj
  dummyParent->CreateTestGroup();
  BaseSymbol *flowExecObj = dummyParent->GetExecuteObj();

  // if we didn't get back and exec obj or if it is not a UTest something is wrong
  if (flowExecObj != NULL  &&  flowExecObj->GetType() == EV_UTEST)
    testPtr = (UTL_UTest *)flowExecObj;
}

UTL_UTest *UTL_UTestBlockClipboard::GetUTest()
{
    UTL_UTestBlockClipboard *utblkClipboard = EV_CURTP->GetUTestBlockClipboard();
    utblkClipboard->Initialize();

    return utblkClipboard->testPtr.dref();

}


void UTL_UTestBlockClipboard::Copy(const UUT_Block *srcBlock)
{
    if (srcBlock != NULL)  {
        UTL_UTest *test = GetUTest();
        // Keep a copy of srcBlock with its parent is test: need to do this so InsertBlock knows
        // srcBlock come from Copy/Cut command
        // Note that we let the maintainInheritance arg default to its false value in
        // this context 
        UUT_Block *myBlock = new(BASE_SHARED_SHMINFO) UUT_Block(*srcBlock, *test, test->GetNumBlocks(false)); 
        test->AppendBlock(myBlock);
    }
}



void UTL_UTestBlockClipboard::Paste(UTL_UTest *testObj, int index)
{
    if (testObj != NULL) {
        UTL_UTest *test = GetUTest();
        for (int blkIdx = 0; blkIdx < test->GetNumBlocks(false); blkIdx++) {
            UUT_Block *blk = test->GetBlock(blkIdx);
            // InsertBlock will copy this Blk with a new name before insert to the testObj
            testObj->InsertBlock(index + blkIdx, blk);
        }
    }
}                                                             

void UTL_UTestBlockClipboard::Clear()
{
    UTL_UTest *test = GetUTest();

    int numBlks = test->GetNumBlocks(false);
    for (int blkIdx = numBlks - 1; blkIdx >= 0; blkIdx--) {
        test->DeleteBlock(blkIdx);
    }
}

bool UTL_UTestBlockClipboard::IsEmpty()
{
    UTL_UTest *test = GetUTest();
    return ((test->GetNumBlocks(false) == 0) ? true : false);
}
