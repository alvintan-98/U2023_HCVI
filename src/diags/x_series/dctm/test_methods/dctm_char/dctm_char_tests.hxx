//******************************************************************************
//
//  Module : dctm_char_tests.hxx
//  Purpose: Header file for dctm_char_tests
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DCTM_CHAR_TESTS_HXX_)
#define _DCTM_CHAR_TESTS_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class dctm_char_tests : public evm_BaseTestMethod
{
   public: 
      enum Flot_Type { No_plot = 0,
                       FFT_plot = 1,
                       TimeDomain_plot = 2
      }; // enum Flot_Type
      enum dctm_SourceRange { All_SourceRange = 0,
                              SourceRange_1_375V = 1,
                              SourceRange_2_75V = 2,
                              SourceRange_5_5V = 3,
                              SourceRange_11V = 4
      }; // enum dctm_SourceRange
      enum dctm_SourceSelect { DAC = 0,
                               GND = 1
      }; // enum dctm_SourceSelect
      enum dctm_instrument { Meter = 0,
                             Source = 1
      }; // enum dctm_instrument
      enum dctm_functions { AbsoluteMaxRating = 0,
                            DC_DUT_Connect = 1,
                            DC_Measure_Path = 2,
                            DC_Measure_Noise = 3,
                            Accuracy = 4,
                            Debug_loop = 5,
                            Rate_Meas = 6,
                            CrossBoard = 7
      }; // enum dctm_functions
      enum dctm_MeterRange { All_MeterRange = 0,
                             MeterRange_20mV = 1,
                             MeterRange_100mV = 2,
                             MeterRange_200mV = 3,
                             MeterRange_11V = 4
      }; // enum dctm_MeterRange
      enum dctm_MeterFilter { LOWPASS_200kHz = 0,
                              BYPASS = 1
      }; // enum dctm_MeterFilter
      enum dctm_MeterMode { AVERAGE_MODE = 0,
                            ACQUIRE_MODE = 1,
                            NUM_MODE = 2,
                            UNKNOWN_MODE = 3
      }; // enum dctm_MeterMode
      enum dctm_Dut_path { SIO_path = 0,
                           BP_path = 1,
			   IC_path = 2
      }; // enum dctm_Dut_path
      enum dctm_SourceDiffMode { Pseudo = 0,
                                 Full = 1
      }; // enum dctm_SourceDiffMode
      enum dctm_Plot_Source { Hi_Low = 0,
                              Differential = 1
      }; // enum dctm_Plot_Source

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );
      virtual void            Reset( void );
      virtual void            Release( void );
      virtual void            Help( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      dctm_char_tests( void );
      ~dctm_char_tests( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      EV_IntArray                         TestEnable;
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
      EV_PinArray                         PinUT;
      EV_IntArray                         Master_Slot;
      EV_IntArray                         Master_Pin;
      EV_IntArray                         Slave_Slot;
      EV_IntArray                         Slave_Pin;
      EV_IntArray                         DriveDebug_Code;
      EV_IntArray                         Enable_Plot;
      EV_IntArray                         GenericInt;
      EV_IntArray                         Genericboolean;
      EV_IntArray                         SourceRange2;
      EV_FloatArray                       Source_CM_Offset_Voltage2;
      EV_IntArray                         Source_CM_Offset_Mode2;
      EV_FloatArray                       SourceVoltage2;
      EV_FloatArray                       RateMeas_Start_Voltage;
      EV_FloatArray                       RateMeas_Stop_Voltage;
      EV_FloatArray                       RateMeas_Step_Voltage;
      EV_IntArray                         Instrument;
      EV_IntArray                         Items;
      EV_IntArray                         MeterRange;
      EV_IntArray                         MeterFilter;
      EV_IntArray                         MeterMode;
      EV_IntArray                         Meter_DUT_Path;
      EV_IntArray                         SourceRange;
      EV_FloatArray                       Source_CM_Offset_Voltage;
      EV_IntArray                         Source_CM_Offset_Mode;
      EV_FloatArray                       SourceVoltage;
      EV_IntArray                         Source_Diff_Mode;
      EV_IntArray                         Source_DUT_Path;
      EV_IntArray                         Meter_SampleSize;
      EV_IntArray                         Meter_DelayBeforeSampling;
      EV_IntArray                         Meter_NumberOfTrigger;
      EV_FloatArray                       BW_Lower_Bound;
      EV_FloatArray                       BW_Upper_Bound;
      EV_FloatArray                       Plot_SampleFrequency;
      EV_IntArray                         Plot_Data_Source;
      EV_IntArray                         Plot_DC_Removed;
      EV_IntArray                         Plot_ScaleX;
      EV_IntArray                         Plot_ScaleY;
      EV_FloatArray                       Plot_TimeDomain_X_Min;
      EV_FloatArray                       Plot_TimeDomain_X_Max;
      EV_FloatArray                       Plot_FFT_X_Min;
      EV_FloatArray                       Plot_FFT_X_Max;
      EV_FloatArray                       Plot_Y_Min;
      EV_FloatArray                       Plot_Y_Max;
      EV_IntArray                         DumpRawData;
}; // class dctm_char_tests */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define dctm_char_tests_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
evc_Pgid*                           PinUT_arg            = ( evc_Pgid* )PinUT.GetArray(); \
int*                                Master_Slot_arg      = ( int* )Master_Slot.GetArray(); \
int*                                Master_Pin_arg       = ( int* )Master_Pin.GetArray(); \
int*                                Slave_Slot_arg       = ( int* )Slave_Slot.GetArray(); \
int*                                Slave_Pin_arg        = ( int* )Slave_Pin.GetArray(); \
boolean*                            DriveDebug_Code_arg  = ( boolean* )DriveDebug_Code.GetArray(); \
Flot_Type*                          Enable_Plot_arg      = ( Flot_Type* )Enable_Plot.GetArray(); \
int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); \
boolean*                            Genericboolean_arg   = ( boolean* )Genericboolean.GetArray(); \
dctm_SourceRange*                   SourceRange2_arg     = ( dctm_SourceRange* )SourceRange2.GetArray(); \
tr_float_t*                         Source_CM_Offset_Voltage2_arg = ( tr_float_t* )Source_CM_Offset_Voltage2.GetArray(); \
dctm_SourceSelect*                  Source_CM_Offset_Mode2_arg = ( dctm_SourceSelect* )Source_CM_Offset_Mode2.GetArray(); \
tr_float_t*                         SourceVoltage2_arg   = ( tr_float_t* )SourceVoltage2.GetArray(); \
tr_float_t*                         RateMeas_Start_Voltage_arg = ( tr_float_t* )RateMeas_Start_Voltage.GetArray(); \
tr_float_t*                         RateMeas_Stop_Voltage_arg = ( tr_float_t* )RateMeas_Stop_Voltage.GetArray(); \
tr_float_t*                         RateMeas_Step_Voltage_arg = ( tr_float_t* )RateMeas_Step_Voltage.GetArray(); \
dctm_instrument*                    Instrument_arg       = ( dctm_instrument* )Instrument.GetArray(); \
dctm_functions*                     Items_arg            = ( dctm_functions* )Items.GetArray(); \
dctm_MeterRange*                    MeterRange_arg       = ( dctm_MeterRange* )MeterRange.GetArray(); \
dctm_MeterFilter*                   MeterFilter_arg      = ( dctm_MeterFilter* )MeterFilter.GetArray(); \
dctm_MeterMode*                     MeterMode_arg        = ( dctm_MeterMode* )MeterMode.GetArray(); \
dctm_Dut_path*                      Meter_DUT_Path_arg   = ( dctm_Dut_path* )Meter_DUT_Path.GetArray(); \
dctm_SourceRange*                   SourceRange_arg      = ( dctm_SourceRange* )SourceRange.GetArray(); \
tr_float_t*                         Source_CM_Offset_Voltage_arg = ( tr_float_t* )Source_CM_Offset_Voltage.GetArray(); \
dctm_SourceSelect*                  Source_CM_Offset_Mode_arg = ( dctm_SourceSelect* )Source_CM_Offset_Mode.GetArray(); \
tr_float_t*                         SourceVoltage_arg    = ( tr_float_t* )SourceVoltage.GetArray(); \
dctm_SourceDiffMode*                Source_Diff_Mode_arg = ( dctm_SourceDiffMode* )Source_Diff_Mode.GetArray(); \
dctm_Dut_path*                      Source_DUT_Path_arg  = ( dctm_Dut_path* )Source_DUT_Path.GetArray(); \
int*                                Meter_SampleSize_arg = ( int* )Meter_SampleSize.GetArray(); \
int*                                Meter_DelayBeforeSampling_arg = ( int* )Meter_DelayBeforeSampling.GetArray(); \
int*                                Meter_NumberOfTrigger_arg = ( int* )Meter_NumberOfTrigger.GetArray(); \
tr_float_t*                         BW_Lower_Bound_arg   = ( tr_float_t* )BW_Lower_Bound.GetArray(); \
tr_float_t*                         BW_Upper_Bound_arg   = ( tr_float_t* )BW_Upper_Bound.GetArray(); \
tr_float_t*                         Plot_SampleFrequency_arg = ( tr_float_t* )Plot_SampleFrequency.GetArray(); \
dctm_Plot_Source*                   Plot_Data_Source_arg = ( dctm_Plot_Source* )Plot_Data_Source.GetArray(); \
boolean*                            Plot_DC_Removed_arg  = ( boolean* )Plot_DC_Removed.GetArray(); \
boolean*                            Plot_ScaleX_arg      = ( boolean* )Plot_ScaleX.GetArray(); \
boolean*                            Plot_ScaleY_arg      = ( boolean* )Plot_ScaleY.GetArray(); \
tr_float_t*                         Plot_TimeDomain_X_Min_arg = ( tr_float_t* )Plot_TimeDomain_X_Min.GetArray(); \
tr_float_t*                         Plot_TimeDomain_X_Max_arg = ( tr_float_t* )Plot_TimeDomain_X_Max.GetArray(); \
tr_float_t*                         Plot_FFT_X_Min_arg   = ( tr_float_t* )Plot_FFT_X_Min.GetArray(); \
tr_float_t*                         Plot_FFT_X_Max_arg   = ( tr_float_t* )Plot_FFT_X_Max.GetArray(); \
tr_float_t*                         Plot_Y_Min_arg       = ( tr_float_t* )Plot_Y_Min.GetArray(); \
tr_float_t*                         Plot_Y_Max_arg       = ( tr_float_t* )Plot_Y_Max.GetArray(); \
boolean*                            DumpRawData_arg      = ( boolean* )DumpRawData.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _DCTM_CHAR_TESTS_HXX_
