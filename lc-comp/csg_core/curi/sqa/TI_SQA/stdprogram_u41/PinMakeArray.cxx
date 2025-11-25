static char PinMakeArray_cxx_Sccs_Id[80] = "@(#) PinMakeArray.cxx 1.6 11/29/12 14:31:33   c TI";


 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinMakeArray.cxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 07/09/03 14:09:34
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinMakeArray.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinMakeArray.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   wbb  1.1     07/28/02    First release of PinMakeArray        ***/
/***   wbb  1.2     07/29/02    Fix sccs typo                        ***/
/***   dvo  1.3     08/14/02    Initialize record with GetLog        ***/
/***   wbb  1.4     10/06/02    add fail/pass strings                ***/
/***   wbb  1.5     10/10/02    took out scan for existing data      ***/
/***   wbb  1.6     07/09/03    Add multisite capability             ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : PinMakeArray.cxx
//  Purpose: Source file for PinMakeArray
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "PinMakeArray.hxx"
#include "PinMakeArray.mid"
#include "PinMakeArrayGlobals.hxx"

boolean IsBlankStr( const char* datastr )
{
  return(strspn(datastr, " ") == strlen(datastr));
}
/*                                                                        */
/* Adds one row to an evc_Log object. Returns the row number.             */
/*                                                                        */

static int AddLogRow (evc_Log &log, const char *PinName, const char *TCNum,  const char *PinNum, const char *PFflag,int tsite=1)
{
      int row = log.GetMaxRowIndex (0)+1;
      if (row >= 0)
      {
            ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
            for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
           {
              log.SetValue (evLogPinName, row, (char *)PinName,site);
            }
            log.SetValue (evLogTCNum, row, (char *)TCNum,tsite);
            log.SetValue (evLogPFflag, row, (char *)PFflag,tsite);
            log.SetValue (evLogPinNum, row, (char *)PinNum,tsite);
      }
	  return row;
}

/*                                                                        */
/* Searches an evc_Log object for an existing row, if it does not find    */
/* a match, adds the row. Returns the row number.                         */
/*                                                                        */

static int FindLogRow (evc_Log &log, const char *PinName, const char *TCNum,  const char *PinNum, const char *PFflag,int tsite=1)
{
	 int  row = AddLogRow (log,  PinName, TCNum,PinNum,PFflag,tsite);
	return row;
}

/*                                                                             */
/* LogData datalogs one set of Pin Data,(pin name, tester channel, pin number  */
/*                                                                             */

static boolean LogData (evc_Log *logptr, const char *PinName, const char *TCNum,  const char *PinNum, const char *PFflag, int site = 1)
{
    evc_Log *Log = logptr;
    int tsite=site;

if (PinName != NULL) 
    if (Log != NULL) {
	   int row = FindLogRow (*Log, PinName, TCNum,PinNum,PFflag,tsite);
          return (TRUE);
    }
    return FALSE;
}

//------------------------------------------------------------------------------
boolean PinMakeArray::Execute( void )
{
 /* If columns are built,  use it!*/
  evc_Log Log (PinRecordName, TRUE); /* get a pointer to the data record */
  PinData = &Log;

  if (PinData->GetMaxColumnIndex() >= evLogPinName)
  {
   boolean OK=LogData(PinData, PinName, TCNum, PinNum, PFflag, ev_ExprSite);

return(TRUE);
  }
  return FALSE;
} // PinMakeArray::Execute */

//------------------------------------------------------------------------------
void PinMakeArray::ResetRecover( void )
{
} // PinMakeArray::ResetRecover */

//------------------------------------------------------------------------------
const char* PinMakeArray::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PinMakeArray::CompileDate */
