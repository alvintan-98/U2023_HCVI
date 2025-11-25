/* *****************************************************************************
    Copyright (C) LTX 1994.  All rights reserved.

    File: sys_config_util.cxx

    Created: Vincent A. Schommer,  Date 10-25-94

    Purpose: Routines to support physical config structures.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      10-26-94  vas  Extracted routines from "physical_config.cxx", "tester_config.cxx"
                       and "board_ids.cxx".
      03-16-95  vas  Updated evC_get_dpm_size() for VMOD_4M and VMOD_8M
      09-01-95  vas  Corrected array size of bd_types[] in evC_head_type() (SPR 2008)
      09-14-95  vas  Added evR_get_tester_sim_file()
      12-27-95  vas  Revised for ASPU-HR board
      02-02-96  vas  Added code to evC_get_cbit_index()
      05-10-96  MED  Added Delta/STE and Delta50D boards.
      12-05-96  vas  Added code for DeltaNT memory size (SPR LTXtr08407)
      12-10-96  vas  Revised code for DeltaNT configuration (SPR LTXtr08407)
      12-12-96  vas  Revised evC_get_dpm_size() for DeltaNT (SPR LTXtr08407)
      12-19-96  vas  Revised for Delta NT (SPR LTXtr08407)
      01-30-97  vas  Fixed FARMNT DPM size determination for Delta NT (SPR LTXtr08407)
      02-24-97  vas  Revised conditional compile directive
      07-21-97  vas  Removed preliminary conditional compile symbol for Delta NT (SPR LTXtr12059)
      12-05-97  vas  Revised DPM memory size determination for DNT (SPR LTXtr12096)
      07-06-98  vas  Corrected CPM/DWSM memory size determination for DNT (SPR LTXsj21746)
      07-07-98  vas  Corrected DPM memory size determination for low dash level DNT boards (SPR LTXsj21809)
      07-31-98  vas  Revised for PECHF board (SPR LTXsj22352)
      09-22-98  vas  Added temporary code to set DPM size based on test program needs (SPR LTXun00400)
      10-02-98  vas  Revised temporary code to set DPM size based on FARMNT rev level (SPR LTXun00400)
      11-12-98  vas  Fusion HF board type revision (SPR LTXun00454)
      11-18-98  vas  Added CTMU to Fusion HF configuration (SPR LTXun00529)
      11-19-98  vas  Added #ifdef PHASE_EXEC_LIB for CTMU object (SPR LTXun00529)
      12-02-98  vas  Added evC_check_pattern_controller() (SPR LTXun01461)
      12-03-98  vas  Revised evC_process_pins() to correctly process PEC board IDs (SPR LTXun01512)
      12-11-98  vas  Deleted temporary code to set DPM size based on test program needs (SPR LTXun01665)
      12-22-98  vas  Corrected CTMU code to not be executed by the ConfigTool (SPR LTXun00529)
      01-26-99  vas  Deleted all code to set DPM size to 4M (SPR LTXun02281)
      05-25-99  vas  Added EVb_HSDC (SPR LTXun04326)
      06-02-99  vas  Added FARM to HSDC mapping (SPR LTXun04326)
       9- 9-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)
      11-24-99  vas  Revised FARM to HSDC mapping (SPR LTXun07896)
      02-15-00  vas  Update for hardware licensing (SPR LTXun08265)
      03-31-00  aday Added the CTMUX
      04-17-00  vas  Update VX500 DPM to 64M (SPR LTXun10607)
      06-23-00  vas  Revised to check for hardware licensing of DPM depth(SPR LTXun08265)
      07-07-00  dlr  Added evRFP InitializeResource(SPR LTXun11982)
      09-01-00  vas  Added hardware licensing for VX500 (SPR LTXun12883)
      10-02-00  aday Added CTMU
      11-05-00  bs   Added test for CTMU.  If one exists, call allocateTmu() (SPR LTXun05011).
      01-07-01  vas  Revised call of find_IU_in_synchro_IU_Array() (SPR LTXun14920)
      02-27-01  vas  Revised for VX4 hardware config (SPR LTXun15284)
      07-09-01  yux  Changed timeout for dpro boards to be 60 seconds instead of
                     200 seconds
      02-25-02  jvf  SPR LTXun19945 - Added InitializeResource for evDIGHR
      03-01-02  jvf  SPR LTXun19945 - Added InitializeResource for evAWGHR
      12-19-02  vas  Revised for pin expansion to 2048 pins (SPR LTXun23525)
      08-09-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)
      06-12-27  crk  Added InitializeResource for evQTMU
   ************************************************************************************************* */
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rtus_stubs.h>
#include <tester_struct.h>
#include <TestProg_TRIL.hxx>
#include "object_load.hxx"
#include "dev/UTLResourceManager.h"


#if defined( PHASE_EXEC_LIB )


#endif

#if PHASE_EXEC_LIB
#include <synchro_config.h>
extern boolean tpa_read_digital_bds;
#endif

//move Jeff's debug flag local from sunchro_util.hxx
#define JEFF_DEBUG1 getenv("JEFF_DEBUG1")
#define JEFF_DEBUG2 getenv("JEFF_DEBUG2")
#define JEFF_DEBUG3 getenv("JEFF_DEBUG3")

#define EVc_MAX_BUFF 4
#define EVc_BUFF_SIZE 96
#define FIRST_HVDP_TH_SLOT 32
#define PINS_PER_HVDP_CARD 8    

static int32 evC_buff_ptr = 0;
static char buff[EVc_MAX_BUFF][EVc_BUFF_SIZE];
extern int ev_i_am_ghost;
extern const int MAX_DPS_CONTROLLERS;

extern "C" void InitPatternMem( unsigned short thd );




/* ***************************************************************************** */

/* ***************************************************************************** */


/* *****************************************************************************
   Routine: evR_get_category
   Purpose: Get ASCII representation of board category.
   ***************************************************************************** */

const char *evR_get_category(evC_board_cat_t category)
{
#if defined(PHASE_EXEC_LIB)
  int32 ii = 0;

  while (evC_categories[ii].category != EVc_NEW_BD)
    {
      if (evC_categories[ii].category == category)
        return(evC_categories[ii].name);
      ii++;
    }
  sprintf(buff[evC_buff_ptr%EVc_MAX_BUFF],"UNKNOWN board base type (code = 0x%X)",category);
  return(buff[evC_buff_ptr++%EVc_MAX_BUFF]);
#else
  category = category;
  return NULL;
#endif
}

/* *****************************************************************************
   Routine: evR_get_board_name
   Purpose: Get ASCII representation of board name from board_id.
   ***************************************************************************** */

const char *evR_get_board_name(evC_board_types_t bd_type)
{
#if defined(PHASE_EXEC_LIB)
  int32 ii = 0;

  while (evB_bds[ii].bd_type != EVb_LAST_BOARD)
    {
      if (bd_type == evB_bds[ii].bd_type)
        return(evB_bds[ii].bd_name);
      ii++;
    }
  sprintf(buff[evC_buff_ptr%EVc_MAX_BUFF],"UNKNOWNBD(code=0x%X)",bd_type);
  return(buff[evC_buff_ptr++%EVc_MAX_BUFF]);
#else
  bd_type = bd_type;
  return NULL;
#endif
}


/* *****************************************************************************
   Routine: evR_valid_bd_type
   Purpose: Check for a known board type from board_id.
   ***************************************************************************** */

boolean evR_valid_bd_type(evC_board_types_t bd_type)
{
#if defined(PHASE_EXEC_LIB)
  int32 ii = 1;  /* skip EVb_BD_NOT_INSTALLED */

  while (evB_bds[ii].bd_type != EVb_LAST_BOARD)
    {
      if (bd_type == evB_bds[ii].bd_type)
	  return(TRUE);
      ii++;
    }
#else
  bd_type = bd_type;
#endif  

  return(FALSE);   /* valid board type was not found */
}
/* *****************************************************************************
   Routine: evC_head_type
   Purpose: Get head_type enumeration.
   ***************************************************************************** */


// WARNING: the size must be the same as max value returned by evC_pe_bd_type()
const int NUM_PE_BD_TYPES = 13;

int32 
evC_head_type (tester_config_struct * cf, int32 thd)
{
    int32 ii, used_index = 0;
    int32 bd_types[NUM_PE_BD_TYPES];    /* WARNING: the size must be the same as max value returned by evC_pe_bd_type() */
    int32 boards_used = 0;
    int32 used = -1;

    for (ii = 0; ii < NUM_PE_BD_TYPES; ii++)
	bd_types[ii] = 0;

    for (ii = 0; ii < MAX_TESTER_PINS / PINS_PER_PE; ii++)
	if (cf -> head[thd].pe_type[ii])	/* if board is installed */
	    bd_types[evC_pe_bd_type (cf -> head[thd].pe_type[ii])]++;

    for (ii = 0; ii < NUM_PE_BD_TYPES; ii++) {
	if (bd_types[ii] > 0)
	    boards_used++;	       /* need to look for multiple uses */

	if (bd_types[ii] > used) {
	    used = bd_types[ii];
	    used_index = ii;
	}
    }

    switch (used_index) {
    case 1:
	cf -> head[thd].head_type = EVc_PE_HF;
	break;
    case 2:
	cf -> head[thd].head_type = EVc_PE_CT;
	break;
    case 3:
	cf -> head[thd].head_type = EVc_PE_VX;
	break;     
    case 4:
	cf -> head[1].head_type = EVc_JPEC;
	break;    
    case 5:
	cf -> head[thd].head_type = EVc_CPEC;
	break;
    case 6:
	cf -> head[1].head_type = EVc_PE_VX;
	break;    
    case 7:
	cf -> head[thd].head_type = EVc_JPEC;
	break;
    case 8:
	cf -> head[thd].head_type = EVc_PECFX;
	break;
    case 9:
	cf -> head[thd].head_type = EVc_PECFX2;
	break;
    case 10:
	cf -> head[thd].head_type = EVc_PECHS;
	break;
    case 11:
	cf -> head[thd].head_type = EVc_PECFXHV;
	break;
    default:
	cf -> head[thd].head_type = EVc_PE_HF;
	break;
    }

//     if (boards_used > 1)
// 	for (ii = 0; ii < MAX_TESTER_PINS / PINS_PER_PE; ii++)
// 	    if (cf -> head[thd].pe_type[ii])	/* if board is installed */
// 	      if (evC_pe_bd_type (cf -> head[thd].pe_type[ii]) != used_index)
// 		    tr_error_handler (ERR_EVERROR, SYSTEM_CONFIG, ERR_TR, "RTUS_BOARD_MIX", 0, __FILE__, __LINE__,
// 			       (ii * PINS_PER_PE), evR_get_head_type (cf -> head[thd].head_type),
// 				      evR_get_board_name (cf -> head[thd].pe_type[ii]));
    return (TRUE);
}

/* *****************************************************************************
   Routine: evC_pe_bd_type
   Purpose: Check PE type and determine flag index.
   ***************************************************************************** */
static boolean ToddKludgeFlag = TRUE;

int32 evC_pe_bd_type (evC_board_types_t bd_type)
{
   // WARNING: if the max return value is changed, update const NUM_PE_BD_TYPES in evC_head_type()
    switch (bd_type) {
        case EVb_PECHF:
        case EVb_PECHV:
        case EVb_HSDC:
	  return (1);
        case EVb_PECCT:
	  return (2);
        case EVb_PECVX:
	  return (3);
        case EVb_JPEC:
	  return (4);
        case EVb_CPEC:
	  return (5);
        case EVb_PECVX_GTO:
	  return (6);
        case EVb_JPEC_GTO:
	  return (7);
	case EVb_PECVX_GTO_PIN:
	case EVb_JPEC_GTO_PIN:  
	  return (8);  
        case EVb_PECFX: 
	  return (9);
        case EVb_PECFX2:
	  return (10);
        case EVb_PECHS:
	  return (11);
        case EVb_PECFXHV:
	  return (12);
        case EVb_HSIO:
	  return (13);
// WARNING: if the max return value is changed, update const NUM_PE_BD_TYPES in evC_head_type()

        default: 
	// This is a work around added by Todd K. So that a default config is jammed in place.
	if ( ToddKludgeFlag )
	    {   // This only happens once
		EV_WARNING1 (FALSE, "Unknown board type %d passed to evC_pe_bd_type() Jamming to FusionHF P.E.", bd_type);
		ToddKludgeFlag = FALSE;
	    }
	return (1);
    }
}

/* *****************************************************************************
   Routine: evC_find_position
   Purpose: find first board of type in board id array.
   ***************************************************************************** */

int32 
evC_find_position (evC_board_id_array_t bds, int32 tpa_offset, int32 tpa, evC_board_cat_t category, int32 thd)
{
    int32 position = tpa_offset;

    while ((bds[position].reg != 0) && (position < MAX_BOARDS_PER_SYS)) {
	if ((category == bds[position].category) && (thd == bds[position].head) && (tpa == bds[position].tpa))
	    return (position);
	position++;
    }
    return (0);
}

int32 
evC_find_position2 (evC_board_id_array_t bds, int32 tpa_offset, int32 tpa, evC_board_cat_t category, int32 thd)
{
    int32 position = tpa_offset;

    while ((bds[position].reg != 0) && (position < MAX_BOARDS_PER_SYS)) {
	if ((category == bds[position].category) && (thd == bds[position].head) && (tpa == bds[position].tpa))
	    return (position);
	position++;
    }
    return -1;
}


/* *****************************************************************************
   Routine: evC_process_pins
   Purpose: Process pin information.
   ***************************************************************************** */

/* This routine is used to take the bds array from tester struct and create a
new array that is sorted by the expected tester configuration, in contiguous
form. Most of the routines in this file expect the latter from the configuration.
If the SystemFile is hand edited, it is possible that there will be holes in
the tester struct data structure. */

struct evC_expected_bd {
    reg_names reg;
    evC_board_cat_t cat;
    int32 head;
    int32 num;
    int32 per_bd;
} ;
static const int PINS_PER_VXBUF = 256;
static const int FX1_NUM_BD_TYPES = 3;

static int evC_HSIO_digital_equivs[] = {
	6, 		// P13 HSIO 0 - 7 is in same slot at digital board 6
	7,		// P21 HSIO 0 - 7 is in same slot at digital board 7
	14,		// P45 HSIO 0 - 7 is in same slot at digital board 14
	15,		// P53 HSIO 0 - 7 is in same slot at digital board 15
	22,		// P77 HSIO 0 - 7 is in same slot at digital board 22
	23,		// P85 HSIO 0 - 7 is in same slot at digital board 23
	30,		// P109 HSIO 0 - 7 is in same slot at digital board 30
	31		// P117 HSIO 0 - 7 is in same slot at digital board 31
};

static evC_expected_bd  FX1_evC_expected_cf[FX1_NUM_BD_TYPES] = {
  { PEXBID,   EVc_PIN_ELRF,        0,     64,   PINS_PER_PE },  
  { FACBID,   EVc_DIGITAL_BD,      0,      1,   MAX_TESTER_PINS},
  { TMBBID,   EVc_DIGITAL_BD,      0,      1,   MAX_TESTER_PINS},
};  // HELP: need to fix PINS_PER_PE to be run time. - sandeep

#if defined(PHASE_EXEC_LIB)
static void evC_transfer_installed_hsio(evC_board_id_array_t bds, int32 tpa, int32 toff)
{
		// The HSIO has separate records in bds array which do not end up in the pe_type configuration
		// defined in user_config.h. We need to indicate to the TPA where valid HSIO boards are installed
		// in terms of the digital slots that they inhabit. This function looks for installed HSIO boards
		// and transfers their information into the appropriate digital slots that they inhabit so the
		// user config has a record of their existence.
    int dpos = evC_find_position2(bds, toff, tpa, EVc_PIN_ELRF, 0);
    int hpos = evC_find_position2(bds, toff, tpa, EVc_PIN_EL_A1, 0);
    if ((dpos >= 0) && (hpos >= 0)) {
	for (int zz = 0; zz < 8; zz++) {
	    if ((bds[hpos + zz].category == EVc_PIN_EL_A1) && (bds[hpos + zz].head == 0) && (bds[hpos + zz].status == INSTALLED)) {
	    	int bd_num = bds[hpos + zz].instance;
		if ((bd_num >= 0) && (bd_num < 8)) {
		    int dig_slot = dpos + evC_HSIO_digital_equivs[bd_num];
		    if (bds[dig_slot].status != INSTALLED) {			// shouldn't happen but inventory can be messed with
		    	bds[dig_slot].reg = bds[hpos + zz].reg;
		    	bds[dig_slot].category = bds[hpos + zz].category;
		    	bds[dig_slot].bd_type = bds[hpos + zz].bd_type;
		    	bds[dig_slot].var = bds[hpos + zz].var;
		    	bds[dig_slot].rev = bds[hpos + zz].rev;
		    	bds[dig_slot].prefix = bds[hpos + zz].prefix;
		    	bds[dig_slot].base = bds[hpos + zz].base;
		    	bds[dig_slot].status = bds[hpos + zz].status;
		    }
		}
	    }
	}
    }
}
#endif // PHASE_EXEC_LIB

void evC_Fluff_Bds (int32 tpa, int32 toff, evC_board_id_array_t bds, evC_board_id_struct_t *Bds)
{
    int offs = 0;
    char processed[MAX_BOARDS_PER_SYS];
    memset (processed, char (0), sizeof (processed));
				/* Process all the major board types */

    for (int rnum = 0; rnum < FX1_NUM_BD_TYPES; rnum++) {
     int zz = 0;
	for ( zz = 0; zz < FX1_evC_expected_cf[rnum].num; zz++) {
	    Bds[offs + zz] = evC_board_id_struct_t ();		/* Initialize all the records */
	    Bds[offs + zz].reg = FX1_evC_expected_cf[rnum].reg;
	    Bds[offs + zz].category = FX1_evC_expected_cf[rnum].cat;
	    Bds[offs + zz].head = FX1_evC_expected_cf[rnum].head;
	    Bds[offs + zz].instance = zz;
	    // Check for the board type and if it is FX2/PECHS then multiply FX1_evC_expected_cf[rnum].per_bd by 2 =====>> TEMPNT
	    if((bds[offs + zz].bd_type == EVb_PECFX2) || (bds[offs + zz].bd_type == EVb_PECHS))
		Bds[offs + zz].chnls_per_bd = (FX1_evC_expected_cf[rnum].per_bd) * 2; // There are 32 channels on this board
	    else
		Bds[offs + zz].chnls_per_bd = FX1_evC_expected_cf[rnum].per_bd;		
	    Bds[offs + zz].status = NOT_IN_CONFIG;
	}
	int pos = evC_find_position2 (bds, toff, tpa, FX1_evC_expected_cf[rnum].cat, FX1_evC_expected_cf[rnum].head);
	if (pos >= 0) {
	    for (zz = 0; zz < FX1_evC_expected_cf[rnum].num; zz++) {
		if ((bds[pos + zz].category == FX1_evC_expected_cf[rnum].cat) && (bds[pos + zz].head == FX1_evC_expected_cf[rnum].head)) {
		    int bd_num = bds[pos + zz].instance;
		    if ((bd_num >= 0) && (bd_num < FX1_evC_expected_cf[rnum].num))
			Bds[offs + bd_num] = bds[pos + zz];
		    processed[pos + zz] = 1;
		}
	    }
	}
	offs += FX1_evC_expected_cf[rnum].num;
    }
//    int hpos = evC_find_position2(bds, toff, tpa, EVc_PIN_EL_A1, 0);
//printf("Looking for HSIO - offset = %d\n", hpos);
//    if (hpos >= 0) {
//	for (int zz = 0; zz < 8; zz++) {
//printf("%d: cat %d, head %d, tpa %d, instance %d, chnls_per_bd %d, bd_type %d, status %d, slot %d, error %d\n",
//	zz, bds[hpos + zz].category, bds[hpos + zz].head, bds[hpos + zz].tpa, bds[hpos + zz].instance, bds[hpos + zz].chnls_per_bd, bds[hpos + zz].bd_type, bds[hpos + zz].status, bds[hpos + zz].slot, bds[hpos + zz].error);
//	    if ((bds[hpos + zz].category == EVc_PIN_EL_A1) && (bds[hpos + zz].head == 0) && (bds[hpos + zz].status == INSTALLED)) {
//	    	int bd_num = bds[hpos + zz].instance;
//		if ((bd_num >= 0) && (bd_num < 8)) {
//		    int dig_slot = evC_HSIO_digital_equivs[bd_num];
//		    Bds[dig_slot] = bds[hpos + zz];
//		    processed[hpos + zz] = 1;
//		}
//	    }
//	}
//    }
				/* catch all the boards that are left */
    for (int ii = 0; ii < MAX_BOARDS_PER_SYS; ii++) {
	if (processed[ii] == 0) {
	    Bds[offs++] = bds[ii];
	    if (offs >= MAX_BOARDS_PER_SYS)		/* Don't over-run the array */
		break;
	}
    }
}


evC_PinResourceType evC_DigitalResType(evC_board_id_array_t Bds, int ii){

    if((Bds[ii].bd_type == EVb_PECVX_GTO) || (Bds[ii].bd_type == EVb_JPEC_GTO))
	return EVc_HiddenLogicPin;
    if((Bds[ii].bd_type == EVb_PECVX_GTO_PIN) || (Bds[ii].bd_type == EVb_JPEC_GTO_PIN)){
	if(((Bds[ii - 16].bd_type == EVb_PECVX_GTO) &&  (Bds[ii - 16].status == INSTALLED)) || 
	   ((Bds[ii - 16].bd_type == EVb_JPEC_GTO) &&  (Bds[ii - 16].status == INSTALLED)))
	    return EVc_SerDesLoopBack;
	else
	    return EVc_SerDesLoopBackNDC;
    }
    if(Bds[ii].bd_type == EVb_PECHS)
	return EVc_HighSpeedPin;

    return EVc_LogicPin;
}

static bool InitResField(int start, int stop)
{
    return true;

    UTL_RESOURCE_MANAGER* RM = UTL_RESOURCE_MANAGER::instance();
    for (int ii = start; ii <= stop; ii++)
	{
		//	RM->SetLegacyResourceType(ii, EVc_NoPinResource);
	}
    return true;
}

void 
evC_process_pins (int32 tpa, struct tester_config_struct * cf, evC_board_id_array_t Bds, int32 tpa_offset)
{   // this does a regular initialize, i.e. what's done by calling InitializeResource()
    UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();

    int32 ii, zz, hd; /* general purpose loop counters */
    int32 tpin;          /* tester pin instance per TPA (0...PINS_PER_TPA-1) */
    boolean first_FX2_board = false;
    evC_board_id_struct_t bds[MAX_BOARDS_PER_SYS];

#if defined(PHASE_EXEC_LIB)
    if(tpa_read_digital_bds)
      evC_Fluff_Bds (tpa, tpa_offset, Bds, bds);
    else
      for(ii = 0;ii<MAX_BOARDS_PER_SYS; ii++)
	bds[ii] = Bds[ii];
    evC_transfer_installed_hsio(bds, tpa, tpa_offset);
#else
     evC_Fluff_Bds (tpa, tpa_offset, Bds, bds);
#endif


    int32 head_1 = evC_find_position (bds, tpa_offset, tpa, EVc_PIN_ELRF, 0);
    int32 head_2 = evC_find_position (bds, tpa_offset, tpa, EVc_PIN_ELRF, 1);
    int32 p_ref = evC_find_position (bds, tpa_offset, tpa, EVc_PIN_ELRF, 0);
    int32 format = evC_find_position (bds, tpa_offset, tpa, EVc_FARM_BD, 0);
    int32 response = format;
    int32 apgn = 0;
    int32 apgm = 0;
    int32 qbint = evC_find_position (bds, tpa_offset, tpa, EVc_DIGITAL_BIF, 0);
    int32 cpm = format;                                                        /* DPM and CPM are on the FARM board */
    int32 dpm = format;
    int32 dps = evC_find_position (bds, tpa_offset, tpa, EVc_SYNCHRO_BD, 0);
    bool not_done = true;

    for (ii = 0; ii < MAX_QUAD; ii++)
       cf -> quad_used[ii] = FALSE;

    // Create Segment COnfig object to fill in default segment boards
    ev_SegmentConfig install_brd_config;
    EV_CURTP -> ZapSystemTestChAttr ();	// Clear the system level PinAttr information. It gets updated via SetTesterChannelAttr () calls below

    int fx2_last_channel_hd1 = FX1_MAX_TESTER_PINS; 

    for (ii = 0; ii < MAX_TESTER_PINS_LIMIT / PINS_PER_PE; ii++) {

        /****************************************************************************************
        *  For each PE card, check the presence of channel resources and set the pin usage      *
        *  for each tester channel: Tester channels on Fusion PE cards are sequential on        *
        *  each card, sixteen or thirty two channels per card depending on the type of card.    *
        ****************************************************************************************/
	cf->FXSlot32ModeChanMap[ii] = FALSE;
	for (zz = 0; zz < PINS_PER_PE; zz++) { 
	    tpin = ii * PINS_PER_PE + zz;
	    int channel = (tpa * PINS_PER_TPA) + tpin;
	    cf -> FX_BoardChan_Map[channel] = EVb_BD_NOT_INSTALLED;
	}

        /* process pins for head 1 */
	if (bds[head_1 + ii].status == INSTALLED) {	/* head 1 PE present */
	    install_brd_config.Set (ii);  // fill segment config for boards that are present.
	    evC_PinResourceType BoardType = evC_DigitalResType (bds, ii); // definitely not a good idea to pass bds every time but required
	                                                                  // to look back for companion PEC
			int dpResource = UtlResourceManager->GetResourceType( "DP" );
            for (zz = 0; zz < PINS_PER_PE; zz++) { 
		tpin = ii * PINS_PER_PE + zz;
                if (bds[format + tpin / PINS_PER_PC].status == INSTALLED) {
		    evC_board_types_t board_type = bds[format + tpin / PINS_PER_PC].bd_type; // Get the board type
		    // Need Attributes and pin channel map for PEC cards.
		    if((board_type == EVb_PECFX) || (board_type == EVb_PECHS) || (board_type == EVb_PECFXHV) || (board_type == EVb_PECFX2)){
			int channel = (tpa * PINS_PER_TPA) + tpin;

			if (not_done)
			    not_done = InitResField(tpa * PINS_PER_TPA, (tpa + 1) * PINS_PER_TPA);
			int instance = UtlResourceManager->GetResource( dpResource, channel );
			bool known_pecfx_board = false;
			evAttrFlags TestChAttrFlag = evAttr_InvalidFlag;
			switch (board_type) {
			case EVb_PECFX:   known_pecfx_board = true; TestChAttrFlag = evAttr_PECFX; break;
			case EVb_PECFXHV: known_pecfx_board = true; TestChAttrFlag = evAttr_PECHV; break;
			case EVb_PECHS:   known_pecfx_board = true; TestChAttrFlag = evAttr_PECHS; break;
			case EVb_PECFX2:  known_pecfx_board = true; TestChAttrFlag = evAttr_PECHD; break;
			}
			cf -> FX_BoardChan_Map[channel] = board_type; // Map tester channel to BoardType
			evTestChAttr TestChAttrObj (TestChAttrFlag);
			if (known_pecfx_board == true) {
			    EV_CURTP -> SetTesterChannelAttr (channel, TestChAttrObj);
			}
			if(board_type == EVb_PECFX2){ 
			    int fx2_other_channel = channel + FX1_MAX_TESTER_PINS;
				int other_instance = UtlResourceManager->GetResource( dpResource, fx2_other_channel );
			    cf -> FX_BoardChan_Map[fx2_other_channel] = board_type;
			    first_FX2_board = TRUE;
			    if (known_pecfx_board == true) {
				EV_CURTP -> SetTesterChannelAttr (fx2_other_channel, TestChAttrObj);
			    }
 			    fx2_last_channel_hd1 = fx2_other_channel; // This will be used to fill pin_used feild for FACB and other following cards.
			}
		    } 
		    else if(board_type != EVb_HSIO) {
			if (not_done)
			    not_done = InitResField(tpa * PINS_PER_TPA, (tpa + 1) * PINS_PER_TPA);
				int instance = UtlResourceManager->GetResource( dpResource, fx2_last_channel_hd1 );
			fx2_last_channel_hd1++;
		    }
		} // if (bds[format + tpin / PINS_PER_PC].status == INSTALLED) {
	    }
	}  /* end 'if' head 1 PE present */
    }  /* end 'for' all PE cards */

    if ( !(first_FX2_board) ) {
        cf->max_digital_pins = Config_Pins;
	MAX_TESTER_PINS = Config_Pins;
    }
   
    // Fill in the hsio board channel map.
    for (int chnl=0; chnl < EV_HSIO_MAX_CHANNEL; ++chnl) {
	cf -> HSIO_BoardChan_Map[chnl] = EVb_BD_NOT_INSTALLED;
	int firstHsio = (FX1_MAX_TESTER_PINS / PINS_PER_PE);
	int bdIndex = firstHsio + (chnl / EV_HSIO_CHANNELS_PER_BRD);
	if (bds[bdIndex].status == INSTALLED) {
	    evC_board_types_t bd_type = bds[bdIndex].bd_type; // Get the board type
	    if (bd_type == EVb_HSIO) {  // it should!
		cf -> HSIO_BoardChan_Map[chnl] = EVb_HSIO;
		//std::cerr << "Mapped an HSIO pin at chnl " << chnl << std::endl; // Debug
	    }
	}
    }

    //Update the cage, board in cage for installed board in  the system
    ev_ts->TesterHWConfig.SetInstalledDigitalCages(bds);

    // Update the TestProg for the installed boards in the system
    ev_SegmentConfig &TestProgInstalledBoardConfig = EV_CURTP -> GetInstalledBoardConfig ();
    TestProgInstalledBoardConfig = install_brd_config;
    // Send segment config data to Segment Object
    for (ii=0; ii < EV_NUM_DEFAULT_SEGMENT_NAMES; ii++) {
	EV_SegmentObj *segobj = EV_CURTP -> Stage2 () -> GetSegmentObj (ii, TRUE);
	if (segobj != NULL) {
	    install_brd_config.SetVirtualSegmentID (ii);
	    segobj -> AddSegmentTriggerBrds(install_brd_config);
	}
    }
        for (ii = 0; ii < MAX_TESTER_PINS / PINS_PER_PE; ii++) {
	if ((bds[head_1 + ii].status == INSTALLED) && (bds[head_1 + ii].category == EVc_PIN_ELRF))
	    cf -> head[0].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = bds[head_1 + ii].bd_type;
	else if ((bds[head_1 + ii].status == INSTALLED) && (bds[head_1 + ii].category == EVc_PIN_EL_A1 ))
	     cf -> head[0].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = bds[head_1+ ii].bd_type;
	else if ((bds[head_1 + ii].status == INSTALLED) && (bds[head_1 + ii].category == EVc_PIN_EL_A2))
	     cf -> head[0].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = bds[head_1+ ii].bd_type;
	else
	    cf -> head[0].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = EVb_BD_NOT_INSTALLED;

	if ((bds[head_2 + ii].status == INSTALLED) && (bds[head_2 + ii].category == EVc_PIN_ELRF))
	    cf -> head[1].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = bds[head_2 + ii].bd_type;
	else if ((bds[head_2 + ii].status == INSTALLED) && (bds[head_2 + ii].category == EVc_PIN_EL_A1))
	     cf -> head[1].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = bds[head_2 + ii].bd_type;
	else if ((bds[head_2 + ii].status == INSTALLED) && (bds[head_2 + ii].category == EVc_PIN_EL_A2))
	     cf -> head[1].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = bds[head_2 + ii].bd_type;
	else
	    cf -> head[1].pe_type[(tpa * (PINS_PER_TPA / PINS_PER_PE)) + ii] = EVb_BD_NOT_INSTALLED;
    }

    for (hd = 0; hd < MAX_TEST_HEAD; hd++)	/* get head type */
	evC_head_type (cf, hd);

    int  startOfSDPS_Res = OVI1;  // SDPS resources start at DPS1
    int  dpsPinUsedOffset = 0;    // offset in pin_used past the zz position
    int  cnt;

#define  MAX_DPS_SOURCE_BOARDS  (MAX_SOVI + MAX_SVI16 + MAX_SVI16B + MAX_HCOVI)   // 32 OVI and 32 VI16 boards
    
    // look at each of the DPS boards in the bds array
    for (ii = dps; ii < dps + MAX_DPS_SOURCE_BOARDS; ii++) {    // not counting DPS controllers
       cnt = 0;

       // determine which Synchro DPS board type
       if (bds[ii].bd_type == EVb_SOVI) 
          dpsPinUsedOffset = DPS_PER_SOVI * bds[ii].instance;
       else if(bds[ii].bd_type == EVb_SVI16) 
	   dpsPinUsedOffset = ((MAX_SOVI * DPS_PER_SOVI) + (DPS_PER_SVI16 * bds[ii].instance));
       else if(bds[ii].bd_type == EVb_SVI16B) 
	   dpsPinUsedOffset = ((MAX_SOVI * DPS_PER_SOVI) +  (MAX_SVI16 * DPS_PER_SVI16 ) + (DPS_PER_SVI16B * bds[ii].instance));
       else if(bds[ii].bd_type == EVb_HCOVI)
	   dpsPinUsedOffset = ((MAX_SOVI * DPS_PER_SOVI) +  (MAX_SVI16 * DPS_PER_SVI16) + (MAX_SVI16B * DPS_PER_SVI16B) + (DPS_PER_HCOVI * bds[ii].instance));
       
       
       TR_DEBUG1 (SYSTEM_CONFIG, BIT_1, FALSE, "evC_process_pins: dpsPinUsedOffset = %d\n", dpsPinUsedOffset);
       if (bds[ii].status == INSTALLED) {
          while (cnt < bds[ii].chnls_per_bd) {   // chnls_per_bd equals DPS channels per (controller) board
             TR_DEBUG1 (SYSTEM_CONFIG, BIT_1, FALSE, "evC_process_pins: pin_used[%4d] = EVc_DPSPin\n", startOfSDPS_Res+dpsPinUsedOffset);
             cnt++;  // next DPS/channel
             dpsPinUsedOffset++;
          }
       } else {   // not INSTALLED
          while (cnt < bds[ii].chnls_per_bd)  {
             TR_DEBUG1 (SYSTEM_CONFIG, BIT_1, FALSE, "evC_process_pins:pin_used[%4d] = EVc_NoPinResource\n", startOfSDPS_Res+dpsPinUsedOffset);
             cnt++;
             dpsPinUsedOffset++;
          }
       }  // else
    }  // for( ii )

    // TEMPNT -HELP:  Can we use FX2 board in FX1 mode also????? - sandeep
    for (ii = dpm; ii < dpm + (MAX_TESTER_PINS/ PINS_PER_DPM); ii++) {	/* get DPM size (CPM and DPM are on same board for DNT) */
       if (bds[ii].status == INSTALLED) {
	    zz = EV_MAX_DPM_SIZE; /* 64M memory size */
	    cf -> DPM_size[(tpa * (PINS_PER_TPA / PINS_PER_DPM)) + ii - dpm] = zz;
	    cf -> CPM_size[(tpa * (PINS_PER_TPA / PINS_PER_FARM)) + ii - dpm] = EV_MAX_CPM_SIZE;    /* set CPM size while we're at it */
	} else {
	    cf -> DPM_size[(tpa * (PINS_PER_TPA / PINS_PER_DPM)) + ii - dpm] = 0;
	    cf -> CPM_size[(tpa * (PINS_PER_TPA / PINS_PER_FARM)) + ii - dpm] = 0;
	}
    }

    for (ii = qbint; ii < qbint + MAX_DIGITAL; ii++)
	if (bds[ii].status == INSTALLED)
	    cf -> quad_used[ii - qbint] = TRUE;
	else
	    cf -> quad_used[ii - qbint] = FALSE;

    for (ii = 0; ii < MAX_TESTER_PINS/PINS_PER_TSEQ; ii++)
	cf -> tsint_used[ii] = FALSE;
    
    cf -> digital_crate = ev_ts->TesterHWConfig.tester_config.digital_crate;

//     /*
//      * Read the FARMNT board revision and set/reset the TG4Fixed variable in 
//      * TestProg.  This variable is later used by the PWT system to limit
//      * the use of the TG4 marker.  A single FARMNT board containing the
//      * broken TG4 will set the condition.  An environment variable can over-
//      * ride this check and force the "TG4 Fixed" condition, i.e. it can be 
//      * used as a drive marker.
//      */

}

/* *****************************************************************************
   Routine: evC_process_analog
   Purpose: Process analog resources information.
   ***************************************************************************** */
void 
evC_process_analog (int32 tpa, struct tester_config_struct *cf, evC_board_id_array_t Bds, int32 tpa_offset)
{
    int32 ii, hd = 0;

    evC_board_id_struct_t bds[MAX_BOARDS_PER_SYS];

#if defined (PHASE_EXEC_LIB)
    if(tpa_read_digital_bds)
      evC_Fluff_Bds (tpa, tpa_offset, Bds, bds);
    else
      for(ii = 0;ii<MAX_BOARDS_PER_SYS; ii++)
	bds[ii] = Bds[ii];
#else 
     evC_Fluff_Bds (tpa, tpa_offset, Bds, bds);
#endif

    int32 dps = evC_find_position (bds, tpa_offset, tpa, EVc_SYNCHRO_BD, 0); /* Synchro DPS index  */
    int32 vicd = 0;
    int32 phif = 0;
    int32 wfdg = 0;

   if (dps != 0) {
     /* process DPS information */
     for (ii = 0; ii < MAX_DPS_CONTROLLERS; ii++)
       if (bds[dps + ii].status == INSTALLED)    /* if board is installed */
	 cf -> ps_type[(tpa * MAX_DPS_CONTROLLERS) + ii] = (evC_dps_board_types)( bds[dps + ii].bd_type );
       else
	 cf -> ps_type[(tpa * MAX_DPS_CONTROLLERS) + ii] = EVd_BD_NOT_INSTALLED;
   }
    

#if defined(PHASE_EXEC_LIB)
	    cf->ctmu = EVc_NoCTMU;  
#endif
}

/* *****************************************************************************
   Routine: evC_process_max_data
   Purpose: Process max pin and memory resources summary information.
   ***************************************************************************** */

void 
evC_process_max_data (tester_config_struct *cf, evC_board_id_array_t Bds) // TEMPNT. HELP-sandeep.
{
#if defined(PHASE_EXEC_LIB)


    evC_board_id_struct_t bds[MAX_BOARDS_PER_SYS];


    if(tpa_read_digital_bds)
      evC_Fluff_Bds (0, 0, Bds, bds);
    else
      for(int ii = 0;ii<MAX_BOARDS_PER_SYS; ii++)
	bds[ii] = Bds[ii];
    
    int32 max_dpm = INT_MAX;
    int32 dwsm;                /* start of DWSM boards in board array */
    boolean dwsm_flag = FALSE;
    int ii;	/* loop counter */
    int32 tpa;
    tr_tpa_number tpa_id;
    int32 max_timeset = INT_MAX;

    cf->CPM.min = 0;	/* re-initialize min/max memory addresses */
    cf->CPM.max = 0;
    cf->DPM.min = 0;
    cf->DPM.max = 0;
    cf->DWSM.min = 0;
    cf->DWSM.max = 0;
    cf->RLM.min = 0;
    cf->RLM.max = 0;

    for (ii = 0; ii < TOTAL_TIMING_SETS; ii++)	/* re-initialize time set array */
	cf -> time_sets[ii] = FALSE;

    UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
    for (tpa = 0, tpa_id = TPA_0; tpa < MAX_TPA; tpa++, tpa_id = (tr_tpa_number)(tpa_id << 1))
	if (tr_sp->s_tpa & tpa_id) {
	    for (int32 hd = 0; hd < MAX_TEST_HEAD; hd++)	/* calculate max_pin */
		for (ii = (tpa * MAX_TESTER_PINS); ii < ((tpa + 1) * MAX_TESTER_PINS); ii++)
         if( UtlResourceManager->GetLegacyResourceType( ii ) != EVc_NoPinResource )
         {
			cf->head[hd].max_pin = ii + 1;
		    }

	    cf->RLM.max = EV_MAX_RLM_SIZE - 1;

	    /* set the max DPM memory address to correspond to the smallest DPM memory found (ignore non-installed boards) */
	    for (ii = (tpa * MAX_TESTER_PINS/PINS_PER_DPM); ii < ((tpa + 1) * MAX_TESTER_PINS/PINS_PER_DPM); ii++) {
		if ((cf->DPM_size[ii] < max_dpm) && (cf->DPM_size[ii] != 0))
		    max_dpm = cf->DPM_size[ii];	       /* maximum DPM size */
	    }

	    /* set the max CPM memory address if any CPM board is installed */
	    for (ii = (tpa * MAX_TESTER_PINS/PINS_PER_FARM); ii < ((tpa + 1) * MAX_TESTER_PINS/PINS_PER_FARM); ii++) {
		if (cf->CPM_size[ii] != 0)
		    cf -> CPM.max = EV_MAX_CPM_SIZE - 1;
	    }
	    if (dwsm_flag)
	        cf -> CPM.max = EV_MAX_CPM_SIZE - 1;
        

	    /* set the max DWSM address if a DWSM board is found */
	    dwsm = evC_find_position (bds, 0, tpa, EVc_FARM_BD, 1);
	    for (ii = dwsm; ii < dwsm + (MAX_TESTER_PINS / PINS_PER_DWSM); ii++) {
		if (bds[ii].status == INSTALLED)
		    dwsm_flag = TRUE;
	    }

        }  /* end of mapped TPA process */

    // set maximum DPM memory address
    if (max_dpm < INT_MAX) {	/* at least one DPM board was found */
	/* check the Hardware Licenses for Extended DPM memory depth */
	if ((ev_ts->TesterHWConfig.GetHWFeature() & HWF_EXTEND_DPM) == HWF_EXTEND_DPM)
	    cf->DPM.max = max_dpm - 1;  /* Hardware License set for extended DPM memory depth */
	else
	  cf->DPM.max = max_dpm - 1;  
    }

    if (dwsm_flag)		/* if any DWSM board is found */
	  cf->DWSM.max = cf->DPM.max;

    if (max_timeset != INT_MAX) 	/* some boards found */
	for (ii = 0; ii < max_timeset; ii++)
	    cf -> time_sets[ii] = TRUE;

    cf->max_segments = EV_MAX_SEGMENTS; /* defined in tester_config.h */

#else
    cf = cf;
    Bds = Bds;
#endif
}

#if defined( PHASE_EXEC_LIB )
//config DPRO TM(hardware or simulator)
// History about this function: (yux - 08/22/2002)
// 1. DPRO was designed a envision TM that communicates with Ev_exec directly, so the code was in envision
//    code. The code checks the envision inventory (ev_ts->TesterHWConfig) to see if dpro is presented and
//    what type of DPRO is presented (dpro lite or FLMY, however only dpro lite is implemented so far).
// 2. In the "new process model" project, DPRO is treated pretty much in the same way as any other cadence
//    TMs, i.e. it becomes a tester process (for simulator) or program (for hardware) that is presistent as
//    long as any other tester processes (nicif, nicmond etc), the driver is loaded as tester boot up time
//    and it stays running until the tester is killed. It's for this reason that we'll do "config_DPRO" after
//    the driver is loaded just as any other cadence TMs.
// 3. The plan of "new process model" project is to first let EvTC (the combined Ev_exec and TC) a session process
//    just as Ev_exec was before, this way, the current config_DPRO runs just as before and it will work
// 4. However, the final plan is that EvTC will be a tester process and we'll eliminate the envision inventory
//    (we'll use a unified inventory system which is generated during tester booting up); however, TPA will still
//    be a session process (we have plan to make it a tester process in the second stage of this project), so all
//    the tr_read_int/tr_write_int will not work, we'll use whatever is done in pwrup process to achieve this
// 5. Because the envision inventory ev_ts->TesterHWConfig is a big data structure and it's used extensively
//    through the envision code, the best approach is to create a conversion routine that will convert the
//    unified inventory from booting process into the envision inventory format so it will still be able to be
//    used by all envision tools. We can let EvTC create such a shared memory segment (ev_ts).

extern BOOL using_sim;

// NOTE - bkd - 9/26/02 -
// The DPRO referred to in this routine is dpro_lite, which is actually named
// DSP_Rcv and/or dsp_receive for the user, uses digital pin groups, and is
// PowerPC/Ev_exec-based.  
// The new 'vx4' dpro is actually named "dpro", uses DPRO pins, and is
// a tc-based extm.  The dpro_lite hardware can be made to operate in a vx4 dpro
// compatibility mode, in which it is driven mostly by the vx4 dpro extm driver,
// but the Ev_exec dpro_lite infrastructure is still required/used.

#endif /* #if defined(PHASE_EXEC_LIB) */

/* *************************************************
 *         Generate a summary configuration
 *                 based on the board array data
 *                    ************************************************* */

void system_config_struct::
BdsToConfig()
{

    for (int32 tpa = 0; tpa < MAX_TPA; tpa++)
    {
        int32 bd_offset = 0;
        while ((bd_array[bd_offset].tpa != tpa) && (bd_offset < MAX_BOARDS_PER_SYS)) bd_offset++;
        if (bd_offset <= MAX_BOARDS_PER_SYS) /* boards exist for the TPA */
        {
            evC_process_pins (tpa, &tester_config, bd_array, bd_offset);
            evC_process_analog (tpa, &tester_config, bd_array, bd_offset);
#if defined(PHASE_EXEC_LIB)
            if( UTL_RESOURCE_MANAGER::DebuggingResource() )
            {
               EV_RefString env4print( UTL_RESOURCE_MANAGER::GetDebugFileName() );
               env4print += ".BdsToConfig";
               ObjectProcess::backup_a_file( env4print );
               FILE* file = fopen( env4print, "a" );
               UTL_RESOURCE_MANAGER* UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
               UtlResourceManager->DebugDump( file ? file : stderr, 0 );
               if( file ) fclose( file );
            }
#endif
        }
    }

    evC_process_max_data (&tester_config, bd_array);

}
