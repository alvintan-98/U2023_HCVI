 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWPDLGlobals.hxx                
        VERSION NO.     : 1.10
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 10/13/08 11:09:14
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWPDLGlobals.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLGlobals.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/27/02    Initial release of TWPDL support     ***/
/***   dvo  1.2     03/06/02    Make evLogDataValue column STRING to ***/
/***                            to allow any type of information to  ***/
/***                            be stored.                           ***/
/***   dvo  1.3     06/20/02    Add TWNameLen, TWValStrLen           ***/
/***   msh  1.4     05/06/05    Name strings from static to const;   ***/
/***                            Support for TWPDL...PatternFail      ***/
/***   dvo  1.5     06/03/05    Change strings from const to static, ***/
/***                            otherwise they do not compile        ***/
/***   msh  1.6     08/09/06    Add multiple inclusion guard         ***/
/***   dvo  1.7     08/24/07    Add TWPMessageStrLen                 ***/
/***   dvo  1.8     09/08/08    Changes for R15.2 compatibility      ***/
/***   dvo  1.9     10/13/08    Extend initialization of TWPDLControl***/
/***                            variable to handle special sites like***/
/***                            ev_NoSite (site 18)                  ***/
/***   dvo  1.10    10/13/08    Add TWPDLControlVals to allow direct ***/
/***                            addressing of SerialNumber row to    ***/
/***                            avoid time searching in every unit   ***/
/***                                                                 ***/
/***********************************************************************/

#ifndef TWPDLGLOBALS_HXX
#define TWPDLGLOBALS_HXX

#include "TWPDLTypes.hxx"

extern ev_SiteNumber ev_ExprSite;               /* Expression processor will stuff this with the
                                                   site that is being executed */
// This is in here to account for the fact that LTX changed an 
// argument in an error function from char* to const char*
// in R15.2. Check for releases > R15.1 and set differently. 
#if defined(EV_API_MAJOR) && defined(EV_API_MINOR)
#if (EV_API_MAJOR >= 15) && (EV_API_MINOR >= 1)
#define WS_CONST const
#endif
#else
#define WS_CONST
#endif

static evc_Log           *TWPDLData = NULL;
static WS_CONST char     *TWPDLRecordName = "TWPDLData";
static evc_Log           *TWPDLControlData = NULL;
static WS_CONST char     *TWPDLControlName = "TWPDLControlInfo";
static evc_Log           *TWPDLPMsgData = NULL;
static WS_CONST char     *TWPDLPRecordName = "TWPDLPMsgData";

const int      TWNameLen = 30;
const int      TWValStrLen = 254;
const int      TWPMessageStrLen = 4000;

static boolean  TWPDLControlInitialized[] = {                   // Init for 20 sites 
                                                                //(LTX MAX_SITES + room for ev_NoSite and others)
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE , 
                   FALSE ,  FALSE ,  FALSE ,  FALSE 
                };

struct TWPDLColConfigType{
    evLogCols Col;
    const char *Str;
    evc_Log::BasicType Type;
};

static TWPDLColConfigType TWPDLColConfig[] = {
    { evLogDataName,            "Name",         evc_Log::STRING	},
    { evLogDataValue,           "Data",         evc_Log::STRING	},
    { evLogDataUnits,           "Units",        evc_Log::STRING	},
    { evLogDataTWDataType,      "TWDataType",   evc_Log::INT	}
};

static TWPDLColConfigType TWPDLControlColConfig[] = {
    { evLogDataName,            "Name",         evc_Log::STRING	},
    { evLogDataValue,           "Val",          evc_Log::STRING	}
};


/* ALWAYS make sure that the TWPDLControlVals match the TWPDLControlVars array positions */
static const char *TWPDLControlVars[] = {                               /* The control record has the following fixed rows */
                                    "TWMinDataFreq" ,                   /* 0 */
                                    "TWNomDataFreq" ,                   /* 1 */
                                    "TWExtDataFreq" ,                   /* 2 */
                                    "TWExhDataFreq" ,                   /* 3 */
                                    "TWMinUnitOK"   ,                   /* 4 */
                                    "TWNomUnitOK"   ,                   /* 5 */
                                    "TWExtUnitOK"   ,                   /* 6 */
                                    "TWExhUnitOK"   ,                   /* 7 */
                                    "TWPDLInit"     ,                   /* 8 */
                                    "TWPDLSerialNumber"                 /* 9 */
};

enum TWPDLControlVals {             TWPDLInit =         8,
                                    TWPDLSerialNumber = 9 };

#endif // TWPDLGLOBALS_HXX
