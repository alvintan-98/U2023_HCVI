//******************************************************************************
//
//  Module : QTMU_Factory_Tests.hxx
//  Purpose: Header file for QTMU_Factory_Tests
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_QTMU_FACTORY_TESTS_HXX_)
#define _QTMU_FACTORY_TESTS_HXX_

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

class QTMU_Factory_Tests : public evm_BaseTestMethod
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
      QTMU_Factory_Tests( void );
      ~QTMU_Factory_Tests( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      int                                 TestSlot;
      boolean                             Enable_LED_Test;
      boolean                             Enable_PLL_Test;
      boolean                             Enable_Bus_Freq_Test;
      boolean                             Enable_Bus_Period_Test;
      boolean                             Enable_Bus_Duty_Cycle_Test;
      boolean                             Enable_Bus_Rise_Time_Test;
      boolean                             Enable_High_Volt_Leak_Test;
      boolean                             Enable_High_Current_Leak_Test;
      boolean                             Enable_High_Current_Circuit_Test;
      boolean                             Enable_High_Volt_Circuit_Test;
      boolean                             Enable_Coarse_Trigger_Test;
      boolean                             Enable_Delay_Arm_Test;
      boolean                             Enable_Level_Shift_Test;
      boolean                             Enable_Comparator_Test;
      boolean                             Enable_Trigger_Comparator_Test;
      boolean                             Enable_25V_Compensation_Test;
      boolean                             Enable_100V_Compensation_Test;
}; // class QTMU_Factory_Tests */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define QTMU_Factory_Tests_ARGUMENT_ARRAYS \

#endif // _QTMU_FACTORY_TESTS_HXX_
