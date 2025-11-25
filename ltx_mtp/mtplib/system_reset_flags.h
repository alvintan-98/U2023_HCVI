/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Mike Carney
 * system_reset_flags.h  --  
 * 
 *******************************************************************************
 */

#ifndef SYSTEM_RESET_FLAGS_H
#define SYSTEM_RESET_FLAGS_H


enum  ev_RTLS_sys_resources {			/* system reset enumeration */
  ANALOG_SS = 	0x1,
  TESTHEAD_SS =	0x2,
  TIMING_SS = 	0x4,
  CPM_MEM = 	0x8,
  DPM_MEM = 	0x10,
  WCM_MEM = 	0x20,
  WFDG_SS = 	0x40,
  WTM_MEM =     0x80,
  RESET_NORM = 	(ANALOG_SS|TESTHEAD_SS|TIMING_SS|WFDG_SS),
  RESET_ALL = 	(RESET_NORM|CPM_MEM|DPM_MEM|WTM_MEM),
  UNMASK_INT =  0x100,
  LOAD_SPAN = 0x200,
  INIT_HW = 0x8000,
  PWR_INIT = 0x10000,
  RESET_PWT = 0x20000,
  INIT_FLMY_DPRO=0x400,
  DCV_SS = 0x1000,
  RESET_DCV = 0x100e
};


//extern void evx_digital_system_reset(int test_head, unsigned long reset_flags);

/* argument is bit or'ing of above enum */

/*
 * Local Variables:
 * c-file-style: "envision"
 * End:
 *
 */
#endif

