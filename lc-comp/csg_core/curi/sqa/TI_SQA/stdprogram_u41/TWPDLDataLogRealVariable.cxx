 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogRealVariable.cxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 09/27/05 09:44:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogRealVariable.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogRealVariable.cxx     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***   dvo  1.2     01/16/02    Return FALSE if some setup failure   ***/
/***   dvo  1.3     03/06/02    Change all evLogDataType to char*    ***/
/***   dvo  1.4     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogRealVariable.cxx
//  Purpose: Source file for TWPDLDataLogRealVariable
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogRealVariable.hxx"
#include "TWPDLDataLogRealVariable.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"


//------------------------------------------------------------------------------
boolean TWPDLDataLogRealVariable::Execute( void )
{
  int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */

  evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);	         /* get a pointer to the data record                */
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWdatatype+rowindexoffset, ev_ExprSite))) == 1) {        /* OK to log */
      return LogData(TWPDLData, name, value, (int) TWdatatype, NULL, ev_ExprSite);
    }

  return FALSE;

} // TWPDLDataLogRealVariable::Execute */

//------------------------------------------------------------------------------

void TWPDLDataLogRealVariable::ResetRecover( void )
{
} // TWPDLDataLogRealVariable::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogRealVariable::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogRealVariable::CompileDate */

