
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIKeyHandlerInitialize.cxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 09/17/08 18:19:04
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIKeyHandlerInitialize.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIKeyHandlerInitialize.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     02/26/08    First release of TIKeyHandler        ***/
/***  dvo   1.2     03/14/08    Debug system call to launch twkeyhdlr***/
/***  dvo   1.3     03/19/08    Get 50 keys at a time                ***/
/***  dvo   1.4     04/28/08    Add space before "-c50" in KeyHandler***/
/***                            startup                              ***/
/***  dvo   1.5     09/04/08    Changes for R15.2.0 compatibility    ***/
/***  dvo   1.6     09/17/08    Include std_globs.hxx for R15.2.0    ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIKeyHandlerInitialize.cxx
//  Purpose: Source file for TIKeyHandlerInitialize
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "std_globs.hxx"
#include "TIKeyHandlerInitialize.hxx"
#include "TIKeyHandlerInitialize.mid"

//------------------------------------------------------------------------------
boolean TIKeyHandlerInitialize::Execute( void )
{
   const char* keyhandlercommand;
   if (EVt_CONNECTED_TO_TESTER)
   {
      keyhandlercommand = "/bin/csh -c 'unsetenv TESTER;source ~testware/.cshrc;setenv TWKEYHDLR_OPTS -c50;twstart.sh twkeyhdlr'";
   }
   else
   {
      keyhandlercommand = "/bin/csh -c 'unsetenv TESTER;source ~testware/.cshrc;setenv TWKEYHDLR_OPTS -Sv;twstart.sh twkeyhdlr'";
   }
   fprintf(stdout, "Starting keyhandler with command %s\n", keyhandlercommand);
   system(keyhandlercommand);
   sleep(5);  // Give keyhandler plenty of time to start

   if ((access(TIKeyHandlerInput, R_OK) ==0) && (access(TIKeyHandlerOutput, W_OK) == 0))
   {
     TIKeyHandlerIO = new TWAC(TIKeyHandlerInput, TIKeyHandlerOutput);
     return TRUE;
   }

   return FALSE;
} // TIKeyHandlerInitialize::Execute */

//------------------------------------------------------------------------------
void TIKeyHandlerInitialize::ProgramLoad( void )
{
} // TIKeyHandlerInitialize::ProgramLoad */

//------------------------------------------------------------------------------
void TIKeyHandlerInitialize::ProgramUnLoad( void )
{
} // TIKeyHandlerInitialize::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIKeyHandlerInitialize::ProcessStart( void )
{
} // TIKeyHandlerInitialize::ProcessStart */

//------------------------------------------------------------------------------
void TIKeyHandlerInitialize::ProcessEnd( void )
{
} // TIKeyHandlerInitialize::ProcessEnd */

//------------------------------------------------------------------------------
void TIKeyHandlerInitialize::ResetRecover( void )
{
} // TIKeyHandlerInitialize::ResetRecover */

//------------------------------------------------------------------------------
const char* TIKeyHandlerInitialize::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIKeyHandlerInitialize::CompileDate */

