/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * evxio_types.h  --  header file enumerating valid client *_types
 * 
 *******************************************************************************
 */

#ifndef EVXIO_TYPES_H
#define EVXIO_TYPES_H
#ifndef EVX_STREAMS_HXX
#include "evxa/EVX_Streams.hxx" /* moved other enums to here for public viewing */
#endif
#define EV_MAX_DLOG_FUNC   10  /* user function array size */
/* taken from tr_typedefs.h - jrm*/   

// enumerated enVision source type
/* if you update this enum, look at 4gl_tools/operator/ot_output.cxx! */

enum IO_SOURCE {
    IO_UPDATE = 0,    // OT tells ghost_io to update its output map
    IO_FLUSH,         // Ghost tells ghost_io to flush some file descriptors
    IO_TMSTDOUT,      // Test Method stdout
    IO_TMSTDERR,      // Test Method stderr
    IO_SUM,           // Summary
    IO_WMAP,	      // WaferMap
    IO_CHAR,	      // Characterization
    IO_EXTVALIDATION,    // Extended Validation
    IO_HWT,           // Hardware Tool
    IO_DD,            // Default datalog
    IO_D0,            // User datalog function #0,always next to IO_DD,
                      // do not insert other name in between.
    IO_ARRAY_SIZE = IO_D0 + EV_MAX_DLOG_FUNC
};/* taken from exec_io.hxx - jrm*/




/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

