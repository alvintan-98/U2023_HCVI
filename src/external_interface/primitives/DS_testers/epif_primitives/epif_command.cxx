/* ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// */
/*                                                                                                                            */
/*  Module:  epif_command.cxx                                                                                                 */
/*                                                                                                                            */
/*  Created: GJL  04/15/94                                                                                                    */
/*                                                                                                                            */
/*  Purpose: This module provides the interface to the EPIF command system.  The eV_epif_command class allows transferring    */
/*           commands between enVision and EPIF.  The command formats used for the transfers located in the EPIF's memory     */
/*           MUST match that of the EPIF's internal "microprocessor" code.                                                    */
/*                                                                                                                            */
/*  History:                                                                                                                  */
/*                                                                                                                            */
/* ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// */

#include <stdio.h>
#include <epif_primitives.hxx>
#include <epif_support.hxx>
#include <epif_command.hxx>
#include <shmem_struct.h>
#include <primitives.h>

#include <sys/types.h>
#include <sys/stat.h>
//#include <cmrpc.hxx>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <dirent.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/msg.h>


/* ** eV_epif_command::eV_epif_command ************************************************************************************* */

eV_epif_command::eV_epif_command (void)
{				       /* eV_epif_command::eV_epif_command */
}				       /* eV_epif_command::eV_epif_command */


/* ** eV_epif_command::~eV_epif_command ************************************************************************************* */

eV_epif_command::~eV_epif_command (void)
{				       /* eV_epif_command::~eV_epif_command */
}				       /* eV_epif_command::~eV_epif_command */


/* ** eV_epif_command::command_from_epif ************************************************************************************ */

boolean eV_epif_command::
command_from_epif (unsigned8 & command)
{				       /* eV_epif_command::command_from_epif */
    if (!valid ())
	return (ev_False);

    if (command_data -> from_epif_in == command_data -> from_epif_out) {	/* pointers are same
										   value, there is no new data */
	command = 0;		       /* give back zero */
	return (ev_False);
    }				       /* pointers are same value, there is no new data */

    command = command_data -> from_epif_buf[command_data -> from_epif_out];
    command_data -> from_epif_out = (command_data -> from_epif_out + 1) & eV_epif_cmd_from_epif_mask;
    return (ev_True);
}				       /* eV_epif_command::command_from_epif */


/* ** eV_epif_command::command_to_epif ************************************************************************************** */

boolean eV_epif_command::
command_to_epif (unsigned8 command)
{				       /* eV_epif_command::command_to_epif */
    if (!valid ())
	return (ev_False);

    int present_in = command_data -> to_epif_in;
    int next_in = (present_in + 1) & eV_epif_cmd_to_epif_mask;

    if (next_in != command_data -> to_epif_out) {	/* There is room for the command */
	command_data -> to_epif_buf[present_in] = command;
	command_data -> to_epif_in = next_in;
	eV_epif::write16 (INVTVI, 1);	       		/* generate EPIF software interrupt */
	usleep (100);
	tr_assert ((command_data -> to_epif_in == next_in) && (command_data -> to_epif_buf[present_in] == command));
	if (command_data -> to_epif_out != next_in) {	/* wait for ev_interupt_daemon to process command */
	    for (int ii = 1; ii <= 5; ii++) {		/* try 5 times, 5 100uS steps each */
		for (int zz = 0; zz < 5; zz++) {
		    if (command_data -> to_epif_out == next_in)
		    	return ev_True;
		    usleep (100);
		}
	    	eV_epif::write16 (INVTVI, 1);	/* retry interrupt */
	    }
	    EV_WARNING1 ((command & EPIF_PHIF_BITS), "Timeout error on PHIF command write (command = 0x%X). May cause lockup condition to handler or prober!", command);
	    return (ev_False);
	}
	return (ev_True);
    }				       /* There is room for the command */
    else {			       /* There is no room */
	return (ev_False);
    }				       /* There is no room */
}				       /* eV_epif_command::command_to_epif */

/* ** eV_epif_command::initialize ******************************************************************************************* */

boolean eV_epif_command::
initialize (void)
{				       /* eV_epif_command::initialize */
    epif_command_initialized = ev_False;
    if (!eV_epif::valid ())
	return (ev_False);

    command_data = (eVt_epif_cmd_data *) eV_epif::get_ptr (eV_epif_command_data_addr);

    epif_command_initialized = ev_True;
    return (ev_True);
}				       /* eV_epif_command::initialize */

/* ** eV_epif_command::valid ************************************************************************************************ */

boolean eV_epif_command::
valid (void)
{				       /* eV_epif_command::valid */
    return ((epif_command_initialized) ? ev_True : initialize ());
}				       /* eV_epif_command::valid */
