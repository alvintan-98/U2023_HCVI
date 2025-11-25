//******************************************************************************
//
//  Module : tmuCalVer.hxx
//  Purpose: Header file for tmuCalVer
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TMUCALVER_HXX_)
#define _TMUCALVER_HXX_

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

class tmuCalVer : public evm_BaseTestMethod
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
      tmuCalVer( void );
      ~tmuCalVer( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid                            Test_pins;
      boolean                             Enable_LevelsCalVer;
      boolean                             Enable_debug;
      arg_switch                          Analysis_Arguments;
      boolean                             LevelsVerifyMode;
      arg_switch                          Characterization_Arguments;
      boolean                             Enable_RegisterDump;
      boolean                             Enable_LevelSearchDump;
      boolean                             Enable_OviMeasureAtCalpoint;
      int                                 NumberFailRepeatsOnInvert;
      int                                 NumberFailRepeatsOnCalpoint;
}; // class tmuCalVer */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define tmuCalVer_ARGUMENT_ARRAYS \

#endif // _TMUCALVER_HXX_
