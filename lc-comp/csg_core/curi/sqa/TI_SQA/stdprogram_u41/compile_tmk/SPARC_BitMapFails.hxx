/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPARC_BitMapFails.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 11/30/07 17:56:32
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPARC_BitMapFails.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
             
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPARC_BitMapFails.hxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     11/30/07    First release of SPARC_BitMapFails   ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : SPARC_BitMapFails.hxx
//  Purpose: Header file for SPARC_BitMapFails
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_SPARC_BITMAPFAILS_HXX_)
#define _SPARC_BITMAPFAILS_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <UFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class SPARC_BitMapFails : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      SPARC_BitMapFails( void );
      ~SPARC_BitMapFails( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      EV_String                           BitMapObject;
}; // class SPARC_BitMapFails */

#endif // _SPARC_BITMAPFAILS_HXX_
