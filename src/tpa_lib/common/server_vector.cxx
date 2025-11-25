
/*
  History:
    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584) **
    07-11-97  vas  Fixed reg_info[].write/read that slipped through (SPR LTXtr11584) **
*/

#if defined(PHASE_EXEC_LIB) ||  defined(PHASE_TPA_SIM) ||  defined(PHASE_TPA)
#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#endif 

#if defined(PHASE_TPA)
#else 

	
void
ev_tpa_resume(int tpa_num)
{
}
	

#endif /* !PHASE_EXEC_LIB */

