#ifndef LTX_DRVR_MAIN_H 
#define LTX_DRVR_MAIN_H 

/*  ltxDrvrMain.h
 *
 *  include file for vxWorks based TMs
 *
 *		- defines drvrMain entry point, as well as vxWorks task
 *		  options for spawning VxWorks based TM tasks
 *
 *  Revision History:  
 *
 *	98-01-07    pk  created
 */

#define LTX_VX_TASK_OPTIONS	(VX_SUPERVISOR_MODE | VX_FP_TASK)
#define LTX_VX_STACK_SIZE	0x7000

#ifdef _LTX_CXX
extern "C" 
    {
#endif

        /* Place prototypes objects here */
#ifdef LTX_STD_H

#ifdef SIM
extern INT main(INT argc, TEXT **argv);
#else
extern VOID drvrMain(void);
#endif

#else	/* LTX_STD_H */
#ifdef SIM
extern;
#else
extern;
#endif


#endif	/* LTX_STD_H */

#ifdef _LTX_CXX
    }
#endif

#endif  /* LTX_DRVR_MAIN_H  */


