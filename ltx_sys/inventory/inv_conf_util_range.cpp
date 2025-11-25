/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_util_range.c : Functions for managing integer ranges.
 *
 * Revision History:
 * 96-10-21  tbuswell  Fixed to work with g++
 * 96-10-16  tbuswell  Created.
 *
 */
#include <stdlib.h>
#include <stdio.h>

#include "inv_conf_util_range.h"

/*-h- RANGE *range_new(WORD b, WORD e) 
 * 
 *       b - The new begin value
 *       e - The new end value
 *
 * This routine creates an instance of the RANGE structure using
 * the provided values.
 */
RANGE *range_new(WORD b, WORD e)
    {
    RANGE *ret = (RANGE *) malloc( sizeof( RANGE ) );

    if( ret == (RANGE *) NULL )
        {
        exit(1);
        return ret;
        }
    else
        {
        ret->begin = b;
        ret->end = e;
        return ret;
        }
    }
