// ***********************************************************************
//                        SCCS    INFO                                 
// 
//         MODULE          : TIitob.hxx
//         VERSION NO.     : 1.1
//         FILE CREATED    : 11/29/12 14:31:39
//         PREVIOUS DELTA  : 07/16/08 16:50:54
//         SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIitob.hxx
//         copyright         Texas Instruments, Inc.
// 
// ***********************************************************************

//******************************************************************************
//
//  Module : TIitob.hxx
//  Purpose: Header file for TIitob
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//      Revision History:                                          
//  hho   1.1     07/16/08    First release of TIitob          
//******************************************************************************

#if !defined(_TIITOB_HXX_)
#define _TIITOB_HXX_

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

class TIitob : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      EV_String               Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIitob( void );
      ~TIitob( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      int                                 Integer;
}; // class TIitob */

#endif // _TIITOB_HXX_
