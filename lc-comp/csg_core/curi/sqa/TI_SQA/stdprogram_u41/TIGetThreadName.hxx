 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetThreadName.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 05/08/05 02:01:58
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetThreadName.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetThreadName.hxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of TIGetThreadName     ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIGetThreadName.hxx
//  Purpose: Header file for TIGetThreadName
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIGETTHREADNAME_HXX_)
#define _TIGETTHREADNAME_HXX_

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

class TIGetThreadName : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      const char*             Execute( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIGetThreadName( void );
      ~TIGetThreadName( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      int                             thread_index;
}; // class TIGetThreadName */

#endif // _TIGETTHREADNAME_HXX_
