//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ToolCellMatrix.cpp
// Created: Jul 24, 2007
// Description:
//   This is a very simple unit test of the cell matrix.
//   Note that it is more thoroughly tested in the unit test of the UTL_UTest object,
//   which is in /vobs/objects/utest/unit_test/UTest.cpp. The UTL_UTest is the first
//   consumer of the cell matrix.
//

#include <unit_test/LtxSutMacros.h>
#include <UTL_ToolCellMatrix.h>
#include <EVO_Spec.hxx>

static const char* SIMPLE_BLOCK_CLASS_NAME = "SimpleBlock";

class SimpleBlock : public BaseSharedObject
{
public:
  SimpleBlock();

  const char* GetTitle() const { return title; }

  void SetTitle(const char *newTitle)
  {
    strncpy(title, newTitle, MAX_TITLE);
  }

  const BaseSymbol* GetExecObject() const { return exec.dref(); }
  void SetExecObject(BaseSymbol *obj) { exec = obj; }

  UTL_ToolCellData GetCellData(int row, int col);
  
  bool SetCellValue(int row, int col, const char *newValue);

  void AddNewRow(int where, const UTL_StaticCellRow &rowInfo)
  { myMatrix.InsertRow(where, rowInfo); }
  
private:
  enum STUFF { MAX_TITLE = 20 };
  char title[MAX_TITLE + 1];

  BaseSymbolPtr exec;
  UTL_ToolCellMatrix myMatrix;

};


enum BlockCells {
  TITLE_CELL = 0, 
  EXEC_CELL,
  NUM_BLOCK_CELLS
};

static const char *BlockCellLabels[NUM_BLOCK_CELLS] = {
  "Block Title",
  "Exec"
};

const char* GetBlockCellLabel(const UTC_CallbackArgs &args)
{
  const char *label = NULL;
  int index = args.GetIndex1();
  if (index >= 0 && index < NUM_BLOCK_CELLS)
    label =  BlockCellLabels[index];
  return label;
}


const char* GetBlockTitle(const UTC_CallbackArgs &args)
{
  const char *title = NULL;
  SimpleBlock *block = (SimpleBlock *)args.GetObject();
  if (block != NULL)
    title = block->GetTitle();
  
  return title;
}

bool SetBlockTitle(const UTC_CallbackArgs &args)
{
  bool status = false;
  SimpleBlock *block = (SimpleBlock *)args.GetObject();
  if (block != NULL) {
    block->SetTitle(args.GetString());
    status = true;
  }
  
  return status;
}

const char* GetBlockExecObjectName(const UTC_CallbackArgs &args)
{
  const char *nm = NULL;
  SimpleBlock *block = (SimpleBlock *)args.GetObject();
  if (block != NULL) {
    const BaseSymbol *obj = block->GetExecObject();
    if (obj)
      nm = obj->GetFullName();
  }

  return nm;
}

const BaseSymbol* GetBlockExecObject(const UTC_CallbackArgs &args)
{
  const BaseSymbol *obj = NULL;
  SimpleBlock *block = (SimpleBlock *)args.GetObject();
  if (block != NULL)
    obj = block->GetExecObject();
  
  return obj;
}

bool SetBlockExecObject(const UTC_CallbackArgs &args)
{
  bool status = false;
  
  const char *objName = args.GetString();
  if (objName) {
    BaseSymbol *obj = TR_FindSymbol(objName);
    SimpleBlock *block = (SimpleBlock *)args.GetObject();
    if (obj && block) {
      block->SetExecObject(obj);
      status = true;
    }
  }

  return status;
}

enum BlockCallbackGroupIndex {
  BLOCK_CELL_LABEL = 0,
  BLOCK_TITLE_CELL,
  BLOCK_EXEC_OBJ_CELL,
  NUM_BLOCK_CALLBACK_GROUPS
};

struct BlockCallbackFuncGroup {
  BlockCallbackGroupIndex tableIndex;
  UTC_CallbackFuncs::DisplayStrFn displayStrFn;
  UTC_CallbackFuncs::ExprFn       exprFn;
  UTC_CallbackFuncs::ExprTypeFn   exprTypeFn;
  UTC_CallbackFuncs::ExprTypesFn   exprTypesFn;
  UTC_CallbackFuncs::ExprFindersFn   exprFindersFn;
  UTC_CallbackFuncs::ObjectFn     objFn;
  UTC_CallbackFuncs::SetValueFn   setValueFn;
};

static BlockCallbackFuncGroup CallbackGroups[NUM_BLOCK_CALLBACK_GROUPS] =
{
  {
    BLOCK_CELL_LABEL,             // Label for Block Title and Block Exec Object
    &GetBlockCellLabel,           // DisplayStrFn gets the cell label
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
  },
  {
    BLOCK_TITLE_CELL,            // Value cell for Block Title 
    &GetBlockTitle,              // DisplayStrFn gets the block title
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    &SetBlockTitle               // SetValueFn sets the block title
  },
  {
    BLOCK_EXEC_OBJ_CELL,         // Value cell for Block Exec Object
    &GetBlockExecObjectName,     // DisplayStrFn gets the object name
    NULL,
    NULL,
    NULL,
    NULL,
    &GetBlockExecObject,         // ObjectFn returns a pointer to the object
    &SetBlockExecObject
  }
};

void InitializeBlockCallbackFunctions()
{
  static bool initialized = false;
  if (initialized) return;

  for (int i = 0; i < NUM_BLOCK_CALLBACK_GROUPS; i++)
    new UTC_CallbackFuncs(SIMPLE_BLOCK_CLASS_NAME,
                          CallbackGroups[i].displayStrFn,
                          CallbackGroups[i].exprFn,
                          CallbackGroups[i].exprTypeFn,
                          CallbackGroups[i].exprTypesFn,
                          CallbackGroups[i].exprFindersFn,
                          CallbackGroups[i].objFn,
                          NULL, // ObjectTypeFn
                          CallbackGroups[i].setValueFn);
                          
  
  initialized = true;
}



// a row of labels
static UTL_StaticCellInfo CellInfoRow1[] = 
{
  {
    TITLE_CELL,                // Block Title
    -1,
    UTL_ToolCellInfo::LABEL,   // Type: Label Cell
    UTL_ToolCellInfo::NO_ATTRIBUTES,
    SIMPLE_BLOCK_CLASS_NAME,
    BLOCK_CELL_LABEL
  },
  {
    EXEC_CELL,                 // Block Exec Object
    -1,
    UTL_ToolCellInfo::LABEL,   // Type: Label Cell
    UTL_ToolCellInfo::INPUT_VALUE,
    SIMPLE_BLOCK_CLASS_NAME,
    BLOCK_CELL_LABEL
  }
};

// its corresponding data
static UTL_StaticCellInfo CellInfoRow2[] = 
{
  {
    TITLE_CELL,               
    -1,
    UTL_ToolCellInfo::STRING,
    UTL_ToolCellInfo::NO_ATTRIBUTES,
    SIMPLE_BLOCK_CLASS_NAME,
    BLOCK_TITLE_CELL
  },
  {
    EXEC_CELL,                 
    -1,
    UTL_ToolCellInfo::OBJECT,  
    UTL_ToolCellInfo::INPUT_VALUE,
    SIMPLE_BLOCK_CLASS_NAME,
    BLOCK_EXEC_OBJ_CELL
  }
};

static UTL_StaticCellRow StaticCellInfoMatrix[] =
{
  { CellInfoRow1, sizeof(CellInfoRow1)/sizeof(UTL_StaticCellInfo) },
  { CellInfoRow2, sizeof(CellInfoRow2)/sizeof(UTL_StaticCellInfo) },
  { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows}
};



SimpleBlock::SimpleBlock() : exec(), myMatrix(StaticCellInfoMatrix)
{ strcpy(title, "DianaBlock"); InitializeBlockCallbackFunctions(); }

UTL_ToolCellData SimpleBlock::GetCellData(int row, int col)
{
  return UTL_ToolCellData(this, myMatrix.GetCellInfo(row, col));
}

bool SimpleBlock::SetCellValue(int row, int col, const char *newValue)
{
  bool status = false;
  
  const UTL_ToolCellInfo *cellInfo = myMatrix.GetCellInfo(row, col);
  if (cellInfo != NULL) {
    UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
    if (fn != NULL)
    {
      UTC_CallbackArgs args(this, cellInfo->GetCellId1(), -1, newValue);
      status = (*fn)(args);
    }
  }
    
  return status;
}


// Test a little of this directly, but most of it through the UTL_Test unit test.
TEST(TestCellMatrix)
{
  SimpleBlock block;
  
  // TITLE label and cell
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, block.GetCellData(0,0).GetCellType());
  CHECK_EQUAL("Block Title", block.GetCellData(0,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, block.GetCellData(1,0).GetCellType());
  CHECK_EQUAL("DianaBlock", block.GetCellData(1,0).GetDisplayString());

  bool titleStatus = block.SetCellValue(1, 0, "NewBlockTitle");
  CHECK(titleStatus);
  CHECK_EQUAL("NewBlockTitle", block.GetCellData(1,0).GetDisplayString());

  // EXEC label and cell
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, block.GetCellData(0,1).GetCellType());
  CHECK_EQUAL("Exec", block.GetCellData(0,1).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, block.GetCellData(1,1).GetCellType());
  const BaseSymbol *execObj = block.GetCellData(1,1).GetObject();
  CHECK(execObj == NULL);  // NULL for now

  EVO_Spec *spec = new(BASE_SHMINFO) EVO_Spec("DianaSpec");
  bool execStatus = block.SetCellValue(1, 1, "DianaSpec");
  CHECK_EQUAL("DianaSpec", block.GetCellData(1,1).GetDisplayString());
  CHECK(spec == block.GetCellData(1,1).GetObject());

  // insert another copy of the label row but notice that they are reversed so I can
  // verify that the orignal row 0  and the new row are correct
  static UTL_StaticCellInfo CellInfoNewRow[] = 
  {
    {
      EXEC_CELL,                 // Block Exec Object
      -1,
      UTL_ToolCellInfo::LABEL,   // Type: Label Cell
      UTL_ToolCellInfo::INPUT_VALUE,
      SIMPLE_BLOCK_CLASS_NAME,
      BLOCK_CELL_LABEL
    },
    {
      TITLE_CELL,                // Block Title
      -1,
      UTL_ToolCellInfo::LABEL,   // Type: Label Cell
      UTL_ToolCellInfo::NO_ATTRIBUTES,
      SIMPLE_BLOCK_CLASS_NAME,
      BLOCK_CELL_LABEL
    }
  };
  UTL_StaticCellRow newRow =
  { CellInfoNewRow, sizeof(CellInfoNewRow)/sizeof(UTL_StaticCellInfo) };
  block.AddNewRow(1, newRow);


  // original first row
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, block.GetCellData(0,0).GetCellType());
  CHECK_EQUAL("Block Title", block.GetCellData(0,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, block.GetCellData(0,1).GetCellType());
  CHECK_EQUAL("Exec", block.GetCellData(0,1).GetDisplayString());

  // new second row
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, block.GetCellData(1,0).GetCellType());
  CHECK_EQUAL("Exec", block.GetCellData(1,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::LABEL, block.GetCellData(1,1).GetCellType());
  CHECK_EQUAL("Block Title", block.GetCellData(1,1).GetDisplayString());

  // original 2nd row, now third row
  CHECK_EQUAL(UTL_ToolCellInfo::STRING, block.GetCellData(2,0).GetCellType());
  CHECK_EQUAL("NewBlockTitle", block.GetCellData(2,0).GetDisplayString());
  CHECK_EQUAL(UTL_ToolCellInfo::OBJECT, block.GetCellData(2,1).GetCellType());
  CHECK(spec == block.GetCellData(2,1).GetObject());
  
}


TEST(TestResizeCBTable)
{
  // There should be nothing at offset > NUM_BLOCK_CALLBACK_GROUPS
  int MaxCB = NUM_BLOCK_CALLBACK_GROUPS;
  for (int i = 0; i < MaxCB; i++)
    CHECK(UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, i) != NULL);
  
  CHECK(UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, MaxCB) == NULL);

  // store first and last for comparison
  UTC_CallbackFuncs *first = UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, 0);
  UTC_CallbackFuncs *last = UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, MaxCB-1);
  CHECK(first != NULL);
  CHECK(last != NULL);
  
  int ResizeIndex = 500;
  for (int i = MaxCB; i < ResizeIndex; i++)
    new UTC_CallbackFuncs(SIMPLE_BLOCK_CLASS_NAME,
                          CallbackGroups[0].displayStrFn,
                          NULL,
                          NULL,
                          NULL);

  CHECK(UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, MaxCB) != NULL);
  CHECK(UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, ResizeIndex) == NULL);

  int addFuncs = 20;
  UTC_CallbackFuncs *newlast = NULL;
  for (int i = ResizeIndex; i < ResizeIndex+addFuncs; i++)
    newlast = new UTC_CallbackFuncs(SIMPLE_BLOCK_CLASS_NAME,
                                    CallbackGroups[0].displayStrFn,
                                    NULL,
                                    NULL,
                                    NULL);

  CHECK(UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, ResizeIndex) != NULL);
  CHECK_EQUAL(newlast,
              UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, ResizeIndex+addFuncs-1));

  CHECK_EQUAL(first, UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, 0));
  CHECK_EQUAL(last, UTC_CallbackFuncs::GetFuncs(SIMPLE_BLOCK_CLASS_NAME, MaxCB-1));

}

SIMPLE_RUN_ALL()
