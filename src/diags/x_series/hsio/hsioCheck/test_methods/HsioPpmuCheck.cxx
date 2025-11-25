//******************************************************************************
//
//  Module : HsioPpmuCheck.cxx
//  Purpose: Source file for HsioPpmuCheck
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioPpmuCheck.hxx"
#include "HsioPpmuCheck.mid"

#include "PpmuVoltageCkVrf.hxx"
#include "PpmuCurrentCkVrf.hxx"
#include "PpmuClampCkVrf.hxx"
#include "HsioDcvLibrary.hxx" // for pin filter
#include "hsioRegistry_ck.hxx" //for diag registry

//------------------------------------------------------------------------------
tm_rslt HsioPpmuCheck::Execute( void )
{
   HsioPpmuCheck_ARGUMENT_ARRAYS;  //Include macro for argument arrays.
   tm_rslt result = NO_TEST;
   int failCount = 0;
   int noTestCount = 0;
   int32 thloop = ev_ts->UserConfig.test_head;
   from_dcv_controller dcvData;
   Opt_struct Opt;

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
   Opt.Enable_ForceCurrent_RngA = EnableForceCurrentRangeA;
   Opt.Enable_ForceCurrent_RngB = EnableForceCurrentRangeB;
   Opt.Enable_MeasureCurrent_RngA = EnableMeasureCurrentRangeA;
   Opt.Enable_MeasureCurrent_RngB = EnableMeasureCurrentRangeB;
   
   for( int ii = 0; ii<MAX_SYS_HSIO_QTY; ii++ ){
      Opt.r32ma_cal_res[ii] = DCV_R7_RES;
      Opt.r8ma_cal_res[ii]  = DCV_R6_RES;
   }

   HsioPinGroupFilter AllHsioPins(TestPins, 0);//contains all hsio pins
   Opt.test_pins = AllHsioPins.DlogGroup();

   PreTestCleanup(Opt.test_pins);//put tester in known state

//    serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001);
//    write_int(STXBSTCTL, Opt.test_pins, 0x5000); //disable bist mode - normal operation
//    write_int(CMNCTL0,   Opt.test_pins, 0x2A);   //Holds qclk dividers in reset and Holds logic running on refclk in reset.

  //  write_int(BPEINH,     Opt.test_pins, 0x2); //missing in system reset; TEMPORARY
//    write_int(BPMUMD,     Opt.test_pins, 0x552); //missing in system reset; TEMPORARY
//    write_int(BPMUCHDIAG, Opt.test_pins, 0x1450); //missing in system reset; TEMPORARY
//     write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
//    write_int(BCALRLYCTL, Opt.test_pins, 0x842A); //missing in system reset; TEMPORARY
//    write_int(BDUTRLYCTL, Opt.test_pins, 0x2); //open dut relay //missing in system reset; TEMPORARY

   if (Opt.test_pins.NumPins() > 0)
   {
      if ( EnableForceVoltage == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Checker):
	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_ck: Ppmu Force Voltage"; dcvData.registry = localHsioRegistry_ck;
	    PpmuFVCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( EnableMeasureVoltage == TRUE ) {
	 
	 switch(Opt.ExecutionMode) {
         case (Checker):
	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_ck: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_ck;
	    PpmuMVCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( Opt.Enable_ForceCurrent_RngA == TRUE || Opt.Enable_ForceCurrent_RngB == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Checker):
	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_ck: Ppmu Force Current"; dcvData.registry = localHsioRegistry_ck;
	    PpmuFICkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( Opt.Enable_MeasureCurrent_RngA == TRUE || Opt.Enable_MeasureCurrent_RngB == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Checker):
	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_ck: Ppmu Measure Current"; dcvData.registry = localHsioRegistry_ck;
	    PpmuMICkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }
      
      if ( EnableVoltageClamp == TRUE ) {
	 
	 switch(Opt.ExecutionMode) {
         case (Checker):
	    dcvData.type = DcvCheckType; dcvData.title = "hsiox_ck: Ppmu Voltage Clamp"; dcvData.registry = localHsioRegistry_ck;
	    PpmuVClampCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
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
} // HsioPpmuCheck::Execute */

//------------------------------------------------------------------------------
void HsioPpmuCheck::MakeReady( EVt_MethodStages  )
{
} // HsioPpmuCheck::MakeReady */

//------------------------------------------------------------------------------
void HsioPpmuCheck::StartUp( void )
{
} // HsioPpmuCheck::StartUp */

//------------------------------------------------------------------------------
boolean HsioPpmuCheck::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioPpmuCheck::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioPpmuCheck::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioPpmuCheck::RTParamCheck */

//------------------------------------------------------------------------------
void HsioPpmuCheck::Reset( void )
{
} // HsioPpmuCheck::Reset */

//------------------------------------------------------------------------------
void HsioPpmuCheck::Release( void )
{
} // HsioPpmuCheck::Release */

//------------------------------------------------------------------------------
void HsioPpmuCheck::Help( void )
{
} // HsioPpmuCheck::Help */

//------------------------------------------------------------------------------
void HsioPpmuCheck::ProgramLoad( void )
{
} // HsioPpmuCheck::ProgramLoad */

//------------------------------------------------------------------------------
void HsioPpmuCheck::ProgramUnLoad( void )
{
} // HsioPpmuCheck::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioPpmuCheck::ProcessStart( void )
{
} // HsioPpmuCheck::ProcessStart */

//------------------------------------------------------------------------------
void HsioPpmuCheck::ProcessEnd( void )
{
} // HsioPpmuCheck::ProcessEnd */

//------------------------------------------------------------------------------
void HsioPpmuCheck::ResetRecover( void )
{
} // HsioPpmuCheck::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioPpmuCheck::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioPpmuCheck::CompileDate */

