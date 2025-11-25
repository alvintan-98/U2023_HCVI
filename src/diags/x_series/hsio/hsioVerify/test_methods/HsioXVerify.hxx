//******************************************************************************
//
//  Module : HsioXVerify.hxx
//  Purpose: Header file for HsioXVerify
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_HSIOXVERIFY_HXX_)
#define _HSIOXVERIFY_HXX_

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

class HsioXVerify : public evm_BaseTestMethod
{
   public: 
      enum LevelSelection { LevelSelVih = 0,
                            LevelSelVis = 1,
                            LevelSelVshiftp = 2,
                            LevelSelShiftn = 3,
                            LevelSelVterm = 4,
                            LevelSelVoca = 5
      }; // enum LevelSelection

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
      HsioXVerify( void );
      ~HsioXVerify( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid                            HsioPinGroup;
      int                                 HsioSpecialBreakPoint;
      boolean                             EnableLvlViHigh;
      boolean                             EnableLvlViSwing;
      boolean                             EnableLvlVshiftp;
      boolean                             EnableLvlVshiftn;
      boolean                             EnableLvlVoComp;
      LevelSelection                      LevelSelected;
}; // class HsioXVerify */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define HsioXVerify_ARGUMENT_ARRAYS \

#endif // _HSIOXVERIFY_HXX_
