#if 0
$Header$

/******************************************************************
 *  Module:     rt_utility.c
 *  Author:     Yingdong Li
 *  	        Copyright 1996, Credence System, Inc.
 *  Purpose:    This file contains the runtime library for Kalos
 *              various utility and internal functions
 ******************************************************************/


$Log$
#endif


//#include <vxworks.h> //cko
#include <math.h>
#include <string.h>
//#include <tickLib.h> //cko
//#include <timers.h>  //cko
#include <stdarg.h>
//#include <stdioLib.h> //cko
#include <stdio.h>	    //cko
//#include <syslib.h>	 //cko
#include "rt_system.h"
#include "rt_i960.h"

unsigned int g_polling_timer_start;

#define SMART_CNTR_MAX    42.94967295e12

/************************************************************************
 *
 *                   KALOS CONVERSION TABLE
 *
 * set/get formal parameters are input in the following conventions:
 *    voltage:      uV
 *    current:      nA
 *    impedance:    Ohm
 *    time:         pS
 *    temperature:  C
 * 
 * one of the drawback of I960CA is the lack of the fp hardware, to work
 * around this, all in/out of runtime are using INT type, except the 
 * following:
 *    Timer (REAL in pS)
 *
 ************************************************************************/




STATUS
rt_timer_set_smart_timer(REAL the_pause) 
{
  UINT data;

  if (the_pause > SMART_CNTR_MAX) {
		printf("RT_ERROR > %s(): %s = %.10g is an invalid value (valid range 0 - %.10g)\n", 
			"rt_timer_set_smart_timer", "the_pause", the_pause, SMART_CNTR_MAX);
		return ERROR;
  }

  rt_conv_real_to_kalos(RT_CONV_TIMER, the_pause, &data);

  /* update the timer only when the residue count is less */ 
  K2write(IC0, R_IC_TIMER3, data);

  return OK;
}


STATUS
rt_timer_get_smart_timer(REAL *the_pause) 
{
  rt_conv_kalos_to_real(RT_CONV_TIMER, K2read(IC0, R_IC_TIMER3), the_pause);

  return OK;
}


STATUS
rt_timer_clear_smart_timer() 
{
  K2write(IC0, R_IC_TIMER3_RST, 0x0);

  return OK;
}

void
RtBusyError(const char* format, ...)
{
	char buf[512];
	unsigned len;
    va_list vl;

	// Format the message
	va_start(vl,format);
	len = vsprintf(buf,format,vl);
	ASSERT(len<sizeof(buf));
	va_end( vl );

	// Send to Cview
	printf("%s\n",buf);

	// Notify the user NOW.
	// 
	// Simulations are usually left unattended. Displaying
	// a MessageBox is unwise since nobody is watching. It
	// also halts execution and can cause the simulation to
	// time out and terminate.

	// cko not available in Linux
	//if (CfgGetSysInfo(CFG_KSIMACTIVE)==FALSE)
	//	KMessageBox(buf,"Busy Error",MB_OK);
	//if (CfgGetSysInfo(CFG_KSIMACTIVE)==FALSE)
        //		printf("Busy Error");
}

