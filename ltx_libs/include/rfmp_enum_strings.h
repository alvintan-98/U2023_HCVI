/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_enum_strings.h  --  Strings that go with rfmp enumerated variables
 * 
 *******************************************************************************
 *
 * 00-08-04    dlr    Created from rfp_enum_strings.h
 *
 */

#ifndef RFMP_ENUM_STRINGS_H
#define RFMP_ENUM_STRINGS_H

#include "include/rfmp.h"


/* NOTE: If these change, the "%-X.Xs" format strings will have to change to match */
#define PORT_NUM_COLUMNS       10
#define MEAS_NUM_COLUMNS       13
#define SRC_NUM_COLUMNS        26
#define MUX_NUM_COLUMNS        8

/* NOTE: If these change, the "%-X.Xs" format strings will have to change to match */
#define PORT_CHARS_PER_COLUMN   9
#define MEAS_CHARS_PER_COLUMN   9
#define SRC_CHARS_PER_COLUMN    6
#define MUX_CHARS_PER_COLUMN    16

#define MUX_PRINT_FORMAT_STR  "%-16.16s %-16.16s %-16.16s %-16.16s %-16.16s %-16.16s %-16.16s %-16.16s"

#define RFMP_REQUIRED_BUFLEN(col,numcol)   ((col*numcol)+1)

#ifdef _LTX_CXX
extern "C"
    {
#endif
    


#ifdef _LTX_CXX
    }
#endif

#endif

