//******************************************************************************
//
//  Module : Fxtmu_idtest.hxx
//  Purpose: Header file for Fxtmu_idtest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_FXTMU_ID_HXX_)
#define _FXTMU_ID_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class Fxtmu_idtest : public evm_BaseTestMethod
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
      Fxtmu_idtest( void );
      ~Fxtmu_idtest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             Fxtmu_idtest_test;
      evc_Pgid                            TestPins;
      EV_String                           PatternFile;
      EV_String                           TimingFile;
      EV_String                           SequenceTableName;
      int                                 base_test_id;
      arg_switch                          Analysis_Arguments;
      BaseSymbol*                         PreExecMicroFlow;
      BaseSymbol*                         PostExecMicroFlow;
      arg_switch                          characterization_args;
      EV_Pgid         					  TmuAPins;
}; // class Fxtmu_idtest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define Fxtmu_idtest_ARGUMENT_ARRAYS \

#endif // _FXTMU_ID_HXX_
