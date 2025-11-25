
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIKeyHandlerInitialize.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 02/26/08 04:09:00
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIKeyHandlerInitialize.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIKeyHandlerInitialize.hxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/08    First release of TIKeyHandler        ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIKeyHandlerInitialize.hxx
//  Purpose: Header file for TIKeyHandlerInitialize
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIKEYHANDLERINITIALIZE_HXX_)
#define _TIKEYHANDLERINITIALIZE_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <UFMid.hxx>
#include "TIKeyHandler.hxx"



// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

const char* TIKeyHandlerOutput  = "/tmp/twkey_in";
const char* TIKeyHandlerInput   = "/tmp/twkey_out";
TWAC* TIKeyHandlerIO;

void LogError(const char * fmt, ...)
{
    const int DATETIME_BUF_SIZE = 128;
    const int ERROR_BUF_SIZE = 8192;
    const char                   STR_ERROR_BANNER[]            = "ERROR:";

    char DateTime[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y %H:%M:%S", localtime(&tt));

    char MsgBuf[ERROR_BUF_SIZE];
    int nPrinted = sprintf(MsgBuf, "%s: %s ERROR: ", STR_ERROR_BANNER, DateTime);
    if (fmt)
    {
        va_list argp;
        va_start(argp, fmt);
        nPrinted += vsprintf(&MsgBuf[nPrinted], fmt, argp);
        va_end(argp);
    }
    cerr << MsgBuf << "\n";
}


// CLASS DECLARATION ***********************************************************

class TIKeyHandlerInitialize : public evm_BaseUFMethod
{
   public: 

      // The following functions are to be coded by the UserFunction programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIKeyHandlerInitialize( void );
      ~TIKeyHandlerInitialize( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( expression_stack* the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the UserFunction.  The UserFunction
      // programmer should use these.
      KeyTypes                            TIKeyType;
}; // class TIKeyHandlerInitialize */

#endif // _TIKEYHANDLERINITIALIZE_HXX_
