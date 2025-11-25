//******************************************************************************
//
//  Module : Slot_Select.cxx
//  Purpose: Source file for Slot_Select
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "Slot_Select.hxx"
#include "Slot_Select.mid"

static bool boardOK(UINT slot, EV_String &BoardTypeStr)
{
  TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(slot);
  if (this_type == TH_SLOT_EMPTY)
    return false;
  const char *typeName = StiInstrumentConfig::GetBoardTypeString(this_type);
  if (BoardTypeStr == 0)
    return true;
  return BoardTypeStr == typeName;
}

static tm_rslt nextSlot(EV_String &BrdTyp, int *p_oldSlot, int *p_newSlot)
{
  int slot = p_oldSlot ? *p_oldSlot : 0;
  do {
    slot = (slot + 1) % OEM_TOTAL_SLOTS;
    if (boardOK(slot, BrdTyp))
      break;
  } while (slot != 0);

  if (p_newSlot)
    *p_newSlot = slot;
  if (p_oldSlot)
    *p_oldSlot = slot;
  return (slot != 0) ? PASS : FAIL;
}

//------------------------------------------------------------------------------
// Slot_Select is designed to be used as a loop control in flowtool,
// to loop through all of the boards of a specific TESTHEAD_SLOT_TYPE
// (use -1 to select all board types).
//
// On each successive call, it selects a different, valid slot, and passes.
// When there are no more slots, it resets the slot number back to 0, and fails
// The next execution starts over at slot 1
// Subsequent tests get the slot number as <testname>.SelectedSlot,
// e.g. if this flow object is called "ForQtmu",
// the subsequent flow object would access it as ForQtmu.SelectedSlot
//
// To guarantee the loop starts at the first slot, use 2 consecutive
// flow objects with exactly the same name (e.g. both called "QtmuLoop"),
// where the first has exit Port 0 connected back to its input,
// and the second has port 0 connected to the test flow.
//
// Options:
//  1) Normal operation:
//      set EnableLoopsPerSlot FALSE       (LoopsPerSlot is ignored)
//      set EnableManualSlotSelect FALSE, or set ManualSlotSelect = 0
//  2) looping N times on each slot:
//      set EnableLoopsPerSlot TRUE,
//      set LoopsPerSlot to the desired number of executions.
//  3) Test one specific slot and no others:
//      set EnableManualSlotSelect TRUE,
//      set ManualSlotSelect to the desired slot.
// Notes:
//  1) Options (2) and (3) may be combined.
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
tm_rslt Slot_Select::Execute( void )
{
  // printf("Slot_Select::Execute()\n");

  // If "reset" is pushed, stop the loop.
  if (tr_sp->reset_flag != EVs_RUN_MODE)
  {
    Reset();
    return FAIL;
  }

  if ((SelectedSlot < 0) ||
      (SelectedSlot >= OEM_TOTAL_SLOTS) ||
      (priv_PreviousSlot < 0) ||
      (priv_PreviousSlot >= OEM_TOTAL_SLOTS) ||
      (priv_LoopCounter < 0) ||
      (EnableLoopsPerSlot && (priv_LoopCounter > LoopsPerSlot)))
  {
    Reset();
  }

  int slot = 0;

  if (EnableManualSlotSelect && (ManualSlotSelect != 0))
  {
    if (boardOK(ManualSlotSelect, BoardType))
    {
      if (priv_PreviousSlot == 0)
      {
        slot = ManualSlotSelect;
        priv_LoopCounter = 0;
      }
      else if (EnableLoopsPerSlot && LoopsPerSlot)
      {
        priv_LoopCounter = (priv_LoopCounter + 1) % LoopsPerSlot;
        if (priv_LoopCounter != 0)
          slot = ManualSlotSelect;
      }
    }
    SelectedSlot = slot;
    priv_PreviousSlot = slot;
    return (slot != 0) ? PASS : FAIL;
  }

  if (SelectedSlot == priv_PreviousSlot)
    slot = SelectedSlot;

  if (boardOK(slot, BoardType) && EnableLoopsPerSlot && LoopsPerSlot)
  {
    priv_LoopCounter = (priv_LoopCounter + 1) % LoopsPerSlot;
    if (priv_LoopCounter != 0)
    {
      priv_PreviousSlot = slot;
      return PASS;
    }
  }

  priv_LoopCounter = 0;
  return nextSlot(BoardType, &priv_PreviousSlot, &SelectedSlot);

} // Slot_Select::Execute */

//------------------------------------------------------------------------------
void Slot_Select::MakeReady( EVt_MethodStages stage )
{
  // printf("Slot_Select::MakeReady(stage=%d)\n", stage);
  if (stage == evm_BaseTestMethod::EVt_PRE_SETUP)
    ParamCheck();
  else if (stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)
    Reset();
} // Slot_Select::MakeReady */

//------------------------------------------------------------------------------
void Slot_Select::StartUp( void )
{
  // printf("Slot_Select::StartUp()\n");
  nextSlot(BoardType, 0, &SelectedSlot);
} // Slot_Select::StartUp */

//------------------------------------------------------------------------------
boolean Slot_Select::ParamCheck( void )
{
  // printf("Slot_Select::ParamCheck()\n");
  boolean retVal = true;
  Reset();

  if (EnableManualSlotSelect &&
       ((ManualSlotSelect < 0) ||
        (ManualSlotSelect >= OEM_TOTAL_SLOTS)))
  {
    retVal = false;
    printf("ManualSlotSelect value (%d) is invalid; range is (%d-%d)\n",
      ManualSlotSelect, 0, (OEM_TOTAL_SLOTS-1));
  }

  // Check the BoardType parameter

  int t;
  boolean found;
  for (t = TH_SLOT_EMPTY, found = false;
       !found && (t < TH_SLOT_UNKNOWN);
       t++)
  {
    TESTHEAD_SLOT_TYPE this_type = (TESTHEAD_SLOT_TYPE) t;
    const char *typeName = StiInstrumentConfig::GetBoardTypeString(this_type);
    found = (BoardType == typeName);
  }
  if (!found)
  {
    retVal = false;
    printf("BoardType value (%s) is invalid; possible values are:\n ",
      (const char *) BoardType);
    for (t = TH_SLOT_EMPTY; ++t < TH_SLOT_UNKNOWN;)
    {
      TESTHEAD_SLOT_TYPE this_type = (TESTHEAD_SLOT_TYPE) t;
      const char *typeName = StiInstrumentConfig::GetBoardTypeString(this_type);
      printf(" %-8s%s", typeName, (t % 8) ? "" : "\n ");
    }
    printf("\n");
  }

  return( retVal );
} // Slot_Select::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Slot_Select::RTParamCheck( boolean &result )
{
   // printf("Slot_Select::RTParamCheck()\n");
   result = ParamCheck();
   return ( 0 );  // default return; need to be replaced by programmer
} // Slot_Select::RTParamCheck */

//------------------------------------------------------------------------------
void Slot_Select::Reset( void )
{
  // printf("Slot_Select::Reset()\n");
  SelectedSlot = 0;
  priv_PreviousSlot = 0;
  priv_LoopCounter = 0;
} // Slot_Select::Reset */

//------------------------------------------------------------------------------
void Slot_Select::Release( void )
{
} // Slot_Select::Release */

//------------------------------------------------------------------------------
void Slot_Select::Help( void )
{
} // Slot_Select::Help */

//------------------------------------------------------------------------------
void Slot_Select::ProgramLoad( void )
{
  // printf("Slot_Select::ProgramLoad()\n");
} // Slot_Select::ProgramLoad */

//------------------------------------------------------------------------------
void Slot_Select::ProgramUnLoad( void )
{
} // Slot_Select::ProgramUnLoad */

//------------------------------------------------------------------------------
void Slot_Select::ProcessStart( void )
{
  // printf("Slot_Select::ProcessStart()\n");
} // Slot_Select::ProcessStart */

//------------------------------------------------------------------------------
void Slot_Select::ProcessEnd( void )
{
} // Slot_Select::ProcessEnd */

//------------------------------------------------------------------------------
void Slot_Select::ResetRecover( void )
{
} // Slot_Select::ResetRecover */

//------------------------------------------------------------------------------
const char* Slot_Select::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Slot_Select::CompileDate */

