/* devio.h  - contains information for a netword device (ocs, pad) to
 *            attach to devif using dev_mbox
 */
/*
 *           Copyright 1986, LTX Corporation
 */            
             
/* the device type and head are included in the initial mailbox open
 * message
 */
#pragma once
#include "ltx_std.h"

typedef struct
    {
    COUNT   type;
    COUNT   head;
    } OPEN_MSG;

/* device types */

#define DEVTYPE_OCS     1 
#define DEVTYPE_PAD     2 
#define DEVTYPE_SHELL   3

