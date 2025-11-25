#ifndef EV_INTR_COMM_HXX
#define EV_INTR_COMM_HXX
/*************************************************************************
    Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

    Module: ev_intr_comm.hxx

    Create: Ivy Chow, August 12, 1994

 **************************************************************************/
#include "ev_intr_comm.hxx"
#include "ev_enum.hxx"

#define HOST_MAX 64

enum EV_INTRCOMMAND {
    EV_INTR_HW_INTERRUPT,
    EV_INTR_SW_INTERRUPT,
    EV_INTR_REGISTER,
    EV_INTR_UNREGISTER,
    EV_INTR_CLIENT_CREATE,
    EV_INTR_CLIENT_EXIT,
    EV_INTR_UPDATE,
    EV_BLOCK_INTR_LINE,
    EV_UNBLOCK_INTR_LINE
};

struct EV_IntrData {
    EV_INTRCOMMAND command;
    int data_size;
};

struct SendIntrLineRec {
    int fid;
    EV_PROTO proto;
    int port;
    EV_INTERRUPT_TYPE type;
    EV_INTERRUPT_MODE mode;
    int head;
    int hwid;
    EV_PROTO source_type;
    int source_port;
    char host[HOST_MAX];
};
 
#endif
