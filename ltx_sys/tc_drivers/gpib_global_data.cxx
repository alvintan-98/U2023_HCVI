/*
**
**  This source file is the property of LTX Corporation.
**
**           Copyright 1985, LTX Corporation
**
**  gpib_global_data.c -
**
**  Revision History :  (Most Recent First)
**  
**  06-28-94    bkd     Changed volatile to VOLATILE so that APOLLO compiler will
**                          stop its warnings about not supporting volatile keyword.
**  02-04-92    FLB     Added use of 'volatile' so that wait loops would work.
**  01-09-92    FLB     Changed from including "gpib_global_data.ph" to 
**                          "include/gpib_global_data.ph"
**  12-06-91    HCM     File Created (ANSI Task Force)
*/

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/gpib_global_data.ph"

/* Driver globals: (Taken from tc_drivers/gpib.c) */

     WORD                  *gp_ap   = { 0 } ;
     GPIB_DATA_SPACE       *gpib_ds = { 0 } ;
VOLATILE GPIB_REGS         *gp_regs = { 0 } ;
     DEV_ENT               *gp_dev  = { 0 } ;
     TEXT     *Gpib_Bin_Dat_Buf_Ptr = { 0 } ;
