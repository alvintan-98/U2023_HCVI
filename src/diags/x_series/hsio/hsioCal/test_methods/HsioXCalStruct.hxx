//******************************************************************************
//
//  Module : HsioXCalStruct.hxx
//  Purpose: Header file for HsioXCalStruct
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_HSIOXCALSTRUCT_HXX_)
#define _HSIOXCALSTRUCT_HXX_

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

class HsioXCalStruct : public evm_BaseTestMethod
{
   public: 
      enum OperationSelection { SetDefaults = 0,
                                SaveData = 1,
                                TestSave = 2,
                                TestReadBack = 3,
                                WriteHardware = 4,
                                CalcIClamps = 5
      }; // enum OperationSelection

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
      HsioXCalStruct( void );
      ~HsioXCalStruct( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      arg_switch                          TestParams;
      OperationSelection                  SelectOperation;
      evc_Pgid                            HsioPinGroup;
}; // class HsioXCalStruct */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define HsioXCalStruct_ARGUMENT_ARRAYS \

#endif // _HSIOXCALSTRUCT_HXX_
