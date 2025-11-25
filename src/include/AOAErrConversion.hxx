#ifndef AOAErrCONVERSION_HXX
#define AOAErrCONVERSION_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: AOAErrConversion.hxx 

        Created: Ivy Chow, Feb.23, 1993

 ***************************************************************************/

#include <stdio.h>
#include <tr_err_msg.h>

const int undefined_enum = -2;
const int end_conversion = -1;

// Severity lever  
struct severity_conversion { 
    int aoa_enum;
    const char* aoa_name;
    int err_enum;
    const char*  err_name;
};

EV_ErrorData::SEVERITY err2aoaSeverity(Severity );
const char *aoaSeverityName(EV_ErrorData::SEVERITY );
const char *errSeverityName(Severity);

// Notify types
struct tp_notify_conversion {
    int aoa_enum;
    const char* aoa_name;
    int err_enum;
    const char* err_name;
};

err_type aoa2errTYPE(EV_ErrorData::TYPE );
EV_ErrorData::TYPE err2aoaTYPE(err_type );
const char *aoaErrTypeName(EV_ErrorData::TYPE );
const char *ErrTypeName(err_type);

#endif
