/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetSubString.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 11/13/06 16:46:57
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetSubString.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetSubString.hxx               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     09/12/06    First release of TIGetSubString      ***/
/***  hho   1.2     11/13/06    Convert to UserFunction method       ***/
/***********************************************************************/

//******************************************************************************
// * This program is developed by Hong Ho, TTC Test Engineer
// *
// * This routine is supported by enVision R14.2.7 OS and later
//
//  Module : TIGetSubString.hxx
//  Purpose: Header file for TIGetSubString
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     09/12/06       First release of TIGetSubString
// * HongHo     11/13/06       Convert to UserFunction method
//******************************************************************************

#if !defined(_TIGETSUBSTRING_HXX_)
#define _TIGETSUBSTRING_HXX_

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

class TIGetSubString : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_str            Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIGetSubString( void );
      ~TIGetSubString( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack  );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      EV_String                           InString;
      int                                 StartIndex;
      int                                 StopIndex;
}; // class TIGetSubString */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#endif // _TIGETSUBSTRING_HXX_
