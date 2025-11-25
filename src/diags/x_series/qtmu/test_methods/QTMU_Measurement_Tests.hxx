//******************************************************************************
//
//  Module : QTMU_Measurement_Tests.hxx
//  Purpose: Header file for QTMU_Measurement_Tests
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_QTMU_MEASUREMENT_TESTS_HXX_)
#define _QTMU_MEASUREMENT_TESTS_HXX_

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

class QTMU_Measurement_Tests : public evm_BaseTestMethod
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
      QTMU_Measurement_Tests( void );
      ~QTMU_Measurement_Tests( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      int                                 TestSlot;
      boolean                             Enable_Filter_Performance_Test;
      boolean                             Enable_Trigger_Func_test;
      boolean                             Enable_Fall_Time_Test;
      boolean                             Enable_Hysteresis_Test;
      boolean                             Enable_Pulse_Width_Test;
      boolean                             Enable_Delay_Test;
      boolean                             Enable_Frequency_Test;
      boolean                             Enable_Period_Test;
      boolean                             Enable_Duty_Cycle_Test;
      boolean                             Enable_Start_ECL_Delay_Test;
      boolean                             Enable_Stop_ECL_Delay_Test;
      arg_switch                          Analysis_parameters;
      boolean                             Enable_Period_Muxed_Mode_Test;
      boolean                             Enable_Duty_Cycle_Muxed_Mode_Test;
      boolean                             Enable_Streaming_TED_Muxed_Mode_Test;
}; // class QTMU_Measurement_Tests */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define QTMU_Measurement_Tests_ARGUMENT_ARRAYS \

#endif // _QTMU_MEASUREMENT_TESTS_HXX_
