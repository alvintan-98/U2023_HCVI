/*
**  dsp_rcv_task.hxx
**
**  Copyright 8/2001   LTX Corp
**
**  Created by Bryon Daly
**
*/
#ifndef DSPRCVTASK_HXX
#define DSPRCVTASK_HXX

#if defined(VXWORKS)
#include <vxLib.h>
#include <vxWorks.h>
#include <taskLib.h>

#include <kernelLib.h>
#include <excLib.h>
#include "timers.h"
#include "msgQLib.h"
#include "mqueue.h"
#include <esf.h>
#include <regs.h>
#endif /* VXWORKS */


#ifdef VXWORKS
extern  MSG_Q_ID   msgToExecCalcQID;
#endif /* VXWORKS */

extern int executeCalcTaskID;


typedef struct calc_queue_req_struct {
    PtrCalcObj pCalc;    // ptr to calc obj to execute
    } CALC_QUEUE_REQ;


#if defined(TMS) && !defined(TMS_SIM)


#define    MAX_MSGS           (128)

#endif /*  defined(TMS) && !defined(TMS_SIM) */


//#define DEBUG_TASK_MSG

#ifdef DEBUG_TASK_MSG
#define DBG_TASK(x)  x
#else  /* DEBUG_TASK_MSG */
#define DBG_TASK(x)  /* (x) */
#endif /* DEBUG_TASK_MSG */



//EXPORT INT InitExecuteCalcTask(WORD headnum);
EXPORT INT InitExecuteCalcTask();

#endif /* DSPRCVTASK_HXX */
