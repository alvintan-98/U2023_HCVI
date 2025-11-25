//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup_config.cxx  --  
//
// This file deal with user_config file used in power up process, the old
// code for this is found in tcif/tcif_pwrup_config.cxx.
//
// Note now that user_config file is for the entire tester, not just the
// synchro side. The contents of the old SystemFile is merged with user_config
//
// The old code for these functions are found under tcif/tcif_pwrup_config.c
//////////////////////////////////////////////////////////////////////

//standard C include file
#include  <setjmp.h>
#include  <stdio.h>  
#include  <stdlib.h>  
#include  <string.h>
#include  <ctype.h>
#include  <errno.h>
#include  <signal.h>
#include <stdlib.h>

//LTX library include file
#include  "include/files.h"
#include  "include/debug.hxx" //use DEBUG/TRACE classes
#include  "include/inv_uth_def_database.h"
#include  "include/inv_hw_prober.h"
#include  "include/extm_opcodes.h"

//local include
#include  "pwrup/proc_pwrup_tabs.h"
#include  "pwrup/pwrup_tkns.blt.h"
#include  "include/proc_args.hxx"
#include  "include/proc_cmdf.hxx"
#include  "include/proc_pwrup_config.hxx"
#include  "include/pr_libs.hxx"
#include  "include/proc_libs.hxx"
#include  "include/proc_env_lib.hxx"
#include  "include/bd_utils.hxx"
#include  "include/tester_board_database.hxx"
#include  "include/update_pwrup_files.hxx"
#include <byteswap.h>
#include  "mtplib/mtp_client.hxx"
#include  "mtplib/tc_wrappers.hxx"
#include  "mtplib/mtbf_log.hxx"

#include  "dev/ini.h"
#include <sstream>
#include <map>
#include <stdexcept>

using namespace std;

extern	bool LtxSoftwareUnitTest;

//global variables
USER_CONF_DEV_TBL   user_conf_dev_tbl = { 0, 0, NULL };

const USER_CONF_MANDATORY_DEV    user_conf_mandatory_dev_tbl[]  = 
{
    { DEVTAG_CTMU, "CTMU", CR_NUM_USER_GPIB, 5  },
    { DEVTAG_ACMUX, "ACMUX", CR_NUM_USER_GPIB, 10 }
};

 EVX_HFi_HEAD_TYPE HFi_dig_bp = { FALSE, 0 };

/* The CX_TH_TYPE is used as an index into the cx_th_crate_table[] in inventory */
INT CX_TH_TYPE = 0;

const WORD user_conf_mandatory_dev_tbl_sz = sizeof( user_conf_mandatory_dev_tbl ) / sizeof( USER_CONF_MANDATORY_DEV );

//private file variable for facilitate processing
static CRATE_DATA *active_crate = NULL;
static BOOL       unknown_crate = FALSE; //if an unknown crate is specified, warning it but not fatal
static COUNT       line ; //make it global to the file so all functions here can use

//we hardset the global head_count to be 1 no matter what is configured, however, we want
//to ignore head "2" if it's specified, this variable tells how it's configured
static WORD cfg_head_count = 1; //default
static BOOL skip_head_2 = FALSE; //this crate is specified for head 2 and should be skipped

/* static Prototypes */
static VOID crate_entry            ();
static VOID device_entry           ();
static VOID slot_entry             ();
static CRATE_DATA *alloc_new_crate ();
static VOID dealloc_new_crate (CRATE_DATA *cr);

static VOID init_crate             (CRATE_DATA *crate, SLOT_DATA* bp_data);
static VOID init_extm_crate 		(CRATE_DATA *crate, SLOT_DATA* bp_data);

static VOID assign_tmid            (SLOT_DATA *board);
static VOID get_board_config       (SLOT_DATA *board, BOOL get_pfx, BOOL get_bank );
static VOID extm_get_board_config  (SLOT_DATA *board);
static VOID add_device_entry       ( USER_CONF_DEV *dev );
static INT  device_tag_in_table    ( COUNT tag );
static BASELINE_LIST *get_baseline_entry ( TM_BASELINE_MODE mode, BASELINE_LIST *list, TEXT *bd_name );
static BOOL check_hss_config(VOID);

//this variable is intentionally make global(but not exported to the header file)
//the reason for this is we want to assign a slot_info member to all extm board, because
//they are all the same, we can make them share one copy. The old implementation used
//a local variable inside the function and assign the pointer to it's address, which
//is illegal
static SLOT_INFO  extm_board_info = {0, NO_EN, 0, 1, 0, {0}, 0, 0};

typedef map<SLOT_DATA*,string> BaordCoomentMap;
static BaordCoomentMap mapBaordCooment;


#define LINE_SIZE 1024

static char pwrup_config_file_name[]="unison_config";

static BOOL read_unison_config(const char *config_file, VOID **err_queue);

class UnisonCfgManager;


//get a line from a file
static char *getFileLine(const char *file, int lin)
    {
    static char lineBuf[1024] = "";
    lineBuf[0] = '\0';
    FILE *fp = fopen(file, "r");
    if (!fp)
        return lineBuf;

    int no = 0;
    while (fgets(lineBuf, 1024, fp))
        {
        no++;
        if (no == lin)
            {
            lineBuf[strlen(lineBuf)-1] = '\0'; //change new line to be null
            break;
            }
        }

    if (no != lin)
        lineBuf[0] = '\0'; //didn't find it

    fclose(fp);
    
    return lineBuf;
    }
            
    
/************************************************************************************/
/* A word about memory leak:
 *
 * Since most functions in this file ues TKN utility and in case of error, it long jumps,
 * but during the same time, the global crate_data database is created and built up. It's
 * upto the caller of this function to tell that if there's error, the entire 'crate_data'
 * database should be freed. This can also be done inside the process exit routine.
 *
 * The right function to call is: powerup_reset in proc_pwrup.cxx
 */
/***********************************************************************************/
  

TEXT* get_comment()
{
	TEXT *line = tkn_get_line();
	TEXT *pos = tkn_get_pos();

	if(!pos)
		return NULL;

	TEXT *comment = strstr(pos, "--");
	return comment ? (comment+2) : NULL; 
}

/*-h- BOOL read_user_config (TEXT *config_file)
 *
 *          TEXT *config_file ;    - user configuration file name
 *
 *  Reads in the user configuration file and initializes the crate
 *  table entries for configured crates.  Returns NO if an error
 *  was found in the user configuration table.
 *.....................................................................
 */
BOOL read_user_config_origin(const char *config_file, VOID **err_queue)
    {
    FILE       *fv = 0;
    TEXT       *str  = NULL;
    TEXT        buffer[256] ;
    jmp_buf     err_buf ;
    INT         err = 0;
    BOOL        status = YES;
    TEXT        new_file[MAX_PNAME] = "";
    TEXT       *pname = 0;
    TEXT        upwrup_dir[MAX_PNAME + 1] = "";
    TEXT        pwrup_dir[MAX_PNAME + 1] = "";
    TEXT        udefault_pwrup_dir[MAX_PNAME+1] = "";
    TEXT        default_pwrup_dir[MAX_PNAME+1] = "";
    BOOL        head_count_set = NO;
    BOOL        split_mem_set = NO;
    BOOL        hvdp_farm_set = NO;
    BOOL        pseudo_inventory = FALSE;
    BOOL        vx_baseline_set = NO;

    //use two local for the purpose of checking head count and split memory, globals are removed
    int         split_memory = 0;
    int         head_count = 1;
    
    /* remove old user config devices table */
    if( (user_conf_dev_tbl.max_cnt > 0))
        {
        free( user_conf_dev_tbl.tbl );
        user_conf_dev_tbl.max_cnt = user_conf_dev_tbl.cnt = 0;
        }
    
    TRACE trace("read_user_config");

    //find the user_config file:
    //note: this is the user_config file specified, internally we will create a unified user_config file
    //for PMOS
	if ( ! LtxSoftwareUnitTest )
	{
		sprintf(upwrup_dir, "%s/%s", (char *)tester_dir, "unison_pwrup");
		sprintf(pwrup_dir, "%s/%s", (char *)tester_dir, "pwrup");
	}
	else
	{
		strcpy(upwrup_dir, tester_dir );
		strcpy(pwrup_dir, tester_dir );
	}
    sprintf(udefault_pwrup_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[digitalCrateType], "unison_pwrup");
    sprintf(default_pwrup_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[digitalCrateType], "pwrup");
    pname = find_file (new_file, MAX_PNAME, config_file, upwrup_dir, pwrup_dir, udefault_pwrup_dir, default_pwrup_dir, NULL);

	//create the temp PMOS user_config file .pmos_user_config, given the real user_config (note: it may not be the
	//one under pwrup directory
	PMOSPwrupFiles pmospwrup(sim_tester_name, pname);

	if ( ! LtxSoftwareUnitTest )
	{
		pmospwrup.update_pwrup_files();
		int update_sts = pmospwrup.get_update_sts();
		if (update_sts != UPDATE_OK)
			{
			const char *update_err = pmospwrup.get_update_err();
			if (update_sts == UPDATE_ALREADY_DONE)
				pr (P_BTUP, "%s\n", update_err);
			else
				{
				pr (P_BTUP, "Processing pwrup files error: %s\n\t--"
					"Please review the error messages in console window.", update_err);
				pr_queue_add (err_queue, P_BTUP, "Processing pwrup files error: %s\n"
							  "--Please review the error messages in console window.\n", update_err);
				return NO; //abort pwrup
				}
			}
    
		/* Open configuration file. */
		//note: we present the actual user_config file for print message purpose, but internally we open
		//the created unified user_config
		if (pname)
			{
			if ( !(fv = fopen ( pmospwrup.get_pmos_user_config(), "r" )) )
				{                                        
				pr ( P_BTUP, "ERROR: Cannot open config file: %s\n", pname ) ;
				return ( NO ) ;
				}
			}
		else
			{
			pr (P_LTX_ALL | P_BOOT, "Couldn't find user_config file: %s\n", config_file); 
			return NO;
			}
	}
	else
	{
		/* Open configuration file. */
		//note: we present the actual user_config file for print message purpose, but internally we open
		//the created unified user_config
		if (pname)
			{
			if ( !(fv = fopen ( pname, "r" )) )
				{                                        
				pr ( P_BTUP, "ERROR: Cannot open config file: %s\n", pname ) ;
				return ( NO ) ;
				}
			}
		else
			{
			pr (P_LTX_ALL | P_BOOT, "Couldn't find user_config file: %s\n", config_file); 
			return NO;
			}
	}

	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr ( P_BTUP,  ".. Reading user configuration file: %s\n", pname) ;

    if ((strncmp (pname, upwrup_dir, strlen(upwrup_dir)) != 0) && (strncmp (pname, pwrup_dir, strlen(pwrup_dir)) != 0)) //not using the tester specific powerup file  
        {
        if (show_warnings)
            {
            pr (P_BTUP, "Warning - using: %s\n", pname);
            pr (P_BTUP, "     instead of: %s/%s or %s%s\n", upwrup_dir, config_file, pwrup_dir, config_file); 
            }
        else
            {//show regular message
			if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
				pr (P_BTUP, "Processing cmd file: %s\n", pname);
            }
        //copy the file into the tester: this should be done only if the tester specific one does not exist
        //user can specify in sys_pwr_up not to use the tester specific one for debug purpose
        char tester_uc[MAX_PNAME] = "";
	const char *specific_dir = (strstr(pname, "unison_pwrup") != NULL) ? upwrup_dir : pwrup_dir;
        sprintf(tester_uc, "%s/user_config", specific_dir);
        if (access(tester_uc, R_OK) != 0)
            {
            char *cp_cmd = new char[9 + strlen(pname) + strlen(specific_dir)];
            sprintf(cp_cmd, "/bin/cp %s %s", pname, specific_dir);

            int sys_result = system(cp_cmd);


            if (sys_result == -1) //fail
                {
                char szError[1024];
                pr (P_BTUP, "Error: can't copy %s into %s: %s\n", pname, specific_dir, strerror_r(errno, szError, 1024));
                }
            delete [] cp_cmd;
            }
        }
    
    /* Set delimiters and initialize crate table pointer. */   
    tkn_push ( TKN_CURRENT_VALS ) ;
    tkn_set_delims ( ": - =", TKN_D_COLON, TKN_D_DASH, TKN_D_EQUAL ) ;
    tkn_set_errors ( pwrup_tkn_error_message ) ;

    line = 0;
    int errorFile = 0; //0 - user_config; 1 - SystemFile

    FOREVER
        {
        /* If an error is found, print out the line and the error found. */
        err = setjmp ( err_buf );
        if ( err )
            {
            //if the error comes from SystemFile, the 'line' will have the (SystemFile:%d) line number format
            if (strstr(str, "(SystemFile:"))
                {
                errorFile = 1; //SystemFile configuration error
                TEXT *lineinfo = strstr(str, "(SystemFile:") + strlen("(SystemFile:");
                TEXT buf[5] = "";
                strcpy(buf, lineinfo);
                *strchr(buf, ')') = '\0';
                line = atoi(buf);
                //read this line from SystemFile
                const char *systemFilePath = pmospwrup.get_systemFile();
                str = getFileLine(systemFilePath, line);
                }
            else
                {
                //convert line number from pmos unified user_config to real user_config file
                line = map_pmos_config_line_in_user_config(pmospwrup.get_pmos_user_config(), line,
                                                           active_crate ? active_crate->num : -1,
														   get_crate_name(active_crate),
                                                           str, pname);
                }
                                                  
            //in case of error, it will long jump here, it set the overall status to be "NO"
            //which will return and continue process the next line. Any error should cause the
            //power up process to fail, but by continuing process all lines we can get a full
            //image of what lines have problems
            if (!unknown_crate && !skip_head_2) //only fatal error is it's not an unknown crate, we can safely ignore unknown crate
                {
                pr ( P_BTUP, "ERROR - in %s File, Line %d: %s\n     -- %s\n", 
                     (errorFile == 1) ? "SystemFile" : "user_config", line, str, tkn_err_msg ) ;
                status = NO ;  
                }
            else
                {
                pr ( P_BTUP, "Warning - in %s File, Line %d: %s\n     -- %s\n", 
                     (errorFile == 1) ? "SystemFile" : "user_config", line, str, tkn_err_msg ) ;
                }  
            pr_queue_add ( err_queue, P_BTUP, "ERROR - in file user_config , Line %d: %s\n     -- %s\n", 
                         line, str, tkn_err_msg ) ;
            continue ;
            }
        tkn_set_longjmp ( err_buf ) ;

        /* Read in line from the configuration file and set it up as the
         * line to be tokenized.
         */

        str = fgets (buffer, 256, fv);
        if ( str )
            buffer[strlen(buffer)-1] = '\0'; //convert new line to '\0'
        else
            {
            *buffer = '\0';
            break;
            }

        tkn_set_line ( str ) ;
        line++ ;

        
        /* Process the line. */
    	if ( tkn_found_id ("CXCFG") )
			continue; //pt - this line is proccessed by Cx software and should be ignored here

        if ( tkn_found_id ("HEAD_COUNT"))
            {
            if(PPU_AND_INV)
                continue;
            pseudo_inventory = FALSE;
            if (head_count_set)
                {
                tkn_error ( TKN_INVALID_LINE, "(HEAD_COUNT already set)" ) ;
                }
            else //note we keep MAX_HEAD_NUM as 2
                {
                tkn_need ( TKN_INT ) ;
                
                if ( (tkn_cur_tok.vals.intval < 1) || (tkn_cur_tok.vals.intval > MAX_HEAD_NUM) )
                    {
                    head_count = 1;
                    head_count_set = YES;
                    tkn_error ( TKN_BAD_HEAD_COUNT, tkn_cur_tok.vals.intval ) ;                    
                    }
                else
                    {
                    head_count     = 1;  //(COUNT)tkn_cur_tok.vals.intval ; //- hardcoded
                    head_count_set = YES ;
                    }
                cfg_head_count = tkn_cur_tok.vals.intval; //this is how it is configured - back compatible with 2 heads systems
                }
            }
         else if ( (( tkn_found_id ("FIRST_HVDP_FARM")) ||
                     ( tkn_found_id ("HVDP_FARM"))))
            {
            if(PPU_AND_INV)
                continue;
            pseudo_inventory = FALSE;
            if (hvdp_farm_set)
                {
                tkn_error ( TKN_INVALID_LINE, "(HVDP_FARM already set)" ) ;
                }
            else
                {
                tkn_need ( TKN_INT ) ;
                /*
                 * The HVDP_FARM field must be followed by a number.
                 * The number must be the less than 1024 and
                 * the first channel on a farm board, ie. divisible by 16.
                 */
                if ( ( (tkn_cur_tok.vals.intval < 0) || ( tkn_cur_tok.vals.intval % 16 ) ) ||
                     ( (tkn_cur_tok.vals.intval > MAX_FARM_BD_CHAN) ) )  
                    {
                    tkn_error ( TKN_BAD_HVDP_FARM, tkn_cur_tok.vals.intval ) ;
                    }
                else
                    {
                    hvdp_farm     = (COUNT)tkn_cur_tok.vals.intval ;
                    hvdp_farm_set = YES ;
                    if ( debug_pwrup )
                        pr ( P_BTUP,  ".. HVDP farm set to %d\n", hvdp_farm ) ;
                    }
                }
            }
        else if ( tkn_found_id ("SPLIT_MEMORY")) //we don't need this information anymore
            {
            if(PPU_AND_INV)
                continue;
            pseudo_inventory = FALSE;
            if (split_mem_set)
                {
                tkn_error ( TKN_INVALID_LINE, "(SPLIT_MEMORY already set)" ) ;
                }
            else
                {
                if ( tkn_found_id ("YES"))
                     {
                     split_memory  = 0 ;  //1;  - hardcoded
                     split_mem_set = YES ;                     
                     }
                     
                else if ( tkn_found_id ("NO"))
                     {
                     split_memory  = 0 ;
                     split_mem_set = YES ;
                     }
                else
                    {
                    tkn_error ( TKN_INVALID_LINE, "(SPLIT_MEMORY YES/NO needed)" ) ;
                    }
                }
            }
        else if ( tkn_found_id ("VX_BASELINE"))
            {
            if(PPU_AND_INV)
                continue;
            pseudo_inventory = FALSE;
            if (vx_baseline_set)
                {
                tkn_error (TKN_INVALID_LINE, "(VX_BASELINE already set)");
                }
            else
                {
                tkn_need(TKN_INT);
                vx_baseline = (LWORD)tkn_cur_tok.vals.intval ;
                vx_baseline_set = YES;
                if (debug_pwrup)
                    pr (P_BTUP, ".. VX baseline set to %d\n", vx_baseline);
                }
	    }
        else if ( tkn_found_id ("CRATE") )
            {
            pseudo_inventory = FALSE;
            if (!head_count_set)
                {           /* no HEAD_COUNT line found so default the head count */
                head_count     = 1 ;
                head_count_set = YES ;
                }
	    crate_entry () ;
            }
        else if ( tkn_found_id ("DEVICES")) //pseudo device entry
            {
            pseudo_inventory = TRUE;
            }
        else if ( tkn_found_id ("MAX_DIGITAL_PIN")) //Do not error on this token
            {
            }
        else //the remaining are either slot entry or device entry
            {
            switch ( tkn_get () )
                {
                case TKN_ID:
                    if ( pseudo_inventory)
                    {
                        device_entry();
                    }
                    else
                        slot_entry () ;
                    break ;

                case TKN_COMM:
                case TKN_EOL:
                    break ;

                default:
                    tkn_error ( TKN_INVALID_LINE, tkn_cur_tok.str ) ;
                    break ;
                }
            }
        }

    if (HFi_dig_bp.needed )
      {
        pr ( P_BTUP, "\n\nHFi TH Backplane Error: Slot J2000 Required, it is not configured:\n\n" ) ;     
        status = NO ;
      }

/* Close configuration file and return.
 */        
    fclose ( fv ) ;
    tkn_pop () ;

    return ( status ) ;
    }

/*-h- VOID device_entry ()
 *
 * Called when "DEVICES" specification line found in the user configuration file
 * "DEVICES" section contains pseudo inventory of the devices which
 * cannot be detected other way
 */
static VOID device_entry ()
    {
    USER_CONF_DEV   device;
    BOOL            device_optional = FALSE;

    TRACE trace("device_entry");

    /* first determine device tag (e.g. PTS1) */
    if( !(device.tag = tkn_search( device_tags, dev_tag_ct, tkn_cur_tok.str)) )
        tkn_error ( TKN_UNKNOWN_DEVICE_TAG, tkn_cur_tok.str ) ;

    /* check if the device for such a tag has already been defined */
    if( device_tag_in_table( device.tag ) )
        tkn_error ( TKN_MULTDEF_TAG, tkn_cur_tok.str );
    
    /* force adding artificial boards to BD DB for PTS'es and freq reference */
    switch ( device.tag )
        {
        case DEVTAG_FREQ_SRC1:
        case DEVTAG_FREQ_SRC2:
        case DEVTAG_FREQ_STD:
        case DEVTAG_FREQ_SRC_VX_DIG:
        case DEVTAG_RFMP_QUAD_SCM_1:
        case DEVTAG_RFMP_QUAD_SCM_2:
        case DEVTAG_RF_GEN_1:
        case DEVTAG_RF_GEN_2:
        case DEVTAG_RF_GEN_3:
        case DEVTAG_RF_GEN_4:
        case DEVTAG_AUX_GEN:
        case DEVTAG_LOCAL_OSC:
        case DEVTAG_CLK_GEN_1:
        case DEVTAG_CLK_GEN_2:
        case DEVTAG_RFMP_QUAD_6GHZ_SCM:
            device.flags = DEV_FLAG_FORCE_IN_BD_DB;
            break;

        /* For device references, ignore. This is used for special cases where all we want
         * to do is add a reference string. This is currently used only for "ACTION_BUS", 
         * which Optool can use to enable/disable action bus related diagnostics from the 
         * diag panel before a program loads (before digital inventory is available).
         *
         * This should not be needed in R12 where the new process model offers a unified 
         * inventory solution. 
         */
        case DEVTAG_DEV_REF:
          return;

        default: 
            device.flags = 0;
            break;
        }

    tkn_need ( TKN_D_COLON );

    /* now find the type of the device */
    if( tkn_get () != TKN_ID )
        tkn_error( TKN_UNKNOWN_DEVICE, tkn_cur_tok.str );

    if( !(device.type = tkn_search ( device_types, dev_type_ct, tkn_cur_tok.str )) )
        tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str );
    
    /* part number prefix */
    if( tkn_get() != TKN_INT )
        tkn_error ( TKN_BAD_PN_PFX, tkn_cur_tok.str );
    device.pn_pfx = (COUNT)tkn_cur_tok.vals.intval;
    tkn_need ( TKN_D_DASH );

    /* part number id */
    if( tkn_get() != TKN_INT )
        tkn_error ( TKN_BAD_BOARD_ID, tkn_cur_tok.str );
    device.pn_id = (COUNT)tkn_cur_tok.vals.intval;
    tkn_need ( TKN_D_DASH );

    /* device's variation */
    if( tkn_get() != TKN_INT )
        tkn_error ( TKN_BAD_BOARD_VAR, tkn_cur_tok.str );
    device.var = (BYTE)tkn_cur_tok.vals.intval;
    tkn_need ( TKN_D_DASH );

	//
    // 	device's revision - may be numeric, alpha or alphanumeric so need to handle as string - 2 chars 
	//	would have been much easier treating this as a 2 char field rather than a WORD
	//	endian issue would be gone and sanity would prevail
	//
    if ( tkn_found ( TKN_ID ))
        device.rev = *( WORD *)tkn_cur_tok.str ;
    else if ( tkn_found ( TKN_INT ))
		device.rev = *( WORD *)tkn_cur_tok.str ;
    else
        tkn_error ( TKN_BAD_BOARD_REV, tkn_cur_tok.str );
    tkn_need ( TKN_D_DASH );

    /* device's serial number */
    if( tkn_found_id ( "?" ) )
        device.snum = WILDCARD;
    else
        {
        device.snum = 0;
        //note: here it sets the first byte of serial number to be a character or space
        if( tkn_found ( TKN_ID )) //serial number is a string
            {
            *( BYTE *)&(device.snum) = tkn_cur_tok.str[0];
            tkn_need ( TKN_D_DASH );
            }
        else
			{
            *(BYTE *)&(device.snum) = 0x20 ; //' '
			}
		SWAP_4_BYTES( device.snum );
        
        if ( tkn_get() != TKN_INT )
            tkn_error ( TKN_BAD_BOARD_SNUM, tkn_cur_tok.str );

        device.snum += (tkn_cur_tok.vals.intval & SNUM_MASK);
        }

    /* process options */
    FOREVER
    {
        if ( tkn_found ( TKN_EOL ))
            break;
        else
            {
            tkn_need ( TKN_D_DASH );
            if( tkn_found_id( "opt" ) )
                {
                device_optional = TRUE;
                }
            else
                tkn_error ( TKN_BAD_OPTION, tkn_cur_tok.str );
            }
    }

    if( !device_optional )
        device.flags |= DEV_FLAG_MANDATORY;

    /* now add the device to the table */
    add_device_entry( &device );
    }

/*-h-
 * static VOID add_device_entry ( USER_CONF_DEV *dev )
 *
 * it copies the contents of *dev record into the next
 * unused position of the user_conf_dev_tbl.
 * The table is resized in case it's needed
 */
static VOID add_device_entry( USER_CONF_DEV *dev )
    {
    USER_CONF_DEV *tmp = 0;

    TRACE trace("add_device_entry");

    /* first check if the table has been initialized at all */
    if( user_conf_dev_tbl.max_cnt == 0 )
        {
        if( !(tmp = (USER_CONF_DEV *)calloc( USER_CONF_DEV_TBL_INIT_SIZE, sizeof(USER_CONF_DEV) ) ) )
            {
            pr ( P_BTUP, "ERROR: cannot allocate memory for %s devices", pwrup_config_file());
            return;
            }
        user_conf_dev_tbl.tbl = tmp;
        user_conf_dev_tbl.max_cnt =  USER_CONF_DEV_TBL_INIT_SIZE;
        }

    /* check if the table is full */
    if( user_conf_dev_tbl.cnt == user_conf_dev_tbl.max_cnt )
        {
        tmp = (USER_CONF_DEV *)realloc(user_conf_dev_tbl.tbl,
                                       ( user_conf_dev_tbl.max_cnt + USER_CONF_DEV_TBL_INC_SIZE)
                                       * sizeof( USER_CONF_DEV ) );

        if( !tmp )
            {
            pr ( P_BTUP, "ERROR: cannot reallocate memory for %s device entry", pwrup_config_file());
            return;
            }
        user_conf_dev_tbl.tbl = tmp;
        user_conf_dev_tbl.max_cnt += USER_CONF_DEV_TBL_INC_SIZE;
        }
    
    /* copy the contents of the record */
    memcpy( &(user_conf_dev_tbl.tbl [ user_conf_dev_tbl.cnt ]), dev, sizeof( USER_CONF_DEV ) );

    /* update counter */
    user_conf_dev_tbl.cnt++;
    
    }

/*-h- static INT device_entry_in_table( COUNT tag )
 *
 *  This routine checks if there is an entry in the table with the same tag
 *  as 'tag'.
 *  1 is returned if such an entry exists, 0 otherwise.
 */
static INT device_tag_in_table( COUNT tag )
    {
    int i = 0;
    
    /* if no entry in the table or no table at all -  return 0 */
    if( ( !user_conf_dev_tbl.cnt ) || ( !user_conf_dev_tbl.tbl ) ) return 0;

    /* check all entries */
    for( i = 0; i < user_conf_dev_tbl.cnt; i++ )
        {
        if( user_conf_dev_tbl.tbl[i].tag == tag ) return 1;
        }
    
    /* nothing found - return 0 */
    return 0;
    }

/*-h- VOID crate_entry ()
 *
 *  Called when "CRATE" specification line found in the user
 *  configuration file.
 *.....................................................................
 */
static VOID crate_entry ()
    {
    INT             ctab_index = 0;
    COUNT           cur_crate = 0;
    WORD            cur_head = 1; //hard coded
    BOOL            force_power = NO;
    BOOL            optional = NO;
    BOOL            fusion_crate = NO;
    BOOL            get_crate_id = YES;
    COUNT           type = 0;
    TEXT            *new_tkn_string = NULL;

    TRACE trace("crate_entry");
    BOOL extm_crate   = NO;
    BOOL hss_crate    = NO;
    TEXT  cx_th_name[MAX_FNAME] = "";

    //reset the head err flag
    skip_head_2 = FALSE;
    //set unknwon_crate to be false, assume know
    unknown_crate = FALSE;

	SLOT_DATA   backplane;
    backplane.slot      = SLOT_BP ;
    backplane.info      = NULL ;
    backplane.config    = ( SLOT_CONFIG *)calloc ( 1, sizeof(SLOT_CONFIG)) ;
    backplane.config->bl_list = NULL;
    backplane.config->dev_type = 0 ;
	memset(backplane.brd_name, 0, MAX_BRD_NAME_LEN);
    backplane.config->mult_ctr = 0 ;
    backplane.config->optional = NO ;
    memset( &(backplane.data), 0, sizeof( backplane.data ) );
    backplane.tm_config = NULL ;
    backplane.head      = NO_HEAD ;
    backplane.dev_type  = DEV_MISSING ;

/* Determine crate number and type.
 */
   
    active_crate = NULL;
    if ( tkn_found_id ( "TH" ))
        {
        if(PPU_A_CRATE)
            return;
        cur_crate = TH_CC_BASE ; //test head crate
        }
    else if ( tkn_found_id ( "TC" ))
        {
        if(PPU_AND_INV)
            return;
        cur_crate = TC_CRATE_NUM ;
        }
    else if ( tkn_found_id ( "HSS_BUS" ))
        {
        cur_crate =  HSS_BUS_CRATE;
        if(PPU_TESTHEAD || (PPU_A_CRATE && (cur_crate != ppu_hdwr.crate_num)))
           return;
        hss_crate = YES;
        get_crate_id = NO; //HSS bus crate has no ID
        }
    else if ( tkn_found_id ( ":" )) //digital crate specification
        {
        fusion_crate = YES ;
        get_crate_id = NO;

        tkn_need(TKN_ID); //need digital crate name

        int dig_crate_info = get_dig_crate_info(tkn_cur_tok.str);
        if (dig_crate_info)
            {
            cur_crate = (dig_crate_info >> 8);
            if(PPU_TESTHEAD || (PPU_A_CRATE && (cur_crate != ppu_hdwr.crate_num)))
                    return;
            if (dig_crate_info & 0xFF)
                digitalCrateType = EVX_DIGITAL_CRATE_TYPE((dig_crate_info & 0xFF) - 1); //see proc_env_lib.cxx for explainations
            }
        else //otherwise it's error
            tkn_error (TKN_BAD_CRATE_TYPE, tkn_cur_tok.str);
        }
    else
        {
        //synchro crate number
        tkn_need ( TKN_INT ) ;
        cur_crate = (COUNT)tkn_cur_tok.vals.intval ;
        if(PPU_TESTHEAD || (PPU_A_CRATE && (cur_crate != ppu_hdwr.crate_num)))
                return;
        //extm crate specification - e.g. CX_CRATE, CX_TESTHEAD
        if ( ( cur_crate >= EXTM_FIRST_CRATE ) && ( cur_crate <= EXTM_LAST_CRATE ) )
            {
            extm_crate = YES;
            }
        else if ( (( cur_crate < 0 ) || ( cur_crate > MAX_CRATE_NUM )) &&
                  ( cur_crate != CR_NUM_USER_GPIB ) )
            {
            unknown_crate = TRUE;
            tkn_error ( TKN_BAD_CRATE_NUMBER, cur_crate ) ;
            }
        }
    
    //new crate
    if ( get_crate_id == YES ) //need crate ID
        {
        //for a regular crate(non fusion digital crate), ":' follows the crate number
        tkn_need ( TKN_D_COLON ) ;
      	tkn_need ( TKN_ID ) ; //crate name
        if ( 0 == strcmp( tkn_cur_tok.str, "TH_HF_VX4" ) )
            digitalCrateType = EVX_VX4; //VX4 digital has a different format
        else if ( 0 == strcmp( tkn_cur_tok.str, "TH_HF_VX5" ) )
            digitalCrateType = EVX_VX5; //VX5 digital has the same format as VX4
	else if ( 0 == strcmp( tkn_cur_tok.str, "TH_HF_VX5_EPC" ) )
	    digitalCrateType = EVX_VX5_EPC;
        else if ( 0 == strcmp( tkn_cur_tok.str, "TH_HF_VX6" ) )
            digitalCrateType = EVX_VX6; //VX6 digital has the same format as VX4 too
        }

    //here in any case, tkn_cur_tok.str holds the crate (backplane) name, search
    //the crate_backplanes table to make sure it's a good one
    if (!strcmp (tkn_cur_tok.str, "RX_TESTHEAD")) 
         {
         CX_TH_TYPE = 1;
         strcpy(cx_th_name,tkn_cur_tok.str );
         strcpy(tkn_cur_tok.str, "CX_TESTHEAD");  
         }
    else if ( (!strcmp (tkn_cur_tok.str, "EX_TESTHEAD")) || (!strcmp (tkn_cur_tok.str, "EX_TESTHEAD_FX1")) ) 
        {
        CX_TH_TYPE = 2;
        strcpy(cx_th_name,tkn_cur_tok.str );
        strcpy(tkn_cur_tok.str, "CX_TESTHEAD");
        }
    else if(!strcmp (tkn_cur_tok.str, "DX_TESTHEAD")) 
        {
        CX_TH_TYPE = 3;
        strcpy(cx_th_name,tkn_cur_tok.str );
        strcpy(tkn_cur_tok.str, "CX_TESTHEAD");
        }
    else if(!strcmp (tkn_cur_tok.str, "MX_TESTHEAD")) 
         {
         CX_TH_TYPE = 4;
         strcpy(cx_th_name,tkn_cur_tok.str );
         strcpy(tkn_cur_tok.str, "CX_TESTHEAD");
         }
    else if(!strcmp (tkn_cur_tok.str, "MX20C_TESTHEAD")) 
         {
         CX_TH_TYPE = 5;
         strcpy(cx_th_name,tkn_cur_tok.str );
         strcpy(tkn_cur_tok.str, "CX_TESTHEAD");
         }
    else if(!strcmp (tkn_cur_tok.str, "LX_TESTHEAD")) 
         {
         CX_TH_TYPE = 6;
         strcpy(cx_th_name,tkn_cur_tok.str );
         strcpy(tkn_cur_tok.str, "CX_TESTHEAD");
         }


    if ( !(type = tkn_search ( crate_backplanes, crate_bp_ct, tkn_cur_tok.str )))
        {
        unknown_crate = FALSE;  /*Make unknown crate fatal also SPR 90982 */
        //unknown_crate = TRUE; //set before tkn_error which cause long jump
	    tkn_error ( TKN_BAD_CRATE_TYPE, tkn_cur_tok.str ) ;
        }

    if (type == CRATE_CX_TESTHEAD && CX_TH_TYPE!=0)
        {
        strcpy(tkn_cur_tok.str, cx_th_name );
        }
    if (type == CRATE_TH_HF_VX4  || type == CRATE_TH_HF_VX4_2 )	    
        {         
        digitalCrateType = EVX_VX4;
        HFi_dig_bp.type = type;
        HFi_dig_bp.needed = TRUE;         
        if (debug_pwrup) pr (P_BTUP, "Set need HFi dig BP, because Crate HFi head type is %d \n",type);
        }
    else if ( type == CRATE_TH_HF_VX5 )	    
        {         
        digitalCrateType = EVX_VX5;
        HFi_dig_bp.type = type;
        HFi_dig_bp.needed = TRUE; 	
        if (debug_pwrup) pr (P_BTUP, "Set need HFi dig BP, because Crate HFi head type is %d \n",type);
        }            
    else if ( type == CRATE_TH_HF_VX6 )	    
        {         
        digitalCrateType = EVX_VX6;
        HFi_dig_bp.type = type;
        HFi_dig_bp.needed = TRUE; 	
        if (debug_pwrup) pr (P_BTUP, "Set need HFi dig BP, because Crate HFi head type is %d \n",type);
        }
   
    //allocate a new crate to holds the current one
    active_crate = alloc_new_crate () ;

    //copy the crate name to it's backplane board name
 /*     if ( (CX_TH_TYPE > 0 ) && (!hss_crate) )
        {
          active_crate->bp_data->bd_name = new char[strlen(cx_th_name)+1];
          strcpy ( active_crate->bp_data->bd_name, cx_th_name ); 
        }
      else     */
        {
#if 0
          active_crate->bp_data.brd_name = new char[strlen(tkn_cur_tok.str)+1];
#else
		  if ( (strlen( tkn_cur_tok.str ) + 1) > sizeof( backplane.brd_name ) )
		  {
			tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str );	// board unknown because name too long
		  }
#endif

		  strcpy ( backplane.brd_name, tkn_cur_tok.str );      
        }

    if (extm_crate == NO && fusion_crate == NO && hss_crate == NO) //extm, digital and hss-bus crate backplane does not have data
        {
		get_board_config ( &(backplane), NO, YES ) ; //regular synchro crate
        }

       
    /* Check for various flags. */
    FOREVER
        {
        if ( tkn_found ( TKN_EOL ))
            break ;
        else
            {
            tkn_need ( TKN_D_DASH ) ;
            if ( tkn_found_id ( "on" ))
                force_power = YES ; //force power on this crate even if something is wrong
            else if ( tkn_found_id ("opt" ))
                optional = YES ; //crate is optional
            else if ( tkn_found_id ( "head" ))
                {
                cur_head = get_head_set () ;

                if (cur_head != 1) //only head 1 is supported!
                    {
                    //free the current active crate
                    dealloc_new_crate(active_crate);
                    active_crate = NULL; //this will cause the following slot_entry calls to fail
                    if (tkn_cur_tok.vals.intval == 2)
                        {
                        //always skip head 2, doesn't matter how it is configured
                        skip_head_2 = TRUE; //this tells slot_entry to ignore head error
                        tkn_error(TKN_HEAD_2_NO_SUPPORT);
                        }
                    else
                        {
                        tkn_error(TKN_BAD_HEAD_ASSIGNMENT, cur_head);
                        }
                    }
                }
            }
        }

    /* Test this crate table entry: get it's index and see if it already exists. */
    if ( cur_crate == TH_CC_BASE )
        {
        cur_crate  = TH_CC_HEAD_1 ; //actual crate num
        ctab_index = TH_CC_HEAD_1; //actual crate index, now it's the same as crate num
        }
    else
        {
        ctab_index = cur_crate ;
        }

    //check if it's already defined
    if ( get_crate(ctab_index))
        {
        //free the current active crate because it redefines the crate
        dealloc_new_crate(active_crate);
        active_crate = NULL; //this will cause the following slot_entry calls to fail
        tkn_error ( TKN_MULTDEF_CRATE, ctab_index );
        }

    active_crate->num        = cur_crate ;  //crate num
    active_crate->crate_type = type ;       //crate type
    active_crate->head       = cur_head ; //test head

	backplane.config->dev_type = type ;

	if(active_crate->num == GENERIC_TESTHEAD_CRATE_NUM) 
		backplane.slot = GENERIC_TESTHEAD_BP_SLOT_NUM;

    //add this crate into the global crate_data table
    set_crate(ctab_index, active_crate);
    
    if (!extm_crate) //init non-extm crate
		init_crate ( active_crate, &backplane ) ;
    else 
		init_extm_crate ( active_crate, &backplane ) ;

    active_crate->force_power = force_power ; //force power flag
    active_crate->optional    = optional ; //optional flag
    }


/*-h- VOID slot_entry ()
 *
 *  Called when slot specification line found in the user configuration
 *  file.
 *.....................................................................
 */
static VOID slot_entry ()
    {                
    COUNT           slot = 0;
    WORD            slot_head = 0;
    SLOT_DATA      *board = 0;
    COUNT           type = 0;
    BOOL            is_uth_entry = FALSE;
    
              

    TRACE trace("slot_entry");
/* Check if crate has been defined.
 */
    
    if ( !active_crate )
        {
        if (unknown_crate || PPU_AND_INV ) //silent error for unknown_crate case but not for partial_powerup
            return;
        else if (skip_head_2) //because it is specified for head 2 and we want to skip it
            tkn_error ( TKN_HEAD_2_NO_SUPPORT);
        else
            tkn_error ( TKN_UNKNOWN_CRATE ) ; //this cause a long jump
        }

    if(PPU_AND_INV && (active_crate->num != ppu_hdwr.crate_num))
        return;
    slot_head = active_crate->head ;
    if (slot_head != 1)
        return; //don't add, don't error
    
 /* Determine the slot number, board name and type.
 */                  
    if ( !(slot = tkn_search ( slot_numbers, slot_num_ct, tkn_cur_tok.str )))
        tkn_error ( TKN_BAD_SLOT_TYPE, tkn_cur_tok.str ) ;

    if(active_crate->num == GENERIC_TESTHEAD_CRATE_NUM)
        slot--;

    BOOL hss_crate = (active_crate->num == HSS_BUS_CRATE);
    if (hss_crate)
        {       
        // Make sure it is a BOX_ entry because these get remapped
        if (strncmp("BOX_", tkn_cur_tok.str, 4))
            {
            pr (P_BTUP, "ERROR - Line %d : %s - HSS Crate can only take 'BOX_N' type slots\n",
                line, tkn_cur_tok.str);
            tkn_error ( TKN_BAD_SLOT_TYPE, tkn_cur_tok.str ) ;
            }
        }
    
    tkn_need ( TKN_D_COLON ) ;

    if ( tkn_get () != TKN_ID )     
        tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str ) ;

    /* Mark that we have encountered a HFi Digital Backplane */
    if ( slot == SLOT_J2000 )        
        {
        HFi_dig_bp.needed = FALSE;
        if (debug_pwrup)
            {
            pr (P_BTUP, "\nWe are parsing slot 2000 of the HFi TH Crate\n");
            pr (P_BTUP, "Reading in Crate %d, slot %d, Board %s\n\n", active_crate->num, slot, tkn_cur_tok.str );
            }
        }

#if 0
	pr ( P_BTUP,  "\t**** slot_entry : IsIMA %d IsIMAHost %d IsIMATestHead %d IMATestHead %d IMATestHeadCount %d  : slot %d\n", 
			IsIMA(), IsIMAHost(), IsIMATesthead(), GetIMATesthead(), GetIMATestheadCount(), slot );
#endif

	if ( IsIMA() && IsIMATesthead() && (active_crate->num == GENERIC_TESTHEAD_CRATE_NUM)  )
	{
		switch( GetIMATesthead() )
		{
			case 0 	:
			{
				if ( (slot < 0) || (slot > 9) )		//	not a valid slot for first test head in IMA configuration
				{
					return;
				}
				break;
			}
			case 1 	:
			{
				if ( (slot < 10) || (slot > 19) )		//	not a valid slot for second test head in IMA configuration
				{
					return;
				}
				break;
			}
			case 2 	:
			{
				if ( (slot < 20) || (slot > 29) )		//	not a valid slot for third test head in IMA configuration
				{
					return;
				}
				break;
			}
		}
	}

#if 0
	pr ( P_BTUP,  "\t\t**** process the slot\n" );
#endif


    BOOL extm_crate = (active_crate->num >= EXTM_FIRST_CRATE && active_crate->num <= EXTM_LAST_CRATE);
    if (extm_crate || hss_crate)
       {
       type = DEV_EXTM_BOARD ; /* Allow EXTM board name - may not know it's device type*/
       }
    else
        {
        //search the device_types table 
        if ( !(type = tkn_search ( device_types, dev_type_ct, tkn_cur_tok.str )))
            {
            /* If the string is in the user test head card definition tables, don't err */
            //note: this requires read_inventory_files to be done before power up
            if ( (is_a_uth_entry ( LTX_UTH_DEF_TAB , tkn_cur_tok.str, ANY_OLD_ID, ANY_OLD_VAR )) ||
                 (is_a_uth_entry ( USER_UTH_DEF_TAB, tkn_cur_tok.str, ANY_OLD_ID, ANY_OLD_VAR )) )
                 {
                 type = DEV_TH_USER_TM;
                 is_uth_entry = TRUE;  //user defined board type
                 }
             else
                 {
                 tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str ) ;
                 }
            }

        }
    /* Find the board entry in the crate table and check if it has
     * already been configured. in init_crate() call, all slots the crate can take should
     * be setup
     */  
    if ( !(board = find_slot ( active_crate, slot )))
        tkn_error ( TKN_UNKNOWN_SLOT, slot ) ;      

    //the slot is ok but the board is already configured
    if ( board->config ) 
		tkn_error ( TKN_MULTDEF_SLOT, slot, active_crate->num, get_crate_name(active_crate)) ;

    board->config = ( SLOT_CONFIG *)calloc (1, sizeof(SLOT_CONFIG)) ;
    board->config->dev_type = type ;
    board->config->bl_list = NULL;

    /* save board name into the struct */
#if 0
    board->brd_name = new char[strlen(tkn_cur_tok.str) + 1];
#else
    if ( (strlen( tkn_cur_tok.str ) + 1) > sizeof( board->brd_name ) )
	{
		tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str );	// board unknown because name too long
	}
#endif
    strcpy(board->brd_name, tkn_cur_tok.str);

    /* Get the board data (id, rev, var, snum). */
    if (extm_crate)
        extm_get_board_config (board);
    else if (hss_crate)
        {
        get_board_config (board, YES, NO);
        board->config->mult_ctr = 0 ;        /* prepare to parse options */
#if 0
        board->extm_drvr_name = NULL; /* prepare to parse options */
#else
		memset( &(board->extm_drvr_name), 0, sizeof( board->extm_drvr_name ) );
#endif
        }
    else
        get_board_config ( board, NO, YES ) ;

    board->config->hssbox = BAD_HSS_BOX_OR_SLOT;
    /* Check for various flags. */
    
    FOREVER
        {
        if ( tkn_found ( TKN_EOL ))
            break ;
        else
            {
            tkn_need ( TKN_D_DASH ) ;
                 
            if ( tkn_found_id ( "opt" ))
                board->config->optional = YES ;
            else if ( tkn_found_id ( "head" ))
                {
                slot_head = get_head_set () ;
                //check if the head set is ok
                if (slot_head != 1)
                    {
                    //long jump - memory will be freed upon exit
                    tkn_error(TKN_BAD_HEAD_ASSIGNMENT, slot_head);
                    return;
                    }
                }
            else if ( tkn_found_id ( "baseline" ))
                {
                /* Add the baseline specified to the head of the list */
                board->config->bl_list = get_baseline_entry ( TM_BASELINE_BEHAV,
                                             board->config->bl_list, board->brd_name );
                }
            else if ( tkn_found_id ( "forcebase" ))
                {
                /* Add the baseline specified to the head of the list */
                board->config->bl_list = get_baseline_entry ( TM_FORCEBASE_BEHAV,
                                             board->config->bl_list, board->brd_name );
                }
	    else if (tkn_found_id ( "startchan" ))
		{
		/* get the action bus start chan */
		tkn_need ( TKN_INT ) ;
		board->start_channel = tkn_cur_tok.vals.intval;
		}
            else if (tkn_found_id ( "firstchan" ))
		{
                tkn_need(TKN_INT);
                if (0 == board->config->mult_ctr)
                    board->config->mult_ctr = (COUNT)tkn_cur_tok.vals.intval ;
                else
                    tkn_error ( TKN_MULT_DEF_FIRSTCHAN,
                                board->config->mult_ctr, tkn_cur_tok.vals.intval ) ;
                }
	    else if ( tkn_found_id ( "hssbox" ) )
                {
                tkn_need(TKN_INT);
                if (BAD_HSS_BOX_OR_SLOT == board->config->hssbox)
                    board->config->hssbox = (COUNT)tkn_cur_tok.vals.intval ;
                else
                    tkn_error ( TKN_MULT_DEF_HSSBOX,
                                board->config->hssbox, tkn_cur_tok.vals.intval ) ;
                }
	    else if ( tkn_found_id ( "tm" ) )
		{
                tkn_need(TKN_ID);

                if ( ! (*board->extm_drvr_name) )
                    {
#if 0
                    board->extm_drvr_name = new TEXT[strlen(tkn_cur_tok.str) + 1];
#else
				    if ( (strlen( tkn_cur_tok.str ) + 1) > sizeof( board->extm_drvr_name ) )
					{
						tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str );	// board unknown because name too long
					}
#endif
                    strcpy ( board->extm_drvr_name, tkn_cur_tok.str);
                    }
                else
                    tkn_error ( TKN_MULT_DEF_DRVR, board->extm_drvr_name, tkn_cur_tok.str ) ;
                }
            else
                tkn_error ( TKN_BAD_OPTION, tkn_cur_tok.str ) ;
            }
        }

    /* Assign the head number */
    board->head = slot_head ;                            

/* Assign the tmid if appropriate.
 */
    assign_tmid ( board ) ;
    return ;
    }

/*-h- CRATE_DATA *alloc_new_crate ()
 *
 *      Allocate and initialize a structure for a new crate
 */
static CRATE_DATA *alloc_new_crate ()
    {
    CRATE_DATA *crate = 0;

    TRACE trace("alloc_new_crate");
    crate               = ( CRATE_DATA *)calloc ( 1, sizeof(CRATE_DATA)) ;
    crate->num          = 0 ;
    crate->head         = NO_HEAD;
    crate->crate_type   = 0 ;

    crate->force_power  = NO ;
    crate->optional     = NO ;
    crate->powerup      = NO ;   //initial powerup status set to NO and change to YES if power up OK
    crate->error        = NO ;
    crate->fatal_error  = NO ;

    return ( crate ) ;
    }

/*-h- CRATE_DATA *dealloc_new_crate ()
 *
 *      Free the memory held by the current active crate
 */
static VOID dealloc_new_crate (CRATE_DATA *crate)
    {
    TRACE trace("dealloc_new_crate");
    if (crate)
        {
#if 0
        if (crate->bp_data)
            {
            if (crate->bp_data.config)
                free (crate->bp_data.config);
            if (crate->bp_data.brd_name)
                delete [] crate->bp_data.brd_name;
            free(crate->bp_data);
            }
        free(crate);
#else
        free(crate);
#endif
        }
    }


/*-h- VOID init_crate (CRATE_DATA *crate)
 *
 *      CRATE_DATA *num ;       - crate struct to initialize
 */
static VOID init_crate (CRATE_DATA *crate, SLOT_DATA* bp_data)
    { 
    COUNT       n = 0;
    CRATE_INFO *tab = 0;
    SLOT_DATA  *data = 0;
    SLOT_INFO  *board = 0;    
              
    TRACE trace("init_crate");

	/* Determine crate rev level.(take it's backplane's) */
	crate->crate_rev_level = major_rev_id (bp_data->config->board_spec.rev_level) ;

	//get the table for this crate(it's built beforehand)
	tab = crate_table (crate->crate_type, crate->crate_rev_level) ;
        
	if (tab == NULL) 
		{                       /* no such crate */
		printf ("Crate type: %d\n", crate->crate_type);
		printf ("Crate rev level: %.2s\n",(char*)&(crate->crate_rev_level));
		printf ("Crate->bp_data->config->board_spec.id: %d\n", bp_data->config->board_spec.id );
		printf ("Crate->bp_data->config->board_spec.rev_level: %.2s\n", (char*)&(bp_data->config->board_spec.rev_level));
		panic (YES, NULL, "Unknown crate backplane: %d\n", bp_data->config->board_spec.id);
		}
	else
		{
		if ( (debug_g || debug_pwrup) 
				&& ( tab->rev_level != crate->crate_rev_level ) )
			{                                       /* unknown rev level */
			pr ( P_BTUP, "****************************************\n");
			pr ( P_BTUP, "* WARNING: Unknown rev level %.2s for backplane %d; assuming rev %.2s for crate %d.\n",
							&(bp_data->config->board_spec.rev_level),
							bp_data->config->board_spec.id,
							&(tab->rev_level),
							crate->num
			   );
			pr ( P_BTUP, "****************************************\n");
			}
		}

    /* Initialize crate table entry with appropriate values from the
     * crate info table.
     */  
	crate->board_ct      = tab->board_ct + 1; //+1 for backplane

    crate->board_data    = ( SLOT_DATA *)calloc (crate->board_ct, sizeof(SLOT_DATA)) ;
    crate->bd_alloc_ct   = crate->board_ct; //exact match
    //init all slot data
    for ( n = crate->board_ct, data = crate->board_data,
          board = tab->board_info ; n ; n--, board++, data++ )
        {
		if(data == crate->board_data)
			data->info = tab->bp_info ;
        data->slot      	= board->slot ; //this way the boards in a crate is natually ordered by slot number
        data->info      	= board ; //pointer to a global location, this is ok
        //data->config    	= NULL ; //those NULL assignment is not necessary because we calloced
        //data->data      	= NULL ;
        //data->tm_config 	= NULL ;
        //data->head      	= NO_HEAD ;
        //data->bd_name           = NULL;
        //data->extm_drv_name     = NULL;
        data->dev_type  	= DEV_MISSING ;
	data->start_channel 	= -1;
	}

	//set the PS data for this crate
	set_crate_ps_data(crate->num, tab);
                            
    return ;
    }

/*-h- VOID init_extm_crate (CRATE_DATA *crate)
 *
 *      CRATE_DATA *num ;       - crate struct to initialize an extm type crate
 */
static VOID init_extm_crate (CRATE_DATA *crate, SLOT_DATA* bp_data)
    { 
    COUNT      n = 0, slot = 0;
    SLOT_DATA  *data = 0;
              
    TRACE trace("init_extm_crate");

    /* Initialize crate table entry with appropriate values from the
    * crate info table.
    */  
    if  (crate->num == CX_TESTHEAD_CRATE_NUM) {  
        crate->board_ct = EXTM_MAX_BOARD_COUNT + 2; /* Add slots 1000-1001 for ex_hf_adapter/loadboards */
        }
    else {
        crate->board_ct = EXTM_MAX_BOARD_COUNT ;
        } 

    crate->board_data  = 
        ( SLOT_DATA *)calloc (crate->board_ct, sizeof(SLOT_DATA)) ;

    crate->bd_alloc_ct = crate->board_ct; //exact match
    for ( n = crate->board_ct,slot = 0,data = crate->board_data
             ;n; n--, data++,slot++ )
        {         
        switch ( slot )
                {
                case EXTM_MAX_BOARD_COUNT+1:
                    data->slot      	= SLOT_SB;
                    break ;

                case EXTM_MAX_BOARD_COUNT+2:
                    data->slot      	= SLOT_SA;
                    break ;

                default:
                    data->slot      	= slot;
                    break ;
                }  
                
         /* All extm boards have same initialization data*/
        data->info      	= &extm_board_info ; //this is defined locally here
        data->config    	= NULL ;
#if 0
        data->data      	= NULL ;
#else
        memset( &(data->data), 0, sizeof( data->data ) );
#endif
        data->tm_config 	= NULL ;
        data->head      	= NO_HEAD ;
        data->dev_type  	= DEV_MISSING ;
        data->start_channel 	= -1;
        }

	if (bp_data) {
		data = bp_brd_slot(crate);
	
		data->head = bp_data->head;
		strcpy(data->brd_name, bp_data->brd_name);
	
		data->config    = ( SLOT_CONFIG *)calloc ( 1, sizeof(SLOT_CONFIG)) ;
		data->config->dev_type = bp_data->config->dev_type;
		data->config->mult_ctr = bp_data->config->mult_ctr;
		data->config->board_spec = bp_data->config->board_spec;
		data->config->optional = bp_data->config->optional;
		data->config->hssbox = bp_data->config->hssbox;
		free (bp_data->config);
		bp_data->config = NULL;
	}
    return ;
    }

/*-h- CRATE_INFO *crate_table (COUNT type, COUNT rev)
 *
 *          COUNT type ;           - crate type
 *          COUNT rev ;            - backplane rev level (A,B)
 *
 *  Returns pointer to appropriate entry in the crate info table
 *  for specified crate type and rev level.  Returns NULL if 
 *  appropriate entry not found.
 *.....................................................................
 */
CRATE_INFO *crate_table (COUNT type, COUNT rev)
    {
    FAST COUNT       n = 0;         
    FAST CRATE_INFO *last_crate_match = NULL ;
    FAST CRATE_INFO *tab = 0;
         BOOL        found_match = FALSE;

    TRACE trace("crate_table");
    
    if ( type == NO_CRATE )  
        {
        tab = NULL ;
        }
    else
        {
        //crate_info_tab is a global array defined in the old
        //tcif_pwrup_tabs.c, need to finish it for digital crates
        for ( n = 0, tab = crate_info_tab, found_match = NO ; 
                ((n < info_tab_ct) && ! found_match) ; 
                n++, tab++ )
            {
            if ( type == tab->crate_type )
                {
                last_crate_match = tab ;
                if ( rev == tab->rev_level )
                    {
                    found_match = YES ; /* true match found */
                    }
                }
            }                             
        tab-- ; /* back up from last "extra" increment */
        if (!found_match)
            {
            tab = last_crate_match ; //revision not correct, not exact match
            }
        }
             
    return ( tab ) ;
    }


/*-h- VOID get_board_config (SLOT_DATA *board)
 *                          
 *  Parses the board data (id, variation, rev level, serial number)
 *  portion of the configuration line. 
 *.....................................................................
 */
static VOID get_board_config (SLOT_DATA *board, BOOL get_pfx, BOOL get_bank)
    {
    BOARD_DATA  *data = 0; //part #
    unsigned int tmp;
    //this tells if this board is VX250/VX500 digital boards(in digital crate or test head)
    //if yes, we'll treat it differently than other EEPROM based boards, i.e. we'll not
    //use a string to represent rev level and for serial number, it will be just the number
    BOOL         digital_bd = ((active_crate->num >= FIRST_DIG_CRATE && active_crate->num <= LAST_DIG_CRATE) ||
                               (Is_TH_Crate(active_crate->num) && board->slot >= SLOT_J2001 && (digitalCrateType < EVX_VX4)));           
    TRACE trace("get_board_config");

    
    data = &(board->config->board_spec) ;

    /*Get prefix */
    if (get_pfx)
        {
        if ( tkn_get () != TKN_INT )
            tkn_error ( TKN_BAD_PN_PFX, tkn_cur_tok.str ) ;
        
        data->pn_pfx = (WORD)tkn_cur_tok.vals.intval ;
        tkn_need ( TKN_D_DASH ) ;
        }

    /* Get board id. */
    if ( tkn_get () != TKN_INT )
        tkn_error ( TKN_BAD_BOARD_ID, tkn_cur_tok.str ) ;
   
    data->id = (WORD)tkn_cur_tok.vals.intval ; 
    tkn_need ( TKN_D_DASH ) ;
   
    /* Get board variation. */                  
    if ( tkn_get () != TKN_INT )
        tkn_error ( TKN_BAD_BOARD_VAR, tkn_cur_tok.str ) ;

    data->variation = (WORD)tkn_cur_tok.vals.intval ;
    tkn_need ( TKN_D_DASH ) ;

    /* note the treat of rev level and serial # are special*/
    /* Get board rev level. */
    if ( tkn_found ( TKN_ID ))
	{
        data->rev_level = *( WORD *)tkn_cur_tok.str ;
		SWAP_2_BYTES( data->rev_level );
	}
    else if ( tkn_found ( TKN_INT ))
        {
        if (!digital_bd)
            data->rev_level = *( WORD *)tkn_cur_tok.str ; //use ascii value of the number?
        else //we'll revisit this later - add 'A' to the number and left shift 8 bits to get ascii valye
            {
            data->rev_level = tkn_cur_tok.vals.intval + 'A';
            data->rev_level <<= 8;
            data->rev_level |= ' ';
            }
        }
    else
        tkn_error ( TKN_BAD_BOARD_REV, tkn_cur_tok.str ) ;

    tkn_need ( TKN_D_DASH ) ;
   
    /* Get board serial number. */  
    if ( tkn_found_id ( "?" ) )
        data->snum = WILDCARD ; //0xFFFFFFFF
    else
        {
        data->snum = 0 ;
        if (!digital_bd)
            {
            if ( tkn_found ( TKN_ID )) //set first byte
                {
                *( BYTE *)&(data->snum) = tkn_cur_tok.str[0] ;
                tkn_need ( TKN_D_DASH ) ;
                }
            else
				{
                *( BYTE *)&(data->snum) = 0x20 ;
				}
			tmp = data->snum;
			SWAP_4_BYTES( tmp );
			data->snum = tmp;
            }

        if ( tkn_get () != TKN_INT )
            tkn_error ( TKN_BAD_BOARD_SNUM, tkn_cur_tok.str ) ;

        if (!digital_bd)
		{
            data->snum += tkn_cur_tok.vals.intval & SNUM_MASK ;
		}
        else
		{
            data->snum = tkn_cur_tok.vals.intval; //use real number for digital board
		}
        }

    //set the prefix number if not set - all mainframe boards have prefix 865 -- except TH power supplies which are 876
    if (!get_pfx)   
        {
        if ( Is_TH_Crate(active_crate->num) && (board->slot >= SLOT_P101 && board->slot <= SLOT_P111) )
         data->pn_pfx = 876;
    	else
         data->pn_pfx = 865;
    	}	

    /* Check if tm bank number specified for multiple tm's or multiple boards. */                                         
    if ( (get_bank) && tkn_found ( TKN_INT ))
        board->config->mult_ctr = (COUNT)tkn_cur_tok.vals.intval ;
    else
        board->config->mult_ctr = 0 ;
                                  
    return ; 
    }

/*-h- VOID extm_get_board_config (SLOT_DATA *board)
 *                          
 *  Parses the board data (id, variation, rev level, serial number)
 *  portion of the configuration line. 
 *.....................................................................
 */
static VOID extm_get_board_config (SLOT_DATA *board)
    {
    BOARD_DATA  *data = 0;
    unsigned int tmp;
    WORD extm_id = 0;
    BOOL is_valid_drv = NO;

    TRACE trace("extm_get_board_config");

    data = &(board->config->board_spec) ;
    
    /*Get prefix */
    if ( tkn_get () != TKN_INT )
     tkn_error ( TKN_BAD_PN_PFX, tkn_cur_tok.str ) ;

    data->pn_pfx = (WORD)tkn_cur_tok.vals.intval ;
    tkn_need ( TKN_D_DASH ) ;

    /* Get board id.*/
    if ( tkn_get () != TKN_INT )
        tkn_error ( TKN_BAD_BOARD_ID, tkn_cur_tok.str ) ;
   
    data->id = (WORD)tkn_cur_tok.vals.intval ;
    tkn_need ( TKN_D_DASH ) ;
   
    /* Get board variation.*/                  
    if ( tkn_found_id ( "?" ) )
        data->variation = 0xFF ;
    else if ( tkn_get () != TKN_INT )
        tkn_error ( TKN_BAD_BOARD_VAR, tkn_cur_tok.str ) ;
	else
		data->variation = (WORD)tkn_cur_tok.vals.intval ;

    tkn_need ( TKN_D_DASH ) ;
   
    /* Get board rev level. */  
    if ( tkn_found ( TKN_ID ))
        data->rev_level = *( WORD *)tkn_cur_tok.str ;
    else if ( tkn_found ( TKN_INT ))
        data->rev_level = *( WORD *)tkn_cur_tok.str ;
    else
        tkn_error ( TKN_BAD_BOARD_REV, tkn_cur_tok.str ) ;

    tkn_need ( TKN_D_DASH ) ;
   
    /* Get board serial number. */  
    if ( tkn_found_id ( "?" ) )
        data->snum = LWORD(~0) ;
    else
        {
        data->snum = 0 ;

        if ( tkn_found ( TKN_ID ))
            {
            *( BYTE *)&(data->snum) = tkn_cur_tok.str[0] ;
            tkn_need ( TKN_D_DASH ) ;
            }
//      else
//          {
//          *( BYTE *)&(data->snum) = 0x20 ;
//          }
		tmp = data->snum;
		SWAP_4_BYTES( tmp );
		data->snum = tmp;

        if ( tkn_get () != TKN_INT )
            tkn_error ( TKN_BAD_BOARD_SNUM, tkn_cur_tok.str ) ;

        data->snum += (tkn_cur_tok.vals.intval & SNUM_MASK );
        }
   
    /* Check if tm bank number specified for multiple tm's.*/
    // no support of multiple TMs for extm
    board->config->mult_ctr = 0 ; 

	if ( LtxSoftwareUnitTest )
	{
		strcpy(board->extm_drvr_name, "n/a" );
	}

	TEXT* comment = (TEXT*)1;
    FOREVER
        {
		if(comment==(TEXT*)1) {
			comment = get_comment();
			if(comment)
				mapBaordCooment[board]=comment;
		}

        if ( tkn_found ( TKN_EOL ))
            break;
        else
            {
            tkn_need ( TKN_D_DASH );  

            if ( tkn_found_id ( "opt" ))
                {
                board->config->optional = YES ;
                }
            else 
                {
                if ( tkn_get() != TKN_ID )
                    tkn_error ( TKN_BAD_OPTION, tkn_cur_tok.str );

                if (! strcmp("tm", tkn_cur_tok.str))
                    {
                    if ( tkn_get() != TKN_ID ) tkn_error ( TKN_BAD_OPTION, tkn_cur_tok.str );
                    }
                //the last member is the driver name for the extm
#if 0
                board->extm_drvr_name = new TEXT[strlen(tkn_cur_tok.str) + 1];
#else
				if ( (strlen( tkn_cur_tok.str ) + 1) > sizeof( board->extm_drvr_name ) )
				{
					tkn_error ( TKN_BAD_DEV_TYPE, tkn_cur_tok.str );	// board unknown because name too long
				}
#endif
                strcpy(board->extm_drvr_name, tkn_cur_tok.str);      
                }         
            }
        }

    return ; 
    }


/*-h- VOID assign_tmid (SLOT_DATA *board)
 *                             
 *          SLOT_DATA *board ;
 *
 *  Checks if a corresponding tmid exists for a board.  If one is
 *  found, assigns it to the board.
 *
 *  Revision History
 *      01/26/89    Dick    - removed an optimization in assign_tmid ()
 *          The optimization aborted the search loop if:
 *              board->config->dev_type < tab->dev_type 
 *          This forces the tables to be in ascending numerical order
 *          which is not practical and does not provide a significant
 *          enough speed improvement to justify to numbering restrictions.
 *
 *     Comments by Yufeng on this: Dick's reason is good. But we can order it
 *     and use binary search to speed it up - 04/11/2002
 *....................................................................
 */
static VOID assign_tmid (SLOT_DATA *board)
    {
    COUNT           n = 0;
    COUNT           head_no = 0;
    TMID_CONFIG    *tab = 0;
              
    TRACE trace("assign_tmid");
    for ( n = tmid_config_ct, tab = tmid_config ; n ; n--, tab++ )
        {
        if ( board->config->dev_type == tab->dev_type )
            {
            /* printf ("......checking for match with bank %d\n", tab->ctrl_number); */
            if ((board->config->mult_ctr == tab->ctrl_number) ||
                (tab->tmid == TM_DPRO && board->config->mult_ctr < tab->ctrl_number)) //hack on dpro
                {                               /* TMid found */
                /* Validate head assignment for this TM. */
                if ( (tab->sgl_head_only) && (board->head != 1) )
                    {
                    tkn_error ( TKN_BAD_HEAD_ASSIGNMENT, board->head ) ;
                    /* attempt a fixup - this is not true, since tkn_error causes long jump*/
                    board->head = 1;
                    }

                if ( board->head == 1 )
                    {
                    if ( tm_configured[tab->tmid]) //already configured
                        {
                        if (tab->tmid != TM_DPRO) //hack on dpro
                            tkn_error ( TKN_MULTDEF_CTRL_NUM,  board->head) ;
                        board->head = 0 ;     /* remove head from slot */
                        }
                    else
                        {
                        //assign the config
                        board->tm_config = tab ;    /* only if at least one head assigned */
                        tm_configured[tab->tmid] = YES ;
                        }
                    }
                break ; /* assignment made, exit table search loop */
                }
            else if ( board->config->mult_ctr > tab->ctrl_number )
                {
                tkn_error ( TKN_BAD_CTRL_NUM, board->config->mult_ctr ) ;
                }
            }
        } /* end for all in tmid_config */
                                      
    return ;
    }


/*-h- static BASELINE_LIST *get_baseline_entry ( TM_BASELINE_MODE mode, BASELINE_LIST *list, TEXT *bd_name ) 
 * 
 *       mode     - The mode of baseline behavior
 *       *list    - The Current head of the baseline linked list
 *       *bd_name - The name of the board.
 *
 *  This parses out a board baseline link, and returns the new head of the list.
 */
static BASELINE_LIST *get_baseline_entry ( TM_BASELINE_MODE mode,
                                            BASELINE_LIST *list, TEXT *bd_name )
    {
    TRACE trace("get_baseline_entry");
    
    COUNT token_type = 0;
    TEXT  save_iu_name[ULTIMATE_MAX_IU_LEN] = "";
    TEXT *def_end = 0;
    LWORD i = 0, num_chars = 0;
    BASELINE_LIST *new_bl = 0;
    BASELINE_LIST *new_bl2 = 0;

    new_bl = (BASELINE_LIST *) calloc ( 1, sizeof (BASELINE_LIST) );
    if ( NULL == new_bl ) return list;

    new_bl->mode = mode;
    new_bl->next = list;

    /* Capture the iu name.  This is either specified on the line, or defaults to the
     * first n chars of the board name (lowercased) up to the first underscore.
     *    (ex. SMS_DIGITAL_CONTROL = board name, "sms" = IU name)
     */
    token_type = tkn_get ();
    if ( TKN_ID == token_type)  /* User specified */
        {
        if ( tkn_cur_tok.str[0] != '\0' )
            {
            strncpy ( save_iu_name, tkn_cur_tok.str, ULTIMATE_MAX_IU_LEN ); 
            save_iu_name[ULTIMATE_MAX_IU_LEN - 1] = '\0';  /* Just to be sure */
            } 
        num_chars = strlen(save_iu_name);
        new_bl->iu_name = (TEXT *) calloc ( num_chars + 1 , sizeof(TEXT) );
        strcpy ( new_bl->iu_name, save_iu_name );
        //new_bl->iu_name[num_chars] = '\0';
        tkn_need ( TKN_INT ) ;
        }
    else if ( TKN_INT == token_type )                   /* Use Default */
        {
        def_end = (TEXT *)strchr(bd_name, '_'); //everything before the first '_' is IU name
        num_chars = def_end - bd_name;
        new_bl->iu_name = (TEXT *) calloc ( num_chars + 1 , sizeof(TEXT) );
        for ( i = 0; i < num_chars; i++ )
            {
            new_bl->iu_name[i] = tolower ( bd_name[i] ); //all use lower case
            }
        new_bl->iu_name[num_chars] = '\0';
        }
    else
        {
        tkn_error ( TKN_BAD_BASELINE_NAME, "" ) ;
        }
    
    /* Now get the baseline or forcebase number */
    new_bl->baseline = (WORD) tkn_cur_tok.vals.intval;

    /* for baseline/forcebase for pps, also, set it for cps as well */
    if ( 0 == strcmp( new_bl->iu_name, "pps" ) )
        {
        new_bl2 = (BASELINE_LIST *) calloc ( 1, sizeof (BASELINE_LIST) );
        if ( NULL == new_bl2 ) return list;

        new_bl->next  = new_bl2;
        new_bl2->mode = mode;
        new_bl2->next = list;
        new_bl2->iu_name = (TEXT *) calloc ( num_chars + 1 , sizeof(TEXT) );
        if ( new_bl2->iu_name )
          {
            strcpy ( new_bl2->iu_name, "cps" );
            //new_bl2->iu_name[num_chars] = '\0';
          }
        new_bl2->baseline = new_bl->baseline; //same baseline #
      }
       
    return new_bl;
    }

/*-h- BOOL post_process_user_config(VOID) 
 * 
 *   This function does any specialized bookkeeping on the user_config
 *   data.
 */
BOOL post_process_user_config(VOID)
    {
    BOOL sts_ok = TRUE;

    sts_ok = check_hss_config();
    
    return sts_ok;
    }

/*-h- BOOL check_hss_config(VOID)
 * 
 *  This checks the info if a '-hssbox N' tag is encountered.
 *  Potential problems include:
 *      * A board is specified for the same box in the HSS crate and in a -hssbox stmt.
 *      * An invalid hssbox is specified
 */
static BOOL check_hss_config(VOID)
    {
    BOOL sts_ok = TRUE;
    SLOT_DATA *board;
    SLOT_DATA *hss_board;
    WORD cr;
    CRATE_DATA *crate = NULL;
    WORD hss_slot;
    WORD n;

    CRATE_DATA *hss_crate = get_crate(HSS_BUS_CRATE); //get HSS bus crate
        
    /* Check all crates but hss to see if any have -hssbox */
    for (cr = CRATE_TC; cr <= LAST_FUSION_CRATE; cr++ )
        {
        crate = get_crate(cr);
        if ( (crate) && (HSS_BUS_CRATE != cr) )
            {
            /* check all slots */
            for ( n = 0; n < crate->board_ct; n++)
                {
                board = &(crate->board_data[n]);
				if ( (board) && (board->config) && (board->config->hssbox != BAD_HSS_BOX_OR_SLOT) )
                    {
                    hss_slot = HSS_BOX_TO_SLOT(board->config->hssbox);
                    if (hss_slot == BAD_HSS_BOX_OR_SLOT)
                        {
                        /* bad hss box specified  */
                        pr ( P_BTUP,
                             "ERROR - in Config File, Bad Hss Box for Crate %d, slot %d, hssbox %d\n",
                             crate, board->slot, board->config->hssbox);
                        sts_ok = FALSE;
                        }
                    /* If there isn't an hss crate, no other potential problems */
                    else if ( hss_crate)
                        {
                        if ( !(hss_board = find_slot ( hss_crate, hss_slot )))
                            {
                            /* slot doesnt exist, This should never happen */
                            pr ( P_BTUP,
                                 "INTERNAL ERROR - in Config File, Bad Hss Box for Crate %d, slot %d, hssbox %d\n",
                                 cr, board->slot, board->config->hssbox);
                            sts_ok = FALSE;
                            }
                        else if ( hss_board->config )
                            {
                            /* Multiply defined slot */
                            pr ( P_BTUP,
                                 "ERROR - in Config File, Hss Box for Crate %d, slot %d, hssbox %d already defined in HSS CRATE\n",
                                 cr, board->slot, board->config->hssbox);
                            sts_ok = FALSE;
                            }
                        }
                    }
                }
            }
        }

    return sts_ok;
    }


//======================================================

class UnisonCfgManager
{
public:
	UnisonCfgManager(const char* pUnisonCfg, VOID **err_queue, bool read_only=true);
	~UnisonCfgManager();

	enum ESystemType {
		ST_XS_FIRST,
		ST_XS_EX_TH = ST_XS_FIRST,
		ST_XS_EX_TH_FX1,
		ST_XS_DX_TH,
		ST_XS_MX_TH,
		ST_XS_MX20C_TH,
		ST_XS_LX_TH,
		ST_XS_LAST = ST_XS_LX_TH,

		ST_DMD,
		ST_PHX,

		ST_UNDEFINED
	};

	enum EUnisonCfgSection {
		UCS_TEST_HEAD_INVENTORY,
		UCS_RACK_INVENTORY,
		UCS_HSS_INVENTORY,
		UCS_INVENTORIES,

		UCS_BASELINES = UCS_INVENTORIES,
		UCS_INFRASTRUCTURE,
		UCS_ALL,
		UCS_UNDEFINED,
	};

	enum EBoardAttr {
		UCS_BOARD_PREFIX,
		UCS_BOARD_ID,
		UCS_BOARD_VARIATION,
		UCS_BOARD_REVISION,
		UCS_BOARD_SERIAL,
		UCS_BOARD_ALL_ATTR,
	};

	typedef struct
    {
		TEXT  name[ MAX_BRD_NAME_LEN ];
		COUNT           type;
        COUNT           num;
    }  CrateStruct;

	BOOL translateUserCfg();

	void translateInfrastructure();

	void translateBaseline();

	void translateCrates();

	void translateSlots(CRATE_DATA* crate, int invent);

	void writeSlot(int invent, CRATE_DATA* crate, SLOT_DATA* board);

	void readUnisonCfg(ESystemType eSystemType);

	void readBaseline();

	void readInventory(EUnisonCfgSection eInventory, ESystemType eSystemType);
#if 0
	void readTestHeadInventory();

	void readRackInventory();

	void readHssInventory();
#endif

	void readSlotData(const char* section, CRATE_DATA* crate, char *slotVar, SLOT_DATA*& board);

	ESystemType findSystemType(std::string &type, std::string &variation);

	bool findInfrastructure(std::string &type, std::string &variation); 

	void writeInfrastructure(const char* type, const char* variation); 

	static CRATE_DATA* create_crate(EUnisonCfgSection eInventory, ESystemType eSystemType, const CrateStruct* pCrateStruct);

	static const CrateStruct m_crateInfo[5];

private:
	const char* m_pUnisonCfg;

	INI_FILE m_configIni;
	int m_iLine;
	char m_szline[LINE_SIZE];
	char *m_token;

	bool m_bUsrBaseline;

	EUnisonCfgSection m_eSection;

	int m_iSlot;
	string m_BoardName;
	string m_Part;
	string m_Driver;
	string m_Comment;

	static const char* m_Sections[UCS_ALL];

	static const char* m_XsCrateNames[ST_XS_LAST+1];

	//define the pseudo crate structure
	typedef struct
	{
		WORD    bp_part;
		BYTE    bp_var;
	} XS_CRATE_BP_PART;

	static XS_CRATE_BP_PART xs_crate_bp_part_table[];

	VOID **m_err_queue;

	std::string m_infrastructureType;
	std::string m_infrastructureVariation;

private:
	// Disallow copies of any kind.
	UnisonCfgManager(const UnisonCfgManager&);
	UnisonCfgManager& operator=(const UnisonCfgManager&);
};

const UnisonCfgManager::CrateStruct UnisonCfgManager::m_crateInfo[5] = {	
		//Testhead
		// XS
		{"XS_BACKPLAINE",		CRATE_CX_TESTHEAD,		CX_TESTHEAD_CRATE_NUM},
		// PHX,DMD
		{"GENERIC_TESTHEAD",	CRATE_GENERIC_TESTHEAD,	GENERIC_TESTHEAD_CRATE_NUM},

		// Rack
		// XS
	    {"CX_CRATE", 		 	CRATE_CX,				CX_CRATE_NUM}, 
		// PHX, DMD
		{"GENERIC_CRATE", 		CRATE_GENERIC,			GENERIC_CRATE_NUM},

		// HSS
		{"HSS_BUS", 			CRATE_HSS_BUS,			HSS_BUS_CRATE}
	};


const char* UnisonCfgManager::m_Sections[UCS_ALL]=
{
	TEST_HEAD_INVENTORY, 
	RACK_INVENTORY,
	HSS_INVENTORY,
	BASELINES,
	INFRASTRUCTURE
};
const char* UnisonCfgManager::m_XsCrateNames[ST_XS_LAST+1]=
{
	"EX_BACKPLANE",
	"EX_BACKPLANE_FX1",
	"DX_BACKPLANE",
	"MX_BACKPLANE",
	"MX20C_BACKPLANE",
	"LX_BACKPLANE"
};
UnisonCfgManager::XS_CRATE_BP_PART UnisonCfgManager::xs_crate_bp_part_table[] = {
/*    Part #                        Var      */
/*    ------                        ---      */
    { TYPE_CX_TESTHEAD,             0,   },   /* 0 */
    { TYPE_AMX_TESTHEAD,            0,   },   /* 1 */
    { TYPE_EX_TESTHEAD,             1,   },   /* 2 */
    { TYPE_DMX_TESTHEAD,            0,   },   /* 3 */
    { TYPE_MX_TESTHEAD,             0,   },   /* 4 */
    { TYPE_MX20C_TESTHEAD,         20,   },   /* 5 */
    { TYPE_MX_TESTHEAD,             0,   }    /* 6 */
};

UnisonCfgManager::UnisonCfgManager(const char* pUnisonCfg, VOID **err_queue, bool read_only) : 
	  m_pUnisonCfg (pUnisonCfg)
	, m_configIni (m_pUnisonCfg, read_only ? INI_READ_ONLY : INI_CREATE )
	, m_iLine(0)
	, m_token(NULL)
	, m_bUsrBaseline(false)
	, m_eSection(UCS_UNDEFINED)
	, m_iSlot(-1)
	, m_err_queue(err_queue)
{
	stringstream openError;

	if ( m_configIni.Error() != INI_RET_OK ){
		openError << "ERROR: Cannot open unison_config file: " << pUnisonCfg << endl;
		throw logic_error(openError.str());
	}
}


UnisonCfgManager::~UnisonCfgManager()
{
	m_configIni.Close();
}

BOOL UnisonCfgManager::translateUserCfg()
{
	stringstream translateError;

	try {
		// ??? Delete trailing newlines of the file
		// delete existing inventory sections in unison_config.
		for(int i=0; i < UCS_ALL; i++) {
			const char* section = m_Sections[i];
	
			m_configIni.Delete(section);
			INI_RET err = m_configIni.Error();
			if(err == INI_RET_OK || err == INI_RET_NOSECTION) 
			{
				continue;
			}
			else
			{
				translateError << "Failed to delete [" << section << "] section." << endl;
				throw logic_error(translateError.str());
			}
		}
	
		// translate user_config crates to inventory sections in unison_config.
		translateBaseline();
		translateCrates();

		// this should be called athre translateCrates() 
		// since m_infrastructureType and m_infrastructureVariation variables 
		// are being initialized in translateCrates() call
		translateInfrastructure();

		//AutoTranslateDMDxRFConnectionMap( m_configIni );
	} catch (logic_error& le) {
		pr ( P_BTUP, "ERROR - in file unison_config.       %s\n", le.what()); 
		pr_queue_add (m_err_queue, P_BTUP, "ERROR - in file unison_config.       %s\n", le.what()); 
		return (NO);
	}
	return (YES);
}

void UnisonCfgManager::translateInfrastructure()
{
	writeInfrastructure(m_infrastructureType.c_str(), m_infrastructureVariation.c_str());
}

void UnisonCfgManager::translateBaseline()
{
	stringstream transBaselineError;

	const char *pBaseline = m_Sections[UCS_BASELINES];
	char baseline[16]={0};
	sprintf(baseline,"%u",vx_baseline);

	m_configIni.AppendBlankLine();
	if(m_configIni.Error() != INI_RET_OK) 
	{
		transBaselineError << "Failed to append blank line." << endl;
		throw logic_error(transBaselineError.str());
	}
	m_configIni.Create (pBaseline, "DigitalBaseline",baseline);
	if(m_configIni.Error() != INI_RET_OK) 
	{
		transBaselineError << "Failed to write [" << pBaseline << "] section." << endl;
		throw logic_error(transBaselineError.str());
	}
}

void UnisonCfgManager::translateCrates()
{
	int rack_crate = -1;
	int testhead_crate = -1;

	stringstream transCrateError;

	int invent = -1;

	for (WORD i = 0; i < CRATE_DATA_TBL_SIZE; i++)
	{
		CRATE_DATA * crate = get_crate(i);
		if(!crate)
			continue;

		switch (crate->num) {
		case HSS_BUS_CRATE:
			invent = UCS_HSS_INVENTORY;
			break;
		case CX_CRATE_NUM:
		case GENERIC_CRATE_NUM:
			invent = UCS_RACK_INVENTORY;
			if(rack_crate!=-1) {
				transCrateError << endl 
					<< "Redefinition of the [" <<  m_Sections[invent] <<"] section which is already being" << endl
					<< "translated from the \'CRATE " << rack_crate << "\' section of user_config file." << endl << endl
					<< "Please remove either CRATE " << CX_CRATE_NUM << " or CRATE " <<  GENERIC_CRATE_NUM << " section from user_config file." << endl;
				throw logic_error(transCrateError.str());
				continue;
			}
			rack_crate = crate->num;
			break;
		case CX_TESTHEAD_CRATE_NUM:
		case GENERIC_TESTHEAD_CRATE_NUM:
			invent = UCS_TEST_HEAD_INVENTORY;
			if(testhead_crate!=-1) {
				transCrateError << endl 
					<< "Redefinition of the [" <<  m_Sections[invent] <<"] section which is already being" << endl
					<< "translated from the \'CRATE " << testhead_crate << "\' section of user_config file." << endl << endl
					<< "Please remove either CRATE " << CX_TESTHEAD_CRATE_NUM << " or CRATE " <<  GENERIC_TESTHEAD_CRATE_NUM << " section from user_config file." << endl;
				throw logic_error(transCrateError.str());
				continue;
			}
			testhead_crate = crate->num;
			break;
		default:
//          m_error << "Legacy Crate " << crate->num << " is not supported." << endl;
//          pr ( P_BTUP, "%s\n", m_error.str().c_str()) ;
			continue;
		}
		m_configIni.AppendBlankLine();
		if(m_configIni.Error() != INI_RET_OK)
		{
			transCrateError << "Failed to append blank line to unison_config." << endl;
			throw logic_error(transCrateError.str());
		}

		m_configIni.Create (m_Sections[invent]);
		if(m_configIni.Error() != INI_RET_OK) 
		{
			transCrateError << "Failed to write [" << m_Sections[invent] << "] section." << endl;
			throw logic_error(transCrateError.str());
		}

		translateSlots(crate, invent);
	}
}

void UnisonCfgManager::translateSlots(CRATE_DATA* crate, int invent)
{
	//fprintf(stderr,"--- %s\n", __FUNCTION__);

	SLOT_DATA* board = NULL;

	board = crate->board_data;
	COUNT n = crate->board_ct;

	if(n==0)
		return;

//  m_configIni.AppendComment("Comment");
//  if(m_configIni.Error() != INI_RET_OK)
//  {
//      m_error << "Error: File : "<< m_pUnisonCfg << endl;
//      m_error << "       Failed to write comment " << endl;
//      throw m_error.str().c_str();
//  }

	for (board += (n-1) ; n; --n,  --board )
	{
		if (board->config==NULL  
		   || (crate->num == GENERIC_TESTHEAD_CRATE_NUM && board->slot==GENERIC_TESTHEAD_BP_SLOT_NUM )
		   || ((crate->num == CX_CRATE_NUM   || crate->num == GENERIC_CRATE_NUM  ) && board->slot==0 )
		   )
			continue;

		writeSlot(invent, crate, board);
	}
}

void UnisonCfgManager::writeSlot(int invent, CRATE_DATA* crate, SLOT_DATA* board)
{
	stringstream transSlotError;

	//fprintf(stderr,"slot %d, brd_name %s, info %d, config %d\n", board->slot, board->brd_name, board->info, board->config);
	if(board->slot%32==0 && crate->num == CX_TESTHEAD_CRATE_NUM) {
		char xs_backplane_name[ MAX_BRD_NAME_LEN ]={0};    
		char* pch = strstr(board->brd_name, "_TESTHEAD");
		if(pch){
			if (m_infrastructureType.empty())
			{
				m_infrastructureType = "XS";
				m_infrastructureVariation.assign(board->brd_name, pch-board->brd_name);
			}
			strncpy(xs_backplane_name, board->brd_name, pch-board->brd_name);
			strncpy(xs_backplane_name+(pch-board->brd_name), "_BACKPLANE", 10);
			strcpy(board->brd_name, xs_backplane_name);
		}
	}

	char  slotData [INI_STRING_LENGTH]={0};

	BOARD_DATA& boardSpec = board->config->board_spec;

	char snum[SERIAL_NO_LEN+1]="?";
	if (boardSpec.snum != LWORD(~0))
		sprintf(snum, "%u", boardSpec.snum);

	char boardData[64]={0};
	//<prefix>-<number>-<variation>-<revision>-<serial number>
	if(board->slot==0 && crate->num == CX_TESTHEAD_CRATE_NUM)
	{

		XS_CRATE_BP_PART* xs_crate = &(xs_crate_bp_part_table[CX_TH_TYPE]);
        sprintf(boardData, "%d-%d-%02d-?-?",
				956, 
				xs_crate->bp_part, 
				xs_crate->bp_var );
	}
    else{
		char variation[3]="?";
		if (boardSpec.variation != 0xFF)
			sprintf(variation, "%02d", boardSpec.variation);

		char revision[REV_STRING_LEN]={0};
		strncpy ( revision, (char *)&boardSpec.rev_level, REV_STRING_LEN-1 );
		sprintf(boardData, "%d-%d-%s-%s-%s",
					boardSpec.pn_pfx, 
					boardSpec.id, 
					variation, 
					revision, 
					snum);
	}

	char driver[32]={0};
	if (*(board->extm_drvr_name)){
		sprintf(driver, ", %-9s", board->extm_drvr_name);
	}

	string comment;
	BaordCoomentMap::iterator itr;
	if ((itr = mapBaordCooment.find(board)) != mapBaordCooment.end())
	{
		comment = "\t;";
		comment += (*itr).second;
	}

	COUNT slot = board->slot;

	if (m_infrastructureType.empty())
	{
		if (invent == UCS_TEST_HEAD_INVENTORY )
		{
			if (slot%32 == 30 && strstr(board->brd_name, "THTCL" ) )
				m_infrastructureType = m_infrastructureVariation = "DMDx";
			else 
			if (slot%10 == 9 && strstr(board->brd_name, "DIBU" ) )
			{
				m_infrastructureType = "DMD";
				m_infrastructureVariation = "D10";
			}
		}
	}

	if((crate->num == CX_CRATE_NUM) || (crate->num == GENERIC_CRATE_NUM))
	{
		if(strstr(board->brd_name, "GPIB_"))
		{
			// For example replace GPIB_HP3458A with HP3458A
			memmove(board->brd_name, board->brd_name+5, strlen(board->brd_name+5) + 1); // throw away 5 characters "GPIB_"
        }

        // Convert slot numbers
        if     (slot == 20) slot = board->slot = 209; // default user   meter at gpib address 20
        else if(slot == 22) slot = board->slot = 208; // default system meter at gpib address 22
        else if(slot == 24) slot = board->slot = 214; // default dctm   meter at gpib address 24
	}
	char slotNum[16]={0};
	sprintf(slotNum, "S%d", slot);

	sprintf(slotData,"\t%-32s, %-25s%s%s", board->brd_name, boardData, driver[0]==0 ? "" : driver, comment.c_str());

	m_configIni.Create (m_Sections[invent], slotNum, slotData);
	if(m_configIni.Error() != INI_RET_OK) 
	{
		transSlotError << "Failed to write slot "<< slotNum << "in [" << m_Sections[invent] << "] section" << endl;
		throw logic_error(transSlotError.str());
	}
}

void UnisonCfgManager::readUnisonCfg(ESystemType eSystemType)
{
	readBaseline();

	for(int i=0; i < UCS_INVENTORIES; i++)
	{
		try 
		{
			readInventory((EUnisonCfgSection)i, eSystemType);
		}
		catch (logic_error& le){
			pr ( P_BTUP, le.what()); 
			pr_queue_add (m_err_queue, P_BTUP,le.what()); 
		}
	}
#if 0
	for ( int idx = 0; idx < CRATE_DATA_TBL_SIZE; idx++ )
	{
		CRATE_DATA *crate = get_crate( idx );

		if ( crate != NULL )
		{
			pr (P_BOOT, "\t ####### Session %d readUnisonConfig crate : idx %d = %d\n", MTP_Client::GetSessionType(), idx, crate->num ); 
		}
	}
#endif
}

void UnisonCfgManager::readBaseline()
{
	stringstream baselineError;

	const char	*section  = m_Sections[UCS_BASELINES];
	const char	*variable = "DigitalBaseline";

	try {
		m_configIni.Seek( section, variable);
		INI_RET error = m_configIni.Error();
	
		if ( error != INI_RET_OK)
		{
			if(error == INI_RET_NOSECTION ){
				//fprintf(stderr,"Baselines section is not defined.\n");
				return;
			}
			else
			if(error == INI_RET_NOVARIABLE ){
				baselineError << "The variable "<< variable << " is not found." << endl;
				throw logic_error(baselineError.str());
			}
			else{
				baselineError << "Input/output error." << endl;
				throw logic_error(baselineError.str());
			}	
		}
	
		unsigned baseline = m_configIni.ReadUnsigned ();
		if ( m_configIni.Error() != INI_RET_OK)
		{
			baselineError << "Failed to read the data of "<< variable << " variable." << endl;
			throw logic_error(baselineError.str());
		}
		vx_baseline = baseline;
		//fprintf(stderr,"DigitalBaseline = %d\n",vx_baseline);
	} 
	catch (logic_error& le)
	{
		pr ( P_BTUP, "ERROR - in file unison_config : section [%s]\n       %s", section, le.what()); 
		pr_queue_add (m_err_queue, P_BTUP,"ERROR - in file unison_config : section [%s]\n       %s", section, le.what()); 
	}
}

UnisonCfgManager::ESystemType UnisonCfgManager::findSystemType(std::string &type, std::string &variation)
{
	const char	*section  = m_Sections[UCS_TEST_HEAD_INVENTORY];
	char* boardName = NULL;

	m_configIni.Seek( section, NULL);
	INI_RET error = m_configIni.Error();

	if(error == INI_RET_NOSECTION  || error == INI_RET_NOVARIABLE)
		return ST_UNDEFINED;
	
	if ( error != INI_RET_OK)
	{
		pr ( P_BTUP, "ERROR - in file unison_config : section [%s]\n        Input/output error.\n", section); 
		pr_queue_add (m_err_queue, P_BTUP,"ERROR - in file unison_config : section [%s]\n        Input/output error.\n", section); 
		return ST_UNDEFINED;
	}	

	ESystemType systemType = ST_UNDEFINED;

	m_configIni.Seek( section, "S0");
	error = m_configIni.Error();

	if(error == INI_RET_OK )
	{
		boardName  = m_configIni.ReadString();
		if(m_configIni.Error() == INI_RET_OK)
		{
			if(!strcmp(boardName, m_XsCrateNames[ST_XS_EX_TH]))
			{
				CX_TH_TYPE = 2;
				systemType = ST_XS_EX_TH;
				type = "XS";
				variation = "EX";
			}
			else
			if(!strcmp(boardName, m_XsCrateNames[ST_XS_EX_TH_FX1]) )
			{
				CX_TH_TYPE = 2;
				systemType = ST_XS_EX_TH_FX1;
				type = "XS";
				variation = "EX";
			}
			else
			if(!strcmp(boardName, m_XsCrateNames[ST_XS_DX_TH]))
			{
				CX_TH_TYPE = 3;
				systemType = ST_XS_DX_TH;
				type = "XS";
				variation = "DX";
			}
			else
			if(!strcmp(boardName, m_XsCrateNames[ST_XS_MX_TH]))
			{
				CX_TH_TYPE = 4;
				systemType = ST_XS_MX_TH;
				type = "XS";
				variation = "MX";
			}
			else
			if(!strcmp(boardName, m_XsCrateNames[ST_XS_MX20C_TH]))
			{
				CX_TH_TYPE = 5;
				systemType = ST_XS_MX20C_TH;
				type = "XS";
				variation = "MXc";
			}
			else
			if(!strcmp(boardName, m_XsCrateNames[ST_XS_LX_TH]))
			{
				CX_TH_TYPE = 6;
				systemType = ST_XS_LX_TH;
				type = "XS";
				variation = "LX";
			}
			else
			if(strstr(boardName, "SDU" ) != NULL )
			{
				systemType = ST_PHX;
				type = "DMDx";
				variation = "DMDx";
			}
		}
	}

	if (systemType == ST_UNDEFINED)
	{
		m_configIni.Seek( section, "S9");
		error = m_configIni.Error();

		if(error == INI_RET_OK )
		{
			boardName  = m_configIni.ReadString();
			if(m_configIni.Error() == INI_RET_OK)
			{
				if(strstr(boardName, "DIBU" ) != NULL )
				{
					systemType = ST_DMD;
					type = "DMD";
					variation = "D10";
				}
			}
		}
	}
	return systemType;
}

void UnisonCfgManager::readInventory(EUnisonCfgSection eInventory, ESystemType eSystemType)
{
	stringstream inventoryError;

	const CrateStruct* pCrateStruct = NULL;
	CRATE_DATA*     crate = NULL;

	switch (eInventory) {
	case UCS_TEST_HEAD_INVENTORY:
		pCrateStruct = eSystemType>=ST_XS_FIRST && eSystemType<=ST_XS_LAST ? &UnisonCfgManager::m_crateInfo[0] : &UnisonCfgManager::m_crateInfo[1]; 
		crate = create_crate(eInventory, eSystemType, pCrateStruct);
		break;
	case UCS_RACK_INVENTORY:
		pCrateStruct = eSystemType>=ST_XS_FIRST && eSystemType<=ST_XS_LAST ? &UnisonCfgManager::m_crateInfo[2] : &UnisonCfgManager::m_crateInfo[3]; 
		crate = create_crate(eInventory, eSystemType, pCrateStruct);
		break;
	case UCS_HSS_INVENTORY:
		pCrateStruct = &UnisonCfgManager::m_crateInfo[4]; 
		break;
	default:
		break;
	}

	const char	*section  = m_Sections[eInventory];
	m_configIni.Seek( section, NULL, INI_NOLOAD);
	INI_RET error = m_configIni.Error();

	if ( error != INI_RET_OK)
	{
		if(error == INI_RET_NOSECTION ){
			return;
		}
		else if(error != INI_RET_NOVARIABLE ){
			inventoryError << "ERROR - in file unison_config" << endl;
			inventoryError << "       Input/output error." << endl;
			throw logic_error(inventoryError.str());
		}	
	}

	if( crate == NULL && eInventory == UCS_HSS_INVENTORY )
		crate = create_crate(eInventory, eSystemType, pCrateStruct);

	char *slotVar = NULL;
	int i;
	for (i=0; i <  crate->board_ct; i++) {
		// read next variable
		m_configIni.Seek( NULL, NULL);
		error = m_configIni.Error();
		if ( error != INI_RET_OK)
		{
			if(error == INI_RET_NOVARIABLE) {
				break;
			}
			if(error == INI_RET_IOERR ){
				inventoryError << "ERROR - in file unison_config" << endl;
				inventoryError << "       Input/output error." << endl;
				throw logic_error(inventoryError.str());
			}	
			else
			{
				inventoryError << "ERROR - in file unison_config" << endl;
				inventoryError << "       Unknown error." << endl;
				throw logic_error(inventoryError.str());
			}
		}

		slotVar = m_configIni.ReadVariable();
		SLOT_DATA* board = NULL;
		try {
			readSlotData(section, crate, slotVar, board);
		}
		catch (logic_error& le){
			pr ( P_BTUP, "ERROR - in file unison_config : section [%s] %s\n", section, le.what()); 
			pr_queue_add (m_err_queue, P_BTUP,"ERROR - in file unison_config : section [%s] %s\n", section, le.what()); 
			if(board && board->config) {
				free(board->config);
				board->config = NULL;
			}
		}
	}

	if(i >= crate->board_ct) 
	{
		inventoryError << "ERROR - in file unison_config"  << endl;
		inventoryError << "       The slot numbers defined in section ["<< section  <<"] : "<< i << endl
					   << "       exceeds the allowed number: "<<  crate->board_ct << endl;
		throw logic_error(inventoryError.str());
	}
}


void UnisonCfgManager::readSlotData(const char* section, CRATE_DATA* crate, char *slotVar, SLOT_DATA*& board)
{
	stringstream slotError;

	static const char* BoardAttrName[UCS_BOARD_ALL_ATTR]={
		"prefix",
		"number",
		"variation",
		"revision",
		"serial number"
	};

	INI_RET error;

	if(slotVar[0]!='S') {
		slotError << "slot " << slotVar << endl;
		slotError << "       Invalid  slot definition " << slotVar <<". Should start with \"S\"." <<  endl;
		throw logic_error(slotError.str());
	}

	char *endPtr = NULL;
	int slot = strtol( &slotVar[1], &endPtr, 10 );
	if ( endPtr == &slotVar[1] )	//	no number found
	{
		slotError << "slot " << slotVar << endl;
		slotError << "       Invalid  slot definition " << slotVar <<". After \"S\" should be slot number."<< endl;
		throw logic_error(slotError.str());
	}

	/* Find the board entry in the crate table and check if it has
	 * already been configured. in init_crate() call, all slots the crate can take should
	 * be setup
	 */  
    if ( !(board = find_slot ( crate, slot )))
	{
		slotError << "slot " << slotVar << endl;
		slotError << "       Slot number exceeds the limit." << endl;
		throw logic_error(slotError.str());
	}

    //the slot is ok but the board is already configured
    if ( board->config ){ 
		slotError << "slot " << slotVar << endl;
		slotError << "       Duplicate slot definition: "<< slotVar << endl;
		throw logic_error(slotError.str());
	}

	char* boardName  = m_configIni.ReadString();
		
	error = m_configIni.Error();
	if(error != INI_RET_OK) {
		slotError << "slot " << slotVar << endl;
		slotError << "       Failed to read the board name on slot: " << slot << endl;
		throw logic_error(slotError.str());
	}

	/* save board name into the struct */
    if ( (strlen( boardName) + 1) > sizeof( board->brd_name ) )
	{
		slotError << "slot " << slotVar << endl;
		slotError << "       The board name: \""<< boardName << "\" is unknown because name too long." << endl;
		throw logic_error(slotError.str());
	}

    board->config = ( SLOT_CONFIG *)calloc (1, sizeof(SLOT_CONFIG)) ;
    board->config->dev_type = DEV_EXTM_BOARD ;
    board->config->bl_list = NULL;

	/* Assign the head number */
	board->head = crate->head ;                            

    BOARD_DATA  *data = &(board->config->board_spec) ;

	m_configIni.Delimiters(" =,-");

	int i;
	for(i=0; i < UCS_BOARD_ALL_ATTR; i++) {
		char* val  = m_configIni.ReadString();

		error = m_configIni.Error();
		if(error != INI_RET_OK) {
			slotError << "slot " << slotVar << endl;
			slotError << "       Failed to read the board : "<< BoardAttrName[i] << "." << endl;
			throw logic_error(slotError.str());
		}

		switch (i) {
		case UCS_BOARD_PREFIX:
			{
				m_configIni.Delimiters("-");

				/*Get prefix */
				char	*endPtr = NULL;
				data->pn_pfx = strtol( val, &endPtr, 10 );
				if ( endPtr == val )	//	no number found
				{
					slotError << "slot " << slotVar << endl;
					slotError << "       Invalid board prefix: "<<  val  << "." << endl;
					throw logic_error(slotError.str());
				}
			}
			break;
		case UCS_BOARD_ID:
			{
				/*Get board id */
				char *endPtr = NULL;
				data->id = strtol( val, &endPtr, 10 );
				if ( endPtr == val )	//	no number found
				{
					slotError << "slot " << slotVar << endl;
					slotError << "       Invalid  board id: "<<  val << "." << endl;
					throw logic_error(slotError.str());
				}
			}

			break;
		case UCS_BOARD_VARIATION:
			/* Get board variation.*/                 
			if ( !strcmp(val,"?") )
				data->variation = 0xFF;
			else
			{
				char *endPtr = NULL;
				data->variation = strtol( val, &endPtr, 10 );
				if ( endPtr == val || data->variation > 99)	//	no number found
				{
					slotError << "slot " << slotVar << endl;
					slotError << "       Invalid board variation: "<<  val << "." << endl;
					throw logic_error(slotError.str());
				}
			}
			break;
		case UCS_BOARD_REVISION:
			m_configIni.Delimiters(" =,");

			/* Get board rev level. */  
			if ( strlen(val) > 2 )	
			{
				slotError << "slot " << slotVar << endl;
				slotError << "       Invalid board revision: "<<  val << "." << endl;
				throw logic_error(slotError.str());
			}

			data->rev_level = *( WORD *)val;
			break;
		case UCS_BOARD_SERIAL:
			{
				/* Get board serial number. */  
				if (!strcmp(val,"?") )
					data->snum = LWORD(~0);
				else
				{
					char *endPtr = NULL;
					data->snum = strtol( val, &endPtr, 10 );
					if ( endPtr == val )	//	no number found
					{
						slotError << "slot " << slotVar << endl;
						slotError << "       Invalid board slot number: "<<  val << "." << endl;
						throw logic_error(slotError.str());
					}
				}
			}
			break;
		}
	}

	//the driver name
	if ( LtxSoftwareUnitTest && (crate->num >= EXTM_FIRST_CRATE && crate->num <= EXTM_LAST_CRATE))
	{
		strcpy(board->extm_drvr_name, "n/a" );
	}

	char* driverName = m_configIni.ReadString();

	error = m_configIni.Error();

	if(error != INI_RET_NOVALUE)
	{
		if ( error != INI_RET_OK) 
		{
			slotError << "slot " << slotVar << endl;
			slotError << "       Failed to read the board driver nmae." << endl;
			throw logic_error(slotError.str());
        }
		strcpy(board->extm_drvr_name, driverName);      
	}
	strcpy(board->brd_name, boardName);
}

CRATE_DATA* UnisonCfgManager::create_crate(EUnisonCfgSection eInventory, ESystemType eSystemType, const CrateStruct* pCrateStruct)
{
	const char *section = m_Sections[eInventory];
	INT             ctab_index = pCrateStruct->num;
	COUNT           cur_crate = ctab_index;
	COUNT           type = pCrateStruct->type;
	CRATE_DATA*     crate = NULL;

	crate = alloc_new_crate () ;

	SLOT_DATA   backplane;
	backplane.slot      = BP_SLOT_NUM(crate->num) ;
	backplane.info      = NULL ;
	backplane.config    = ( SLOT_CONFIG *)calloc ( 1, sizeof(SLOT_CONFIG)) ;
	backplane.config->bl_list = NULL;
	backplane.config->dev_type = 0 ;
	memset(backplane.brd_name, 0, MAX_BRD_NAME_LEN);
	backplane.config->mult_ctr = 0 ;
	backplane.config->optional = NO ;
	memset( &(backplane.data), 0, sizeof( backplane.data ) );
	backplane.tm_config = NULL ;
	backplane.head      = NO_HEAD ;
	backplane.dev_type  = DEV_MISSING ;
	strcpy ( backplane.brd_name, eInventory==UCS_TEST_HEAD_INVENTORY && eSystemType>=ST_XS_FIRST && eSystemType<=ST_XS_LAST 
			 ? m_XsCrateNames[eSystemType] 
			 : pCrateStruct->name);      

	crate->num        = cur_crate ;  //crate num
	crate->crate_type = type ;       //crate type
	crate->head       = 1; 			 //test head

	backplane.config->dev_type = type ;

	//add this crate into the global crate_data table
	set_crate(ctab_index, crate);

	if(eInventory==UCS_HSS_INVENTORY)
		init_crate ( crate, &backplane ) ;
	else
		init_extm_crate ( crate, crate->num == CX_TESTHEAD_CRATE_NUM ? NULL : &backplane ) ;

	if (backplane.config)
	    free(backplane.config);
	return crate;
}

bool UnisonCfgManager::findInfrastructure(std::string& type, std::string& variation)
{
	m_configIni.Seek(m_Sections[UCS_INFRASTRUCTURE], NULL, INI_NOLOAD);
	if (m_configIni.Error() != INI_RET_OK)
		return false;

	int num_vars = 2;
	for (int ii = 0; ii < num_vars; ii++)
	{
		m_configIni.Seek(NULL, NULL, INI_LOAD);
		std::string temp = m_configIni.ReadVariable();
		if (m_configIni.Error() == INI_RET_OK)
		{
			if (temp.compare("type") == 0)
				type = m_configIni.ReadString();
			else if (temp.compare("variation") == 0)
				variation = m_configIni.ReadString();
		}
	}
	return true;
}

void UnisonCfgManager::writeInfrastructure(const char* type, const char* variation)
{
	m_configIni.PushFrontBlankLine();

	stringstream writeInfrastructureError;

	const char *pchInfrastructure = m_Sections[UCS_INFRASTRUCTURE];

	m_configIni.PushFront (pchInfrastructure, "variation", variation);
	if(m_configIni.Error() != INI_RET_OK) 
	{
		writeInfrastructureError << "Failed to write [" << pchInfrastructure << "] section:" << endl
								<<"variation = " << variation << endl;
		throw logic_error(writeInfrastructureError.str());
	}

	m_configIni.Create (pchInfrastructure, "type", type);
	if(m_configIni.Error() != INI_RET_OK) 
	{
		writeInfrastructureError << "Failed to write [" << pchInfrastructure << "] section:" << endl
							<<"type = " << type << endl;
		throw logic_error(writeInfrastructureError.str());
	}
}


//--------------------------------------------------------------------------------------
static BOOL read_unison_config(const char *config_file, VOID **err_queue)
{
#define UI_TRANSLATION
#ifdef UI_TRANSLATION
	char* ui_translate=NULL; 
#endif //UI_TRANSLATION
	BOOL status = YES;

	static bool bTranslated = false;

#if 1
	if (bTranslated)
		return status;
#endif

	char upwrup_dir[MAX_PNAME + 1] = "";
	char pwrup_dir[MAX_PNAME + 1] = "";

	const char *userConfig = "user_config";
	char userConfigFull[MAX_PNAME] = "";
	char* pUserConfig = NULL;

	const char *unisonConfig = "unison_config";
	char unisonConfigFull[MAX_PNAME]="";
	char* pUnisonCfg = NULL;

	if ( ! LtxSoftwareUnitTest ) {
		sprintf(upwrup_dir, "%s/%s", (char *)tester_dir, "unison_pwrup");
		sprintf(pwrup_dir, "%s/%s", (char *)tester_dir, "pwrup");
	} else {
		strcpy(upwrup_dir, tester_dir );
		strcpy(pwrup_dir, tester_dir );
#ifdef UI_TRANSLATION
		ui_translate = getenv("UI_TRANSLATE");
//	    if (ui_translate)
//	        fprintf(stderr, "UI_TRANSLATE is set %s\n", ui_translate);
//	    else
//	        fprintf(stderr, "UI_TRANSLATE is unset\n");
#endif //UI_TRANSLATION
	}

	pUserConfig = find_file (userConfigFull, MAX_PNAME, userConfig, upwrup_dir, pwrup_dir, NULL);
	pUnisonCfg = find_file (unisonConfigFull, MAX_PNAME, unisonConfig, upwrup_dir, pwrup_dir, NULL);

#if 0
	pr (P_BOOT, "\t ## 0 ## Session %d read_unison_config pUnisonCfg  : %s\n", MTP_Client::GetSessionType(), pUnisonCfg ); 
	pr (P_BOOT, "\t ## 0 ## Session %d read_unison_config pUserConfig : %s\n", MTP_Client::GetSessionType(), pUserConfig ); 
#endif

	if (pUserConfig)
	{
		struct stat userCfgInfo;
		if (stat(pUserConfig, &userCfgInfo) != 0) { 
            char szError[1024];
			pr (P_LTX_ALL | P_BOOT, "Couldn't stat file: %s\n.%s\n", pUserConfig, strerror_r(errno, szError, 1024)); 
			return NO;
		}

		time_t unisonCfgMtime = 0;
		if(pUnisonCfg) {
			struct stat unisonCfgInfo;
			if (stat(pUnisonCfg, &unisonCfgInfo) != 0) { 
                char szError[1024];
				pr (P_LTX_ALL | P_BOOT, "Couldn't stat file: %s\n.%s\n", pUnisonCfg, strerror_r(errno, szError, 1024)); 
				return NO;
			}
			unisonCfgMtime = unisonCfgInfo.st_mtime;
		}
		else
		{
			sprintf(userConfigFull, "%s/%s", pwrup_dir, unisonConfig);
			pUnisonCfg = userConfigFull;
		}

		bool bTrans = ( userCfgInfo.st_mtime - unisonCfgMtime ) > -1;

#if 0
	pr (P_BOOT, "\t ## 1 ## Session %d read_unison_config translate : %d\n", MTP_Client::GetSessionType(), bTrans ); 
	pr (P_BOOT, "\t ## 1 ## Session %d unison_config time %d :: user_config time %d :: diff %d\n", MTP_Client::GetSessionType(), 
														userCfgInfo.st_mtime, unisonCfgMtime, userCfgInfo.st_mtime - unisonCfgMtime); 
#endif

		if (!bTrans)
		{
			INI_FILE configIni( pUnisonCfg, INI_READ_ONLY );
			if ( configIni.Error() != INI_RET_OK )
			{
				pr ( P_BTUP, "ERROR: Cannot open config file: %s\n", pUnisonCfg ) ;
				return ( NO ) ;
			}
			configIni.Seek( TEST_HEAD_INVENTORY, NULL,INI_NOLOAD );
			bTrans = configIni.Error() != INI_RET_OK;
		}

#if 0
	pr (P_BOOT, "\t ## 2 ## Session %d read_unison_config translate : %d\n", MTP_Client::GetSessionType(), bTrans ); 
#endif

		if( bTrans)
		{
			strcpy(pwrup_config_file_name, "user_config");
			if (MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
				pr ( P_BTUP, "\nTester Powerup -- Using %s.\n\n", pwrup_config_file_name ) ;

			status = read_user_config_origin(config_file, err_queue);
			if (status == YES) {
				mode_t mask = umask(0);
				try {
					UnisonCfgManager translator(pUnisonCfg, err_queue, false);
					status = translator.translateUserCfg();

					//	want to improve chances that both restart_tester (utlinv) and
					//	program load (utlrt) use either user_config or unison_config and
					//	not a combination of the two. Otherwise user_config may use
					//	crate 100 (CX_CRATE) while results of unison_config creates
					//	crate 104 (GENERIC_CRATE) from RackInventory.
					//
					if (MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
					{
						string	myCommand = "touch " + string( pUserConfig );
						system( myCommand.c_str() );
					}

				} catch (logic_error& le) {
					pr ( P_BTUP, "%s\n", le.what()) ;
					pr_queue_add (err_queue, P_BTUP,"%s\n",  le.what());
					status = ( NO ) ;
				}
				umask(mask);
			}
			mapBaordCooment.clear();
			if(status == YES) {
				bTranslated = true;
#ifdef UI_TRANSLATION
				if(ui_translate!=NULL)
				{
					char* user_config_name = getenv("UT_USER_CONFIG");
					if (user_config_name)
						fprintf(stderr, "config for %s tester\n",user_config_name);
					else
						fprintf(stderr, "UT_USER_CONFIG is NULL\n");
	
					if(strcmp(user_config_name, "user_config")!=0){
						char unison_config_name[MAX_FNAME]={0};
						char* start = unison_config_name;
						char* pch = strstr(user_config_name, "user_config");
						if(pch){
							strncpy(start, user_config_name, pch-user_config_name);
							strncpy(start+(pch-user_config_name), "unison_config", 13);
							strcpy (start+(pch-user_config_name)+13, pch+11);
		
							fprintf(stderr, "%s\n",unison_config_name);
		
							link(pUnisonCfg, unison_config_name);
							unlink( pUnisonCfg );
						}
					}
				}
#endif //UI_TRANSLATION
			}

#if 0
	pr (P_BOOT, "\t ## 3 ## Session %d read_unison_config translate : %d\n", MTP_Client::GetSessionType(), bTrans ); 
#endif

			return status;
		}
	}
	else if (!pUnisonCfg)
	{
		if (using_sim) 
		{
			 pr (P_LTX_ALL | P_BOOT, "Cannot find file: %s\n", unisonConfig); 
			 pr_queue_add (err_queue, P_BTUP,"Cannot find file: %s\n", unisonConfig);
			 return NO;
		}
		else
		{
			UnisonCfgManager::create_crate(UnisonCfgManager::UCS_TEST_HEAD_INVENTORY, UnisonCfgManager::ST_UNDEFINED, &UnisonCfgManager::m_crateInfo[1]);
			UnisonCfgManager::create_crate(UnisonCfgManager::UCS_RACK_INVENTORY, UnisonCfgManager::ST_UNDEFINED, &UnisonCfgManager::m_crateInfo[3]);
		}
		return status;
	}
	
#if 0
	pr (P_BOOT, "\t ## 4 ## Session %d read_unison_config translated %d \n", MTP_Client::GetSessionType(), bTranslated ); 
#endif
	mode_t mask = umask(0);
	try {
		if (MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
			pr ( P_BTUP, "\nTester Powerup -- Using %s.\n\n", pwrup_config_file_name ) ;

		std::string invType, invVariation;
		UnisonCfgManager::ESystemType eSystemType = UnisonCfgManager::ST_UNDEFINED;
		std::string infType, infVariation;
		{
			UnisonCfgManager unisonCfg(pUnisonCfg, err_queue);

			UnisonCfgManager::ESystemType eSystemType = unisonCfg.findSystemType(invType, invVariation);

			unisonCfg.findInfrastructure(infType, infVariation);

			unisonCfg.readUnisonCfg(eSystemType);
		}

		if ( invType!=infType || invVariation!=infVariation)
		{
			UnisonCfgManager unisonCfg(pUnisonCfg, err_queue, false);
			unisonCfg.writeInfrastructure(invType.c_str(), invVariation.c_str()); 
		}
		bTranslated = true;
	} catch (logic_error& le) {
		//fprintf(stderr, "read_unison_config -- %s\n", str);
		pr ( P_BTUP, "%s\n", le.what()) ;
		pr_queue_add (err_queue, P_BTUP,"%s\n",  le.what());
		status = ( NO ) ;
	}
	umask(mask);
	return status;
}

BOOL read_user_config(const char *config_file, VOID **err_queue)
{
#if 0
	pr (P_BOOT, "\t ####### Session %d read_unison_config config file : %s\n", MTP_Client::GetSessionType(), config_file ); 
#endif

	if(!strcmp(config_file,"user_config"))
	{
		return read_unison_config(config_file, err_queue);
	}
	else
	{
		if (MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
			pr ( P_BTUP, "\nTester Powerup -- Using %s.\n\n", config_file ) ;

		return read_user_config_origin(config_file, err_queue);
	}
}

const char* pwrup_config_file()
{
	return pwrup_config_file_name;
}



