 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLInitialize.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 01/28/02 11:10:23
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLInitialize.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLInitialize.hxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/28/02    Initial release of TWPDLInitialize   ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLInitialize.hxx
//  Purpose: Header file for TWPDLInitialize
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGINITIALIZE_HXX_)
#define _TWPDLDATALOGINITIALIZE_HXX_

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

class TWPDLInitialize : public evm_BaseUFMethod
{
   public: 

#include "TWPDLTypes.hxx"

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TWPDLInitialize( void );
      ~TWPDLInitialize( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      int                             frequency;
      TWDataType                      TWdatatype;
}; // class TWPDLInitialize */

#endif // _TWPDLDATALOGINITIALIZE_HXX_
