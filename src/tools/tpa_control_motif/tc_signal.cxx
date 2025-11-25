#include <tpa_control.hxx>
#include <signal.h>
#include <sys/types.h>
#include <stdlib.h>
#include <unistd.h>


boolean tpa_server_sparc_died = FALSE;  // flag set in ChildChanged if tpa_server_sparc died.

extern int ev_usleep_to_nanosleep (int usecs); // found in RT_Timer.cxx

void
BusError(int SignalNum)
{
	DEBUG_PRINT(stderr,"TPA_control Got signal %d -", SignalNum);
	/* count the number of times bus errors occured in 1 second */
	BusErrorCnt++;
	GotBusError = (long) time(NULL);
	DEBUG_PRINT(stderr,"BusErrorCnt = %d GotBusError = 0x%08x\n", BusErrorCnt, GotBusError);
	if (BusErrorCnt > 1000) {
		fprintf(stderr,"Tpa_control: Got too many bus errors... Bye...\n");
		exit(-1);
	}
	ev_usleep_to_naonsleep(10000);
	while(memory_display_active && GotBusError == (long) time(NULL)) ev_usleep_to_nanosleep (10000); /* wait one second */
}

void
ChildChanged()
{
	update_status();

        //This assumes that the tpa_server_sparc died when this handler gets called.
        //This is not true. tpa_control also spawns the tty_term and kills tty_term.
        //However, we only care about the tpa_server_sparc_died flag while tpa_control
        //is spawning tpa_server_sparc.  After tpa_server_sparc is up tpa_control
        //doesn't look at the flag.
        //The limitiation is if the user spawns and kills the tty_term while tpa_control
        //is in the process of spawning tpa_server_sparc.  This is bad and will cause
        //tpa-server_sparc to die.
        tpa_server_sparc_died = TRUE;

}

void
IntHandler()
{
	if (program_action) { /* in the middle of reprogramming */
		fprintf(stderr,"Please wait... the tool is reprogramming BootProm.\n");
	} else {
		tpa_control_exit(-1);
	}
}

void
InitSignals()
{
	signal(SIGINT, (SIG_PF) IntHandler);
	signal(SIGHUP, (SIG_PF) IntHandler);
	signal(SIGQUIT, (SIG_PF) IntHandler);
	signal(SIGBUS, (SIG_PF) BusError);
	signal(SIGSEGV, (SIG_PF) BusError);
	signal(SIGCHLD, (SIG_PF) ChildChanged);
}

