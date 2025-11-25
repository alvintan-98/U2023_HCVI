//******************************************************************************
//
//  Module : tmuckDutIO.cxx
//  Purpose: Source file for tmuckDutIO
//
//******************************************************************************

// Notes:
// 1)
//
// History
//   04 Jun 07 Lew Mullen     Copied from tmuckDutIO.cxx
//                            version /main/Integration.3183/lmullen_PMOS_113469/1
//******************************************************************************

#include "tmuckDutIO.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "tmuckDutIO.mid"

#include "tmuChecker.h"

//----------------------------------------------------------

/* enable breakpoints in "UilbTmbdFxTest.cpp" */
#define   TMUCK_DUTIO_CREATE_BREAKPOINTS 1
/* don't compile the connect_ck functions in "UilbTmbdFxTest.cpp" */
#define   SKIP_INTERCONNECT_INTERFACE    1

#include "Pca9501.cpp"          // Needed by Chicklet.cpp
#include "Chicklet.cpp"         // Needed by UilbTmbdFxTest.cxx
#include "LbSupport.cpp"        // Needed by UilbTmbdFxTest.cxx
#include "UilbTmbdFxTest.cxx"

using namespace XS_DIAGS;

//----------------------------------------------------------

BOOL Tmuck_LoadboardID_Test(int tmbdSlot);
BOOL Tmuck_ChickletID_Test(const int instSlot);

//------------------------------------------------------------------------------
void tmuckDutIO::MakeReady( EVt_MethodStages  )
{
} // tmuckDutIO::MakeReady */

//------------------------------------------------------------------------------
void tmuckDutIO::StartUp( void )
{
} // tmuckDutIO::StartUp */

//------------------------------------------------------------------------------
boolean tmuckDutIO::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // tmuckDutIO::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue tmuckDutIO::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // tmuckDutIO::RTParamCheck */

//------------------------------------------------------------------------------
void tmuckDutIO::Reset( void )
{
} // tmuckDutIO::Reset */

//------------------------------------------------------------------------------
void tmuckDutIO::Release( void )
{
} // tmuckDutIO::Release */

//------------------------------------------------------------------------------
void tmuckDutIO::Help( void )
{
} // tmuckDutIO::Help */

//------------------------------------------------------------------------------
void tmuckDutIO::ProgramLoad( void )
{
} // tmuckDutIO::ProgramLoad */

//------------------------------------------------------------------------------
void tmuckDutIO::ProgramUnLoad( void )
{
} // tmuckDutIO::ProgramUnLoad */

//------------------------------------------------------------------------------
void tmuckDutIO::ProcessStart( void )
{
} // tmuckDutIO::ProcessStart */

//------------------------------------------------------------------------------
void tmuckDutIO::ProcessEnd( void )
{
} // tmuckDutIO::ProcessEnd */

//------------------------------------------------------------------------------
void tmuckDutIO::ResetRecover( void )
{
} // tmuckDutIO::ResetRecover */

//------------------------------------------------------------------------------
const char* tmuckDutIO::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // tmuckDutIO::CompileDate */

//----------------------------------------------------------
// This provides an instrumentSlot loop, based on a PinGroup.
// Example:
//   SlotIterator slotLoop(PinGroup);
//   while (int instSlot = slotLoop.Next())
//   { printf("Instrument Slot=%d\n", instSlot); }
// The pingroup is assumed to be ordered by instrument Slot

class SlotIterator {
private:
  int m_prevSlot;
  evPinIterator m_pinLoop;
public:
  // Constructor
  SlotIterator(const EV_Pgid& pinList)
    : m_prevSlot(-1), m_pinLoop(pinList)
  {
    m_pinLoop.Start();
  };

  int Next() {
    int instSlot = m_prevSlot;
    do {
      EV_Pgid pin = m_pinLoop.Next();
      if (m_pinLoop.Done())
        return 0;
      instSlot = GETTMUSLOT(pin);
    } while (instSlot == m_prevSlot);
    return instSlot;
  };
}; // end class SlotIterator


//----------------------------------------------------------
tm_rslt tmuckDutIO::Execute( void )
{
  DCV::DiagCriteriaInt Logger;

	{
		SlotIterator slotLoop(Test_pins);
		int instSlot = slotLoop.Next();
		if (instSlot != 0)
		{
			if (Enable_CBIT_Test)
				tester->DLogTestTitle("TmbdFx DUT IO Cbit Test");
			else
				tester->DLogTestTitle("TmbdFx DUT IO Test");
#if 0
			BOOL loadboardOK = Tmuck_LoadboardID_Test(instSlot);
			if ( !loadboardOK) {
				tester->DLogTestMessage(1, "  Skipping TmbdFx DUT IO test");
				return Logger.getTestResult(); // skipped
			}
#endif
		}
	}

  TESTHEAD_SLOT_TYPE instType[128];
  memset(instType, 0, sizeof(instType));

  bool chicklet_OK[128];
  memset(chicklet_OK, 0, sizeof(chicklet_OK));

  if (Enable_Chicklet_ID_Test)
  {
    tester->DLogTestSubtitle("TmbdFx Chicklet ID Test");

    SlotIterator slotLoop(Test_pins);
    int instSlot;
    while ((instSlot = slotLoop.Next()) != 0)
    {
      BOOL thisChickletOK = FALSE;

      instType[instSlot] = StiIDriver::GetBoardType(instSlot);
      if (instType[instSlot] == TH_SLOT_TMBDFX) {
		// Tmuck_ChickletID_Test issues Found v.s. Expected messages
        thisChickletOK = Tmuck_ChickletID_Test(instSlot);
      }
      chicklet_OK[instSlot] = thisChickletOK;

    } // slotLoop
  } // end if (Enable_Chicklet_ID_Test)

  if (Enable_Chicklet_CalCircuit_Test)
  {
    tester->DLogTestSubtitle("TmbdFx Chicklet Cal Circuit Test");

    SlotIterator slotLoop(Test_pins);
    int instSlot;
    while ((instSlot = slotLoop.Next()) != 0)
    {
      if (instType[instSlot] != TH_SLOT_TMBDFX)
        continue;

      if (!chicklet_OK[instSlot])
      {
        tester->DLogTestMessage(1,
          "skipping Chicklet Cal Circuit Test for instrument slot %d\n", instSlot);
        continue; // To next slot
      }

      Tmuck_Chicklet_CalCircuit_Test(instSlot);

    } // slotLoop
  } // end if (Enable_Chicklet_CalCircuit_Test)

  if (Enable_DutIO_Interconnect_Test)
  {
    tester->DLogTestSubtitle("TmbdFx DutIO Interconnect Test");

    SlotIterator slotLoop(Test_pins);
    int instSlot;
    while ((instSlot = slotLoop.Next()) != 0)
    {
      if (instType[instSlot] != TH_SLOT_TMBDFX)
        continue;

      if (!chicklet_OK[instSlot])
      {
        tester->DLogTestMessage(1,
          "  Skipping TmbdFx DUT IO Test for instrument slot %d\n", instSlot);
        continue; // To next slot
      }

      Tmuck_DutIO_Interconnect_Test(instSlot);

    } // slotLoop
  } // end if (Enable_DutIO_Interconnect_Test)

  if (Enable_ScopeSync_Test)
  {
    tester->DLogTestSubtitle("TmbdFx ScopeSync Test");

    SlotIterator slotLoop(Test_pins);
    int instSlot;
    while ((instSlot = slotLoop.Next()) != 0)
    {
      if (instType[instSlot] != TH_SLOT_TMBDFX)
        continue;

      if (!chicklet_OK[instSlot])
      {
        tester->DLogTestMessage(1,
          "skipping ScopeSync Test for instrument slot %d\n", instSlot);
        continue; // To next slot
      }

      Tmuck_ScopeSync_Test(instSlot);

    } // slotLoop
  } // end if (Enable_ScopeSync_Test)

  if (Enable_CBIT_Test)
  {
    tester->DLogTestSubtitle("TmbdFx Cbit Test");

    SlotIterator slotLoop(Test_pins);
    int instSlot;
    while ((instSlot = slotLoop.Next()) != 0)
    {
      if (instType[instSlot] != TH_SLOT_TMBDFX)
        continue;

      if (!chicklet_OK[instSlot])
      {
        tester->DLogTestMessage(1,
          "skipping Cbit Test for instrument slot %d\n", instSlot);
        continue; // To next slot
      }

      Tmuck_Cbit_Test(instSlot);

    } // slotLoop
  } // end if (Enable_CBIT_Test)

  return Logger.getTestResult();

} // tmuckDutIO::Execute */

