//******************************************************************************
//
//  Module : PeicDiagsTM.hxx
//  Purpose: Header file for PeicDiagsTM
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_PEICDIAGSTM_HXX_)
#define _PEICDIAGSTM_HXX_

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

class PeicDiagsTM : public evm_BaseTestMethod
{
   public: 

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
      PeicDiagsTM( void );
      ~PeicDiagsTM( void );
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
      EV_IntArray                         Board_type;
      EV_IntArray                         Enable_path_resistance_test;
      arg_switch                          Characterization_enable;
      EV_IntArray                         Factory_Relay_Test;
      EV_IntArray                         Relay_loop_count;
      EV_FloatArray                       Impedance_verify_I;
      EV_IntArray                         Guardband;
      EV_IntArray                         Generate_Plot_Data;
}; // class PeicDiagsTM */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define PeicDiagsTM_ARGUMENT_ARRAYS \
boolean*                            Test_enable_arg      = ( boolean* )Test_enable.GetArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
dcv_BoardType*                      Board_type_arg       = ( dcv_BoardType* )Board_type.GetArray(); \
boolean*                            Enable_path_resistance_test_arg = ( boolean* )Enable_path_resistance_test.GetArray(); \
boolean*                            Factory_Relay_Test_arg = ( boolean* )Factory_Relay_Test.GetArray(); \
int*                                Relay_loop_count_arg = ( int* )Relay_loop_count.GetArray(); \
tr_float_t*                         Impedance_verify_I_arg = ( tr_float_t* )Impedance_verify_I.GetArray(); \
int*                                Guardband_arg        = ( int* )Guardband.GetArray(); \
dcv_PlotDataFormat*                 Generate_Plot_Data_arg = ( dcv_PlotDataFormat* )Generate_Plot_Data.GetArray(); \
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _PEICDIAGSTM_HXX_
