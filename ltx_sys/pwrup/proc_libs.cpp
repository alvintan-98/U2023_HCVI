//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_libs.cxx  --  
//
// this file defines some functions for power up process to use.
//////////////////////////////////////////////////////////////////////

//standard include
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <strings.h>

//ltx standard include
#include "include/bomb.h" //for bomb
#include "include/calendar.hxx" //for calendar class
#include "include/nic_subs.h"   //for dsp_hdr_text
#include "include/strlib.h"     //for cpy_str

//ltx common include
#include "include/tp.h"         //for PGMHDR
#include "include/blf.h"        //for BLF_HEADER
#include "include/tc_cmds.h"    //for TC commands
#include "include/tc_sts.h"
#include "include/global_opcodes.h"
#include "include/pwrup_types.h"
#include "include/rfp_fcttab.h"
#include "include/rfmp_fcttab.h"
#include "include/proc_pwrup_config.hxx"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h" //for byte swapping functionality
#include <sys/types.h>
#include <byteswap.h>


#include "include/tm_setup_cmds.ph"

//local include
#include "include/proc_libs.hxx"
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"    //for global arguments
/*-h- VOID panic (BOOL fatal, DSP_HDR *msg, TEXT *format, ...)
 *                                
 *      BOOL    fatal   - fatal error, utlinv should restart 
 *      DSP_HDR *msg    - print msg if not NULL
 *      TEXT    *format - print format string
 *      ...             - optional print arguments
 *
 *      Panic prints str to stderr.  If fatal, calls bomb (),
 *      otherwise, returns.
 */
VOID panic(BOOL fatal, DSP_HDR *msg, const char *format, ...)
    {
    TEXT    fmt[256] = "";
    TEXT    date[32] = "";
    TEXT    time[32] = "";
    va_list     fap;
    Calendar cur_time; 

    va_start (fap, format);
    
    sprintf (date, "%s, ", cur_time.get_string ( "%m/%d/%Y" ));
    sprintf (time, "%s ", cur_time.get_string ( "%H:%M:%S" ));

    cpy_str (fmt, 256, date, time, " - ", format, NULL);

    pr (P_OCS, "Tester Panic Message - Internal Error!\n");
    pr_v (P_OCS, format, fap);

    pr (P_MSG, "\n******  Tester Panic Message - Internal Error!\n");
    pr_v (P_MSG, fmt, fap);
    pr (P_MSG, "******  see utlinv_init.log and utlinv_main.log for more details\n\n");

    pr_v (P_LOG, fmt, fap);

    va_end (fap);
    
    if (msg)
        bad_cmd (msg, NULL);

    if (fatal)
        bomb ();
 }


/*-h- VOID bad_cmd (DSP_HDR *cmd, TEXT *format, ... )
 *                                
 *      DSP_HDR *cmd        - erroneous command
 *      TEXT    *format     - print format string
 *      ...                 - optional arguments
 *
 *      Bad_cmd dumps out the command header and the message if format is
 *      not NULL.   The program continues. 
 */
VOID bad_cmd (DSP_HDR *cmd, TEXT *format, ...)
    {
    va_list     fap;

    if (!cmd)
        {
        printf("Error: bad_cmd called with NULL cmd!\n");
        return;
        }

    if (format != NULL)
        {
        va_start (fap, format);
        pr_v(P_LOG, format, fap);
        va_end (fap);
        }

    pr(P_LOG, "  %s\n", dsp_hdr_text (cmd));
    }

/*-h- BOOL PowerPC_TM (WORD tmid)
 * 
 *    returns YES if 'tmid' belongs to SMS, PPS, RFP, RFMP or RF3G
 *
 */ 
BOOL PowerPC_TM (WORD tmid)
{
  switch (tmid)
  {
    case TM_PPS:    case TM_RFP:    case TM_RFMP:   case TM_RF3G:
    case TM_SMS_1:  case TM_SMS_2:  case TM_SMS_3:  case TM_SMS_4:
    case TM_SMS_5:  case TM_SMS_6:  case TM_SMS_7:  case TM_SMS_8:
    case TM_SMS_9:  case TM_SMS_10: case TM_SMS_11: case TM_SMS_12:
    case TM_SMS_13: case TM_SMS_14: case TM_SMS_15: case TM_SMS_16:
    case TM_SMS:

      return YES;

    default:

      return NO;
  }
}

/*-h- BOOL proc_load_file (WORD tmid, WORD cmd, TEXT *file_name, LWORD *status)
 * 
 *      TEXT    file_name[]     - file to load 
 * 
 *      Note:
 *          1) if file_name is a pathname, it is loaded as is
 *          2) if file_name is a leaf, it is loaded from (in order):
 *                  1) tester_dir/file_name
 *                  2) LTX_SYS/file_name
 *          3) if show_warnings is YES, compares the file about to be loaded
 *             with default_pname and prints a warning if the two are
 *             different
 */ 
BOOL proc_load_file (WORD tmid, WORD cmd, TEXT *pname, LWORD *status)
    { 
    LCOUNT clen = 0; 
    BOOL   cmd_sent = NO;
    BYTE   *data_ptr = 0;
    FILE   *fl = 0;
    LCOUNT len = 0;
    LCOUNT read_len = 0;
    LCOUNT fileSize = 0;
    BOOL   error = NO;
    BLF_HEADER blf_hdr;
    
    struct _filePartition_ /* file description. 'file' always has file info (not a partition) */
        {
        struct _filePartition_ *next; /* pointer to next file partition descriptor */
        LCOUNT start;                 /* start position of partition */
        LCOUNT size;                  /* size of partition */
        LWORD  startAddress;          /* startAddress/signature of partition */
        } file, *pFile, *pFile2;

    if (pname) //check the file to see if we can open it, it should be full path
        {
        fl = fopen (pname, "r");
        if (!fl) pr (P_LTX_ALL, "Couldn't open file: %s\n", pname);
        }
    else
        {
        pr (P_LTX_ALL, "Error: No file name specified to load!\n");
        }

    if (!fl || !pname) 
        {
        if (status)
            *status = TC_FILE_NOT_OPEN; //can't open file
        return (NO);
        }

    if (debug_g || show_pnames)
        {
        pr (P_DBG, " ... Sending file: %s\n", pname);
        }
                                    
    /* retrieve file size */
    fseek (fl, 0, SEEK_END);
    fileSize = ftell (fl);
    fseek (fl, 0, SEEK_SET);

    /* initialize file information (default) */
    file.next         = NULL; /* no other partitions (only one) */
    file.start        = 0;
    file.size         = fileSize;
    file.startAddress = 0;

    //check if it is vti file. If so, the length is phdr.real_vti_size
    if (strcmp (&pname[strlen(pname)-4], ".vti") == 0)
        {
        PGMHDR phdr;

        fread (&phdr, PGM_HDR_SIZE, 1, fl);

        if((phdr.signature == VTI_SIGNATURE) && (phdr.vti_version == VTI_VERSION))
            {
            file.size = phdr.real_vti_size;
            }
        }

    /* check if it is a 'blf' file for PowerPC TMs. If so, check if multiple drivers are present */
    if (!using_sim && PowerPC_TM (tmid))
        {
        //read each header to figure out the partition of the file
        LCOUNT filePosition = 0;
        LCOUNT partitionSize = 0;
        LCOUNT partition = 0;

        pFile        = &file;

        do
            {
            /* read partition header */
            fseek (fl, filePosition, SEEK_SET);
            fread (&blf_hdr, sizeof (BLF_HEADER), 1, fl);

	    // Swap the bytes if we're little endian
	    SWAP_4_BYTES( blf_hdr.fileLength );
	    SWAP_4_BYTES( blf_hdr.startAddress );

            //note: partitionSize is both the BLF_HEADER and the actual driver file
            partitionSize = blf_hdr.fileLength + sizeof (BLF_HEADER);
  
            /* verify header */
            if ((filePosition + partitionSize) > fileSize)
                {
                error = YES;
                pr (P_LTX_ALL, " ... Corrupted BLF file: %s\n", pname);
                }
            else
                {
                if (partition > 0) //from second on
                    {
                    pFile->next = (struct _filePartition_ *) malloc (sizeof (struct _filePartition_));

                    if (pFile->next != NULL)
                        {
                        pFile = pFile->next;
                        pFile->next = NULL;
                        }
                    else
                        {
                        error = YES;
                        pr (P_LTX_ALL, " ... out of memory processing BLF file: %s\n", pname);
                        }
                    }
    
                if (!error)
                    {
                    pFile->size         = partitionSize;
                    pFile->start        = filePosition;
                    pFile->startAddress = blf_hdr.startAddress;
                    filePosition       += partitionSize; //pass over this partition
                    partition++;
                    }
                }
            } while ((!error) && (filePosition < fileSize));

        if (debug_g) pr (P_DBG, " ... BLF file with %d partition%s.\n", partition, partition > 1 ? "s":"");
        }

    //finished reading headers
    //if this file has only one partition, we need to setup it's start address too
    else if (!using_sim)  //i.e. it has only one partition
        {
        fseek(fl, 0, SEEK_SET); //goto the beginning
        fread (&blf_hdr, sizeof (BLF_HEADER), 1, fl); //read the header

	// Swap the bytes if we're little endian
	SWAP_4_BYTES( blf_hdr.fileLength );
	SWAP_4_BYTES( blf_hdr.startAddress );

        //set values
        file.startAddress = blf_hdr.startAddress; //it's size is already set up correctly
        }


    pFile = &file;

    LCOUNT partition_no = 0;
    while ((pFile != NULL) && (!error))
        {
        partition_no++;

        //we don't need to read the header, so go directly to the beef
        fseek (fl, pFile->start + sizeof(BLF_HEADER), SEEK_SET);
        clen = pFile->size - sizeof(BLF_HEADER); //size of beef in this partition

        if (debug_g) pr (P_DBG, " ... Partition %d: code size: %d, start address / signature = %08X\n", partition_no,
                       clen, pFile->startAddress);

        //deal with one partition, read the data and send
        if (data_ptr)
            free(data_ptr);
        data_ptr = (BYTE *)malloc(clen);
        //note that the first two data block(2 unsigned long) in data_ptr
        //is the BLF_HEADER
        fread(data_ptr, clen, 1, fl);

        //now 'data_ptr' is the real data without the header and clen is the length of the real data
        //depends on cmd, do the job
        switch (cmd)
            {
            case TC_LOAD_TM: //load TM driver - see tc/tm_setup_cmds.c
                error = !proc_ld_tm_drvr(tmid, clen, pFile->startAddress, data_ptr, status);
                break;
            case TC_LOAD_MS_CALS: //load MS cals
                break;
            case TC_LOAD_TP: //load .vti command, need to revisit later
                break;
            case TC_RECV_TM_FILE: //???
                break;
            default:
                break;
            }

        if (error) //break on error
            break;
                
        /* don't need to wait for the last driver to start (wait somewhere else)... */
        if (pFile->next != NULL)
            {
            WORD ap[] = {2, TM_EOAP};
            WORD ok = 1;
            WORD ct;
  
            if (debug_g) pr (P_DBG, "     . waiting for driver %d to be ready...\n", partition_no);
            if(need_swap(tmid))
                {
                /* all data have the same type */
                for (ct=0; ct<sizeof(ap)/sizeof(WORD); ct++)
                    ap[ct] = SWAPS(ap[ct]);
                }
            
            /* send an empty AP to sync with TM running and idle */
            ok = proc_tm_apk (tmid, ap, status);
    
            if (!ok)
                {
                pr (P_LTX_ALL, "     . error downloading driver %d, signature %X!\n",
                    partition_no, pFile->startAddress);
                }
            else if (debug_g) pr (P_DBG, "     .. ok!\n");
          }

        pFile = pFile->next;
        }

    /* free memory */
    pFile = file.next;

    while (pFile != NULL)
        {
        pFile2 = pFile;
        pFile  = pFile->next;
        free (pFile2);
        }

    if (data_ptr)
        free(data_ptr);
        // specific init code for RFP/RFMP
    if (tmid == TM_RFP || tmid == TM_RFMP)
    {
        WORD apk[4];
        WORD ct;

        apk[0] = 4; //length
        apk[1] = (tmid == TM_RFP ? RFP_INIT_DRIVER : RFMP_INIT_DRIVER);
        apk[2] = 0x0000;
        apk[3] = TM_EOAP;
      
        for (short i = 0 ; i < user_conf_dev_tbl.cnt ; i++)
            switch (user_conf_dev_tbl.tbl[i].tag)
            {
            case DEVTAG_RF_GEN_1:  apk[2] |= 0x0001;                             break;
            case DEVTAG_RF_GEN_2:  apk[2] |= 0x0002;                             break;
            case DEVTAG_RF_GEN_3:  apk[2] |= (tmid == TM_RFP ? 0x0000 : 0x0004); break;
            case DEVTAG_RF_GEN_4:  apk[2] |= (tmid == TM_RFP ? 0x0000 : 0x0008); break;
            case DEVTAG_AUX_GEN:   apk[2] |= (tmid == TM_RFP ? 0x0004 : 0x0000); break;
            case DEVTAG_LOCAL_OSC: apk[2] |= (tmid == TM_RFP ? 0x0008 : 0x0010); break;
            case DEVTAG_CLK_GEN_1: apk[2] |= 0x0100;                             break;
            case DEVTAG_CLK_GEN_2: apk[2] |= 0x0200;                             break;
            }

        if(need_swap(tmid))
            {
            /* all data have the same type */
            for (ct=0; ct<sizeof(apk)/sizeof(WORD); ct++)
                apk[ct] = SWAPS(apk[ct]);
            }
        proc_tm_apk( tmid, apk, status);
    }

    if (debug_g) pr (P_DBG, " ... closing file\n");
    fclose (fl);

    if (debug_g) pr (P_DBG, " ... returning %s\n", error ? "NO" : "YES");
    return !error;
    }



//
// Local Variables:
// c-file-style: "ltx"
// End:
//

