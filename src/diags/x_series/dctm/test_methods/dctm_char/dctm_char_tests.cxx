//******************************************************************************
//
//  Module : dctm_char_tests.cxx
//  Purpose: Source file for dctm_char_tests
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <diagOpVar.hxx>
#include "dctm_lib.hxx"
#include "Source_DC_Connect_Tests.hxx"
#include "Source_DC_loop.hxx"
#include "Source_DC_RateMeasurement.hxx"
#include "Source_DC_Noise_Tests.hxx"
#include "Source_DC_NoneZeroNoise.hxx"
#include "Meter_DC_Stability.hxx"
#include "Meter_DC_Noise_Tests.hxx"
#include "Meter_DC_DUT_Tests.hxx"
#include "Meter_DC_MeasurePath_Tests.hxx"
#include "dctm_char_tests.hxx"
#include "dctm_char_tests.mid"
#include "TestIDRegistry.hxx"

#include "SetDcvDlog.cpp"       // Code for setDcvDlogPntrs()

//------------------------------------------------------------------------------
// Method: 			Execute
// Description:		Performs the complete test
//                  ( iterates through all Slots and Channels and call all tests )
// Preconditions:	OpVars and TestToolVars
// 						MaxNumberDlogParameters
// 						MaxNumberDlogFailures
// 						BreakOnFail
// 						BreakInTest
// 						SlotNums
// 						ChannelNums
// 						EnableAllTests
// 						<Test1Name>_Enabled
// 						<Test2Name>_Enabled etc...
// 						SingleStepMode
// 						BreakInTestNum
// 						FactoryTestMode
// 						output_all_results
// 						output_fail_results
// 						ignore_power_faults
// 						scm_chans_only
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------

tm_rslt dctm_char_tests::Execute( void )
{
    DiagCriteriaFlt DLog;            // datalogger class
    boolean rtnBool = false;         // boolean for Execute return value
    boolean isOK = false;            // boolean for intermediate operation use
    char title[256];
    int numChans = 4;

    //=========================================================================
    // Initialize the Method Class from the OpTool Operator Variables
    //=========================================================================

    Opvar_struct Opt;

    User_Select (Opt);

    local_struct local;

    setDcvDlogPntrs(localRegistry);

    boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray();
    evc_Pgid*                           PinUT_arg            = ( evc_Pgid* )PinUT.GetArray();
    int*                                Master_Slot_arg      = ( int* )Master_Slot.GetArray(); 
    int*                                Master_Pin_arg       = ( int* )Master_Pin.GetArray(); 
    int*                                Slave_Slot_arg       = ( int* )Slave_Slot.GetArray(); 
    int*                                Slave_Pin_arg        = ( int* )Slave_Pin.GetArray(); 
    int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
    int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray();
    boolean*                            DriveDebug_Code_arg  = ( boolean* )DriveDebug_Code.GetArray(); 
    Flot_Type*                          Enable_Plot_arg      = ( Flot_Type* )Enable_Plot.GetArray(); 
    int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
    boolean*                            Genericboolean_arg   = ( boolean* )Genericboolean.GetArray(); 
    dctm_SourceRange*                   SourceRange2_arg     = ( dctm_SourceRange* )SourceRange2.GetArray(); 
    tr_float_t*                         Source_CM_Offset_Voltage2_arg = ( tr_float_t* )Source_CM_Offset_Voltage2.GetArray(); 
    dctm_SourceSelect*                  Source_CM_Offset_Mode2_arg = ( dctm_SourceSelect* )Source_CM_Offset_Mode2.GetArray(); 
    tr_float_t*                         SourceVoltage2_arg   = ( tr_float_t* )SourceVoltage2.GetArray(); 
    tr_float_t*                         RateMeas_Start_Voltage_arg = ( tr_float_t* )RateMeas_Start_Voltage.GetArray(); 
    tr_float_t*                         RateMeas_Stop_Voltage_arg = ( tr_float_t* )RateMeas_Stop_Voltage.GetArray(); 
    tr_float_t*                         RateMeas_Step_Voltage_arg = ( tr_float_t* )RateMeas_Step_Voltage.GetArray(); 
    dctm_instrument*                    Instrument_arg       = ( dctm_instrument* )Instrument.GetArray();
    dctm_functions*                     Items_arg            = ( dctm_functions* )Items.GetArray();
    dctm_MeterRange*                    MeterRange_arg       = ( dctm_MeterRange* )MeterRange.GetArray(); 
    dctm_MeterFilter*                   MeterFilter_arg      = ( dctm_MeterFilter* )MeterFilter.GetArray(); 
    dctm_MeterMode*                     MeterMode_arg        = ( dctm_MeterMode* )MeterMode.GetArray(); 
    dctm_Dut_path*                      Meter_DUT_Path_arg   = ( dctm_Dut_path* )Meter_DUT_Path.GetArray(); 
    dctm_SourceRange*                   SourceRange_arg      = ( dctm_SourceRange* )SourceRange.GetArray(); 
    tr_float_t*                         Source_CM_Offset_Voltage_arg = ( tr_float_t* )Source_CM_Offset_Voltage.GetArray(); 
    dctm_SourceSelect*                  Source_CM_Offset_Mode_arg = ( dctm_SourceSelect* )Source_CM_Offset_Mode.GetArray(); 
    tr_float_t*                         SourceVoltage_arg    = ( tr_float_t* )SourceVoltage.GetArray(); 
    dctm_SourceDiffMode*                Source_Diff_Mode_arg = ( dctm_SourceDiffMode* )Source_Diff_Mode.GetArray();
    dctm_Dut_path*                      Source_DUT_Path_arg  = ( dctm_Dut_path* )Source_DUT_Path.GetArray(); 
    int*                                Meter_SampleSize_arg = ( int* )Meter_SampleSize.GetArray(); 
    int*                                Meter_DelayBeforeSampling_arg = ( int* )Meter_DelayBeforeSampling.GetArray(); 
    int*                                Meter_NumberOfTrigger_arg = ( int* )Meter_NumberOfTrigger.GetArray(); 
    tr_float_t*                         BW_Lower_Bound_arg   = ( tr_float_t* )BW_Lower_Bound.GetArray(); 
    tr_float_t*                         BW_Upper_Bound_arg   = ( tr_float_t* )BW_Upper_Bound.GetArray(); 
    tr_float_t*                         Plot_SampleFrequency_arg = ( tr_float_t* )Plot_SampleFrequency.GetArray(); 
    dctm_Plot_Source*                   Plot_Data_Source_arg = ( dctm_Plot_Source* )Plot_Data_Source.GetArray(); 
    boolean*                            Plot_DC_Removed_arg  = ( boolean* )Plot_DC_Removed.GetArray(); 
    boolean*                            Plot_ScaleX_arg      = ( boolean* )Plot_ScaleX.GetArray(); 
    boolean*                            Plot_ScaleY_arg      = ( boolean* )Plot_ScaleY.GetArray(); 
    tr_float_t*                         Plot_TimeDomain_X_Min_arg = ( tr_float_t* )Plot_TimeDomain_X_Min.GetArray(); 
    tr_float_t*                         Plot_TimeDomain_X_Max_arg = ( tr_float_t* )Plot_TimeDomain_X_Max.GetArray(); 
    tr_float_t*                         Plot_FFT_X_Min_arg   = ( tr_float_t* )Plot_FFT_X_Min.GetArray(); 
    tr_float_t*                         Plot_FFT_X_Max_arg   = ( tr_float_t* )Plot_FFT_X_Max.GetArray(); 
    tr_float_t*                         Plot_Y_Min_arg       = ( tr_float_t* )Plot_Y_Min.GetArray(); 
    tr_float_t*                         Plot_Y_Max_arg       = ( tr_float_t* )Plot_Y_Max.GetArray(); 
    boolean*                            DumpRawData_arg      = ( boolean* )DumpRawData.GetArray(); 
    int                                 number_of_columns    = TestEnable.GetNumOfElements();
    int column = 0;
    for (column = 0; column < number_of_columns; column++)
    {
       NumberOfTests_arg[column] = 0;
       NumberOfFails_arg[column] = 0;
    }
    TotalTests = 0;
    TotalFails = 0;

    //=========================================================================
    // Main loop
    //=========================================================================

    for ( column = 0; column < number_of_columns; column++)
    {
      if (!TestEnable_arg[column] || tr_sp->reset_flag != EVs_RUN_MODE)
         continue;
    
      //Initialize local variables

      local.column = column;
      local.genericInt  = GenericInt_arg[column];
      local.genericbool  = Genericboolean_arg[column];
      snprintf(local.testname,sizeof(local.testname),"dctm_char: %s",(char*)(EV_NS(evc_RunTime::GetTestColTitle(column))));
      local.debugCode = DriveDebug_Code_arg[column];
      local.Samplesize = Meter_SampleSize_arg[column];
      local.DelaybforeSample = Meter_DelayBeforeSampling_arg[column];
      local.NoOfTrigger = Meter_NumberOfTrigger_arg[column];
      local.raw_data_dump = DumpRawData_arg[column];
      local.SrcRange = SourceRange_arg[column];
      local.SrcRange2 = SourceRange2_arg[column];
      local.SrcMode = Source_Diff_Mode_arg[column];
      local.SrcVolt = SourceVoltage_arg[column];
      local.SrcVolt2 = SourceVoltage2_arg[column];
      local.SrcStartRateMeas = RateMeas_Start_Voltage_arg[column];
      local.SrcStopRateMeas = RateMeas_Stop_Voltage_arg[column];
      local.SrcStepRateMeas = RateMeas_Step_Voltage_arg[column];
      local.SrcComOffset = Source_CM_Offset_Voltage_arg[column];
      local.SrcComOffset2 = Source_CM_Offset_Voltage2_arg[column];
      local.SrcCMOffsetMode = Source_CM_Offset_Mode_arg[column];
      local.SrcCMOffsetMode2 = Source_CM_Offset_Mode2_arg[column];
      local.Source_to_DUT_Path = Source_DUT_Path_arg[column];
      local.MtrRange = MeterRange_arg[column];
      local.MtrFilter = MeterFilter_arg[column];
      local.MtrMode = MeterMode_arg[column];
      local.Meter_to_DUT_Path = Meter_DUT_Path_arg[column];
      local.BW_Lower = BW_Lower_Bound_arg[column];
      local.BW_Upper = BW_Upper_Bound_arg[column];
      local.PlotEnable = Enable_Plot_arg[column];
      local.PlotDataSource = Plot_Data_Source_arg[column];
      local.PlotDCRemoved = Plot_DC_Removed_arg[column];
      local.ScaleX = Plot_ScaleX_arg[column];  
      local.ScaleY = Plot_ScaleY_arg[column];  
      local.Plot_xMin = Plot_FFT_X_Min_arg[column];
      local.Plot_xMax = Plot_FFT_X_Max_arg[column];
      local.Plot_yMin = Plot_Y_Min_arg[column];
      local.Plot_yMax = Plot_Y_Max_arg[column];
      local.SampleFreq = (int)Plot_SampleFrequency_arg[column];
      local.Master_Slot = Master_Slot_arg[column];
      local.Master_Pin  = Master_Pin_arg[column];
      local.Slave_Slot  = Slave_Slot_arg[column];
      local.Slave_Pin = Slave_Pin_arg[column];

       switch (Instrument_arg[column]){
          case Source:
          {
             switch (Items_arg[column]){
                case DC_DUT_Connect: 
                   DC_Source_Connect_Test(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                   break;
                case DC_Measure_Path:
                   break;
                case DC_Measure_Noise:
                   DC_Source_Noise_Test(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                   break;
                case Debug_loop:
                   DC_Source_loop(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                  break;
                case Rate_Meas:
                   DC_Source_RateMeasurement(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                  break;
                case CrossBoard:
                   Source_DC_NoneZeroNoise(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                  break;
                default:
                   break;
             }
             break;
          }
          case Meter:
          {
             switch (Items_arg[column])
             {
                case DC_DUT_Connect: 
                   DCMeter_DUT_Tests(Opt,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                   break;
                case DC_Measure_Path:
                   DCMeter_InputResistance_Test(Opt,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                   break;
                case DC_Measure_Noise:
                   DCMeter_MeasureNoise_Tests(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                   break;	
                case Debug_loop:
                   DC_Meter_Stability(Opt,local,NumberOfTests_arg[column], NumberOfFails_arg[column]);
                  break;
                default:
                   break;
             }	
             break;
          }		
          default:
             break;
       }
       TotalTests += NumberOfTests_arg[column];
       TotalFails += NumberOfFails_arg[column];
    } 
    // Determine the Test Pass/Fall Result
//     rtnBool = DLog.getTestResult();
    EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
    
    EVt_TM_RETURN(EVt_global_result, EVt_result_colors);  //  Returns to Test Indicator Box in upper right corner
//     return(( tm_rslt )rtnBool ); 
} // dctm_char_tests::Execute */

//------------------------------------------------------------------------------
// EV_Method:			MakeReady
//------------------------------------------------------------------------------
void dctm_char_tests::MakeReady( EVt_MethodStages  )
{
} // dctm_char_tests::MakeReady */

static int valS=0;
//------------------------------------------------------------------------------
// EV_Method:			StartUp
//------------------------------------------------------------------------------
void dctm_char_tests::StartUp( void )
{
} // dctm_char_tests::StartUp */

static int valPC=0;
//------------------------------------------------------------------------------
// EV_Method:			ParamCheck
//------------------------------------------------------------------------------
boolean dctm_char_tests::ParamCheck( void )
{
    return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // dctm_char_tests::ParamCheck */

static int valRPC=0;
//------------------------------------------------------------------------------
// EV_Method:			RTParamCheck
//------------------------------------------------------------------------------
evm_ReturnValue dctm_char_tests::RTParamCheck( boolean &result )
{
    result = (( boolean )TRUE );  // default result; need to be replaced by programmer
    return( 0 );  // default return; need to be replaced by programmer
} // dctm_char_tests::RTParamCheck */

static int valRt=0;
//------------------------------------------------------------------------------
// EV_Method:			Reset
//------------------------------------------------------------------------------
void dctm_char_tests::Reset( void )
{
} // dctm_char_tests::Reset */

static int valRl=0;
//------------------------------------------------------------------------------
// EV_Method:			Release
//------------------------------------------------------------------------------
void dctm_char_tests::Release( void )
{
} // dctm_char_tests::Release */

static int valH=0;
//------------------------------------------------------------------------------
// EV_Method:			Help
//------------------------------------------------------------------------------
void dctm_char_tests::Help( void )
{
} // dctm_char_tests::Help */

static int valPL=0;
//------------------------------------------------------------------------------
// EV_Method:			ProgramLoad
//------------------------------------------------------------------------------
void dctm_char_tests::ProgramLoad( void )
{
} // dctm_char_tests::ProgramLoad */

static int valPU=0;
//------------------------------------------------------------------------------
// EV_Method:			ProgramUnLoad
//------------------------------------------------------------------------------
void dctm_char_tests::ProgramUnLoad( void )
{
} // dctm_char_tests::ProgramUnLoad */

static int valPS=0;
//------------------------------------------------------------------------------
// EV_Method:			ProcessStart
//------------------------------------------------------------------------------
void dctm_char_tests::ProcessStart( void )
{
} // dctm_char_tests::ProcessStart */

static int valPE=0;
//------------------------------------------------------------------------------
// EV_Method:			ProcessEnd
//------------------------------------------------------------------------------
void dctm_char_tests::ProcessEnd( void )
{
} // dctm_char_tests::ProcessEnd */

static int valRR=0;
//------------------------------------------------------------------------------
// EV_Method:			ResetRecover
//------------------------------------------------------------------------------
void dctm_char_tests::ResetRecover( void )
{
} // dctm_char_tests::ResetRecover */

static int valCD=0;
//------------------------------------------------------------------------------
// EV_Method:			CompileDate
//------------------------------------------------------------------------------
const char* dctm_char_tests::CompileDate( void )
{
    return( __DATE__ " " __TIME__ );
} 
// dctm_char_tests::CompileDate */


