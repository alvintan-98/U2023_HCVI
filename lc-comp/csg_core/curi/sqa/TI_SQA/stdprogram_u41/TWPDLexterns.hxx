 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLexterns.hxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 10/13/08 10:29:49
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLexterns.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLexterns.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     09/26/05    Initial release of TWPDLexterns      ***/
/***   dvo  1.2     09/27/05    Remove unneeded extern declarations  ***/
/***   msh  1.3     08/07/06    Add AddData & include guard          ***/
/***   dvo  1.4     09/08/08    Changes for R15.2 compatibility      ***/
/***   dvo  1.5     10/13/08    Changes to use Log object multisite  ***/
/***                            columns rather than building a row   ***/
/***                            for each site to speed up D messages ***/
/***                                                                 ***/
/***********************************************************************/

#ifndef TWPDLEXTERNS_HXX
#define TWPDLEXTERNS_HXX

boolean IsBlankStr( const char* datastr );
evc_Log *GetLog(evc_Log *logptr, TWPDLColConfigType *colconfig, int numcol, WS_CONST char* recname, WS_CONST char* titlestr );
int AddLogRow (evc_Log &log, const char *Name, const char *units);
int FindLogRow (evc_Log &log, const char *Name, const char *units, int site = 1, boolean newrow = TRUE);
int CheckLogRow (evc_Log &log, const char *Name, const char *units, int site = 1, boolean newrow = TRUE);
boolean LogData (evc_Log *logptr, const char *Name, EV_Float logval, int type, const char *units = NULL,  int site = 1);
boolean LogData (evc_Log *logptr, const char *Name, EV_Float logval, const char *units = NULL, int site = 1);
boolean LogData (evc_Log *logptr, const char *Name, int logval, int type, const char *units = NULL,  int site = 1);
boolean LogData (evc_Log *logptr, const char *Name, int logval, const char *units = NULL, int site = 1);
boolean LogData (evc_Log *logptr, const char *Name, const char* logval, int type, const char *units = NULL,  int site = 1);
boolean LogData (evc_Log *logptr, const char *Name, const char* logval, const char *units = NULL, int site = 1);
// appends/writes data to the log object row
boolean AddData (evc_Log *logptr, const char *Name, const char* logval, int type, const char *units = NULL, int site = 1);
void ClearDataTable();

#endif // TWPDLEXTERNS_HXX
