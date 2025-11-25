#ifndef SUN_DVMA_H

/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: sun_dvma.h -
                contains required to access SUN's DVMA space

 ***************************************************************************/

#define SUN_DVMA_H

#ifndef BOOT_IO_H
typedef struct dvma_data {
	unsigned int VME_Mail_Ret;
	unsigned int TpaErrorFlag;
} dvma_data;

typedef struct dvma_addr_type {
        dvma_data	*dvma_ptr;		/* contain the base address of DVMA */
        dvma_data	*dvma_addr;		/* contain the physical address of DVMA */
} ev_dvma_addr_type; 
#endif
 
 
#define DVMA_DRIVER "/dev/dvt0" /* device driver for the SUN DVMA space */

#define DVMA_MAX_SIZE   400     /* size of the DVMA buffer */
#define DVMA_ADDR_MASK	0xCF000000	/* the address of the DVMA space on VME bus*/

int ev_open_dvma (ev_dvma_addr_type *dvma_addr);
int ev_close_dvma (int vdriver);




#endif
