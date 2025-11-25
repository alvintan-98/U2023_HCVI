static char PinMakeArrayGlobals_hxx_Sccs_Id[80] = "@(#) PinMakeArrayGlobals.hxx 1.6 11/29/12 14:31:33   c TI";


 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinMakeArrayGlobals.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 09/04/08 07:07:07
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinMakeArrayGlobals.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinMakeArrayGlobals.hxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   wbb  1.1     07/28/02    First release of PinMakeArray        ***/
/***   wbb  1.2     07/29/02    fix sccs header                      ***/
/***   wbb  1.3     07/29/02    change TcNum to TCNum                ***/
/***   wbb  1.4     10/10/02    ADD pass/fail variable               ***/
/***   wbb  1.5     10/10/02    fix one var dropped                  ***/
/***   dvo  1.6     09/04/08    Changes for R15.2 compatibility      ***/
/***                                                                 ***/
/***********************************************************************/

#include "PinMakeArrayTypes.hxx"

extern ev_SiteNumber ev_ExprSite;         
/* Expression processor will stuff this with the
   site that is being executed */

#if defined(EV_API_MAJOR) && defined(EV_API_MINOR)
#if (EV_API_MAJOR >= 15) && (EV_API_MINOR >= 1)
#define WS_CONST const
#endif
#else
#define WS_CONST
#endif

static evc_Log *PinData = NULL;
static WS_CONST char    *PinRecordName = "PinData";

const int      PinNameLen = 80;
const int      PinValStrLen = 254;


struct PinDataColConfigType{
    evLogPinCols Col;
    const char *Str;
    evc_Log::BasicType Type;
};

static PinDataColConfigType PinDataColConfig[] = {
    { evLogPinName,            "PinName",         evc_Log::STRING	},
    { evLogTCNum,              "TCNum",           evc_Log::STRING	},
    { evLogPinNum,             "PinNum",          evc_Log::STRING	},
    { evLogPFflag,             "PFflag",          evc_Log::STRING	},

};



