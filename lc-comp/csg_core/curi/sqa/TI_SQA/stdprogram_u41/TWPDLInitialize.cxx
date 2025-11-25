 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLInitialize.cxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 10/13/08 10:24:14
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLInitialize.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLInitialize.cxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/28/02    Initial release of TWPDLInitialize   ***/
/***   msh  1.2     06/03/05    Support for TWPDLDataLogPatternFail  ***/
/***   dvo  1.3     09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***   dvo  1.4     10/13/08    Changes to use Log object multisite  ***/
/***                            columns rather than building a row   ***/
/***                            for each site to speed up D messages ***/
/***                                                                 ***/
/***********************************************************************/





//******************************************************************************
//
//  Module : TWPDLInitialize.cxx
//  Purpose: Source file for TWPDLInitialize
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWPDLInitialize.hxx"
#include "TWPDLInitialize.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"


/*                                                                        */
/* Initializes the control table for the current site to all empty values.*/
/* If the table is not yet built, it builds all the rows needed.          */
/*                                                                        */

static void MakeTWPDLControlTable(evc_Log *logptr, int site)
{
  if (!TWPDLControlInitialized[site]) {
    TWPDLControlInitialized[site] = TRUE;
    int ii;
    for (ii=0; ii< EV_DIM(TWPDLControlVars); ii++) {
      LogData(logptr, TWPDLControlVars[ii], 0, NULL, site);
    }
  }
}

/*                                                                        */
/* Initializes the control table for the current site to all empty values.*/
/* If the table is not yet built, it builds all the rows needed.          */
/*                                                                        */

static evc_Log *SetTWPDLControlData(evc_Log *logptr, int freq, TWPDLInitialize::TWDataType datatype, int site)
{
    evc_Log *ret;
    if (logptr == NULL) {
      ret = GetLog(logptr, TWPDLControlColConfig, EV_DIM(TWPDLControlColConfig), TWPDLControlName, "TWPDL Control");
    }
    else 
      ret = logptr;

    MakeTWPDLControlTable(ret, site);

    if (ret != NULL) {
      LogData(ret, "TWPDLInit", 1, NULL, site);
      LogData(ret, TWPDLControlVars[datatype], freq, NULL, site);
    }
    return ret;
}


//------------------------------------------------------------------------------
boolean TWPDLInitialize::Execute( void )
{

    if (TWPDLData == NULL)                                                 /*  If a data table has not been built, initialize one */
      TWPDLData = GetLog(TWPDLData, TWPDLColConfig, EV_DIM(TWPDLColConfig),
                         TWPDLRecordName, "TestWare PDL Data");
    if (TWPDLPMsgData == NULL)                                                 /*  If a Pmsg table has not been built, initialize one */
      TWPDLPMsgData = GetLog(TWPDLPMsgData, TWPDLColConfig, EV_DIM(TWPDLColConfig),
                         TWPDLPRecordName, "TestWare PDL PMsg Data");
    ClearDataTable();                                                      /*  If a data table already exists, clear it */
    
    if ((TWPDLControlData = SetTWPDLControlData(TWPDLControlData, frequency, TWdatatype, ev_NoSite)) != NULL)
      return TRUE;
    else
      return FALSE;

} // TWPDLInitialize::Execute */

//------------------------------------------------------------------------------

void TWPDLInitialize::ResetRecover( void )
{
} // TWPDLInitialize::ResetRecover */

//------------------------------------------------------------------------------
const char* TWPDLInitialize::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TWPDLInitialize::CompileDate */

