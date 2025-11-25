//******************************************************************************
//
//  Module : HsioPpmuCal.cxx
//  Purpose: Source file for HsioPpmuCal
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioPpmuCal.hxx"
#include "HsioPpmuCal.mid"

#include "PpmuVoltageCal.hxx"
#include "PpmuCurrentCal.hxx"
#include "PpmuClampCal.hxx"
#include "HsioDcvLibrary.hxx" // for pin filter
#include "hsioRegistry_cal.hxx" //for diag registry
#include "ppmuCalSupportFuncs.hxx"

//------------------------------------------------------------------------------
tm_rslt HsioPpmuCal::Execute( void )
{
   HsioPpmuCal_ARGUMENT_ARRAYS;  //Include macro for argument arrays.
   tm_rslt result = NO_TEST;
   int failCount = 0;
   int noTestCount = 0;
   int32 thloop = ev_ts->UserConfig.test_head;
   from_dcv_controller dcvData;
   Opt_struct Opt;
//    DiagCriteriaFlt Logger;



   Opt.ExecutionMode = ExecutionMode;
   Opt.FV_high_pt = FV_high_pt;
   Opt.FV_low_pt  = FV_low_pt;
   Opt.FV_num_pts = FV_num_pts;
   Opt.MV_high_pt = MV_high_pt;
   Opt.MV_low_pt  = MV_low_pt;
   Opt.MV_num_pts = MV_num_pts;
   Opt.FI_rangeA_high_pt = FI_rangeA_high_pt;
   Opt.FI_rangeA_low_pt  = FI_rangeA_low_pt;
   Opt.FI_rangeA_num_pts = FI_rangeA_num_pts;
   Opt.FI_rangeB_high_pt = FI_rangeB_high_pt;
   Opt.FI_rangeB_low_pt  = FI_rangeB_low_pt;
   Opt.FI_rangeB_num_pts = FI_rangeB_num_pts;
   Opt.MI_rangeA_high_pt = MI_rangeA_high_pt;
   Opt.MI_rangeA_low_pt  = MI_rangeA_low_pt;
   Opt.MI_rangeA_num_pts = MI_rangeA_num_pts;
   Opt.MI_rangeB_high_pt = MI_rangeB_high_pt;
   Opt.MI_rangeB_low_pt  = MI_rangeB_low_pt;
   Opt.MI_rangeB_num_pts = MI_rangeB_num_pts;
   Opt.Vch_high_pt = Vch_high_pt;
   Opt.Vch_low_pt  = Vch_low_pt;
   Opt.Vch_num_pts = Vch_num_pts;
   Opt.Vcl_high_pt = Vcl_high_pt;
   Opt.Vcl_low_pt  = Vcl_low_pt;
   Opt.Vcl_num_pts = Vcl_num_pts;
   Opt.Guardband = Guardband;
   Opt.ShowErrorAsPercent = ShowErrorAsPercent;
   Opt.GeneratePlotData = GeneratePlotData;
   Opt.Enable_CMRR_Cal = Enable_CMRR_Cal;
   Opt.Enable_ForceCurrent_RngA = EnableForceCurrentRangeA;
   Opt.Enable_ForceCurrent_RngB = EnableForceCurrentRangeB;
   Opt.Enable_MeasureCurrent_RngA = EnableMeasureCurrentRangeA;
   Opt.Enable_MeasureCurrent_RngB = EnableMeasureCurrentRangeB;
   Opt.SaveCalfile = SaveCalfile;
   Opt.resetCalFactors = TRUE; //this is to reset calfactor to nominal before running cal.

 
   HsioPinGroupFilter OnePerSlot(TestPins, 5);
   EV_Pgid onePerSlotPins = OnePerSlot.DlogGroup();//contains first pin on each hsio board based on original pingroup(not necessarily the same channel on each card)
   int  numOfHsioSlotsInstalled = onePerSlotPins.NumPins();
   evPinIterator onePinPerSlot(onePerSlotPins);
   
   int inst = 0, pinTC = 0;
   EV_Pgid pin;
 
//    HsioDCVxferCalDataVerify::Load();
   HsioDCVxferCalDataCal cal_val;
   HsioDCVxferCalDataCal::xferCal res_val;//calfactors

   onePinPerSlot.Start();
   for ( pin = onePinPerSlot.Next(); !onePinPerSlot.Done(); pin = onePinPerSlot.Next() ) {
      pinTC = pin.GetTCNum();
      inst = getHsioCardNum(pinTC);	
      cal_val.GetCal(res_val, pin);
      Opt.r32ma_cal_res[inst] = res_val.r32ma;
      Opt.r8ma_cal_res[inst] = res_val.r8ma;
   }
//    for(int slot_index = 0; slot_index < onePerSlotPins.NumPins(); slot_index++){
//       pin = onePerSlotPins.GetPgid(slot_index);
//       cal.GetXML(pin, res_val);
//       Opt.r32ma_cal_res[slot_index] = res_val.r32ma;
//       Opt.r8ma_cal_res[slot_index] = res_val.r8ma;
//    }


   HsioPinGroupFilter AllHsioPins(TestPins, 0);//contains all hsio pins
   Opt.test_pins = AllHsioPins.DlogGroup();

   PreTestCleanup(Opt.test_pins);//put tester in known state
//    serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001);
//    write_int(STXBSTCTL, Opt.test_pins, 0x5000); //disable bist mode - normal operation
//    write_int(CMNCTL0,   Opt.test_pins, 0x2A);   //Holds qclk dividers in reset and Holds logic running on refclk in reset.
//    write_int(BPEINH,     Opt.test_pins, 0x2); //missing in system reset; TEMPORARY
//    write_int(BPMUMD,     Opt.test_pins, 0x552); //missing in system reset; TEMPORARY
//    write_int(BPMUCHDIAG, Opt.test_pins, 0x1450); //missing in system reset; TEMPORARY
//    write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
//    write_int(BCALRLYCTL, Opt.test_pins, 0x842A); //missing in system reset; TEMPORARY
//    write_int(BDUTRLYCTL, Opt.test_pins, 0x2); //open dut relay //missing in system reset; TEMPORARY

   if (Opt.test_pins.NumPins() > 0)
   {
      if ( EnableForceVoltage == TRUE ) {

	 switch(Opt.ExecutionMode) {
//          case (Checker):
// 	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_cal: Ppmu Force Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFVCheck ppmuTest(&dcvData, Opt_struct Opt);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
//          break;
	 case (Calibration):
	    dcvData.type = DcvCalibrationType; dcvData.title = "hsiox_cal: Ppmu Force Voltage"; dcvData.registry = localHsioRegistry_cal;
	    PpmuFVCal ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;    
//          case (Verification):
// 	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_cal: Ppmu Force Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFVVer ppmuTest(&dcvData);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
// 	 break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( EnableMeasureVoltage == TRUE ) {
	 
	 switch(Opt.ExecutionMode) {
//          case (Checker):
// 	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuMVCheck ppmuTest(&dcvData, Opt_struct Opt);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
//          break;
         case (Calibration):
	    dcvData.type = DcvCalibrationType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_cal;
	    PpmuMVCal ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;    
//          case (Verification):
// 	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuMVVer ppmuTest(&dcvData);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
// 	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( Opt.Enable_ForceCurrent_RngA == TRUE || Opt.Enable_ForceCurrent_RngB == TRUE ) {

	 switch(Opt.ExecutionMode) {
//          case (Checker):
// 	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFICheck ppmuTest(&dcvData, Opt_struct Opt);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
//          break;
         case (Calibration):
	    dcvData.type = DcvCalibrationType; dcvData.title = "hsiox_cal: Ppmu Force Current"; dcvData.registry = localHsioRegistry_cal;
	    PpmuFICal ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	 break;    
//          case (Verification):
// 	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFIVer ppmuTest(&dcvData);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
// 	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( Opt.Enable_MeasureCurrent_RngA == TRUE || Opt.Enable_MeasureCurrent_RngB == TRUE ) {

	 switch(Opt.ExecutionMode) {
//          case (Checker):
// 	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFICheck ppmuTest(&dcvData, Opt_struct Opt);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
//          break;
         case (Calibration):
	    dcvData.type = DcvCalibrationType; dcvData.title = "hsiox_cal: Ppmu Measure Current"; dcvData.registry = localHsioRegistry_cal;
	    PpmuMICal ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	 break;    
//          case (Verification):
// 	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFIVer ppmuTest(&dcvData);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
// 	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }

      if ( EnableVoltageClamp == TRUE ) {

	 switch(Opt.ExecutionMode) {
//          case (Checker):
// 	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFICheck ppmuTest(&dcvData, Opt_struct Opt);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
//          break;
         case (Calibration):
	    dcvData.type = DcvCalibrationType; dcvData.title = "hsiox_cal: Ppmu Voltage Clamp"; dcvData.registry = localHsioRegistry_cal;
	    PpmuVoltageClampCal ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	 break;    
//          case (Verification):
// 	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_cal: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
// 	    PpmuFIVer ppmuTest(&dcvData);
// 	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
// 	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


   }
//    write_int(LOOVCSR, Opt.test_pins, 0x6); //clear over-voltage fault flag; TEMPORARY
//    write_int(BFAULT,  Opt.test_pins, 0xFF); //clear over-voltage fault flag; TEMPORARY
   write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
   serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001);

   tr_write_int(CBALL, ~0, 0x3, 0);
   tr_write_int(BPMUCFG, ~0, 0x8, 0);//set back to MV mode. Some testmethods require this mode at start. The current measure is setting MI mode on all pins blindly and not restoring.
   tr_write_int(CBALL, ~0, 0x2, 0);

   if ( failCount ) return FAIL ;
   return( PASS ); 
} // HsioPpmuCal::Execute */

//------------------------------------------------------------------------------
void HsioPpmuCal::MakeReady( EVt_MethodStages  )
{
} // HsioPpmuCal::MakeReady */

//------------------------------------------------------------------------------
void HsioPpmuCal::StartUp( void )
{
} // HsioPpmuCal::StartUp */

//------------------------------------------------------------------------------
boolean HsioPpmuCal::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioPpmuCal::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioPpmuCal::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioPpmuCal::RTParamCheck */

//------------------------------------------------------------------------------
void HsioPpmuCal::Reset( void )
{
} // HsioPpmuCal::Reset */

//------------------------------------------------------------------------------
void HsioPpmuCal::Release( void )
{
} // HsioPpmuCal::Release */

//------------------------------------------------------------------------------
void HsioPpmuCal::Help( void )
{
} // HsioPpmuCal::Help */

//------------------------------------------------------------------------------
void HsioPpmuCal::ProgramLoad( void )
{
} // HsioPpmuCal::ProgramLoad */

//------------------------------------------------------------------------------
void HsioPpmuCal::ProgramUnLoad( void )
{
} // HsioPpmuCal::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioPpmuCal::ProcessStart( void )
{
} // HsioPpmuCal::ProcessStart */

//------------------------------------------------------------------------------
void HsioPpmuCal::ProcessEnd( void )
{
} // HsioPpmuCal::ProcessEnd */

//------------------------------------------------------------------------------
void HsioPpmuCal::ResetRecover( void )
{
} // HsioPpmuCal::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioPpmuCal::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioPpmuCal::CompileDate */

