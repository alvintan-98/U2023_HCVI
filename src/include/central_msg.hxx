
#ifndef CENTRAL_MSG_HXX
#define CENTRAL_MSG_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: central_msg.hxx

	Created: Ivy Chow, Sept. 13, 1993

	Purpose: This file defines the central process communication data 
		message structures.

	Example: 

	Performance: 

	Coding and Maintenance Information: 

	History:
          09-17-96  vas  Code cleanup (Purify) SPR LTXtrxxxx

 ***************************************************************************/

#include <limits.h>
#include <ev_enum.hxx>
#include <Multi_Int32.hxx>

// When ev_central_msg_type is EV_TESTPROG_AOA, the second parameter is
// defined as following:

enum EV_TESTPROG_AOA_RPC {
    GET_FILE_NAME,
    GET_PROG_NAME,
    GET_TEST_HEAD,
    GET_STATE,
    GET_CUR_SERIAL,
    GET_FIRST_SERIAL,
    GET_RESULT_SOFT_BIN,
    GET_RESULT_SOFT_BIN_NUM,
    GET_RESULT_HARD_BIN,
    GET_RESULT_HARD_BIN_NUM,
    GET_RESULT_SOFT_BIN_NAME,
    GET_RESULT,
    REGISTER_TP,
    UNREGISTER_TP,
    GET_EXTINTF,
    SET_WAFER_COORD,
    GET_WAFER_COORD,
    START_OF_WAFER,
    END_OF_WAFER,
    SET_CUR_SERIAL,
    GET_DEVICE,
    SET_DEVICE,
    GET_LOTID,
    SET_LOTID,
    SET_WAFERID,
    GET_WAFERID,
    OUTPUT_PARTIAL_SUMMARY,
    OUTPUT_FINAL_SUMMARY,
    CLEAR_PARTIAL_SUMMARY,
    CLEAR_FINAL_SUMMARY,
    DISABLE_DATALOG,
    DATALOG_FAIL_ONLY,
    DATALOG_ALL_ON,
    SET_SITES,
    GET_SITES,
    SET_ALL_WAFER_COORD,
    GET_SUBLOTID,     // LTXsj20779
    SET_SUBLOTID
};

enum EV_AOA_SITE_TYPE {
	AOA_SELECTED_SITES,
	AOA_LOADED_SITES,
	AOA_ENABLED_SITES
};


struct WAFER_COORDS {
    EV_TESTPROG_AOA_RPC event;
    int x_coord;
    int y_coord;
    short site;
    short flags;
};


// GET_RESULT_SOFT_BIN uses following record as rpc data
struct SOFT_BIN_REC {
    int s_bin;
    char bin_name[NAME_MAX];
    char des[NAME_MAX];
    int h_bin;
    int max_count;
    boolean overflow;
    int count;
    int final_count;
};

// GET_RESULT_HARD_BIN uses following record as rpc data
struct HARD_BIN_REC {
    int h_bin;
    evb_bin_type b_type;
    int max_count;
    boolean overflow;
    int count;
};

// GET_REST_RESULT uses following record as rpc data
struct TEST_RESULT {
    int s_bin;           // result soft bin number
    int h_bin;           // result hard bin number
    int serial;          // result device serial number
    boolean pass;        // result pass or fail, TRUE for pass, FALSE for fail
    boolean retest;      // TRUE for retest, FALSE for test
};

// START_REC shows the ports for communication
// When Foreman is up, it sends EV_START to all existing ev_centrals
// Foreman uses 2 ports and one message queue. Ev_central also sends EV_START
// to existing foreman, it only uses one port data - sync_port.
struct START_REC {
    signed int sync_port;
    signed int msgkey;
    signed int async_port;
};

struct EV_MsgHeader {
    ev_action command;
    int tcid;
    int progno;
    int size;
    int16 sender_id;
    int16 command_id;
};


#define EV_MAX_MSG_SIZE 16384    /* Max size of data for EV_CompoundMsg */

struct ALL_WAFER_COORDS {
   EV_TESTPROG_AOA_RPC event;
   ev_multi_int32 XCoords;
   ev_multi_int32 YCoords;
   ev_PackedSiteInfo Sites;
};
 
 
boolean EV_CentralCommand (ev_action command,char *data,int size,
                           int progNum = -1,int16 command_id = -1); 
#endif
