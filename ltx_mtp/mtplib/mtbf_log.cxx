//////////////////////////////////////////////////////////////////////////////////
//		Copyright 1999, LTX Corporation, Westwood, MA
//
//	Author: Shah Alam
//	mtbf_log.cxx
//
//	This file contains routines needed to create entries in the
//	tester_log.h* and tester_log_detail.h* files, as specified in
//	the Robustness/MTBF Project.
//
//	Revision History:
//
//      01-11-20  son    Modified read_user_config LTXun19063
//      01-08-13  ming   LTXun16180: LTX_TESTER_TYPE replaced with TESTER.
//      01-08-02  yux    Modified read_user_config to ignore comment line(with --)
//      00-12-18  vas    Added VX hardware baseline and VX4 crate type
//      99-06-02  alam   Added support for default pwrup files
//      99-05-14  alam   Created.
//
/////////////////////////////////////////////////////////////////////////////////////

#include <pwd.h>
#include <stdexcept>
#include "include/calendar.hxx"
#include "include/paths.h"
#include "include/pwrup_types.h"
#include "include/pwrup_structs.h"
#include "include/util.h"
#include "mtplib/mtbf_log.hxx"
#include "classlib/user_mode.hxx"
#include "classlib/tester.hxx"
#include "include/strlib_subs.h"
#include "mtplib/mtp_common.h"
#include <stdio.h>

#include "ConfigParser.h"

#include "CapArea.h"
using namespace LTXC;
using namespace Cosmos;

#include <stdlib.h>

extern	bool	LtxSoftwareUnitTest;
extern	bool	LtxNoLogEventInUnitTest;

using namespace std;
#ifdef _REENTRANT
inline int signal_mask(int how, const sigset_t* set, sigset_t* oset)
{
    return pthread_sigmask(how, set, oset);
}
#else
inline int signal_mask(int how, const sigset_t* set, sigset_t* oset)
{
    return sigprocmask(how, set, oset);
}
#endif

// Inventory related stuff
#include <dirent.h>
#include "include/inv_top_manager.h"

static char *ltx_testers = (char *) ltx_transform_path("/ltx/testers"); 
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");
static const char *default_user_config_name = "user_config";
static const char *default_unison_config_name = "unison_config";
static evu_UserMode user_mode = evu_GetUserMode(); // unsafe in signal handlers so do here

#define MAX_LOG_FILE_SIZE 120000


// Local functions

VOID write_log_line(FILE *tester_log, TEXT *event, TEXT *type, TEXT *object_name, TEXT *object_path, STS *sts);
VOID write_to_the_log(TEXT *tester_name, INT num_events, 
                      TEXT event_array[][LOG_EVENT_MAX_SIZE+1], 
                      TEXT type_array[][LOG_TYPE_MAX_SIZE+1], 
                      TEXT object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
                      TEXT object_path_array[][LOG_PATH_MAX_SIZE+1], 
                      user_config_struct *config_struct,
                      BOOL header_needed,
                      BOOL default_needed,
                      STS *sts, int active_head);

user_config_struct::user_config_struct()
{
  head_count = 1;
  tc_snum[0] = '\0';
  split_memory = NO;
  fusion_hf = NO; //default set no, read file to tell
  digital_crate = EVX_VX250; //default digital
  baseline = 2;
  max_digital_pin = 1024;
  hss_present = FALSE;
}

user_config_struct::~user_config_struct()
{
  head_count = 1;
  tc_snum[0] = '\0';
  split_memory = NO;
  fusion_hf = NO;
  digital_crate = EVX_VX250;
  baseline = 2;
  max_digital_pin = 1024;
  hss_present = FALSE;	
}


//-h- static void get_user_config_file(FILE *fp , char *USER_CFG)
//
//   RETURNS:  The name of the tester's user configuration file
//
//   user_config is the default configuration file name, but this can vary.
//   The actual file name can be extracted from the sys_pwrup_file by
//   searching for the keyword  "power_up"
//

static void get_user_config_file(FILE * fp, TEXT *user_config_name)
{
//TEXT file [MAX_PNAME];                // user_config file to check
    const int MAX_LINE = 256;             // size of line in file
    TEXT buffer [MAX_LINE];               // line from user_config file
    TEXT *ptr;                            // temporary text pointer
    TEXT power_up[] = "power_up";         // power_up file name
    BOOL pwrupfile_found = FALSE;         // power_up file found
    TEXT user_config_file [MAX_PNAME];    // actual user_config file name

    //  loop until the power_up file name is determined
    while (!(pwrupfile_found)
           && fgets(buffer, MAX_LINE, fp) != NULL)
    {
        // ignore comments.
        // Note: this original code is an error: only if "--" is at the
        // beginning that the whole line is for comment; it's possible that
        // the first part of the line is ok and use "--" at the end of the line
        // for comment - yux
        //ptr = strstr (buffer, "--");
        ptr = buffer;
        while (*ptr == ' ')
            ptr++;//skip blank char
        if (ptr && strstr(ptr, "--") == ptr)
            continue; //comment line
        //if (ptr != NULL)
        //  continue;

        if (!pwrupfile_found)
        {
            // look for the configuration file name 
            ptr = strstr (buffer, power_up);
            if (ptr != NULL)
            {
                ptr += strlen(power_up);
                if (sscanf(ptr, "%1024s", user_config_file) > 0)
                {
                    pwrupfile_found = TRUE;
                    strcpy(user_config_name, user_config_file);
                }
            }
        }
    }
    
    if (!pwrupfile_found)
    {
        strcpy(user_config_name, default_user_config_name);
    }
}

//-h- read_user_config (const char *tester_name, user_config_struct *&config_struct, STS *sts)
//
//
//      tester_name    - name of the tester to lookup
//      config_struct  - pointer to data from user_config file
//      sts            - error reporting mechanism,
//
//      Reads the head count, tc crate serial number, and split from the
//      user configuration file.  Also reads digital crate type and VX digital
//      hardware baseline level.
//      If user_config file cannot be read
//      the default values of the user_config_struct will not be changed
//
VOID read_user_config (const char *tester_name,
                       user_config_struct *&config_struct,
                       STS *sts,
                       boolean force)
{
    static boolean read_config = FALSE;
    static user_config_struct *local_config_struct = NULL;
    static TEXT old_tester_name[MAX_PNAME];

    // We only read the config file under the following conditions:
    //
    // 1. We're forcing a read for this tester
    // 2. We've never read the config file before for this tester
    // 3. We're trying to read the config file for a different tester name    
    //
    // Otherwise, we'll send back the user_config_struct that we filled before
    // instead of reading the user_config file again for no reason.
    //
    if((force == TRUE) || (read_config == FALSE) || (strcmp(leafname(tester_name), old_tester_name) != 0))
    {
      // Allocate a new user_config_struct instead of a local static so that the user_config_struct
      // destructor doesn't get called when other processes exit (mtplib is a shared library).
      if(local_config_struct)
        delete local_config_struct;      
      local_config_struct = new user_config_struct;
	  config_struct = local_config_struct;

	  // Commented out the following memset, as the constructor should have initialized all its members
      // Doing the memset, causes max_digital_pin to 0, which causes issues on TPA where
      // it used for array bound checking against valid set of digital pins.
      // memset( local_config_struct, 0, sizeof( user_config_struct ) );

      strcpy(old_tester_name, ""); // initialize old_tester_name, we may exit due to errors.

        //move these local variables inside because they are not used if already
        //read and not force - yux
        FILE       *pwrup_file;
		FILE       *user_config ;
		TEXT        line[256] ;
		TEXT        unison_config_name[MAX_PNAME]={0};
        TEXT        user_config_name[MAX_PNAME]={0};
        TEXT        pwrup_fname[MAX_PNAME]={0};
		TEXT        fname[MAX_PNAME]={0};
		TEXT       *token, *colon;
		INT         i;
		char    	unison_config_path[MAX_PNAME]={0};

		//	set some default values
		//
        local_config_struct->head_count		 = 1;
	    local_config_struct->hss_present	 = TRUE;
        local_config_struct->split_memory	 = NO;
        local_config_struct->digital_crate	 = EVX_FX1;
		local_config_struct->max_digital_pin = 512;
        local_config_struct->test_head		 = EVX_EX_HEAD;
        local_config_struct->fusion_hf		 = NO;

		////////////////////////////////////////////////////////////////////////////
		// if the tester_name includes "/", assume a full tester path was
		// specified, otherwise look in the default testers directory...
		if (strchr(tester_name, '/')) 
		{
			sprintf(pwrup_fname,"%s/pwrup/sys_pwr_up", tester_name);
			sprintf(fname,"%s/pwrup/", tester_name);
		} 
		else 
		{
			if ( true == LtxSoftwareUnitTest ) 
			{
				strcpy( fname, "./" );
			} 
			else 
			{
				const char *testerDir = GetTesterDir(tester_name);

				// if the tester_dir exists, this means the tester_name is valid, then
				if (testerDir) {
					sprintf(pwrup_fname,"%s/pwrup/sys_pwr_up", testerDir);
					sprintf(fname,"%s/pwrup/", testerDir);
				} else {
					//try to open the default one
					fprintf(stderr, "Warning: cannot determine the actual tester type for '%s'.\n"
							"Will use the tester info specified in the default system files in\n"
							"%s/sys/ directory.\n", 
							tester_name, ltx_path);
					sprintf(pwrup_fname,"%s/sys/sys_pwr_up",ltx_path);
					sprintf(fname,"%s/sys/", ltx_path);
				}
			}
		}
		pwrup_file = (strlen(pwrup_fname) > 0) ? fopen( pwrup_fname, "r" ) : NULL;
		if ( pwrup_file != NULL )
		{
			get_user_config_file(pwrup_file, user_config_name);
			fclose(pwrup_file);
		}
		else
		{
			strcat(user_config_name, default_user_config_name);
		}

///////////////////////////////////////////////////////////////////////////////////////////////
		strcpy(unison_config_name, fname);
		strcat(unison_config_name, default_unison_config_name);

		strncat(fname, user_config_name, sizeof(fname) - strlen(fname) - 1);

		struct stat userCfgInfo;
		int iStatUserConfig = stat(fname, &userCfgInfo);
		struct stat unisonCfgInfo;
		int iStatUnisonConfig = stat(unison_config_name, &unisonCfgInfo);

		if(!iStatUnisonConfig && (iStatUserConfig || userCfgInfo.st_mtime < unisonCfgInfo.st_mtime))
		{
			// Reading unison_config file

			EVX_INI_FILE configIni( unison_config_name, EVX_INI_READ_ONLY );
	
			if(configIni.Error() != EVX_INI_RET_OK)
			{
				sts->error(STS_ERROR, "Error: Could not open unison config file:\n%s\n",unison_config_name);
				return ;
			}

			int iBaseLines=0;
	
			configIni.Seek( HSS_INVENTORY, NULL, EVX_INI_NOLOAD );
			if (configIni.Error() == EVX_INI_RET_OK)
				local_config_struct->hss_present = TRUE;

			configIni.Seek( BASELINES, "DigitalBaseline" );
			if (configIni.Error() == EVX_INI_RET_OK) 
			{
				iBaseLines = configIni.ReadInt(); 
				if (configIni.Error() != EVX_INI_RET_OK)
					sts->error(STS_ERROR,"Error: Invalid \"DigitalBaseline\" defined in the [\"BASELINES\"] section in unison_config file.");
				else 
					local_config_struct->baseline = iBaseLines;
			}
			read_config = TRUE;
			strcpy(old_tester_name, leafname(tester_name));
		}
//////////////////////////////////////////////////////////////////////////////
		else
		{
			// Reading user_config file

			bool bHssInvent=false;
			bool found_baseline = false;
			char *szBaseLines  = NULL;
            char* l;
	
			if (user_config = fopen ( fname, "r" )) {
				boolean found_head = FALSE;
				boolean found_ser_num = FALSE;
				boolean found_split = FALSE;
				boolean found_crate_th = FALSE;  //Test Head Crate
				boolean found_digital = FALSE;
				boolean found_baseline = FALSE;
				boolean found_max_dig_pin = FALSE;

				fseek(user_config,0,SEEK_SET);
				//We'll try to find the head count and tc crate serial number until
				//the end of the user_config file
				while (fgets (line, 256, user_config) != NULL)
				{
					//if it's a comment line, read next one, note comment line start
					//with "--" but can be followed by anything
					if (strncmp(line, "--", 2) == 0)
						continue;	
				
					if (strstr(line, "HSS_BUS")!=NULL)
						local_config_struct->hss_present = TRUE;
				
					// StepBUs 1 is present - therefore hss isn't there
					if (strstr(line, "STEP_BUS_ADAP")!=NULL)
						local_config_struct->hss_present = FALSE;
			
					//Note: intentionally keep the newline char ('\n') so all the strtok_r won't
					//return NULL
					//get the location for ":"
					colon = strchr(line, ':');
		
					//Find first token in the line
					token = strtok_r(line, " \t", &l);
		
					//Check if we found the HEAD_COUNT
					if ( strcmp( token, "HEAD_COUNT") == 0)
					{
						//Found HEAD_COUNT, actual head count value is the next token
						token = strtok_r(NULL," ", &l);
		
						//If there is no second token, then we leave
						//head_count as default
						if (token != NULL)
							local_config_struct->head_count = atoi(token);
		
						found_head = TRUE;
					}
					//Check if we found the SPLIT_MEMORY
					else if ( strcmp( token, "SPLIT_MEMORY") == 0)
					{
						//Found SPLIT_MEMORY, actual SPLIT_MEMORY value is the next token
						token = strtok_r(NULL," ", &l);
		
						//If there is no second token, then we leave
						//SPLIT_MEMORY alone (defaults to NO)
						if (token != NULL)
						{
							if(!strncmp(token, "NO", 2))
								local_config_struct->split_memory = NO;
							else if(!strncmp(token, "YES", 3))
								local_config_struct->split_memory = YES;
						}
						found_split = TRUE;
					}
					//Check if we found a CRATE line
					else if (strcmp(token, "CRATE") == 0)
					{
						//Found a CRATE line. Next token will tell the crate type
						token = strtok_r(NULL, " :", &l);
		
						//We are looking for the "TC" crate
						if (strcmp(token, "TC") == 0)
						{
							//Now get the TC crate serial number
		
							// SPR 76879 - in the old days a person would have to type
							// the TC serial number by hand into the user_config file.
							// That is no longer done, so the serial number is always "?"
							// Because the parsing here is place dependent the code is 
							// left the same, but the tc_snum is overwritten with
							// the real number gotten from the new routine.
							token = strtok_r(NULL, " ", &l);
		
							for (i=0; i < 3 && token != NULL; i++)
								token = strtok_r(NULL, "-", &l);
		
							if (token != NULL)
							{
								token = strtok_r(NULL, " ", &l);
								if (token != NULL)
									strcpy(local_config_struct->tc_snum, token);
							}
		
							TEXT tester_dir[MAX_PNAME];
							TEXT ucsn[UCSN_LENGTH+1];
							TEXT uc_name[UC_NAME_LENGTH+1];
							if (strchr(tester_name, '/'))
								sprintf(tester_dir,"%s", tester_name);
							else
								sprintf(tester_dir,"%s/%s", ltx_testers, tester_name);
		
							WORD ucsn_status = mtp_get_unique_crate_serial_number(ucsn);
							// These 2 statuses indicate that we found something valid.
							// What we find this way, even if it is truncated or all zeros, 
							// it is more valid
							// than what was in user_config, so we copy this.
							// Other return codes indicate an error and we just leave what
							// we found in user_config.
							if (( ucsn_status == UCSN_OK) || 
								(ucsn_status == UCSN_TRUNCATED) ||
								(ucsn_status == UCSN_SN_ALL_ZEROS)) {
								//spr:161388 - Klocwork (ABV.MEMBER)
								strncpy(local_config_struct->tc_snum, ucsn, sizeof(local_config_struct->tc_snum));
								//strcpy(local_config_struct->tc_snum, ucsn);
							}
							found_ser_num = TRUE;
						}
						else if (strcmp(token, "TH") == 0)  //We are looking for a "TH" crate
						{
							//Now get the TH crate type
							token = strtok_r(NULL, " ", &l);
		
							if ( (strncmp(token, "TH_HF_VX4", 9) == 0 ) )
							{
								local_config_struct->digital_crate = EVX_VX4;
								local_config_struct->test_head = EVX_HFi_HEAD;
								found_digital = TRUE;
							}
							else if ( (strncmp(token, "TH_HF_VX5_EPC", 13) == 0 )  )
							{
								local_config_struct->digital_crate = EVX_VX5_EPC;
								local_config_struct->test_head = EVX_HFi_HEAD;
								found_digital = TRUE;
							}
							else if ( (strncmp(token, "TH_HF_VX5", 9) == 0 )  )
							{
								local_config_struct->digital_crate = EVX_VX5;
								local_config_struct->test_head = EVX_HFi_HEAD;
								found_digital = TRUE;
							}
							else if ( (strncmp(token, "TH_HF_VX6", 9) == 0 )  )
							{
								local_config_struct->digital_crate = EVX_VX6;
								local_config_struct->test_head = EVX_HFi_HEAD;
								found_digital = TRUE;
							}
		 
							if (strncmp(token, "TH_HF", 5) == 0) //HF test head
							{
								local_config_struct->fusion_hf = YES;
								found_crate_th = TRUE;
							}
							else //not HF head
							{
								local_config_struct->fusion_hf = NO;
								found_crate_th = TRUE;
							}
						}
						else
						{
							//We are either look at crate that has a digital number or digital crate
							//e.g. CRATE 31 : SMS_CRATE, or CRATE : VX250
							if(token != NULL)
							{
								//check if this is a VX crate
								//	fprintf(stderr, "read_config_file: token = (%s)\n", token);
								if(strncmp(token, "VX250", 5) == 0)
								{
									local_config_struct->digital_crate = EVX_VX250;
									local_config_struct->test_head = EVX_HF_HEAD;
									found_digital = TRUE;
								}
								else if(strncmp(token, "VX500", 5) == 0)
								{
									local_config_struct->digital_crate = EVX_VX500;
									local_config_struct->test_head = EVX_HF_HEAD;
									found_digital = TRUE;
								}
								else
								{
									//crate with a digit number, 'token' is the number
									//note that "line" is already tokenized, it's not the original line
									if (colon && token < colon) //compare the pointer int value
									{
										/* There are numerous CX Head types now, if we have a CX_TESTHEAD_CRATE_NUM
										   then we have a valid EVX_CX crate, no need to compare testhead token */
										if (atoi(token) == CX_TESTHEAD_CRATE_NUM) 
										{
											//pass the number
											token = strtok_r(NULL, " :\n", &l);//don't keep newline char
											//CX tester
											local_config_struct->hss_present = TRUE;
		
											// If VX_BASELINE is present - it's FX1 tester
											if (!found_baseline)
												local_config_struct->digital_crate = EVX_CX;
											else
											  local_config_struct->digital_crate = EVX_FX1;
											
											if (!strcmp(token, "DX_TESTHEAD"))     
												local_config_struct->test_head = EVX_DX_HEAD;
											else if (!strcmp(token, "MX_TESTHEAD"))     
												local_config_struct->test_head = EVX_MX_HEAD;
											else if (!strcmp(token, "LX_TESTHEAD"))     
												local_config_struct->test_head = EVX_LX_HEAD;
											else if (!strcmp(token, "CX_TESTHEAD"))     
												local_config_struct->test_head = EVX_CX_HEAD;
											else if (!strcmp(token, "MX20C_TESTHEAD"))  
												local_config_struct->test_head = EVX_MX20C_HEAD;
											else   
											  local_config_struct->test_head = EVX_EX_HEAD;
		
											found_digital = TRUE;
										}
										else if (atoi(token) == GENERIC_TESTHEAD_CRATE_NUM) 
										{
											//pass the number
											token = strtok_r(NULL, " :\n", &l);//don't keep newline char
											if (strcmp(token, "GENERIC_TESTHEAD") == 0)     
												local_config_struct->test_head = EVX_GENERIC_HEAD;
											local_config_struct->hss_present = FALSE;
		
											//	pretend to be a CX (or FX1)
											//
											// If VX_BASELINE is present - it's FX1 tester
											if (!found_baseline)
											  local_config_struct->digital_crate = EVX_CX;
											else
											  local_config_struct->digital_crate = EVX_FX1;
		
											found_digital = TRUE;
										}
									}
								}
							}
						}
					}
					else if (strcmp(token, "VX_BASELINE") == 0)
					{
						// Found BASELINE, actual baseline value is the next token
						token = strtok_r(NULL," ", &l);
		
						// If there is no second token, then we leave
						// baseline as default
						if (token != NULL)
							local_config_struct->baseline = atoi(token);
		
						// If VX_BASELINE is present on CX tester - it's FX1 tester
						if (local_config_struct->digital_crate == EVX_CX)
							local_config_struct->digital_crate = EVX_FX1;
		
						found_baseline = TRUE;
				  }
				
				//Check if we found a MAX_DIGITAL_PIN line
					else if (strcmp(token, "MAX_DIGITAL_PIN") == 0)
					{
						// Found MAX_DIGITAL_PIN, actual max pin value is the next token
						token = strtok_r(NULL," ", &l);
		
						// If there is no second token, then we leave
						// maximum digital pin as default
						if (token != NULL)
							local_config_struct->max_digital_pin = atoi(token);
		
						found_max_dig_pin = TRUE;
		
				}
					if((found_head) && (found_ser_num) &&
					   (found_split) && (found_digital) &&
					   (found_baseline) && (found_crate_th)&&
				   (found_max_dig_pin))
					{
						break;  // stop looking at file if all were found.
					}
		
				}
		
				// if default to EVX_FX1 and MAX_DIGITAL_PIN is not specified
				if ((!found_max_dig_pin) && ( local_config_struct->digital_crate == EVX_FX1 )) 
					local_config_struct->max_digital_pin = 512;
		
				//Close configuration file and return
				fclose(user_config);
				read_config = TRUE;
				strcpy(old_tester_name, leafname(tester_name));
			}
		}
	}
	config_struct = local_config_struct;
	return;
}

//-h- read_user_config (TEXT *tester_name,
//
//
//      tester_name    - name of the tester to lookup
//      sts            - error reporting mechanism,
//
VOID read_user_config (const char	*tester_name,
                      const char	*board_name,
                      int			crate_num,
                      int			&numSlots,
					  SlotSnumStruct slot_snum[],
                      STS	*sts)
{
	stringstream readError;

	FILE       *pwrup_file;
	FILE       *user_config ;
	TEXT        line[256] ;
	TEXT        upwrup_fname[MAX_PNAME];
	TEXT        pwrup_fname[MAX_PNAME];
	TEXT        user_config_name[MAX_PNAME];
	TEXT        ufname[MAX_PNAME];
	TEXT        fname[MAX_PNAME];
	TEXT        fname_default[MAX_PNAME];
	TEXT       *token, *colon;
	INT         idx;
	TEXT        unison_config_name[MAX_PNAME]={0};

	numSlots  = 0;		//	initialize right away in case caller did not

	//Build complete file name

	// First, we need to look in the tester sys_pwrup file to see what the 
	// actual name of the configuration file is...
        
	// if the tester_name includes "/", assume a full tester path was
	// specified, otherwise look in the default testers directory...
	if ( LtxSoftwareUnitTest )
	{
		strcpy(fname, "./");
	}
	else
	{
		if (strchr(tester_name, '/'))
		{
			sprintf(upwrup_fname,"%s/unison_pwrup/sys_pwr_up", tester_name);
			sprintf(pwrup_fname,"%s/pwrup/sys_pwr_up", tester_name);
			sprintf(ufname,"%s/unison_pwrup/", tester_name);
			sprintf(fname,"%s/pwrup/", tester_name);
		}
		else
		{
			const char *testerDir = GetTesterDir(tester_name);
				
			// if the tester_dir exists, this means the tester_name is valid, then
			// use the sys_pwr_up file for this tester.  Otherwise use the
			// sys_pwr_up in the default testers directory...
			if (testerDir)
			{
				sprintf(upwrup_fname,"%s/unison_pwrup/sys_pwr_up", testerDir);
				sprintf(pwrup_fname,"%s/pwrup/sys_pwr_up", testerDir);
				sprintf(ufname,"%s/unison_pwrup/", testerDir);
				sprintf(fname,"%s/pwrup/", testerDir);
			}
			else
			{
				//try to open the default one
				fprintf(stderr, "Warning: cannot determine the actual tester type for '%s'.\n"
						"Will use the tester info specified in the default system files in\n"
						"%s/sys/ directory.\n", 
						tester_name, ltx_path);
				sprintf(pwrup_fname,"%s/sys/sys_pwr_up",ltx_path);
				sprintf(fname,"%s/sys/", ltx_path);
			}
		}
	
		/* Open pwrup file */
		pwrup_file = fopen ( upwrup_fname, "r");
		if (pwrup_file == NULL)
			pwrup_file = fopen ( pwrup_fname, "r");
		if (pwrup_file != NULL)
		{
			get_user_config_file(pwrup_file, user_config_name);
			fclose(pwrup_file);
		}
		else
		{
			strcpy(user_config_name, default_user_config_name);
		}
	}
	
	
	CommonSys::ConfigParser unisonConfig;
	//get real unison_config file name in case we're using BuildId syntax (unison_config.<BuildId #>.BuildId) 
    std::string realUnisonConfigFileName = unisonConfig.findBuildConfigFile(string(unisonConfig.getConfigFile()));

	//if passed in active unison config, use that, otherwise, default 'unison_config'
	if (!realUnisonConfigFileName.empty())
	{
		strcat(unison_config_name, realUnisonConfigFileName.c_str());
	}
	else
	{
		strcpy(unison_config_name, fname); //path
		strcat(unison_config_name, default_unison_config_name);
	}
	
    
	strcat(ufname, user_config_name);
	strncat(fname, user_config_name, sizeof(fname) - strlen(fname) - 1);
/////////////////////////////////////////////////////////////////////////////////////////////////
	struct stat userCfgInfo;
	int iStatUserConfig = stat(fname, &userCfgInfo);
	struct stat unisonCfgInfo;
	int iStatUnisonConfig = stat(unison_config_name, &unisonCfgInfo);

    //if found unison_config AND (did not find user_config OR found user_config but its timestamp is older than unison_config timestamp)
	if(!iStatUnisonConfig && (iStatUserConfig || userCfgInfo.st_mtime < unisonCfgInfo.st_mtime))
	{
		enum EBoardAttr {
			UCS_BOARD_PREFIX,
			UCS_BOARD_ID,
			UCS_BOARD_VARIATION,
			UCS_BOARD_REVISION,
			UCS_BOARD_SERIAL,
			UCS_BOARD_ALL_ATTR,
		};

		// Reading unison_config file
		EVX_INI_FILE configIni( unison_config_name, EVX_INI_READ_ONLY );

		if(configIni.Error() != EVX_INI_RET_OK)
		{
			sts->error(STS_ERROR, "Error: Could not open unison config file:\n%s\n",unison_config_name);
			return ;
		}

		const char	*section = NULL; 
		switch (crate_num) {
		case 100:
		case 104:
			section = "RackInventory";
			break;
		case 101:
		case 105:
			section = "TestHeadInventory";
			break;
		default:
			return;
		}

		try 
		{
			configIni.Seek( section, NULL, EVX_INI_NOLOAD);
			EVX_INI_RET error = configIni.Error();
	
			if ( error != EVX_INI_RET_OK)
			{
				if(error == EVX_INI_RET_NOSECTION ){
					return;
				}
				else if(error != EVX_INI_RET_NOVARIABLE ){
					readError << "ERROR - in file unison_config" << endl;
					readError << "       Input/output error." << endl;
					throw logic_error(readError.str());
				}	
			}
			char *slotVar = NULL;
			for (;;) {
				configIni.Delimiters(" =,");

				// read next variable
				configIni.Seek( NULL, NULL);
				error = configIni.Error();
				if ( error != EVX_INI_RET_OK)
				{
					if(error == EVX_INI_RET_NOVARIABLE) {
						break;
					}
					if(error == EVX_INI_RET_IOERR ){
						readError << "ERROR - in file unison_config" << endl;
						readError << "       Input/output error." << endl;
						throw logic_error(readError.str());
					}	
					else
					{
						readError << "ERROR - in file unison_config" << endl;
						readError << "       Unknown error." << endl;
						throw logic_error(readError.str());
					}
				}

				slotVar = configIni.ReadVariable();

				if(slotVar[0]!='S') 
					continue;
				
				char *endPtr = NULL;
				int slot = strtol( &slotVar[1], &endPtr, 10 );
				if ( endPtr == &slotVar[1] )	//	no number found
					continue;

				char* boardName  = configIni.ReadString();

				error = configIni.Error();
				if(error != EVX_INI_RET_OK) 
					continue;

				if(strcmp(boardName, board_name)!=0)
					continue;

				slot_snum[ numSlots ].slot_num = slot;

				configIni.Delimiters(" =,-");
				try {
					for(int i=0; i < UCS_BOARD_ALL_ATTR; i++) {
						char* val  = configIni.ReadString();

						if(*val==0)
							throw 1;
	
						error = configIni.Error();
						if(error != EVX_INI_RET_OK)
							throw 1;
							
						if (i== UCS_BOARD_PREFIX)
						{
							/*Get prefix */
							char	*endPtr = NULL;
							slot_snum[ numSlots ].prefix = strtol( val, &endPtr, 10 );
							if ( endPtr == val )	//	no number found
								throw 1;
						}
						else
						if (i == UCS_BOARD_ID)
						{
							/*Get board id */
							char *endPtr = NULL;
							slot_snum[ numSlots ].part_num = strtol( val, &endPtr, 10 );
							if ( endPtr == val )	//	no number found
								throw 1;
						}
						else
						if (i == UCS_BOARD_VARIATION)
						{
							/* Get board variation.*/                 
							char *endPtr = NULL;
							slot_snum[ numSlots ].variation = strtol( val, &endPtr, 10 );
							if ( endPtr == val )	//	no number found
								throw 1;
						}
						else
						if (i == UCS_BOARD_REVISION)
						{
							configIni.Delimiters(" =,");
							/* Get board rev level. */  
						
							slot_snum[ numSlots ].rev_level= val[0]=='?' ? 0 : *( WORD *)val;
						}
						else
						if (i == UCS_BOARD_SERIAL)
						{
							/* Get board serial number. */  
							slot_snum[ numSlots ].ser_num = strtol( val, NULL, 10 );
						}
					}
				} catch (int i) {
					continue;
				}
				numSlots++;
			}
		}
		catch (logic_error& le){
			sts->error(STS_ERROR, le.what());
		}
	}
/////////////////////////////////////////////////////////////////////////////////////////////////
    //use user_config instead
	else
	{
			/* Now open the actual configuration file */
		if (!(user_config = fopen ( ufname, "r" )) || fgets(line,256,user_config)==NULL)
		{
			if (!(user_config = fopen ( fname, "r" )) || fgets(line,256,user_config)==NULL)
			{
				//try to open the default one
				sprintf(fname_default,"%s/sys/%s", ltx_path, default_user_config_name);
				if (!(user_config = fopen ( fname_default, "r" )))
				{
					sts->error(STS_ERROR, "Error: Could not open user config  files: \n  [%s]\n  [%s]",
						   fname,fname_default);
					return ;
				}
			}
		}
	
		fseek(user_config,0,SEEK_SET);
	
		bool 	crateNotFound = true;
		while (fgets (line, 256, user_config) != NULL)
		{
			//	printf( "\t Line : %s\n", line );
	
			//	if it's a comment line, read next one, note comment line start
			//
			int		length = strlen( line );
			bool	commentLine = false;
			for ( idx = 0; idx < length - 1; idx++ )
			{
				if ( strncmp( line + idx, "--", 2 ) == 0 )
				{
					commentLine = true;
					break;
				}
				if ( false == isspace( *(line + idx) ) )
				{
					break;	//	must be white space for comment to start at beginning of line
				}
			}
			if ( commentLine )
			{
				continue;
			}
	
			char 	*commentStart = strstr( line, "--" );		//	comment but not at start of line
			if ( commentStart != NULL )
			{
				*commentStart = '\0';							// leave out end of line after comment
			}
			//	printf( "\t      : %s\n", line );
	
			char	*strPtr = strstr( line, "CRATE" );
			char	*nextPtr;
			if ( strPtr )		//	found a crate
			{
				crateNotFound = true;	//	found a new crate but it may not be the correct one
				int	crateNum = strtol( strPtr + 5, NULL, 10 );
				if ( crateNum == crate_num )
				{
					crateNotFound = false;	//	found the right crate
				}
				continue;
			}
			if ( crateNotFound )
			{
				continue;		//	nothing to see here yet since not in the correct crate
			}
	
			char 	*boardStr = strstr( line, board_name );
			if ( boardStr == NULL )
			{
				continue;
			}
			if ( strncmp( boardStr, board_name, strlen( board_name ) ) != 0 )
			{
				continue;			//	this was not the real string after all
			}
			boardStr += strlen( board_name );	//	point past string
			if ( false == isspace( *boardStr ) )
			{
				continue;			//	needed to be white space
			}
	
			strPtr = strchr( line, 'P' );
			if ( strPtr )
			{
				strPtr += 1;
				int	slotNum	= strtol( strPtr, &nextPtr, 10 );
				if ( nextPtr == strPtr )
				{
					continue;		//	couldn't get the slot for some reason
				}
				//	printf( "\t#### slot # %d\n", slotNum );
				if((crate_num == 100) || (crate_num == 104)) {
					if     (slotNum == 20) slot_snum[ numSlots ].slot_num = 209; // default user   meter at gpib address 20
					else if(slotNum == 22) slot_snum[ numSlots ].slot_num = 208; // default system meter at gpib address 22
					else if(slotNum == 24) slot_snum[ numSlots ].slot_num = 214; // default dctm   meter at gpib address 24
					else                   slot_snum[ numSlots ].slot_num = slotNum;
				}
	
				BOARD_DATA	boardData;
				memset( &boardData, 0, sizeof( boardData ) );
				strPtr = boardStr;
	
				//	extract the prefix
				//
				boardData.pn_pfx = strtol( strPtr, &nextPtr, 10 );
				if ( strPtr == nextPtr )	//	no number found
				{
					boardData.pn_pfx = 0;
				}
				strPtr = nextPtr;
				//	printf( "\t#### prefix    %d\n", boardData.pn_pfx );
				slot_snum[ numSlots ].prefix = boardData.pn_pfx;
	
				nextPtr = strchr( strPtr, '-' );
				if ( nextPtr )
				{
					strPtr = nextPtr + 1;
				}
				else
				{
					continue;
				}
	
				//	extract the part number (id)
				//
				boardData.id = strtol( strPtr, &nextPtr, 10 );
				if ( strPtr == nextPtr )	//	no number found
				{
					boardData.id = 0;
				}
				strPtr = nextPtr;
				//	printf( "\t#### part num  %d\n", boardData.id );
				slot_snum[ numSlots ].part_num = boardData.id;
	
				nextPtr = strchr( strPtr, '-' );
				if ( nextPtr )
				{
					strPtr = nextPtr + 1;
				}
				else
				{
					continue;
				}
	
				//	extract the variation
				//
				boardData.variation = strtol( strPtr, &nextPtr, 10 );
				if ( strPtr == nextPtr )	//	no number found
				{
					boardData.variation = 0;
				}
				strPtr = nextPtr;
				//	printf( "\t#### variation %d\n", boardData.variation );
				slot_snum[ numSlots ].variation = boardData.variation;
	
				nextPtr = strchr( strPtr, '-' );
				if ( nextPtr )
				{
					strPtr = nextPtr + 1;
				}
				else
				{
					continue;
				}
	
				nextPtr = strchr( strPtr, '-' );	//	save this
				if ( nextPtr )
				{
					*nextPtr = '\0';
				}
	
				//	extract the revision which is is alphanumeric
				//
				boardData.rev_level = 0;
				if ( strPtr && (*strPtr != '?') )
				{
					strcpy( (char *)(&boardData.rev_level), strPtr );
				}
				//	printf( "\t#### revision  %X : %s\n", boardData.rev_level, strPtr );
				slot_snum[ numSlots ].rev_level = boardData.rev_level;
	
				strPtr = nextPtr + 1;
				if ( nextPtr )
				{
					strPtr = nextPtr + 1;
				}
				else
				{
					continue;
				}
	
				//	extract the serial number
				//
				boardData.snum = strtol( strPtr, &nextPtr, 10 );
				if ( strPtr == nextPtr )	//	no number found
				{
					boardData.snum = 0;
				}
				strPtr = nextPtr;
				//	printf( "\t#### sernum    %ld\n", boardData.snum );
				slot_snum[ numSlots ].ser_num = boardData.snum;
	
				numSlots++;
				//	printf( "\n" );
			}
		}
		fclose( user_config );
	}
}

// Writes the actual line to the open file
VOID write_log_line(FILE *tester_log, TEXT *event, TEXT *type, TEXT *object_name, TEXT *object_path, STS *sts)
{
    INT      object_path_sz;                  
    TEXT     object_real_path[MAX_PNAME];
    TEXT     holdBuffer[LOG_LINE_MAX_SIZE+1];
    TEXT     finalBuffer[LOG_LINE_MAX_SIZE+1];
    TEXT     formatString[50]; // temporarily holds strings like "%-11.11s"
    Calendar cal;

    //Find the "real" directory /ltx is pointing to
    object_path_sz = readlink(object_path, object_real_path, MAX_PNAME);  
    if (object_path_sz == -1)                                 
        strcpy(object_real_path, object_path);                      
    else                                                  
        object_real_path[object_path_sz] = 0;                           
    
    // Make sure we're using the correct "real" directory info we want
    // (VX500, VX4, etc point to DNT (with the readlink above), but we want to log the true tester type)
    if((strcmp(event, "restart") == 0) || (strcmp(event, "crash") == 0) || \
       (strcmp(event, "stop") == 0)) 
      {
        if(strcmp(object_real_path, "DNT") == 0)
          sprintf(object_real_path, "%s-->DNT", object_path);
      }

    //Write date  
    sprintf(finalBuffer, "%s  ", cal.get_gmt_string("%Y-%m-%d"));
    
    //Write time, event and type  
    sprintf(formatString, "%%s  %%-%d.%ds  %%-%d.%ds  ", 
            LOG_EVENT_MAX_SIZE, LOG_EVENT_MAX_SIZE, LOG_TYPE_MAX_SIZE, LOG_TYPE_MAX_SIZE);
            
    sprintf(holdBuffer, formatString, cal.get_gmt_string("%H:%M:%S"),event,type); 
    strncat(finalBuffer, holdBuffer, sizeof(finalBuffer) - strlen(finalBuffer) - 1);

    //Write object name and object path  
    //LTXun21937 If this is one of the events listed below use the node qualified path .
    //Note that for those events we use the object_path and not the object_real_path
    //because the call to readlink above gave us the text of the link, which was not
    //always resolved to the right place.
    //LTXun22536 Handle cal/checker events: pass, fail, halt, execute.
    //  Note that event unknown seen in /vobs/ltx_libs/sys_diag/checker_std.mod
    //  is not being handled. "unknown" may be used by other systems that do
    //  not send a path name in that position.
    sprintf(formatString, "%%-%d.%ds %%s\n", LOG_OBJECT_MAX_SIZE, LOG_OBJECT_MAX_SIZE);
            
    if ((strcmp(event, "load") == 0) || (strcmp(event, "restart") == 0)
        || (strcmp(event, "unload") == 0) || (strcmp(event, "stop") == 0)
        || (strcmp(event, "repower") == 0) || (strcmp(event, "reboot") == 0)
        || (strcmp(event, "overlay") == 0) || (strcmp(event, "crash") == 0)
        || (strcmp(event, "pass") == 0) || (strcmp(event, "fail") == 0)
        || (strcmp(event, "halt") == 0) || (strcmp(event, "execute") == 0)) {
        sprintf(holdBuffer, formatString, object_name, node_relative_path(object_path)); 
    }
    else {
        sprintf(holdBuffer, formatString, object_name, object_real_path);                        
    }
    strncat(finalBuffer, holdBuffer, sizeof(finalBuffer) - strlen(finalBuffer) - 1);
    
    // Now that the string is complete write it to the log file.
    fprintf(tester_log, "%s", finalBuffer);
}

//-h- log_event(TEXT *tester_name, TEXT *event, TEXT *type, TEXT *object_name, TEXT *path, STS *sts)
// 
//	
//  	tester_name - name of the tester to generate log for
//	type	    - type of the event or the type of the object
//	object_name - name of the object generating event
//      path        - path associated with object_name
//      sts         - error reporting mechanism,
//
//	Creates arrays of 1 for each of the elements and calls log_event_array
//      to do the logging.
//
VOID log_event(const TEXT *tester_name,const TEXT *event,const TEXT *type,const TEXT *object_name,const TEXT *object_path, STS *sts, int active_head)
{
    if (LtxSoftwareUnitTest && LtxNoLogEventInUnitTest)
        return;

    if (tester_name == NULL || event == NULL || type == NULL || object_name == NULL || object_path == NULL || sts == NULL)
        return;

    TEXT event_array      [1][LOG_EVENT_MAX_SIZE+1];
    TEXT type_array       [1][LOG_TYPE_MAX_SIZE+1];
    TEXT object_name_array[1][LOG_OBJECT_MAX_SIZE+1];
    TEXT object_path_array[1][LOG_PATH_MAX_SIZE+1];

    // Let's pend all signals this process/thread currently handles
    // while in this code region.
    // This guarantees the event will be logged successfully.
    // Note: this routine is used by many different application.
    // Some of them might be multithreaded.  So, we have to make
    // sure our code is safe in multithreaded environment.
    sigset_t old_mask_set; // to hold old mask set
    sigset_t new_mask_set; // to hold new mask set

    sigfillset(&new_mask_set); // fill the set with all signals supported by the system

    // unblock signals we do not want to block
    // Note, according to the sigprocmask unix manual, we should not mask
    // out synchronous signals, or else the calling thread/process will
    // be killed if one of these synchronous signals is delivered to it.
    sigdelset(&new_mask_set, SIGILL);
    //sigdelset(&new_mask_set, SIGABRT);
    sigdelset(&new_mask_set, SIGFPE);
    sigdelset(&new_mask_set, SIGBUS);
    sigdelset(&new_mask_set, SIGSEGV);
    sigdelset(&new_mask_set, SIGSYS);

    BOOL isNewMaskSet = TRUE;
    if (signal_mask(SIG_BLOCK, &new_mask_set, &old_mask_set) < 0)
    {
        char szError[1024]; 
        isNewMaskSet = FALSE;
        fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
    }
    
    strncpy(event_array[0], event, LOG_EVENT_MAX_SIZE);
    event_array[0][LOG_EVENT_MAX_SIZE] = '\0';

    strncpy(type_array[0], type, LOG_TYPE_MAX_SIZE);
    type_array[0][LOG_TYPE_MAX_SIZE] =  '\0';

    strncpy(object_name_array[0], object_name, LOG_OBJECT_MAX_SIZE) ;
    object_name_array[0][LOG_OBJECT_MAX_SIZE] =  '\0';

    strncpy(object_path_array[0], object_path, LOG_PATH_MAX_SIZE) ;
    object_path_array[0][LOG_PATH_MAX_SIZE] =  '\0';

    log_event_array((TEXT*)tester_name, 1, event_array, type_array, 
                    object_name_array, object_path_array, sts, active_head);

    // Restore the old mask set
    if (isNewMaskSet == TRUE)
    {
        if (signal_mask(SIG_SETMASK, &old_mask_set, NULL) < 0)
        {
            char szError[1024]; 
            fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
        }
    }
}

//-h- VOID log_event_array(TEXT *tester_name, INT num_events, 
//                     TEXT event_array[][LOG_EVENT_MAX_SIZE+1], 
//                     TEXT type_array[][LOG_TYPE_MAX_SIZE+1], 
//                     TEXT object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
//                     TEXT object_path_array[][LOG_PATH_MAX_SIZE+1], 
//                     STS *sts, int active_head)
// 
//	
//  	tester_name       - name of the tester to generate log for
//      num_events        - number of elements in each array, all must be the same
//      event_array       - array of events 
//	type_array        - array of types of the event or the types of the object
//	object_name_array - array of names of the object generating event
//      object_path_array - array of paths associated with object_name
//      sts               - error reporting mechanism,
//
//	Logs an array of events to the tester_log.h* file.  This routine creates
//      the files if necessary.
//      
//      All of the events will be logged to the same file so everything in the
//      array should be of the head specific type or the general type.
//      Head specific types are:
//          load
//          unload
//          user
//          perform
//      All other events are general (logged for both heads)
//    
//
VOID log_event_array(TEXT *tester_name, INT num_events, 
                     TEXT event_array[][LOG_EVENT_MAX_SIZE+1], 
                     TEXT type_array[][LOG_TYPE_MAX_SIZE+1], 
                     TEXT object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
                     TEXT object_path_array[][LOG_PATH_MAX_SIZE+1], 
                     STS *sts, int active_head)
{
    if (tester_name == NULL || sts == NULL)
        return;

    INT      head;                        
    BOOL     header_needed;            
    FILE     *log_defaults;
    TEXT     log_defaults_file[MAX_PNAME+1];
    TEXT     default_log_rev[LOG_REV_SIZE+1];
    TEXT     default_tester[MAX_PNAME+1];
    TEXT     default_tc_snum[SERIAL_NO_LEN+1];
    BOOL     default_needed;
    user_config_struct *config_struct = NULL;

    // SPR 77281 - If these aren't initialized, and the log_defaults file is missing 
    // the tc_snum field, than we'll always get a header because these fields contain 
    // garbage right now. Initialize them here...
    strcpy(default_log_rev, "");
    strcpy(default_tester, "");
    strcpy(default_tc_snum, "");

    header_needed = FALSE;
    default_needed = FALSE;
    
    //Get the number of heads on this tester and
    //the TC crate serial number
    
    read_user_config(tester_name, config_struct, sts);  if (!sts->ok()) return;

    //Build complete file name for log defaults file  
    sprintf(log_defaults_file,                           
            "%s/%s/user_data/%s",          
            ltx_testers,
            tester_name,
            LOG_DEFAULTS_FILE);                                                                

    //Open the log defaults file and check if          
    //revision, tester name or TC crate serial number  
    //have changed                                     
    log_defaults = ltxhome_fopen(log_defaults_file, "r");
    if (log_defaults == NULL)
        {
        //Log defaults does not exist       
        //We will have to recreate it       
        //and add a header to the log file  
        default_needed = TRUE;
        }
    else
        {
        //Read info from defaults file  
        fscanf(log_defaults,
               "%3s %1025s %10s",
               default_log_rev,
               default_tester,
               default_tc_snum);         
        fclose(log_defaults);

        //Check if nothing changed since last time  
        if (strcmp(default_log_rev, LOG_FILE_REV) ||
            strcmp(default_tester, tester_name)    ||
            strcmp(default_tc_snum, config_struct->tc_snum))
            {
            //Something has changed. Create header and  
            //new log defaults file                     
            default_needed = TRUE;
            }
        }

    // If we need to write, but can't, unlink the current file (we should be
    // able to because user_data should be drwxrwxrwx) and then try to create.
    WORD try_to_write = 2;
    while (default_needed && (try_to_write > 0)) {
        if ((log_defaults = ltxhome_fopen(log_defaults_file, "w")) != NULL)
            {
            fprintf(log_defaults,
                    "%s %s %s\n",
                    LOG_FILE_REV,
                    tester_name,
                    config_struct->tc_snum);
            fclose(log_defaults);
            try_to_write = 0;
            }
        else {
            TEXT errorText[1025];
            snprintf(errorText, sizeof(errorText), "Cannot open log defaults file %s for writing",
                    log_defaults_file);
            perror(errorText);

            if ( ltx_unlink(log_defaults_file) ) {
                //If can't unlink try to move to .bak
                snprintf(errorText, sizeof(errorText), "Cannot unlink log defaults file %s",
                        log_defaults_file);
                perror(errorText);
                backupFile (log_defaults_file);
            }
            try_to_write--;
        }
    }
    
    //make the file read/writable by others
    ltx_chmod(log_defaults_file, S_IRWXU | S_IRWXG | S_IRWXO);

    // Check if we will be doing a head specific log, or a global log
    // Only need to check the first element of the array because all other lines
    // belong with it.
    if(!strcmp(event_array[0], "load") || !strcmp(event_array[0],"unload") 
       || !strcmp(event_array[0],"user") || !strcmp(event_array[0],"perform")
       || !strcmp(event_array[0],"pass") || !strcmp(event_array[0],"fail")
       || !strcmp(event_array[0],"halt") || !strcmp(event_array[0],"margina")
       || !strcmp(event_array[0],"execute") || !strcmp(event_array[0],"overlay")
       )
      {
          write_to_the_log(tester_name, num_events, event_array, 
                           type_array, object_name_array, 
                           object_path_array, 
                           config_struct, header_needed, default_needed,
                           sts, active_head);
      }
    
    // This is not a head specific logging 
    else
    {
        //SPR 175025 - corrupted head counter produced millions of extra header logs
        //future incidents will be capped, arbitrarily, at 10
        int head_count = config_struct->head_count;
        if(head_count > 10)
            head_count = 10;
             
        //Create/update each one of the tester_log files  
        for (head = 1 ; head <= head_count; head++)        
        { 
            write_to_the_log(tester_name, num_events, event_array, 
                           type_array, object_name_array, 
                           object_path_array,
                           config_struct, header_needed, default_needed,
                           sts, head);
        }
    }

}

//-h- VOID write_to_the_log
// This routine was created from log_event_array() because this code was
// duplicated twice in that routine, once for the head-specific events and
// once for the tester general events.
// This meant that every bug needed to be fixed in two places, not very savvy.
VOID write_to_the_log(TEXT *tester_name, INT num_events, 
                      TEXT event_array[][LOG_EVENT_MAX_SIZE+1], 
                      TEXT type_array[][LOG_TYPE_MAX_SIZE+1], 
                      TEXT object_name_array[][LOG_OBJECT_MAX_SIZE+1], 
                      TEXT object_path_array[][LOG_PATH_MAX_SIZE+1], 
                      user_config_struct *config_struct,
                      BOOL header_needed,
                      BOOL default_needed,
                      STS *sts, int active_head)
{
    TEXT     tester_log_file[MAX_PNAME];
    FILE     *tester_log;
    INT      eventNum;
    struct stat buffer1; 


    //Build complete file name                          
    sprintf(tester_log_file,                           
            "%s/%s/user_data/%s.h%d",          
            ltx_testers,
            tester_name,
            TESTER_LOG_FILE,
            active_head);
    
    //Check if the file exists                          
    if (ltx_access(tester_log_file, F_OK) != 0 )
        {
            //No. We will have to create a new one  
            header_needed = TRUE;
        }
    else                                               
        {                                               
            //It is there already  
            header_needed = FALSE;
            
            // SPR 76837 If we're not going to be able to append to the current log,
            // force it to become the back up and open a new log
            if (ltx_access(tester_log_file, W_OK) != 0 ) {
                backupFile(tester_log_file);
                header_needed = TRUE;
            } else if (!ltx_stat(tester_log_file, &buffer1) && (buffer1.st_size>MAX_LOG_FILE_SIZE)) {
                // the file is too large, 
                backupFile(tester_log_file);
                header_needed = TRUE;
            }
        }                                               
    
    //Now open the file for appending                      
    //(it doesn't matter if the file exists or not)     
    tester_log = ltxhome_fopen(tester_log_file, "a");
    
    if (!tester_log)
        {
            sts->error(STS_ERROR,
                       "Error: Could not write to tester log file: [%s].\n",
                       tester_log_file);
            return;
        }
    
    if (header_needed || default_needed)                             
        {                                               
            fprintf(tester_log, "--\n");                    
            fprintf(tester_log, "-- Tester Log File (Rev. %s) - Tester   : %s\n",
                    LOG_FILE_REV,
                    tester_name);                    
            fprintf(tester_log,"-- Head : %d                   - TC Crate : %s\n",
                    active_head,
                    config_struct->tc_snum); 
            fprintf(tester_log, "--\n");
            
        }                                  
    
    // Write each of the lines
    for (eventNum = 0; eventNum < num_events; eventNum++) {
        write_log_line(tester_log, event_array[eventNum], type_array[eventNum], 
                       object_name_array[eventNum], object_path_array[eventNum], sts);
    }
    
    //All finished with the tester_log file                    
    fclose(tester_log);
    
    //make the file read/writable by others
    ltx_chmod(tester_log_file, S_IRWXU | S_IRWXG | S_IRWXO);
    
}


//-h- log_event_detail(TEXT *tester_name, char *executable,  TEXT *revision_name,TEXT *comment, STS *sts, TEXT *logname)
//	
//		tester_name   - Name of the tester to generate log for
//		executable    - Name of the executable calling this function
//		revision_name - Revision name, usually passed in shortBuildInfo()
//              detail_str    - Detailed information to log.  If the detail_type
//                              is trace back and if NULL is passed, the
//                              function will generate the trace back itself.
//		comment       - Some comment, this can be some error messages 
//              sts           - error reporting mechanism,
//              logname       - user name to log (default = current user)
//              detail_type   - type of log detail (default = trace back)
//	
//
//	Logs a detail  event to the tester_log_detail.h* file.  This routine creates
//      the files if necessary.
//
VOID log_event_detail(const char *tester_name, const char *executable,  const TEXT *revision_name, const TEXT *detail_str, const TEXT *comment, STS *sts, const TEXT *logname, LogEventType detail_type, int (*trace_func)(const char *))
    {
    INT      head;                        
    BOOL     header_needed            = FALSE;
    FILE     *tester_log_detail = NULL;
    TEXT     tester_log_detail_file[MAX_PNAME]; 
    TEXT     tmp_file[MAX_PNAME];
    Calendar cal;
    TEXT     usage[MAX_PNAME]="engineering";
    TEXT     user_name[MAX_PNAME]="unknown";
    TEXT     location[MAX_PNAME]="unknown";
    TEXT     cmd[MAX_PNAME];
    user_config_struct *config_struct = NULL; 

    struct stat buffer2;

    // Let's pend all signals while in this code region.
    // This guarantees the event will be logged successfully.
    // Note: this routine is used by many different application.
    // Some of them might be multithreaded.  So, we have to make
    // sure our code is safe in multithreaded environment.
    sigset_t old_mask_set; // to hold old mask set
    sigset_t new_mask_set; // to hold new mask set

    sigfillset(&new_mask_set); // fill the set with all signals supported by the system
    
    // unblock signals we do not want to block
    // Note, according to the sigprocmask unix manual, we should not mask
    // out synchronous signals, or else the calling thread/process will
    // be killed if one of these synchronous signals is delivered to it.
    sigdelset(&new_mask_set, SIGILL);
    //sigdelset(&new_mask_set, SIGABRT);
    sigdelset(&new_mask_set, SIGFPE);
    sigdelset(&new_mask_set, SIGBUS);
    sigdelset(&new_mask_set, SIGSEGV);
    sigdelset(&new_mask_set, SIGSYS);

    bool isNewMaskSet = TRUE;
    if (signal_mask(SIG_BLOCK, &new_mask_set, &old_mask_set) < 0)
    {
        char szError[1024]; 
        isNewMaskSet = FALSE;
        fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
    }
    
    //Get the number of heads on this tester and the TC crate serial number                  

    read_user_config(tester_name, config_struct, sts);
    if (!sts->ok())
        {
        // Restore the old mask set
        if (isNewMaskSet == TRUE)
        {
            if (sigprocmask(SIG_SETMASK, &old_mask_set, NULL) < 0)
            {
                char szError[1024]; 
                fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
            }
        }

        return;
        }

    //Create/update each one of the tester_log files  

    for (head = 1 ; head <= config_struct->head_count; head++)        
        {                                                
        //Build complete file name                          
         sprintf(tester_log_detail_file,                           
                 "%s/%s/user_data/%s.h%d.xml",          
                 ltx_testers,
                 tester_name,
                 TESTER_LOG_DETAIL_FILE,
                 head);            
                                                         
        //Check if the file exists                         
        if ( ltx_access(tester_log_detail_file, F_OK) != 0 )  // file does not exist
            {
            //No. We will have to create a new one  
            header_needed = TRUE;
            //no need for additional tmp files
            strcpy(tmp_file,tester_log_detail_file);
            }
        else   // file already exists                                              
            {                                               
            //Attempt to allow full access permission
            ltx_chmod(tester_log_detail_file, S_IRWXU | S_IRWXG | S_IRWXO);
            
            //If the buffer is too large, back it up, make a new one, and write the header into it
            if (!ltx_stat(tester_log_detail_file, &buffer2) && (buffer2.st_size>MAX_LOG_FILE_SIZE))
                {
                openLog(tester_log_detail_file);
                snprintf(cmd,sizeof(cmd),"/bin/rm %s",tester_log_detail_file);
		pclose(popen(cmd, "w"));	// popen and pclose instead of system for MT safe
                strcpy(tmp_file, tester_log_detail_file);
                header_needed = TRUE;
                printf("\nBacking up and removing detailed log file to conserve disk space: \nLocation of backed up file:\n%s.bak.\n\n",tester_log_detail_file);
                }     
            else
                { 	     
                //Check if the file is readable.  This is needed for /bin/grep
                if ( ltx_access(tester_log_detail_file, R_OK) != 0 )
                    {                   
                    sts->error(STS_ERROR,
                               "Could not read tester detail log file: [%s].",
                               tester_log_detail_file);
                    // Restore the old mask set
                    if (isNewMaskSet == TRUE)
                    {
                        if (sigprocmask(SIG_SETMASK, &old_mask_set, NULL) < 0)
                        {
                            char szError[1024]; 
                            fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
                        }
                    }
                    return;
                    }
                
                header_needed = FALSE;
                //need a tmp file to handle the top level end tag
                char tmp[15] = "/tmp/XXXXXX";
                mkstemp(tmp);
                sprintf(tmp_file, "%s.xml", tmp);
                snprintf(cmd,sizeof(cmd),"/bin/grep -v \"</ltx_log_detail>\" %s > %s",tester_log_detail_file,tmp_file);
		pclose(popen(cmd, "w"));	// popen and pclose instead of system for MT safe
                }	                                                   
	    } 
	
        //Now open file for appending                      
        //(it doesn't matter if the file exists or not)     
        tester_log_detail = ltxhome_fopen(tmp_file, "a");

        if (!tester_log_detail)
            {
            sts->error(STS_ERROR,
                       "Could not write to tester detail log file: [%s].",
                       tmp_file);
	    if (!header_needed)
		remove(tmp_file);

             // Restore the old mask set
            if (isNewMaskSet == TRUE)
            {
                if (sigprocmask(SIG_SETMASK, &old_mask_set, NULL) < 0)
                {
                    char szError[1024]; 
                    fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
                }
            }

            return;
            }

	//write the header if needed
        if (header_needed)                             
            {
	    fprintf(tester_log_detail, "<?xml version=\"1.0\"?>\n");
	    //write DTD
	    fprintf(tester_log_detail, "<!DOCTYPE ltx_log_detail \n");
	    fprintf(tester_log_detail, "[<!ELEMENT ltx_log_detail (log_detail)*>\n");
	    fprintf(tester_log_detail, "<!ELEMENT log_detail (tester_name,date,executable,usage,user_name,trace_back,tester_health,comment)>\n");
	    fprintf(tester_log_detail, "<!ELEMENT tester_name (#PCDATA)>\n");
	    fprintf(tester_log_detail, "<!ATTLIST tester_name head CDATA #REQUIRED revision CDATA #REQUIRED>\n");
	    fprintf(tester_log_detail, "<!ELEMENT date (#PCDATA)>\n");
	    fprintf(tester_log_detail, "<!ATTLIST date time CDATA #REQUIRED>\n");
	    fprintf(tester_log_detail, "<!ELEMENT executable (#PCDATA)>\n");
	    fprintf(tester_log_detail, "<!ELEMENT usage (#PCDATA)>\n");
	    fprintf(tester_log_detail, "<!ELEMENT user_name (#PCDATA)>\n");
	    fprintf(tester_log_detail, "<!ATTLIST user_name location CDATA #REQUIRED>\n");
	    fprintf(tester_log_detail, "<!ELEMENT trace_back (CDATA)>\n");
	    fprintf(tester_log_detail, "<!ELEMENT tester_health (CDATA)>\n");
	    fprintf(tester_log_detail, "<!ELEMENT comment (#PCDATA)>]>\n");
	    fprintf(tester_log_detail, "<!-- Author: Shah Alam, LTX Corporation -->\n");
	    //write the start of top level tag
	    fprintf(tester_log_detail, "<ltx_log_detail>\n");
	    }

	//write the start tag
	fprintf(tester_log_detail, "\n<log_detail>\n");

	//Write tester name
	fprintf(tester_log_detail, "    <tester_name head=\"%d\" revision=\"%s\"> ",head,revision_name);
	fprintf(tester_log_detail, "%s",tester_name);
	fprintf(tester_log_detail, " </tester_name>\n");
	
        //Write date
	fprintf(tester_log_detail, "    <date time=\"%s\"> ",cal.get_gmt_string("%H:%M:%S GMT"));
	fprintf(tester_log_detail, "%s", cal.get_gmt_string("%Y-%m-%d"));
	fprintf(tester_log_detail, " </date>\n");

	//Write executable  
	fprintf(tester_log_detail, "    <executable> ");
	fprintf(tester_log_detail, "%s",executable);
	fprintf(tester_log_detail, " </executable>\n");	 

	//get the usage info
	if (user_mode == evu_Operator)
	    strcpy(usage,"production");
	else
	    strcpy(usage,"engineering");
    
	//Write usage 
	fprintf(tester_log_detail, "    <usage> ");
	fprintf(tester_log_detail, "%s",usage);
	fprintf(tester_log_detail, " </usage>\n");

	//get the user name            // Now this is passed via restart_tester
	if (logname == NULL)
	  {
            char buf_passw[1024];
            int rc;
            struct passwd password;
            struct passwd *passwd_info;

            rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &passwd_info);

            if (passwd_info == NULL)
            {
                if (rc != 0)
                    errno = rc;
            }
	   if (passwd_info)
           strcpy(user_name, passwd_info->pw_name);
          }
	else
	  {
	   sprintf (user_name,"%s", logname);
	  }
	
	//get the location
	TEXT host [MAXHOSTNAMELEN + 1];	
	gethostname(host,MAXHOSTNAMELEN);
	sprintf (location,"%s", host);
	
	//Write user_name  and location
	fprintf(tester_log_detail, "    <user_name location=\"%s\"> ",location);
	fprintf(tester_log_detail, "%s",user_name);
	fprintf(tester_log_detail, " </user_name>\n");

        if (detail_type == LOG_EVENT_TESTER_HEALTH)
            {
            fprintf(tester_log_detail, "    <tester_health>\n   <![CDATA[\n");
            if (detail_str) fprintf(tester_log_detail, "%s", detail_str);
            fprintf(tester_log_detail, "   ]]>\n    </tester_health>\n");
            }
        else
            {
            //Generate and Write trace_back
            fprintf(tester_log_detail, "    <trace_back>\n   <![CDATA[\n");
	    if (detail_str) fprintf(tester_log_detail, "        %s",detail_str);
            fprintf(tester_log_detail, "   ]]>\n    </trace_back>\n");
            }
	
	
	//Write comment
	fprintf(tester_log_detail, "    <comment> ");
	fprintf(tester_log_detail, "%s",comment);
	fprintf(tester_log_detail, " </comment>\n");

	//write the end tag
	fprintf(tester_log_detail, "</log_detail>\n");

	//write the end of top level tag
	fprintf(tester_log_detail, "\n</ltx_log_detail>\n");
	
        //All finished with the tester_log file                    
        fclose(tester_log_detail);

	//move the tmp file to the correct location
	if (!header_needed)
            {
            if (strcmp(tmp_file, tester_log_detail_file) != 0)
                {
                snprintf(cmd,sizeof(cmd),"/bin/mv %s %s",tmp_file,tester_log_detail_file);

                system(cmd);
                }
	    }
	
	//make the file read/writable by others
	ltx_chmod(tester_log_detail_file, S_IRWXU | S_IRWXG | S_IRWXO);    
        }

    // Restore the old mask set
    if (isNewMaskSet == TRUE)
    {
        if (sigprocmask(SIG_SETMASK, &old_mask_set, NULL) < 0)
        {
            char szError[1024]; 
            fprintf(stderr, "Error: in log_event() routine, failed to block signals (%s)\n", strerror_r(errno, szError, 1024));
        }
    }

    }


/*-h- VOID backupFile(char *path)
 * Takes the path passed in. Appends ".bak" and deletes the file of that name
 * if it exists.
 * Then renames path to path.bak.
 */
VOID backupFile(char *fileName)
{
    char backupPath[MAX_PNAME+1];
    char errorText[MAX_PNAME+50]; // holds error text and pathname
    sprintf(backupPath, "%s.bak", fileName);
    if (unlink(backupPath)) {
        // If the backup file did not exist, that's not an error
        // but other errors are not good (permissions and the like).
        if (errno != ENOENT) {
            sprintf(errorText, "Cannot unlink backup file %s", backupPath);
            perror(errorText);
        }
        
    }
    
    if (ltx_rename(fileName, backupPath)) {
        sprintf(errorText, "Cannot rename current file to backup file %s",
                fileName);
        perror(errorText);
    }
    
}

/*-h- FILE *openLog(char *logFileName)
 *
 *  This function opens a log file in the location specified by 'logFileName'.
 *  If the existing log file is too big, it generates a backup log file and
 *  starts a new one.  If the command is unsuccessful, then it returns a NULL.
 *
 *  Errors are printed to stderr.
 *
 *  Modified to make the file mode 0666 - globally wrtiable - yux 05/08/2003
 */

 FILE *openLog(char *logFileName)
     {
     struct stat buf;
     char temp[MAX_PNAME*2+3], access[3]="a";

     FILE *fp=NULL;
    
     if (!ltx_stat(logFileName, &buf) && (buf.st_size>MAX_LOG_FILE_SIZE)) {
         backupFile(logFileName);

         // Even if we couldn't rename the current log we will overwrite it
         // so that it does not grow without bound.
         strcpy(access, "w");
     }

     if ((fp=ltxhome_fopen(logFileName, access))==NULL)
     {
         char szError[1024]; 
         fprintf(stderr, "Error opening log file %s for write (%s).  Continuing.\n", logFileName, strerror_r(errno, szError, 1024));
     }

     //for session process, different user can write to the same file; for tester process, if run as user, has to allow it too
     if (fp) //doesn't matter what, change mode to allow globally writable
         fchmod (fileno(fp), 0666);
         
     return(fp);
     }


//-h- const char *evxGetTesterType(const char *testerName, boolean getTesterDir)
//
//  Revision History
//  ----------------
//  2002-01-30 daj   LTXun19534 - Rewrite to disregard the TESTER environment
//                   variable.  Remove putenv for TESTER.  The clients are
//                   responsible for this.
//
const char *evxGetTesterType(const char *testerName, boolean getTesterDir)
{
    //record old name to speed it up if necessary
    static char oldTesterName[128] = "";
    //this one also saves the old type
    static char testerDir[10] = "DNT"; // directory where enVision executables reside
    static char typeName[10]  = "Unknown"; // the actual tester type

    //compare the 'testerName' passed in with 'oldTesterName'
    //getenv returns a static memory, should save it first if different
    //than before. if testerName is explicitly passed in, we need to check it, otherwise
    //just use the one we already have.
    if (testerName && (strcmp(testerName, oldTesterName)!= 0))
        {
            // lets find what type of digital crates from the config file
            user_config_struct *user_config = NULL;
            STS sts;
            char *tester_path = NULL;

            // if the testerName is a short name, then get the complete pathname to the tester
            // using the get_tester_path().  This handles the situation where the simulator
            // link has not been created yet.
            if (strchr(testerName, '/') == NULL) // not a complete pathname
                {
                char *is_sim = strstr((char *)testerName, "_sim"); // assume all simulators end with _sim
                tester_path = get_tester_path((char *)testerName, is_sim ? TRUE : FALSE); // might return NULL
                }
            else
                tester_path = (char *)testerName;
            
            read_user_config(tester_path ? tester_path : (char *)testerName, user_config, &sts);
            if(user_config != NULL)
		{
		    if (user_config->digital_crate == EVX_VX250)
                        {
                            strcpy(testerDir, "DNT");  // change to VX250 when build changes
                            strcpy(typeName, "VX250");
                        }
		    else if (user_config->digital_crate == EVX_VX500)
                        {
                            strcpy(testerDir, "VX500");
                            strcpy(typeName, "VX500");
                        }
		    else if (user_config->digital_crate == EVX_VX4)
                        {
                            strcpy(testerDir, "VX4");
                            strcpy(typeName, "VX4");
                        }
                    else if (user_config->digital_crate == EVX_VX5)
                        {
                            strcpy(testerDir, "VX4");
                            strcpy(typeName, "VX5");
                        }
                    else if (user_config->digital_crate == EVX_VX5_EPC)
                        {
                            strcpy(testerDir, "VX4");
                            strcpy(typeName, "VX5_EPC");
                        }		    
                    else if (user_config->digital_crate == EVX_VX6)
                        {
                            strcpy(testerDir, "VX6");
                            strcpy(typeName, "VX6");
                        }
                    else if ((user_config->digital_crate == EVX_CX) || (user_config->digital_crate == EVX_DX) || (user_config->digital_crate == EVX_MX) || (user_config->digital_crate == EVX_EX))
                        {
                            strcpy(testerDir, "DNT");
                            strcpy(typeName, "CX");
                        }
                    else if (user_config->digital_crate == EVX_FX1)
                        {
                            strcpy(testerDir, "FX1");
                            strcpy(typeName, "FX1");
                        }
		    else
                        {
                            strcpy(testerDir, "DNT");
                            strcpy(typeName, "Unknown");
                        }
		}
            //save the new value
            strcpy(oldTesterName, testerName);
        }
    
    // Set the TESTER environment variable if it is not already set.
    if (!getenv("TESTER")) {
	static char tester_cmd[32] = "";
	sprintf (tester_cmd, "TESTER=%s", testerDir);
	putenv (tester_cmd);
    }

    // Return the correct info
    return (getTesterDir ? testerDir : typeName);
}

/* The location of these files is relative to tester_dir.  When
 * adding files to this array to be deleted, please add it before
 * the "END_OF_FILE_ARRAY".  All files added after "END_OF_FILE_ARRAY"
 * will not be delelted.
 */
const char *files_to_be_deleted[] = 
     {
         "user_data/.previous_config", "user_data/tester_history*",
         "user_data/tester_log.h*","user_data/tester_log_detail.h*",
         "user_data/.maillog", "user_data/.full_dump_date",
         "archive/h1", "archive/ArchiveData", 
         "END_OF_FILE_ARRAY"
     };


/*-h- WORD mtp_get_unique_crate_serial_number(TEXT *tester_dir, TEXT *serial_number, TEXT *crate_name)
 *
 *   *serial_number - buffer to hold the serial number found, must be UCSN_LENGTH
 *                    or longer
 *
 * This routine uses the CAP to get the serial number for the tester.
 * 
 * This routine returns a status code (see this file's .h for codes) and if
 * the status is OK puts the serial number into the serial_number parameter, 
 * truncated to UCSN_LENGTH.
 * 
 */
WORD mtp_get_unique_crate_serial_number(TEXT *serial_number)
{
	string systemId;
	try 
	{
		CapArea::Pointer testerBus(CapArea::rootArea("TesterBus"));
		testerBus->getS("SystemId", systemId);
	}
	catch (RuntimeError& err) 
	{
		return UCSN_CANT_ACCESS_TBUS;
	}
	strncpy(serial_number, systemId.c_str(), UCSN_LENGTH);
	serial_number[UCSN_LENGTH] = '\0';
	return strpbrk(serial_number, "123456789") ? UCSN_OK : UCSN_SN_ALL_ZEROS; 
}


/*-h- WORD mtp_get_tester_sn(TEXT *tester_sn, TEXT *crate_name)
 * 
 * This function reads the tester's serial number and crate name from
 * tester_dir/user_data/.tester_unique_sn file and put them in
 * tester_sn and crate_name respectively. It returns STS_OK if the reads
 * are successful, 1 otherwise.
 * 
 */

WORD mtp_get_tester_sn(TEXT *tester_sn, TEXT *crate_name, TEXT* tester_dir)
{

    TEXT  tester_sn_file[MAX_PNAME + 1];
    FILE *fptr;
    
    sprintf(tester_sn_file, "%s/%s", tester_dir, TESTER_UNIQUE_SN);
    fptr = ltxhome_fopen(tester_sn_file,"r");
    if(fptr == 0)
    {
        fprintf(stderr, "Warning: Cannot open file: %s\n",TESTER_UNIQUE_SN); 
        return 1;
    }

    char line[1024];
    while (fgets(line, 1024, fptr))
    {
        sscanf(line, "Crate: %s", crate_name);
        sscanf(line, "  S/N: %s", tester_sn);
    }

    fclose(fptr);

    if (tester_sn[0])
        return STS_OK;

    fprintf(stderr, "Warning: Cannot find tester's serial number\n");
    return 1;
}

/*-h- VOID mtp_write_tester_sn(TEXT *tester_sn, TEXT *crate_name)
 *
 * This function writes the tester's serial number and crate name to
 * the tester_dir/user_data/.tester_unique_sn file
 */

VOID mtp_write_tester_sn(const char *tester_sn, TEXT *crate_name, TEXT* tester_dir)
{
    TEXT  tester_sn_file[MAX_PNAME + 1];
    FILE *fptr;

    sprintf(tester_sn_file, "%s/%s", tester_dir, TESTER_UNIQUE_SN);
    fptr = ltxhome_fopen(tester_sn_file,"w");
    if(fptr == 0)
    {
        fprintf(stderr,"Warning: Cannot open file: %s\n",TESTER_UNIQUE_SN); 
    }
    else
    {
        fprintf(fptr,"Crate: %s\n  S/N: %s\n", crate_name, tester_sn);
        fclose(fptr);
    }

}

/*-h- VOID  delete_tester_archive_files( VOID )
 *
 * This function will go through the pre-defined array of files to be deleted.
 * It first checks if the file exists, if so, the function calls the mtp_delete_file
 * function to delete the file, otherwise it does nothing
 */

VOID mtp_delete_tester_archive_files( TEXT* tester_dir)
{
        
    INT     i = 0;
    TEXT    fullpath_file[PATH_MAX];

    /* Go until END_OF_FILE_ARRAY is found */
    do
    {
        sprintf(fullpath_file,"%s/%s",tester_dir, files_to_be_deleted[i]);

        /* If the file/directory exists or if the file/directory with wildcard is found
         * call mtp_delete_file to delete it.
         */
        if((access(fullpath_file, F_OK) == 0) || (fullpath_file[strlen(fullpath_file) - 1] == '*'))
            mtp_delete_file(fullpath_file);
        i++;     
    }while(strcmp(files_to_be_deleted[i], "END_OF_FILE_ARRAY") != 0);
          
}

/*-h- VOID mtp_delete_file(TEXT *fullpath_file)
 * 
 * This function takes a file/directory with full path and recusively delete it.  It also
 * handles the wildcard.  This wildcard is applied for both - file and directory.
 */

VOID mtp_delete_file(TEXT *fullpath_file)
{

    struct stat     statbuf;
    struct dirent   *dirp;
    DIR             *dp;
    char            *ptr;

    /* If the file is passed with the wildcard, call
     * mtp_delete_file_with_wildcard to delete it
     */
    if(fullpath_file[strlen(fullpath_file) - 1] == '*')
    {
        mtp_delete_file_with_wildcard(fullpath_file);
        return;
    }

    /* check the status of the file to be deleted */
    if(lstat(fullpath_file, &statbuf) < 0)
    {
        fprintf(stderr, "Warning: stat error for %s\n", fullpath_file);
        return;
    }

    if(S_ISDIR(statbuf.st_mode) == 0) /* if not a directory, delete it */
    {
        unlink(fullpath_file);
        return;
    }
 
    /* it's a directory, recursively delete it */
    ptr    = fullpath_file + strlen(fullpath_file);
    *ptr++ = '/';
    *ptr   = '\0';
    
    if((dp = opendir(fullpath_file)) == NULL)
    {
        fprintf(stderr, "Warning: Cannot open directory %s\n", fullpath_file);
        return;
    }
    errno = 0;
    while(true)
    {
        dirp = readdir(dp);
        if (dirp == NULL || errno != 0)
            break;
        if(strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..") == 0)
            continue;

        strcpy(ptr, dirp->d_name);
        mtp_delete_file(fullpath_file);
    }
/*	if (errno != 0)
	{
		char szError[1024];
		strerror_r(errno, szError, 1024);
		fprintf(stderr, "mtp_delete_file() : readdir_r error: errno #%d, %s\n", errno, szError);
    }
*/    
    ptr[-1] = '\0';
    if(closedir(dp) < 0)
        fprintf(stderr,"Warning: Cannot close directory %s\n", fullpath_file);
}

 
/*-h- VOID mtp_delete_file_with_wildcard(TEXT *fullpath_file)
 *
 * This function takes a file with a wildcard and recusively delete it.
 * This function opens the directory that the file to be deleted is in.
 * It thens read all the files and compares up to the length of the 
 * need-to-be-deleted file. If they match, the file is deleted.
 */

VOID mtp_delete_file_with_wildcard(TEXT *fullpath_file)
{
    DIR    *dp                 ;
    struct  dirent *dirp       ;
    TEXT   *ptr                ;
    TEXT    temp_file[PATH_MAX];
    
    strcpy(temp_file, fullpath_file);

    /* Strip the file name off */
    ptr = (TEXT *)strrchr(fullpath_file,'/');
    if(ptr) *++ptr = '\0'; /* null terminate */

    /* open the directory */
    /* Note: The file name is already stripped.
     *       fullpath_file is now a directory
     *       that contains files to be deleted
     */
    if((dp = opendir(fullpath_file)) == NULL)
    {
        fprintf(stderr, "Warning: Cannot open directory: %s\n", fullpath_file);
        return;
    }

    /* recursively delete it by calling back the delete_file() */
    errno = 0;
    while(true)
    {
        dirp = readdir(dp);
        if (dirp == NULL || errno != 0)
            break;

        if(strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..") == 0)
            continue;

		strcpy(ptr, dirp->d_name);
        if(strncmp(fullpath_file, temp_file, strlen(temp_file) - 1) == 0)
            mtp_delete_file(fullpath_file);
    }
    ptr[-1] = '\0';
    if(closedir(dp) < 0)
        fprintf(stderr,"Warning: Cannot close directory %s\n", fullpath_file);
}

