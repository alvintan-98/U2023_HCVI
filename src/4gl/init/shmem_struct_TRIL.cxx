/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: shmem_struct.cxx

	Created: Don Organ

	Purpose: Member functions for shmem_struct.

 ***************************************************************************/


#include <stdio.h>
#include <string.h>
//#include <cmrpc.hxx>

extern char* tr_program_name;

/*-------------------------------------------
	shmem_struct::InitCMFields()
  -------------------------------------------*/
//void shmem_struct::
//InitCMFields (struct EV_CM_RESPONSE * /* cm_ptr */)
//{
  /*    if (cm_ptr == NULL) {
	fprintf (stderr, "%s: Error in shmem_struct::InitCMFields() cm_ptr is NULL! [%s,%d]\n",  EV_NS(tr_program_name), EV_NS(__FILE__), __LINE__);
	exit (1);
    }

    tr_strncpy (user, cm_ptr -> user, HOSTLEN);
    s_tpa = cm_ptr -> tpa;

    test_head = cm_ptr -> head-1;
    mode = (EV_TestMode) cm_ptr -> mode;
    usage = cm_ptr -> usage;
    tpa_sim_sem_key = cm_ptr -> sim_sem_key;
    tpa_hw_sem_key = cm_ptr -> hw_sem_key;
    sim_tcid = cm_ptr -> sim_tcid;
    strncpy (grouptype, cm_ptr -> grouptype, HOSTLEN);
    strncpy (phname, cm_ptr -> phname, HOSTLEN);
    strncpy (dsp, cm_ptr -> dsp, HOSTLEN);

    for (int tpa_index = 0; tpa_index < MAX_POSSIBLE_TPA; tpa_index++) {
	if ((1 << tpa_index) & tr_sp -> s_tpa)
	    tr_sp -> tpa_map[tpa_index] = tpa_index;
    }*/

//};				       /* InitCMFields() */
