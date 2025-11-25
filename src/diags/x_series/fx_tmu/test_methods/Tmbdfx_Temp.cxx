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
// Module:  Tmbdfx_Temp.cxx
//
// Purpose: TestMethod file for TMBDFX checker Temperature test
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Tmbdfx_Temp.hxx"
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
#include "Tmbdfx_Temp.mid"

#include "include/testScape_obj.hxx"
#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------

////////////////////////////////////////////////////////////////////////////////////

class TemperatureTest : public TmbdPinIteratorTest
{
  public:

    // Constructor
    TemperatureTest(
      double          minLimit,
      double          maxLimit
    );

    virtual bool ConnectBoard(const EV_Pgid&)    { return false; };
    virtual bool DisconnectBoard(const EV_Pgid&) { return false; };

    virtual bool TestPin();

};

////////////////////////////////////////////////////////////////////////////////////
// Constructor

TemperatureTest::TemperatureTest(
  double          minLimit,
  double          maxLimit
) : TmbdPinIteratorTest(
      /* desc      */ "Temperature",
      /* units     */ 'C',
      /* tmuPath   */ MSD_TMU_DIRECT_PATH,
      /* tmuFilter */ MSD_TMU_FILTER_NONE,
      /* tmuCalpot */ -1,
      /* minLimit  */ minLimit,
      /* maxLimit  */ maxLimit)
{ /* Nothing to do here but initialize variables */ };

////////////////////////////////////////////////////////////////////////////////////

bool TemperatureTest::TestPin()
{
   double temperature;
   boolean testStatus = TRUE;

   const int cage = GETTMUCRATE(m_pin);

   temperature = TS_Objs.getTemperature(cage, TMBD_FX_TEMP);
   LogResult(0, temperature);

   return(m_pinPassed);

}; // end TemperatureTest::TestPin()



//------------------------------------------------------------------------------
tm_rslt Tmbdfx_Temp::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Temperature Test");

   if (Tmbdfx_Temp_Test)
   {
     TemperatureTest Temperature(
       /* minLimit */ 5.0,
       /* maxLimit */ 50.0);

     Temperature.TestPinGroup(Test_pins);
   }
   Logger.displayTestSummary();
   return Logger.getTestResult();
} // Tmbdfx_Temp::Execute */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::MakeReady( EVt_MethodStages  )
{
} // Tmbdfx_Temp::MakeReady */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::StartUp( void )
{
} // Tmbdfx_Temp::StartUp */

//------------------------------------------------------------------------------
boolean Tmbdfx_Temp::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Tmbdfx_Temp::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Tmbdfx_Temp::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Tmbdfx_Temp::RTParamCheck */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Tmbdfx_Temp::Reset */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::Release( void )
{
} // Tmbdfx_Temp::Release */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::Help( void )
{
} // Tmbdfx_Temp::Help */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::ProgramLoad( void )
{
} // Tmbdfx_Temp::ProgramLoad */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::ProgramUnLoad( void )
{
} // Tmbdfx_Temp::ProgramUnLoad */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::ProcessStart( void )
{
} // Tmbdfx_Temp::ProcessStart */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::ProcessEnd( void )
{
} // Tmbdfx_Temp::ProcessEnd */

//------------------------------------------------------------------------------
void Tmbdfx_Temp::ResetRecover( void )
{
} // Tmbdfx_Temp::ResetRecover */

//------------------------------------------------------------------------------
const char* Tmbdfx_Temp::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Tmbdfx_Temp::CompileDate */

