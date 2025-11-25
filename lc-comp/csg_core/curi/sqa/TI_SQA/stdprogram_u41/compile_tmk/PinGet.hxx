 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinGet.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 08/11/08 18:28:04
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinGet.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinGet.hxx                       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     05/09/02    Release PinGet                       ***/
/***   dvo  1.2     08/11/08    Fixes for R15.2 compatibility        ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : PinGet.hxx
//  Purpose: Header file for PinGet
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_PINGET_HXX_)
#define _PINGET_HXX_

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

class PinGet : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      const char*             Execute( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      PinGet( void );
      ~PinGet( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      evc_Pgid                        pin;
      char*                           rtntype;
}; // class PinGet */

#endif // _PINGET_HXX_
