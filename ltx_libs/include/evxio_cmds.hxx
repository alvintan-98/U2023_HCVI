/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * evxio_cmds.hxx  --  header file enumerating valid evxio and fileio commands
 *
 * HISTORY:
 *   yymmdd       description
 *   ======  ===  ==============================================================
 *   011016  ming LTXun17353: Added EVXIO_GET_NUM_DATAVIEWER_CLIENTS and reply.
 *   981103  rst  Adding the CMD_EVXIO ( EVXIO_GET_CLIENT_PID and reply )
 *
 *******************************************************************************
 */

#ifndef EVXIO_CMDS_HXX
#define EVXIO_CMDS_HXX
#include "include/cmds.h"

// The Conventions:
//
//     Commands  are ODD
//     Responses are EVEN
//     Asynchronous cmds need no reply, subsequent cmds are "predecessor_cmd" + 2
//


enum CMD_EVXIO {
    EVXIO_VALID_CMD = EVXIO_CMDS,
    EVXIO_ADD_CLIENT,         // add a client to the routing table
    EVXIO_R_ADD_CLIENT,
    EVXIO_DEL_CLIENT,         // delete a client from the table
    EVXIO_R_DEL_CLIENT,
    EVXIO_ADD_STRM,           // add a stream to a client's list
    EVXIO_R_ADD_STRM,
    EVXIO_DEL_STRM,           // delete a stream from a client's list
    EVXIO_R_DEL_STRM,
    EVXIO_SET_STRM,           // set the client's stream list
    EVXIO_R_SET_STRM,
    EVXIO_GET_STRM,           // get the client's stream list
    EVXIO_R_GET_STRM,
    EVXIO_GET_NUM_CLIENTS,    // get the number of clients in the routing table(list)
    EVXIO_R_GET_NUM_CLIENTS,
    EVXIO_GET_NUM_DATAVIEWER_CLIENTS,    // get the number of dataviewer clients in the routing table(list)
    EVXIO_R_GET_NUM_DATAVIEWER_CLIENTS,
    EVXIO_GET_CLIENT,         // get the client's record associated with index into table
    EVXIO_R_GET_CLIENT,
    EVXIO_CHK_CLIENT,         // get the client's record associated with index into table
    EVXIO_R_CHK_CLIENT,
    EVXIO_TST_CMD,            // for sqa purpose only no response req'd
    //EVXIO_R_TST_CMD,        // REMEMBER: future asynch cmds will be "the predecessor + 2"
    EVXIO_GET_CLIENT_PID = EVXIO_TST_CMD + 2,   // get the client's pid if there is one.
    EVXIO_R_GET_CLIENT_PID,
    EVXIO_ETOOL_UP,
    EVXIO_R_ETOOL_UP,         // is errorTool connected?
    EVXIO_WRITE_STRM,         // no response req'd
    EVXIO_R_WRITE_STRM,       // unused
    EVXIO_SET_LOCK,           // set the client's lock
    EVXIO_R_SET_LOCK,
    EVXIO_GET_LOCK,           // get the client's lock
    EVXIO_R_GET_LOCK,
    EVXIO_INVALID_CMD
};


enum CMD_FILEIO {
    FILEIO_VALID_CMD = FILEIO_CMDS,
    FILEIO_OPEN,           // open a file
    FILEIO_R_OPEN,
    FILEIO_OPRINTER,       // open the print file
    FILEIO_R_OPRINTER,
    FILEIO_FLUSH,          // flush print files - now asynchronous(no reply)
    //FILEIO_R_FLUSH,      // REMEMBER: future asynch cmds will be "the predecessor + 2"
    FILEIO_PRINT = FILEIO_FLUSH + 2,// print a file
    //FILEIO_R_PRINT,      // REMEMBER: future asynch cmds will be "the predecessor + 2"
    FILEIO_CLOSE = FILEIO_PRINT + 2,// close a print file
    //FILEIO_R_CLOSE,      // REMEMBER: future asynch cmds will be "the predecessor + 2"
    FILEIO_INVALID_CMD
};

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

