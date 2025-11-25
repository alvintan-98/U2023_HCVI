
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinMakeArrayInit.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 08/11/08 18:44:08
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinMakeArrayInit.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinMakeArrayInit.hxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/*** wbb    1.1     10/10/02    First releae of PinMakeArrayInit.hxx ***/
/*** dvo    1.2     08/11/08    Fixes for R15 compatibility          ***/
//******************************************************************************
//
//  Purpose: Header file for PinMakeArrayInit
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_PINMAKEARRAYINIT_HXX_)
#define _PINMAKEARRAYINIT_HXX_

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

class PinMakeArrayInit : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      const  char *           Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      PinMakeArrayInit( void );
      ~PinMakeArrayInit( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      char*                           PinName;
      char*                           TCNum;
      char*                           PinNum;
      char*                           PFflag;
}; // class PinMakeArrayInit */

#endif // _PINMAKEARRAYINIT_HXX_
