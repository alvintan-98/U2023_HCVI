/*
 * sys_gpib.h --- Header file for system gpib driver.
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985, LTX Corporation
 *
 * Revision History:
 *  
 *  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
 *                          enable correct struct alignment on SUNs.
 *  12-11-91    FLB     Moved FPTR to sys_gpib.c because it can be private there.
 *                      Changed field read_data_ptr of struct SGP_STATUS_T from
 *                          LWORD to (LWORD *) because it is really a pointer to
 *                          be returned by the driver's 'read' routine.
 *  12-10-91    FLB     Obsoleted definition of MAX_STR_LEN and struct STRING since 
 *                          they must match those provided by intp.h
 *                      Added multiple inclusion protection.
 *  04-17-90    FLB     Deleted SGP_TOUT_FACTOR, which was (3.3e-6) assuming 3.3 mS
 *                          per loop, since it is not a constant due to
 *                          different processing speeds between 68020 vs 68030.
 *              ???     Original Code.
 */
#ifndef SGPIB_H
#define SGPIB_H

#include "include/ltx_std.h"
#include "include/intp.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/* Handshake bits.
 */
#define  NDAC               0x8000      /* 15: not data accepted */
#define  REN                0x4000      /* 14: remote enable */
#define  ATN                0x2000      /* 13: attention */
#define  EOI                0x1000      /* 12: end of input */
#define  IFC                0x0800      /* 11: interface clear */
#define  SRQ                0x0400      /* 10: service request */
#define  NRFD               0x0200      /*  9: not ready for data */
#define  DAV                0x0100      /*  8: data valid */

/* Multiline commands.
 */
#define  SDCL               0x04        /* Select device clear */
#define  GET                0x08        /* Group execute trigger */
#define  DCL                0x14        /* Device clear */
#define  UNL                0x3F        /* Unlisten */
#define  UNT                0x5F        /* Untalk */

/* Constants and masks.
 */
#define  DEVICE_ADDR        0x1f
#define  TALK               0x40
#define  LISTEN             0x20

#define  CLEAR_DATA         0xff00
#define  DATA               0x00ff
#define  DIS_INTS           0xfffd 
#define  CLEAR_BUS          0xffff


#define  SGP_MIN_TIME       (0.001)     /* 1 millisecond */
#define  SGP_MAX_TIME       (300.0)     /* 5 minutes */
#define  SGP_DEF_TOUT       (SGP_MIN_TIME)

/* String data buffer. */

typedef struct
    {
    LWORD   size ;      /* data size in bytes */
    STRING  str ;
    }  STR_BUF ;


/* Status. */

typedef struct
    {
    LWORD   size ;          
    FLOAT   timeout ;
    WORD    bus_status ;
    LWORD  *read_data_ptr ;
    BOOL    data_avail ;
    BOOL    interrupts ;
    }   SGP_STATUS_T ;


/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* SGPIB_H */

