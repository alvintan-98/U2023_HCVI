//******************************************************************************
//
//  Module : PeicDiagsTM.cxx
//  Purpose: Source file for PeicDiagsTM
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "PeicDiagsTM.hxx"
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
#include "PeicDiagsTM.mid"
#include "PathResistanceTest.hxx"
#include <diagCriteria.hxx>
#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup

using namespace DCV;

const char* EVt_result_colors[] = {
					"red",     // FAIL
                    "green",   // PASS
                    "orange",  // DUT_SETUP_FAIL
                    "magenta", // PARAM_FAIL
                    "blue",    // SEARCH_FAIL
                    "cyan",    // TIME_OUT_FAIL
                    "white",   // NO_TEST
                    "grey",    // FLOW_SIM_OFF
                    "cyan",    // REPAIRABLE
                    "yellow",  // RANDOM_PASS_25
                    "yellow",  // RANDOM_PASS_50
                    "yellow",  // RANDOM_PASS_75
                    "yellow"   // RANDOM_PASS_90
                    };
//------------------------------------------------------------------------------
tm_rslt PeicDiagsTM::Execute( void )
{   PeicDiagsTM_ARGUMENT_ARRAYS;

   const EV_Pgid& tempPinsUT(PinsUT);
   XS_VerifyPinGroup(tempPinsUT);

   tm_rslt        Test_result = NO_TEST,Column_result = NO_TEST, Final_result = NO_TEST;
   EV_Pgid        test_pins;
   int            num_pins = 0;;
   int            thloop   = ev_ts->UserConfig.test_head;
   int            column = 0;
   char           datastr[1024];
   boolean        StoredState;    // save current status
   boolean        relaytst;
   boolean        loadboard_status = FALSE;
   int            NumberOfColumns = Test_enable.GetNumOfElements();

   dcv_PinFilter     PinFilter;

   DiagCriteriaFlt   Logger;
   DiagCriteriaInt   LoggerInt;
   EVO_FlowNode *TempNode = ev_RunTime.GetEVOFlowNode ();
   StoredState	    = EV_CURTP -> GetSSFlag( );// save current status
   STORED_STATE_OFF;

   for (column = 0; column < NumberOfColumns; column++)
   {
      tm_rslt Column_result  = NO_TEST;
      if (!Test_enable_arg[column] || tr_sp->reset_flag != EVs_RUN_MODE)
         continue;

      PecVerOpt_struct PecVerOpt;

      PecVerOpt.Impedance_verify_I = Impedance_verify_I_arg[column];
      PecVerOpt.boardType = Board_type_arg[column];

	 if (Relay_loop_count_arg[column] > 0)
      {
         if (Relay_loop_count_arg[column] <= MAX_RELAY_LOOP)
            PecVerOpt.Relay_loop_count = Relay_loop_count_arg[column];
         else
         {
            printf("Maximum relay loop count of %d execeded!\n, Setting max to %d\n", MAX_RELAY_LOOP, MAX_RELAY_LOOP);
            PecVerOpt.Relay_loop_count = MAX_RELAY_LOOP;
         }
      }
      PecVerOpt.Guardband = Guardband_arg[column];
      PecVerOpt.Factory_Relay_Test = Factory_Relay_Test_arg[column];

      std::string taskname;
      switch(PecVerOpt.boardType)
      {
         case Pec_FX:
         PecVerOpt.test_pins = PinFilter.GetFxPins(tempPinsUT);
         taskname = "FX";
	 break;
         case Pec_HV:
         PecVerOpt.test_pins = PinFilter.GetHvPins(tempPinsUT);
         taskname = "HV";
	 break;
         case Pec_HS:
         PecVerOpt.test_pins = PinFilter.GetHsPins(tempPinsUT);
         taskname = "HS";
	 break;
         case Pec_HD:
         PecVerOpt.test_pins = PinFilter.GetHdPins(tempPinsUT);
         taskname = "HD";
         break;
      }

      test_pins = PecVerOpt.test_pins;

      // don't run if no pins are configured
      if (test_pins.NumPins() > 0)
      {
    	  sprintf(datastr, "Check_Path_Resistance_PEC%s", taskname.c_str());
         //sprintf(datastr, EV_NS(evc_RunTime::GetTestColTitle(column)));

         Logger.displayTestTitle(EV_NS(datastr));



//*************************************************************
//    start DIAG_TH
//*************************************************************

//********************************************************************************************
//         Relay Test                                  
//********************************************************************************************
        if( Enable_path_resistance_test_arg[column] ){
	   Test_result = PathResistanceTest(PecVerOpt);
	   if ( Column_result != FAIL )
	      Column_result = Test_result;      
	}  
//********************************************************************************************
//********************************************************************************************
        if ( Final_result != FAIL )
           Final_result = Column_result;
      
        } //if( num_pins > 0 )...
      }//column
      EV_CURTP -> SetSSFlag ( StoredState ); // return to previous stored state state
   EVt_TM_RETURN(Final_result, EVt_result_colors);   
} // PeicDiagsTM::Execute */

//------------------------------------------------------------------------------
void PeicDiagsTM::MakeReady( EVt_MethodStages  )
{
} // PeicDiagsTM::MakeReady */

//------------------------------------------------------------------------------
void PeicDiagsTM::StartUp( void )
{
} // PeicDiagsTM::StartUp */

//------------------------------------------------------------------------------
boolean PeicDiagsTM::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // PeicDiagsTM::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue PeicDiagsTM::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // PeicDiagsTM::RTParamCheck */

//------------------------------------------------------------------------------
void PeicDiagsTM::Reset( void )
{
} // PeicDiagsTM::Reset */

//------------------------------------------------------------------------------
void PeicDiagsTM::Release( void )
{
} // PeicDiagsTM::Release */

//------------------------------------------------------------------------------
void PeicDiagsTM::Help( void )
{
} // PeicDiagsTM::Help */

//------------------------------------------------------------------------------
void PeicDiagsTM::ProgramLoad( void )
{
} // PeicDiagsTM::ProgramLoad */

//------------------------------------------------------------------------------
void PeicDiagsTM::ProgramUnLoad( void )
{
} // PeicDiagsTM::ProgramUnLoad */

//------------------------------------------------------------------------------
void PeicDiagsTM::ProcessStart( void )
{
} // PeicDiagsTM::ProcessStart */

//------------------------------------------------------------------------------
void PeicDiagsTM::ProcessEnd( void )
{
} // PeicDiagsTM::ProcessEnd */

//------------------------------------------------------------------------------
void PeicDiagsTM::ResetRecover( void )
{
} // PeicDiagsTM::ResetRecover */

//------------------------------------------------------------------------------
const char* PeicDiagsTM::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PeicDiagsTM::CompileDate */

