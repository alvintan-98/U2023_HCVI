//******************************************************************************
//
//  Module : QTMU_PathFunction_Tests.hxx
//  Purpose: Header file for QTMU_PathFunction_Tests
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_QTMU_PATHFUNCTION_TESTS_HXX_)
#define _QTMU_PATHFUNCTION_TESTS_HXX_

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

class QTMU_PathFunction_Tests : public evm_BaseTestMethod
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
      QTMU_PathFunction_Tests( void );
      ~QTMU_PathFunction_Tests( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      int                                 TestSlot;
      boolean                             Enable_Direct_Path_Function_Test;
      boolean                             Enable_Indirect_Path_Function_Test;
      boolean                             Enable_Buffered_Path_25V_Function_Test;
      boolean                             Enable_Buffered_Path_100V_Function_Test;
      boolean                             Enable_Direct_Path_Trigger_Function_Test;
      boolean                             Enable_Indirect_Path_Trigger_Function_Test;
      boolean                             Enable_Buffered_Path_25V_Trigger_Function_Test;
      boolean                             Enable_Buffered_Path_100V_Trigger_Function_Test;
      boolean                             Enable_Syncbus_Test;
      arg_switch                          Analysis_parameters;
      boolean                             Enable_LowV_Selftest_Circuit_Test;
      boolean                             Enable_HighV_Selftest_Circuit_Test;
      boolean                             Enable_HighI_Selftest_Circuit_Test;
      int                                 PathFunc_Num_OVI_Samples;
      boolean                             PathFunc_Debug_OVI_Samples;
}; // class QTMU_PathFunction_Tests */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define QTMU_PathFunction_Tests_ARGUMENT_ARRAYS \

#endif // _QTMU_PATHFUNCTION_TESTS_HXX_
