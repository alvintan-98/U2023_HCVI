
/*
**      This source file is the property of LTX Corporation.
**          Copyright 1986, LTX Corporation, Westwood, MA.
**
**  extm_wrapper_engine.c   ---  .
**
** Revision History:
**
**  03-08-04    dlr     SPR 83584 - Removed gen_fault calls from extm_new_init.
**                      They were not needed here, and were causing problems in PMOS builds
**                      setting intp_err. 
**
*/

#include  <stdio.h>
#include <dlfcn.h>
#include <sys/param.h>
#include  <fcntl.h>
#include  <new>

#include "include/tm_types.h"
#include "include/extm_wrapper_new.h"
#include "include/extm_useable_func.h"
#include "include/tc_pr.h"


#include "tc_step_bus.hxx"

#include "mtplib/mtp_client.hxx"

/* 109143 GDT support */
#define TCDRIVER_EXTM_FORCE_GDTMANAGER 1
#include <GDT_Instrument.hxx>
typedef EVD_GDTInstrument* gdt_func_ptr(); /* prototype for gdt extraction function */ 

#define LTX_static static
extern BOOL using_sim; //global flag

WRAPPER_PTRS * (*extm_new_wrapper_init)(WORD, char *, char *,WORD, OP_BUS *, EXTM_USEABLE_FUNC_PTRS *,STI_BUS *);
WRAPPER_PTRS *new_wrapper_ptr_array[ NUM_EXTM_DRIVERS ];

void *handle[NUM_EXTM_DRIVERS];

LWORD new_extm_null_data={0};

char lib_name[NUM_EXTM_DRIVERS][MAXPATHLEN];

STEP_BUS_CONTROL step_bus_control; 
STI sti_bus;

