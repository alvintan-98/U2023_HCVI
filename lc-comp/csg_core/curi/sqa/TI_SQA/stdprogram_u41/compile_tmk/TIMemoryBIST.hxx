/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMemoryBIST.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 10/06/04 14:17:27
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMemoryBIST.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMemoryBIST.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/06/04    First release of TIMemoryBIST        ***/
/***********************************************************************/

// ****************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R12.0.4 OS and later
// * Module : TIMemoryBIST.hxx
// * Purpose: Header file for TIMemoryBIST
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 
// *   
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// * Revision History:
// * HongHo     10/06/04       First release of TIMemoryBIST 
//******************************************************************************


#if !defined(_TIMEMORYBIST_HXX_)
#define _TIMEMORYBIST_HXX_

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

class TIMemoryBIST : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIMemoryBIST( void );
      ~TIMemoryBIST( void );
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
      EV_ObjectArray                      Levels_setup;
      EV_ObjectArray                      Micro_flow_sequence;
      EV_IntArray                         Pattern_index;
      EV_IntArray                         Mbist_reentry_label;
      EV_PinArray                         Mbist_logout_pin;
      EV_PinArray                         Mbist_fail_indicator_pin;
      EV_PinArray                         Mbist_done_indicator_pin;
      EV_IntArray                         Mbist_bits_per_failword;
      EV_IntArray                         Mbist_failwords_to_collect;
      EV_IntArray                         Mbist_cycle_timeout;
      EV_FloatArray                       Mbist_clock_timeout;
      EV_ObjectArray                      Bitmap_creation_microflow;
      arg_switch                          Analysis_switch;
      EV_IntArray                         Failwords_collected;
      EV_ArrayIdArray                     Result_data;
      EV_ArrayIdArray                     Result_data_to_simulate;
      EV_IntArray                         Simulate_Test_result;
      EV_IntArray                         Execute_sites_serially;
      EV_IntArray                         Mbist_datalog_enable;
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
}; // class TIMemoryBIST */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIMemoryBIST_ARGUMENT_ARRAYS \
ev_multi_int32*                     Test_enable_arg      = ( ev_multi_int32* )Test_enable.GetMultiArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
ev_multi_int32*                     Test_result_arg      = ( ev_multi_int32* )Test_result.GetMultiArray(); \
BaseSymbol**                        Levels_setup_arg     = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                        Micro_flow_sequence_arg = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
int*                                Pattern_index_arg    = ( int* )Pattern_index.GetArray(); \
int32*                              Mbist_reentry_label_arg = ( int32* )Mbist_reentry_label.GetArray(); \
evc_Pgid*                           Mbist_logout_pin_arg = ( evc_Pgid* )Mbist_logout_pin.GetArray(); \
evc_Pgid*                           Mbist_fail_indicator_pin_arg = ( evc_Pgid* )Mbist_fail_indicator_pin.GetArray(); \
evc_Pgid*                           Mbist_done_indicator_pin_arg = ( evc_Pgid* )Mbist_done_indicator_pin.GetArray(); \
int*                                Mbist_bits_per_failword_arg = ( int* )Mbist_bits_per_failword.GetArray(); \
int*                                Mbist_failwords_to_collect_arg = ( int* )Mbist_failwords_to_collect.GetArray(); \
int*                                Mbist_cycle_timeout_arg = ( int* )Mbist_cycle_timeout.GetArray(); \
tr_float_t*                         Mbist_clock_timeout_arg = ( tr_float_t* )Mbist_clock_timeout.GetArray(); \
BaseSymbol**                        Bitmap_creation_microflow_arg = ( BaseSymbol** )Bitmap_creation_microflow.GetArray(); \
ev_multi_int32*                     Failwords_collected_arg = ( ev_multi_int32* )Failwords_collected.GetMultiArray(); \
ev_multi_evc_ArrayId*               Result_data_arg      = ( ev_multi_evc_ArrayId* )Result_data.GetMultiArray(); \
ev_multi_evc_ArrayId*               Result_data_to_simulate_arg = ( ev_multi_evc_ArrayId* )Result_data_to_simulate.GetMultiArray(); \
tm_rslt*                            Simulate_Test_result_arg = ( tm_rslt* )Simulate_Test_result.GetArray(); \
boolean*                            Execute_sites_serially_arg = ( boolean* )Execute_sites_serially.GetArray(); \
boolean*                            Mbist_datalog_enable_arg = ( boolean* )Mbist_datalog_enable.GetArray(); \
Log*                                Log_enable_arg       = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                           Analysis_pins_arg    = ( evc_Pgid* )Analysis_pins.GetArray(); \
boolean*                            Post_process_expression_arg = ( boolean* )Post_process_expression.GetArray(); \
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
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _TIMEMORYBIST_HXX_
