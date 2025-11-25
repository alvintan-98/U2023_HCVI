/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tester_config.cxx

    Created:  Mark Deome,  Date 4-6-90

    Purpose: Support routines for CM and configuration tool.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	10-12-93  vas  Revised 'evC_load_full_config()' to maintain the selected test head
	10-21-93  vas  Revised for updated test system hardware config
	11-12-93  vas  Added copy to UserConfigBds[]
	06-03-94  vas  Revised size of CPM_size[] for D50 (use MAX_CPM_BOARDS)
	09-07-94  vas  Added evR_valid_bd_type()
	09-27-94  vas  Added evC_get_dps_count(), evC_get_dps_type(), evC_get_dps_names() & evD_dps_type_init()
         10/4/94  vas  Revised 'dps_names' to resolve a name conflict
	10-12-94  vas  Corrected coding error in evC_get_dps_names()
	10-26-94  vas  Moved evR_xxx routines to "sys_config_util.cxx"
        05-08-98  jmd  Mods for Synchro DPS boards
	07-28-98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
	12-02-98  vas  Commented out the use if APG_mux[] (SPR LTXun01461)
        

   ***************************************************************************** */
#include <strings.h>
#include <tester_struct.h>


#define EVc_MAX_BUFF 4
#define EVc_BUFF_SIZE 96
static int32 evC_buff_ptr = 0;
static char buff[EVc_MAX_BUFF][EVc_BUFF_SIZE];

static struct dps_list_struct dps_buff;

enum {
  EVc_CHECK_EQ,
  EVc_CHECK_GT,
  EVc_CHECK_LT
};

/* *****************************************************************************
   Routine: evC_mod_config
   Purpose: modify config element based on mode bit.
   ***************************************************************************** */

/* *****************************************************************************
   Routine: evC_load_full_config
   Purpose: load a complete configuration structure.
   ***************************************************************************** */

int32 evC_load_full_config(system_config_struct *cf)
{
  int32 ii;
  int32 *from_ptr = (int32 *)&(cf->tester_config);
  int32 *to_ptr = (int32 *)&(ev_ts->UserConfig);
  int32 size = sizeof(struct tester_config_struct) / sizeof(int32);

  /* maintain the existing test head selection */
  cf->tester_config.test_head = ev_ts->UserConfig.test_head;

  for (ii = 0; ii < size; ii++)		/* copy the run-time config structure */
    to_ptr[ii] = from_ptr[ii];

  for (ii = 0; ii < MAX_BOARDS_PER_SYS; ii++)
    ev_ts->UserConfigBds[ii] = cf->bd_array[ii];

  ev_ts->UserConfig.full_config_loaded = TRUE;

  return(TRUE);
}

/* *****************************************************************************
   Routine: evC_get_dps_names
   Purpose: Get descriptive names for a DPS board type.
   ***************************************************************************** */

/* *****************************************************************************
   Routine: evD_dps_type_init()
   Purpose: Generate a list of DPS board types and descriptive names.
   ***************************************************************************** */

void evD_dps_type_init()
{
    evC_dps_board_types dps_bd_list[MAX_DPS_BD_TYPES];
    int32 dps_bd_count = 0;
    int32 ii = 0;
    int32 jj = 0;

    /* get a list of all available DPS board types for the tester type */
    /* go through the synchro boards */
    while (evB_bds[ii].bd_type != EVb_LAST_BOARD) {
       if (evB_bds[ii].category == EVc_SYNCHRO_BD) {
          dps_bd_list[dps_bd_count++] = (evC_dps_board_types)evB_bds[ii].bd_type;
          if (dps_bd_count == MAX_DPS_BD_TYPES) break;
       }
       ii++;
    }
    

    /* get the DPS names for each board and stuff into structure */
    for (ii = 0; ii < dps_bd_count; ii++) {
	dps_buff.dps_name[ii].bd_type = dps_bd_list[ii];
	jj = 0;
	while (evC_dps_names[jj].bd_type != EVd_LAST_BOARD) {
	    if (evC_dps_names[jj].bd_type == dps_bd_list[ii]) {
		strcpy (dps_buff.dps_name[ii].dps_name1, evC_dps_names[jj].dps_name1);
		strcpy (dps_buff.dps_name[ii].dps_name2, evC_dps_names[jj].dps_name2);
	    }
	    jj++;
	}
    }
    dps_buff.name_count = dps_bd_count;
}


