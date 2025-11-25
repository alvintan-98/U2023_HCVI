//******************************************************************************
//
//  Module : QTMP_Tests.hxx
//  Purpose: Header file for QTMP_Tests
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_QTMP_TESTS_HXX_)
#define _QTMP_TESTS_HXX_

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

class QTMP_Tests : public evm_BaseTestMethod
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
      QTMP_Tests( void );
      ~QTMP_Tests( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      int                                 TestSlot;
      boolean                             Enable_Burst_Read_Test;
      boolean                             Enable_Auto_Retrigger_Test;
      boolean                             Enable_Event_Skip_Test;
      int                                 Burst_Read_Depth;
      boolean                             Enable_Streaming_TED_Test;
      boolean                             Enable_Frequency_Muxed_Mode_Test;
      arg_switch                          Analysis_parameters;
      boolean                             Enable_Regular_Read;
      boolean                             Enable_Burst_Read;
      boolean                             Enable_Unique_Data_Test;
      boolean                             Enable_Toggle_Test;
      boolean                             Enable_TMUA_Test;
      boolean                             Enable_TMUB_Test;
      int                                 FPGA_rev;
}; // class QTMP_Tests */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define QTMP_Tests_ARGUMENT_ARRAYS \

#endif // _QTMP_TESTS_HXX_
