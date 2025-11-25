/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: AOAErrConversion.cxx 

        Created: Ivy Chow, Apr.16, 1993

 ***************************************************************************/

#include <AOAErrConversion.hxx>

struct severity_conversion  ErrSeverityConv[] =
    {
{int(EV_ErrorData::START_SEVERITY), "START_SEVERITY",undefined_enum,"ERR_UNKNOW_SEVERITY" },
{int(EV_ErrorData::C_NO_LOG), "C_NO_LOG", int(ERR_NO_LOG),"NO_LOG" },
{int(EV_ErrorData::C_ADVISORY), "C_ADVISORY", int(ERR_ADVISORY), "ADVISORY" },
{int(EV_ErrorData::C_EVERROR),"C_EVERROR",int(ERR_EVERROR),"EVERROR" },
{int(EV_ErrorData::C_CONTINUE), "C_CONTINUE", int(ERR_CONTINUE), "CONTINUE" },
{int(EV_ErrorData::C_YES_NO), "C_YES_NO", int(ERR_YES_NO), "YES_NO" },
{int(EV_ErrorData::C_SEVERE), "C_SEVERE", int(ERR_SEVERE),"SEVERE" },
{int(EV_ErrorData::C_XSEVERE),"C_XSEVERE", int(ERR_XSEVERE),"XSEVERE" },
{int(EV_ErrorData::C_FATAL),"C_FATAL", int(ERR_FATAL),"FATAL"},
{
   int( EV_ErrorData::C_SILENT_FATAL ), "C_SILENT_FATAL",
   int( ERR_SILENT_FATAL ), "SILENT_FATAL"
},
{int(EV_ErrorData::C_FORCED_FATAL),"C_FORCED_FATAL", int(ERR_FORCED_FATAL),"FORCED_FATAL"},
{int(EV_ErrorData::END_SEVERITY),"END_SEVERITY",undefined_enum,"UNKNOW_SEVERITY"
 },
{(int)end_conversion,(const char *)NULL,(int)end_conversion,(const char *)NULL}
};

struct tp_notify_conversion ErrTypeConv[] = {
{int(EV_ErrorData::START_TYPE), "START_TYPE",undefined_enum,"Unknown EV_TYPE"},
{int(EV_ErrorData::UNIX_INTERNAL), "UNIX_INTERNAL",ERR_UNIX,"UNIX_TYPE"},
{int(EV_ErrorData::RPC_INTERNAL),"RPC_INTERNAL",int(ERR_RPC),"RPC_TYPE"},
{int(EV_ErrorData::EV_INTERNAL),"EV_INTERNAL",(int)ERR_TR,"TR_TYPE"},
{int(EV_ErrorData::X_INTERNAL),"X_INTERNAL",(int)ERR_X,"X_TYPE"},
{int(EV_ErrorData::END_TYPE),"END_TYPE",undefined_enum,"Unknown ERR_TYPE"},
{(int)end_conversion,NULL,(int)end_conversion,NULL}
};

EV_ErrorData::SEVERITY 
err2aoaSeverity(Severity x)
{
    for (int ii = 0; ErrSeverityConv[ii].err_enum != end_conversion; ii++)  {
        if (ErrSeverityConv[ii].err_enum == x) 
            return (EV_ErrorData::SEVERITY)ErrSeverityConv[ii].aoa_enum; 
    }
    return (EV_ErrorData::SEVERITY)undefined_enum;
}

const char *
aoaSeverityName(EV_ErrorData::SEVERITY x)
{
    for (int ii = 0; ErrSeverityConv[ii].aoa_enum != end_conversion; ii++)  {
        if (ErrSeverityConv[ii].aoa_enum == x) 
            return ErrSeverityConv[ii].aoa_name; 
    }
    return "Unknow SEVERITY";
}

const char *
errSeverityName(Severity x)
{
    for (int ii = 0; ErrSeverityConv[ii].err_enum != end_conversion; ii++)  {
        if (ErrSeverityConv[ii].err_enum == x) 
            return ErrSeverityConv[ii].err_name; 
    }
    return "Unknow Severity";
}


EV_ErrorData::TYPE 
err2aoaTYPE(err_type x)
{
    for (int ii = 0; ErrTypeConv[ii].err_enum != end_conversion; ii++)  {
        if (ErrTypeConv[ii].err_enum == x) 
            return (EV_ErrorData::TYPE)ErrTypeConv[ii].aoa_enum; 
    }
    return (EV_ErrorData::TYPE)undefined_enum;
}

const char *
aoaErrTypeName(EV_ErrorData::TYPE x)
{
    for (int ii = 0; ErrTypeConv[ii].aoa_enum != end_conversion; ii++)  {
        if (ErrTypeConv[ii].aoa_enum == x) 
            return ErrTypeConv[ii].aoa_name; 
    }
    return "Unknow Error TYPE";
}

const char *
ErrTypeName(err_type x)
{
    for (int ii = 0; ErrTypeConv[ii].err_enum != end_conversion; ii++)  {
        if (ErrTypeConv[ii].err_enum == x) 
            return ErrTypeConv[ii].err_name; 
    }
    return "Unknow error TYPE";
}



