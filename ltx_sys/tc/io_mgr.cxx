/*
 *  This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */

/*
 *  io_mgr.c  --  I/O system routines.
 */

/*
 *
 *  Revision History:   
 *
 *  04-05-02    phud    Fixed LTX2_VALUE * pointer conversions.
 *  09/03/99    yam     fix spr #5441 in io_fprintf() by preventing memcpy from executiing,
 *                      if passing INV_SET data is NULL.
 *  08/27/92    pk      fix spr #2935 in io_close() by redeclaring argument lu as the
 *                          32 bit signed integer passed by CADENCE through fio_close()
 *  12-09-91    FLB     Changed routines io_read and io_write to accept an
 *                          (IO_DESC_REC *) in place of their first argument because 
 *                          they must be able to be passed as IO_FCT_PTR.
 *  11-19-91    FLB     Moved array dev_stdout to dev_io_drvr.c which is the only place
 *                          it is actually used.
 *  09-23-91    FLB     Converted code to be ANSI compliant.
 *  12-06-89    ALB     Added include/fiofct.h, io.h, dlogfct.h
 *  08-17-89    FLB     Changed tc_state to tp_state since a tc_state.h already exists 
 *                          in INTEG.
 *  07-26-89    FLB     Changed routine io_write to obtain std_hdr_on from the tc_state
 *                          since that is where it is now stored.
 *  06-23-89    FLB     Added include of file head_util.h since it is now required
 *                          by dsp_msg.h.
 *                      Changed from including <ltx_std.h> to including "include/ltx_std.h"
 *                          to ensure that the file under configuration control is used.
 *  03-02-89    FLB     Altered routine io_write to honor the new global
 *                          std_hdr_on.
 *  10-26-88    ALEX    :   io_get_obj              INTRODUCED
 *                       It receives the filevar and returns the file id #
 *                       recorded in the "io table". Used in DLOG_SUMMARY.
 *                       First instance of DLOG use of io_mgr.
 */

#include <stdio.h>
#include <stdarg.h>
#include "unistd.h"
#include "stdlib.h"
#include "pthread.h"


