//******************************************************************************
//
//  Module : HsioXACFunc.hxx
//  Purpose: Header file for HsioXACFunc
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_HSIOXACFUNC_HXX_)
#define _HSIOXACFUNC_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <TMMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class HsioXACFunc : public evm_BaseTestMethod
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
      HsioXACFunc( void );
      ~HsioXACFunc( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid                            HsioPinGroup;
      evc_Pgid                            HsioTxPinGroup;
      evc_Pgid                            HsioRxPinGroup;
      evc_Pgid                            DigitalPinGroup;
      EV_String                           Pattern_name;
      EV_String                           HsioTxPatName;
      EV_String                           HsioRxPatName;
      EV_String                           DigitalPatName;
      int                                 CompModeCompareOrAcquisition;
      int                                 EmbeddedPatternIndex;
      int                                 HsioSpecialBreakPoint;
      int                                 EyeMaskPoint;
      int                                 MtdDivisor;
      EV_String                           UserSelected_IPaddress;
      tr_float_t                          StartVSwing;
      tr_float_t                          EndVSwing;
      tr_float_t                          ResolVSwing;
      tr_float_t                          StartVod;
      tr_float_t                          EndVod;
      tr_float_t                          ResolVod;
      tr_float_t                          FVTempTest;
      EV_Float                            StartPEFloat;
      EV_Float                            EndPEFloat;
      EV_Float                            ResolPEFloat;
      int                                 StartPreEmp;
      int                                 EndPreEmp;
      int                                 ResolPreEmp;
      tr_float_t                          StartUI;
      tr_float_t                          EndUI;
      tr_float_t                          ResolUI;
      tr_float_t                          ResolutionBandwidthSA;
      tr_float_t                          StartFrequency;
      tr_float_t                          EndFrequency;
      tr_float_t                          ResolFrequency;
      int                                 StartPhaseOffset;
      int                                 EndPhaseOffset;
      int                                 ResolPhaseOffset;
      boolean                             EnableDCCouple;
      boolean                             EnablePreEmpChar;
      boolean                             EnableUISweep;
      boolean                             EnableTemperatureTest;
      int                                 EnableMTDTiming;
      boolean                             EnableEyeMaskSweep;
      boolean                             HsioXACEmbeddedTrackEn;
      boolean                             HsioXACBasicFuncEn;
      boolean                             HsioXACThermalFullTxRxPpmuEn;
      boolean                             HsioXACEmbeddedPatternEn;
      boolean                             HsioXACSubRateK285En;
      boolean                             HsioXACNegativeBasicFuncEn;
      boolean                             HsioXACMultiTimeDomainEn;
      boolean                             HsioXACTransmitterTestEn;
      boolean                             HsioXACRefClkSpursTestEn;
      boolean                             HsioXACTransmitterEmbeddedEn;
      boolean                             HsioXACTxRxLoopbackEmbeddedEn;
      boolean                             HsioXACTransmitterHKALnBistEn;
      boolean                             HsioXACTransmitterJitterInjectionEn;
      boolean                             HsioXACReceiverTestEn;
      boolean                             HsioXACLoopbackRxToTxTestEn;
      boolean                             HsioXACEyeMaskTestEn;
      boolean                             HsioXACSimpleOOBTestEn;
      boolean                             HsioXDCDynamicVihTestEn;
      boolean                             HsioXDCDynamicVilTestEn;
      boolean                             HsioXACReceiverEyeMaskTestEn;
}; // class HsioXACFunc */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define HsioXACFunc_ARGUMENT_ARRAYS \
const char*                         StartPEFloat_unit    = StartPEFloat.GetUnit(); \
const char*                         EndPEFloat_unit      = EndPEFloat.GetUnit(); \
const char*                         ResolPEFloat_unit    = ResolPEFloat.GetUnit(); \

#endif // _HSIOXACFUNC_HXX_
