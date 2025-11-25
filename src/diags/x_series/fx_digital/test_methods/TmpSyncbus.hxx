//******************************************************************************
//
//  Module : TmpSyncbus.hxx
//  Purpose: Header file for TmpSyncbus
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TMPSYNCBUS_HXX_)
#define _TMPSYNCBUS_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include "include/ExprEnums.1"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TmpSyncbus : public evm_BaseTestMethod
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
      TmpSyncbus( void );
      ~TmpSyncbus( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins);
   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             Sys33MhzWithInsTrg;
      boolean                             ChClkWithInsTrg;
      boolean                             Sys33MhzWithChTrg;
      boolean                             PinEvenAndOddStart;
      boolean                             ChClkPolarity;
      boolean                             ChTrgPolarity;
      boolean                             SysClkTrgPulse;
      boolean                             SysClkTrgEdge;
      boolean                             SysClkTrgLatch;
      evc_Pgid                            PinUT;
      EV_String                           PatternFile;
      EV_String                           TimingFile;
      EV_String                           SequenceTableName;
      EV_String                           SequenceTableName_1;
      EV_String                           SequenceTableName_2;
      EV_String                           SequenceTableName_3;
      EV_String                           SequenceTableName_4;
      EV_String                           SequenceTableName_5;
      EV_String                           SequenceTableName_6;
      EV_String                           SequenceTableName_7;
      EV_String                           SequenceTableName_8;
      BaseSymbol*                         PreExecMicroFlow;
      BaseSymbol*                         PostExecMicroFlow;
      boolean                             NoMarkerCal;
      dcv_Clksel                          RefClockSel;
      dcv_Boardtype                       BoardType;
      int                                 GenericInt;
      int                                 GenericInt_1;
      int                                 CycleCount;
      int                                 HiLimit;
      int                                 LoLimit;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      int                                 NumberOfTests;
      int                                 NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
}; // class TmpSyncbus */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TmpSyncbus_ARGUMENT_ARRAYS \

#endif // _TMPSYNCBUS_HXX_
