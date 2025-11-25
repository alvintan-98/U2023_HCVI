#if !defined(TPA_STRUCT_H)
#define TPA_STRUCT_H

/******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	tester_struct.h - The run-time shared memory data structure on the
		TC which contains descriptions of and information about
		the tester hardware. This is intended to contain tester
		specific information.

	Created: Don Organ, July 26, 1993

	History: Minor modification to build under C++ 09/16/93 -Neela
	    10/05/93  vas  Added TesterHWConfig for actual tester hardware config data
	    11/12/93  vas  Added UserConfigBds[] for run-time config board data
	    05-19-94 -JNN- Added tester_struct function GetUserBdStatus.

 ******************************************************************************************************/

#if !defined(STATEMENT_ID)
#include <statement_id.h>
#endif
#include <limits.h>
#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif
#if !defined(BOOT_IO_H)
#include <boot_io.h>
#include "include/tpa_memory.h"
#endif
#if !defined(SHMEM_STRUCT_H)
#include <shmem_struct.h>
#endif
//#if !defined(USER_CONFIG_H)
//#include <user_config.h>
//#endif
//#if !defined(DYNAMIC_CONFIG_H)
//#include <dynamic_config.h>
//#endif
#if !defined(TPA_CHANGEFLAG_HXX)
#include <TPA_ChangeFlag.hxx>
#endif
//#if !defined(TESTER_CONFIG_H)
//#include <tester_config.h>
//#endif

#ifndef TPA_H
#include <tpa.h>
#endif



/******************************************************************************************************
			TPA struct.
 ******************************************************************************************************/
 /* This structure tells the TC information about a TPA. Since this contains pointers, it must
    reside in a program's process space (i.e. not in shared memory). */

struct tpa_struct {
    struct tpa_dpr_struct *tpa_dpr;    /* Beginning of the data area of the dual port ram (either
				          real or shared memory). This is the where the fifos, etc.
				          start. */
    void *tc_to_tpa_fifo; 		/* points to the fifos */
    void *tpa_to_tc_fifo;	
    void *tpa_error_fifo;
    void *tpa_inter_fifo;

    int physical_tpa_number;

    /* If there is a real TPA (ie - not simulated), the following fields will be valid */
    char *base_ptr;		       /* Beginning of TPA's dual port RAM (in this process's
				          virtual memory address space) */
    struct tpa_dpr_struct *hw_dpr;     /* Pointer to the Dual Port Ram area that contains the tpa
				          struct */
    char *vme_base_addr;	       /* VME address of the TPA (in VME address space) */

    short fd;			       /* TPA Device driver's file descriptor */


    /* If there is a simulated TPA (ie a Unix process), the following field will be valid */
    struct tpa_dpr_struct *shmem_dpr;  /* Pointer to the shared memory area to be used as the dual
				          port RAM, when using a TPA simulator (a Unix process that
				          acts like the TPA communicates via shared memory instead
				          of dual port RAM on the VME). */
    ev_boot_io_struct *boot_io_area;	/* points to the BOOTPROM I/O area */

    void *SunDVMA;			/* points to a structure that is the sun DVMA space */

    TPA_ChangeFlag *TPA_Dirty[1];	/* stores pointers to the TPA's Dirty Flags */

    struct ev_StatementIdData *StatementIdArea;
};

/******************************************************************************************************
			Extern definitions.
 ******************************************************************************************************/

extern struct tpa_struct tr_tpa[];     /* Indexed by the logical tpa number. */

#endif				       /* TPA_STRUCT_H */
