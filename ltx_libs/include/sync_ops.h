/*******************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1986, LTX Corporation
 *
 *
 *  sync_ops.h -- Opcodes for the Sync panel port driver.
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  04-22-02    phud    Removed ALIGN_WORD from structs.
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  12-10-91    FLB     Added multiple inclusion protection.
 *                      Moved SYNC_CONNECT_T from sync_ports.h to here so that the
 *                          action packet structure would be documented here where
 *                          the opcode is defined.
 *                      Changed SYNC_CONNECT_T to define the fields used as WORD
 *                          rather than LWORD since they must be used as WORDs and
 *                          there is no need for the LWORD range.  The unused fields
 *                          were added to eliminate the need for recompiling code.
 *                          The value always fits in the lsw of the older struct.
 *                      Added SYNC_TRIG_T to define the structure of the TRIGGER
 *                          action packet.  Again an LWORD is being passed where a
 *                          WORD should be so and unused field has been added.
 *  10-08-90    FLB     Added definition of MAX_SYNC_STATES to support stored states.
 *  09-13-90    FLB     Moved definitions of MAX_TRIG and MAX_PORT from sync_ports.h to
 *                          here where they have been changed to MAX_SYNC_TRIGS
 *                          and MAX_SYNC_PORTS respectively so that they are now 
 *                          available to the compiler.
 *  23-Jan-90   ALEX    Changed value of TRIG_ON from 0 to 3 in order to avoid
 *                      errors in the Action packet length since the above value
 *                      was passed as an opcode rather than data as it should.
 *******************************************************************************
 */

#ifndef SYNC_OPS_H
#define SYNC_OPS_H

#include "include/ltx_std.h"

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/*******************************************************************************
 *  Define the opcodes (where TM_MAX_GLOBAL_OP = 63).
 *******************************************************************************
 */
#define SYNC_CLK_CONNECT            (TM_MAX_GLOBAL_OP + 1)
#define SYNC_EVT_CONNECT            (TM_MAX_GLOBAL_OP + 2)
#define SYNC_TRIG_CONNECT           (TM_MAX_GLOBAL_OP + 3)
#define SYNC_CLEAR                  (TM_MAX_GLOBAL_OP + 4)
#define SYNC_TRIGGER                (TM_MAX_GLOBAL_OP + 5)
#define MAX_SYNC_OP                 (TM_MAX_GLOBAL_OP + 5)


/*******************************************************************************
 *  Define the additional constants passed to the driver.
 *******************************************************************************
 */                                                                                              
#define TRIG_ON                     3
#define TRIG_OFF                    1
#define TRIG_PULSE                  2

/*******************************************************************************
 *  Define limits to driver and compiler
 *******************************************************************************
 */                                                                                              
#define MAX_SYNC_TRIGS              3
#define MAX_SYNC_PORTS              3
#define MAX_SYNC_STATES           200

/*******************************************************************************
 *  Define the structure of the action packets.
 *******************************************************************************
 */                                                                                              

typedef struct
    {        
    BITFIELD2(    /* Linux Endian issue */
    WORD    unused1 ,
    WORD    num  
    )
    BITFIELD2(    /* Linux Endian issue */
    WORD    unused2  ,
    WORD    port  
    )
    } SYNC_CONNECT_T ; /* used for CLK, EVT and TRIG CONNECT packets */



typedef struct
    {
    BITFIELD2(    /* Linux Endian issue */
    WORD    unused1 ,
    WORD    trig  
    )
    WORD    trig_type  ; /* on, off, pulse */
    } SYNC_TRIG_T ;


/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* SYNC_OPS_H */

