#ifndef UTILITY_MACRO_H
#define UTILITY_MACRO_H

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.      

    -----------------------------------
    | include file:  utility_macros.h |
    -----------------------------------

    Created:  Mark Deome,  Sept. 5, 1989   RTTS (run-time tester support) 

    Purpose:  To supply in-line macros for RTTS statements in the utility directory

    History:

   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* global defines */

#define TR_SECURITY_CODE 0xE065FEDC

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* in-line macros */

#define CHECK_SECURITY(reg_name,code)		/* check for protected register and test security code */\
  (reg_info[reg_name].secure_reg == 0 ? 1 : (code == TR_SECURITY_CODE ? 1 : 0))


#endif
