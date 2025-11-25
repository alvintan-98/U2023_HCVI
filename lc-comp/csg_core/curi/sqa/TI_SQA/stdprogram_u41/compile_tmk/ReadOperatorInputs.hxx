 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ReadOperatorInputs.hxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 09/09/08 08:45:55
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ReadOperatorInputs.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ReadOperatorInputs.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/08/00    SCCS release of ReadOperatorInputs   ***/
/***  dvo   1.2     12/17/00    Correct args to BuildFileNameString  ***/
/***  dvo   1.3     12/19/00    Move dec BuildFileNameString to      ***/
/***                            TIFileIO.hxx                         ***/
/***  dvo   1.4     06/01/01    Major cleanup of code, moving all    ***/
/***                            string manipulation into functions;  ***/
/***                            Add support for TICardType           ***/
/***  dvo   1.5     08/24/01    Add procedure AddSingleQuotes        ***/
/***  dvo   1.6     08/31/03    Add testerprofile output Load/Unload ***/
/***                            codes for TI standard programs loaded***/
/***                            through means other than tpfusion    ***/
/***  dvo   1.7     02/19/04    Add GetSimulationMode                ***/
/***  dvo   1.8     09/04/08    Changes for R15.2 compatibility      ***/
/***  dvo   1.9     09/09/08    Include std_globs.hxx to help with   ***/
/***                            transition to R15.2.0                ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : ReadOperatorInputs.hxx
//  Purpose: Header file for ReadOperatorInputs
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TI_INPUT_HXX_)
#define _TI_INPUT_HXX_

// IMPORT LIBRARIES ************************************************************

#include <std_globs.hxx>
#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <evc_RunTime.hxx>
#include <evxa/ProgramControl.hxx>
#include <evxa/TestheadConnection.hxx>
#include "TITypes.hxx"



// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class ReadOperatorInputs : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      boolean                 MakeStringEntry(FILE*, TestheadConnection*, char*, int, char*);
      boolean                 MakeOrdinalEntry(FILE*, TestheadConnection*, char*, int, char*, char*);
      static int              ReadOperatorInputs::GetSimulationMode(char* tname);
      void                    AddSingleQuotes(char* cnvtstr);
      static void             TesterProfile(int profiletype, const char* profilecmt);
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
      ReadOperatorInputs( void );
      ~ReadOperatorInputs( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
}; // class ReadOperatorInputs */

#endif // _TI_INPUT_HXX_
