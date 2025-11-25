#ifndef BOOT_IO_H

/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: boot_io.h -
		contains the memory definition of the boot I/O area

 ***************************************************************************/

#define BOOT_IO_H

#ifndef TPA_MEMORY_H
#endif

#ifndef SERVER_VECTOR_H
#include "server_vector.h"
#endif

#ifndef SUN_DVMA_H
 
typedef struct dvma_data {
        unsigned int VME_Mail_Ret;
        unsigned int TpaErrorFlag;
} dvma_data;
 
typedef struct dvma_addr_type {
        dvma_data       *dvma_ptr;              /* contain the base address of DVMA */
        dvma_data       *dvma_addr;             /* contain the physical address of DVMA */
} ev_dvma_addr_type;

#endif


typedef struct ev_boot_io_struct {
	unsigned int id_lock;
	TPA_server_vector vector;
	TPA_VSB_vector VSB;
	unsigned int ResponseFlag;	/* used to be sun dvma */
	dvma_data SunDVMA;	/* used to be sun dvma */
} ev_boot_io_struct;

#ifdef ENVISION_TC 
#define BOOT_IO_AREA(addr)	((ev_boot_io_struct *) ((unsigned int) (addr) + EV_BOOT_IO_START))

#define SET_IO_ID_LOCK(id_num, addr) { BOOT_IO_AREA((addr))->id_lock = (id_num); }
#define GET_IO_ID_LOCK(addr) BOOT_IO_AREA((addr))->id_lock

#else /* TPA stuff */

#ifdef TPA_BOOT_PROM	/* only in boot prom */

#define BOOT_IO_AREA	((ev_boot_io_struct *) EV_BOOT_IO_START)

#else /* TPA server */

extern ev_boot_io_struct *ev_boot_io_area;
#define BOOT_IO_AREA	((ev_boot_io_struct *) ev_boot_io_area)

#endif /* TPA server */

#define CLEAR_BOOT_IO_AREA() { \
	int _cnt = sizeof(ev_boot_io_struct);   \
	unsigned char *_ptr = (unsigned char *) (BOOT_IO_AREA); \
	for (; _cnt > 0; _cnt--) {  \
		*(_ptr++) = (unsigned char) 0; \
	} \
}

#define CLEAR_IO_ID_LOCK() { BOOT_IO_AREA->id_lock = 0; }

#endif /* TPA */


#endif	/* if defined BOOT_IO_H */

