
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: exec_sys_config.cxx 

	Function: Generates the complete defined hardware configuration board
		array and compressed board ID data arrays for each TPA based on
		data contained in the System File configuration file.

        Created: Vincent Schommer, September 21, 1993 

	History:
	 10-13-93  vas  Finished initial checkout
	 10-25-93  vas  Added handling of initial comment lines in SystemFile
	 11-18-93  vas  Revised SystemFile open error handling
	 12-14-93  vas  Added setting of config error in board data array
	 01-13-94  vas  Corrected setting of 'offset' element for DPSs
	 02-16-94  vas  Updated method for determining "MM port" test system type
	                Revised file sources for simulated config data
	 03-04-94  vas  Revised path for SystemFile (hardware mode) to be /usr/local/envision/config
	 06-10-94  vas  Added control of board revision level changes from SystemFile
         06-29-94  vas  Corrected error in TPA board ID array generation
	 07-05-94  vas  Added config file read error message
	 09-07-94  vas  Added function evC_SaveSystemFile()
	 09-12-94  vas  Corrected header line processing in evC_SaveSystemFile()
	 08-04-95  vas  Corrected error in regeneration of compressed BID arrays that caused DPSs to be ignored (SPR 1967)
	 09-14-95  vas  Added code to handle simulated tester types (SPR 2038)
	 01-03-96  vas  Added code to allow selection of SystemFile via environment variable TESTER_ROOT
	 03-29-96  vas  Revised severity of SystemFile access error from FATAL to ADVISORY in evC_SaveSystemFile() (SPR LTXtr04760)
	 06-17-96  BS   Updated for DNT
	 11-06-96  vas  Revised reading SystemFile to provide downward capatibility (SPR LTXtr06294)
     04/14/98  las  Changed instances of Delta NT to Fusion DS and EVs_DNT to
                    EVs_FDS or EVs_FHF or EVs_FUSION_G - LTXsj20404          
	 06-26-98  vas  Revised writing SystemFile for robustness (SPR LTXsj21758)
	 08-11-98  vas  Deleted SystemFile size comparison warning message (SPR LTXsj22352)
	 11-06-98  vas  Added #ifdef for DNT Synchro boards (SPR LTXsj22201)
	 07-29-99  vas  Added baseline determination for Fusion HF (SPR LTXun05613)
	 07-29-99  gsm  Added variarion to the board revision level information (SPR LTXun05613)
	 09-08-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)
	 10-04-99  vas  Improve SystemFile update (SPR LTXunxxxxx)
	 10-18-99  ll   Modify the way the simulator looks for SystemFile (LTXun06741)
	 02-15-00  vas  Update for hardware licensing (SPR LTXun08265)
	 02-23-00  vas  Revised to integrate config files with Cadence (SPR LTXun07372)
         08-13-01  ming LTXun16180: LTX_TESTER_TYPE replaced with TESTER.
	 12-13-02  vas  Revised for expansion to 2048 pins (SPR LTXun23525)
	 05-12-03  vas  Added evC_TesterType global (SPR 74258)
	 06-13-03  ss  Removed evC_TesterType global and moved it to rtls_dynamic_config.cxx (SPR 75644)
	 
 ***************************************************************************/


#include <stdio.h>
#include <string.h>
#include <tester_struct.h>
#include <mtplib/mtbf_log.hxx>
#include <ev_TM_vi.hxx>
#include <GOemTester.h>
#include <TestProg.hxx>
//a boolean to indicate if use tpa to read digital boards array, this is renamed from the old
//SystemFile_Used, in the new process model, no SystemFile is used for any tester type; for VX4 and above, no need for tpa to read the
//digital boards so set it false; for VX250 and VX500, set true.
boolean tpa_read_digital_bds = FALSE;
extern ev_sys_bid ev_sys_BID[];		/* configuration board ID arrays for the TPAs */
extern void evC_Fluff_Bds(int32 tpa, int32 toff, evC_board_id_array_t bds, evC_board_id_struct_t *Bds);

const char* HardwareSystemConfigFile = "/opt/ltx/config/SystemFile";

#define CHARS_PER_BD_ENTRY 140	/* max length of line in the SystemFile */
#define MAX_HEADER_LINES 7      /* maximum number of header lines for SystemFile (6 comment + 1 system type lines) */

typedef enum {
    REG,     /* register name */
    CATEG,   /* board category */
    CRATE,   /* crate holding board */
    HEAD,    /* test head associated with board */
    TPA,     /* TPA accessing the board */
    INST,    /* instance of board in group */
    CH_BD,   /* number of tester channels supported by board */
    BD_TYPE, /* board type (board ID) */
    REV,     /* revision level */
    S_N,     /* serial number */
    STAT     /* status of board in configuration */
} column_type;

struct board_data_cntrl {
    int count;         /* count of characters per column */
    column_type type;  /* type of data in column */
    char *data;      /* data from SystemFile */
};

/* NOTE: the sizes following allow for the currently defined register names and enums for categories, crates
	 and board types (RDBU and rtus_bit_codes.h). If new names are added that exceed these limits, the
	 update of the SystemFile will not work!								*/

static char reg[11],categ[20],crate[14],head_str[6],tpa[6],inst[9],ch_bd[10],bd_type[21],rev[4],s_n[12],status[14];
static int max_items = 11;    /* number of items in a SystemFile line */
static struct board_data_cntrl item[] = {  /* column size, column data, data buffer */
    {11, REG,     &reg[0]    },
    {20, CATEG,   &categ[0]  },
    {14, CRATE,   &crate[0]  },
    {6,  HEAD,    &head_str[0]   },
    {6,  TPA,     &tpa[0]    },
    {9,  INST,    &inst[0]   },
    {10, CH_BD,   &ch_bd[0]  },
    {21, BD_TYPE, &bd_type[0]},
    {4 , REV,     &rev[0]    },
    {12, S_N,     &s_n[0]    },
    {14, STAT,    &status[0] }
};

/**************************************************************/
/*     convert ASCII crate name to enumeration                */
/**************************************************************/


/****************************************************************************************************************/
/*                  Generate the tester hardware defined configuration from the System File                     */
/****************************************************************************************************************/

void
generate_sys_bid_array()
{

     if (ev_ts->TesterHWConfig.tester_config.full_config_loaded == FALSE) {   /* tester hardware config has not yet been set */
        	/* get the number of test heads, memory split selection and baseline defined in user_config */
        /****************************************************************************************************************/
        /*     This is temporary code to generate the board data from  SystemFile and it should be removed later        */
        /****************************************************************************************************************/	 
	char system_file_path[PATH_MAX+1];   /* pathname to SystemFile */
	char *prefix = getenv( "LTXHOME" );
	char *tester_name = getenv( "LTX_TESTER" );
	if (tr_sp->sim_tester_type == 0)    /* since tester type is not set by the Launcher/OperatorTool, use default */
	    tr_sp->sim_tester_type = EVs_FHF;
	int no_access = 1;

	/* if in hardware mode and SystemFile look the system file in pwrup dir*/
	if (tr_sp->execute_mode == EVx_USING_HW) 
	    no_access = access(HardwareSystemConfigFile, R_OK);
	
	user_config_struct *user_config = NULL;
    	STS sts;

	if(no_access) //VX4 and above do not use SystemFile
	{         /* SystemFile not found */ 
        //tpa_read_digital_bds = FALSE;
	    evC_board_id_struct_t *sys_config = NULL;	/* tester hardware config board array data */
	    int sys_bd = 0;			  /* system config board loop counter */
	    sys_config = (evC_board_id_struct_t *) malloc (sizeof (struct evC_board_id_struct_t[MAX_BOARDS_PER_SYS]));
	    for ( sys_bd = 0; sys_bd < MAX_BOARDS_PER_SYS; sys_bd++)
		sys_config[sys_bd] = evC_board_id_struct_t();
	
	    for (int i = 0; i < MAX_BOARDS_PER_SYS; i++)			     /* config goes to current tester hardware config struct */
		ev_ts->TesterHWConfig.bd_array[i] = sys_config[i];
	    ev_ts->TesterHWConfig.tester_config.full_config_loaded = TRUE;
	    free ((char*)sys_config);
	    
	    read_user_config (tr_sp->tester_name, user_config, &sts);
	    ev_ts->TesterHWConfig.tester_config.max_test_head = user_config->head_count;
	    ev_ts->TesterHWConfig.tester_config.split_mem = user_config->split_memory;
	    ev_ts->TesterHWConfig.SetBaseline(user_config->baseline);
	    if(getenv("DO_NOT_USE_TESTER_FROM_USER_CONFIG"))
	      ev_ts->TesterHWConfig.tester_config.tester_type = EVX_FX2;
	    else
	      ev_ts->TesterHWConfig.tester_config.tester_type = user_config->digital_crate;
	    if ( ev_get_testheadtype( ) == SYS_MX20C )
	        ev_ts->TesterHWConfig.tester_config.SetHeadType(EVX_MX20C_HEAD);
	    else
	        ev_ts->TesterHWConfig.tester_config.SetHeadType(user_config->test_head);
	    
	    ev_ts->TesterHWConfig.tester_config.max_digital_pins = 1024;
	    MAX_TESTER_PINS = 1024;
	    Config_Pins = user_config->max_digital_pin;

	    if(user_config->digital_crate == EVX_VX5 || user_config->digital_crate == EVX_VX5_EPC)
	      evC_VX5_TESTER = TRUE;

	}
     }// end of VX4	 
}// end of generate_sys_bid_array function

/****************************************************************************************************************/
/*                  Write the tester hardware configuration to the System File					*/
/*														*/
/*	The names for items in the columns (defined in RDBU database, rtus_bit_codes.h, evConfArrays.cxx)	*/
/*	must not exceed the column widths defined.								*/
/****************************************************************************************************************/


  
