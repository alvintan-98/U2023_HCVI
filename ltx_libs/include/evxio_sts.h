/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * evxio_sts.h  --  enumerated status codes and messages
 * 
 *******************************************************************************
 */

#ifndef EVXIO_STS_H
#define EVXIO_STS_H
#include "include/status.h"

///////// evxio status codes

enum STS_EVXIO {
    EVXIO_VALID_STS = EVXIO_STS,
    EVXIO_STS_CLIENT_EXIST,
    EVXIO_STS_NO_CLIENT,
    EVXIO_STS_BAD_CLIENT_TYPE,
    EVXIO_STS_STRM_NOT_DEF,
    EVXIO_STS_EMPTY,
    EVXIO_STS_UNKNOWN,
    EVXIO_STS_FILE_OPEN_FAILED,
    EVXIO_STS_LOCK_SET,
    EVXIO_INVALID_STS
};

#define EVXIO_STS_CLIENT_EXIST_M    "client already exists (ltx/evxio)"
#define EVXIO_STS_NO_CLIENT_M       "client does not exist (ltx/evxio)"
#define EVXIO_STS_BAD_CLIENT_TYPE_M "client is unknown type (ltx/evxio)"
#define EVXIO_STS_STRM_NOT_DEF_M    "undefined i/o stream (ltx/evxio)"
#define EVXIO_STS_EMPTY_M           "empty table, no clients (ltx/evxio)"
#define EVXIO_STS_FILE_OPEN_FAILED_M  "Cannot open file for appending (ltx/evxio)"
#define EVXIO_STS_LOCK_SET_M	    "cannot change client settings because locked for single usage (/ltx/evxio)"
#define EVXIO_STS_UNKNOWN_M         "unknown status (ltx/evxio)"
/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

