
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIKeyHandlerGetKey.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 04/15/10 14:09:38
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIKeyHandlerGetKey.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIKeyHandlerGetKey.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/08    First release of TIKeyHandler        ***/
/***   dvo  1.2     04/15/10    Make KEY_REQUEST handler general     ***/
/***                            request type strings; Fix Linux flush***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIKeyHandlerGetKey.hxx
//  Purpose: Header file for TIKeyHandlerGetKey
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIKEYHANDLERGETKEY_HXX_)
#define _TIKEYHANDLERGETKEY_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <UFMid.hxx>
#include "TIKeyHandler.hxx"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

extern char* TIKeyHandlerOutput;
extern char* TIKeyHandlerInput;
extern TWAC* TIKeyHandlerIO;


// CLASS DECLARATION ***********************************************************

class TIKeyHandlerGetKey : public evm_BaseUFMethod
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
      TIKeyHandlerGetKey( void );
      ~TIKeyHandlerGetKey( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      KeyTypes                            TIKeyType;
      EV_String                           KeyString;
}; // class TIKeyHandlerGetKey */

#endif // _TIKEYHANDLERGETKEY_HXX_
