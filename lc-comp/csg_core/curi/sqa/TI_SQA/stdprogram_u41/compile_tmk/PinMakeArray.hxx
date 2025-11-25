static char PinMakeArray_hxx_Sccs_Id[80] = "@(#) PinMakeArray.hxx 1.4 11/29/12 14:31:32   c TI";


 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinMakeArray.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 10/10/02 17:38:36
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinMakeArray.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinMakeArray.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   wbb  1.1     07/28/02    First release of PinMakeArray        ***/
/***   wbb  1.2     07/29/02    fix sccs typo                        ***/
/***   wbb  1.3     07/29/02    change TcNum to TCNum                ***/
/***   wbb  1.4     10/10/02    add pass/fail var                    ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : PinMakeArray.hxx
//  Purpose: Header file for PinMakeArray
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_PINMAKEARRAY_HXX_)
#define _PINMAKEARRAY_HXX_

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

class PinMakeArray : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      PinMakeArray( void );
      ~PinMakeArray( void );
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

}; // class PinMakeArray */

#endif // _PINMAKEARRAY_HXX_
