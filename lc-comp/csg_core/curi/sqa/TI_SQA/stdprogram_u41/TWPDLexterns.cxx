 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLexterns.cxx                
        VERSION NO.     : 1.21
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 01/08/09 11:37:26
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLexterns.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLexterns.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***   dvo  1.2     03/06/02    Add newrow boolean to FindLogRow;    ***/
/***                            Convert all log values to char*      ***/
/***                            to save in STRING type column;       ***/
/***                            TEMPORARY fix for clearRow bug that  ***/
/***                            does not deallocate                  ***/
/***   dvo  1.3     06/15/02    Put double-quotes around all strings ***/
/***                            that do not have double-brackets     ***/
/***   dvo  1.4     06/20/02    Add checks for string lengths        ***/
/***   dvo  1.5     11/08/02    LogData for char* check for NULL data***/
/***   dvo  1.6     03/29/04    Add error branch in AddLogRow for <0 ***/
/***   dvo  1.7     07/19/04    Increase size of valstr for extra    ***/
/***                            chars needed for text striings       ***/
/***   dvo  1.8     10/01/04    Make LogData routines not static;    ***/
/***                            Make string logvals const char*      ***/
/***   hho  1.9     09/21/05    Add include of tm_globals.hxx &      ***/
/***                            TWPDLGlobals.hxx                     ***/
/***   dvo  1.10    09/27/05    Switch from include TWPDLexterns.cxx ***/
/***                            to cxx in .make file, hxx here       ***/
/***   dvo  1.11    09/27/05    Remove static declaration from funcs ***/
/***   msh  1.12    08/09/06    Add AddData                          ***/
/***   dvo  1.13    06/10/07    Debug code for temporary release     ***/
/***   dvo  1.14    08/28/07    Remove debug messages; Add new const ***/
/***                            TWPMessageStrLen to use for AddData  ***/
/***                            which is used only for P messages and***/
/***                            needs a longer limit                 ***/
/***   dvo  1.15    11/09/07    Eliminate search for matching row in ***/
/***                            FindLogRow, just always add new (TTR)***/
/***   dvo  1.16    11/20/07    Put back search for matching row for ***/
/***                            LogData statements without a radio   ***/
/***                            dial control (non-data tables) but   ***/
/***                            leave off for controllable (DATA)    ***/
/***                            parameters                           ***/
/***   dvo  1.17    01/15/08    Search for matching row in AddData   ***/
/***                            for P messages to prevent repeating  ***/
/***                            P messages                           ***/
/***   dvo  1.18    04/11/08    Eliminate length check on P messages ***/
/***                            because enVision will handle any     ***/
/***                            length and TIHandler breaks it into  ***/
/***                            4K chunks for TestWare               ***/
/***   dvo  1.19    09/08/08    Changes for R15.2 compatibility      ***/
/***   dvo  1.20    10/13/08    Changes to use Log object multisite  ***/
/***                            columns rather than building a row   ***/
/***                            for each site to speed up D messages ***/
/***   dvo  1.21    01/08/09    Add EV_NS to strcmp to avoid crash   ***/
/***                                                                 ***/
/***********************************************************************/

#include "tm_globals.hxx"
#include "TWPDLGlobals.hxx"

boolean IsBlankStr( const char* datastr )
{
  return(strspn(datastr, " ") == strlen(datastr));
}
/*                                                                        */
/* This routine receives a pointer, and config information for an         */
/* evc_Log object (for internal datalogging). If the pointer is NULL,     */
/* it creates a new evc_Log object and returns the address, otherwise     */
/* it simply returns the pointer it got.                                  */
/*                                                                        */

evc_Log *GetLog(evc_Log *logptr, TWPDLColConfigType *colconfig, int numcol, WS_CONST char* recname, WS_CONST char* titlestr )
{
	if (logptr == NULL) {
                                                                  /* Look to see if it is already in shared memory */
	    logptr = new evc_Log (recname, TRUE);                 /* Create a Log Object, TRUE for multisite support */
	    if ((logptr != NULL) && (logptr->GetMaxColumnIndex() < evLogDataTWDataType)) {
                                                                  /* need to create and initialize the log object */
		logptr->SetTitle(titlestr);
		for (int ii = 0; ii < numcol; ii++) {
		    logptr->DefineColumn(colconfig[ii].Col, (char *)colconfig[ii].Str, 
						colconfig[ii].Type);
		}
	    }
	}
        return logptr;
}

/*                                                                        */
/* Adds one row to an evc_Log object. Returns the row number.             */
/*                                                                        */

int AddLogRow (evc_Log &log, const char *Name, const char *units)
{
    if (Name != NULL) {
      if (!IsBlankStr(Name)) {
        if (strlen(Name) <= TWNameLen)
        {
          int row = log.GetMaxRowIndex (evLogDataName, ev_NoSite) + 1;
          if (row >= 0) {
            log.SetValue (evLogDataName, row, (char *)Name, ev_NoSite);
            if (units != NULL)
              log.SetValue (evLogDataUnits, row, (char *)units, ev_NoSite);
	    return row;
          }
          else {
            fprintf(stdout, "TWPDL error, row = %d.\n", row);
            return -1;
          }
        }
        else {
          fprintf(stdout, "TWPDL Name %s is >%d characters. No data will be logged.\n", Name, TWNameLen);
          return -1;
        }
      }
      else {
        fprintf(stdout, "TWPDL Name %s is BLANK. No data will be logged.\n", Name);
        return -1;
      }
    }
    else {
      fprintf(stdout, "TWPDL Name is NULL. No data will be logged.\n");
      return -1;
    }
}

/*                                                                        */
/* Searches an evc_Log object for an existing row, if it does not find    */
/* a match, adds the row. Returns the row number.                         */
/*                                                                        */

int FindLogRow (evc_Log &log, const char *Name, const char *units, int site = 1, boolean newrow = TRUE)
{
    if (Name != NULL) {
          int row = log.locateRow (evLogDataName, Name, ev_NoSite);
          if (row < 0) {
            if (newrow)
	      row = AddLogRow (log, Name, units);
          }
	return row;
    }
    return -1;
}

/*                                                                        */
/* Checks the current last row to see if it is the one we want. If so,    */
/* then we will log the data to this row. This allows multisite to use    */
/* the multisite nature of the evc_Log object correctly, and eliminates   */
/* the possibility that multiple calls (for instance, sith the "Site"     */
/* option) will create redundant records to log later.                    */
/*                                                                        */

int CheckLogRow (evc_Log &log, const char *Name, const char *units, int site = 1, boolean newrow = TRUE)
{
    if (Name != NULL) {
          int row = log.GetMaxRowIndex (evLogDataName, ev_NoSite);
          if (row >= 0) {
            if (strcmp(EV_NS(log.GetValue(evLogDataName, row, ev_NoSite)), Name) != 0)
	      row = AddLogRow (log, Name, units);
          }
          else {
            row = AddLogRow (log, Name, units);
          }
	return row;
    }
    return -1;
}

/*                                                                        */
/* LogData datalogs one named variable to an evc_Log object. Also logs    */
/* units, if sent. There are several of these, overloaded, for the many   */
/* types of data that can be logged (EV_Float, int, String)               */
/*                                                                        */

boolean LogData (evc_Log *logptr, const char *Name, EV_Float logval, const char *units = NULL, int site = 1)
{
    evc_Log *Log = logptr;
    if ((Log != NULL) && (Name != NULL)) {
	int row = FindLogRow (*Log, Name, units, ev_NoSite);
	if (row >= 0) {
            double valcopy = logval;
            char valstr[TWValStrLen];
            sprintf(valstr, "%e", valcopy);
	    return Log -> SetValue (evLogDataValue, row, valstr, site);
	}
    }
    return FALSE;
}

boolean LogData (evc_Log *logptr, const char *Name, int logval, const char *units = NULL, int site = 1)
{
    evc_Log *Log = logptr;
    if ((Log != NULL) && (Name != NULL)) {
	int row = FindLogRow (*Log, Name, units, ev_NoSite);
	if (row >= 0) {
            char valstr[TWValStrLen];
            sprintf(valstr, "%d", logval);
	    return Log -> SetValue (evLogDataValue, row, valstr, site);
	}
    }
    return FALSE;
}

boolean LogData (evc_Log *logptr, const char *Name, const char* logval, const char *units = NULL, int site = 1)
{
    evc_Log *Log = logptr;
    if ((Log != NULL) && (Name != NULL) && (logval != NULL)) {
      if (!IsBlankStr(logval)) {
        if (strlen(logval) <= TWValStrLen) {
	  int row = FindLogRow (*Log, Name, units, ev_NoSite);
	  if (row >= 0) {
              char valstr[TWValStrLen+2];
              sprintf(valstr, "\"%s\"", logval);
	      return Log -> SetValue (evLogDataValue, row, valstr, site);
	  }
        }
        else {
          fprintf(stdout, "TWPDL Value %s is > %d. No data will be logged.\n", logval, TWValStrLen);
        }
      }
    }
    return FALSE;
}


/*                                                                        */
/* appends/writes data to the log object row for items with TWDPl         */
/* volume dial type, which are assumed to be Data, no search for parm     */
/* needed, just add a row for each new variable                           */
/*                                                                        */

boolean LogData (evc_Log *logptr, const char *Name, EV_Float logval, int type, const char *units = NULL,  int site = 1)
{
    evc_Log *Log = logptr;
    if ((Log != NULL) && (Name != NULL)) {
	int row = CheckLogRow (*Log, Name, units);
	if (row >= 0) {
	    Log -> SetValue (evLogDataTWDataType, row, type, site);
            double valcopy = logval;
            char valstr[TWValStrLen];
            sprintf(valstr, "%e", valcopy);
	    return Log -> SetValue (evLogDataValue, row, valstr, site);

	}
    }
    return FALSE;
}

boolean LogData (evc_Log *logptr, const char *Name, int logval, int type, const char *units = NULL,  int site = 1)
{
    evc_Log *Log = logptr;
    if ((Log != NULL) && (Name != NULL)) {
	int row = CheckLogRow (*Log, Name, units);
	if (row >= 0) {
	    Log -> SetValue (evLogDataTWDataType, row, type, site);
            char valstr[TWValStrLen];
            sprintf(valstr, "%d", logval);
	    return Log -> SetValue (evLogDataValue, row, valstr, site);
	}
    }
    return FALSE;
}

boolean LogData (evc_Log *logptr, const char *Name, const char* logval, int type, const char *units = NULL,  int site = 1)
{
    evc_Log *Log = logptr;
    if ((Log != NULL) && (Name != NULL) && (logval != NULL)) {
      if (!IsBlankStr(logval)) {
        if (strlen(logval) <= TWValStrLen) {
	  int row = CheckLogRow (*Log, Name, units);
	  if (row >= 0) {
	      Log -> SetValue (evLogDataTWDataType, row, type, site);
              char valstr[TWValStrLen+2];
              if ((logval[0] == '[') && (logval[strlen(logval)-1] == ']'))
                sprintf(valstr, "%s", logval);
              else
                sprintf(valstr, "\"%s\"", logval);
	      return Log -> SetValue (evLogDataValue, row, valstr, site);
	  }
        }
        else {
          fprintf(stdout, "TWPDL Value %s is > %d characters. No data will be logged.\n", logval, TWValStrLen);
        }
      }
    }
    return FALSE;
}


/*                                                                        */
/* appends/writes data to the log object row                              */
/*                                                                        */

boolean AddData(evc_Log *logptr, const char *Name, const char* logval, int type, const char *units, int site)
{
    if (logptr && Name && !IsBlankStr(logval))
	{	size_t logval_len = strlen(logval);
		int row = FindLogRow(*logptr, Name, units, site);
	  	if (row >= 0)
		{
			char append_buf[TWPMessageStrLen+1];
			const char* prev_value = logptr->GetValue(evLogDataValue, row, site);
			if (prev_value && *prev_value != '\0')
			{
				int nwr = snprintf(append_buf, TWPMessageStrLen+1, "%s%s", prev_value, logval);
				if (nwr < 0 || nwr >= TWPMessageStrLen+1)
				{ 	cout << "AddData: Error appending data to " << Name << "; append length = " << nwr << "\n";
					return FALSE;
				}
				logval = append_buf;
			}
	      	else
			{	if (!logptr->SetValue(evLogDataTWDataType, row, type, site))
				{	cout << "AddData: SetValue failed setting data type for " << Name << "\n";
					return FALSE;
				}
			}
			if (!logptr->SetValue(evLogDataValue, row, const_cast<char*>(logval), site))
			{	cout << "AddData: SetValue failed setting value for " << Name << "\n";
				return FALSE;
			}
			return TRUE;
	  	}
        else
		{	cout << "AddData: AddLogRow failed for " << Name << "\n";
        }
    }
    return FALSE;
}


/*                                                                        */
/* Clears all rows, all sites of the TWPDL data record, if it has data    */
/*                                                                        */

void ClearDataTable()

{
   /* Clear the data table, if it is not already cleared */

  evc_Log Log (TWPDLRecordName, TRUE);     /* Get a data table by name, 2nd arg TRUE for multisite */
  if (Log.GetMaxColumnIndex () >= evLogDataTWDataType) {
    int Nrow = Log.GetMaxRowIndex (evLogDataName, ev_NoSite) + 1;
    for (int row = 0; row < Nrow; row++)
      Log.clearRow (row);   /* Clear the data */
  }
}

