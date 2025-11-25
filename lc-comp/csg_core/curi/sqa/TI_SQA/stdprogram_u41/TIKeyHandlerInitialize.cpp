/***********************************************************************/
/***                 TI Standard Program Template                    ***/
/***                                                                 ***/
/***                 File Name: TIKeyHandlerInitialize.cpp           ***/
/***                 Description: TIKeyHandlerInitialize source file ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

// IMPORT LIBRARIES ************************************************************

#include <Unison.h>
#include "std_globs.hxx"
#include "TIKeyHandlerInitialize.h"


BoolS TIKeyHandlerInitialize(EnumS<KeyTypes> TIKeyType)
{
   const char* keyhandlercommand;
   if (RunTime.ConnectedToTester())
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
     return true;
   }

   return false;
} // TIKeyHandlerInitialize::Execute */
