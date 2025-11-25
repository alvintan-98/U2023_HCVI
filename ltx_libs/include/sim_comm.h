/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/* sim_comm.h
 *
 * evtc_comm functions.
 * Despite the header name, this file contains prototypes defined in evtc_comm.c
 *
 * Revision History:
 *
 * 98-02-01 ctucker Created
 *
 */
#include "sock_ipc.hxx"

    extern const char **signal_names;
//extern DSP_HDR *cond_get(DSP_HDR *msg);
    extern VOID send_msg(DSP_MSG *msg);
    extern BOOL init_comm(VOID);
    extern VOID do_suicide(DSP_MSG *cmd);
    extern VOID sim_tm_suicide(VOID);
    extern VOID load_sim_eeprom ( VOID );
    extern COUNT ev_ebus_connect(int);
    extern INT tm_ebus_connect(INT ebus_conn_fd);
    extern INT Is_sim_already_running(TEXT *pname, TEXT *tname);
    extern VOID error_exit (VOID);


