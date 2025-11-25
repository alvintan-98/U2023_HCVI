/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIROTest.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 04/29/10 17:44:29
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIROTest.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
      
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIROTest.hxx                     ***/
/***                                                                 ***/
/***  This routine is supported by enVision R15.x.x OS and later     ***/
/***  TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX                    ***/
/***                                                                 ***/
/***                 Revision History:                               ***/
/***  hho   1.1     04/29/10    First release of TIROTest            ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIROTest.hxx
//  Purpose: Header file for TIROTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIROTEST_HXX_)
#define _TIROTEST_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TIROTest : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );

      // The following functions are coded by the MethodTool in the mid file.
      TIROTest( void );
      ~TIROTest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadColumn( Shmptr1dArray& the_lp, int column );
      virtual void  UnLoadColumn( Shmptr1dArray& the_lp, int column );
      virtual boolean LoadByColumn() { return TRUE; }
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                         Test_enable;
      EV_PinArray                         Test_pins;
      EV_IntArray                         Test_result;
      EV_PinArray                         Input_pin;
      EV_PinArray                         Output_pin;
      EV_ArgStrArray                      R01_Select_Str;
      EV_IntArray                         R01_Select_Label;
      EV_ArgStrArray                      R02_Select_Str;
      EV_IntArray                         R02_Select_Label;
      EV_ArgStrArray                      IRO_Select_Str;
      EV_IntArray                         IRO_Select_Label;
      EV_ArgStrArray                      Osc_Enable_Str;
      EV_IntArray                         Osc_Enable_Label;
      EV_ArgStrArray                      DIV_Select_Str;
      EV_IntArray                         DIV_Select_Label;
      EV_ArgStrArray                      Down_Cntr_Str;
      EV_IntArray                         Down_Cntr_Label;
      EV_ArgStrArray                      Osc1_TWVar;
      EV_ArgStrArray                      Osc2_TWVar;
      EV_IntArray                         Max_Count_Bits;
      EV_ArrayIdArray                     RO_Bits_Addr;
      EV_IntArray                         Pattern_index;
      EV_IntArray                         RO_Cntr_Label;
      EV_ObjectArray                      Levels_setup;
      EV_ObjectArray                      Micro_flow_sequence;
      EV_FloatArray                       Low_limit;
      EV_FloatArray                       High_limit;
      EV_ArgStrArray                      RO_OutStr;
      EV_IntArray                         DIV_Select_Value;
      EV_IntArray                         Down_Cntr_Value;
      EV_ArgStrArray                      RO1_Cntr_Str;
      EV_IntArray                         RO1_Value;
      EV_FloatArray                       Osc1_Freq;
      EV_ArgStrArray                      RO2_Cntr_Str;
      EV_IntArray                         RO2_Value;
      EV_FloatArray                       Osc2_Freq;
      arg_switch                          Analysis_switch;
      EV_IntArray                         Simulate_results;
      EV_IntArray                         Simulator_measurement;
      EV_IntArray                         Disable_pattern_datalog;
      EV_IntArray                         Execute_sites_serially;
      EV_IntArray                         Log_enable;
      EV_PinArray                         Analysis_pins;
      EV_IntArray                         Post_process_expression;
      arg_switch                          Characterization_switch;
      EV_IntArray                         Characterization_enable;
      EV_PinArray                         Characterization_pins;
      EV_IntArray                         Characterize_by_pin;
      EV_IntArray                         Acquisition_method;
      EV_ObjectArray                      Independent_axis;
      EV_ObjectArray                      Micro_flow_control;
      EV_ObjectArray                      Dependent_axis;
      EV_IntArray                         Characterization_enable_1;
      EV_PinArray                         Characterization_pins_1;
      EV_IntArray                         Characterize_by_pin_1;
      EV_IntArray                         Acquisition_method_1;
      EV_ObjectArray                      Independent_axis_1;
      EV_ObjectArray                      Micro_flow_control_1;
      EV_ObjectArray                      Dependent_axis_1;
      EV_IntArray                         Characterization_enable_2;
      EV_PinArray                         Characterization_pins_2;
      EV_IntArray                         Characterize_by_pin_2;
      EV_IntArray                         Acquisition_method_2;
      EV_ObjectArray                      Independent_axis_2;
      EV_ObjectArray                      Micro_flow_control_2;
      EV_ObjectArray                      Dependent_axis_2;
      EV_IntArray                         Characterization_enable_3;
      EV_PinArray                         Characterization_pins_3;
      EV_IntArray                         Characterize_by_pin_3;
      EV_IntArray                         Acquisition_method_3;
      EV_ObjectArray                      Independent_axis_3;
      EV_ObjectArray                      Micro_flow_control_3;
      EV_ObjectArray                      Dependent_axis_3;
      EV_IntArray                         Characterization_enable_4;
      EV_PinArray                         Characterization_pins_4;
      EV_IntArray                         Characterize_by_pin_4;
      EV_IntArray                         Acquisition_method_4;
      EV_ObjectArray                      Independent_axis_4;
      EV_ObjectArray                      Micro_flow_control_4;
      EV_ObjectArray                      Dependent_axis_4;
      EV_IntArray                         Characterization_enable_5;
      EV_PinArray                         Characterization_pins_5;
      EV_IntArray                         Characterize_by_pin_5;
      EV_IntArray                         Acquisition_method_5;
      EV_ObjectArray                      Independent_axis_5;
}; // class TIROTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIROTest_ARGUMENT_ARRAYS \
ev_multi_int32*                     Test_enable_arg      = ( ev_multi_int32* )Test_enable.GetMultiArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
ev_multi_int32*                     Test_result_arg      = ( ev_multi_int32* )Test_result.GetMultiArray(); \
evc_Pgid*                           Input_pin_arg        = ( evc_Pgid* )Input_pin.GetArray(); \
evc_Pgid*                           Output_pin_arg       = ( evc_Pgid* )Output_pin.GetArray(); \
EV_String*                          R01_Select_Str_arg   = ( EV_String* )R01_Select_Str.GetArray(); \
int32*                              R01_Select_Label_arg = ( int32* )R01_Select_Label.GetArray(); \
EV_String*                          R02_Select_Str_arg   = ( EV_String* )R02_Select_Str.GetArray(); \
int32*                              R02_Select_Label_arg = ( int32* )R02_Select_Label.GetArray(); \
EV_String*                          IRO_Select_Str_arg   = ( EV_String* )IRO_Select_Str.GetArray(); \
int32*                              IRO_Select_Label_arg = ( int32* )IRO_Select_Label.GetArray(); \
EV_String*                          Osc_Enable_Str_arg   = ( EV_String* )Osc_Enable_Str.GetArray(); \
int32*                              Osc_Enable_Label_arg = ( int32* )Osc_Enable_Label.GetArray(); \
EV_String*                          DIV_Select_Str_arg   = ( EV_String* )DIV_Select_Str.GetArray(); \
int32*                              DIV_Select_Label_arg = ( int32* )DIV_Select_Label.GetArray(); \
EV_String*                          Down_Cntr_Str_arg    = ( EV_String* )Down_Cntr_Str.GetArray(); \
int32*                              Down_Cntr_Label_arg  = ( int32* )Down_Cntr_Label.GetArray(); \
EV_String*                          Osc1_TWVar_arg       = ( EV_String* )Osc1_TWVar.GetArray(); \
EV_String*                          Osc2_TWVar_arg       = ( EV_String* )Osc2_TWVar.GetArray(); \
int*                                Max_Count_Bits_arg   = ( int* )Max_Count_Bits.GetArray(); \
evc_ArrayId*                        RO_Bits_Addr_arg     = ( evc_ArrayId* )RO_Bits_Addr.GetArray(); \
int*                                Pattern_index_arg    = ( int* )Pattern_index.GetArray(); \
int32*                              RO_Cntr_Label_arg    = ( int32* )RO_Cntr_Label.GetArray(); \
BaseSymbol**                        Levels_setup_arg     = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                        Micro_flow_sequence_arg = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
ev_multi_float*                     Low_limit_arg        = ( ev_multi_float* )Low_limit.GetMultiArray(); \
const char**                        Low_limit_unit       = Low_limit.GetUnit(); \
ev_multi_float*                     High_limit_arg       = ( ev_multi_float* )High_limit.GetMultiArray(); \
const char**                        High_limit_unit      = High_limit.GetUnit(); \
ev_multi_str*                       RO_OutStr_arg        = ( ev_multi_str* )RO_OutStr.GetMultiArray(); \
ev_multi_int32*                     DIV_Select_Value_arg = ( ev_multi_int32* )DIV_Select_Value.GetMultiArray(); \
ev_multi_int32*                     Down_Cntr_Value_arg  = ( ev_multi_int32* )Down_Cntr_Value.GetMultiArray(); \
ev_multi_str*                       RO1_Cntr_Str_arg     = ( ev_multi_str* )RO1_Cntr_Str.GetMultiArray(); \
ev_multi_int32*                     RO1_Value_arg        = ( ev_multi_int32* )RO1_Value.GetMultiArray(); \
ev_multi_float*                     Osc1_Freq_arg        = ( ev_multi_float* )Osc1_Freq.GetMultiArray(); \
ev_multi_str*                       RO2_Cntr_Str_arg     = ( ev_multi_str* )RO2_Cntr_Str.GetMultiArray(); \
ev_multi_int32*                     RO2_Value_arg        = ( ev_multi_int32* )RO2_Value.GetMultiArray(); \
ev_multi_float*                     Osc2_Freq_arg        = ( ev_multi_float* )Osc2_Freq.GetMultiArray(); \
tm_rslt*                            Simulate_results_arg = ( tm_rslt* )Simulate_results.GetArray(); \
boolean*                            Simulator_measurement_arg = ( boolean* )Simulator_measurement.GetArray(); \
boolean*                            Disable_pattern_datalog_arg = ( boolean* )Disable_pattern_datalog.GetArray(); \
boolean*                            Execute_sites_serially_arg = ( boolean* )Execute_sites_serially.GetArray(); \
Log*                                Log_enable_arg       = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                           Analysis_pins_arg    = ( evc_Pgid* )Analysis_pins.GetArray(); \
ev_multi_boolean*                   Post_process_expression_arg = ( ev_multi_boolean* )Post_process_expression.GetMultiArray(); \
boolean*                            Characterization_enable_arg = ( boolean* )Characterization_enable.GetArray(); \
evc_Pgid*                           Characterization_pins_arg = ( evc_Pgid* )Characterization_pins.GetArray(); \
boolean*                            Characterize_by_pin_arg = ( boolean* )Characterize_by_pin.GetArray(); \
Char_method*                        Acquisition_method_arg = ( Char_method* )Acquisition_method.GetArray(); \
BaseSymbol**                        Independent_axis_arg = ( BaseSymbol** )Independent_axis.GetArray(); \
BaseSymbol**                        Micro_flow_control_arg = ( BaseSymbol** )Micro_flow_control.GetArray(); \
BaseSymbol**                        Dependent_axis_arg   = ( BaseSymbol** )Dependent_axis.GetArray(); \
boolean*                            Characterization_enable_1_arg = ( boolean* )Characterization_enable_1.GetArray(); \
evc_Pgid*                           Characterization_pins_1_arg = ( evc_Pgid* )Characterization_pins_1.GetArray(); \
boolean*                            Characterize_by_pin_1_arg = ( boolean* )Characterize_by_pin_1.GetArray(); \
Char_method*                        Acquisition_method_1_arg = ( Char_method* )Acquisition_method_1.GetArray(); \
BaseSymbol**                        Independent_axis_1_arg = ( BaseSymbol** )Independent_axis_1.GetArray(); \
BaseSymbol**                        Micro_flow_control_1_arg = ( BaseSymbol** )Micro_flow_control_1.GetArray(); \
BaseSymbol**                        Dependent_axis_1_arg = ( BaseSymbol** )Dependent_axis_1.GetArray(); \
boolean*                            Characterization_enable_2_arg = ( boolean* )Characterization_enable_2.GetArray(); \
evc_Pgid*                           Characterization_pins_2_arg = ( evc_Pgid* )Characterization_pins_2.GetArray(); \
boolean*                            Characterize_by_pin_2_arg = ( boolean* )Characterize_by_pin_2.GetArray(); \
Char_method*                        Acquisition_method_2_arg = ( Char_method* )Acquisition_method_2.GetArray(); \
BaseSymbol**                        Independent_axis_2_arg = ( BaseSymbol** )Independent_axis_2.GetArray(); \
BaseSymbol**                        Micro_flow_control_2_arg = ( BaseSymbol** )Micro_flow_control_2.GetArray(); \
BaseSymbol**                        Dependent_axis_2_arg = ( BaseSymbol** )Dependent_axis_2.GetArray(); \
boolean*                            Characterization_enable_3_arg = ( boolean* )Characterization_enable_3.GetArray(); \
evc_Pgid*                           Characterization_pins_3_arg = ( evc_Pgid* )Characterization_pins_3.GetArray(); \
boolean*                            Characterize_by_pin_3_arg = ( boolean* )Characterize_by_pin_3.GetArray(); \
Char_method*                        Acquisition_method_3_arg = ( Char_method* )Acquisition_method_3.GetArray(); \
BaseSymbol**                        Independent_axis_3_arg = ( BaseSymbol** )Independent_axis_3.GetArray(); \
BaseSymbol**                        Micro_flow_control_3_arg = ( BaseSymbol** )Micro_flow_control_3.GetArray(); \
BaseSymbol**                        Dependent_axis_3_arg = ( BaseSymbol** )Dependent_axis_3.GetArray(); \
boolean*                            Characterization_enable_4_arg = ( boolean* )Characterization_enable_4.GetArray(); \
evc_Pgid*                           Characterization_pins_4_arg = ( evc_Pgid* )Characterization_pins_4.GetArray(); \
boolean*                            Characterize_by_pin_4_arg = ( boolean* )Characterize_by_pin_4.GetArray(); \
Char_method*                        Acquisition_method_4_arg = ( Char_method* )Acquisition_method_4.GetArray(); \
BaseSymbol**                        Independent_axis_4_arg = ( BaseSymbol** )Independent_axis_4.GetArray(); \
BaseSymbol**                        Micro_flow_control_4_arg = ( BaseSymbol** )Micro_flow_control_4.GetArray(); \
BaseSymbol**                        Dependent_axis_4_arg = ( BaseSymbol** )Dependent_axis_4.GetArray(); \
boolean*                            Characterization_enable_5_arg = ( boolean* )Characterization_enable_5.GetArray(); \
evc_Pgid*                           Characterization_pins_5_arg = ( evc_Pgid* )Characterization_pins_5.GetArray(); \
boolean*                            Characterize_by_pin_5_arg = ( boolean* )Characterize_by_pin_5.GetArray(); \
Char_method*                        Acquisition_method_5_arg = ( Char_method* )Acquisition_method_5.GetArray(); \
BaseSymbol**                        Independent_axis_5_arg = ( BaseSymbol** )Independent_axis_5.GetArray(); \
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _TIROTEST_HXX_
