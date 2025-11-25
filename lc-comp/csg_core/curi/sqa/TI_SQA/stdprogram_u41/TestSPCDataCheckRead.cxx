static char TestSPCDataCheckRead_cxx_Sccs_Id[80] = "@(#) TestSPCDataCheckRead.cxx 1.3 11/29/12 14:31:41   c TI";

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TestSPCDataCheckRead.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 11/14/08 15:01:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TestSPCDataCheckRead.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TestSPCDataCheckRead.cxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     11/04/08    First release of TestSPCDataCheckRead***/
/***   dvo  1.2     11/05/08    Distinguish between "OK" and error   ***/
/***   dvo  1.3     11/14/08    Change to 1 for a nonTestSPC error;  ***/
/***                            string manipulation fixes            ***/
/***                                                                 ***/
/***********************************************************************/

/*                                                                     */
/* Parses Tdcode status message from TestWare                          */
/* Return values :                                                     */
/*     Integer greater than 0 is a TestSPC Rule number                 */
/*     0 is "OK" (default Tdcode message, means it is OK)              */
/*     1 is a nonTestSPC Tdcode error state                           */
/*                                                                     */

#include <iostream>

int main () 
{
  char Tdcode_status[256];
  char *statusptr;
  char *currtok;
  int spcrulecode = 0;

  std::cin.getline(Tdcode_status, 256);

  statusptr = strstr(Tdcode_status, "TESTSPCFAIL");
  if (statusptr != NULL) 
  {
    currtok = strtok(statusptr, ",");
    if (currtok != NULL) 
    {
      if (strcmp(currtok, "TESTSPCFAIL") == 0)
      {
        currtok = strtok(NULL, ",");
        if (currtok != NULL)
        {
          spcrulecode = atoi(currtok);
          return(spcrulecode);
        }
      }
    }
  }
  else if (strstr(Tdcode_status, "ERROR") != NULL)
  {
    return(1);
  }
  return(0);
}
