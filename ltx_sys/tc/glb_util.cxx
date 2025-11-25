/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA
 *                 
 *  Glb_ops.c - source for the global opcodes for
 *
 *              WOC         alarm window open and close
 *              WO          alarm window open only
 *
 *  Revision History:
 *
 *  12-04-02    son     Alignment project: removed TCOS-related codes
 *  11-15-91    HCM     ANSI Conversion  
 *  10-19-90    AMM     Made ANSI conformant by adding global IMPORTs
 *  06-07-89    FLB     Added includes of files head_util.h and tm_types.h
 *                          since they are now needed by rrt.h.
 *  08-01-88    Sumi    Changed IMPORT res_tab [] to *res_tab.

 *  12/20/2004  Yufeng  Renamed from glb_ops.c, not tc ops related, general tc hardware utility
 *                      (has special compile rule, can not be optimizaed, see makefile)
 */

#include <sys/types.h>



