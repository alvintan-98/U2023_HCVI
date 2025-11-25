
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinMakeArrayexterns.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 09/04/08 07:07:07
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinMakeArrayexterns.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinMakeArrayexterns.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/02    First releae of PinMakeArrayexterns  ***/
/***        1.2     10/11/02    add delete the record if not null    ***/
/***  wbb   1.3     07/09/03    add clear the record if not null     ***/
/***  wbb   1.4     07/11/03    Remove site definition               ***/
/***  dvo   1.5     09/04/08    Changes for R15.2 compatibility      ***/
/***                                                                 ***/
/***********************************************************************/
/* This routine receives a pointer, and config information for an      */
/* evc_Log object (for internal datalogging). If the pointer is NULL,  */
/* it creates a new evc_Log object and returns the address, otherwise  */
/* it simply returns the pointer it got.                               */
/*                                                                     */
static evc_Log *PinGetLog(evc_Log *logptr, PinDataColConfigType *colconfig, int numcol, WS_CONST char* recname, WS_CONST char* titlestr)
{   
        if (logptr != NULL)
            logptr -> clear();
        if (logptr == NULL)
        {
           logptr = new evc_Log (recname, TRUE);   /* Create a Log Object, TRUE for multisite support */
           if ((logptr != NULL) && (logptr->GetMaxColumnIndex() < evLogPFflag))
           {
            /* need to create and initialize the log object */
               logptr->SetTitle(titlestr);
               for (int ii = 0; ii < numcol; ii++)
               {
		           logptr->DefineColumn(colconfig[ii].Col, (char *)colconfig[ii].Str, 
						colconfig[ii].Type);
               }
            }
        }
    return logptr;
}
