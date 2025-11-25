#include <c_varieties.h>
#include <stdio.h>
#include "primitives.h"
#include "shmem_struct.h"
#include <rtts_stubs.h>
#include <target_name.h>

#include <unistd.h> //for sleep
#include <sys/types.h> //for inet_addr
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <errno.h> //for errno
#include <mtplib/HWBusSemaphore.h>


/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */
#include <etic/EticLink.hxx>

extern void rpc_server();


/*************************************************
	tpa_server contain the main for the server
**************************************************/


int
tr_main(int argc, char *argv[])
    {
	int retValue = 0;

        int bus_tcid = (tr_sp != NULL) ? tr_sp -> tcid : 0;
	if (bus_tcid < 1) {
			/* The following is required because on the tester tr_sp does not contain
			   the +C information at this time. But in simulate mode it is correct. */
            for (int ii = 1; ii < argc; ii++) {
            	if ((argv[ii] != NULL) && (strcmp(argv[ii], "+C") == 0) && (ii < (argc - 1))) {
                    bus_tcid = atoi(argv[ii + 1]);
		    break;
		}
	    }
	}
	HWBusSemaphore::SetTCID(bus_tcid);

	if( getenv("DEBUG_TPA_SERVER") != NULL)
	{
		fprintf(stderr,"TPA_SERVER Paused waiting 10 sec... attach workshop?\n");
		sleep(10);
	}
	
    sprintf(tr_sp->sccs_string, "TPA_SERVER - (%s)%s\n  \tcompiled : %s %s\0", EV_NS(TARGET_NAME),EV_NS(__FILE__),EV_NS(__TIME__),EV_NS(__DATE__));

    // fprintf(stderr,"%s\n", EV_NS(tr_sp->sccs_string));
    tr_sp->change_keys[EVg_SIM_ONLINE] = EV_SIM_TPA_READY;

    rpc_server();
    return 0; /* Added for C++3.0 compatability   Neela */
    }





