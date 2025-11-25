/*******************************************************************************
 *           Copyright 1997, LTX Corporation, Westwood, MA
 *
 *  yux    03/25/2003   Copied from tcif/tcif_history.c
 *
 */


#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/stat.h>
#include <errno.h>
#include <time.h>
#include "include/calendar.hxx"
#include "util/ltx_trans_path.h"
#include "include/strlib.h"
#include "include/tcif_history.h"
#include "include/inv_bif_funct.h"
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"
#include "inventory/inv_iu_database.h"
#include <stdlib.h>

static BOOL backup_tester_history(char* history_file, char* previous_config_file,
                           char* dump_date_file, char* current_date);
/*-h- VOID board_inv_info(BOARD_INFO *board_info)
 *
 * board_info - pointer to a BOARD_INFO structure that will receive the     
 *              board configuration information.
 *              The "handle" element is input to the routine and indicates
 *              the board for which config. info is requested.
 *              All other elements of the structure are output and
 *              contain configuration info obtained from the inventory
 *              database.
 *
 * Returns: Nothing
 *
 * Retrieves board configuration information for a particular board from
 * the inventory database.
 *
 */
static VOID board_inv_info(BOARD_INFO  *board_info)
    {
    INV_BD_INFO board;

    WORD        len;

    /* Obtain all necessary information about the board */
    /* from the inventory database                      */

    /* Crate id */
    inv_get_board_info(board_info->handle, &board, ID_CRATE);
    board_info->crate = board.crate;
    
    /* Slot id */
    inv_get_board_info(board_info->handle, &board, ID_SLOT);
    board_info->slot = board.slot;

    /* Part number prefix */
    inv_get_board_info(board_info->handle, &board, ID_PN_PFX);
    board_info->pn_pfx = board.pn_pfx;
    
    /* Part number */
    inv_get_board_info(board_info->handle, &board, ID_PART);
    board_info->part = board.part;

    /* Variation */
    inv_get_board_info(board_info->handle, &board, ID_VAR);
    board_info->var = board.var;

    /* Revision level */
    inv_get_board_info(board_info->handle, &board, ID_REV);
    /* Fill in with spaces if necessary */
    len = strlen(board.rev);
    strncpy(&board.rev[len], SPACES, REV_STRING_LEN-len-1);
    board.rev[REV_STRING_LEN-1] = '\0';
    strcpy(board_info->rev, board.rev);

    /* Serial number */
    inv_get_board_info(board_info->handle, &board, ID_SERIAL);
    /* Fill in with spaces if necessary */
    len = strlen(board.serial);
    strncpy(&board.serial[len], SPACES, SERIAL_NO_LEN-len-1);
    board.serial[SERIAL_NO_LEN-1] = '\0';
    strcpy(board_info->serial, board.serial);

    /* Board name */
    inv_get_board_info(board_info->handle, &board, ID_BD_NAME);
    /* Fill in with spaces if necessary */
    len = strlen(board.bd_name);
    strncpy(&board.bd_name[len], SPACES, NAME_LEN-len-1);
    board.bd_name[NAME_LEN-1] = '\0';
    strcpy(board_info->name, board.bd_name);

    /* Manufacturing date */
    inv_get_board_info(board_info->handle, &board, ID_MFG);
    board_info->mfg_date.year = board.mfg.year%100;
    board_info->mfg_date.month = board.mfg.month;
    board_info->mfg_date.day  = board.mfg.day;

    return;        
    }


/*-h- VOID write_header(FILE *fd, BOOL initial)
 *
 * fd      - file descriptor for the file where the initial header should be 
 *           written
 *
 * initial - indicates if an initial header should be written to the file (TRUE)
 *           or if a secondary header needs to be written (FALSE)
 *
 * Returns: Nothing
 *
 * Writes a header to the "tester_history" file.  
 *
 */
static VOID write_header(FILE *fd, BOOL initial)
    { 
    INT        i;
    BOARD_INFO board;
    TEXT       *head_type_end;
    Calendar   cur_time;

    /* This is plain and simple... Just writing a header */

    if (initial)
        fprintf(fd,
                "                   Status of Tester");
    else        
        fprintf(fd,
                "\n                   Delta on Tester");
    
    fprintf(fd,
            " %s (%s",
            leafname (tester_dir),
            "One head:");

    /* Find the head types in use by the tester */
    for (i = 0; i < 1; i++) //hard coded head count 1
        {
        board.handle = 0;

        /* Search for the crate/slot that has the head type */
        /* embeded in the board name                        */
        while ( board.handle < get_board_handle_count())
            {
            board_inv_info(&board);
            if (board.crate == HEAD_CRATE+i &&
                board.slot  == HEAD_SLOT)
                break;
            else
                board.handle++;
             }
        /* Check if we really found the desired crate/slot */
        if (board.crate == HEAD_CRATE+i && board.slot == HEAD_SLOT)
            {
            /* Look for "_CRATE" in the board's name      */
            /* The head type will be everything before it */
            head_type_end = strstr(board.name, "_CRATE");
            if (head_type_end)
                {
                *head_type_end = '\0';
                fprintf(fd,
                        " %s",
                        board.name);
                }
            }
        }
           
    fprintf(fd,
            ") on %s",
            cur_time.get_gmt_string("%Y-%m-%d"));
    fprintf(fd,
            " %s UTC",
            cur_time.get_gmt_string("%H:%M:%S") );
    fprintf(fd,
            "  (Rev. %s)\n", TESTER_HISTORY_REV);
    fprintf(fd, 
            "           <%23.25sCurrent Hardware%23.25s>",
            BLANK_FIELD,
            BLANK_FIELD);
    fprintf(fd,
            "<%23.25sPrevious Hardware%23.25s>\n",
            BLANK_FIELD,
            BLANK_FIELD);
    fprintf(fd, " Crate Slot Part     Var Rev  Serial  Mfg Date   Name");
    fprintf(fd, "                           Part     Var Rev  Serial  Mfg Date   Name                          ");
    fprintf(fd, " Inventory Unit  Head Channels\n");

    return;
    }          


/*-h- VOID write_board_channels(FILE *fd, BDHANDLE handle)
 *
 * fd     - file descriptor for the file where the channel information is to
 *          be written to.
 * handle - board handle for which channel information is requested
 *
 * Returns: Nothing
 *
 * This function writes the all channels assigned to a particular
 * board. All channels for all inventory units using the board are listed.
 *
 */
static VOID write_board_channels(FILE *fd, BDHANDLE handle)
    {   
    INT           hd = 1; //hard coded
    IUDB_HANDLE   iudb;
    GENERIC_LIST  *iu_list;
    GENERIC_LIST  *iu_ptr;
    GENERIC_LIST  *board_ptr;
    IU_DATA       *iu;
    IU_DATA_BOARD *board_data;
    CHAN_SET      *channels;
    BOOL           first;

    first = TRUE;

    /* Access all inventory units for all heads in the tester */
        {
        /* Obtain iu database for this head... */
        iudb = get_iu_database();

        /* ... and the iu list for this head */
        iu_list = iudb_get_iu_list(iudb);

        /* Search the whole iu list for iu's that use the board */
        //use 'list_del' which will return the next node and delete the current one
        for (iu_ptr=iu_list; iu_ptr != NULL; iu_ptr=list_del(iu_ptr))
            {
            iu = (IU_DATA *) iu_ptr->data;

            /* Check if the iu uses the board we are looking for */
            for ( board_ptr = iu->first_board;
                  board_ptr != NULL;
                  board_ptr =  board_ptr->next)
                {
                board_data = (IU_DATA_BOARD *) board_ptr->data;
                if (handle == board_data->board )
                    {
                    /* We found a match! */
                    channels = board_data->channels;

                    /* If the board handles "all" channels, */
                    /* do not bother to log it              */
                    if (channels->setptr[0] != 0xff)
                        {
                        /* The board only handle a specific set of channels */
                        /* So let's list them                               */

                        /* If this is not the first iu being logged,  */
                        /* then we need to write some spaces to align */
                        /* this information with the previous iu info */
                        if (!first)
                            fprintf(fd, "\n+%147.147s", SPACES);
                        else
                            first = FALSE;

                        /* Write the head,related channels and iu_name*/
                        fprintf(fd, "%-15.15s", iu->iu_name);
                        fprintf(fd, "   %d  ", hd);
                        cs_display(fd, channels);
                        }
                    }
                }
            }
        }

    return;
    }


/*-h- VOID read_previous_config(FILE *fd, BOARD_INFO *board)
 *
 * fd     - file descriptor for the file containing the tester's previous   
 *          configuration
 * board  - pointer to a BOARD_INFO structure. All fields in the structure
 *          are written to with the contents of the previous configuration
 *          record 
 * Returns: Nothing
 *
 * Reads a previous configuration record into a BOARD_INFO structure.
 *
 */
static VOID read_previous_config(FILE *fd, BOARD_INFO *board)
    {

    /* Read the next line in the previous configuration file */

    fread(board, sizeof(BOARD_INFO), 1, fd);

    }


/*-h- VOID write_previous_config_record(FILE *fd, BOARD_INFO *board)
 *
 * fd     - file descriptor for the file containing the tester's previous   
 *          configuration
 * board  - pointer to a BOARD_INFO structure. Contains the configuration  
 *          of the board to be added to the "previous configuration"
 *          file                                          
 * Returns: Nothing
 *
 * Writes an entry to the previous configuration file 
 *
 */
static VOID write_previous_config_record(FILE *fd, BOARD_INFO *board)
    {

    /* Plain and simple... just add a line to a file */
    
    fwrite(board, sizeof(BOARD_INFO), 1, fd);

    }


/*-h- VOID write_addition_line(FILE *fd, BOARD_INFO *board_info)
 *
 * fd         - file descriptor for the file that will receive the
 *              "addition" line
 * board_info - pointer to a BOARD_INFO structure that contains the     
 *              configuration of the board added to the tester
 *
 * Returns: Nothing
 *
 * Writes an "addition" line to the tester_history file with the
 * appropriate format.    
 *
 */
static VOID write_addition_line(FILE *fd, BOARD_INFO *board_info)
    {
    
    /* Write the info about the new board */
    fprintf(fd,
            " %3d  %4d  %03d-%04d %2d  %2.2s %9.9s %2.2d-%2.2d-%2.2d %-32.32s",
            board_info->crate, 
            board_info->slot,
            board_info->pn_pfx,
            board_info->part,
            board_info->var,
            board_info->rev,
            board_info->serial,
            board_info->mfg_date.year,
            board_info->mfg_date.month,
            board_info->mfg_date.day,
            board_info->name);
   
    /* and blank fields in the previous config. part of the line */
    fprintf(fd,
            " %8.8s %2.2s  %2.2s %9.9s %8.8s %32.32s ",
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD);

    /* Now write all channels that are assigned to this board (if any) */
    write_board_channels(fd, board_info->handle);

    fprintf(fd, "\n");

    }


/*-h- VOID write_deletion_line(FILE *fd, BOARD_INFO *board_info)
 *
 * fd         - file descriptor for the file that will receive the
 *              "deletion" line
 * board_info - pointer to a BOARD_INFO structure that contains the     
 *              configuration of the board removed from the tester
 *
 * Returns: Nothing
 *
 * Writes a "deletion" line to the tester_history file in the
 * appropriate format.    
 *
 */
static VOID write_deletion_line(FILE *fd, BOARD_INFO *board_info)
    {   
    /* Write the deletion part of the line... */
    fprintf(fd,
            " %3d  %4d  %8.8s %2.2s  %2.2s %9.9s %8.8s %32.32s",
            board_info->crate, 
            board_info->slot,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD,
            BLANK_FIELD);
   
    /* and the info about the board that's no longer there */
    fprintf(fd,
            " %03d-%04d %2d  %2.2s %9.9s %2.2d-%2.2d-%2.2d %-32.32s\n",
            board_info->pn_pfx,
            board_info->part,
            board_info->var,
            board_info->rev,
            board_info->serial,
            board_info->mfg_date.year,
            board_info->mfg_date.month,
            board_info->mfg_date.day,
            board_info->name);
   
    return;
    }


/*-h- VOID write_replacement_line(FILE *fd, BOARD_INFO *new_board,
 *                                BOARD_INFO *old_board)
 *
 * fd        - file descriptor for the file that will receive the
 *             "replacement" line
 * new_board - pointer to a BOARD_INFO structure that contains the     
 *             configuration of the board added to the tester
 * old_board - pointer to a BOARD_INFO structure that contains the
 *             configuration of the board being replaced
 *
 * Returns: Nothing
 *
 * Writes a "replacement" line to the tester_history file in the
 * appropriate format.    
 *
 */
static VOID write_replacement_line(FILE *fd, BOARD_INFO *new_board,
                             BOARD_INFO *old_board)
    {    
    /* Write info about new board...    */
    fprintf(fd, 
            " %3d  %4d  %03d-%04d %2d  %2.2s %9.9s %2.2d-%2.2d-%2.2d %-32.32s",
            new_board->crate, 
            new_board->slot,
            new_board->pn_pfx,
            new_board->part,
            new_board->var,
            new_board->rev,
            new_board->serial,
            new_board->mfg_date.year,
            new_board->mfg_date.month,
            new_board->mfg_date.day,
            new_board->name);
   
    /* and about the old board          */
    fprintf(fd, 
            " %03d-%04d %2d  %2.2s %9.9s %2.2d-%2.2d-%2.2d %-32.32s ",
            old_board->pn_pfx,
            old_board->part,
            old_board->var,
            old_board->rev,
            old_board->serial,
            old_board->mfg_date.year,
            old_board->mfg_date.month,
            old_board->mfg_date.day,
            old_board->name);

    /* Now write all channels that are assigned to the new board (if any) */
    write_board_channels(fd, new_board->handle);

    fprintf(fd, "\n");

    return;
    }


/*-h- BOOL same_configuration(BOARD_INFO *board_a, BOARD_INFO *board_b)
 *
 * board_a - pointer to a BOARD_INFO structure  
 * board_b - pointer to a BOARD_INFO structure
 *
 * Returns: TRUE  if board_a and board_b have the same configuration
 *          FALSE if board_a and board_b do *not* have the same configuration 
 *
 * Compares the configuration of two boards. All elements in the BOARD_INFO
 * structure are considered in the comparison, with the exception of "handle"
 *
 */
static BOOL same_configuration(BOARD_INFO *board_a, BOARD_INFO *board_b)
    {

    /* Check if all fields match */
    
    if (board_a->crate != board_b->crate)
       return FALSE;
    else if (board_a->slot != board_b->slot)
        return FALSE;
    else if (board_a->pn_pfx != board_b->pn_pfx)
        return FALSE;
    else if (board_a->part != board_b->part)
        return FALSE;
    else if (board_a->var != board_b->var)
        return FALSE;
    else if (strcmp(board_a->rev, board_b->rev))
        return FALSE;
    else if (strcmp(board_a->serial, board_b->serial))
        return FALSE;
    else if (board_a->mfg_date.year != board_b->mfg_date.year)
        return FALSE;
    else if (board_a->mfg_date.month != board_b->mfg_date.month)
        return FALSE;
    else if (board_a->mfg_date.day != board_b->mfg_date.day)
        return FALSE;
    else if (strcmp(board_a->name, board_b->name))
        return FALSE;

    /* If we got here, means that all fields match! */
    return TRUE;
    }

/*-h- WORD record_checksum( BOARD_INFO *board )
 *
 * Returns: XOR of all words in the BOARD_INFO structure. *
 */
static WORD record_checksum(BOARD_INFO *board)
    {
    WORD checksum;
    COUNT i;    

    checksum = 0;
    
    /* Get all words that make up the board info and XOR them */
    
    for (i = 0; i < sizeof(BOARD_INFO)/sizeof(WORD); i++)
        checksum ^= ((WORD *) board)[i];

    return(checksum);
    }

/*-h- BOOL build_tester_history( VOID )
 *
 * Returns: TRUE  if "tester_history" file generated/updated successfully   
 *          FALSE if "tester_history' file not generated/updated              
 *
 * Cretes/updates the "tester_history" file.
 *
 */
BOOL build_tester_history( VOID )
    {
    FILE *previous_config;                 /* file descriptor for previous    */
                                           /* configuration file              */
    FILE *history;                         /* file descriptor for             */
                                           /* tester_history file             */
    FILE* dump_date_record = NULL;
   
    BOARD_INFO current_board;              /* structure containing the board's*/
                                           /* current configuration           */
    BOARD_INFO previous_board;             /* structure containing the board's*/
                                           /* previous configuration          */

    TEXT previous_config_file[MAX_PNAME];  /* holds the complete file name    */
                                           /* the previous configuration file */
    TEXT history_file[MAX_PNAME];          /* holds the complete file name    */
                                           /* the tester history file         */
    TEXT history_bak_file[MAX_PNAME]; 

    TEXT dump_date_file[MAX_PNAME];

    BOOL history_exist = FALSE;
    BOOL previous_exist  = TRUE;           /* indicates existence of previous */
                                           /* configuration file              */
    
    BOOL history_header  = FALSE;          /* indicates if a header was       */
                                           /* written to the history file     */

    WORD checksum;                         /* checksum of the previous config */
                                           /* file                            */

    WORD word;                             /* Used during checksum calculation*/

    TEXT previous_version[sizeof(TESTER_HISTORY_REV)]; /* version of the prev.*/
                                                       /* configuration file  */

    BOOL dump_successful;                  /* Used by backup methods to determine */
    TEXT current_date[DATE_SIZE+1] = "";   /* the date of the last full dump.     */
    TEXT filed_date[DATE_SIZE+1] = "";     /* (Must happen every 90 days)          */
    
    BOOL file_too_large = FALSE;           /* Set to TRUE when tester_history file */
                                           /* max size exceeded.                   */
    BOOL file_too_old = FALSE;             /* Set to TRUE when tester_history file older than allowed. */
    time_t current_time_seconds;           /* Current time in seconds since the epoch */
    time_t previous_time_seconds;          /* Previous time read from file and converted to seconds */
    struct tm previous_time                /* Previous time in a time structure */
		= { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL }; 
    struct stat stat_buf;                  /* Hold the stat so we can see the size of the history file */

    /*init current_board and previous_board*/
    memset(&current_board, 0, sizeof(BOARD_INFO));
    memset(&previous_board, 0, sizeof(BOARD_INFO));
    /* initialize files */
    sprintf(history_file, "%s/user_data/%s",
                                   tester_dir, TESTER_HISTORY_FILE);
    sprintf(history_bak_file, "%s/user_data/%s",
                                   tester_dir, TESTER_HISTORY_BAK_FILE);
    sprintf(dump_date_file, "%s/user_data/%s",
                                   tester_dir, DUMP_DATE_FILE);

    /* Open previous configuration file for reading */
    sprintf(previous_config_file, "%s/user_data/%s",
                                   tester_dir, PREVIOUS_CONFIG_FILE);
    previous_config = ltxhome_fopen(previous_config_file, "r");

    pr (P_LOG, "\n\n-------- Tester History File Maintenance --------\n\n");
    
    /* If previous configuration file does not exist, */
    /* or it was r/w/x protected, remove all history  */
    /* files if they exist.*/ 
    /* set flag indicating that we need to create one */
    if (previous_config == NULL)
        {
        pr (P_LOG, "Cannot access previous configuration file - Remove all archive-related files\n");
        /* Don't care if they exist or not, just go ahead and try to remove them */
        unlink(history_file);
        unlink(history_bak_file);
        unlink(dump_date_file);
        unlink(previous_config_file);
        previous_exist = FALSE;
        }
    else
        {
        /* Check if the previous configuration file format */
        /* is compatible with the current version          */
        fread(previous_version, sizeof(TESTER_HISTORY_REV),
              1, previous_config);

        if (strncmp(previous_version, TESTER_HISTORY_REV, sizeof(TESTER_HISTORY_REV)))
            {
            /* Oops... Previous configuration file was created with a different format */
            /* Scrap this file and create a new one                                    */
            fclose(previous_config);
            previous_exist = FALSE;
            pr (P_LOG, "Previous configuration file from incompatible version.\n");
            }
        else
            {
            /* Now compute the previous config. file checksum */
            /* Just to be safe it is not corrupted            */
            checksum = 0;
            fread(&word, sizeof(WORD), 1, previous_config);
            while (feof(previous_config) == 0)
                {
                checksum ^= word;
                fread(&word, sizeof(WORD), 1, previous_config);
                }
            
            /* By reading the whole file, we also read the last word in the file, */
            /* which contains the file checksum. Since all we do are XORs, the    */
            /* the result from the above calculation should be zero if the file   */
            /* has a valid checksum                                               */
            if (checksum)
                {
                /* Bad checksum... Scrap old file and create a new one */
                fclose(previous_config);
                previous_exist = FALSE;
                pr (P_LOG, "Invalid checksum in the previous configuration file.\n");
                }
            else
                {
                /* Reposition the file just after the file revision */
                fseek(previous_config, sizeof(TESTER_HISTORY_REV), SEEK_SET);
                }
            }
        }

    /* Check if we already have a tester history file */
    if( (history = ltxhome_fopen(history_file, "r")) )
      {
        history_exist = TRUE;
        fclose(history);
      }

    /* Open tester_history file for appending   */
    /* This creates the file if necessary       */
    history = ltxhome_fopen(history_file, "a+");
    /* If we can not open/create tester_history file, give up */
    /* since there will be no way of recording changes to the */
    /* tester hardware.                                       */
    if (history == NULL)
        {
        pr (P_LOG, "Could not open tester_history file. Check file permissions!\n");
        /* Close previous configuration file if it was opened */
        if (previous_exist)
            fclose(previous_config);
         
        pr (P_LOG, "\n----- End Tester History File Maintenance --------\n\n");
        return(FALSE);
        }

    /* set it globally read/write permission */
    fchmod(fileno(history), 0666);

    
    /* If the previous configuration file and tester_history are present, we need to compare the */
    /* current configuration against the current */
    if (previous_exist && history_exist)
        {
        pr (P_LOG, "Found previous config and tester_history. Updating...\n");

        /* Let's compare the current configuration with the previous one */
        /* Log any changes to tester_history file                        */
       
        /* Start with the first board in the current inventory database... */
        current_board.handle = 0;

        /* ... and with the first board in the previous inventory database */
        read_previous_config(previous_config, &previous_board);

        /* Go through the whole inventory database and/or                  */
        /* the whole previous configuration file (whatever finishes first) */
        while ( current_board.handle < get_board_handle_count() &&
                feof(previous_config) == 0 )           
            {         
            board_inv_info(&current_board);
            /* Compare the current configuration of the board */
            /* against the previous                           */
            if (!same_configuration(&current_board, &previous_board))
                {
                /* The board configuration has changed since last time... */
            
                /* If this is the first change detected, then it's time */
                /* to write a header to the history file                */
                if (!history_header)
                    {
                    write_header(history, FALSE);
                    history_header = TRUE;
                    }

                /* Check if crate & slot are the same */
                if ( (current_board.crate == previous_board.crate) &&
                     (current_board.slot  == previous_board.slot) )
                    {
                    /* Crate and slot are the same, so we must have replaced */
                    /* the board in this slot                                */
                    write_replacement_line(history,
                                           &current_board,
                                           &previous_board);
                
                    /* Get info about next board in the inventory database... */
                    current_board.handle++;
                    /* ... and in the previous configuration file             */
                    read_previous_config(previous_config, &previous_board);
                    }
                else if ( ((current_board.slot < previous_board.slot) &&
                           (current_board.crate == previous_board.crate)) ||
                           (current_board.crate < previous_board.crate) )
                    {
                    /* We either are in the same crate but it now has a new   */
                    /* board on a previously unused slot... or we have a      */
                    /* whole new crate                                        */
                    /* Let's write an addition line to the history file       */
                    write_addition_line(history, &current_board);
               
                    /* Get info on the next board in the inventory database */
                    current_board.handle++;
                    }
                else
                    {
                    /* We either are in the same crate but one of the         */
                    /* previously used slots is now vacant... or a whole      */
                    /* crate was removed                                      */
                    /* Let's write a deletion line to the history file        */
                    write_deletion_line(history, &previous_board);
               
                    /* Read next line in the previous configuration file */
                    read_previous_config(previous_config, &previous_board);
                    }
                }
            else
                {
                /* Lines are the same. No change            */
                /* Time to move on to the next crate/slot   */
                current_board.handle++;
                read_previous_config(previous_config, &previous_board);
                }
            }

            /*Now check if we went through the whole of the inventory database*/
            if ( current_board.handle < get_board_handle_count() )
                {
                /* There are still a few boards left.      */
                /* These ought to be new boards            */
                /* (i.e. not in the previous configuration */

                /* Check if we've written a header already */
                if (!history_header)
                    {
                    write_header(history, FALSE);
                    history_header = TRUE;
                    }

                /* Write the additional boards to the history file */
                while ( current_board.handle < get_board_handle_count() )
                    {                
                    board_inv_info(&current_board);
                    write_addition_line(history, &current_board);
                    current_board.handle++;
                    }
                }
            /* If we went through the whole of the inventory database, then  */
            /* check if we read the whole of the previous configuration file */
            else if (feof(previous_config) == 0)
                {
                /* There are still a few boards left in the old configuration */
                /* These must have been removed in the current configuration  */
               
                /* Check if we need to write a header */
                if (!history_header)
                    {
                    write_header(history, FALSE);
                    history_header = TRUE;
                    }

                /* Go through the rest of the old boards */
                /* and write them as deleted             */
                while (feof(previous_config) == 0)
                    {
                    write_deletion_line(history, &previous_board);
                    read_previous_config(previous_config, &previous_board);
                    }
                }     
       
            /* Check if a header was written to the history file.            */
            /* If it was, that means that there was a change in the tester   */
            /* config and we need to update the previous configuration file. */
            if (history_header)
                {
                /* Reopen the previous configuration file,    */
                /* this time for writing                      */
                fclose(previous_config);
                previous_config = ltxhome_fopen(previous_config_file, "w");
                if (previous_config)
                    {
                    fchmod(fileno(previous_config), 0666); //set global read/write permission
                    /* Write the version to the previous configuration file */
                    /* (that will allow us to know if the file format has changed */
                    fwrite(TESTER_HISTORY_REV, sizeof(TESTER_HISTORY_REV), 1,
                           previous_config);

                    checksum = 0;
                    current_board.handle = 0;                    
                    /* Now copy the current configuration over the previous */
                    while ( current_board.handle < get_board_handle_count() )
                        {
                        board_inv_info(&current_board);
                        write_previous_config_record(previous_config,
                                                     &current_board);
                        checksum ^= record_checksum(&current_board);
                        current_board.handle++;
                        }

                    /* Write file checksum at the end of the file */
                    fwrite(&checksum,sizeof(checksum), 1, previous_config);
                    pr (P_LOG, "Previous config. checksum = %x\n", checksum);
                    }
                else
                    {
                    /* We could not open the file for writing... */
                    /* Weird things can happen...                */
                    pr(P_LOG, "Could not update previous configuration file\n");
                    pr (P_LOG, "\n----- End Tester History File Maintenance --------\n\n");
                    return(FALSE);
                    }
                }
        }
    else
        {
        /* Previous configuration or history file does not exist.  */
        /* Let's create a new ones                                 */
        pr (P_LOG, "Previous config or tester_history does not exist. Creating...\n");

        /* Open previous configuration file for writing   */
        previous_config = ltxhome_fopen(previous_config_file, "w");
       
        if (previous_config)
            {
            fchmod(fileno(previous_config), 0666); //set global read/write permission
            /* Write the version to the previous configuration file */
            /* (that will allow us to know if the file format has changed */
            fwrite(TESTER_HISTORY_REV, sizeof(TESTER_HISTORY_REV), 1,
                   previous_config);
            
            /* Write a header to the history file */
            write_header(history, TRUE);           

            checksum = 0;
            current_board.handle = 0;

            /* Write the whole inventory database to the history file */
            while ( current_board.handle < get_board_handle_count() )
                {
                board_inv_info(&current_board);
                write_previous_config_record(previous_config, &current_board);
                checksum ^= record_checksum(&current_board);                
                write_addition_line(history, &current_board);
                current_board.handle++;                
                }

            /* Write file checksum at the end of the file */
            fwrite(&checksum, sizeof(checksum), 1, previous_config);            
            pr (P_LOG, "Previous config. checksum = %x\n", checksum);
            
            /* Set ".previous_config" file protection to no-access for */
            /* the rest of the world                                   */
            /* ltx_chmod(previous_config_file, S_IRUSR | S_IWUSR); */

            /* Set tester_history file protection to "read-only" for */
            /* the rest of the world                                 */
            /* ltx_chmod(history_file, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH ); */
            
            pr (P_LOG, "Created previous configuration file.\n");
            }  
        else
            {
            /* Oops... bad news... something went wrong during file creation */
            fclose(history);
            pr (P_LOG, "Unable to create previous configuration file.\n");
            pr (P_LOG, "\n----- End Tester History File Maintenance --------\n\n");
            return(FALSE);
            }
        }

    /* Almost done... Let's close the files... */
    fclose(previous_config);
    fclose(history);


    //get current time, to be used for compare previous time as well as dump new date
    current_time_seconds = time(NULL);
    struct tm ctm;
    localtime_r(&current_time_seconds, &ctm); //use reentrant version for multi-thread
    strftime(current_date, DATE_SIZE + 1, "%Y%m%d", &ctm); //include the termination null char

    /* Time to ensure a periodic full dump and tester_history file backup procedure */
    
    /* Check for the full_dump_date file */
    sprintf(dump_date_file, "%s/user_data/%s", tester_dir, DUMP_DATE_FILE);


    dump_date_record = ltxhome_fopen(dump_date_file, "r");
    
    /* It's there, so look for the date of the last full dump*/
    if (dump_date_record)
      {
      /* Scan in the date from the file */
       pr (P_LOG, "Attempting to scan for the date of the last inventory dump...\n");
       fscanf(dump_date_record, "%8s", filed_date);
       pr (P_LOG, "Last dump date: '%s'.\n", filed_date);
       /* LTXun22680 - back file based on both time AND size */
       /* cid 1306483 - Make sure that previous_time is clean to begin with */
       memset (&previous_time, 0, sizeof (struct tm));
       if (!strptime(filed_date, "%Y%m%d", &previous_time)) 
           {
           pr (P_LOG, "Error converting previous time '%s' using strptime. The file may be empty or "
               "has invalid data, set it as too old!.\n", filed_date);
           file_too_old = TRUE;
           }
       else
           {
           previous_time_seconds = mktime(&previous_time);
           if ((previous_time_seconds + MAX_HISTORY_FILE_TIME) < current_time_seconds)
               file_too_old = TRUE;
           }
      }
    else // open error: LTXun16935
      {
      char szError[1024];
      pr (P_LOG, "Could not open dump_date file ... (%s)\n", strerror_r(errno, szError, 1024));
      // Assume that it is time to redump the file
      file_too_old = TRUE;
      }

    /* We checked for the date, now close it! */
    if (dump_date_record)
        {
        fclose(dump_date_record);
        dump_date_record = NULL;
        }

    /* Check that the file size is not over the max */
    if ( !ltx_stat(history_file, &stat_buf)) 
        {
        if (stat_buf.st_size > MAX_HISTORY_FILE_SIZE)
            {
            file_too_large = TRUE;
            }
        }
    
    /* Check if 3 months have passed since we've done a full dump, or if there's no filed date*/
    if (file_too_large || file_too_old)
      {
      if (file_too_old)
          pr (P_LOG, "Over 90 days have passed since the full dump, or date was not filed.\n");
      else if (file_too_large)
          pr (P_LOG, "The tester_history file has exceeded the maximum allowed size.\n");

      pr (P_LOG, "Backing up and replacing tester_history file...\n");
        /* Backup the old tester_history file, and create a fresh one */
        dump_successful = backup_tester_history(history_file, previous_config_file, \
                                                dump_date_file, current_date);
        if (!dump_successful)
          fprintf(stderr, "Error backing up old tester history file: %s.   Continuing.\n", \
                  history_file);
      }
    else pr (P_LOG, "3 months have not yet passed. Exiting...\n");

    pr (P_LOG, "\n----- End Tester History File Maintenance --------\n\n");
    
    return(TRUE);
}


/*-h- BOOL backup_tester_history( TEXT, TEXT, TEXT, int)
 *
 * Returns: TRUE  if "tester_history" file re-created successfully   
 *          FALSE if "tester_history' file not re-created              
 *
 * Backs up old tester history file and creates new one w/ inventory dump
 *
 */
static BOOL backup_tester_history(char* history_file, char* previous_config_file, 
                           char* dump_date_file, char* current_date)
{

  TEXT backupPath[MAX_PNAME], temp[MAX_PNAME*2+3];
  WORD checksum;

  BOARD_INFO current_board;              /* structure containing the board's*/
                                         /* current configuration  */

  FILE *history;                         /* file descriptor for             */
                                         /* tester_history file             */

  FILE *dump_date_record;                /* file descriptor for hidden file    */
                                         /* containing the last full dump date */
  
  FILE *previous_config;                 /* file descriptor for previous config */



  /* Backup old history file */
  pr (P_LOG, "Moving 'tester_history' to 'tester_history.bak'...\n");
  sprintf(backupPath, "%s.bak", history_file);
  sprintf(temp, "mv %s %s", history_file, backupPath);

  int sys_result =  system(temp);

  if (sys_result)
    fprintf(stderr, "Error making backup tester history file: %s.  Continuing.\n", backupPath);

  /* Initialize the current_board */
  memset(&current_board, 0, sizeof(BOARD_INFO));
  
  /* Open a new tester history and previous config file for writing */
  history = ltxhome_fopen(history_file, "w");
  previous_config = ltxhome_fopen(previous_config_file, "w");
  
  if (history && previous_config)
      {
      fchmod(fileno(history), 0666); //set global read/write permission
      fchmod(fileno(previous_config), 0666); //set global read/write permission
      /* Write the version to the previous configuration file */
      /* (that will allow us to know if the file format has changed */
      fwrite(TESTER_HISTORY_REV, sizeof(TESTER_HISTORY_REV), 1,
             previous_config);
      
      /* Write a header to the history file */
      write_header(history, TRUE);           
      
      checksum = 0;
      current_board.handle = 0;

      pr (P_LOG, "Dump the inventory into the tester history file...\n");
      pr (P_LOG, "Number of 'boards' to log = %i\n", get_board_handle_count());
      /* Write the whole inventory database to the history file */
      while ( current_board.handle < get_board_handle_count() )
        {
          board_inv_info(&current_board);
          write_previous_config_record(previous_config, &current_board);
          checksum ^= record_checksum(&current_board);                
          write_addition_line(history, &current_board);
          current_board.handle++;                
        }
      
      /* Write file checksum at the end of the file */
      fwrite(&checksum, sizeof(checksum), 1, previous_config);            
      pr (P_LOG, "Previous config. checksum = %x\n", checksum);
      
      /* Set ".previous_config" file protection to no-access for */
      /* the rest of the world                                   */
      /* ltx_chmod(previous_config_file, S_IRUSR | S_IWUSR); */
      
      /* Set tester_history file protection to "read-only" for */
      /* the rest of the world                                 */
      /* ltx_chmod(history_file, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH ); */
      
      pr (P_LOG, "Created new previous configuration file.\n");

      /* Open hidden file */
      dump_date_record = ltxhome_fopen(dump_date_file, "w");

      if (!dump_date_record && (errno == EACCES)) 
          {
          if (chmod( dump_date_file, S_IRWXU |S_IRWXG |S_IRWXO))
              {
              pr(P_LOG, "Can't access file %s and can't change rights. Use 'chmod 777' to fix.\n",
                 dump_date_file);
              }
          else
              {
              pr(P_LOG, "Opened up access to file %s.\n",
                 dump_date_file);
              }
          }
      else
          {
          fchmod(fileno(dump_date_record), 0666); //set global read/write permission
          /* Update the date in the hidden file */
          fprintf(dump_date_record, "%s\n", current_date);
          pr (P_LOG, "Updated the date of the last full inventory dump.\n");
          }
    }  
  else
    {
      /* Something went wrong during file creation */
      fclose(history);
      pr (P_LOG, "Unable to create previous configuration file. Check file permissions!\n");
      return(FALSE);
    }

  pr (P_LOG, "Exiting '.full_dump_date' check.\n");
  
  /* All done... Let's close the files and get out of here! */
  fclose(previous_config);
  fclose(history);
  fclose(dump_date_record);  

  return(TRUE);  
}
