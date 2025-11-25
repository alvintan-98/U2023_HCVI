/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: physical_config.cxx

    Created:  Mark Deome,  Date 4-6-90

    Purpose: Routines to generate physical config structure.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    04-09-93 -JNN- Added Multiple TPA support.
    06-02-93  vas  Revised to use FIRST_CBIT and LAST_CBIT enums
    08-18-93 -JNN- Added DM DPMY board ID's to ensure max DPM size gets set properly.
    10-05-93  vas  Updated for revised tester_config_struct
    10-19-93  vas  Corrected error in max memory sizes for CPM, DPM, WCM, RLM & APG
    10-22-93  vas  Revised for multiple TPAs and revised config generation routines
    10-26-93  vas  Corrected errors for multiple TPA memory sizes
    11-09-93  vas  Modified TCON4 - TCON4a config code
    12-13-93  vas  Renamed evC_get_board_index() to evC_get_ref_board_index()
    12-28-93  vas  Updated pin_used[] and CBITS for Delta Series
    01-12-94  vas  Corrected 'CPM.max' value coding error
		   Revised to use EV_MAX_WTM_SIZE and EV_MAX_EMM_SIZE for Delta Series
    02-23-94  vas  Improved configuration warning message
    03-01-94  vas  Temporarily removed configuration warning message
    03-04-94  vas  Modified configuration warning message to be suppressed by environment
                     variable OVERRIDE_SYSFILE_CONFIG_ERRS
    03-11-94  vas  Corrected error in CPM/DPM memory config for Delta 50
    04-14-94  vas  Updated CBIT configuration; corrected PE card to config error for Delta Series
    04-18-94  vas  Corrected evC_get_cbit_index() to return a value
    05-25-94  vas  Revised to handle TCON board serial numbers
    06-03-94  vas  Corrected error in CPM memory size for D50 (16 pin system)
    06-07-94  vas  Corrected error in initialization of pmu_used[] for Delta Series
    06-15-94  vas  Added loop limit check on array size to evC_find_position()
    06-30-94  vas  Revised evC_calc_bid_array_size() to include boards not in configuration
    09-06-94  vas  Moved initial creation of config_errors.txt file from "board_ids.cxx" to here
    09-16-94  vas  Corrected errors in DPM/DWSM memory config change tracking
    10-25-94  vas  Moved routines to support system_config_struct to "sys_config_util.cxx"
    09-01-95  vas  Corrected array bound overrun (SPR 2008)
    12-20-95  vas  Modified for ASPU_HR board
    07-23-98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
    10-01-98  vas  Revised for new board ID register formats (SPR LTXun00454)
    11-13-98  vas  Fusion HF board type revision (SPR LTXun00454)
    11-19-98  vas  Added new functions to extract fields from board ID data (SPR LTXun00917)
    05-25-99  vas  Added EVb_HSDC (SPR LTXun04326)
    09-10-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)
    02-15-00  vas  Update for hardware licensing (SPR LTXun08265)
    02-17-00  vas  Correct min FARMNT variation for hardware licensing (SPR LTXun08265)
    02-25-00  vas  Revise hardware baseline checking sequencing (SPR LTXun08265)
    03-06-00  vas  Revised DPRO/FLMY board IDs (SPR LTXun08265)
    06-23-00  vas  Completed check of DPRO/FLMY board for hardware licensing (SPR LTXun08265)
                   Revised board type name of DPRO/FLMY board to EVb_DPRO (SPR LTXun08265)
    08-25-00  vas  Added hardware licensing for VX500 (SPR LTXun12883)
    01-05-01  jw   Added member function evC_validate_bus_type() (SPR LTXun14702)
    12-13-02  vas  Deleted obsolete data members (SPR LTXun23525)

   ****************************************************************************** */
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rtus_stubs.h>
#include <rtts_stubs.h>
#include <unistd.h>                 // for unlink()
#include <synchro_config.h>
#include <sys/types.h>              // for chmod()
#include <sys/stat.h>               // for chmod()

extern boolean tpa_read_digital_bds;


/* ***************************************************************************** */

int32 evC_get_revision (unsigned32 board_id, reg_names reg)
{
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
    int32 rev = 0;

    bd_type = evC_get_board_id (board_id, reg);
    switch (bd_type) {
        case EVb_PECHF:     /* PECHF has non-standard format */
        case EVb_HSDC :     /* HSDC has non-standard format */
        case EVb_CTMUX:     /* CTMUX has non-standard format */
	    rev = (board_id & 0x007C0000) >> 18;
	    break;

        case EVb_PECHV:     /* PECHV has non-standard format */
            if (board_id & 0x00FFFFFF) //Checks if valid data on EEPROM
                rev = 1;
            break;
            
        default:
	    rev = (board_id & 0x00F80000) >> 19;
	    break;
    }

    return rev;
}

/* ***************************************************************************** */

int32 evC_get_variation (unsigned32 board_id, reg_names reg)
{
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
    int32 variation = 0;

    bd_type = evC_get_board_id (board_id, reg);
    switch (bd_type) {
        case EVb_PECHF:     /* PECHF has non-standard format */
        case EVb_HSDC :     /* HSDC has non-standard format */
        case EVb_CTMUX:     /* CTMUX has non-standard format */
	    variation = (board_id & 0x03800000) >> 23;
	    break;

        case EVb_PECHV:     /* PECHV has non-standard format */
            if (board_id & 0x00FFFFFF) //Checks if valid data on EEPROM
                variation = 1;
            break;
            
        default:
	    variation = (board_id & 0x07000000) >> 24;
	    break;
    }

    return variation;
}

/* ***************************************************************************** */

int32 evC_get_serial_num (unsigned32 board_id, reg_names reg)
{
    int32 bd_type = EVb_BD_NOT_INSTALLED;
    int32 rval = 0;
    bd_type = evC_get_board_id (board_id, reg);
    switch (bd_type) {
        case EVb_PECHF:     /* PECHF has non-standard rev and serial number format */
        case EVb_HSDC :     /* HSDC has non-standard format */
        case EVb_CTMUX:     /* CTMUX has non-standard format */
	    rval = board_id & 0x0003FFFF;
	    break;

        case EVb_PECHV:     /* PECHV has non-standard rev and serial number format */
            rval = board_id & 0x00FFFFFF;
	    break;
            
        default:
	    rval = board_id & 0x0007FFFF;
	    break;
    }

    return rval;
}

/* ***************************************************************************** */

boolean err_override ()
{
    char *override_var;

    override_var = getenv("OVERRIDE_SYSFILE_CONFIG_ERRS");   /* check for advisory message suppression */
    if (override_var != NULL)
	if (strcmp (override_var, "TRUE") == 0)
	    return TRUE;
	else
	    return FALSE;
    else
	return FALSE;
}


/* *****************************************************************************
   Routine: evC_default_config
   Purpose: Generate a default config array.
   ***************************************************************************** */

void 
evC_default_config (struct system_config_struct * cf)
{
    struct tester_config_struct *tcf = &(cf->tester_config);
    evC_board_id_array_t bds = cf->bd_array;
    
   if (!evC_test_boards (bds, tcf->tester_type, MAX_BOARDS_PER_SYS))	/* test board integrities */
	if (!err_override ()) tr_error_handler(ERR_ADVISORY,SYSTEM_CONFIG,ERR_TR,"RTUS_CF_MATCH",0,__FILE__,__LINE__, tr_sp->tcid);

    cf->BdsToConfig(); /* generate the configuration summary based on board ID data array */

}


/* *****************************************************************************
   Routine: evC_get_ref_board_index
   Purpose: Find index into evB_bds array for specified board type.
   ***************************************************************************** */

int32 
evC_get_ref_board_index (evC_board_types_t bd_type)
{
    int32 ii = 0;

    while (evB_bds[ii].bd_type != EVb_LAST_BOARD) {
	if (evB_bds[ii].bd_type == bd_type)	/* found our board */
	    return (ii);
	ii++;
    }
    return (0);
}


/* *****************************************************************************
   Routine: evC_calc_bid_array_size
   Purpose: Calculate amount of elements expected in the board id array from TPA.
   ***************************************************************************** */

int32 
evC_calc_bid_array_size (int32 tpa, evC_board_id_array_t bds)
{
    int ii = 0;
    int32 elements = 0;		/* count of boards in BID array from the TPA */

    while ((ii < MAX_BOARDS_PER_SYS) && (bds[ii].reg != 0)) {
	if (bds[ii].tpa == tpa) elements++; /* count up instances */
	ii++;
    }
    return (elements);
}


//
//  returns a structure containing both the base and prefix board
//  part numbers.
//
const evC_board_part_numbers
evC_get_board_part_numbers (const evC_board_types_t board_type)
{
   int index = 0;

   while (index < evC_PartNumbersInfoSize)
   {
      if (evC_PartNumbersInfo[index].board_type == board_type)
	  {
         return evC_PartNumbersInfo[index].number;
	  }
      index++;
   }
   return evC_PartNumbersInfo[evC_PartNumbersInfoSize-1].number;  // return EVb_LAST_BOARD on error
}



/*******************************************************************************/

void revise_FXbd_array(evC_board_id_array_t bd_array)
{
	 int MAX_BOARDS = FX1_MAX_TESTER_PINS/PINS_PER_PE;
	 // bd_array[0-31]=PECFX, bd_array[32-63]=PECFX2, bd_array[64-95]=PECHS, bd_array[96-127]=PECFXHV
	 int ii , jj = 0;

	 evC_board_id_struct_t bds[MAX_BOARDS_PER_SYS];

	 for(ii = 0;ii<MAX_BOARDS_PER_SYS; ii++)
	   bds[ii] = bd_array[ii];

	 for (ii =0 ;ii<MAX_BOARDS_PER_SYS;ii++){
	     if ( bds[ii].bd_type == EVb_PECFX &&  bds[ii].status == INSTALLED)
	       bd_array[ii] =  bds[ii];
             if ( bds[ii+MAX_BOARDS].bd_type == EVb_PECFX2 &&  bds[ii+MAX_BOARDS].status == INSTALLED)
	       bd_array[ii] =  bds[ii+MAX_BOARDS];
	     if ( bds[ii+(MAX_BOARDS*2)].bd_type == EVb_PECHS &&  bds[ii+(MAX_BOARDS*2)].status == INSTALLED)
	       bd_array[ii] =  bds[ii+MAX_BOARDS*2];
	     if ( bds[ii+(MAX_BOARDS*3)].bd_type == EVb_PECFXHV &&  bds[ii+(MAX_BOARDS*3)].status == INSTALLED)
	       bd_array[ii] =  bds[ii+(MAX_BOARDS*3)];
	     if ( ii > (MAX_BOARDS-1) ){
	         while ((ii < MAX_BOARDS_PER_SYS)&&(bds[(MAX_BOARDS*4) + jj].reg != 0))
			 bd_array[ii++] =  bds[(MAX_BOARDS*4) + jj++];
	         while(ii<MAX_BOARDS_PER_SYS)
		   bd_array[ii++] = bds[(MAX_BOARDS*4)+jj];   
	     }
	 }
}

/*******************************************************************************/
void evC_gto_pin_boards(evC_board_id_array_t bds)
{
    //to get rid of compiler warning
    bds = bds;
}// evC_gto_pin_boards


//
//  Returns the EEPROM hardware license feature bits
//



/* *****************************************************************************
   Routine: evC_physical_config
   Purpose: Calculate physical config structure for Configuration Manager.
   ***************************************************************************** */

int32 
evC_physical_config (int32 mode, struct system_config_struct * cf)
{
     int32 status=0;      

     
    int32 bd_count = 0; 	/* count of all boards in current tester configuration */
    int32 tpa = 0;
    int32 bd_size;		/* size of BID array from TPA (in bytes) */
    int32 bd_offset = 0;
    tr_tpa_number tpa_id = TPA_0;
    evC_bid_array_t boards;
    //tester_config_struct *tcf;
    evC_board_id_array_t bds;
    //boolean config_err = FALSE;	/* flag for configuration check errors */
    char filename[40];	/* configuration error messages file */
    FILE *fd;

    tr_assert (cf != NULL);	/* integrity check */

    //tcf = &(cf->tester_config);	/* tester configuration summary */
    bds = cf->bd_array;		/* configuration by boards */

    /* create the configuration error message file just in case there are config errors */
    sprintf(filename, CONFIG_ERR_FILE"%d", tr_sp->tcid);
    unlink(filename);
    fd = fopen (filename, "w+");
    if (!fd) {
      // Note: Must print an error message before an assert
      perror(filename);
    }
    tr_assert (fd != NULL);
    chmod (filename, 0666);	/* make file accessible by all */
    /* generate useful information about the error messages */
    fprintf (fd,"\nBoard numbering starts at 1 and refers to position of a board in a group of similar boards\n");
    fprintf (fd,"Head numbering starts at 1 (head number is not applicable to all boards)\n");
    fprintf (fd,"TPA numbering starts at 0\n");
    fprintf (fd,"Board ID register name is provided for cross-reference to the ConfigTool board array display\n\n");
    fclose (fd);

    if(tpa_read_digital_bds) {
	if (tr_sp->s_tpa & TPA_0) {
	    bd_count = evC_calc_bid_array_size (tpa, bds);	/* how many board ids available */
	    bd_size = bd_count * sizeof (struct evC_bid_struct_t);	/* size of TPA array in bytes */

	    boards = (evC_bid_array_t) malloc (bd_size);
	    status = ev_get_board_ids (tpa_id, mode, (void *) boards, bd_size);	/* get board_ids from TPA */

	    if (!evC_expand_bid_array (tpa, boards, bds)) /*config_err = TRUE*/;	/* get board_id array from raw bids and match to expected config */
		
	    free ((char *) boards);	       /* clean up memory from raw bid struct */
	}
    }
   
      int32 dummy =mode;
#if NEVER
       /*send request to Cadence from Ev_exec for sending IU's datas*/
     request_cadence_inventory();
#endif
     
     import_config_from_Synchro();
     put_synchro_boards_in_config(cf);

     get_HFi_Adapter_information(cf ,"ex_hf_adapter","bus_if");

     revise_FXbd_array(bds); 
//      evC_check_baseline(bds);  /* check the installed hardware and compare to the baseline defined in user_config file*/
     cf->BdsToConfig(); /* generate the configuration summary based on board ID data array */  
     evC_gto_pin_boards(bds);

    return (status);
}

        

