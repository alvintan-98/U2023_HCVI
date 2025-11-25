

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIClearRestartFlow.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 08/03/02 12:44:02
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIClearRestartFlow.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIClearRestartFlow.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     08/03/02    First releae of TIClearRestartFlow   ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIClearRestartFlow.hxx
//  Purpose: Header file for TIClearRestartFlow
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TICLEARRESTARTFLOW_HXX_)
#define _TICLEARRESTARTFLOW_HXX_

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

class TIClearRestartFlow : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIClearRestartFlow( void );
      ~TIClearRestartFlow( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
}; // class TIClearRestartFlow */

#endif // _TICLEARRESTARTFLOW_HXX_
