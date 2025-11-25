/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : GetIOPins.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 06/17/08 17:41:22
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.GetIOPins.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  GetIOPins.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     06/17/08    First release of GetIOPins           ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : GetIOPins.hxx
//  Purpose: Header file for GetIOPins
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_GETIOPINS_HXX_)
#define _GETIOPINS_HXX_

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

class GetIOPins : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      evc_Pgid                Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      GetIOPins( void );
      ~GetIOPins( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      evc_Pgid                            userpg;
      EV_String                           out_type;
}; // class GetIOPins */

#endif // _GETIOPINS_HXX_
