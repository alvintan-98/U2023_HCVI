

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetHwBin.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 05/10/02 00:52:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetHwBin.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetHwBin.hxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     05/09/02    Release of TIGetHwBin                ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIGetHwBin.hxx
//  Purpose: Header file for TIGetHwBin
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIGETHWBIN_HXX_)
#define _TIGETHWBIN_HXX_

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

class TIGetHwBin : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIGetHwBin( void );
      ~TIGetHwBin( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      int                             soft_bin_num;
}; // class TIGetHwBin */

#endif // _TIGETHWBIN_HXX_
