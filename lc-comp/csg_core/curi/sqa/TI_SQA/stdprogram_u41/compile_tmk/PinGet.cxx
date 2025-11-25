 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinGet.cxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 08/11/08 18:28:04
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinGet.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinGet.cxx                       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     05/09/02    Release PinGet                       ***/
/***   dvo  1.2     06/10/02    Use GetPackagePin to get PPID        ***/
/***   wbb  1.3     06/14/02    remove all spaces from data          ***/
/***   dvo  1.4     05/16/03    Make tmpstr longer                   ***/
/***   wbb  1.5     02/21/05    Fix PPID NULL crash                  ***/
/***   rhq  1.6     07/04/06    Add %t for PinType                   ***/
/***   dvo  1.7     08/11/08    Fixes for R15.2 compatibility        ***/
/***                                                                 ***/
/***********************************************************************/



//******************************************************************************
//
//  Module : PinGet.cxx
//  Purpose: Source file for PinGet
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "PinGet.hxx"
#include "PinGet.mid"

extern ev_SiteNumber ev_ExprSite;               /* Expression processor will stuff this with the
                                                   site that is being executed */

static char returnstr[80];

//------------------------------------------------------------------------------
const char* PinGet::Execute( void )
{
   char tmpstr[80];
   const char * tmpstrptr;
   int i,j;

   strcpy(returnstr,"\0");
   int dutpgid = (int) pin;
   PackagePin *pkgpin = EV_CURTP->GetPackagePin(dutpgid);

   if (pin.NumPins() > 1)
     fprintf(stdout, "Too many pins in PinList.\n");
   else if (pin.NumPins() == 0) 
     fprintf(stdout, "Must be ONE PIN in the PinList.\n");
   else {
     if (strcmp(rtntype, "%p") == 0 ) {
       strcpy(tmpstr, pkgpin->GetPinName());
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       } 
       return(returnstr);
     }
     else if (strcmp(rtntype, "%t") == 0) {
       strcpy(tmpstr, pkgpin->GetPinType());
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       } 
       return(returnstr);
     }
     else if (strcmp(rtntype, "%n") == 0 ) {
       strcpy(tmpstr, pkgpin->GetTCStr(ev_ExprSite));
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       } 
       return(returnstr);
     }
     else if (strcmp(rtntype, "%d") == 0 ) {
       tmpstrptr = pkgpin->GetPPID();
       if(strlen(tmpstrptr) == 0)
          strcpy(tmpstr,"0 ");  /*Null returned as PPID */
       else
          strcpy(tmpstr,tmpstrptr);
       if(strtok(tmpstr," ")) {
          for (i=0,j=0;i<=strlen(tmpstr);i++){
            if(tmpstr[i]!=' ') {returnstr[j]=tmpstr[i];j++;}
          }
          returnstr[j]='\0';
       }
       return(returnstr);
     }
   }
   return ""; // default return.  Need to be replaced by programmer
} // PinGet::Execute */

//------------------------------------------------------------------------------
void PinGet::ResetRecover( void )
{
} // PinGet::ResetRecover */

//------------------------------------------------------------------------------
const char* PinGet::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PinGet::CompileDate */

