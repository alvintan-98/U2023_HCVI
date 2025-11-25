
#ifndef MSG_H
#define MSG_H

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: ghost_msgstruct.hxx 

	Created: long time ago by unknown person

	Purpose: Define data format for Ev_exec message queue. 

	Coding and Maintenance Information: Msgstruct is used by regular
       Ev_exec. Since October,1993, Foreman process is designed into
       Ev_exec. It is a remote Ev_exec communicating with external
       interface cpu or other communication channels. It does not
       use its shared memory, it gets all data through socket calls to
       any existing enVision session ev_central process. The structure
       exec_msg is designed to utilize BaseSharedObjectPtr data area for 3 intergers.
       It is not limited by Foreman process. Any Ev_exec message which
       does not need BaseSharedObjectPtr can be cast to this message.

	History:
       10/27/93 Revised by Ivy Chow for exec_msg

 ***************************************************************************/

#include <sys/ipc.h>
#include <sys/msg.h>
#include <tr_typedefs.h>
#include <array_typedefs.hxx>
#include <BaseSharedPrimitives.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

class msgstruct {
	public:
	struct msgbuf *address() { return (struct msgbuf *) this; };
        int msgsize() { return (sizeof(msgstruct) - sizeof(ev_action)); };
    	ev_action mtype;
    	BaseSharedObjectPtr data;
        int16 param1;
        int16 param2;
        int16 param3;
        int16 param4;
        int16 sender_id; 
        int16 command_id;
        int16 tcid; 
        int16 progno;
};

//moved exec_msg to <mtplib/evx_typedefs.hxx>, which is included by
//tr_typedefs.h - shah

// Use this structure to pass bin info from ghost to Foreman.
union evF_FormanBinInfo {
    int word;
    struct {
	BITFIELD12(
	    unsigned int Site1		: 8,
	    unsigned int spare1		: 4,
	    boolean Passed1		: 1,
	    boolean Retest1		: 1,
	    unsigned int FirstSite1	: 1,
	    unsigned int LastSite1	: 1,
	    unsigned int Site2		: 8,
	    unsigned int spare2		: 4,
	    boolean Passed2		: 1,
	    boolean Retest2		: 1,
	    unsigned int FirstSite2	: 1,
	    unsigned int LastSite2 	: 1
	)
    }SiteInfoStruct;
};

 
#define EV_EXEC_MSG_SIZE (sizeof(exec_msg) - sizeof(ev_action))    
#endif
