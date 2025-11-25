/*  saps.h  - header file containing the variable data flags needed for
 *            send ap (sap) instruction and TM readback
 */

/*
 *  This header file is the property of LTX Corporation.
 *
 *             Copyright 1985, LTX Corporation
 */ 

#ifndef SAPS_H
#define SAPS_H

#include "include/ltx_std.h"

#define VD_BY_VALUE          0x8000
#define VD_TYPE              0x000F
#define VD_ARRAY             0x0001
#define VD_LIST              0x0002
#define VD_SET               0x0003
#define VD_STRING            0x0004
#define VD_PATTERN           0x0005
#define VD_SEND_BLOCK        0x0006

/* Base size indicators  for both VD and RDD flag words*/
#define VD_BASE_MASK         0x0F00
#define VD_SWAP_NONE         0x0000
#define VD_SWAP_8            0x0100
#define VD_SWAP_16           VD_SWAP_NONE
#define VD_SWAP_32           0x0200
#define VD_SWAP_64           0x0300

inline WORD size_to_swap_type(int size)
    {
    switch (size)
        {
        case 1:  return VD_SWAP_8;
        case 2:  return VD_SWAP_16;
        case 4:  return VD_SWAP_32;
        case 8:  return VD_SWAP_64;
        default: return VD_SWAP_NONE;
        }
    }

/*************************************************************
 *   Values for opcode field in RD Action Packet
 *   
 *   RD_TYPE              
 *   RD_SINGLE_VAL        
 *   RD_PACKED_ARRAY - Reads an array of continuous data back in
 *       one call.
 *   RD_SPARSE_ARRAY      
 *   RD_LIST              
 *   RD_SET               
 *   RD_STRING            
 *   RD_PATTERN           
 *   RD_RCV_BLOCK         
 *   RD_BOOLEAN           
 *   NEW_RD_SPARSE_ARRAY  
 *   RD_2D_PACKED_ARRAY - Reads back a 2-dimensional array into
 *       dimensioned Cadence space.  This is only supported for
 *       single TM's because otherwise we lose control over the
 *       order the data is returned in ( chans <:3, 7, 4:> would
 *       be returned in order 3, 4, 7, which would be a problem).
 */
#define RD_TYPE                 0x001F
#define RD_SINGLE_VAL           0x0001
#define RD_PACKED_ARRAY         0x0002
#define RD_SPARSE_ARRAY         0x0003
#define RD_LIST                 0x0004
#define RD_SET                  0x0005
#define RD_STRING               0x0006    
#define RD_PATTERN              0x0007
#define RD_RCV_BLOCK            0x0008 
#define RD_BOOLEAN              0x0009
#define NEW_RD_SPARSE_ARRAY     0x000A
#define RD_N_DIM_PACKED_ARRAY   0x000B
#define RD_EXTM_SPARSE_ARRAY    0x000C
#define RD_HTML_STATUS          0x000D



#endif /* ifndef SAPS_H */
