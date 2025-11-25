/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_diag_raw.cxx

    Created:  Todd Kemmerling, Date 4/7/92

    Purpose: RTTS routines that access raw address's and perform primitive
             hardware I/O. This file is for the express purpose of hardware
             debug.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    4/7/92 Creation

   ***************************************************************************** */


#include <stdio.h>
#include <tpa.h>
/* need to move this to hwp.h */
void evRegReadWriteTrace(unsigned int addr, unsigned int data, const char *Message);

extern uintptr_t ev_TPAT_Register_Pointer; // Hack need to be in tpa.h
extern uintptr_t ev_TLBD_Pointer; // Hack need to be in tpa.h
extern uintptr_t ev_TPAT_Memory_Pointer; // Hack need to be in tpa.h
extern uintptr_t ev_LBUS_Pointer; // Hack need to be in tpa.h (32 to 64 bit port)
extern uintptr_t ev_TC_Pointer; // Hack need to be in tpa.h
 


