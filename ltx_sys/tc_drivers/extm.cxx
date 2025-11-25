/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 2001, LTX Corporation
 *
 *  extm.c   File for processing all EXTM TM's
 *
 *  Revision History :  (Most Recent First)
 *
 *  04-18-02  phu       Fixed a suspicous pointer cast to LWORD* in
 *                      extm_get_data().
 *  01-01-01  rjn       created
 *
 */
#include  <stdio.h>
#include <dlfcn.h>
#include <sys/param.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>



#include "include/tm_types.h"
#include "include/extm.h"
#include "extm_wrappers.h"
#include "include/tc_pr.h"

#include "mtplib/mtp_client.hxx"

/* 109143 GDT support */
#define TCDRIVER_EXTM_FORCE_GDTMANAGER 1
#include <GDT_Instrument.hxx>
typedef EVD_GDTInstrument* gdt_func_ptr(); /* prototype for gdt extraction function 109143 */

extern BOOL using_sim; //global flag
//#ifdef SUN_TCOS

//  #define LTX_static static /*static is defined in ltx_std.h as static and
//                                following files with something different.
//                                So gpib.c uses LTX_static*/
//  #undef static


// #else
#define LTX_static static /* Use ltx_std.h definition*/
//#endif

/* static FUNCTIONS */

LWORD extm_null_data={0};

#define EXTM_DEFAULT_BUFF_SIZE 100

/* Temporary Wrapper functions */
int (*ex_set_driver_debug_flag)(unsigned short);

/* For Step tech, one library supports all of their instruments and the
 * initialization function returns a different pointer to the apdisp function
 * based upon the tmid that is sent in the call to wrapper_init. We tried
 * to have a link in the /opt/extm/awg library to the extm_wrapper in
 * /opt/extm/ovi, but the system allocated two copies of the extm_wrapper in
 * memory. So, we duplicate the name and check to see if it is the same and if
 * so, use the same handle for both wrappers
 */

LTX_static char lib_name[NUM_EXTM_DRIVERS][MAXPATHLEN] = {'\0'};

LTX_static const char *libs[NUM_EXTM_DRIVERS]  ={LIB1_DIR,
                                                  LIB2_DIR,
                                                  LIB3_DIR,
                                                  LIB4_DIR,
                                                  LIB5_DIR,
                                                  LIB6_DIR,
                                                  LIB7_DIR,
                                                  LIB8_DIR,
                                                  LIB9_DIR,
                                                  LIB10_DIR,
                                                  LIB11_DIR,
                                                  LIB12_DIR,
                                                  LIB13_DIR,
                                                  LIB14_DIR,
                                                  LIB15_DIR,
                                                  LIB16_DIR,
                                                  LIB17_DIR,
                                                  LIB18_DIR,
                                                  LIB19_DIR,
                                                  LIB20_DIR,
                                                  LIB21_DIR};

WRAPPER_PTRS * (*extm_wrapper_init)(WORD, char *, char *, unsigned int *, WORD);
WRAPPER_PTRS *wrapper_ptr_array[10];
char ** wrapper_fault_text[10]={NULL};
LTX_static int first_pass =1;
LTX_static void *handle[NUM_EXTM_DRIVERS];


       

