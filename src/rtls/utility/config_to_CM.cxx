/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: config_to_CM.cxx

    Created:  Mark Deome,  Date 10/5/90

    Purpose: To house the wrappers for configuration to Configuration Manager's
	RPCs.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	8-31-93  vas  Temporary mod for Delta Series to use default HW config
			instead of the actual HW config
       10-22-93  vas  Updated for revised hardware config handling
       11-12-93  vas  Added handling of UserConfigBds[]

   ***************************************************************************** */



/**** DEBUG *****/
/**** DEBUG *****/

#include "tester_struct.h"

/**** DEBUG *****/
/**** DEBUG *****/

/* *****************************************************************************
   Routine: evC_report_to_CM().
   Purpose: To report physical configuration changes to CM.
   ***************************************************************************** */

void evC_report_to_CM(system_config_struct *FOR_DEBUG( cf ) )
{
  TR_DEBUG1(TESTER_READY, BIT_8, FALSE, "evC_report_to_CM(0x%08X)", cf);


  TR_DEBUG0(TESTER_READY, BIT_8, FALSE, "exit evC_report_to_CM");
}

/* *****************************************************************************
   Routine: evC_done_with_CM().
   Purpose: To terminate physical config reporting to CM.
   ***************************************************************************** */

boolean evC_done_with_CM()
{
  boolean status = TRUE;
  TR_DEBUG0(TESTER_READY, BIT_8, FALSE, "evC_done_with_CM()");


  TR_DEBUG0(TESTER_READY, BIT_8, FALSE, "exit evC_done_with_CM");
  return(status);
}

/* *****************************************************************************
   Routine: evC_get_CM_config().
   Purpose: To get updated config back from CM.
   ***************************************************************************** */

void evC_get_CM_config(system_config_struct *cf)
{
  int32 *from_ptr, *to_ptr;
  int32 size;

  TR_DEBUG1(TESTER_READY, BIT_8, FALSE, "evC_get_CM_config(0x%08X)", cf);

  if (ev_ts->UserConfig.full_config_loaded == FALSE) {

	EV_WARNING1 (FALSE, "evC_get_CM_config called with 'full_config_loaded'=%d (FALSE)", ev_ts->UserConfig.full_config_loaded);

  } else {

  from_ptr = (int32 *)&(ev_ts->UserConfig);
  to_ptr = (int32 *)&(cf->tester_config);
  size = sizeof(struct tester_config_struct) / sizeof(int32);

  int32 ii = 0;
  for (ii = 0; ii < size; ii++)	/* copy the run-time config structure */
    to_ptr[ii] = from_ptr[ii];

  for (ii = 0; ii < MAX_BOARDS_PER_SYS; ii++)	/* copy the run-time config board array data */
    cf->bd_array[ii] = ev_ts->UserConfigBds[ii];

  }

  TR_DEBUG0(TESTER_READY, BIT_8, FALSE, "exit evC_get_CM_config");
}

