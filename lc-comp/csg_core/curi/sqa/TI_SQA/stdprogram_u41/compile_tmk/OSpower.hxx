 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : OSpower.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 04/28/10 16:22:09
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.OSpower.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  OSpower.hxx                      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  rhq   1.1     04/28/10    First releae of TI specific OSpower  ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : OSpower.hxx
//  Purpose: Header file for OSpower
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_OSPOWER_HXX_)
#define _OSPOWER_HXX_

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

class OSpower : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );

      // The following functions are coded by the MethodTool in the mid file.
      OSpower( void );
      ~OSpower( void );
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
      EV_FloatArray                       Max_allowed_current;
      EV_FloatArray                       Measurement_delay;
      EV_FloatArray                       Shorts_voltage;
      EV_FloatArray                       Shorts_limit;
      EV_FloatArray                       Opens_voltage;
      EV_FloatArray                       Opens_limit;
      arg_switch                          Analysis_switch;
      EV_IntArray                         Measurement_averages;
      EV_IntArray                         Simulate_results;
      EV_FloatArray                       Simulator_measurement;
      EV_IntArray                         Execute_sites_serially;
      EV_IntArray                         Log_enable;
      EV_PinArray                         Analysis_pins;
      EV_ArrayIdArray                     Per_pin_shorts_measurements;
      EV_ArrayIdArray                     Per_pin_opens_measurements;
      EV_IntArray                         Post_process_expression;
      arg_switch                          Characterization_switch;
      EV_IntArray                         Characterization_enable;
      EV_PinArray                         Characterization_pins;
      EV_IntArray                         Characterize_by_pin;
      EV_ObjectArray                      Independent_axis;
      EV_ObjectArray                      Micro_flow_control;
      EV_IntArray                         Characterization_enable_1;
      EV_PinArray                         Characterization_pins_1;
      EV_IntArray                         Characterize_by_pin_1;
      EV_ObjectArray                      Independent_axis_1;
      EV_ObjectArray                      Micro_flow_control_1;
      EV_IntArray                         Characterization_enable_2;
      EV_PinArray                         Characterization_pins_2;
      EV_IntArray                         Characterize_by_pin_2;
      EV_ObjectArray                      Independent_axis_2;
      EV_ObjectArray                      Micro_flow_control_2;
      EV_IntArray                         Characterization_enable_3;
      EV_PinArray                         Characterization_pins_3;
      EV_IntArray                         Characterize_by_pin_3;
      EV_ObjectArray                      Independent_axis_3;
      EV_ObjectArray                      Micro_flow_control_3;
      EV_IntArray                         Characterization_enable_4;
      EV_PinArray                         Characterization_pins_4;
      EV_IntArray                         Characterize_by_pin_4;
      EV_ObjectArray                      Independent_axis_4;
      EV_ObjectArray                      Micro_flow_control_4;
}; // class OSpower */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define OSpower_ARGUMENT_ARRAYS \
ev_multi_int32*                     Test_enable_arg      = ( ev_multi_int32* )Test_enable.GetMultiArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
ev_multi_int32*                     Test_result_arg      = ( ev_multi_int32* )Test_result.GetMultiArray(); \
BaseSymbol**                        Levels_setup_arg     = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                        Micro_flow_sequence_arg = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
tr_float_t*                         Max_allowed_current_arg = ( tr_float_t* )Max_allowed_current.GetArray(); \
tr_float_t*                         Measurement_delay_arg = ( tr_float_t* )Measurement_delay.GetArray(); \
tr_float_t*                         Shorts_voltage_arg   = ( tr_float_t* )Shorts_voltage.GetArray(); \
tr_float_t*                         Shorts_limit_arg     = ( tr_float_t* )Shorts_limit.GetArray(); \
tr_float_t*                         Opens_voltage_arg    = ( tr_float_t* )Opens_voltage.GetArray(); \
tr_float_t*                         Opens_limit_arg      = ( tr_float_t* )Opens_limit.GetArray(); \
int*                                Measurement_averages_arg = ( int* )Measurement_averages.GetArray(); \
tm_rslt*                            Simulate_results_arg = ( tm_rslt* )Simulate_results.GetArray(); \
tr_float_t*                         Simulator_measurement_arg = ( tr_float_t* )Simulator_measurement.GetArray(); \
boolean*                            Execute_sites_serially_arg = ( boolean* )Execute_sites_serially.GetArray(); \
Log*                                Log_enable_arg       = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                           Analysis_pins_arg    = ( evc_Pgid* )Analysis_pins.GetArray(); \
ev_multi_evc_ArrayId*               Per_pin_shorts_measurements_arg = ( ev_multi_evc_ArrayId* )Per_pin_shorts_measurements.GetMultiArray(); \
ev_multi_evc_ArrayId*               Per_pin_opens_measurements_arg = ( ev_multi_evc_ArrayId* )Per_pin_opens_measurements.GetMultiArray(); \
ev_multi_boolean*                   Post_process_expression_arg = ( ev_multi_boolean* )Post_process_expression.GetMultiArray(); \
boolean*                            Characterization_enable_arg = ( boolean* )Characterization_enable.GetArray(); \
evc_Pgid*                           Characterization_pins_arg = ( evc_Pgid* )Characterization_pins.GetArray(); \
boolean*                            Characterize_by_pin_arg = ( boolean* )Characterize_by_pin.GetArray(); \
BaseSymbol**                        Independent_axis_arg = ( BaseSymbol** )Independent_axis.GetArray(); \
BaseSymbol**                        Micro_flow_control_arg = ( BaseSymbol** )Micro_flow_control.GetArray(); \
boolean*                            Characterization_enable_1_arg = ( boolean* )Characterization_enable_1.GetArray(); \
evc_Pgid*                           Characterization_pins_1_arg = ( evc_Pgid* )Characterization_pins_1.GetArray(); \
boolean*                            Characterize_by_pin_1_arg = ( boolean* )Characterize_by_pin_1.GetArray(); \
BaseSymbol**                        Independent_axis_1_arg = ( BaseSymbol** )Independent_axis_1.GetArray(); \
BaseSymbol**                        Micro_flow_control_1_arg = ( BaseSymbol** )Micro_flow_control_1.GetArray(); \
boolean*                            Characterization_enable_2_arg = ( boolean* )Characterization_enable_2.GetArray(); \
evc_Pgid*                           Characterization_pins_2_arg = ( evc_Pgid* )Characterization_pins_2.GetArray(); \
boolean*                            Characterize_by_pin_2_arg = ( boolean* )Characterize_by_pin_2.GetArray(); \
BaseSymbol**                        Independent_axis_2_arg = ( BaseSymbol** )Independent_axis_2.GetArray(); \
BaseSymbol**                        Micro_flow_control_2_arg = ( BaseSymbol** )Micro_flow_control_2.GetArray(); \
boolean*                            Characterization_enable_3_arg = ( boolean* )Characterization_enable_3.GetArray(); \
evc_Pgid*                           Characterization_pins_3_arg = ( evc_Pgid* )Characterization_pins_3.GetArray(); \
boolean*                            Characterize_by_pin_3_arg = ( boolean* )Characterize_by_pin_3.GetArray(); \
BaseSymbol**                        Independent_axis_3_arg = ( BaseSymbol** )Independent_axis_3.GetArray(); \
BaseSymbol**                        Micro_flow_control_3_arg = ( BaseSymbol** )Micro_flow_control_3.GetArray(); \
boolean*                            Characterization_enable_4_arg = ( boolean* )Characterization_enable_4.GetArray(); \
evc_Pgid*                           Characterization_pins_4_arg = ( evc_Pgid* )Characterization_pins_4.GetArray(); \
boolean*                            Characterize_by_pin_4_arg = ( boolean* )Characterize_by_pin_4.GetArray(); \
BaseSymbol**                        Independent_axis_4_arg = ( BaseSymbol** )Independent_axis_4.GetArray(); \
BaseSymbol**                        Micro_flow_control_4_arg = ( BaseSymbol** )Micro_flow_control_4.GetArray(); \
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _OSPOWER_HXX_
