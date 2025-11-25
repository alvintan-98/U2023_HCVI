 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogPrint.cxx                
        VERSION NO.     : 1.12
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 11/24/09 13:43:50
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogPrint.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPrint.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***   dvo  1.2     02/04/02    Change GetMaxRow to use Data column  ***/
/***   dvo  1.3     02/04/02    Add EV_NS to program-> char* calls   ***/
/***   dvo  1.4     02/04/02    Remove bogus check for "??" now that ***/
/***                            GetNumRows fix is in                 ***/
/***   dvo  1.5     03/06/02    Change all evLogDataValue to char*   ***/
/***                            (STRING), correct bug choosing row   ***/
/***                            site in GetMaxRowIndex               ***/
/***   dvo  1.6     03/06/02    Guard print by length of string of   ***/
/***                            data to deal with empty data. This   ***/
/***                            is TEMPORARY, pending clearRow fix.  ***/
/***   dvo  1.7     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***   dvo  1.8     09/04/08    Changes for R15.2.0 compatibility    ***/
/***   dvo  1.9     10/13/08    Changes to use Log object multisite  ***/
/***                            columns rather than building a row   ***/
/***                            for each site to speed up D messages ***/
/***   dvo  1.10    09/01/09    If Name in ev_NoSite is empty, it may***/
/***                            be from LTX's Cadence TWPDLDataLog   ***/
/***                            calls that run the old way, so get it***/
/***                            from the Site                        ***/
/***   dvo  1.11    10/20/09    Fix crash bug due to missing brackets***/
/***   dvo  1.12    11/24/09    More crash fixes in string handling  ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogPrint.cxx
//  Purpose: Source file for TWPDLDataLogPrint
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogPrint.hxx"
#include "TWPDLDataLogPrint.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

//------------------------------------------------------------------------------
boolean TWPDLDataLogPrint::Execute( void )
{
  char valstr[1024];
  char namestr[1024];

  evc_Log ControlLog (TWPDLControlName, TRUE);                                                /* Open the PDL control record */
  TWPDLControlData = &ControlLog;
  int ctlrow = FindLogRow(*TWPDLControlData, "TWPDLSerialNumber", NULL, ev_NoSite, FALSE);
  int sernum = atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, ctlrow, ev_ExprSite)));

  evc_Log Log (TWPDLRecordName, TRUE);                                                /* Open the PDL data record */
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {                    /* If columns are built, record is ready for use */
    int Nrow = TWPDLData->GetMaxRowIndex(evLogDataValue, ev_ExprSite) + 1;
    fprintf(stdout, "\n\n\n                    TWPDLData\n");
    fprintf(stdout, "==================================================\n");
    fprintf(stdout, "Unit Ser Num : %6d    \n", sernum);
    for (int row = 0; row < Nrow; row++) {
      const char *val = TWPDLData->GetValue(evLogDataValue, row, ev_ExprSite);
      if (val != NULL)
      {
        strcpy(valstr, val);
      }
      else
      {
        strcpy(valstr, "");
      }
      const char *name;
      if (strlen(valstr) > 0)                                // TEMPORARY BECAUSE CLEAR DOES NOT WORK RIGHT
      {
        name = TWPDLData->GetValue(evLogDataName, row, ev_NoSite);
        if (name != NULL)
        {
          strcpy(namestr, name);
        }
        else
        {
          strcpy(namestr, "");
        }
        if (strlen(namestr) > 0)
        {
          fprintf(stdout, "Name = %s Value = %s \n", name, val); 
        }
        else
        {
          fprintf(stdout, "Name = %s Value = %s \n", EV_NS(TWPDLData->GetValue(evLogDataName, row, ev_ExprSite)), val); 
        }
      }
    }
  }
  return TRUE;

} // TWPDLDataLogPrint::Execute */

//------------------------------------------------------------------------------

void TWPDLDataLogPrint::ResetRecover( void )
{
} // TWPDLDataLogPrint::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogPrint::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogPrint::CompileDate */

