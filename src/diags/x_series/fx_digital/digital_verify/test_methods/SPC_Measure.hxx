//******************************************************************************
//
//  Module : SPC_Measure.hxx
//  Purpose: Header file for SPC_Measure
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_SPC_MEASURE_HXX_)
#define _SPC_MEASURE_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class SPC_Measure : public evm_BaseTestMethod
{
   public: 
      enum EVs_TestMarker { EVs_TG1_H = 0,
                            EVs_TG1_ON_H = 1,
                            EVs_TG1_OFF_H = 2,
                            EVs_TG2_H = 3,
                            EVs_TG2_ON_H = 4,
                            EVs_TG2_OFF_H = 5,
                            EVs_TG3_H = 6,
                            EVs_TG3_ON_H = 7,
                            EVs_TG3_OFF_H = 8,
                            EVs_TG4_H = 9,
                            EVs_TG4_ON_H = 10,
                            EVs_TG4_OFF_H = 11,
                            EVs_TG1_L = 12,
                            EVs_TG1_ON_L = 13,
                            EVs_TG1_OFF_L = 14,
                            EVs_TG2_L = 15,
                            EVs_TG2_ON_L = 16,
                            EVs_TG2_OFF_L = 17,
                            EVs_TG3_L = 18,
                            EVs_TG3_ON_L = 19,
                            EVs_TG3_OFF_L = 20,
                            EVs_TG4_L = 21,
                            EVs_TG4_ON_L = 22,
                            EVs_TG4_OFF_L = 23,
                            EVs_TG1_ES_H = 24,
                            EVs_TG1_ES_L = 25,
                            EVs_TG1_OW_H = 26,
                            EVs_TG1_OW_L = 27,
                            EVs_TG2_ES_H = 28,
                            EVs_TG2_ES_L = 29,
                            EVs_TG2_CW_H = 30,
                            EVs_TG2_CW_L = 31,
                            EVs_MAX_PECFX2_TEST = 32,
                            EVs_TG3_ES_H = 33,
                            EVs_TG3_ES_L = 34,
                            EVs_TG3_OW_H = 35,
                            EVs_TG3_OW_L = 36,
                            EVs_TG4_ES_H = 37,
                            EVs_TG4_ES_L = 38,
                            EVs_TG4_CW_H = 39,
                            EVs_TG4_CW_L = 40
      }; // enum EVs_TestMarker
      enum EVs_LoadMode { EVs_Load_NA = 0,
                          EVs_Load_Active = 1,
                          EVs_Load_VTT = 2
      }; // enum EVs_LoadMode
      enum EVs_PinMode { EVs_NormalMode = 0,
                         EVs_MuxMode = 1,
                         EVs_DiffDrive = 2,
                         EVs_DiffComp = 3,
                         EVs_DiffBoth = 4
      }; // enum EVs_PinMode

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
      SPC_Measure( void );
      ~SPC_Measure( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   public:
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid 							  PinsUT;
      EV_IntArray                         Test_enable;
      EV_PinArray                         Test_pins;
      EV_IntArray                         Test_result;
      EV_FloatArray                       Test_period;
      EV_IntArray                         Test_marker;
      EV_FloatArray                       Test_marker_value;
      EV_IntArray                         Test_load_mode;
      EV_IntArray                         Test_pin_mode;
      arg_switch                          AnalysisArgs;
      EV_IntArray                         HaltOnTest;
      EV_IntArray                         HaltOnError;
      arg_switch                          CharacterizationArgs;
      EV_IntArray                         SaveDataToFile;
      EV_IntArray                         UseOldeDatalog;
      EV_IntArray                         LogHistogramOnly;
}; // class SPC_Measure */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define SPC_Measure_ARGUMENT_ARRAYS \
Seq_en*                             Test_enable_arg      = ( Seq_en* )Test_enable.GetArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
tm_rslt*                            Test_result_arg      = ( tm_rslt* )Test_result.GetArray(); \
tr_float_t*                         Test_period_arg      = ( tr_float_t* )Test_period.GetArray(); \
EVs_TestMarker*                     Test_marker_arg      = ( EVs_TestMarker* )Test_marker.GetArray(); \
tr_float_t*                         Test_marker_value_arg = ( tr_float_t* )Test_marker_value.GetArray(); \
EVs_LoadMode*                       Test_load_mode_arg   = ( EVs_LoadMode* )Test_load_mode.GetArray(); \
EVs_PinMode*                        Test_pin_mode_arg    = ( EVs_PinMode* )Test_pin_mode.GetArray(); \
boolean*                            HaltOnTest_arg       = ( boolean* )HaltOnTest.GetArray(); \
boolean*                            HaltOnError_arg      = ( boolean* )HaltOnError.GetArray(); \
boolean*                            SaveDataToFile_arg   = ( boolean* )SaveDataToFile.GetArray(); \
boolean*                            UseOldeDatalog_arg   = ( boolean* )UseOldeDatalog.GetArray(); \
boolean*                            LogHistogramOnly_arg = ( boolean* )LogHistogramOnly.GetArray(); \
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _SPC_MEASURE_HXX_
