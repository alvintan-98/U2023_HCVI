
/* *****************************************************************************
    Copyright (C) LTX 1993.  All rights reserved.      

    File:	rpc_external.cxx

    Created:  Vincent A. Schommer,  Date: June 8, 1993

    Purpose: RPC wrapper external routines.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:
	This file contains routines called by RPC wrappers as external functions.
      Routines in this file become part of the EXEC_LIB in order to be linked into
      executables other than "Ev_exec".

    History:
	6/8/93  vas  Last revision

***************************************************************************** */

#include <tpa.h>
#include <packet.h>
#include <tpa_rtts.hxx>
#include <tpa_struct.h>

void evX_ev_ss_dump(ev_ss_dump_struct *param)	/* external routine for "ev_ss_dump" */
{
  void *Stream = evFOpen(tr_tpa[param->tpa_num].tpa_to_tc_fifo);
  evFGetPrint( Stream );
  evFClose( Stream );
}

