

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogDieID.cxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 09/27/05 09:44:27
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogDieID.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogDieID.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     03/25/02    First release of TWPDLDataLogDieID   ***/
/***   dvo  1.2     07/02/02    Modify to assure all parameters get  ***/
/***                            logged, skipping blank parameters    ***/
/***   dvo  1.3     07/12/02    Return TRUE if any logging successful***/
/***   dvo  1.4     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogDieID.cxx
//  Purpose: Source file for TWPDLDataLogDieID
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogDieID.hxx"
#include "TWPDLDataLogDieID.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"


//------------------------------------------------------------------------------
boolean TWPDLDataLogDieID::Execute( void )
{

  int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */

  evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWdatatype+rowindexoffset, ev_ExprSite))) == 1) {        /* OK to log */
      boolean r1 = LogData(TWPDLData, "DEVLOT",    LOT,       (int) TWdatatype, NULL, ev_ExprSite);
      boolean r2 = LogData(TWPDLData, "DEVWAFID",  WAFERID,   (int) TWdatatype, NULL, ev_ExprSite);
      boolean r3 = LogData(TWPDLData, "DEVWAF",    WAFER,     (int) TWdatatype, NULL, ev_ExprSite);
      boolean r4 = LogData(TWPDLData, "DEVFAB",    FABID,     (int) TWdatatype, NULL, ev_ExprSite);
      boolean r5 = LogData(TWPDLData, "DEVX",      X,         (int) TWdatatype, NULL, ev_ExprSite);
      boolean r6 = LogData(TWPDLData, "DEVY",      Y,         (int) TWdatatype, NULL, ev_ExprSite);
      boolean r7 = LogData(TWPDLData, "DEVMISC",   MISC,      (int) TWdatatype, NULL, ev_ExprSite);
      boolean r8 = LogData(TWPDLData, "DEVCB",     Checkbits, (int) TWdatatype, NULL, ev_ExprSite);
      boolean r9 = LogData(TWPDLData, "DEVREG",    Register,  (int) TWdatatype, NULL, ev_ExprSite);
      return (r1 || r2 || r3 || r4 || r5 || r6 || r7 || r8 || r9);
    }

  return FALSE;


} // TWPDLDataLogDieID::Execute */

//------------------------------------------------------------------------------
void TWPDLDataLogDieID::ResetRecover( void )
{
} // TWPDLDataLogDieID::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogDieID::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogDieID::CompileDate */

