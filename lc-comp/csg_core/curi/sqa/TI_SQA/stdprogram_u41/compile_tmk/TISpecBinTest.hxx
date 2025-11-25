 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TISpecBinTest.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 05/08/05 02:06:06
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TISpecBinTest.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TISpecBinTest.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of TISpecBinTest       ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TISpecBinTest.hxx
//  Purpose: Header file for TISpecBinTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TISPECBINTEST_HXX_)
#define _TISPECBINTEST_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TISpecBinTest : public evm_BaseTestMethod
{
   public: 
      enum EvalMode { First = 0,
                      Last = 1,
                      Priority = 2
      }; // enum EvalMode

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );
      virtual void            Release( void );
      virtual void            Help( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TISpecBinTest( void );
      ~TISpecBinTest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      ev_multi_int32                  Port_number;
      BaseSymbol*                     Specification;
      EvalMode                        Param_eval_mode;
      boolean                         Set_bin_directly;
}; // class TISpecBinTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TISpecBinTest_ARGUMENT_ARRAYS \

#endif // _TISPECBINTEST_HXX_
