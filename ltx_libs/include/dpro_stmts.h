/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Yufeng Xiong
 * dpro_stmts.h  --  
 *
 * This file defines some common data to be used by both dpro_stmts.c and dpro_bifs.c
 *******************************************************************************
 */

#ifndef DPRO_STMTS_H
#define DPRO_STMTS_H

/*pass options */
#define O_NONE        0x0     /*no option*/
#define O_TIMEOUT     0x1     /*set timeout*/
#define O_STATUS      0x2     /*set status*/
#define O_SAMPLES     0x4     /*samples selected*/
#define O_WORDSIZE    0x8     /*word size selected*/
#define O_ORIEN       0x10    /*orientation selected*/
#define O_DCALC       0x20    /*calc selected*/
#define O_MEAS_MODE   0x40    /*measure mode - std or dvm/mux*/

/*orientation*/
#define O_MSB         0      /*MSB first*/
#define O_LSB         1      /*LSB first*/

/*set types*/
#define S_CAPTURE     0      /*set capture parm */
#define S_HISTOGRAM   1      /*set histogram parm */
#define S_VARIABLE    2      /*set variable parm */

/*wait types */
#define W_CAPTURE     0      /*wait for capture */
#define W_CALC        1      /*wait for calc    */

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

