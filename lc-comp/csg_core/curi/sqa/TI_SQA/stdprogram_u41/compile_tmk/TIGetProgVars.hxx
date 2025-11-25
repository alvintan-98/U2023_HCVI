 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetProgVars.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 11/01/07 17:16:01
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetProgVars.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetProgVars.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     09/23/06    First release of TIGetProgVars       ***/
/***  hho   1.2     11/01/07    Add ActiveThreadIndex in case 6.     ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIGetProgVars.hxx
//  Purpose: Header file for TIGetProgVars
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIGETPROGVARS_HXX_)
#define _TIGETPROGVARS_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <UFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TIGetProgVars : public evm_BaseUFMethod
{
   public: 
      enum Prog_Var { ActivePatseq = 0,
                      ActiveThread = 1,
                      ActiveTest = 2,
                      ActiveColName = 3,
                      ActiveIndex = 4,
                      ActiveMicroFlow = 5,
                      ActiveThreadIndex = 6
      }; // enum Prog_Var

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      EV_String               Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIGetProgVars( void );
      ~TIGetProgVars( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      Prog_Var                            Program_Var;
}; // class TIGetProgVars */

#endif // _TIGETPROGVARS_HXX_
