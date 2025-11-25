//******************************************************************************
//* Copyright 2002, LTX Corporation, Westwood, MA
//*
//* Author  : Todor Petrov
//* extm_rpc: RPC interface for extm drivers. A driver routine that implements
//*           a function packet according to the Open Platform concept can be
//*           called remotely using the stuff below. 
//*           This is the TC part of the code. The enVision part is in 
//*           ltx_drivers/vx_driver/extm_rpc.c
//*******************************************************************************

#include <dlfcn.h>
#include <stdlib.h>

#include "include/extm_rpc.h"
#include "include/tm_types.h"

// for the same EXTM, the get_data function name is the same
#define CTMU_3G_GET_DATA "ctmu_3g_get_data"
#define CTMU_3G_TM_ID TM_EXTM_12

// Here is the decription of the extm functions we need to call:
static EXTM_RPC_FP FPTable[] =
{
   {TM_EXTM_12, FP_NOCHAN, FP_NOREAD, "reset_ctmu_3g_void_s",    NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "connect_ctmu_3g_cn_s",    NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "disconnect_ctmu_3g_ds_s", NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_stl_m",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_stm_m",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_sta_s",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_stb_m",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_stt_m",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_stp_m",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_NOCHAN, FP_NOREAD, "set_ctmu_3g_ste_s",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "enable_ctmu_3g_en_s",     NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_READ,   "wait_ctmu_3g_wt_m",       NULL, "ctmu_3g_get_data", NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_READ,   "read_ctmu_3g_rd_s",       NULL, "ctmu_3g_get_data", NULL},
   {TM_EXTM_12, FP_NOCHAN, FP_NOREAD, "store_ctmu_3g_st_s",      NULL, "",                 NULL},
   {TM_EXTM_12, FP_NOCHAN, FP_NOREAD, "load_ctmu_3g_ld_s",       NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_NOREAD, "set_ctmu_3g_sdca_m",      NULL, "",                 NULL},
   {TM_EXTM_12, FP_1CHAN,  FP_READ,   "read_ctmu_3g_rdd_s",      NULL, "ctmu_3g_get_data", NULL},
   {TM_EXTM_24, FP_NOCHAN, FP_NOREAD, "reset_gto_m_void_s",      NULL, "",                 NULL},
   {TM_EXTM_24, FP_1CHAN,  FP_NOREAD, "connect_gto_m_c_s",       NULL, "",                 NULL},
   {TM_EXTM_24, FP_NOCHAN, FP_READ,   "read_gto_m_rd_s",         NULL, "gto_m_get_data",   NULL}
};     

// This is an array of handles for the extm libraries (extm_wrapper_engine.c).
extern void *handle[NUM_EXTM_DRIVERS];
static unsigned int * (*read_func_ptr)() = NULL;             // pointer to the <tm>_get_data function

static EXTM_RPC_FP_FUNC extm_rpc_fp_func_ptr (EXTM_RPC_FP_ID fp_id)
// Obtains a pointer to an extm driver function specified by fp_id.
// NULL is returned if such function could not be found.
// Also if it is a read fp a try is made to obtain a pointer to the 
// driver's get_data function.
{
    // Check if the function pointer has been obtained already:
    if (FPTable[fp_id].FPFunc.FUNC_NOCHAN)
        return FPTable[fp_id].FPFunc;

    // Check if we have a valid valid library handle:
    if (!handle[FPTable[fp_id].tm_id - EXTM_FIRST_TM])
        return FPTable[fp_id].FPFunc;

    // Look up for the fp function symbol:
    FPTable[fp_id].FPFunc.FUNC_NOCHAN = (int (*)(void*))
        dlsym (handle[FPTable[fp_id].tm_id - EXTM_FIRST_TM],
	       FPTable[fp_id].FPFuncName);
    return FPTable[fp_id].FPFunc;
}


// return read buffer for each clause by calling <tm>_get_data function

// return read buffer for each clause by calling <tm>_get_data function

unsigned int * extm_rpc_data(unsigned *aligned_block_size)
    {
    unsigned int *read_ptr;

    if (!read_func_ptr)
        {
        // Check if we have a valid library handle:
        if (!handle[CTMU_3G_TM_ID - EXTM_FIRST_TM])
            return NULL;

        if ( (read_func_ptr = (unsigned int * (*)())
              dlsym (handle[CTMU_3G_TM_ID - EXTM_FIRST_TM], CTMU_3G_GET_DATA)) == NULL)
            return NULL;
        }

    read_ptr = (*read_func_ptr)();  // format is length (long) + data
    if(aligned_block_size)
        *aligned_block_size = *read_ptr + ((*read_ptr & 7) ? 8-(*read_ptr & 7) : 0);
            // TMU needs alignment, the same as in the original code
    return read_ptr + 1;  // skip the length field
    }

// extm_rpc functions are called directly from EVe_CTMU.cxx
// no pin_chan version

int extm_rpc(EXTM_RPC_FP_ID fp_id, void * fp)
    {
    int                rpc_result = EXTM_FAULT; // RPC result
    EXTM_RPC_FP_FUNC   fp_func_ptr;             // pointer to the fp function

    // Obtain a function pointer:
    fp_func_ptr = extm_rpc_fp_func_ptr(fp_id);
    if (!fp_func_ptr.FUNC_NOCHAN) 
	return EXTM_FAULT;
    
    // Call the function:
    rpc_result = (*fp_func_ptr.FUNC_NOCHAN)(fp);
    
    return rpc_result;    
    }

// one pin_chan version

int extm_rpc(EXTM_RPC_FP_ID fp_id,
              unsigned short * chan1, unsigned short cnt1,
              void * fp)
    {
    int                rpc_result = EXTM_FAULT; // RPC result
    EXTM_RPC_FP_FUNC   fp_func_ptr;             // pointer to the fp function
    
    // Obtain a function pointer:
    fp_func_ptr = extm_rpc_fp_func_ptr(fp_id);
    if (!fp_func_ptr.FUNC_NOCHAN) 
	return EXTM_FAULT;
    
    // Call the function:
    rpc_result = (*fp_func_ptr.FUNC_1CHAN)(chan1, cnt1, fp);
    
    return rpc_result;    
    }

