//******************************************************************************
//
//  Module : TmpLsSyncbus.hxx
//  Purpose: Header file for TmpLsSyncbus
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TMPLSSYNCBUS_HXX_)
#define _TMPLSSYNCBUS_HXX_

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

class TmpLsSyncbus : public evm_BaseTestMethod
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
      TmpLsSyncbus( void );
      ~TmpLsSyncbus( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins);

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             TestEnable;
      evc_Pgid                            PinUT;
      EV_String                           PatternFile;
      EV_String                           TimingFile;
      boolean                             Clock_Test;
      boolean                             Trigger_Test;
      int                                 GenericInt;
      int                                 GenericInt_1;
      EV_Float                            GenericFloat;
      int                                 Pin_per_board;
      boolean                             Channel_cpmhi;
      boolean                             Syncbus_polarity;
      dcv_Boardtype                       BoardType;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      int                                 NumberOfTests;
      int                                 NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
}; // class TmpLsSyncbus */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TmpLsSyncbus_ARGUMENT_ARRAYS \
const char*                         GenericFloat_unit    = GenericFloat.GetUnit(); \

#endif // _TMPLSSYNCBUS_HXX_
