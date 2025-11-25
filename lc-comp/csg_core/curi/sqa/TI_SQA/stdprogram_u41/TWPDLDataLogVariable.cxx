
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLDataLogVariable.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 09/27/05 09:44:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLDataLogVariable.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogVariable.cxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     03/06/02    First release of TWPDLDataLogVariable***/
/***   dvo  1.2     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TWPDLDataLogVariable.cxx
//  Purpose: Source file for TWPDLDataLogVariable
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLDataLogVariable.hxx"
#include "TWPDLDataLogVariable.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"


//------------------------------------------------------------------------------
boolean TWPDLDataLogVariable::Execute( void )
{
  int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */

  evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWdatatype+rowindexoffset, ev_ExprSite))) == 1) {        /* OK to log */
      return LogData(TWPDLData, name, value, (int) TWdatatype, NULL, ev_ExprSite);
    }

  return FALSE;


} // TWPDLDataLogVariable::Execute */

//------------------------------------------------------------------------------
void TWPDLDataLogVariable::ResetRecover( void )
{
} // TWPDLDataLogVariable::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLDataLogVariable::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLDataLogVariable::CompileDate */

