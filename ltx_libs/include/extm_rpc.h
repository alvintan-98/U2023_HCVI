//******************************************************************************
//* Copyright 2002, LTX Corporation, Westwood, MA
//*
//* Author  : Todor Petrov
//* extm_rpc: RPC interface for extm drivers. A driver routine that implements
//*           a function packet according to the Open Platform concept can be
//*           called remotely using the stuff below. 
//* 
//*           In order to enable RPC of a new extm function do the following.
//*           - add a function packet ID in the end of the EXTM_RPC_FP_ID 
//*           enum below;
//*           - add the new function packet's properties in the end of the 
//*           FPTable in ltx_drivers/tc_drivers/extm_rpc.c;
//*
//*  2003-06-10 duan  modified code to use direct call instead of RPC in PMOS.
//*                   The file extm_rpc.c in tc_drivers is kept and modified;
//*                   while extm_rpc.c in vx_drivers is obsoleted.
//*******************************************************************************
#ifndef EXTM_RPC
#define EXTM_RPC

#include "include/dsp_msg.h"

#define EXTM_PASS  0
#define EXTM_FAULT 1

// There can be several types of function packet routines depending on the
// number of pin/chan clauses they deal with:
typedef enum 
{
   FP_NOCHAN,                           // No pin/chan clause
   FP_1CHAN,                            // 1 pin/chan clause 
   FP_2CHAN                             // 2 pin/chan clauses
} EXTM_RPC_FP_CHAN_TYPE;


// We can declare a pointer to a function packet routine of any kind using 
// the following type:
typedef union /* no endian issue; also extm_rpc is probably not used in PMOS */
{
   int (*FUNC_NOCHAN) (void *fp);
   int (*FUNC_1CHAN)  (unsigned short * chan1, unsigned short cnt1,
                       void *fp);
   int (*FUNC_2CHAN)  (unsigned short * chan1, unsigned short cnt1,
                       unsigned short * chan2, unsigned short cnt2, 
                       void *fp);
} EXTM_RPC_FP_FUNC;


// The function packet routines could be distinguished also by the data 
// they return:
typedef enum 
{
   FP_NOREAD,                           // Hasn't read clauses
   FP_READ                              // Has read clauses
} EXTM_RPC_FP_READ_TYPE;


// Function packet identifiers are defined below so the remote side would not 
// need to deal with the actual function names. 
typedef enum 
{
   RESET_CTMU_3G_S,                     // Reset CTMU_3G, *_s prototype
   CONNECT_CTMU_3G_S,                   // Connect CTMU_3G direct inputs
   DISCONNECT_CTMU_3G_S,                // Disconnect CTMU_3G direct inputs
   SET_CTMU_3G_LEVELS_M,                // Set CTMU_3G levels, *_m prototype
   SET_CTMU_3G_MEASURE_M,               // Set CTMU_3G measure, *_m prototype
   SET_CTMU_3G_ADDITIONAL_RESULTS_S,    // Set CTMU_3G results, *_s prototype
   SET_CTMU_3G_BLOCK_ARM_M,             // Set CTMU_3G block arm, *_m prototype
   SET_CTMU_3G_START_ARM_M,             // Set CTMU_3G start arm, *_m prototype
   SET_CTMU_3G_STOP_ARM_M,              // Set CTMU_3G stop arm, *_m prototype
   SET_CTMU_3G_EXTERNAL_ARM_S,          // Set CTMU_3G ext. arm, *_m prototype
   ENABLE_CTMU_3G_S,                    // Enable CTMU_3G, *_s prototype
   WAIT_CTMU_3G_M,                      // Wait CTMU_3G, *_m prototype
   READ_CTMU_3G_S,                      // Read CTMU_3G, *_s prototype
   STORE_CTMU_3G_S,                     // Store CTMU_3G, *_s prototype
   LOAD_CTMU_3G_S,                      // Load CTMU_3G, *_s prototype
   SET_CTMU_3G_DCA_MEASURE_M,           // Set CTMU_3G dca measure, *_m prototype
   READ_CTMU_3G_DCA_S,                  // Read CTMU_3G dca *_S prototype
   RESET_GTO_M_VOID_S,                  // Reset GTOM
   CONNECT_GTO_M_C_S,                   // Connect/Disconnect PPMU/CPMU
   READ_GTO_M_RD_S                      // Read connect deleay needed boolean
} EXTM_RPC_FP_ID;


// The function packer routines' names and the function specifics are declared 
// in an array of the following structures. EXTM_RPC_FP_ID is used to index 
// that array. The array is defined in tc_drivers/extm_rpc.c
typedef struct
{
   int                    tm_id;        // This is the TM the fp is for
   EXTM_RPC_FP_CHAN_TYPE  ChanType;     // Pin/chan clause type
   EXTM_RPC_FP_READ_TYPE  ReadType;     // Read type
   const char            *FPFuncName;   // The name of the FP function
   EXTM_RPC_FP_FUNC       FPFunc;       // Pointer to the FP function
   const char            *GDFuncName;   // The name of the get_data function
   unsigned int *      (*GDFunc)();    // Pointer to the get_data function 
                                        // of the extm driver. Needed for
					// FP_READ functions.
} EXTM_RPC_FP;


// The following functions perform an RPC of an extm driver's fp routine.
// The functions's return values correspond to the values returned by the fp
// routine at the remote side.
int extm_rpc (EXTM_RPC_FP_ID fp_id, 
              void * fp);
int extm_rpc (EXTM_RPC_FP_ID fp_id, 
              unsigned short * chan1, unsigned short cnt1,
              void * fp);
int extm_rpc (EXTM_RPC_FP_ID fp_id, 
              unsigned short * chan1, unsigned short cnt1,
              unsigned short * chan2, unsigned short cnt2,
              void * fp);

// The following function returns a pointer to a block of data returned 
// by an RPC of an extm driver's read-type fp routine. This function can be 
// called multiple times to obtain a block for each read clause of the extm
// driver's syntax. There should be a value for each channel in the block.
// The function returns NULL if no more blocks are available. The aligned size of 
// each block can be optionally obtained through the <aligned_block_size> pointer.
//void * extm_rpc_data (unsigned *aligned_block_size = NULL);
unsigned int * extm_rpc_data (unsigned *aligned_block_size = NULL);

// The following function frees the data buffer associated with the last RPC
// call. That is done also automatically when a new RPC call is placed. However,
// if the RPC data is read the buffer is no longer needed and it can be freed
// with this function.
// void extm_rpc_free_data ();

#endif






