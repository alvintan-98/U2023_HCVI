/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * gpib_addr_list.h  --  defines the gpib addresses of all instruments on the
 *                       system gpib bus, and then some...
 * 
 *******************************************************************************
 */

#ifndef GPIB_ADDR_LIST_H
#define GPIB_ADDR_LIST_H

/*#define _GPIB_ADR  1
 *#define _GPIB_ADR  2
 *#define _GPIB_ADR  3
 */

#define RE122_GPIB_ADR         4
#define CTMU_GPIB_ADR          5
#define HP_QUAD_PWR_GPIB_ADR   5   /* HP6624A */
#define RF_GEN_1_GPIB_ADR      6
#define RF_GEN_2_GPIB_ADR      7

/*#define _GPIB_ADR  8
 */

#define URV5_GPIB_ADR          9


#define ACMUX_GPIB_ADR         10
#define RF_LOC_OSC_1_GPIB_ADR  10
#define RF_LOC_OSC_2_GPIB_ADR  11
#define AWS_HD1_GPIB_ADR       12
#define AWS_HD2_GPIB_ADR       13

/*#define _GPIB_ADR  14
 *#define _GPIB_ADR  15
 */

#define PTS_D_310_GPIB_ADR     16
#define KEITHLY_1_GPIB_ADR     16
#define KEITHLY_2_GPIB_ADR     17

#define AGILENT_GPIB_ADR       19

/*#define _GPIB_ADR  18
 *#define _GPIB_ADR  20
 *#define _GPIB_ADR  21
 */

#define HP_DVM_GPIB_ADR        22  /* HP3457A or HP3458A */

/****************************************************************************/
/*
 *  The following list of standard gpib addresses are for other instruments
 *  not on the system gpib bus, they are included here for completeness.
 *
 */

/*  User gpib */
#define PRB_HD1_GPIB_ADR       1  /* It is customary for prober/handler(s) to be */
#define PRB_HD2_GPIB_ADR       2  /* assigned their associated head as address */
#define DIG_SCP_GPIB_ADR       7  /* Used for Timing Verification with Fusion digital */

/* PHIF gpib */
#define UHIB_1_GPIB_ADR        5
#define UHIB_2_GPIB_ADR        6

/* Dedicated (RF) TM gpib */
#define TM_RF_GEN1_GPIB_ADR    6
#define TM_RF_GEN2_GPIB_ADR    7
#define TM_RF_LO_GEN_GPIB_ADR  10
#define TM_RF_AUX_GEN_GPIB_ADR 11

#define MAX_GPIB_SLOTS         (31)
/*#define _GPIB_ADR*/


/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

