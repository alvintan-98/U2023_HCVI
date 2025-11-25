//******************************************************************************
//
//  Module : MiscLoopBack_M.hxx
//  Purpose: Header file for MiscLoopBack_M
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_MISCLOOPBACK_M_HXX_)
#define _MISCLOOPBACK_M_HXX_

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

class MiscLoopBack_M : public evm_BaseTestMethod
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
      MiscLoopBack_M( void );
      ~MiscLoopBack_M( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid                            HsioPinGroup;
      boolean                             HsioBasicPatternLoad;
      boolean                             HsioOutputDebugData;
      int                                 HsioBramInitSize;
      int                                 HsioBramInitValue;
      int                                 HsioBramStartAddr;
      int                                 HsioSdramInitSize;
      int                                 HsioSdramInitValue;
      int                                 HsioSdramStartAddr;
      boolean                             HsioSdramLBScan;
      tr_float_t                          HsioStartScanFreq;
      tr_float_t                          HsioFreqStep;
      tr_float_t                          HsioEndScanFreq;
      int                                 HsioScanMemDepth;
      boolean                             HsioScanMemDepOverride;
      boolean                             HsioBuiltInPatterns;
      boolean                             HsioBuiltInFreqOverride;
      boolean                             HsioNoClockRestart;
      boolean                             HsioOverrideNoClkFreq;
      boolean                             HsioPrbsSeedPerLane;
      boolean                             HsioOverridePrbsSeedFreq;
      int                                 HsioLaneToLaneSeedIncrement;
      boolean                             HsioSdramBus;
      boolean                             HsioSdramBusOverrideFreq;
      tr_float_t                          HsioSdramBusSeedFreqOvrd;
      tr_float_t                          HsioSdramBusCompFreqOvrd;
      boolean                             HsioExperimental;
      boolean                             HsioExperimentalFreqOvrd;
      tr_float_t                          HsioExperimentalFreq;
      boolean                             HsioPerLaneMatch;
      boolean                             HsioPerLaneFreqOvrd;
      tr_float_t                          HsioPerLaneFreq;
      int                                 HsioSdramBramCpuCompareDepth;
      boolean                             HsioSdramBusIntoSdram;
}; // class MiscLoopBack_M */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define MiscLoopBack_M_ARGUMENT_ARRAYS \

#endif // _MISCLOOPBACK_M_HXX_
