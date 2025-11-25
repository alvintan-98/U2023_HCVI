//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// card_addr.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef CARD_ADDR_HXX
#define CARD_ADDR_HXX

#include "include/ltx_std.h"

#define     ENB_MASK   0xFF00               
#define     CLK_MASK   0x00FF               
#define     AVG_SIZE   10                   
#define     PH_EE_ADR  0x800006             
#define     CLR        0x0               
#define     DATA_RD    0x2                
#define     STB        0x4               
#define     CLK_EN     0x8
#define     W_ADD      0
#define     W_DATA     2
#define     DZERO_FIX  1.e-15

extern LCOUNT pVmeOffset;

#define     HF_SCM_HEAD1_ADDR     ( using_sim ? (WORD *) 0xC0DE1188 : (WORD *)(uintptr_t)( pVmeOffset + 0x00DE1188 ) )
#define     HF_SCM_HEAD1_IND      ( using_sim ? ((WORD *) 0xC0DE110E) : (WORD *)((uintptr_t) pVmeOffset + 0x00DE110E ) )
#define     CC_BASE_DVM           ( using_sim ? 0xc0c80000         : ( pVmeOffset + 0x00c80000))

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

