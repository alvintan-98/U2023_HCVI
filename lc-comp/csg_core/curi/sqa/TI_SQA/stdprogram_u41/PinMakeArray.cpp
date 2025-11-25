/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: PinMakeArray.cpp                  ***/
/***                    Description: PinMakeArray source file        ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include "PinMakeArray.h"
#define EV_DIM(aa) (sizeof(aa)/sizeof(aa[0])) 


static int AddLogRow (Log &log, const char *PinName, const char *TCNum,  const char *PinNum, const char *PFflag, SITE tsite = SITE_1)
{
	int row = log.GetNumberOfRows (0); 
	if (row >= 0)
	{
		StringS SV_Name;
		SiteIter site_iter;
        for (site_iter = LoadedSites.Begin(); !site_iter.End (); ++site_iter)
		{
			SITE lsite = site_iter.GetValue();
	        SV_Name = PinName;
			log.SetValue (lsite, evLogPinName, row, SV_Name);
        }
	    SV_Name = TCNum; 
	    log.SetValue (tsite, evLogTCNum, row, SV_Name);
	    
	    SV_Name = PFflag; 	    
	    log.SetValue (tsite, evLogPFflag, row, SV_Name);
	    
	    SV_Name = PinNum; 	    
	    log.SetValue (tsite, evLogPinNum, row, SV_Name);
	    
      }
      return row;
}

/*                                                                        */
/* Searches an evc_Log object for an existing row, if it does not find    */
/* a match, adds the row. Returns the row number.                         */
/*                                                                        */

static int FindLogRow (Log &log, const char *PinName, const char *TCNum,  const char *PinNum, const char *PFflag, SITE tsite = SITE_1)
{
	int  row = AddLogRow (log,  PinName, TCNum, PinNum, PFflag, tsite);
	return row;
}

static bool LogData (Log logptr, const char *PinName, const char *TCNum,  const char *PinNum, const char *PFflag, SITE site = SITE_1)
{
    
	if (PinName != NULL) 
    	if (logptr.Valid()) {
	    	int row = FindLogRow (logptr, PinName, TCNum, PinNum, PFflag, site);
            return (true);
         }
    return (false);
}

static Log PinGetLog(Log logptr, PinDataColConfigType *colconfig, int numcol, const char* recname, const char* titlestr)
{   
        if (logptr.Valid())
			logptr.Clear(-1,-1);
        else {
			logptr = Log::Create(recname);   /* Create a Log Object */
        	if ((logptr.Valid()) && (logptr.GetNumberOfColumns() < evLogPFflag))
            {
            /* need to create and initialize the log object */
            	logptr.SetTitle(titlestr);
	        	LogColumnInfo info;

                for (int ii = 0; ii < numcol; ii++)
                {
	       			info.Name = colconfig[ii].Str;
					info.Type = colconfig[ii].Type;
                    logptr.SetColumnInfo(colconfig[ii].Col, info);
               }
            }
        }
        return logptr;
}
BoolS PinMakeArray(StringS PinName, StringS TCNum, StringS PinNum, StringS PFflag)
{
  Log PinLog = Log::Find(PinRecordName);	         //get a pointer to the data record                
  PinData = PinLog;
  SiteIter site_iter = ActiveSites.Begin();
  SITE EVs_site = site_iter.GetValue();	       

  if (PinData.GetNumberOfColumns() > evLogPinName)
  {
   bool OK=LogData(PinData, PinName, TCNum, PinNum, PFflag, EVs_site);
   return(true);
  }
  return(false);

}
StringS PinMakeArrayInit(StringS PinName, StringS TCNum, StringS PinNum, StringS PFflag)
{
        /*  Get a new table every init time */
	PinData = PinGetLog(PinData, PinDataColConfig, EV_DIM(PinDataColConfig),
                  PinRecordName, "PinMakeArray table");
        PinData.Clear(-1,-1);
        return("TRUE");
} 

