/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: PinMakeArray.h                    ***/
/***                    Description : PinMakeArray include file      ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/



#include <Unison.h>


enum evLogPinCols {
    evLogPinName,
    evLogTCNum,
    evLogPinNum,
    evLogPFflag
};

static Log PinData;
static const char    *PinRecordName = "PinData";

const int      PinNameLen = 80;
const int      PinValStrLen = 254;


struct PinDataColConfigType{
    evLogPinCols Col;
    const char *Str;
    VarTypeS Type;
};

static PinDataColConfigType PinDataColConfig[] = {
    { evLogPinName,            "PinName",         SV_STRING	},
    { evLogTCNum,              "TCNum",           SV_STRING	},
    { evLogPinNum,             "PinNum",          SV_STRING	},
    { evLogPFflag,             "PFflag",          SV_STRING	},

};
