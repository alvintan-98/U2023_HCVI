//******************************************************************************
//
//  Module : HsioPpmuVerify.cxx
//  Purpose: Source file for HsioPpmuVerify
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "HsioPpmuVerify.hxx"
#include "HsioPpmuVerify.mid"

#include "PpmuVoltageCkVrf.hxx"
#include "PpmuCurrentCkVrf.hxx"
#include "PpmuClampCkVrf.hxx"
#include "HsioDcvLibrary.hxx" // for pin filter
#include "hsioRegistry_vrf.hxx" //for diag registry
#include "HsioDCVxferCalData.hxx"// for XML cal

//------------------------------------------------------------------------------
tm_rslt HsioPpmuVerify::Execute( void )
{
   HsioPpmuVerify_ARGUMENT_ARRAYS;  //Include macro for argument arrays.
   int failCount = 0;
   tm_rslt result = NO_TEST;
   int noTestCount = 0;
   int32 thloop = ev_ts->UserConfig.test_head;
   from_dcv_controller dcvData;
   Opt_struct Opt;

   for (int column = 0; column < number_of_columns; column++){
      if(TestEnable_arg[column]){
//       HsioPpmuVerify_ARGUMENT_ARRAYS;  //Include macro for argument arrays.
// 	 tm_rslt result = NO_TEST;
// 	 int failCount = 0;
// 	 int noTestCount = 0;
// 	 int32 thloop = ev_ts->UserConfig.test_head;
// 	 from_dcv_controller dcvData;
// 	 Opt_struct Opt;
   Opt.column_number = column;

   Opt.ExecutionMode = ExecutionMode_arg[column];
   Opt.FV_high_pt = FV_high_pt_arg[column];
   Opt.FV_low_pt  = FV_low_pt_arg[column];
   Opt.FV_num_pts = FV_num_pts_arg[column];
   Opt.MV_high_pt = MV_high_pt_arg[column];
   Opt.MV_low_pt  = MV_low_pt_arg[column];
   Opt.MV_num_pts = MV_num_pts_arg[column];
   Opt.FI_rangeA_high_pt = FI_rangeA_high_pt_arg[column];
   Opt.FI_rangeA_low_pt  = FI_rangeA_low_pt_arg[column];
   Opt.FI_rangeA_num_pts = FI_rangeA_num_pts_arg[column];
   Opt.FI_rangeB_high_pt = FI_rangeB_high_pt_arg[column];
   Opt.FI_rangeB_low_pt  = FI_rangeB_low_pt_arg[column];
   Opt.FI_rangeB_num_pts = FI_rangeB_num_pts_arg[column];
   Opt.MI_rangeA_high_pt = MI_rangeA_high_pt_arg[column];
   Opt.MI_rangeA_low_pt  = MI_rangeA_low_pt_arg[column];
   Opt.MI_rangeA_num_pts = MI_rangeA_num_pts_arg[column];
   Opt.MI_rangeB_high_pt = MI_rangeB_high_pt_arg[column];
   Opt.MI_rangeB_low_pt  = MI_rangeB_low_pt_arg[column];
   Opt.MI_rangeB_num_pts = MI_rangeB_num_pts_arg[column];
   Opt.Vch_high_pt = Vch_high_pt_arg[column];
   Opt.Vch_low_pt  = Vch_low_pt_arg[column];
   Opt.Vch_num_pts = Vch_num_pts_arg[column];
   Opt.Vcl_high_pt = Vcl_high_pt_arg[column];
   Opt.Vcl_low_pt  = Vcl_low_pt_arg[column];
   Opt.Vcl_num_pts = Vcl_num_pts_arg[column];
   Opt.I_clamp_rangeA_high_pt = I_clamp_rangeA_high_pt_arg[column];
   Opt.I_clamp_rangeA_low_pt  = I_clamp_rangeA_low_pt_arg[column];
   Opt.I_clamp_rangeA_num_pts = I_clamp_rangeA_num_pts_arg[column];
   Opt.I_clamp_rangeB_high_pt = I_clamp_rangeB_high_pt_arg[column];
   Opt.I_clamp_rangeB_low_pt  = I_clamp_rangeB_low_pt_arg[column];
   Opt.I_clamp_rangeB_num_pts = I_clamp_rangeB_num_pts_arg[column];
   Opt.Enable_ForceCurrent_RngA = EnableForceCurrentRangeA_arg[column];
   Opt.Enable_ForceCurrent_RngB = EnableForceCurrentRangeB_arg[column];
   Opt.Enable_MeasureCurrent_RngA = EnableMeasureCurrentRangeA_arg[column];
   Opt.Enable_MeasureCurrent_RngB = EnableMeasureCurrentRangeB_arg[column];
   Opt.Enable_Current_Clamp_RngA = EnableCurrentClampRangeA_arg[column];
   Opt.Enable_Current_Clamp_RngB = EnableCurrentClampRangeB_arg[column];
   Opt.Guardband = Guardband_arg[column];
   Opt.ShowErrorAsPercent = ShowErrorAsPercent_arg[column];
   Opt.GeneratePlotData = GeneratePlotData_arg[column];
   
   Opt.EnableCornerRngATest = EnableCornerRngATest_arg[column];
   Opt.EnableCornerRngBTest = EnableCornerRngBTest_arg[column];
   Opt.Corner_v_start_pt = Corner_v_start_pt_arg[column];
   Opt.Corner_v_stop_pt = Corner_v_stop_pt_arg[column];
   Opt.Corner_i_rngA_start_pt = Corner_i_rngA_start_pt_arg[column];
   Opt.Corner_i_rngA_stop_pt = Corner_i_rngA_stop_pt_arg[column];
   Opt.Corner_i_rngB_start_pt = Corner_i_rngB_start_pt_arg[column];
   Opt.Corner_i_rngB_stop_pt = Corner_i_rngB_stop_pt_arg[column];
   Opt.Corner_i_num_pts = Corner_i_num_pts_arg[column];
   Opt.Corner_v_num_pts = Corner_v_num_pts_arg[column];
   Opt.plotData = NULL;

//    if(Opt.GeneratePlotData != NO_FILE)
  Opt.plotData = new DCV_PlotFile(Opt.GeneratePlotData);


   HsioPinGroupFilter OnePerSlot(TestPins_arg[column], 5);
   EV_Pgid onePerSlotPins = OnePerSlot.DlogGroup();//contains first pin on each hsio board based on original pingroup(not necessarily the same channel on each card)
   int  numOfHsioSlotsInstalled = onePerSlotPins.NumPins();
   evPinIterator onePinPerSlot(onePerSlotPins);
   
   int inst = 0, pinTC = 0;
   EV_Pgid pin;

   HsioDCVxferCalDataVerify::Load();
   HsioDCVxferCalDataVerify cal_val;
   HsioDCVxferCalDataVerify::xferCal res_val;

   onePinPerSlot.Start();
   for ( pin = onePinPerSlot.Next(); !onePinPerSlot.Done(); pin = onePinPerSlot.Next() ) {
      pinTC = pin.GetTCNum();
      inst = getHsioCardNum(pinTC);	
      cal_val.GetCal(res_val, pin);
      Opt.r32ma_cal_res[inst] = res_val.r32ma;
      Opt.r8ma_cal_res[inst] = res_val.r8ma;
   }


   HsioPinGroupFilter AllHsioPins(TestPins_arg[column], 0);//contains all hsio pins
   Opt.test_pins = AllHsioPins.DlogGroup();

   PreTestCleanup(Opt.test_pins);//put tester in known state

//    serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001); //to protect from others
//    write_int(STXBSTCTL, Opt.test_pins, 0x5000); //disable bist mode - normal operation
//    write_int(CMNCTL0,   Opt.test_pins, 0x2A);   //Holds qclk dividers in reset and Holds logic running on refclk in reset.

   //     write_int(BPEINH,     Opt.test_pins, 0x2); //missing in system reset; TEMPORARY
   //  write_int(BPMUMD,     Opt.test_pins, 0x552); //missing in system reset; TEMPORARY
   //  write_int(BPMUCHDIAG, Opt.test_pins, 0x1450); //missing in system reset; TEMPORARY
//    write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
   //  write_int(BCALRLYCTL, Opt.test_pins, 0x842A); //missing in system reset; TEMPORARY
   //  write_int(BDUTRLYCTL, Opt.test_pins, 0x2); //open dut relay //missing in system reset; TEMPORARY

   if (Opt.test_pins.NumPins() > 0)
   {
      if ( EnableForceVoltage_arg[column] == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Force Voltage"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuFVCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( EnableMeasureVoltage_arg[column] == TRUE ) {
	 
	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Measure Voltage"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuMVCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( Opt.Enable_ForceCurrent_RngA == TRUE || Opt.Enable_ForceCurrent_RngB == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Force Current"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuFICkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }


      if ( Opt.Enable_MeasureCurrent_RngA == TRUE || Opt.Enable_MeasureCurrent_RngB == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Measure Current"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuMICkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }

      if ( EnableVoltageClamp_arg[column] == TRUE ) {

	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Voltage Clamp"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuVClampCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }

      if ( Opt.Enable_Current_Clamp_RngA == TRUE || Opt.Enable_Current_Clamp_RngB == TRUE ) {
	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Current Clamp"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuIClampCkVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }

      if ( Opt.EnableCornerRngATest == TRUE || Opt.EnableCornerRngBTest == TRUE ) {
	 switch(Opt.ExecutionMode) {
         case (Verification):
	    dcvData.type = DcvVerifyType; dcvData.title = "hsiox_vrf: Ppmu Corner"; dcvData.registry = localHsioRegistry_vrf;
	    PpmuCornerVrf ppmuTest(&dcvData, Opt);
	    result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
	    break;
	 }
	 
	 if ( result == FAIL ) failCount += 1 ;
	 if ( result == NO_TEST ) noTestCount += 1 ; 
      }
   }
   //    write_int(LOOVCSR, Opt.test_pins, 0x6); //clear over-voltage fault flag; TEMPORARY
   //  write_int(BFAULT,  Opt.test_pins, 0xFF); //clear over-voltage fault flag; TEMPORARY
   write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
   
   tr_write_int(CBALL, ~0, 0x3, 0);
   tr_write_int(BPMUCFG, ~0, 0x8, 0);//set back to MV mode. Some testmethods require this mode at start. The current measure is setting MI mode on all pins blindly and not restoring.
   tr_write_int(CBALL, ~0, 0x2, 0);
   serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001);
      
   if (Opt.plotData != NULL) delete Opt.plotData;
      }
   }    
   if ( failCount ) return FAIL ;
   return( PASS ); 
 
} // HsioPpmuVerify::Execute */

//------------------------------------------------------------------------------
void HsioPpmuVerify::MakeReady( EVt_MethodStages  )
{
} // HsioPpmuVerify::MakeReady */

//------------------------------------------------------------------------------
void HsioPpmuVerify::StartUp( void )
{
} // HsioPpmuVerify::StartUp */

//------------------------------------------------------------------------------
boolean HsioPpmuVerify::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // HsioPpmuVerify::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue HsioPpmuVerify::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // HsioPpmuVerify::RTParamCheck */

//------------------------------------------------------------------------------
void HsioPpmuVerify::Reset( void )
{
} // HsioPpmuVerify::Reset */

//------------------------------------------------------------------------------
void HsioPpmuVerify::Release( void )
{
} // HsioPpmuVerify::Release */

//------------------------------------------------------------------------------
void HsioPpmuVerify::Help( void )
{
} // HsioPpmuVerify::Help */

//------------------------------------------------------------------------------
void HsioPpmuVerify::ProgramLoad( void )
{
} // HsioPpmuVerify::ProgramLoad */

//------------------------------------------------------------------------------
void HsioPpmuVerify::ProgramUnLoad( void )
{
} // HsioPpmuVerify::ProgramUnLoad */

//------------------------------------------------------------------------------
void HsioPpmuVerify::ProcessStart( void )
{
} // HsioPpmuVerify::ProcessStart */

//------------------------------------------------------------------------------
void HsioPpmuVerify::ProcessEnd( void )
{
} // HsioPpmuVerify::ProcessEnd */

//------------------------------------------------------------------------------
void HsioPpmuVerify::ResetRecover( void )
{
} // HsioPpmuVerify::ResetRecover */

//------------------------------------------------------------------------------
const char* HsioPpmuVerify::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // HsioPpmuVerify::CompileDate */

