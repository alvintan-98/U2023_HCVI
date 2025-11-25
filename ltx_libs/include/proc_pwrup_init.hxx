//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup_main.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef PROC_PWRUP_MAIN_HXX
#define PROC_PWRUP_MAIN_HXX

#include <setjmp.h>
#include "include/ltx_std.h"

extern jmp_buf pwrup_err_jmp_buf;

extern BOOL pwrup_init();
extern BOOL init_pci_vme_bridge();

//jump status
#define JMP_NONE                  0
#define JMP_PWRUP_UCONFIG_ERROR   2
#define JMP_PWRUP_HEAD_ERROR      3

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

