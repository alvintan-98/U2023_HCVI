 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogPrint.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 01/27/02 22:47:15
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogPrint.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPrint.hxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogPrint.hxx
//  Purpose: Header file for TWPDLDataLogPrint
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TWPDLDATALOGPRINT_HXX_)
#define _TWPDLDATALOGPRINT_HXX_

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

class TWPDLDataLogPrint : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TWPDLDataLogPrint( void );
      ~TWPDLDataLogPrint( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
}; // class TWPDLDataLogPrint */

#endif // _TWPDLDATALOGPRINT_HXX_
