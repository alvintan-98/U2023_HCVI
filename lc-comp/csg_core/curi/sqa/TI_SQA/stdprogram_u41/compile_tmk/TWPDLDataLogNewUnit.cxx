 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogNewUnit.cxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 10/13/08 11:09:15
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogNewUnit.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogNewUnit.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***   dvo  1.2     03/06/02    Change all evLogDataValue types to   ***/
/***                            char* (STRING)                       ***/
/***   dvo  1.3     04/25/03    Fix warning for uninitialized TWPDL  ***/
/***   dvo  1.4     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***   dvo  1.5     10/13/08    Changes to use Log object multisite  ***/
/***                            columns rather than building a row   ***/
/***                            for each site to speed up D messages ***/
/***   dvo  1.6     10/13/08    Add TWPDLControlVals to allow direct ***/
/***                            addressing of SerialNumber row to    ***/
/***                            avoid time searching in every unit   ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogNewUnit.cxx
//  Purpose: Source file for TWPDLDataLogNewUnit
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogNewUnit.hxx"
#include "TWPDLDataLogNewUnit.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

//------------------------------------------------------------------------------

boolean TWPDLDataLogNewUnit::Execute( void )
{

  int dtypeloop;
  int divisor;
  int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
  int sernum;

  ClearDataTable();                                 /*  If a data table already exists, clear it */

  evc_Log Log (TWPDLControlName, TRUE);             /* Open the PDL control record */
  TWPDLControlData = &Log;

  if (Log.GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */

    for (dtypeloop = TWMinimumData; dtypeloop < lastTWDataType; dtypeloop++) {
      divisor = atoi(EV_NS(Log.GetValue(evLogDataValue, dtypeloop, ev_NoSite)));
      if (divisor == 0) {
        Log.SetValue(evLogDataValue, dtypeloop+rowindexoffset, "0", ev_ExprSite);      /* If VolumeDial not set, no Logging   */
      }
      else {
        sernum = (unitnum == 0) ? EV_CURTP->GetCurSerial(ev_ExprSite) : unitnum;

        div_t divres = div(sernum, divisor);
        if (divres.rem == 0) 
          Log.SetValue(evLogDataValue, dtypeloop+rowindexoffset, "1", ev_ExprSite);    /* This unit gets logged at this volume */
        else
          Log.SetValue(evLogDataValue, dtypeloop+rowindexoffset, "0", ev_ExprSite);    /* This unit does not get logged        */
      }
    }
    char valstr[16];
    sprintf(valstr, "%d", sernum);
    Log.SetValue(evLogDataValue, TWPDLSerialNumber, valstr, ev_ExprSite);             /* Log serial number of unit            */
    return TRUE;
  }
  else {
    fprintf(stdout, "WARNING : TWPDL not initialized. Use TWPDLInitialize first.\n");
    return FALSE;
  }

} // TWPDLDataLogNewUnit::Execute */

//------------------------------------------------------------------------------

void TWPDLDataLogNewUnit::ResetRecover( void )
{
} // TWPDLDataLogNewUnit::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogNewUnit::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogNewUnit::CompileDate */

