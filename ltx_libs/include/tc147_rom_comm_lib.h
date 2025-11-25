/***********************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 ***********************************************************************/
 
/*
 *  tc147_rom_comm_lib.h - function prototype for file ../tc_rom/tc147_rom_comm_lib.c
 */
 
/*
 *  prototype only in ANSI C
 */
 
extern DSP_MSG *get_msg (DSP_MSG *msg);
extern DSP_MSG *cond_get (DSP_MSG *msg);
extern VOID     send_msg (DSP_MSG *msg);
extern VOID     s_cmd (WORD cmd);
extern WORD     cmd_wait (VOID);
extern VOID     do_nothing (VOID);
 
