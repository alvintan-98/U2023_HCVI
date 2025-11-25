/* ***************************************************************************** 
    Copyright (C) LTX 1989.  All rights reserved.      

    File: board_ids.cxx

    Created:  Mark Deome,  Date 4-6-90

    Purpose: Routines to process board id testing and interpretation.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	10-22-93  vas  Modified for revised configuration
	11-09-93  vas  Revised evC_expand_bid_array(), for TCON4a
		       Corrected analog crate BID routine for Delta Series
		       Modified config_errors.txt file access for all users
        12-13-93  vas  Revised call of evC_get_board_index() to evC_get_ref_board_index()
	12-14-93  vas  Added setting of config error flags in board data array
	12-28-93  vas  Added more info to config error report
	01-28-94  vas  Temporarily defeated board type to system check in evC_test_boards() for MM
	04-07-94  vas  Revised for DSPC BID rev and serial number field differences
	05-24-94  vas  Revised to handle TCON board serial numbers
	06-03-94  vas  Added initialization of status field in board data array
	06-09-94  vas  Revised error file open/close to eliminate confusing file data
	06-10-94  vas  Added optional checking for serial number changes
 	06-30-94  vas  Revised for BIDs of boards NOT_IN_CONFIG to be ignored
	07-11-94  vas  Improved error messages
	09-07-94  vas  Config error message improvements
	               Revised to NOT remove down-rev boards from the generated hardware configuration
	09-13-94  vas  Added check for board type changes & update of config struct with board ID actually read
	10-26-94  vas  Moved evC_find_bd_instance(), evC_chk_hiper() and evC_chk_pe50() to "sys_config_util.cxx"
	08-30-95  vas  Corrected array boundary overrun (SPR2008)
	10-01-98  vas  Revised for new board ID register formats (SPR LTXun00454)
	11-12-98  vas  Fusion HF board type revision (SPR LTXun00454)
	07-21-99  vas  Added tester config baseline for Fusion HF (SPR LTXun05617)
    	07-29-99  vas  Added baseline determination for Fusion HF (SPR LTXun05613)
	08-03-99  vas  Corrected baseline difference warning message (SPR LTXun05613)
	08-13-99  vas  Suppressed baseline warning messages if baseline less than 3 (SPR LTXun05613)
	08-16-99  vas  Revised baseline check sequence to start with highest level (SPR LTXun05613)
	10-08-99  vas  Improve SystemFile update (SPR LTXun07009)
	02-01-00  vas  Update for hardware licensing (SPR LTXun08265)
	02-23-00  vas  Revised to integrate config files with Cadence (SPR LTXun07372)
	02-25-00  vas  Revise hardware baseline checking sequencing (SPR LTXun08265)
	03-23-00  vas  Corrected coding error in baseline checking (SPR LTXun10183)
	07-26-00  bs   Do noe generate error message for baseline if there are no boards (SPR LTXun12137)
	07-26-00  bs   Do noe generate error message for baseline if there are no boards (SPR LTXun12137)
	08-04-00  vas  Corrected merge error that caused erroneous 'board changed' error msg (SPR LTXun12391)
	03-05-01  din  TLBD Board data from ConfigTool does not correlate with valid part number(SPR LTXun15377)
	08-09-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)
	08-05-09  rep  updated BIBB and REGCAP revisions (SPR126312)
	08-20-09  rep  Added check for dual CPU cores
	01-19-10  rep  Moved call to tr_error_handler till after the baseline error messages are printed (SPR127757)
	10-18-10  rep  Updated FPGA revs for PECHS. Added baselines 6 and 7. Cleaned up messaging (SPR130287
   ***************************************************************************** */
#include <unistd.h>                 // for unlink()
#include "tr_sw_test.h"
#include "rtus_stubs.h"
#include <sys/types.h>              // for chmod()
#include <sys/stat.h>               // for chmod()


#include <TestProg.hxx>

extern int tr_sw_test_program;
boolean check_serial_nums = FALSE;
boolean override_rev = FALSE;

#define EVc_LTX_BID(from,to) ((to) = ((from) & 0xFF) | 0x100)
#define EVc_LTX_BID_TYPE(from,to,type) ((to) = (type)(((from) & 0xFF) | 0x100))

void evC_print_bid_slice(evC_board_id_struct_t bd_elem, int32 indexr)
{
  fprintf(stderr," board element %d -------------\n",indexr);
  fprintf(stderr,"   board type    = %s (0x%X)\n", EV_NS(evR_get_board_name(bd_elem.bd_type)),bd_elem.bd_type);
  fprintf(stderr,"   revision      = %d\n",bd_elem.rev);
  fprintf(stderr,"   serial number = %d\n",bd_elem.serial_num);
  fprintf(stderr,"   instance      = %d\n",bd_elem.instance);
  fprintf(stderr,"   test head     = %d\n",bd_elem.head);
}


/* *****************************************************************************
   Routine: evC_test_boards
   Purpose: Test board system types, revisions, and categories.
   ***************************************************************************** */

boolean evC_test_boards(evC_board_id_array_t bds, int32 tester, int32 elements)
{

  int32 ii,zz;
  boolean status = TRUE;	/* default to no config errors */
  char filename[40];	/* configuration error messages file */
  FILE *fd;

  /* open the configuration error message file just in case there are config errors */
  sprintf(filename, CONFIG_ERR_FILE"%d", tr_sp->tcid);
  fd = fopen (filename, "a+");
  if (!fd) {
    // Old file exists but has ownership and/or permission conflicts.
    // Try deleting the old file and re-creating it.
    unlink(filename);
    fd = fopen (filename, "a+");
    chmod (filename, 0666); /* make file accessible by all */
  }
  if (!fd) {
    // Note: Must print an error message before an assert
    perror(filename);
  }
  tr_assert (fd != NULL);

  for (ii = 0; ii < elements; ii++)
    if (bds[ii].status != NOT_IN_CONFIG)		/* if board is required to be installed */
      {
	  if ((bds[ii].status == UNKNOWN_STATUS) && (bds[ii].bd_type == EVb_BD_NOT_INSTALLED)) continue;
         TR_DEBUG5(SYSTEM_CONFIG, BIT_9, FALSE, " bd_type = %d (%s) - pin %d, rev %d, - %s", bds[ii].bd_type, evR_get_board_name(bds[ii].bd_type), bds[ii].instance, bds[ii].rev, evR_get_category(bds[ii].category));
         zz = evC_get_ref_board_index(bds[ii].bd_type);	/* get index into config array and check board type */

/* TEMPORARILY DEFEAT THE SYSTEM TYPE COMPATIBILITY CHECKS FOR Micromaster and its compatible tester types */
/* To be re-enabled when the tester type to simulate is available from the ConnectTool */
#ifndef MM
							/* test system types */
         if ((tester & evB_bds[zz].sys_flags) == 0)
           {
	     fprintf (fd, "Wrong board for system type %s. Board installed is %s, Expecting %s in Board %d. Head %d. TPA %d, %s\n", 
                              EV_NS(evR_get_tester_name(tester)), EV_NS(evR_get_board_name(bds[ii].bd_type)), EV_NS(evR_get_category(bds[ii].category)),
		              bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
             if (tr_sw_test_program == EVa_TC_AS_GHOST)
               {
                 ASSERT(FALSE);				/* force failure */
                 evC_print_bid_slice(bds[ii],ii);
               }
             bds[ii].status = NOT_INSTALLED;		/* remove so configuration generator won't use it */
	     bds[ii].error = TRUE;			/* flag error condition */
             status = FALSE;
           }
         else
           if (tr_sw_test_program == EVa_TC_AS_GHOST)
             ASSERT(TRUE);				/* force pass */
#endif
							/* test categories */
         if (bds[ii].status == INSTALLED)		/* if board installed */
           if (bds[ii].category != evB_bds[zz].category)
             {
	       fprintf (fd, "Wrong board type installed. Board installed is %s, expecting %s in Board %d. Head %d. TPA %d, %s\n", 
			        EV_NS(evR_get_board_name(bds[ii].bd_type)), EV_NS(evR_get_category(bds[ii].category)),
                                bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
               if (tr_sw_test_program == EVa_TC_AS_GHOST)
                 {
                   ASSERT(FALSE);			/* force failure */
                   evC_print_bid_slice(bds[ii],ii);
                 }
               bds[ii].status = NOT_INSTALLED;		/* remove so configuration generator won't use it */
	       bds[ii].error = TRUE;			/* flag error condition */
               status = FALSE;
             }
           else
             if (tr_sw_test_program == EVa_TC_AS_GHOST)
               ASSERT(TRUE);				/* force pass */

							/* test revision levels */
         if (bds[ii].status == INSTALLED)		/* if board installed */
           if (bds[ii].rev < evB_bds[zz].min_rev)
             {
	       fprintf (fd, "Board revision out of date. Board rev is %d, minimum req'd is %d for %s in Board %d. Head %d. TPA %d, %s\n", 
			        bds[ii].rev, evB_bds[zz].min_rev, EV_NS(evR_get_board_name(bds[ii].bd_type)),
                                bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
               if (tr_sw_test_program == EVa_TC_AS_GHOST)
                 {
                   ASSERT(FALSE);			/* force failure */
                   evC_print_bid_slice(bds[ii],ii);
                 }
	       bds[ii].error = TRUE;			/* flag error condition */
               status = FALSE;
             }
           else
             if (tr_sw_test_program == EVa_TC_AS_GHOST)
               ASSERT(TRUE);					/* force pass */

								/* do custom integrity tests */
         if (bds[ii].status == INSTALLED)			/* if board installed */
           if (evB_bds[zz].custom_ck != NULL)
             if (evB_bds[zz].custom_ck(bds,ii) != TRUE)
               {
                 if (tr_sw_test_program == EVa_TC_AS_GHOST)
                   {
                     ASSERT(FALSE);				/* force failure */
                     evC_print_bid_slice(bds[ii],ii);
                   }
                 bds[ii].status = NOT_INSTALLED;		/* remove so configuration generator won't use it */
	         bds[ii].error = TRUE;			/* flag error condition */
                 status = FALSE;
               }
           else
             if (tr_sw_test_program == EVa_TC_AS_GHOST)
               ASSERT(TRUE);					/* force pass */
      }
  fclose (fd);

  return(status);
}

/* *****************************************************************************
   Routine: evC_analog_board
   Purpose: Test category for a board installed in analog crate.
   ***************************************************************************** */

int32 evC_analog_board(evC_board_cat_t category)
{
  switch(category) {
#if MM
    case EVc_ANA_BINT:				/* analog bus interface */
    case EVc_ANALOG:				/* analog crate board */
    case EVc_DPS_BD:				/* power supply board */
    case EVc_PMU_BD:				/* pmu board */
    case EVc_PPMU_BD:				/* per pin pmu board */
    case EVc_PHIF_BD:				/* prober handler interface board */
    case EVc_VICD_BD:				/* prober / handler controller board */
    case EVc_WFDG_BD:				/* WFDG board */
    case EVc_POWER_BD:				/* power controller board */
      return(TRUE);
#endif
    default:
      return(FALSE);
  }
}



/* *****************************************************************************
   Routine: evC_check_baseline
   Purpose: Review the hardware config and establish the highest baseline level
            of the hardware based on the installed boards and the baseline
            definitions in the baseline file.
   ***************************************************************************** */
const int EVb_boardindex[] = {EVb_PECFX, 
			      EVb_PECHS, 
			      EVb_PECFX2, 
			      EVb_PECHV, 
			      EVb_FACFX,
			      EVb_TMBDFX_TMBD2_REFCLK,
			      EVb_TMBDFX_TMBD3_REFCLK,
			      EVb_TMBDFX_TMBD2_TMU_REFCLK,
			      EVb_TMBDFX_TMBD3_TMP_REFCLK,
			      EVb_TMBDFX,
			      EVb_TMBDFX_TMBD3,
			      EVb_TMBDFX_TMBD2_TMU,
			      EVb_TMBDFX_TMBD3_TMP,
			      EVb_TMBDFX_RIDR1,
			      EVb_TMBDFX_RIDR2,
			      EVb_TMBDFX_RIDR3,
			      EVb_TMBDFX_RIDR4,
};


struct evC_FailBaselineBds {
    int32 Rec;
    int32 Var;
    int32 Rev;
    int32 BibbRev;
    int32 regcap;
    int32 bdBibbRev;
    int32 bdregcap;
    int32 PerPin;
    int board_bl;
    int tester_bl;
    int found_hardwarebaseline; 
};

#define evC_FailBaselineBdSize (sizeof(evC_FailBaselineBds)/sizeof(int32))




/* *****************************************************************************
   Routine: evC_expand_bid_array
   Purpose: Unpack raw board ids and update the existing tester hardware config.
   ***************************************************************************** */

boolean evC_expand_bid_array(int32 tpa, evC_bid_array_t boards, evC_board_id_array_t bds)
{
  int32 ii = 0;
  int32 element = 0;
  int32 new_rev, new_serial_num, new_var;
  boolean config_ok = TRUE;	/* flags configuration errors : did not find a board */
  char filename[40];	/* configuration error messages file */
  FILE *fd;
  evC_board_types_t tmp_bd_type;
  evC_board_part_numbers part_num;  /* board part number */

  TR_DEBUG2(SYSTEM_CONFIG,BIT_0,0,"evC_expand_bid_array(0x%08X, 0x%08X);", boards, bds);

  /* open the configuration error message file just in case there are config errors */
  sprintf(filename, CONFIG_ERR_FILE"%d", tr_sp->tcid);
  fd = fopen (filename, "a+");
  tr_assert (fd != NULL);

  /* find the start of the section for the TPA in the board data array */
  while ((ii < MAX_BOARDS_PER_SYS) && (bds[ii].tpa != tpa)) {
      ii++;
  }

  tr_assert (ii < MAX_BOARDS_PER_SYS);	 /* error: TPA data not found */

  //added (bds[ii].reg != FIRST_REG) check into the while loop to prevent array 'boards' ABR error
  //removed the check from the 'else' case because we have it at the top level - yux 12/24/2003
  while ((ii < MAX_BOARDS_PER_SYS) && (bds[ii].tpa == tpa) && (bds[ii].reg != FIRST_REG)) {
    bds[ii].error = FALSE;		    /* default error condition */
    if (bds[ii].status != NOT_IN_CONFIG) {			/* update array for each board declared as in configuration */
      if ((boards[element].bid != EVb_BD_NOT_INSTALLED) && (boards[element].bid != 0xFFFFFFFF)) {
	bds[ii].status = INSTALLED;             /* TPA found a board, default to INSTALLED status */

	if (evC_analog_board(bds[ii].category)) /* determine the current board type */
	    EVc_LTX_BID_TYPE(boards[element].bid, tmp_bd_type, evC_board_types_t);
        else
	    tmp_bd_type = evC_get_board_id(boards[element].bid, bds[ii].reg);  /* may return a "NOT INSTALLED" board type */

	if (tmp_bd_type != bds[ii].bd_type) {   /* has the board type changed from the last time? */
	    fprintf (fd, "Board type has changed. Current board type is %s, previous type %s, Board %d. Head %d. TPA %d, %s\n", 
		     EV_NS(evR_get_board_name(tmp_bd_type)), EV_NS(evR_get_board_name(bds[ii].bd_type)),
		     bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
	    config_ok = FALSE;
	}
	bds[ii].bd_type = tmp_bd_type;         /* set the current board type */

	if (bds[ii].bd_type != EVb_BD_NOT_INSTALLED) {  /* an unknown board type may get through, don't process rev and serial number for it */
	   
	    if(bds[ii].bd_type == EVb_TLBD){   /*Identify that TLBD board is present and substitute 0 for the serialnumber,revision and variation in order to avoid confusion */
		 bds[ii].var = 0;
		 bds[ii].rev = 0;
		 bds[ii].serial_num = 0;
		 bds[ii].prefix = 0;
		 bds[ii].base = 0;
        
	    }
	    else {
            new_rev = evC_get_revision(boards[element].bid, bds[ii].reg);    /* get the current revision level */
	    if (override_rev)
	        if (new_rev < bds[ii].rev) {
		    fprintf (fd, "Board revision out of date. Board rev is %d - minimum from user_config is %d for %s in Board %d. Head %d. TPA %d, %s\n", 
			        new_rev, bds[ii].rev, EV_NS(evR_get_board_name(bds[ii].bd_type)),
                                bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
		    if (tr_sw_test_program == EVa_TC_AS_GHOST) {
		        ASSERT(FALSE);			/* force failure */
			evC_print_bid_slice(bds[ii],ii);
		    }
		    bds[ii].error = TRUE;			/* flag error condition */
		    config_ok = FALSE;
		}
	    bds[ii].rev = new_rev;    /* update the revision level */

	    new_var = evC_get_variation(boards[element].bid, bds[ii].reg);       /* get the current variation */
	    bds[ii].var = new_var;    /* update the variation */

	    new_serial_num = evC_get_serial_num(boards[element].bid, bds[ii].reg);       /* get the current serial number */
	    if (check_serial_nums)    /* compare current and previous serial numbers if requested */
	        if (bds[ii].serial_num != new_serial_num) {
		    fprintf (fd, "Board serial number change. Current S/N is %d, Previous S/N is %d for %s in Board %d. Head %d. TPA %d, %s\n", 
			 new_serial_num, bds[ii].serial_num, EV_NS(evR_get_board_name(bds[ii].bd_type)),
			 bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
 
		    bds[ii].error = TRUE;			/* flag error condition */
		    config_ok = FALSE;
		}

	    bds[ii].serial_num = new_serial_num;   /* update the serial number */
	    // }

	    /* update the board part number */
	   
	    part_num = evC_get_board_part_numbers (bds[ii].bd_type);
	    bds[ii].prefix = part_num.prefixNumber;
	    bds[ii].base = part_num.baseNumber;
	    }
	}
	else {
	    bds[ii].var = 0;
	    bds[ii].rev = 0;
	    bds[ii].serial_num = 0;
	    bds[ii].prefix = 0;
	    bds[ii].base = 0;
	}
      }
      else {
	/* TPA did not find a board as expected, report it and set its status to 'not installed' */
	if (config_ok) config_ok = FALSE;
	fprintf (fd, "Board expected in config was not found - Type %s, Category %s, Board %d, Head %d, TPA %d, %s\n", 
                         EV_NS(evR_get_board_name(bds[ii].bd_type)), EV_NS(evR_get_category(bds[ii].category)),
			 bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));

        if (tr_sw_test_program == EVa_TC_AS_GHOST)
          {
            ASSERT(FALSE);				/* force failure */
            evC_print_bid_slice(bds[ii],ii);
          }
	bds[ii].bd_type = evC_get_board_id(boards[element].bid, bds[ii].reg);        /* get and save the bogus board type */
	bds[ii].var = 0;        /* no variation */
	bds[ii].rev = 0;        /* no revision level */
	bds[ii].serial_num = 0; /* no serial number */
	bds[ii].prefix = 0;
	bds[ii].base = 0;
	bds[ii].status = NOT_INSTALLED;
	bds[ii].error = TRUE;	/* flag error condition */
      }

      TR_DEBUG5(SYSTEM_CONFIG, BIT_8, FALSE, " bd_type = %d (%s) - pin %d, rev %d, - %s", bds[ii].bd_type, evR_get_board_name(bds[ii].bd_type), bds[ii].instance, bds[ii].rev, evR_get_category(bds[ii].category));
    } else {
        /* board was marked as NOT_IN_CONFIG, was a board really found? */
        if ((boards[element].bid != EVb_BD_NOT_INSTALLED) && (boards[element].bid != 0xFFFFFFFF)) {

            if (evC_analog_board(bds[ii].category))
                EVc_LTX_BID_TYPE(boards[element].bid, tmp_bd_type, evC_board_types_t);
            else
                tmp_bd_type	= evC_get_board_id(boards[element].bid, bds[ii].reg);

            if ((tr_sp->execute_mode == EVx_USING_HW) && (evR_valid_bd_type(tmp_bd_type))){
                /* TPA found a valid board, update the hardware configuration board array */
                bds[ii].status = AVAILABLE;
                //		    bds[ii].error = TRUE;
                bds[ii].bd_type = tmp_bd_type;
                bds[ii].var	= evC_get_variation(boards[element].bid, bds[ii].reg);    /* update the variation */
                bds[ii].rev	= evC_get_revision(boards[element].bid, bds[ii].reg);    /* update the revision level */
                bds[ii].serial_num = evC_get_serial_num(boards[element].bid, bds[ii].reg);   /* update the serial number */

                /* get the board part number */
                part_num = evC_get_board_part_numbers (bds[ii].bd_type);
                bds[ii].prefix = part_num.prefixNumber;
                bds[ii].base = part_num.baseNumber;

                fprintf (fd, "Board NOT expected in config was found - Type %s, Category %s, Board %d, Head %d, TPA %d, %s\n", 
                         EV_NS(evR_get_board_name(bds[ii].bd_type)), EV_NS(evR_get_category(bds[ii].category)),
                         bds[ii].instance+1, bds[ii].head+1, bds[ii].tpa, EV_NS(ev_reg_name_to_name(bds[ii].reg)));
 
                config_ok = FALSE;
            }
        }
    }
    element++;
    ii++;
  }

  fclose (fd);	/* close the error reporting file */

  return (config_ok);	/* return the config compare status of 'found to expected' */
}

