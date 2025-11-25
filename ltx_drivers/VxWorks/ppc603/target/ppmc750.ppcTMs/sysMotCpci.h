/* sysMotCpci.h - Motorola CompactPCI Backpanel Devices and Board IDs */

/* Copyright 1999 Wind River Systems, Inc. */
/* Copyright 1999 Motorola, Inc., All Rights Reserved */

/*
modification history
--------------------
01b,01sep99,rhv  Added WRS copyright.
01a,25aug99,rhv  created.
*/

/*
This file contains:
 - The CompactPCI subsystem vendor and board IDs for Motorola CompactPCI boards
 - Motorola CompactPCI boards which participate in VxWorks shared memory.
 - Motorola CompactPCI boards which participate in VxWorks Backpanel networking
*/

#ifndef INCsysMotCpcih
#define INCsysMotCpcih

#ifdef __cplusplus
extern "C" {
#endif

/* CompactPCI subsystem vendor and board IDs for Motorola CompactPCI boards */

#define MOT_SUB_VNDR_ID_VAL     0x1057   /* Vendor = Motorola */
#define CPV3060_SUB_SYS_ID_VAL  0x4804   /* Subsystem = CPV3060 */
#define MCPN750_SUB_SYS_ID_VAL  0x4805   /* Subsystem = MCPN750 (Sitka) */
#define PPMC750_SUB_SYS_ID_VAL  0x480e   /* Subsystem = PPMC Carrier */


/* Motorola CompactPCI boards which participate in VxWorks shared memory. */

#define SYS_MOT_SM_ANCHOR_POLL_LIST \
    { PCI_ID_BR_DEC21554, \
     (MCPN750_SUB_SYS_ID_VAL << 16) | MOT_SUB_VNDR_ID_VAL },\
    { PCI_ID_BR_DEC21554, \
     (PPMC750_SUB_SYS_ID_VAL << 16) | MOT_SUB_VNDR_ID_VAL },\
    { PCI_ID_BR_DEC21554, \
     (CPV3060_SUB_SYS_ID_VAL << 16) | MOT_SUB_VNDR_ID_VAL },


/*
 * The following list is for the CompactPCI Host to use when connecting
 * interrupt handlers to support each DEC2155x device interrupting on the
 * CompactPCI backpanel when using shared memory.
 */

#define SYS_MOT_SM_DEVICE_LIST \
    { PCI_ID_BR_DEC21554, \
     (MCPN750_SUB_SYS_ID_VAL << 16) | MOT_SUB_VNDR_ID_VAL },\
    { PCI_ID_BR_DEC21554, \
     (PPMC750_SUB_SYS_ID_VAL << 16) | MOT_SUB_VNDR_ID_VAL },\
    { PCI_ID_BR_DEC21554, \
     (CPV3060_SUB_SYS_ID_VAL << 16) | MOT_SUB_VNDR_ID_VAL },

#ifdef __cplusplus
}
#endif

#endif	/* INCsysMotCpcih */
