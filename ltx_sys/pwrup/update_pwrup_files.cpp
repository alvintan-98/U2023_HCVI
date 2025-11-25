//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// update_pwrup_files.cxx  --  
//
// This function is used to convert the current power up files
// found under <tester>/pwrup directory to be used by R11 software
// where a new process model is done.
//
// Here are the detailed changes:
//
// 1. Information in SystemFile will be merged into user_config file
//    the syntax for digital board will be changed to match the syntax
//    for synchro boards. The SystemFile itself will be kept for
//    backward compatibility
// 2. A new file called ".R11_convert_done" will be created under the
//    same directory after 1 & 2 are done. Each time this function is called,
//    it will first check if this file is already created, it will not
//    do anything if it's already created.
//
// Note that we only need to do this for VX250/VX3 testers.
//////////////////////////////////////////////////////////////////////

//major changes:
//
// 03/08/2004 yufeng      Added '#if READ_DIG_HW' conditional compilation if desired
//                        to read digital hardware during generating the unified configuration,
//                        this is default to be false (not defined), for a standalone application
//                        like the old 'update_pwrup_files' utility, it can be defined as 1
//                        in order to read digital hardware and generating a 'good' version
//                        of the unified user_config for PMOS.
//                        In the default mode, when the unified user_config is generated internally,
//                        we don't try to read the digital hardware, only use whatever is configured
//                        in SystemFile.

//standard include
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <errno.h>
#include <unistd.h>
#include <pwd.h>
#include <signal.h>

//LTX include

#include "include/pwrup_types.h"  //for crate num stuff

#include "include/proc_env_lib.hxx"
#include "include/update_pwrup_files.hxx"
#include "classlib/tester.hxx"
#include "mtplib/mtbf_log.hxx"
#include "mtplib/mtp_client.hxx"
#include "include/names.h"
#include "include/files.h"
#include "include/pr_libs.hxx"

static void print_update_err_msg(int err)
    {
    switch (err)
        {
        case UPDATE_OK:
            fprintf(stderr, "Pwrup files are updated successfully!\n");
            break;
        case UPDATE_FILE_ERR:
            fprintf(stderr, "Can't open some pwrup file(s) for read/write!\n");
            break;
        case UPDATE_SYNTAX_ERR:
            fprintf(stderr, "Can't update user_config file, syntax error in SystemFile!\n");
            break;
        case UPDATE_TESTER_ERR:
            fprintf(stderr, "Can't update user_config file for non Fusion_HF testers!\n");
            break;
        case UPDATE_BASELINE_ERR:
            fprintf(stderr, "Can't update user_config file, BASELINE syntax error in SystemFile!\n");
            break;
        case UPDATE_HVDP_ERR:
            fprintf(stderr, "Can't update user_config file, HVDP syntax error in SystemFile!\n");
            break;
        case UPDATE_SYS_ERR:
            fprintf(stderr, "Can't update user_config file, tester system error!\n");
            break;
        case UPDATE_NOTHING_DONE:
            fprintf(stderr, "user_config file is not updated due to some error!\n");
            break;
        case UPDATE_ALREADY_DONE:
            fprintf(stderr, "The pwrup files were already updated before!\n");
            break;
        default:
            break;
        }
    }

//this function check the given user config file to see if it's already updated
static BOOL check_need_update(const char *uconfig)
    {
    if (access(uconfig, R_OK) != 0)
        {
        fprintf(stderr, "Can't read file '%s'\n", uconfig);
        return NO;
        }

    //the way we uses is really very simple, search the uconfig file to see if
    //CBIFNT board is configured in any digital crate
    char *command = new char[strlen(uconfig) + 80];
    sprintf(command, "/bin/grep \"^[ \t]*J12[ \t]*:[ \t]*CBIF\" %s > /dev/null", uconfig);

    int sys_result =  system(command);


    if (sys_result != 0)  //not found
        {
        delete [] command;
        return YES;
        }
    else
        {
        delete [] command;
        return NO;
        }
    }
    
//this struct descripes the syntax of the old SystemFile, in
//vobs/src/include/tester_config.h, MAX_BDS_PER_TPA is defined
//as 225, MAX_SYN_BOARDS_PER_SYS is defined as 50(guess) and
//MAX_BOARDS_PER_SYS is defined as ((MAX_BDS_PER_TPA+MAX_SYN_BOARDS_PER_SYS)*MAX_TPA),
//note that we only have one TPA. And CHARS_PER_BD_ENTRY is defined as
//140, a big 2-D array is defined to read the file
#define CHARS_PER_BD_ENTRY 140
#define MAX_BDS_PER_TPA    225
#define MAX_SYN_BOARDS_PER_SYS 50 //just a guess

//this crate enum type is copied from rtls_bit_codes.h, only take the ones
//we care
enum  p_env_crates {                 /* digital system crates */
    NO_CRATE    =  0x0,         /* first non-exist head */
    HEAD_1      =  0x1,         /* test head 1 */  
    VME_CRATE   =  0x2,         /* computer section */
    DIGIT_ONE   =  0x3,         /* digital crate 1 */  //we care about this too
    DIGIT_TWO   =  0x4,         /* digital crate 2 */
    DIGIT_THREE =  0x5,         /* digital crate 3 */
    DIGIT_FOUR  =  0x6,         /* digital crate 4 */
    ALL_DIGITAL =  0x7,         /* SystemFile specify ALL_DIGITAL */
    ALL_CRATES  =  0x8
};

//define lower 12 bits as crate name mask, we do not really use mask, but we use
//the NONE_EXIST_BD mask, so we need to mask the valid bits
#define CRATE_NAME_MASK 0x0FFF
//define the board non-exist bit to be bit 15
#define NONE_EXIST_BD 0x8000

//this global array is copied from evConfArray.cxx
const char * p_evC_crates[] = {
     "NO_CRATE"   ,
     "HEAD_1"     ,
     "VME_CRATE"  ,
     "DIGIT_ONE"  ,
     "DIGIT_TWO"  ,
     "DIGIT_THREE",
     "DIGIT_FOUR" ,
     "ALL_DIGITAL",
     "ALL_CRATES" 
};

//this array record if a crate has power on (hard code VME crate power always on)
static BOOL p_env_crates_on[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };

//this function is copied from exec_sys_config.cxx
static p_env_crates
get_crate_enum (char *crate_name)
{
    int i = 0;

    for (i = (int)NO_CRATE; i < (int)ALL_CRATES; i++)
        {
        if (strcmp (crate_name, p_evC_crates[i]) == 0)
            {
            return (p_env_crates)i;
            }
        }
    return NO_CRATE;
}


static inline const char *
get_crate_name(p_env_crates crate)
    {
    return p_evC_crates[crate];
    }

struct config_file_line
{
    char text_line[CHARS_PER_BD_ENTRY];  //the ascii text of the line
    int digital_crate; //which digital crate it belongs to
    EVX_DIGITAL_CRATE_TYPE digital_type;
    config_file_line() : digital_crate(NO_CRATE), digital_type(EVX_VX250) { *text_line = '\0'; } //default constructor
};

//compare routine
extern "C"
{
static int compare_ucf_line(const void *l1, const void *l2)
    {
    char *ln1 = (char *)l1;
    char *ln2 = (char *)l2;

    //skip comment and white space at the front of the line
    while (*ln1 && ((*ln1 == '-') || (*ln1 == ' ') || (*ln1 == '\t')))
        ln1++;

    while (*ln2 && ((*ln2 == '-') || (*ln2 == ' ') || (*ln2 == '\t')))
        ln2++;

    return strcmp(ln1, ln2);
    }
    
static int compare_clines(const void *c1, const void *c2)
    {
    struct config_file_line *cl1 = (struct config_file_line *)c1;
    struct config_file_line *cl2 = (struct config_file_line *)c2;

    if (cl1->digital_type > cl2->digital_type) //first compare digital crate type
        return 1;
    else if (cl1->digital_type == cl2->digital_type)
        {
        if ((cl1->digital_crate & (~NONE_EXIST_BD)) > (cl2->digital_crate & (~NONE_EXIST_BD))) //then compare crate number (remove the non exist flag)
            return 1;
        else if ((cl1->digital_crate & (~NONE_EXIST_BD)) == (cl2->digital_crate & (~NONE_EXIST_BD)))
            {
            //note: some boards do not exist and we added "--" to comment out, for sort purpose, we should
            //skip the comment (about white space) at the front of the line
            if (compare_ucf_line(cl1->text_line, cl2->text_line) >= 0) //should never ==, last compare text  (slot)
                return 1;
            else
                return -1;
            }
        else
            return -1;
        }
    else //<
        return -1;
    }
}

extern BOOL using_sim;
////////////////////////////////////////////////////////////////////////////////////////
//this function convert a syntax line in SystemFile into a syntax line
//in user_config file
//See the header file for explain of errors
//
// Note that the SystemFile may be useful for all types of digitals(VX125/DNT/VX500), it
// has a special syntax for a digital type block start with the digital name and ends with
// "END". This is typically found in VX500 testers.
////////////////////////////////////////////////////////////////////////////////////////
static int convert_config_syntax(char * systemFile, char * user_config, char *tmp_file, BOOL &do_dpro)
    {
        
    //in case the 'tmp_file' already exist, remove it without prompt
    char rm_cmd[PATH_MAX] = "/bin/rm -f ";
    strcat(rm_cmd, tmp_file);

    system(rm_cmd);

    
    FILE *fs = fopen(systemFile, "r");
    FILE *fu = fopen(user_config, "r");
    FILE *ft = fopen(tmp_file, "w");

    //init do_dpro to be false
    do_dpro = FALSE;
    
    if (fs == NULL || fu == NULL)
        {
        //can't read input file
        return UPDATE_NOTHING_DONE; //silent return
        }
    if (ft == NULL)
        {
        char szError[1024];
        fprintf(stderr, "Error: can't creat file '%s': %s\n",
                tmp_file, strerror_r(errno, szError, 1024));
        return UPDATE_FILE_ERR; //error
        }

    //yux 02/19/2004
    //removed the code to change 'tmp_file' to be the same mode as 'user_config',
    //the reason is that we will remove this file later, and 'user_config' may not be 'w'able
    //however, make it globally writable in case somehow it is not removed after use
    fchmod(fileno(ft), 0666);
    
    //the line read from systemFile
    char input[CHARS_PER_BD_ENTRY] = "";
    char *in = NULL;

    //the array of converted lines, init by default constructor
    config_file_line clines[MAX_BDS_PER_TPA+MAX_SYN_BOARDS_PER_SYS];
    int line_read = 0; //good line
    int lines = 0; //line index

    char reg_tmp[40] = "";  //register name
    char categ_tmp[40] = ""; //board category
    char crate_tmp[40] = ""; //board crate
    char bd_type_tmp[40] = ""; //board type
    char status_tmp[40] = "";  //status
    int head = 0; //which head it's in
    char head_t[40] = ""; //text representation of head(or HVDP_FARM)
    int tpa = 0;  //which tpa it belongs to
    int bd_inst = 0; //which instance it is for the same types of board
    int num_chans = 0; //how many digital channels this board connects to
    int var_rev = 0;  //variation/revision information
    int serial_num = 0; //serial number of this board

    int baseline = 0;
    int first_hvdp_farm = 0;
    
    int items_read = 0; //how many items are read

    char *bd_name = NULL; //board name
    char *real_bd_name = NULL; //real board name
    int bd_id = 0; //board id
    int part_num = 0;
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
    const char *slot = NULL; //slot name
    int var = 0, rev = 0; //var, rev info
    p_env_crates cr = NO_CRATE;
    boolean not_in_config = NO;

    //we will get the real digital crate type
    EVX_DIGITAL_CRATE_TYPE sysCrateType = EVX_VX6;

    //deal with TRIGNT board
    //Note: TrigNT board is special in that there's only one such board in a system
    //and it is in the first digital crate. Some old SystemFiles do not have it
    //configured
    int TrigNT = 0 ; //number of this board found
    int TrigNTCfg = 0; //number of this board configured
    int TrigNT_processed = 0; //if processed

	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_LOG, "Processing %s\n", systemFile); //so we know which file we are talking about
    while (fgets(input, CHARS_PER_BD_ENTRY, fs) != NULL)
        {
        lines++;

        input[strlen(input)-1] = '\0'; //convert newline to '\0';
        in = input;
    
        while (*in == ' ' || *in == '\t')
            in++; //skip white space

        if (*in == '!' || *in == '\0')
            continue;   //comment line or blank line

        items_read = sscanf(in, "%39s %39s %39s %39s %d %d %d %39s %d %d %39s",
                            reg_tmp, categ_tmp, crate_tmp,
                            head_t, &tpa, &bd_inst, &num_chans,
                            bd_type_tmp, &var_rev, &serial_num,
                            status_tmp);

        if (items_read == 11) //regular board syntax
            {
            //convert
            head = atoi(head_t) + 1; //head start with 1
            //we only takes care of head 1
            if (head > 1)
                continue;  //forget about this head, we only support 1 head

            not_in_config = (strcmp(status_tmp, "NOT_IN_CONFIG") == 0);
            //figure out slot, board name, board_id-var-rev-serial information
            //we use the board name from what's read, discard the appendix EVb_
            bd_name = bd_type_tmp + 4;
            cr = get_crate_enum(crate_tmp);
            if (cr == ALL_DIGITAL)
                cr = (p_env_crates)(((bd_inst * num_chans) >> 8) + 3); // or / 256, (0 - 3) => (3 - 6);
            bd_id = 0;
            if (using_sim)
                bd_id = proc_read_env_board(bd_name, bd_inst);
            else
                {
                }
            //fprintf(stderr, "%s\t%d\t%x\n", bd_name, bd_inst, bd_id); //debug message
            //currently for TLBD2 based digital crate boards, somehow it may read back a
            //0xDEADBEEF value because of some problem, it works in R10.8, not in R10.9,
            //I need to figure out what's the changes there
            bd_type = EVb_BD_NOT_INSTALLED;
            if (bd_id != 0 && bd_id != 0xFFFFFFFF && bd_id != 0xDEADBEEF)
                {//get real value
                proc_get_board_data(bd_id, bd_name, bd_type, serial_num, var, rev);
                if (bd_type == EVb_LAST_BOARD)
                    {
                    //not a valid board
                    fprintf(stderr, "Error: (%s: %d) - on line '%s' -\n\t-->read back an invalid board type from '%s' crate, the crate power\n"
                            "may be off, please make sure it's power is on before run this command!\n",
                            systemFile, lines, input,
                            get_crate_name(cr));
                    return UPDATE_SYS_ERR;
                    }
                else //really exist and found
                    {
                    if (bd_type == EVb_BD_NOT_INSTALLED) //somehow screwed up
                        real_bd_name = bd_name;
                    else
                        real_bd_name = (char *)env_board_type_to_name(bd_type);
                    slot = get_dig_board_slot(real_bd_name, bd_inst, num_chans); //use real board name
                    part_num = get_dig_board_part_num(real_bd_name);
                    //if we found it, even if it's not configured in SystemFile, we'll take it as configured initially
                    //in user_config file
                    //not_in_config = FALSE; //change this back to agree with SystemFile configuration
                    }
                }
            else
                {
                if (bd_id == 0xDEADBEEF)
                    {
                    fprintf(stderr, "Got hex value '%8X' while reading board %s instance %d\n"
                            "\t--> Something is wrong with the TLBD2 based hardware!\n",
                            bd_id, bd_name, bd_inst);
                    return UPDATE_SYS_ERR;
                    }
                //can not read it, use configured info
                part_num = get_dig_board_part_num(bd_name);
                slot = get_dig_board_slot(bd_name, bd_inst, num_chans);
                bd_type = dig_board_name_to_type(bd_name);
                real_bd_name = bd_name;
                get_dig_board_var_rev(var_rev, var, rev);
                //otherwise power is off, use information from SystemFile (include board data and configure status);
                }


            if (bd_type != EVb_BD_NOT_INSTALLED) //exist
                {
                //use real hardware info
                //important addition: added the line no from SystemFile, so if there's
                //any error, we can quickly location the line in SystemFile
                sprintf(clines[line_read].text_line, "%s%s : %-8s\t\t%4d-%02d-%02d-%-8d %-3d -opt",
                        not_in_config ? "--  " : "",
                        slot, real_bd_name, part_num, var, rev,
                        serial_num, bd_inst);
                //otherwise add line no
                sprintf(clines[line_read].text_line + strlen(clines[line_read].text_line), "   --(SystemFile:%d)", lines);
                if ((part_num == 7438 || part_num == 2393) && !do_dpro) //find existing dpro boards
                    do_dpro = TRUE;
                }
            else
                {
                //invalid board configuration, error
                fprintf(stderr, "Error: (%s: %d) - incorrect configuration '%s'\n",
                        systemFile, lines, input);
                return UPDATE_SYS_ERR;
                }

            //if found TrigNT board, bump the number
            if (part_num == 7455) //found TrigNT board
                {
                //fprintf(stderr, "Found a TRIG board: %s - not_in_config is: %d, bd_type is: %d\n",
                //      bd_name, not_in_config, bd_type);
                TrigNT_processed = 1;
                if (!not_in_config)
                    TrigNTCfg++; //configured - read it, so must processed
                if (bd_type != EVb_BD_NOT_INSTALLED) //exist
                    TrigNT++;
                }
            
            clines[line_read].digital_crate = cr; //get_crate_enum(crate_tmp); //head crate
            clines[line_read].digital_type = sysCrateType; //set type
            if (not_in_config)
                clines[line_read].digital_crate |= NONE_EXIST_BD; //or the NON_EXIST_BD            
            if (clines[line_read].digital_crate == NO_CRATE)
                fprintf(stderr, "Warning: (%s: %d) - unknown crate type '%s' specified on line '%s' - board ignored!\n",
                        systemFile, lines, crate_tmp, input);
            else
                line_read++;
            }
        else if (items_read == 1 || items_read == 3 || items_read == 5) //should start with 'Fusion_HF'
            {
            //note we reused reg_tmp for this purpose
            //if items_read is , there are three possibilities
            // 1. Fusion_HF: specify tester type FusionHF
            // 2. VX125/DNT/VX500 - specify a section for a specific digital type
            // 3. END - specify the end of a digital type section
            if (items_read == 1)
                {
                if (strcmp(reg_tmp, "DNT") == 0)
                    {
                    sysCrateType = EVX_VX250;
                    continue;
                    }
                else if (strcmp(reg_tmp, "VX500") == 0)
                    {
                    sysCrateType = EVX_VX500;
                    continue;
                    }
                else if (strcmp(reg_tmp, "END") == 0)
                    {
                    //end of section, reset default sysCrateType for the board to be the same as the current tester digital type
                    sysCrateType = EVX_VX6;
                    
                    continue;
                    }
                else if (strcmp(reg_tmp, "Fusion_HF") != 0)
                    { //non HF tester
                    fprintf(stderr, "Error: A non-HF tester type is specified on line %d: %s\n",
                            lines, input);
                    return UPDATE_TESTER_ERR;
                    }
                }
            if (items_read >= 3)
                {
                if (strcmp(categ_tmp, "BASELINE") != 0)
                    {
                    fprintf(stderr, "Error: expect '%s' on line %d, but found '%s'\n",
                            "BASELINE", lines, categ_tmp);
                    return UPDATE_BASELINE_ERR; //expect baseline
                    }
                else
                    {
                    baseline = atoi(crate_tmp); //convert
                    sprintf(clines[line_read].text_line, "VX_BASELINE %d", baseline);
                    }
                if (items_read == 5)
                    {
                    if (strcmp(head_t, "HVDP_FARM") != 0)
                        {
                        fprintf(stderr, "Expect '%s' on line %d, but found '%s'\n",
                                "HVDP_FARM", lines, head_t);
                        return UPDATE_HVDP_ERR; //expect HVDP_FARM
                        }
                    else
                        {
                        first_hvdp_farm = tpa; //convert
                        sprintf(clines[line_read].text_line + strlen(clines[line_read].text_line),
                                "\nFIRST_HVDP_FARM %d", first_hvdp_farm);  //separate into two lines
                        }
                    }
                }
            clines[line_read].digital_crate = ALL_CRATES; //special ID for global setting
            line_read++; //if we got here, we got a good line
            }
        else  //syntax error
            {
            fprintf(stderr, "Error on line %d: %s --> Illegal line found in file '%s'\n",
                    lines, input, systemFile);
            return UPDATE_SYNTAX_ERR; //general syntax error
            }
        }

    //now we've read everything, proceed to update user_config file
    fclose(fs); //done with it


    //sort the digital stuff read, first by digital crate crate/number, then by slot number
    qsort(clines, line_read, sizeof(struct config_file_line), compare_clines);
    
    boolean comm = FALSE; //comment line?
    boolean opt = FALSE; //optional crate?
    //note: I decided not to do VME_CRATE for digital boards: TPAT, TLBD, TLBD2 for the following reason
    // 1. TPAT, TLBD/TLBD2 can be in any slots from P6-P9, different tester has different config, it's
    //    hard to regulate it
    // 2. the inventory of VME crate is done by synchro software, it's not very good just to treat these 2
    //    boards differently in doing inventory
    boolean all_crates_done = FALSE, vme_crate_done = TRUE, head_crate_done = FALSE;
    boolean dig0_done = FALSE, dig1_done = FALSE, dig2_done = FALSE, dig3_done = FALSE;
    boolean dig0 = FALSE, dig1 = FALSE, dig2 = FALSE, dig3 = FALSE; //digital crate
    boolean vme_crate = FALSE, head_crate = FALSE; //VME crate, head crate
    boolean dig0_comm = FALSE, dig1_comm = FALSE, dig2_comm = FALSE, dig3_comm = FALSE; //digital crate comment out
    boolean vme_crate_comm = FALSE, head_crate_comm = FALSE; //VME crate, head crate comment out
    boolean dig0_opt = FALSE, dig1_opt = FALSE, dig2_opt = FALSE, dig3_opt = FALSE; //digital crate optional
    EVX_DIGITAL_CRATE_TYPE dig0_type = EVX_VX250, dig1_type = EVX_VX250, dig2_type = EVX_VX250, dig3_type = EVX_VX250;
    boolean vme_crate_opt = FALSE, head_crate_opt = FALSE; //VME crate, head crate comment out
    char *ccrate = NULL; //current crate
    int ii = 0; //general index
    //read user_config file now, note we do this only for VX250/VX3 testers
    while (fgets(input, CHARS_PER_BD_ENTRY, fu) != NULL)
        {
        //we'll not use token because we don't need to down to that level
        in = input;
        input[strlen(input)-1] = '\0'; //convert newline to '\0'
        comm = FALSE;
    
        while (*in == ' ' || *in == '\t')
            in++; //skip white space

        if (strstr(in, "--") == in) //comment line
            {
            comm = TRUE;
            in += 2;
            while (*in == ' ' || *in == '\t' || *in == '-')
                in++; //skip white space and more 'comment'
            }

        //don't process comment line, so if a crate is commented out, it will not be processed.
        //user should make sure the testhead and all existing digital crates are configured
        if (*in == '\0')
            {
            fprintf(ft, "%s\n", input); //keep comments and blank lines
            continue;   //comment line w/ blank line
            }
        else if (strstr(in, "HEAD_COUNT") == in || //retain 'head_count'
                 strstr(in, "SPLIT_MEMORY") == in) //retain 'split_memory'
            {
            fprintf(ft, "%s\n", input); //keep these two
            continue;   
            }
        else if (strstr(in, "VX_BASELINE") == in || //ignore old "VX_BASELINE" spec
                 strstr(in, "HVDP_FARM") == in || //ignore old "HVDP_FARM" set
                 strstr(in, "FIRST_HVDP_FARM") == in) //ignore old "FIRST_HVDP_FARM" set
            {            
            //skip this line itself
            continue; //those are obsolete, even when they are commented out
            }
        else //a good line or a good comment line
            {
            //get a crate section ot device section, before process this section, we need
            //to take a look at the previous section
            if (strstr(in, "CRATE") == in || strstr(in, "DEVICES"))
                {
                //now if it's commented out digital crate, we'll add the digital boards belong
                //to it anyway(and also comment out)
                //put all_crate stuff here - global info
                if (!all_crates_done)
                    {
                    for (ii = 0; ii < line_read; ii++)
                        {
                        if (clines[ii].digital_crate == ALL_CRATES)
                            {
                            fprintf(ft, "%s\n", clines[ii].text_line); //inserted ALL_CRATES
                            clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                            }
                        }
                    //put a space here
                    fprintf(ft, "\n");
                    all_crates_done = TRUE; //flag it
                    }
                
                //first one is FUSION_VME_CRATE
                if (vme_crate) //previous one is VME crate
                    {
                    if (!vme_crate_done)
                        {
                        for (ii = 0; ii < line_read; ii++)
                            {
                            if ((clines[ii].digital_crate & CRATE_NAME_MASK) == VME_CRATE)
                                {
                                fprintf(ft, "%s%s%s\n",
                                        ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (vme_crate_comm ? "--  " : "    ")),
                                        clines[ii].text_line,
                                        (vme_crate_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                                clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                                }
                            }
                        //insert some blank lines
                        fprintf(ft, "%s", "\n\n");
                        if (!vme_crate_comm)
                            vme_crate_done = TRUE; //if it's not comment out, done!
                        }
                    else //already done
                        {
                        //fprintf(stderr, "Error: VME_CRATE already processed!\n");
                        }
                    vme_crate = FALSE;
                    }

                //digital crate - 0
                if (dig0) //previous one is digital crate 0
                    {
                    if (!dig0_done)
                        {
                        for (ii = 0; ii < line_read; ii++)
                            {
                            if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_ONE && clines[ii].digital_type == dig0_type)
                                {
                                fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig0_comm ? "--  " : "    ")),
                                        clines[ii].text_line,
                                        (dig0_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                                clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                                }
                            }
                        //insert some blank lines
                        fprintf(ft, "%s", "\n\n");
                        if (!dig0_comm)
                            dig0_done = TRUE; //if it's not comment out, done!
                        }
                    else //already done
                        {
                        fprintf(stderr, "Error: DIGITAL CRATE 1 already processed!\n");
                        }
                    dig0 = FALSE;
                    }
                
                 //digital crate - 1
                if (dig1) //previous one digital crate 1
                    {
                    if (!dig1_done)
                        {
                        for (ii = 0; ii < line_read; ii++)
                            {
                            if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_TWO && clines[ii].digital_type == dig1_type)
                                {
                                fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig1_comm ? "--  " : "    ")),
                                        clines[ii].text_line,
                                        (dig1_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                                clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                                }
                            }
                        //insert some blank lines
                        fprintf(ft, "%s", "\n\n");
                        if (!dig1_comm)
                            dig1_done = TRUE; //if it's not comment out, done!
                        }
                    else //already done
                        {
                        fprintf(stderr, "Error: DIGITAL CRATE 2 already processed!\n");
                        }
                    dig1 = FALSE;
                    }
                
                //digital crate - 2
                if (dig2) //previous one is digital crate 2
                    {
                    if (!dig2_done)
                        {
                        for (ii = 0; ii < line_read; ii++)
                            {
                            if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_THREE && clines[ii].digital_type == dig2_type)
                                {
                                fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig2_comm ? "--  " : "    ")),
                                        clines[ii].text_line,
                                        (dig2_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                                clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                                }
                            }
                        //insert some blank lines
                        fprintf(ft, "%s", "\n\n");
                        if (!dig2_comm)
                            dig2_done = TRUE; //if it's not comment out, done!
                        }
                    else //already done
                        {
                        fprintf(stderr, "Error: DIGITAL CRATE 3 already processed!\n");
                        }
                    dig2 = FALSE;                    
                    }
                
                //digital crate - 3
                if (dig3) //previous one is digital crate 3
                    {
                    if (!dig3_done)
                        {
                        for (ii = 0; ii < line_read; ii++)
                            {
                            if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_FOUR && clines[ii].digital_type == dig3_type)
                                {
                                fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig3_comm ? "--  " : "    ")),
                                        clines[ii].text_line,
                                        (dig3_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                                clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                                }
                            }
                        //insert some blank lines
                        fprintf(ft, "%s", "\n\n");
                        if (!dig3_comm)
                            dig3_done = TRUE; //if it's not comment out, done!
                        }
                    else //already done
                        {
                        fprintf(stderr, "Error: DIGITAL CRATE 4 already processed!\n");
                        }
                    dig3 = FALSE;
                    }

                //Fusion HF head crate
                if (head_crate) //previous one is head crate
                    {
                    if (!head_crate_done)
                        {
                        for (ii = 0; ii < line_read; ii++)
                            {
                            if ((clines[ii].digital_crate & CRATE_NAME_MASK) == HEAD_1)
                                {
                                fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (head_crate_comm ? "--  " : "    ")),
                                        clines[ii].text_line,
                                        (head_crate_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                                clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                                }
                            }
                        //insert some blank lines
                        fprintf(ft, "%s", "\n\n");
                        if (!head_crate_comm)
                            head_crate_done = TRUE; //if it's not comment out, done!
                        }
                    else //already done
                        {
                        fprintf(stderr, "Error: HEAD_CRATE already processed!\n");
                        }
                    head_crate = FALSE;
                    }
                    
                //now figure out what crate it is,
                //Note: if the crate is optional, the slots should also be declared as optional
                if (strstr(in, "CRATE") == in && !comm)
                    {
                    if (strstr(in, "-opt") && (!strstr(in, "--") || //no comment
                                               strstr(in, "-opt") < strstr(in, "--"))) //set before comment
                        opt = TRUE;
                    ccrate = in + 5; //skip "CRATE"
                    //skip spaces
                    while (*ccrate == ' ' || *ccrate == '\t')
                        ccrate++;

                    if (*ccrate == ':') //digital crate syntax
                        {
                        ccrate++; //skip ':'
                        while (*ccrate == ' ' || *ccrate == '\t')
                            ccrate++; //skip spaces
                        //get the digital crate type and num based on it's name
                        char *dcrate = strdup(ccrate);
                        //null terminate the crate name
                        char* l;
                        char *dcrate_name = strtok_r(dcrate, " \t", &l);
                        if (!dcrate_name)
                            {
                            free(dcrate);
                            continue; //invalid crate spec
                            }
                        int dig_crate_info = get_dig_crate_info(dcrate_name);
                        free(dcrate);
                        
                        if ((dig_crate_info >> 8) == VX250_DIG0_CRATE_NUM)
                            {
                            dig0 = TRUE; //digital 0 crate
                            dig0_comm = comm; //if it's comment
                            dig0_opt = opt;
                            dig0_type = EVX_DIGITAL_CRATE_TYPE((dig_crate_info & 0xFF) - 1);
                            }
                        else if ((dig_crate_info >> 8) == VX250_DIG1_CRATE_NUM)
                            {
                            dig1 = TRUE; //digital 0 crate
                            dig1_comm = comm; //if it's comment
                            dig1_opt = opt;
                            dig1_type = EVX_DIGITAL_CRATE_TYPE((dig_crate_info & 0xFF) - 1);
                            }
                        else if ((dig_crate_info >> 8) == VX250_DIG2_CRATE_NUM)
                            {
                            dig2 = TRUE; //digital 0 crate
                            dig2_comm = comm; //if it's comment
                            dig2_opt = opt;
                            dig2_type = EVX_DIGITAL_CRATE_TYPE((dig_crate_info & 0xFF) - 1);
                            }
                        else if ((dig_crate_info >> 8) == VX250_DIG3_CRATE_NUM)
                            {
                            dig3 = TRUE; //digital 0 crate
                            dig3_comm = comm; //if it's comment
                            dig3_opt = opt;
                            dig3_type = EVX_DIGITAL_CRATE_TYPE((dig_crate_info & 0xFF) - 1);
                            }
                        else if ((dig_crate_info >> 8) == COOLER_CRATE_NUM)
                            {
                            //good line, no special treatment - will be copied
                            }
                        else
                            {
                            //unknown digital crate, skipped?
                            continue;
                            }
                        }
                    else if (strstr(ccrate, "TC") == ccrate)
                        {
                        vme_crate = TRUE;  //VME crate
                        vme_crate_comm = comm;
                        vme_crate_opt = opt;
                        }
                    else if (strstr(ccrate, "TH") == ccrate)
                        {
                        //we'll not process the second head, so make sure it's the first head
                        char *head_s = strstr(ccrate, "-head");
                        if (head_s)
                            {
                            char *head_num = head_s + 5; //skip -head
                            while (*head_num == ' ' || *head_num == '\t')
                                head_num++;
                            if (*head_num == '1' || *head_num == '\0')
                                {
                                head_crate = TRUE;  //Test head
                                head_crate_comm = comm;
                                head_crate_opt = opt;
                                }
                            }
                        }
                    }                    
                }
            fprintf(ft, "%s\n", input); //copy this line
            }
        }

    //process the last crate, note this repeat the code that in 'while' loop,
    //it's kind of ugly, but I don't have much choice
    
    //first one is FUSION_VME_CRATE
    if (vme_crate) //previous one is VME crate
        {
        if (!vme_crate_done)
            {
            for (ii = 0; ii < line_read; ii++)
                {
                if ((clines[ii].digital_crate & CRATE_NAME_MASK) == VME_CRATE)
                    {
                    fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (vme_crate_comm ? "--  " : "    ")),
                            clines[ii].text_line,
                            (vme_crate_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                    clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                    }
                }
            //insert some blank lines
            fprintf(ft, "%s", "\n\n");
            if (!vme_crate_comm)
                vme_crate_done = TRUE; //if it's not comment out, done!
            }
        else //already done
            {
            //fprintf(stderr, "Error: VME_CRATE already processed!\n");
            }
        vme_crate = FALSE;
        }

    //digital crate - 0
    if (dig0) //previous one is digital crate 0
        {
        if (!dig0_done)
            {
            for (ii = 0; ii < line_read; ii++)
                {
                if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_ONE && clines[ii].digital_type == dig0_type)
                    {
                    fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig0_comm ? "--  " : "    ")),
                            clines[ii].text_line,
                            (dig0_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                    clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                    }
                }
            //insert some blank lines
            fprintf(ft, "%s", "\n\n");
            if (!dig0_comm)
                dig0_done = TRUE; //if it's not comment out, done!
            }
        else //already done
            {
            fprintf(stderr, "Error: DIGITAL CRATE 1 already processed!\n");
            }
        dig0 = FALSE;
        }
                
    //digital crate - 1
    if (dig1) //previous one digital crate 1
        {
        if (!dig1_done)
            {
            for (ii = 0; ii < line_read; ii++)
                {
                if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_TWO && clines[ii].digital_type == dig1_type)
                    {
                    fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig1_comm ? "--  " : "    ")),
                            clines[ii].text_line,
                            (dig1_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                    clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                    }
                }
            //insert some blank lines
            fprintf(ft, "%s", "\n\n");
            if (!dig1_comm)
                dig1_done = TRUE; //if it's not comment out, done!
            }
        else //already done
            {
            fprintf(stderr, "Error: DIGITAL CRATE 2 already processed!\n");
            }
        dig1 = FALSE;
        }
                
    //digital crate - 2
    if (dig2) //previous one is digital crate 2
        {
        if (!dig2_done)
            {
            for (ii = 0; ii < line_read; ii++)
                {
                if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_THREE && clines[ii].digital_type == dig2_type)
                    {
                    fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig2_comm ? "--  " : "    ")),
                            clines[ii].text_line,
                            (dig2_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                    clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                    }
                }
            //insert some blank lines
            fprintf(ft, "%s", "\n\n");
            if (!dig2_comm)
                dig2_done = TRUE; //if it's not comment out, done!
            }
        else //already done
            {
            fprintf(stderr, "Error: DIGITAL CRATE 3 already processed!\n");
            }
        dig2 = FALSE;                    
        }
                
    //digital crate - 3
    if (dig3) //previous one is digital crate 3
        {
        if (!dig3_done)
            {
            for (ii = 0; ii < line_read; ii++)
                {
                if ((clines[ii].digital_crate & CRATE_NAME_MASK) == DIGIT_FOUR && clines[ii].digital_type == dig3_type)
                    {
                    fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (dig3_comm ? "--  " : "    ")),
                            clines[ii].text_line,
                            (dig3_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                    clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                    }
                }
            //insert some blank lines
            fprintf(ft, "%s", "\n\n");
            if (!dig3_comm)
                dig3_done = TRUE; //if it's not comment out, done!
            }
        else //already done
            {
            fprintf(stderr, "Error: DIGITAL CRATE 4 already processed!\n");
            }
        dig3 = FALSE;
        }

    //Fusion HF head crate
    if (head_crate) //previous one is head crate
        {
        if (!head_crate_done)
            {
            for (ii = 0; ii < line_read; ii++)
                {
                if ((clines[ii].digital_crate & CRATE_NAME_MASK) == HEAD_1)
                    {
                    fprintf(ft, "%s%s%s\n", ((clines[ii].digital_crate & NONE_EXIST_BD) ? "" : (head_crate_comm ? "--  " : "    ")),
                            clines[ii].text_line,
                            (head_crate_opt && !strstr(clines[ii].text_line, "-opt")) ? "   -opt" : "");
                    clines[ii].digital_crate = NO_CRATE; //mark it as invalid now
                    }
                }
            //insert some blank lines
            fprintf(ft, "%s", "\n\n");
            if (!head_crate_comm)
                head_crate_done = TRUE; //if it's not comment out, done!
            }
        else //already done
            {
            fprintf(stderr, "Error: HEAD_CRATE already processed!\n");
            }
        head_crate = FALSE;
        }

    //here we can choose to add digital crate if it is found but not configured in the
    //original user_config file
    
    //now copy the tmp file to the new user_config file
    fclose(fu); //close files first
    fclose(ft);

    return UPDATE_OK;
    }

#define SystemFileName "SystemFile"
#define UserConfigName "user_config"
#define UserPwrupFile  "user_pwr_up" //possibly add load_tm dsp_rcv ...
#define PmosUserConfig  ".pmos_user_config" //make it hidden (temporary user_config file for PMOS)

extern TEXT ltx_path[MAX_PNAME];
    
//this function update the files under <tester>/pwrup directory that
//needs to change because of the new process model in R12
int update_powerup_files(const char *tester_name, const char *real_user_config, char *pmos_user_config, char *SystemFile)
    {
    //get tester digital type (read_user_config) - do this only for VX250/VX3 testers
    user_config_struct *user_config_s = NULL;
    STS sts;
    read_user_config((char *)tester_name, user_config_s, &sts);
    if (!sts.ok() || !user_config_s)
        return UPDATE_FILE_ERR; //file permission problem?

    //get tester dir
    const char *tester_path =  GetTesterDir(tester_name);

    if (!(user_config_s->digital_crate == EVX_VX250 || user_config_s->digital_crate == EVX_VX500))
        {
        //get the pmos user_config which should be the same as real user_config
        TEXT        udef_pwr_dir[MAX_PNAME+1] = "";
        TEXT        def_pwr_dir[MAX_PNAME+1] = "";
        TEXT        upwr_dir[MAX_PNAME + 1] = "";
        TEXT        pwr_dir[MAX_PNAME + 1] = "";
        sprintf(udef_pwr_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[user_config_s->digital_crate], NAMES_PWRUP_DIR_TEXT);
        sprintf(def_pwr_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[user_config_s->digital_crate], NAMES_APWRUP_DIR_TEXT);
        sprintf(upwr_dir, "%s/%s", (char *)tester_path, NAMES_PWRUP_DIR_TEXT);
        sprintf(pwr_dir, "%s/%s", (char *)tester_path, NAMES_APWRUP_DIR_TEXT);
        find_file (pmos_user_config, MAX_PNAME, (char *)real_user_config, upwr_dir, pwr_dir, udef_pwr_dir, def_pwr_dir, NULL);
        return UPDATE_OK;
        }

    //now we are only deal with VX250/VX3 cases

    //default PMOS user_config file name    
    sprintf(pmos_user_config, "%s/pwrup/%s", tester_path, PmosUserConfig);

    //get user_config file for the tester
    char user_config[PATH_MAX] = "";


    if (real_user_config && (*real_user_config == '/')) //if real one full path specified
        strcpy(user_config, real_user_config);
    else
        {
        sprintf(user_config, "%s/pwrup/%s", tester_path, UserConfigName);
        if (access(user_config, F_OK) == -1)
            {
            //no tester specific user_config - use system default
            fprintf(stderr, "Tester specific user_config not found, make a copy from system default.\n");
            char localCmd[PATH_MAX*2 + 10] = "";            
            if (user_config_s->digital_crate == EVX_VX500)
                snprintf(localCmd, PATH_MAX*2 + 10, "/bin/cp %s/default_sims/HF_VX3_sim/pwrup/user_config %s", ltxhome(), user_config);
            else
                snprintf(localCmd, PATH_MAX*2 + 10, "/bin/cp %s/default_sims/HF_sim/pwrup/user_config %s", ltxhome(), user_config);

            system(localCmd);

            chmod(user_config, 0666);
            }
        }
    
    //get system file for the tester
    //char SystemFile[PATH_MAX] = "";
    sprintf(SystemFile, "%s/pwrup/%s", tester_path, SystemFileName);
    if (access(SystemFile, F_OK) == -1)
        {
        //no SystemFile - use system default
        fprintf(stderr, "Tester specific SystemFile not found, make a copy from system default.\n");
        //make a copy for the tester/simulator (otherwise later save SystemFile from configurationTool won't work)
        char localCmd[PATH_MAX*2 + 10] = "";
        if (user_config_s->digital_crate == EVX_VX500)
            sprintf(localCmd, "/bin/cp %s/default_sims/HF_VX3_sim/pwrup/SystemFile %s", ltxhome(), SystemFile);
        else
            sprintf(localCmd, "/bin/cp %s/default_sims/HF_sim/pwrup/SystemFile %s", ltxhome(), SystemFile);

        system(localCmd);

        chmod(SystemFile, 0666);
        }
    
    //check the file to see if it's already updated - how do we tell this?
    //1. see if any digital crate already has slots configured?
    //2. see if the testhead crate already has PEC cards(J2001) configured?
    if (!check_need_update(user_config))
        {
        fprintf(stderr, "The pwrup files were already updated!\n");
        sprintf(pmos_user_config, "%s/pwrup/%s", tester_path, UserConfigName);
        return UPDATE_ALREADY_DONE;
        }


    //put stuff inside SystemFile into user_config file
    BOOL do_dpro = FALSE; //pass this to tell if we need to add "load_tm dsp_rcv" to user_pwrup_file    
    int result = convert_config_syntax(SystemFile, user_config, pmos_user_config, do_dpro);

    //check result
    if (result != UPDATE_OK)
        {
        //print out error message
        print_update_err_msg(result);
        return result;
        }

    
    
    return UPDATE_OK;
    }



//call this to try to update pwrup files
void PMOSPwrupFiles::update_pwrup_files()
    {
    //pass the to outside update_powerup_files call
    update_sts = update_powerup_files(sim_tester_name, real_user_config, pmos_user_config, (char *)systemFile);

    //if update_sts is UPDATE_OK, everything is OK
    //if update_sts is not UPDATE_OK,
    //  1. if the expected .pmos_user_config file is generated, issue minor warnings
    //  2. if the expected .pmos_user_config file is not generated, issue severe warnings
    //those information will be returned by get_update_err()
    }

const char *PMOSPwrupFiles::get_update_err() const
    {
    if (update_sts == UPDATE_OK)
        return NULL;
    else if (update_sts == UPDATE_ALREADY_DONE)
        {
        return "Note: the current user_config file is a unified configuration for the entire tester,\n"
            "advise to change it back to be compatible with R11 and older releases.";
        }
    else
        {
        return "Severe error during generating unified tester configuration internally!";
        }
    }
        
//destructor
PMOSPwrupFiles::~PMOSPwrupFiles()
    {
    //takes care of remove the file is new one created
    if (strstr(pmos_user_config, PmosUserConfig) != NULL)
        {
        if (access(pmos_user_config, W_OK) == 0)
            {
            //unlink(pmos_user_config);
            }
        }
    }

//lineno:        the lineno found by read_user_config
//crate:         the crate number currently work on (-1 if no current crate)
//crate_name:    the name of the crate, this can be derived from crate number, but we
//               requires it explicitly in case this needs to be compiled standalone
//line:          the exact line to search for
//config_file:   the real user_config file
int map_pmos_config_line_in_user_config(const char *pmos_config, int lineno, int crate, const char *crate_name,
                                            const char *line, const char *config_file)
    {
    //if this file is the same as config_file, just return the lineno
    if (strcmp(pmos_config, config_file) == 0)
        return lineno;

    int index = 0; //search the file from the beginning

    //open the file
    FILE *fc = fopen(config_file, "r");
    if (!fc)
        return -1;

    char buf[256] = ""; //line buffer for each line, 256 is big enough for user_config
    int done = 0; //stop flag
    int crate_found = 0;
    
    while (!feof(fc) && !done)
        {
        if (!fgets(buf, 256, fc))
            {
            char szError[1024];
            fprintf(stderr, "Error reading file %s - %s\n", config_file, strerror_r(errno, szError, 1024));
            return -1;
            }
        index++; //increase for each line read
        buf[strlen(buf) - 1 ] = '\0'; //convert the terminating '\n' into null
        //check the first line that matches the crate name
        if (crate >= 0)
            {
            //if crate already found, just match the line
            if (crate_found)
                {
                if (strcmp(buf, line) == 0)
                    done = 1;
                }
            else if (strstr(buf, crate_name)) //search the crate first
                {
                //requied: 1. not a comment line
                //         2. match crate number
                char *token = NULL;
                char* l;
                token = strtok_r(buf, " \t", &l);
                if (strcmp(token, "CRATE") == 0) //exact match CRATE keyword
                    {
                    //get next token: either number, or text or ':'
                    token = strtok_r(NULL, " \t", &l);
                    //if it's number, the number has to match; otherwise just match the crate name
                    if (token && ((!(token[0] >= '0' && token[0] <= '9')) || (atoi(token) == crate)))
                        {
                        //search from here until the line is found
                        crate_found = 1;
                        }
                    }
                }
            }
        else
            {
            if (strcmp(buf, line) == 0) //exact match
                done = 1;
            }
        //for all other cases, continue
        }

    //close the file and return result
    fclose(fc);
    
    return index;
    }
        
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
