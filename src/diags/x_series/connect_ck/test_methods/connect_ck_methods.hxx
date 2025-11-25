//******************************************************************************
//
//  Module : connect_ck_methods.hxx
//  Purpose: Header file for connect_ck_methods
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CONNECT_CK_METHODS_HXX_)
#define _CONNECT_CK_METHODS_HXX_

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

class connect_ck_methods : public evm_BaseTestMethod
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
      connect_ck_methods( void );
      ~connect_ck_methods( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      arg_switch                          Analysis_Param;
      boolean                             Disable_AWG;
      boolean                             Disable_AWGHR;
      boolean                             Disable_AWGHS;
      boolean                             Disable_AWGHSB;
      boolean                             Disable_CENTAURTB;
      boolean                             Disable_DCTM;
      boolean                             Disable_DIG;
      boolean                             Disable_DIGHR;
      boolean                             Disable_DIGHS;
      boolean                             Disable_DIGHSB;
      boolean                             Disable_DPC;
      boolean                             Disable_DSQ;
      boolean                             Disable_DVMCHCD;
      boolean                             Disable_FCS;
      boolean                             Disable_HCOVI;
      boolean                             Disable_HVDP;
      boolean                             Disable_HVVI;
      boolean                             Disable_OVI;
      boolean                             Disable_PECFX;
      boolean                             Disable_PECHS;
      boolean                             Disable_PECHD;
      boolean                             Disable_PECHV;
      boolean                             Disable_PPVI;
      boolean                             Disable_QFVI;
      boolean                             Disable_QTMU;
      boolean                             Disable_SBA;
      boolean                             Disable_SSBA;
      boolean                             Disable_TMBDFX;
      boolean                             Disable_VI16;
      boolean                             Disable_VI16B;
      boolean                             Disable_HSIO;
}; // class connect_ck_methods */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define connect_ck_methods_ARGUMENT_ARRAYS \

#endif // _CONNECT_CK_METHODS_HXX_
