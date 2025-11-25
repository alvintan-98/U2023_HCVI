

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetBinName.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 05/10/02 00:52:52
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetBinName.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetBinName.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     05/09/02    Release of TIGetBinName              ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIGetBinName.hxx
//  Purpose: Header file for TIGetBinName
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIGETBINNAME_HXX_)
#define _TIGETBINNAME_HXX_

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

class TIGetBinName : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      const char*             Execute( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIGetBinName( void );
      ~TIGetBinName( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      int                             soft_bin_num;
}; // class TIGetBinName */

#endif // _TIGETBINNAME_HXX_
