/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogC035DieID.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 09/27/05 09:44:27
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogC035DieID.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogC035DieID.cxx        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   hho  1.1     04/01/03    First release of TWPDLDataLogC035DieID**/ 
/***   dvo  1.2     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TWPDLDataLogC035DieID.cxx
//  Purpose: Source file for TWPDLDataLogC035DieID
//
//******************************************************************************
 

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogC035DieID.hxx"
#include "TWPDLDataLogC035DieID.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"


//------------------------------------------------------------------------------
boolean TWPDLDataLogC035DieID::Execute( void )
{

  int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */

  evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWdatatype+rowindexoffset, ev_ExprSite))) == 1) {        /* OK to log */
      boolean r1 = LogData(TWPDLData, "DEVLOT",      LOT,           (int) TWdatatype, NULL, ev_ExprSite);
      boolean r2 = LogData(TWPDLData, "DEVWAFID",    WAFERID,       (int) TWdatatype, NULL, ev_ExprSite);
      boolean r3 = LogData(TWPDLData, "DEVWAF",      WAFER,         (int) TWdatatype, NULL, ev_ExprSite);
      boolean r4 = LogData(TWPDLData, "DEVFAB",      FABID,         (int) TWdatatype, NULL, ev_ExprSite);
      boolean r5 = LogData(TWPDLData, "DEVX",        X,             (int) TWdatatype, NULL, ev_ExprSite);
      boolean r6 = LogData(TWPDLData, "DEVY",        Y,             (int) TWdatatype, NULL, ev_ExprSite);
      boolean r7 = LogData(TWPDLData, "DEVMISC",     MISC,          (int) TWdatatype, NULL, ev_ExprSite);
      boolean r8 = LogData(TWPDLData, "DEVCB",       Checkbits,     (int) TWdatatype, NULL, ev_ExprSite);
      boolean r9 = LogData(TWPDLData, "DEVREG",      Register,      (int) TWdatatype, NULL, ev_ExprSite);
      boolean r10 = LogData(TWPDLData,"DEVDESREV",   DesRev,        (int) TWdatatype, NULL, ev_ExprSite);
      boolean r11 = LogData(TWPDLData,"DEVTESTCODE", TestCode,      (int) TWdatatype, NULL, ev_ExprSite);
      boolean r12 = LogData(TWPDLData,"DEVMEMREPAIR",MemRepair,     (int) TWdatatype, NULL, ev_ExprSite);
      boolean r13 = LogData(TWPDLData,"DEVRESERVED", Reserved,      (int) TWdatatype, NULL, ev_ExprSite);
      boolean r14 = LogData(TWPDLData,"DEVSUCCESS",  EFuseSuccess,  (int) TWdatatype, NULL, ev_ExprSite);
      return (r1 || r2 || r3 || r4 || r5 || r6 || r7 || r8 || r9 || r10 || r11 || r12 || r13 || r14);
    }

  return FALSE;


} // TWPDLDataLogC035DieID::Execute */

//------------------------------------------------------------------------------
void TWPDLDataLogC035DieID::ResetRecover( void )
{
} // TWPDLDataLogC035DieID::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogC035DieID::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogC035DieID::CompileDate */

