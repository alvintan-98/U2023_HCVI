////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  TmpHysteresis.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

//#include <limits>

#include "TmpHysteresis.hxx"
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
#include "TmpHysteresis.mid"

#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////
//



static t_testParameters hysteresisParams[4] = { HYSTERESIS_PASS_PARAMETERS };

class TmpHysteresisTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmpHysteresisTest(
    MSD_TMU_PATH              tmuPath,
    t_testParameters          testParams[4],
    MSD_TMU_EDGE              startEdge,
    int                       prescaler,
    int                       numSamples,
    double                    vol,
    double                    volHyst,
    double                    voh,
    double                    vohHyst,
    double                    vtrig,
    double                    vtrigHyst
  ) : TmbdFunctionTest(
      /* desc          */ "Period",
      /* units         */ 'S',
      /* tmuPath       */ tmuPath,
      /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
      /* muxMode       */ false,
      /* testParams[4] */ testParams,
      /* startEdge     */ startEdge,
      /* vol           */ vol,
      /* volHyst       */ volHyst,
      /* voh           */ voh,
      /* vohHyst       */ vohHyst,
      /* vtrig         */ vtrig,
      /* vtrigHyst     */ vtrigHyst
    )
    {
      m_prescaler  = prescaler;
      m_CAPTURED_EVENTS = numSamples;
      m_skipEvents      = 0;
    }; // end Constructor

  virtual bool TestPin();

}; // end class TmpHysteresisTest



bool TmpHysteresisTest::TestPin()
{
  MSD_STATUS      status;
  //MSD_TMU_EDGE    stopEdge;
  const double h_min = 0.000;
  const double h_max = 0.100;
  const double Vhyst_resolution = 0.000063;  // Hyst DAC resolution, volts
  const unsigned int input = m_pin.GetTCNum();
  // convert to zero-based input ID, for use as array index, etc.
  //const unsigned int zbInput = input - FXTMU1_A;
  const unsigned int zbInput = input - 1;
  const unsigned int tmuSlot = GETTMUSLOT(m_pin);
  DiagCriteriaFlt  Logger;


  /*if (m_startEdge == MSD_TMU_RISING_EDGE) {
     stopEdge = MSD_TMU_FALLING_EDGE;
  }
  else {
     stopEdge = MSD_TMU_RISING_EDGE;
  }*/

  if (isFxtmuTriggerInput(input)) {
    // If testing a trigger input, connect the corresponding "A" (start) input
    // too, to prevent driver errors.
    ConnectPin(pgidSignalMap[zbInput]);
  }

  // SPR 122997:  Pre-scaler does not apply for single-shot measurements.
  status = EVm_SetTMUClkDiv(1 << m_prescaler);
  if (status != MSD_OK) {
     printf("EVm_SetTMUClkDiv returned %d\n", status);
  }

  // Any kind of TMU measurement should work, since we are just looking at
  // comparator outputs, not the measured value.
  status = EVm_SetTMURiseTimeMeasure(pgidSignalMap[zbInput], 1);
  if (status != MSD_OK) {
     printf("EVm_SetTMURiseTimeMeasure returned %d\n", status);
  }
  status = EVm_SetTMUArm(MSD_TMU_ARM_ON_DIRECT_TRIGGER, FALSE, 
                          MSD_TMU_FALLING_EDGE, m_pin, 0.0, 0);
  if (status != MSD_OK) {
     printf("EVm_SetTMUArm returned %d\n", status);
  }
 

  connectOviToTmu(m_pin);

  Logger.setDisplayType(SlotChanDisplay);
  Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
  Logger.setErrorPresent();
  Logger.set(EngNotFormat);
  Logger.setAttributeColumnWidth(0);
  Logger.setUnit('V');

  // hyst DAC resolution is ~~ 63uV / LSB, and hardware range is 0
  // to 258.1mV.  We don't test the LSBs, because the board is too
  // noisy, and the comparator hyst ckts aren't that sensitive.
  const double hyst_step = Vhyst_resolution * 256;   // volts
  int i = 0;  // i counts the # of loop iterations
  for (double h=h_min; h <= h_max; h += hyst_step, i++) {
    // Set thresholds to the "trip point" discovered during the
    // previous step.  Then, sweep the hysteresis from 0 to max.
    if (isFxtmuTriggerInput(input)) {
      EVm_SetTMUVtrigHyst(m_pin, h);
    }
    else {
      EVm_SetTMUVolHyst(m_pin, h);
      EVm_SetTMUVohHyst(m_pin, h);
    }

    for (int comparator=COMP_VOL; comparator<=COMP_VOH; comparator++) {

      // Trigger inputs have only one comparator.
      if (isFxtmuTriggerInput(input) && comparator == COMP_VOL) {
        continue;  
      }

      const char *seqName = "tmu_hyst_ck";
      const double oviLevel = 1.0;    // volts
      const unsigned int averaging = 5;

      double Vrising, Vfalling;
      bool rval = false;
      int rising = 0;    // 1 == rising, 0 == falling
      setupOVISequence(tmuSlot, seqName, RANGE_INDIRECT_2_8V,
        oviLevel, !rising );
      rval |= level_search(m_pin, comparator, RANGE_INDIRECT_2_8V,
        rising, oviLevel, false, oviLevel+0.5, oviLevel-0.5,
        Vfalling, seqName, averaging);
      rising = 1;
      setupOVISequence(tmuSlot, seqName, RANGE_INDIRECT_2_8V,
        oviLevel, !rising );
      rval |= level_search(m_pin, comparator, RANGE_INDIRECT_2_8V,
        rising, oviLevel, false, oviLevel+0.5, oviLevel-0.5,
        Vrising, seqName, averaging);

      double hyst;
      if (EVt_CONNECTED_TO_TESTER) {
         hyst = Vrising - Vfalling;
      }
      else {
         // Simulation mode results
         hyst = h;
      }
      // Set the target (expect) value.  The following constants for target time
      // were empirically determined.
      Logger.setTarget(h);
      Logger.setLower(h - 0.055);
      Logger.setUpper(h + 0.055);

      char buff[512];
      snprintf(buff, sizeof(buff), " %s %s hysteresis %f V",
        tmu_input_names[(zbInput % 3)+1],
        tmu_comparator_names[comparator],
        h);
      Logger.setTestID((comparator*10000)+(i*100000));
      m_pinPassed = Logger.between(DCV::SlotChannel{static_cast<int>(tmuSlot), static_cast<int>(zbInput+1)},
          hyst, buff);

      if (!m_pinPassed) {
        BreakOnFail::create()->now(m_pinDesc);
      }
      else {
        BreakInTest::create()->now(m_pinDesc);
      }

    }           // for comparator
  }   // for h


  if (isFxtmuTriggerInput(input)) {
    // If testing a trigger input, connect the corresponding "A" (start) input
    // too, to prevent driver errors.
    DisconnectPin(pgidSignalMap[zbInput]);
  }

  disconnectOviFromTmu(m_pin);

  return (!m_pinPassed);

} // end TmpHysteresisTest::TestPin()



///////////////////////////////////////////////////////////////////////

tm_rslt TmpHysteresis::Execute( void )
{
  DiagCriteriaFlt    Logger;

  if (Tmp_Hysteresis_Test)
  {
    Logger.displayTestTitle("tmu_ck: Hysteresis Test");

    //initSignalMap();
    initSignalMap(AllPins, TmuAPins, TriggerPins);

    const unsigned int NUMTESTS = 1;
    for (unsigned int i = 0; i < NUMTESTS; i++)
    {
     TmpHysteresisTest TestHysteresis(
       /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
       /* testParams */ hysteresisParams,
       /* startEdge  */ MSD_TMU_RISING_EDGE,
       /* prescaler  */ 0,
       /* #samples   */ 1,
       /* vol        */ TMBD_DIRECT_VOL,
       /* volHyst    */ TMBD_DIRECT_VOL_HYST,
       /* voh        */ TMBD_DIRECT_VOH,
       /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
       /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
       /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

     TestHysteresis.m_numParams = 1;  // use 100 KHz filtered input only.

     TestHysteresis.TestPinGroup(Test_pins);

    } // end for (i)
    Logger.displayTestSummary();
  } // if (Tmp_Hysteresis_Test)

  return Logger.getTestResult();

} // TmpHysteresis::Execute */

//------------------------------------------------------------------------------
void TmpHysteresis::MakeReady( EVt_MethodStages  )
{
} // TmpHysteresis::MakeReady */

//------------------------------------------------------------------------------
void TmpHysteresis::StartUp( void )
{
} // TmpHysteresis::StartUp */

//------------------------------------------------------------------------------
boolean TmpHysteresis::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmpHysteresis::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmpHysteresis::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmpHysteresis::RTParamCheck */

//------------------------------------------------------------------------------
void TmpHysteresis::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmpHysteresis::Reset */

//------------------------------------------------------------------------------
void TmpHysteresis::Release( void )
{
} // TmpHysteresis::Release */

//------------------------------------------------------------------------------
void TmpHysteresis::Help( void )
{
} // TmpHysteresis::Help */

//------------------------------------------------------------------------------
void TmpHysteresis::ProgramLoad( void )
{
} // TmpHysteresis::ProgramLoad */

//------------------------------------------------------------------------------
void TmpHysteresis::ProgramUnLoad( void )
{
} // TmpHysteresis::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmpHysteresis::ProcessStart( void )
{
} // TmpHysteresis::ProcessStart */

//------------------------------------------------------------------------------
void TmpHysteresis::ProcessEnd( void )
{
} // TmpHysteresis::ProcessEnd */

//------------------------------------------------------------------------------
void TmpHysteresis::ResetRecover( void )
{
} // TmpHysteresis::ResetRecover */

//------------------------------------------------------------------------------
const char* TmpHysteresis::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmpHysteresis::CompileDate */

