
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <tpa.h>
#include <sys/ioctl.h>
#ifndef LINUX
#include <sys/ioccom.h>
#endif

extern int ev_usleep_to_nanosleep (int usecs); // found in RT_Timer.cxx


/*************************************************************************************/
/* Device drivers related to the TPA CPU should only be referenced here and in their */
/* control files. This reduces changes due to changes to the TPA hardware            */
/*************************************************************************************/

static int	drivers_init = 0;
static int	drivers_openned[PHYSICAL_MAX_TPA];
static int 	tpa_driver[PHYSICAL_MAX_TPA];
static int 	mvm_driver[PHYSICAL_MAX_TPA];	/* MVM166's control registers */
	/* record the error numbers of the various driver operations */
static int 	tpa_errno[PHYSICAL_MAX_TPA];
static int	dvma_errno[PHYSICAL_MAX_TPA];
static int 	mvm_errno[PHYSICAL_MAX_TPA];

static int32			*tpa_addr[PHYSICAL_MAX_TPA];
static ev_dvma_addr_type	dvma_addr[PHYSICAL_MAX_TPA];

#define PROM_IO_LOCK_TRIES	10
		
void
SetTpaErrorFlag(void *ptr, int Value)
{
	if (ptr != NULL) {
		((dvma_data *) ptr)->TpaErrorFlag = Value;
	}
}


boolean
CheckTpaErrorFlag(int tpa_num)
{
	TR_DEBUG1(SIGNAL_SLEEP, BIT_3, 0, "CheckTpaErrorFlag(%d)", tpa_num);
	boolean Ret = FALSE;
	static int tpa_numbers[PHYSICAL_MAX_TPA+1];
	static int tpa_num_initialized = 0;


	if (tpa_num == -1) { /* global, then check all tpa */
		if (tpa_num_initialized == 0) {
			int Map = tr_sp->s_tpa;
			int cnt = 0;
			for(cnt = 0; Map && cnt < PHYSICAL_MAX_TPA; Map = Map >> 1) {
				if (Map & 1) { /* used */
					tpa_numbers[cnt] = 1;
				} else tpa_numbers[cnt] = 0;
				cnt++;
			}
			tpa_numbers[cnt] = -1;
			tpa_num_initialized = 1;
		} 
		for (int cnt = 0; tpa_numbers[cnt] != -1; cnt++) {
			if (tpa_numbers[cnt] == 1) {
				if (tr_tpa[cnt].SunDVMA == NULL)  {	/* not attached */
					TR_DEBUG1(SIGNAL_SLEEP, BIT_3, 0, "CheckTpaErrorFlag(%d) Not attached!", cnt);
					return(FALSE); /* so cannot detect errors */
				} else if (((dvma_data *) tr_tpa[cnt].SunDVMA)->TpaErrorFlag) {
					Ret = TRUE;
				}
			}
		}
	} else if (tr_tpa[tpa_num].SunDVMA == NULL)  {	/* not attached */
		TR_DEBUG1(SIGNAL_SLEEP, BIT_3, 0, "CheckTpaErrorFlag(%d) Not attached!", tpa_num);
		return(FALSE); /* so cannot detect errors */
	} else if (((dvma_data *) tr_tpa[tpa_num].SunDVMA)->TpaErrorFlag) {
		Ret = TRUE;
	}

	TR_DEBUG2(SIGNAL_SLEEP, BIT_3, 0, "CheckTpaErrorFlag(%d) Returning %s", 
		tpa_num, (Ret ? "TRUE" : "FALSE") );

	return(Ret);
}
	

