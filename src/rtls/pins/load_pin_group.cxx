/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: load_pin_group.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the load_pin_group() RTLS and call_back load_pin_group. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	4-12-90 .MED.	Changed to new naming scheme.
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	3-17-93  vas    Revised for Delta Series
	 4-7-94  vas    Added NULL pin type checking
	4-25-94  vas    Improved null pin group error message
       12-19-96  vas    Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "rtls_stubs.h"
#include<Device.hxx>
#include<TestProg_TRIL.hxx>



/* ***************************************************************************** */
/* RTLS */
/* ***************************************************************************** */

void load_pin_group_lite(int32 pin_group, tr_int_array pins, int32 pg_size)
{
  int ii;
  int32 *next_id;
  int32 cs_index = 0;
  int32 ptid[EVc_ANC_DEPTH];
  int32 used_cs[MAX_PINS];
  int32 pin_flag = 0;
  EV_PinResourceFlags ResFlag;
  EV_PecResourceFlags pecResFlag;
  boolean null_pin = FALSE;    /* TRUE = NULL or undefined pin type found in group */
  boolean found = FALSE;

  for (ii = 0; ii < pg_size; ii++) {
      pin_flag |= EV_CURTP->GetPinFlag(pins[ii]);
      ResFlag |= EV_CURTP -> GetPinResourceFlags (pins[ii]);
      pecResFlag |= EV_CURTP -> GetPecResourceFlags (pins[ii]);
  }

  EV_CURTP->SetPinLogG(pin_group, pg_size);		/* store size into pin_log array */
							/* look for matching pin_type */
  for (ii = 0; ii < EVc_ANC_DEPTH; ii++)		/* clear id array */
      ptid[ii] = 0;

  for (ii = 0; ii < pg_size; ii++) {			/* generate id array */
      int pt_num = EV_CURTP->GetCSIndex(pins[ii]);
      if ((pt_num >= 0) && (!(ptid[pt_num >> EVc_ANC_SHIFT] & (1 << (pt_num & EVc_ANC_MASK))))) {	/* if not already in id */
          used_cs[cs_index++] = pt_num;		/* get pin_type index into pt_def array */
          ptid[pt_num >> EVc_ANC_SHIFT] |= (1 << (pt_num & EVc_ANC_MASK));	/* mark into id */
      }  
  }

  int pt_size = EV_CURTP->GetCSSize();
  ii = -1;
  while ((!found) && (ii < pt_size)) {		/* search for matching constraint object */
      ii++;
      EVO_PTConstraint *pts = EV_CURTP->GetCSDefinition(ii);

      if (pts != NULL) {
          next_id = pts->GetAncestors();

	  int zz = 0;
          for (zz = 0; zz < EVc_ANC_DEPTH; zz++)
              if (ptid[zz] != next_id[zz])
                break;
          if (zz == EVc_ANC_DEPTH)
              found = TRUE;
     }
  }
  if (found) {
      EV_CURTP->SetCSIndex(pin_group, ii);		/* use present constraint */
  } else {  						/* create new constraint */
      EVO_PTConstraint *ptcs = new(BASE_SHMINFO) EVO_PTConstraint(pin_group, ptid, used_cs, cs_index);
  }

  EV_CURTP->SetPinFlag(pin_group, pin_flag);
  EV_CURTP->SetPinResourceFlags (pin_group, ResFlag);
}

void load_pin_group(int32 pin_group, tr_int_array pins, int32 pg_size, const char *source_file, unsigned32 line_num, boolean param_check)
{
  int ii;
  int32 *next_id;
  int32 ptid[EVc_ANC_DEPTH];
  int32 used_cs[MAX_PINS];
  int32 pin_flag = 0;
  EV_PinResourceFlags ResFlag;
  EV_PecResourceFlags pecResFlag;
  boolean null_pin = FALSE;    /* TRUE = NULL or undefined pin type found in group */
  boolean found = FALSE;

  if (IS_PGID(pin_group) == FALSE)
      return;

  for (ii = 0; ii < pg_size; ii++) {
      if (IS_PIN(pins[ii]) == FALSE)
              return;
      pin_flag |= EV_CURTP->GetPinFlag(pins[ii]);
      ResFlag |= EV_CURTP -> GetPinResourceFlags (pins[ii]);
      pecResFlag |= EV_CURTP -> GetPecResourceFlags (pins[ii]);
  }

  EV_CURTP->SetPinLogG(pin_group, pg_size);		/* store size into pin_log array */
							/* look for matching pin_type */
  for (ii = 0; ii < EVc_ANC_DEPTH; ii++)		/* clear id array */
      ptid[ii] = 0;

  int32 cs_index = 0;
  for (ii = 0; ii < pg_size; ii++) {			/* generate id array */
      int pt_num = EV_CURTP->GetCSIndex(pins[ii]);
      if ((pt_num >= 0) && (!(ptid[pt_num >> EVc_ANC_SHIFT] & (1 << (pt_num & EVc_ANC_MASK))))) {	/* if not already in id */
          used_cs[cs_index++] = pt_num;		/* get pin_type index into pt_def array */
          ptid[pt_num >> EVc_ANC_SHIFT] |= (1 << (pt_num & EVc_ANC_MASK));	/* mark into id */
      }  
  }

  int pt_size = EV_CURTP->GetCSSize();
  ii = -1;
  if (cs_index > 0) {				// Dynamic pins can cause this condition
    while ((!found) && (ii < pt_size)) {		/* search for matching constraint object */
      ii++;
      EVO_PTConstraint *pts = EV_CURTP->GetCSDefinition(ii);

      if (pts != NULL) {
          next_id = pts->GetAncestors();

	  int zz = 0;
          for (zz = 0; zz < EVc_ANC_DEPTH; zz++)
              if (ptid[zz] != next_id[zz])
                break;
          if (zz == EVc_ANC_DEPTH)
              found = TRUE;
      }
    }
    if (found) {
      EV_CURTP->SetCSIndex(pin_group, ii);		/* use present constraint */
    } else {  						/* create new constraint */
      EVO_PTConstraint *ptcs = new(BASE_SHMINFO) EVO_PTConstraint(pin_group, ptid, used_cs, cs_index);
    }
  }
  else
    EV_CURTP->SetCSIndex(pin_group, EV_NULL_CONFIG);

  EV_CURTP->SetPinFlag(pin_group, pin_flag);
  EV_CURTP->SetPinResourceFlags (pin_group, ResFlag);
  EV_CURTP->SetPecResourceFlags (pin_group, pecResFlag);
}	/* load_pin_group() */

/* ***************************************************************************** */

boolean
EVe_VerifyPinGroup(const EV_Pgid& pgid)
{
    // Date : 5/17/2001, Niraj Rangwala
    // Placed call to EVe_CheckResolveNeeded() here, since current function
    // EVe_VerifyPinGroup is placed before creation of ETIC object instance.
    // As it's possible to have EVe_CheckResolveNeeded () allocate and send
    // packet to the tester similar to EVe_VerifyPinGroup (), which needs to
    // happen outside (before/after) the ETIC object allocation and RPC, as
    // they could share the same FIFO and could overwrite on each-other.
    EVe_CheckResolveNeeded ();

    boolean rval	  = TRUE;
    if ((tr_sp->reset_flag == EVs_RUN_MODE) && pgid.IsGroup())
    {
	EV_PinGroupData* data = pgid.GetData();
	if (data == NULL)
	    rval = FALSE;
	else if (data->GetStatus() == FALSE)
			// Indicates that the pin group is not yet in the
			// hardware 
	{
	    int* pins	 = data->GetPinArray();
	    int num_pins = data->NumOfPins();
	    load_pin_group((int)pgid, pins, num_pins, __FILE__, __LINE__, FALSE);
	    data->SetStatus(TRUE);
	}
    }
    return rval;
}

/* This function will check if any changes are made to the loadboard
   and if needed resolves the loadboard to proapagate the changes to
   the test program.
*/
void EVe_CheckResolveNeeded()
{
  static int lastExecutionNo = -1;
  // Check from the test prog if EVG_LB_NEEDS_RESOLVE flag is set.
  if ( (EV_CURTP -> TestChangeFlags(EVG_LB_NEEDS_RESOLVE) != 0) &&
       ( EV_CURTP -> GetCurExecutionNo() != lastExecutionNo ) )
    {
      // Get the active loadboard
      Loadboard *lb = (Loadboard *)EV_CURTP -> GetActiveLoadboard ();
      if (lb != NULL) {
        // Resolve the loadboard to propagate the changes
        lastExecutionNo = EV_CURTP -> GetCurExecutionNo();
        lb -> Resolve();
      }
    }
}

