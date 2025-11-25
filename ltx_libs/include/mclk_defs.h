/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1998, LTX Corporation
 *
 * mclk_defs.h -- include file for basic Master Clock definitions.
 *
 * Revision History:
 *
 *	99-08-10	dlr		Changed MCLK_MIN_FREQ from 100mhz to 100khz, to support analog high speed project. 
 *						Per SPR LTXun05423.
 *  99-02-03    cheil   Added MCLK_NO_LIMIT_TEST
 *  99-01-15    cheil   Increased max. allowed frequency from
 *                      2.0GHz to 2.560GHz.
 *  98-04-28    cheil   Created.
 *
 */

#ifndef MCLK_DEFS_H
#define MCLK_DEFS_H


/* Definitions for master clock sources */

#define MCLK_SRC1                0x01
#define MCLK_SRC2                0x02
#define MCLK_ALL_SRCS            (MCLK_SRC1 | MCLK_SRC2)


/* Definitions for values specified in an action packet */

#define MCLK_NO_OPTIONS          0x00
#define MCLK_FREQ                0x01
#define MCLK_PERIOD              0x02
#define MCLK_PM_DIV              0x04
#define MCLK_AWS_DIV             0x08
#define MCLK_SRC2_DIV            0x10
#define MCLK_NO_LIMIT_TEST       0x20
#define MCLK_FORCE_CHANGE        0x80


/* Default values for master clock reset */

#define MCLK_DEFAULT_FREQ        0.0
#define MCLK_DEFAULT_TIMES_OVER  1
#define MCLK_DEFAULT_PM_DIV      10
#define MCLK_DEFAULT_AWS_DIV     1
#define MCLK_DEFAULT_SRC2_DIV    1

#define MCLK_DEFAULT_DP_PM_DIV   10

/* Valid ranges for user specified values */

#define MCLK_MAX_STATES          100
#define MCLK_MIN_FREQ            100.0E3
#define MCLK_MAX_FREQ           2560.0E6
#define MCLK_MIN_PM_DIV           10
#define MCLK_MAX_PM_DIV          250


/* Offset for the PM Clock Distribution Board */

#define PM_CLK_DIST_BASE_OFFSET  0x200

/* AWS divider register encodings */

#define AWS_DIVIDED_BY_1  0x8
#define AWS_DIVIDED_BY_2  0x9
#define AWS_DIVIDED_BY_4  0xA
#define AWS_DIVIDED_BY_8  0x4
#define AWS_DIVIDED_BY_16 0x5
#define AWS_DIVIDED_BY_32 0x6

/* SRC2 divider register encodings */

#define SRC2_DIVIDED_BY_1  0x0
#define SRC2_DIVIDED_BY_2  0x1
#define SRC2_DIVIDED_BY_3  0x4
#define SRC2_DIVIDED_BY_4  0x2
#define SRC2_DIVIDED_BY_5  0xC
#define SRC2_DIVIDED_BY_6  0x5
#define SRC2_DIVIDED_BY_8  0x9
#define SRC2_DIVIDED_BY_10 0xD
#define SRC2_DIVIDED_BY_12 0x6
#define SRC2_DIVIDED_BY_16 0xA
#define SRC2_DIVIDED_BY_20 0xE


#endif /* MCLK_DEFS_H */

