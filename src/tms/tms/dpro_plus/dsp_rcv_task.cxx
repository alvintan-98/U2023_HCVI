/*
**  dsp_rcv_task.cxx
**
**  Copyright 8/2001   LTX Corp
**
**  Created by Bryon Daly
**
*/

#if defined(VXWORKS)
#include <vxLib.h>
#include <vxWorks.h>
#include <taskLib.h>
#include <tickLib.h>

#include <kernelLib.h>
#include <excLib.h>
#include "timers.h"
#include "msgQLib.h"
#include "mqueue.h"
#include <esf.h>
#include <regs.h>
#include "VxWorks/ppc603/target/mcp750.dpro/evClk.hxx"
#endif /* VXWORKS */

#include <stdio.h>
#include <string.h>
//#include <evAMCC.hxx>
//#include <evClk.hxx>
//#include <usrConfig.h>
//#include <loadLib.h>
//#include <stdlib.h>
//#include <string.h>
//#include <ctype.h>
//#include <time.h>
#include <errno.h>
#include <math.h>
//#include <sys/types.h>
#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMSContext.hxx>
#include "DPROGlue.hxx"
#include "DPRO_lite.hxx"
#include "DPROPattern.hxx"
#include <tms/dsp_supp_compiler.h>
#include <tms/dpro_compiler.h>
#include "dsp_rcv_capture.hxx"
#include "dsp_rcv_task.hxx"

#ifdef VXWORKS
MSG_Q_ID msgToExecCalcQID = NULL;
#endif /* VXWORKS */

//int debug_calc_timing = 0;

int executeCalcTaskID = 0;


/*-h- int calc_task()
**
**
*/
int calc_task()
    {
#ifdef VXWORKS
    CALC_QUEUE_REQ *pReq;
    //double start_time, end_time;

    /* Disabling floating-point exception processing for this thread */
    vxMsrSet (vxMsrGet() & ~( _PPC_MSR_FE1 | _PPC_MSR_FE0));
    vxFpscrSet (0);

    /* flush message queue */
    while (msgQNumMsgs(msgToExecCalcQID) > 0)
        {
        msgQReceive(msgToExecCalcQID, (char *)(&pReq), sizeof(CALC_QUEUE_REQ), NO_WAIT);
        }

    /* go into a forever loop and wait for a message */
    for (;;)
        {
        /* this task will block until a msg is available */
        if (msgQReceive(msgToExecCalcQID, (char *)(&pReq), sizeof(CALC_QUEUE_REQ *),
                        WAIT_FOREVER) == ERROR)
            {
            printf("calc_task: msgQReceive error\n");
            }
        else
            {
            DBG_TASK(printf("**** calc_task: Executing calc '%s' ****\n", pReq->pCalc->name));

            //if (debug_calc_timing)
            //    {
            //    printf(">>> calc '%s':", pReq->pCalc->name);
            //    start_time = evGetClk();
            //    }

            ExecCalcObj(pReq->pCalc);

            //if (debug_calc_timing)
            //    {
            //    end_time = evGetClk();
            //    printf("%7.4f secs\n", (end_time-start_time));
            //    }

            // mark calc as completed
            pReq->pCalc->inProgress = FALSE;
            pReq->pCalc->complete = TRUE;

            DBG_TASK(printf("**** calc_task: calc '%s' done ****\n", pReq->pCalc->name));

            // free up req struct
            free(pReq);

            //if (msgWaitRunningQID)
            //    {
            //    if (ERROR == msgQSend (msgWaitRunningQID, NULL, 0, NO_WAIT, MSG_PRI_NORMAL))
            //        {
            //        printf ("execute_calc: msgQSend error\n");
            //        }
            //    }
            }
        }
#else  /** VXWORKS **/
    return FALSE;
#endif /** VXWORKS **/
    }


/*-h- EXPORT INT InitExecuteCalcTask(WORD headnum)
**
**  create POSIX message queue used b/w collect_data and execute_calc
**  spawn the execute_calc task
**
*/
//EXPORT INT InitExecuteCalcTask(WORD headnum)
EXPORT INT InitExecuteCalcTask()
    {
    int taskID = -1;
#if defined(TMS) && !defined(TMS_SIM)
    char taskname[20] = "tExecCalc";

    //printf("entering InitExecuteCalcTask\n");

    msgToExecCalcQID = msgQCreate(MAX_MSGS, sizeof(CALC_QUEUE_REQ *), MSG_Q_PRIORITY);
    if (msgToExecCalcQID  == NULL)
        {
        printf("\t\tERROR:msgQCreate in InitExecuteCalcTask!! \n");
        return -1;
        }
      
    /*
    ** spawn a task to handle calc execution
    */
#ifdef DEBUG_TASK_MSG
    printf("### spawning %s Task ... \n", taskname);
#endif /** DEBUG_TASK_MSG **/
    taskID = taskSpawn(taskname, 60, VX_FP_TASK, 16384, (FUNCPTR)calc_task,
                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

#endif /* defined(TMS) && !defined(TMS_SIM) */

    return taskID;
    }

