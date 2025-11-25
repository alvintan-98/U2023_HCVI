/* ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// */
/*                                                                                                                            */
/*  Module:  glbif_command.cxx                                                                                                 */
/*                                                                                                                            */
/*  Created:                                                                                                                  */
/*                                                                                                                            */
/*  Purpose: This module provides the interface to the GLBIF command system.  The eV_glbif_command class allows transferring    */
/*           commands between enVision and GLBIF.  The command formats used for the transfers located in the GLBIF's memory     */
/*           MUST match that of the GLBIF's internal "microprocessor" code.                                                    */
/*                                                                                                                            */
/*  History:                                                                                                                  */
/*           07/22/98  jmd  Created array for command data                                                                    */
/*                                                                                                                            */
/* ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// */

#include <stdio.h>
#include <glbif_command.hxx>

#include <sys/types.h>
#include <sys/stat.h>
//#include <cmrpc.hxx>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <dirent.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/msg.h>

extern int ev_usleep_to_nanosleep (int usecs); // found in RT_Timer.cxx

struct eVt_glbif_cmd_data_struct  eVt_glbif_cmd_data;
boolean                 eV_glbif_command::glbif_command_initialized;
eVt_glbif_cmd_data_ptr  eV_glbif_command::command_data = &eVt_glbif_cmd_data;

/* ** eV_glbif_command::eV_glbif_command ************************************************************************************* */

eV_glbif_command::eV_glbif_command (void)
{				       /* eV_glbif_command::eV_glbif_command */
}				       /* eV_glbif_command::eV_glbif_command */


/* ** eV_glbif_command::~eV_glbif_command ************************************************************************************* */

eV_glbif_command::~eV_glbif_command (void)
{				       /* eV_glbif_command::~eV_glbif_command */
}				       /* eV_glbif_command::~eV_glbif_command */

