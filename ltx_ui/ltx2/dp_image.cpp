/* 
 * DP_IMAGE.C - File image manager for digital pattern compiler
 *
 *          Copyright 1988 - 1991, LTX Corporation
 * 
 *  Revision History:                       
 *
 *  96-06-27    rfw     SPR-8897 - Added sts parameter to fill_tc_globals
 *                      so that function will compile properly.
 *  96-03-14    Ken     SPR 5584 - Fix rpt counts of < 2
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  03-17-95    Ken     Added NPR and LOCAL capability to make_image
 *  01-24-95    Ken     Fixed make image label file to print cpa/dpa stats in file
 *  10-25-94    Ken     Vms20 ucode was getting clobbered by mk_image
 *  10-21-94    Ken     Fixed mk_image & I/O blocks problem
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  08-16-94    Ken     Fixed Sun var_args & icorrect use of errno.
 *  02-15-94    Leo     Removed include of patrn.h
 *  02-14-94    alski   Added some love from Cupid and fixed some casting
 *                      problems.
 *  02-04-94    alski   Changed the calls to delete_file() to ltx_unlink(). Made
                        use of the new style of check().
 *  01-27-94    Leo     Removed unused get_pat_buff
#include <util/ltx_trans_path.h>
 *  01-27-94    judd    Removed unnecessary #includes.
 *  12-02-93    Ken     Corrected problem where images created inline i.e.
 *                          mk_image pat1 pat2 pat3 would not work, but those
 *                          created with the -af switch would.
 *  10-15-93    Ken     More muxed head bugs!
 *  10-09-93    Ken     Fixed VMS8 image loading on muxed heads
 *  10-07-93    Ken     Fixed mc = <value> for head 2  [offset by 32768 ]
 *  08-04-93    Ken     Fixed problem patching wcm addresses when there was no WCM.
 *                      Fixed problem detecting absence of CPM and/or DPM
 *  07-30-93    Ken     Fixed calculation of ssd pattern block sizes... no longer
 *                          based on the differences of offsets
 *  06-19-93    Ken     Added SSDP to images
 *  06-17-93    alb     resolve_expression: support ER_BXOR operator
 *  05-19-93    Ken     Fixed problem finding pattern buffer, and VMS rec block sizes
 *  05-17-93    Ken     Fixed CPM record size
 *  04-28-93    Ken     Modified mk_image & dp_image to work with pattern object
 *                          and to more closely resemble object files in structure.
 *  10-09-92    Ken     Fixed problem with current ans offset being non-zero [SPR3102]
 *  09-25-92    Ken     Added checks to insure that cpm adrs are < 64K
 *  03-26-92    Ken     Fixed problems with mk_image dpm adr vs label flags
 *  03-17-92    Ken     Fixed problems with dp_image
 *  01-28-92    Ken     Fixed problem with stream_$inquire
 *  11-07-91	judd	ANSI Task Force
 *  10-31-91   Wendy    Added include/heap.h
 *  10-08-91    Ken     Added -mux support to make & dump image
 *  04-24-91    Ken     Added -lf to create label file, Added VMS Input blocks to labels
 *  04-24-91    Ken     Added label printing to mk_image
 *  04-23-91    JHP     Fixed C++ warnings
 *  12-11-90    EYM     Converted into C++    
 *  09-05-90    Ken     Fixed bug in mk_image 512K boundary check
 *  08-09-90    Ken     Added VMS8 ucode
 *  05-24-90    NDG     check for existance of dspinfile or dspoutfile in create_image()
 *  06-13-90    Ken     Fixed minor bug in Warning about mk_image
 *  05-24-90    Ken     Add support DPA Load A or B only
 *  05-07-90    Ken     Add -af and -at extensions
 *  04-09-90    Ken     Uncomment the spg stuff
 *  03-19-90    Ken     Comment out the spg stuff so a recompile isn't required.
 *  03-07-90    Ken     Added SPG ucode to image creation and dumping.
 *  02/06/90    Ken     Changes to fix the 96 pin problem
 *  01/25/90    Ken     Make image now prints the 1st and last adr used in the image
 *  01/18/90    Ken     Modified the creation of the WCM file to include the address
 *  11/16/89    Ken     Created file by splitting dp_mseg.c into mapped segment [dp_mseg]
 *                          and image file [dp_image] sections.  Reactivated and
 *                          substantially modified the image create.
 */
#define CHECK_LW_STS   if(!sts.ok()) return(0)
#define CHECK_STS   if(!sts.ok()) return

#include "include/cmanag.h"
#include <stdarg.h>

//#include <apollo/pgm.h>
//#include <apollo/pfm.h>
//#include <apollo/ms.h>

//#include "include/streams.h"
//#include <apollo/type_uids.h>
#include <string.h>
#include <malloc.h>
#include <errno.h>

#include "include/ltx2_error.h"
#include "include/dp_pattern.h"
#include "include/dseg.h"
#include "include/dp_chan_registers.h"
#include "include/cpm_vector.hxx" 
#include "include/dpm_vector.hxx" 
#include "include/object_file.hxx"

#include "include/dsp_image.h"
#include "include/dlog_file.h"
#include "include/dp_image.h"
#include "include/heap.h"
#include "include/edsubs.h"
#include "include/dp_debug.h"
#include "include/panic.h"
#include "include/files.h"
#include "include/strlib.h"
#include "include/rotate.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/f_strm.hxx"
#include "include/ltx2_debug.h"
#include "include/prog_info.hxx" 
#include "include/psym_dsp.hxx" 
#include "include/io_blk_entry.hxx"
#include "include/spg.hxx"
#include "include/align.hxx"
#include "include/vms20.hxx"

/*-h- VOID PAT_BUFF::write_vms_mcode_image(OBJ_REC_TYPE rec_type, WORD *vms_adrs[NO_DSP_PINS], STRM &obj, STS &sts)
 *                                                                                       |
 *   OBJ_REC_TYPE   rec_type   - type of the record to be written out
 *   WORD          *vms_adrs[] - array of pointers to words.  The array is indexed
 *                                    by the vms pin # -1 and the pointer selected is
 *                                    for an array indexed by block #
 *   WORD          *pin_list   - pin list of device pins.  First word [0] 
 *                                    is the count of valid pins
 *   STRM           &obj       - image file to write into                                  |
 *   STS            &sts       - returned status
 *
 *   Writes vms microcode record into the image file.                                    |
 *=======================================================================================*/
VOID PAT_BUFF::write_vms_mcode_image(OBJ_REC_TYPE rec_type, WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS], 
                                     WORD mux_in_off, STRM &obj, STS &sts)
    {
    MCODE_HDR      mcode_hdr;
    PAT_STMT      *stmt;
    UCODE_TYP      ucode_type;
    LWORD          len = 0;                                      
    COUNT          entry_size;  //size of mcode entry to write
    VMS20_UCODE    *vms20_u;
    VMS8_UCODE     *vms8_u;
    WORD            addr, raw_addr;
    CPM_VECTOR      *cv;
    WORD            save_data;
    WORD            iblk_idx;

    mcode_hdr.num_cpm_vect = pm_header.cpm_required;
    switch (rec_type)               //set up data for the record
        {
        case VMS20_MCODE_TYPE_REC:
            entry_size = sizeof(VMS20_UCODE_ENTRY);
            ucode_type = VMS20_UCODE_TYP;
            break;

        case VMS8_MCODE_TYPE_REC:
            entry_size = sizeof(VMS8_UCODE_ENTRY);
            ucode_type = VMS8_UCODE_TYP;
            break;

        default :
            sts.error(BAD_TYPE, "Wrong dsp code type in write_dsp_mcode_image");
            break;
        }
    if (!(mcode_hdr.num_chans = pin_list[0])) 
        return;
                                    
    //the length of the record
    len = sizeof(MCODE_HDR) + mcode_hdr.num_chans *
            ( sizeof(WORD) + mcode_hdr.num_cpm_vect * entry_size);
    
    write_rec_hdr(rec_type, len, obj, sts);  //write the record header
    CHECK_STS;

    obj.write_data(&mcode_hdr, sizeof(MCODE_HDR), sts);    //write the microcode header
    CHECK_STS;

    obj.write_data (&pin_list[1], mcode_hdr.num_chans * sizeof(WORD), sts); //write channels
    CHECK_STS;

    for (INT i = 1; i <= mcode_hdr.num_chans; i++)    //loop through each channel 
        {
        INT         pin = pin_list[i];  
        WORD        *vmsx_adrs = vms_adrs[pin - 1];
        vmsx_adrs[0] = 0;

        for(stmt = slist.iterate() ; stmt; stmt = slist.next()) //vectors loop
            {
#ifdef DONT_WRITE_ERRORS
            if (stmt->error())
                continue;   
#endif
            if(stmt->stype() == CPM_VECTOR_STMT)
                {
                cv = (CPM_VECTOR *)stmt->pdata;
                switch (rec_type)               //set up data for the record
                    {
                    case VMS20_MCODE_TYPE_REC:
                        vms20_u = cv->vms20_ucode(pin);
                        iblk_idx = vms20_u->input_adr();
                        save_data = vms20_u->get_cpm_data_word();
                        if ((addr = vmsx_adrs[iblk_idx]))
                            vms20_u->input_adr(addr);
                        vms20_u->write(obj, sts);   
                        vms20_u->input_adr(save_data);
                        CHECK_STS;
                        break;
                    case VMS8_MCODE_TYPE_REC:
                        vms8_u = cv->vms8_ucode(pin);
                        raw_addr = vms8_u->meas_word();
                        if (raw_addr & 0x8000)
                            vms8_u->meas_adr((raw_addr & 0x7FFF) + mux_in_off);  // User defined value
                        else
                            {
                            addr = vmsx_adrs[raw_addr];
                            vms8_u->meas_adr(addr);
                            }
                        vms8_u->write(obj, sts);
                        vms8_u->meas_adr(raw_addr);     // Replace the offset
                        CHECK_STS;
                        break;
                    default:
                        break;
                    }
                }  
            } 
        }
    return;
    }       

/*-h-   VOID PAT_INFO::write_vms_blk_image (OBJ_REC_TYPE type, WORD *pin_list, 
 *                                    WORD *vms_adrs[NO_DSP_PINS], BLK_ENTRY_TBL &btbl, 
 *                         WORD *iadrs, WORD *oadrs, WORD mux_off,STRM &strm, STS &sts) 
 * 
 *      OBJ_REC_TYPE    type        - type of object record to write  
 *                                    (VMS20_IBLK_TBL_TYPE_REC...) 
 *      WORD            *pin_list   - pin list of device pins.  First word [0] 
 *                                    is the count of valid pins
 *      WORD            *vms_adrs[] - array of pointers to words.  The array is indexed
 *                                    by the vms pin # -1 and the pointer selected is
 *                                    for an array indexed by block #
 *      BLK_ENTRY_TBL   &btbl       - table indexed by block number that  
 *                                    describes the block  
 *      WORD            *oadrs      - array of starting adrs indexed by (pin# -1)
 *                                    contains the starting adrs on entry, and the last
 *                                    used location + 1 on exit. OUTPUT_BLOCKS
 *      WORD            *iadrs      - array of starting adrs indexed by (pin# -1)
 *                                    contains the starting adrs on entry, and the last
 *                                    used location + 1 on exit. INPUT_BLOCKS
 *      WORD            mux_in_off  - offset of input block adrs due to muxed heads.  0 for unmuxed or head 1
 *      WORD            mux_out_off - offset of output block adrs due to muxed heads.  0 for unmuxed or head 1
 *      STRM            &strm       - strm to write to
 *      STS             &sts        - returned status 
 * 
 *      writes input or output blocks for a pattern to the specified 
 *      strm. The lists of used blocks (in bul) must correspond to the block 
 *      table (ie. both must be vms8, vms20) 
 * 
 *      These routine works for vms input blocks 
 *      The routine write_vms_mblk_image() must be used for vms measure blocks.
 *  
 *      Theoretically, the number of blocks per channel and the total amount 
 *      of data in the record could be calculated from the corresponding 
 *      information in the pattern header (number_vms8/20_input_blocks and 
 *      vms8/20_input_size fields).  This is difficult, however, because the  
 *      size in the header is the allocated size in the dp, not the size of 
 *      the data in the object file.  It is also calculated differently for 
 *      spg (output blocks) and vms (input blocks).  If recalculating this data 
 *      here becomes time consuming, this code could be changed to use the 
 *      information in the header. 
 *
 *      All block info is written in the following fashion 
 * 
 *          REC_HEADER              (type of record and length)
 *          WORD                    (number of channels)
 *          for each channel 
 *              LWORD               (number of blocks for this channel) 
 *              for each block 
 *                  USE_OBJ_ENTRY   (block number and use count)
 *                  block contents  (block specific)
 *          
 *  NOTE: This is the same basic structure as used in the pattern object files.        
 */ 
 
VOID PAT_BUFF::write_vms_blk_image (OBJ_REC_TYPE type, WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS],
         BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *oadrs, WORD mux_out_off, WORD mux_in_off, STRM &strm, STS &sts) 
    { 
    LCOUNT      len = 0; 
    INT         i; 
    BLK_USE     *b; 
    LWORD       blk_cnt[MAX_BLOCK_CHANS+1];
    WORD        num_chans = pin_list[0]; 
    OUTPUT_BLOCK *obk;
    INPUT_BLOCK  *ibk;
    BLK_USE_LL *bul;
    INT         onum;
    WORD        onum_save;
    WORD        ibk_size;
    PSYM        *into_obk;

    if (type == VMS8_IBLK_TBL_TYPE_REC)
        bul = iblks8;
    else if (   type == VMS20_IBLK_TBL_TYPE_REC)
        bul = iblks20;

  //initialize the number of blocks per channel to zero 
    for (i = 1; i <= num_chans; i++) 
        blk_cnt[i] = 0;
 
  //calculate the size of the data to be written
    for (i = 1; i <= num_chans; i++) 
        { 
        BLK_USE_LL  &bl = bul[pin_list[i]];
        for (b = bl.iterate(); b; b = bl.next())  
            { 
            if( b->use_cnt())
                {
                LCOUNT  size = btbl[b->block()]->obj_size();         
                if (size) 
                    { 
                    blk_cnt[i]++;
                    len += size; 
                    len += sizeof(WORD);            /* address */
                    }
                }
            }
        } 

  //if there's no data to be written, nothing to do 
    if (!len) 
        return; 
 
  //increment the length by the number of channels and the count of blocks 
  //per channel 
    len += (sizeof (WORD) + (num_chans * sizeof (LWORD))); 
 
  //write out the record header 
    write_rec_hdr (type, len, strm, sts); 
    if (!sts.ok()) return; 
 
  //write the number of channels 
    strm.write (num_chans, sts); 
    if (!sts.ok()) return; 
 
    for (i = 1; i <= num_chans; i++)    //loop through each channel 
        { 
        WORD_LIST   oblk_nums;          //used to keep track of the oblks seen
        INT         pin = pin_list[i];  
        BLK_USE_LL  &bl = bul[pin];     //get the block use list for this channel 
        WORD        *vmsx_adrs = vms_adrs[pin - 1];
 
        strm.write (blk_cnt[i], sts);   //write out the number of blocks in this channel 
        if (!sts.ok()) return;

        for (b = bl.iterate(); b; b = bl.next())  //for each block used in this channel 
            { 
            if( b->use_cnt())
                {
                //get the dsp symbol associated with this input block
                PSYM_DSP *psym_dsp = btbl[b->block()]->psym_dsp(); 
    
                //if there is an input block associated with this dsp function 
                if ((ibk = psym_dsp->input_block())) 
                    { 
                    onum_save = (WORD)(ibk->output_start());
                    //get the corresponding output block number [if there is one!]
                    if ((onum = psym_dsp->output_blk_no()))
                        {
                        //If we have an output block # then we have either an output block ptr
                        while ((into_obk = (PSYM *)(psym_dsp->output_ptr())))
                            {
                            psym_dsp = (PSYM_DSP *)into_obk->val;
                            }
                        //We eventually have to end up with an actual output block
                        while (!(obk = psym_dsp->output_block()))
                            {
                            //Or a ptr to a symbol as a result of an 'into' phrase
                            if (!(into_obk = (PSYM *)(psym_dsp->output_ptr())))
                                {
                                sts.error (BAD_VCTR_FMT, "VMS output block is undefined");                    
                                return;
                                }
                            psym_dsp = (PSYM_DSP *)into_obk->val;
                            }   
                        //if we haven't already seen this output block 
                        if (oblk_nums.find_elem (onum) == -1) 
                            { 
                            // Set the xaddr and incr the adr for next time;
                            obk->xaddr(oadrs[pin - 1] + mux_out_off);
                            oadrs[pin - 1] += (WORD)(obk->oblk_size());
        
                            //add this output block to the list of those already written 
                            oblk_nums.append (onum);
                            }
                        ibk->output_start(obk->xaddr());
                        }
                    else
                        ibk->output_start(0);
                   
                  // Calculate the address this input block will go to, now, because I think
                  //    we'll be writing this before the block
                    ibk_size = (WORD)(ibk->iblk_tot_size() / sizeof(LWORD)); // size in # adrs
                    vmsx_adrs[b->block()] = iadrs [pin - 1] + mux_in_off;
                    iadrs[pin - 1] += ibk_size;
    
                  //Write out the address for this block
                    strm.write (vmsx_adrs[b->block()], sts);
                    if (!sts.ok()) return;
        
                  //write out the data for this block 
                    btbl[b->block()]->write_obj (b, strm, sts);  
                    if (!sts.ok()) return;
                    ibk->output_start(onum_save);   // Put it back!
                    }
                }
            } 
        } 
    }

/*-h-   VOID PAT_INFO::write_vms_mblk_image (OBJ_REC_TYPE type, WORD *pin_list, 
 *                                    WORD *vms_adrs[NO_DSP_PINS], BLK_ENTRY_TBL &btbl, 
 *                                    WORD *iadrs, WORD *ibadrs[NO_DSP_PINS], STRM &strm, STS &sts) 
 * 
 *      OBJ_REC_TYPE    type        - type of object record to write  
 *                                    (VMS20_IBLK_TBL_TYPE_REC...) 
 *      WORD            *pin_list   - pin list of device pins.  First word [0] 
 *                                    is the count of valid pins
 *      WORD            *vms_adrs[] - array of pointers to words.  The array is indexed
 *                                    by the vms pin # -1 and the pointer selected is
 *                                    for an array indexed by block #
 *      BLK_ENTRY_TBL   &btbl       - table indexed by block number that  
 *                                    describes the block  
 *      WORD            *iadrs      - array of starting adrs indexed by (pin# -1)
 *                                    contains the starting adrs on entry, and the last
 *                                    used location + 1 on exit. MEASURE_BLOCKS
 *      WORD            *ibadrs     - array of ptrs to starting adrs indexed by (pin# -1)
 *                                    contains the starting adrs of the input blocks
 *                                    on entry indexed by block #.     
 *      WORD            mux_in_off  - offset of input block adrs due to muxed heads.  0 for unmuxed or head 1
 *      WORD            mux_meas_off - offset of output block adrs due to muxed heads.  0 for unmuxed or head 1
 *      STRM            &strm       - strm to write to
 *      STS             &sts        - returned status 
 * 
 *      writes vms8 measure blocks for a pattern to the specified strm.
 * 
 *      Theoretically, the number of blocks per channel and the total amount 
 *      of data in the record could be calculated from the corresponding 
 *      information in the pattern header (number_vms8/20_input_blocks and 
 *      vms8/20_input_size fields).  This is difficult, however, because the  
 *      size in the header is the allocated size in the dp, not the size of 
 *      the data in the object file.  It is also calculated differently for 
 *      spg (output blocks) and vms (input blocks).  If recalculating this data 
 *      here becomes time consuming, this code could be changed to use the 
 *      information in the header. 
 *
 *      All block info is written in the following fashion 
 * 
 *          REC_HEADER              (type of record and length)
 *          WORD                    (number of channels)
 *          for each channel 
 *              LWORD               (number of blocks for this channel) 
 *              for each block 
 *                  USE_OBJ_ENTRY   (block number and use count)
 *                  block contents  (block specific)
 *          
 */ 
 
VOID PAT_BUFF::write_vms_mblk_image (OBJ_REC_TYPE , WORD *pin_list, WORD *vms_adrs[NO_DSP_PINS],
       BLK_ENTRY_TBL &btbl, WORD *iadrs, WORD *ibadrs[NO_DSP_PINS], WORD mux_meas_off, WORD , STRM &strm, STS &sts) 
    { 
    LCOUNT      len = 0; 
    INT         i; 
    BLK_USE     *b; 
    WORD        num_chans = pin_list[0]; 
    VMS8_MBLOCK  *mbk;
    LCOUNT      num_blks;
    WORD        inum_save;

    len = sizeof(WORD) + (num_chans * sizeof(LWORD));

    for(i = 1; i <= num_chans; i++)
        {
        num_blks = pm_header.number_vms8_meas_blocks[pm_header.vms8_pins[i] - 1];

        len += (num_blks * sizeof(VMS8_MBLOCK_ENTRY));
        len += (num_blks * sizeof(WORD));               /* Address */
        len += (num_blks * sizeof(USE_OBJ_ENTRY));
        }

    write_rec_hdr( ( VMS8_MSR_BLK_TYPE_REC), len, strm, sts);
    if (!sts.ok()) return; 
 
  //write the number of channels 
    strm.write (num_chans, sts); 
    if (!sts.ok()) return; 
 
    for (i = 1; i <= num_chans; i++)    //loop through each channel 
        { 
        WORD_LIST   mblk_nums;          //used to keep track of the oblks seen
        INT         pin = pin_list[i];  
        BLK_USE_LL  &bl = mblks8[pin];     //get the block use list for this channel 
        WORD        *vmsx_adrs = vms_adrs[pin - 1];  // Set to meas block adrs
        WORD        *in_adrs = ibadrs[pin - 1];  //Contains input block addresses

        num_blks = pm_header.number_vms8_meas_blocks[pin - 1];

        strm.write (num_blks, sts);   //write out the number of blocks in this channel 
        if (!sts.ok()) return;

        for (b = bl.iterate(); b; b = bl.next())  //for each block used in this channel 
            { 
            if(b->use_cnt())
                {
              //get the dsp symbol associated with this measure block
                PSYM_DSP *psym_dsp = btbl[b->block()]->psym_dsp(); 
    
              //if there is an measure block associated with this dsp function 
                if ((mbk = psym_dsp->meas_block())) 
                    { 
                    inum_save = mbk->input_adr(); // Save the input block #
                  //if we haven't already seen this measure block 
                    if (mblk_nums.find_elem (inum_save) == -1) 
                        { 
                      // Set the addr and incr the adr for next time;
                        vmsx_adrs[psym_dsp->meas_blk_no()] = iadrs[pin - 1] + mux_meas_off;
                        iadrs[pin - 1] += 1;
                      //add this measure block to the list of those already written 
                        mblk_nums.append (inum_save);
                        }
                    mbk->input_adr(in_adrs[inum_save]); // Put in the adr of the input blk
    
                  //Write out the address for this block
                    strm.write ((WORD)(vmsx_adrs[psym_dsp->meas_blk_no()] + mux_meas_off), sts);
                    if (!sts.ok()) return;
        
                  //write the block number and use count
                    b->write_use_obj_entry (strm, sts);
                    if (!sts.ok()) return;
     
                  //write out the measure block itself
                    mbk->write (strm, sts); 
                    if (!sts.ok()) return;
                    mbk->input_adr(inum_save);  // Put it back to #
                    }
                } 
            } 
        } 
    }

/*-h- VOID lbl_print ( BOOL pr_scrn, BOOL lbl, STRM &file, const char *info, ... ) ============#
 *                                                                                       |
 *  BOOL    pr_scrn- flag to indicate whether to write to the screen                     |
 *  BOOL    lbl    - flag to indicate whether to write to the stream                     |
 *  TEXT    *info  - What to print                                                       |
 *  STRM    file   - file to print to in addition to editor                              |
 *                                                                                       |
 *  Prints the formatted text string to the editor, then if lbl is true prints the same  |
 *      information to the stream 'file'                                                 |
 *                                                                                       |
 *=======================================================================================*/
VOID lbl_print(BOOL pr_scrn, BOOL lbl, STRM &file, const char *info, ... )
    {               
    TEXT output_str[MAX_LINE_SIZE];
    va_list arg_p;

    va_start(arg_p, info);
    vsprintf (output_str, info, arg_p);
    va_end(arg_p);      
    if (pr_scrn)
        led_print (output_str);
    if (lbl)
        file.printf(output_str);
    }
/*-h- VOID PAT_BUFF::print_label_vals(BOOL pr_scrn, BOOL lbl, STRM &lbl_file, PAT_IMAGE_ARGS *args)====#
 *                                                                                       |
 *  BOOL    pr_scrn    - flag to indicate whether to write to the screen                 |
 *  BOOL    lbl        - flag to indicate whether to write to the stream                 |
 *  STRM    lbl_file   - file to print to in addition to editor                          |
 *  VOID   *args_ptr  - Ptr to structure of make image arguments.                        |
 *                                                                                       |
 *  Will sequence through the statement in the pat_buff and print to screen and/or to    |
 *     the strm lbl_file labels and values assigned them in the image.                   |
 *                                                                                       |
 *=======================================================================================*/

VOID PAT_BUFF::print_label_vals(BOOL pr_scrn, BOOL lbl_f, STRM &lbl_file, VOID *args_ptr)
    {               
    PSYM_LABEL  *label;
    PAT_STMT    *stmt;
    CPM_VECTOR  *cpv;
    DPM_VECTOR  *dpv;
    WORD         lbl_idx;
    PAT_IMAGE_ARGS *args;

    args = (PAT_IMAGE_ARGS *)args_ptr;
    lbl_print(pr_scrn, lbl_f, lbl_file, "-- LABEL VALUES\n");
    for(stmt = pat_buff->slist.iterate() ; stmt; stmt = pat_buff->slist.next())
        { 
        if (stmt->error())
            continue;   
        //===========================================================================
        //           C P M    L a b e l s 
        //===========================================================================
        if(stmt->stype() == CPM_VECTOR_STMT)
            {
            // Conditionally print out the label values now
            cpv =  (CPM_VECTOR *)(stmt->pdata);
            lbl_idx = cpv->label_idx();
            if (lbl_idx)
                {
                label = PAT_INFO::find_label(lbl_idx);
                if ((args->lbl_flags & MK_IMAGE_LA) || label->exported())
                    lbl_print (pr_scrn, lbl_f, lbl_file, "const %s = \t%d\t-- %s \n",
                                 label->name(), (args->cpm_load_adr + label->addr()), label->decl_txt());
                }
            }
        //===========================================================================
        //           D P M    L a b e l s 
        //===========================================================================
        if(stmt->stype() == DPM_VECTOR_STMT)
            {
            // Conditionally print out the label values now
            dpv =  (DPM_VECTOR *)(stmt->pdata);
            lbl_idx = dpv->label_idx();
            if (lbl_idx)
                {
                label = PAT_INFO::find_label(lbl_idx);
                if ((args->lbl_flags & MK_IMAGE_LA) || label->exported())
                    if (label->label_type() == CYCLE_LTYPE)
                        lbl_print (pr_scrn, lbl_f, lbl_file, "const %s = \t%d\t-- %s \n",
                                  label->name(), label->addr(), label->decl_txt());
                    else 
                        lbl_print (pr_scrn, lbl_f, lbl_file, "const %s = \t%d\t-- %s \n",
                                  label->name(),
                                  (args->dpm_load_adr + label->addr()),
                                  label->decl_txt());
                }
            }
        //===========================================================================
        //           V M S 2 0    F u n c t i o n     L a b e l s 
        //===========================================================================
        //===========================================================================
        //           V M S 8     F u n c t i o n     L a b e l s 
        //===========================================================================
        //===========================================================================
        //           S P G   B l o c k    L a b e l s 
        //===========================================================================
        }
    }
/*-h- WORD PAT_BUFF::resolve_expression(E_REF_LIST *, LWORD, LWORD, STS &sts) ===========# 
 *                                                                                       |
 *   E_REF_LIST  *expr       - ptr to expression to evaluate                             |
 *   LWORD        cur_adr    - Current adr of this vector                                |
 *   LWORD        cpm_start  - load adr of the cpm section of the pattern                |
 *   LWORD        dpm_start  - load adr of the dpm section of the pattern                |
 *   STS    &sts             - returned status                                           |
 *                                                                                       |
 *   Evaluates an expression and returns the value  [returns 0 if fail]                  |
 *=======================================================================================*/
WORD PAT_BUFF::resolve_expression (E_REF_LIST *expr, LWORD adr, LWORD cpm_start, LWORD dpm_start, STS &)
    {
    E_REF   *er;
    LWORD   value_stack[256];
    LWORD   *vptr;
    LWORD   *vmax;
    WORD    tpn,tln;
    LWORD   l,r;
    LCOUNT  e_cnt = expr->len();
    LCOUNT  base_adr;

    vptr = value_stack;
    vmax = &value_stack[256];
    
    for (WORD i = 0; i < e_cnt; i++)
        {                  
        er = (*expr)[i];
        if (vptr == vmax)                           
            {
            led_print("Expression stack overflow in label expression evaluation\n");
            return(0);
            }         
        if (er->push_flag)
            {
            if (er->label_ref)
                {
                tpn = (WORD)(er->value >> 16);
                if (tpn != pat_no())                                                   
                    {
                    led_print("External reference to pattern #%d is unresolved\n",tpn);
                    *vptr++ = 0;
                    }
                else
                    {
                    tln = (WORD)er->value & 0xffff;
                    if (tln > lbl_table.max_alloc())
                        panic("Internal error, label number > number in CPM");
                    base_adr = (PAT_INFO::find_label((WORD)tln))->addr();
                    switch (er->cpm_or_dpm)
                        {
                        case CPM_LTYPE:
                            *vptr++ =  base_adr + cpm_start;
                            break;

                        case DPM_LTYPE:
                        case CYCLE_LTYPE:
                            *vptr++ =  base_adr + dpm_start;
                            break;

                        default:
                            panic("Invalid type of label in pattern expression");
                        }   
                    }
                }
            else
                *vptr++ = er->value;
            }
        switch ((EREF_OPCODES) er->opcode)
            {
            case ER_PUSH:
                break;

            case ER_STORE:  
                vptr--;     /* Remove address to store in  and ignore */   
                if (vptr != value_stack)
                    panic("Expression leaves extraneous on the stack");
                return(*vptr);    /* Return the top value on the stack */

            case ER_STORE_HOW: 
                vptr--;     /* remove the address to store in and ignore */
                if (vptr != value_stack)
                    panic("Expression leaves extraneous on the stack");
                return(*vptr >> 16);    /* return the high order word of the top value */
            
            case ER_ADD:
                r = *--vptr;
                l = *--vptr;
                *vptr++ = l + r;
                break;
            
            case ER_SUB:
                r = *--vptr;
                l = *--vptr;
                *vptr++ = l - r;
                break;
            
            case ER_RPT_SUB:
                r = *--vptr;
                l = *--vptr;
                if (l <= 1)   /* We will go negative if we subtract 2 */
                    {
                    led_print("Repeat value resolved to less than 2 \n");
                    return(0);
                    }
                *vptr++ = l - r;
                break;
            
            case ER_MUL:
                r = *--vptr;
                l = *--vptr;
                *vptr++ = l* r;
                break;
        
            case ER_DIV:
                r = *--vptr;
                l = *--vptr;
                *vptr++ = l / r;
                break;               

            case ER_NEG:
                *(vptr-1) = - *(vptr-1);
                break;
        
            case ER_MOD:
                r = *--vptr;
                l = *--vptr;
                *vptr++ = l % r;
                break;

            case ER_DOT:
                *vptr++ =  adr;
                break;

            case ER_BXOR:
                r = *--vptr;
                l = *--vptr;
                *vptr++ = l ^ r;
                break;

            default:
                panic("Unknown opcode when processing label expression %d\n", er->opcode);
            }
        }
    return(0);
    }       
/*-h- VOID PAT_BUFF::write_cpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)
 *                                                                                       |
 *   STRM   &obj             - image file to write into                                  |
 *   LWORD        wca_mux    - added to wca values for second head in muxed images       |
 *   LWORD        cpm_start  - load adr of the cpm section of the pattern                |
 *   LWORD        dpm_start  - load adr of the dpm section of the pattern                |
 *   STS    &sts             - returned status                                           |
 *                                                                                       |
 *   Writes cpm microcode record into the image file.                                    |
 *=======================================================================================*/
VOID PAT_BUFF::write_cpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)
    {
    PAT_STMT   *stmt;
    LWORD       len = 0;                                      
    CPM_VECTOR *cpv;
    E_REF_LIST *eref_list;
    CPM_UCODE  *cpm_code;
    LWORD       cur_adr = cpm_start;
    LCOUNT      base_adr;
    WORD        tmp_wca;
    WORD        tmp_igdat;
    LWORD       num_vect = pm_header.cpm_required;

    if (num_vect == 0)
        return;

    len = sizeof(LWORD) +  num_vect * sizeof(CPM_UCODE_ENTRY);

    write_rec_hdr(CPM_MCODE_TYPE_REC, len, obj, sts);  //write the record header
    CHECK_STS;

    obj.write_data(&num_vect, sizeof(LWORD), sts);    //write the number of vectors
    CHECK_STS;

    //write microcode  for each cpm vector
    for(stmt = slist.iterate() ; stmt; stmt = slist.next())
        { 
#ifdef DONT_WRITE_ERRORS
        if (stmt->error())
            continue;   
#endif
        if(stmt->stype() == CPM_VECTOR_STMT)
            {
            cpv = (CPM_VECTOR *)(stmt->pdata);
            cpm_code = cpv->cpm_ucode();
            tmp_igdat = cpm_code->igdat;
            if (cpm_code->expr)
                {
                eref_list = e_ref(cpm_code->igdat);
                cpm_code->igdat = resolve_expression (eref_list, cur_adr, cpm_start, dpm_start, sts);
                }
            else if (cpm_code->label_ref)
                {
                base_adr = (PAT_INFO::find_label((WORD)(cpm_code->igdat)))->addr();
                switch ((PAT_INFO::find_label((WORD)(cpm_code->igdat)))->label_type())
                    {
                    case CPM_LTYPE:
                        cpm_code->igdat =  base_adr + cpm_start;
                        break;

                    case DPM_LTYPE:
                        cpm_code->igdat =  base_adr + dpm_start;
                        break;

                    case CYCLE_LTYPE:
                        cpm_code->igdat =  base_adr;
                        break;

                    default:
                        panic("Invalid type of label in pattern expression");
                    }   
                }
            //===========================================================================
            //  1 - Copy the index into the wcm table at wca_cpa into wcm_temp
            //  2 - Copy the calculated wca from the wcm table into wca_cpa
            //  3 - Write out the microcode to the image file
            //  4 - Return the wca_cpa field to the index into the wcm table
            //===========================================================================
            tmp_wca = cpm_code->wca_cpa;
            if (!(stmt->error()) && (get_wcm_table()))
                {
                if (get_wcm_table()->wca_entries())  // Do we have a WCM table?
                    cpm_code->wca_cpa =(WORD)((*(get_wcm_table()))[tmp_wca]->wca + wca_mux);
                else
                    cpm_code->wca_cpa = 0;
                }
            else
                cpm_code->wca_cpa = 0;
            cpv->object_file_mcode( obj, sts);
            cpm_code->wca_cpa = tmp_wca;
            cpm_code->igdat = tmp_igdat;
            cur_adr++;
            CHECK_STS;
            }
        }
    return;
    }       

/*-h- VOID PAT_BUFF::write_dpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD cpm_start, LWORD dpm_start, STS &sts)
 *                                                                                       |
 *   STRM   &obj             - image file to write into                                  |
 *   LWORD        wca_mux    - added to wca values for second head in muxed images       |
 *   LWORD        cpm_start  - load adr of the cpm section of the pattern                |
 *   LWORD        dpm_start  - load adr of the dpm section of the pattern                |
 *   STS    &sts             - returned status                                           |
 *                                                                                       |
 *   Writes dpm microcode record into the image file.                                    |
 *=======================================================================================*/
VOID PAT_BUFF::write_dpm_mcode_image(STRM &obj, LWORD wca_mux, LWORD , LWORD dpm_start, STS &sts)
    {
    PAT_STMT   *stmt;
    DPM_VECTOR  *dpv;
    DPM_UCODE   *dpm_code;
    LWORD       len = 0;                                      
    LWORD       tmp_wca;
    LWORD       cur_adr = dpm_start;
    LWORD       num_vect = pm_header.dpm_required;

    if (num_vect == 0)
        return;

    len = sizeof(LWORD) +  num_vect * sizeof(DPM_UCODE_ENTRY);

    write_rec_hdr(DPM_MCODE_TYPE_REC, len, obj, sts);  //write the record header
    CHECK_STS;

    obj.write_data(&num_vect, sizeof(LWORD), sts);     //write the number of vectors
    CHECK_STS;

    //write microcode  for each dpm vector
    for(stmt = slist.iterate() ; stmt; stmt = slist.next())
        {
#ifdef DONT_WRITE_ERRORS
        if (stmt->error())
            continue;   
#endif
        if(stmt->stype() == DPM_VECTOR_STMT)
            {
            dpv = (DPM_VECTOR *)(stmt->pdata);
            dpm_code = dpv->dpm_ucode();
            //===========================================================================
            //  1 - Copy the index into the wcm table at wca_cpa into wcm_temp
            //  2 - Copy the calculated wca from the wcm table into wca_cpa
            //  3 - Write out the microcode to the image file
            //  4 - Return the wca_cpa field to the index into the wcm table
            //===========================================================================
            tmp_wca = dpm_code->wca;
            if (!(stmt->error()) && (get_wcm_table()))
                {
                if (get_wcm_table()->wca_entries())  // Do we have a WCM table?
                    dpm_code->wca =(WORD)((*(get_wcm_table()))[(COUNT)tmp_wca]->wca + wca_mux);
                else
                    dpm_code->wca = 0;
                }
            else
                dpm_code->wca = 0;
            dpv->object_file_mcode( obj, sts);
            dpm_code->wca = (WORD)tmp_wca;
            cur_adr++;
            CHECK_STS;
            }
        }
    return;
    }       

/*-h- BOOL check_at_vals (PM_HEADER *new_hdr, PM_HEADER *old_hdr) ========================
 *
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  They are
 *                              passed by reference so that they can be updated for 
 *                              subsequent calls to create image.
 * 
 *  Check_at_vals compares some of the sizes of the previous image with the image
 *  to be place "at" the same place in dp memory.  It returns YES if the new image
 *  will be larger than the old.  It returns as soon as it finds any size that is 
 *  larger.
 * 
 *=======================================================================================*/  
BOOL check_at_vals (PM_HEADER *new_hdr, PM_HEADER *old_hdr)
    {
    if (new_hdr->data_pins[0] > old_hdr->data_pins[0])
        return (YES);
    if (new_hdr->vms8_pins[0] > old_hdr->vms8_pins[0])
        return (YES);
    if (new_hdr->vms20_pins[0] > old_hdr->vms20_pins[0])
        return (YES);
    if (new_hdr->spgr_pins[0] > old_hdr->spgr_pins[0])
        return (YES);
    if (new_hdr->spgs_pins[0] > old_hdr->spgs_pins[0])
        return (YES);
    if (new_hdr->ssd_pins[0] > old_hdr->ssd_pins[0])
        return (YES);
    if (new_hdr->cpm_required > old_hdr->cpm_required)
        return (YES);
    if (new_hdr->dpm_required > old_hdr->dpm_required)
        return (YES);
    if (new_hdr->number_wcm_entries > old_hdr->number_wcm_entries)
        return (YES);
    for (INT cntr = 0; cntr < NO_DSP_PINS; cntr++)
        {
        if (new_hdr->vms8_input_size[cntr] > old_hdr->vms8_input_size[cntr])
            return(YES);
        if (new_hdr->vms8_output_size[cntr] > old_hdr->vms8_output_size[cntr])
            return(YES);
    /*kpb    if (new_hdr->vms8_meas_size[cntr] > old_hdr->vms8_meas_size[cntr])
            return(YES);
        if (new_hdr->size[cntr]_ssd_record_blks > old_hdr->size[cntr]_ssd_record_blks)
            return(YES);
    */
        if (new_hdr->vms20_input_size[cntr] > old_hdr->vms20_input_size[cntr])
            return(YES);
        if (new_hdr->vms20_output_size[cntr] > old_hdr->vms20_output_size[cntr])
            return(YES);
        }
    return(YES);
    }
/*-h- BOOL read_image_hdr (PM_HEADER *phdr, PAT_IMAGE_ARGS *args) =========================
 *
 *  PM_HEADER *phdr - ptr to storage to read the image header into
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  
 *
 *      When the -at or -af switch is used, the user specifies the image filename
 *  to use to get the address arguments.  This routine open that file and copies the 
 *  the header into a location supplied by the caller.  Returns a boolean reflecting 
 *  success.  YES means the header was read, NO means the read failed. The reason 
 *  for failure is printed out here, so the caller merely has to close down the operation.
 *
 *=======================================================================================*/  
BOOL read_image_hdr (PM_HEADER *phdr, PAT_IMAGE_ARGS *args) 
    {
    TEXT        name[MAX_PNAME+1],dir_name[MAX_PNAME+1];
    STS         sts;
    F_STRM      strm;

    if (!file_exist(args->pat_arg_name))
        {
        dir_name[0] = '\0';
        if (cur_mod)
            {
            ltxDirname( dir_name, cur_mod->path);
            strcat( dir_name, leafname(args->pat_arg_name) );
            }
        else
            strcat( dir_name, args->pat_arg_name);
                            
        name[0] ='\0';
        strcat( name, dir_name);          
        strcat( name, ".ptn" );
        strm.open (name, "r", sts);
        if (!sts.ok())
            {
            led_print("ERROR: Opening image file for starting arguments\n" );
            return (NO);
            }
        }
    else   
        {
        strm.open (args->pat_arg_name, "r", sts);
        if (!sts.ok())
            {
            led_print("ERROR: Opening image file for starting arguments\n" );
            return (NO);
            }
        }
    /* Read in the pattern header */

    strm.read_data((VOID *)phdr, sizeof(PM_HEADER), sts);
    if (!sts.ok())
        {
        led_print ("ERROR: Reading arguments from image %s, Couldn't read header, exiting\n", args->pat_arg_name);
        strm.close(sts);
        return(NO);
        }
    strm.close(sts);
    return (YES);
    }
/*-h- VOID copy_at_args (PAT_IMAGE_ARGS *args, PM_HEADER *image) =======================
 *
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  They are
 *                              passed by reference so that they can be updated for 
 *                              subsequent calls to create image.
 *
 *  PM_HEADER       *image - Ptr to header from the src image.
 *
 *      When the -at switch is used, the starting addresses for the new image to be
 *  created are derived from the starting addresses of another image.  This routine
 *  copies the addresses from image [previous image] to args [struct containing 
 *  starting adr info].
 *
 *=======================================================================================*/  
VOID copy_at_args (PAT_IMAGE_ARGS *args, PM_HEADER *image)
    {
    args->cpm_load_adr = image->cpm_load_adr;
    args->dpm_load_adr = image->dpm_load_adr;
    args->wcm_load_adr = image->wcm_load_adr;
    for (WORD cntr = 0; cntr < NO_DSP_PINS; cntr++)
        {
        args->dsp_load_adr[cntr] = image->dsp_load_adr[cntr];
        args->vms8_in_adr[cntr] = image->vms8_in_adr[cntr];
        args->vms8_out_adr[cntr] = image->vms8_out_adr[cntr];
        args->vms8_meas_adr[cntr] = image->vms8_meas_adr[cntr];
        args->vms20_in_adr[cntr] = image->vms20_in_adr[cntr];
        args->vms20_out_adr[cntr] = image->vms20_out_adr[cntr];
        }
    }
/*-h- VOID set_adr_args (PAT_IMAGE_ARGS *args, PM_HEADER *image) =======================
 *
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  They are
 *                              passed by reference so that they can be updated for 
 *                              subsequent calls to create image.
 *
 *  PM_HEADER       *image - Ptr to header from the src image.
 *
 *      When the mk_image is finished, this routine is called to copy the 
 *  starting addresses back to the image header.
 *
 *=======================================================================================*/  
VOID set_adr_args (PAT_IMAGE_ARGS *args, PM_HEADER *image_adrs)
    {
    LWORD tmp_val;
    LWORD *tmp_adr;

    for (WORD cntr = 0; cntr < NO_DSP_PINS; cntr++)
        {
        tmp_adr = (LWORD *)&(image_adrs->dsp_load_adr[cntr]);
        alignAssignLong(tmp_adr, args->dsp_load_adr[cntr]);

        tmp_adr = (LWORD *)&(image_adrs->vms8_input_size[cntr]);
        tmp_val = (args->vms8_in_adr[cntr] - image_adrs->vms8_in_adr[cntr]);
        alignAssignLong(tmp_adr,  tmp_val);

        tmp_adr = (LWORD *)&(image_adrs->vms8_output_size[cntr]);
        tmp_val = (args->vms8_out_adr[cntr] - image_adrs->vms8_out_adr[cntr]);
        alignAssignLong(tmp_adr,  tmp_val);

        tmp_adr = (LWORD *)&(image_adrs->vms8_measure_required[cntr]);
        tmp_val = (args->vms8_meas_adr[cntr] - image_adrs->vms8_meas_adr[cntr]);
        alignAssignLong(tmp_adr,  tmp_val);

        tmp_adr = (LWORD *)&(image_adrs->vms20_input_size[cntr]);
        tmp_val = (args->vms20_in_adr[cntr] - image_adrs->vms20_in_adr[cntr]);
        alignAssignLong(tmp_adr,  tmp_val);

        tmp_adr = (LWORD *)&(image_adrs->vms20_output_size[cntr]);
        tmp_val = (args->vms20_out_adr[cntr] - image_adrs->vms20_out_adr[cntr]);
        alignAssignLong(tmp_adr,  tmp_val);
        }
    }
/*-h- VOID copy_after_args (PAT_IMAGE_ARGS *args, PM_HEADER *image) =======================
 *
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  They are
 *                              passed by reference so that they can be updated for 
 *                              subsequent calls to create image.
 *
 *  PM_HEADER       *image - Ptr to header from the src image.
 *
 *      When the -af switch is used, the starting addresses for the new image to be
 *  created are derived from the starting addresses of another image plus size of object.
 *  This routine calculates the addresses from image [previous image] and places them
 *  in args [struct containing starting adr info].
 *
 *=======================================================================================*/  
VOID copy_after_args (PAT_IMAGE_ARGS *args, PM_HEADER *image)
    {
    args->cpm_load_adr = image->cpm_load_adr + image->cpm_required;
    args->dpm_load_adr = image->dpm_load_adr + image->dpm_required;
    args->wcm_load_adr = image->wcm_load_adr + image->number_wcm_entries;

    /* If there were SHD's and it was scheduled to start on an odd address
     *      then the address would have been bumped, so end = start = size + 1
     */
    if ((image->wcm_load_adr & 0x01) && image->number_shd_wcm)
            args->wcm_load_adr++;

    for (WORD cntr = 0; cntr < NO_DSP_PINS; cntr++)
        {
        args->vms8_in_adr[cntr] = (WORD) (image->vms8_in_adr[cntr]
                                       + image->vms8_input_size[cntr]);
        args->vms8_out_adr[cntr] = (WORD) (image->vms8_out_adr[cntr] 
                                       + image->vms8_output_size[cntr]); 
        args->vms8_meas_adr[cntr] = (WORD) (image->vms8_meas_adr[cntr]  
                                       + image->vms8_measure_required[cntr]); 
        args->vms20_in_adr[cntr] = (WORD) (image->vms20_in_adr[cntr] 
                                       + image->vms20_input_size[cntr]);
        args->vms20_out_adr[cntr] = (WORD) (image->vms20_out_adr[cntr] 
                                       + image->vms20_output_size[cntr]);
        }
    }
/*-h- BOOL get_image_args (PAT_IMAGE_ARGS  *args) =======================================
 *
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  They are
 *                              passed by reference so that they can be updated for 
 *                              subsequent calls to create image.
 *    typedef struct                                                                           
 *        {                                                                                    
 *        TEXT    *pat_name;                          -Name of pattern                       
 *        TEXT    *pat_arg_name;                      -Name of pattern used as modifier      
 *        LWORD   cpm_load_adr;                       -Address of CPM data and code          
 *        LWORD   dpm_load_adr;                       -Address of DPM data and code          
 *        LWORD   wcm_load_adr;                       -Address of WCM data                   
 *        LWORD   dsp_load_adr[NO_DSP_PINS];          -Address of dsp code image             
 *        WORD    vms8_in_adr[NO_DSP_PINS];           -Address of VMS8 input blocks          
 *        WORD    vms20_in_adr[NO_DSP_PINS];          -Address of VMS20 input blocks         
 *        WORD    vms8_out_adr[NO_DSP_PINS];          -Address of VMS8 output blocks         
 *        WORD    vms20_out_adr[NO_DSP_PINS];         -Address of VMS20 output blocks        
 *        WORD    vms8_meas_adr[NO_DSP_PINS];         -Address of VMS8 measure code          
 *        WORD    flags;                              -General Purpose Flag word             
 *        WORD    lbl_flags;                          -Governs the image creation            
 *        } PAT_IMAGE_ARGS;                                                                    
 *
 *  If the -af [after] or the -at [at] switch is used in the mk_image command then 
 *  this routine is called to get the address information from the previous image.  
 *  the bool return is used to indicate success.  If anything goes wrong with getting
 *  the adr arguments from the previous image, then a zero is return if successful
 *  a YES is returned.
 *=======================================================================================*/  
BOOL get_image_args (PAT_IMAGE_ARGS  *args, PM_HEADER *p_hdr)
    {
    PM_HEADER   image;
    STS         sts;
    
    //---------------------------------------------------------------------------------------
    //  Read in the image header..... abort if fail
    //---------------------------------------------------------------------------------------
    if (!read_image_hdr (&image, args))
        return (NO);

    //---------------------------------------------------------------------------------------
    //  If -at then copy the starting adrs of the image to args struct
    //---------------------------------------------------------------------------------------
    if ((args->lbl_flags & (MK_IMAGE_AF | MK_IMAGE_AT)) == MK_IMAGE_AT)
        {
        copy_at_args (args, &image);
        //--------------------------------------------------------------------------------
        //  Print warning if new image is larger than -at image
        //--------------------------------------------------------------------------------
        if (check_at_vals (&image, p_hdr))
            {
            led_print("Warning: The image %s is larger than the image previously created at that address.\n",args->pat_name);
            }
        }
    //---------------------------------------------------------------------------------------
    //  If -af then copy the starting adrs + size used of the image to args struct
    //---------------------------------------------------------------------------------------
    else if ((args->lbl_flags & (MK_IMAGE_AF | MK_IMAGE_AT)) == MK_IMAGE_AF)
        copy_after_args (args, &image);
    return (YES);
    }
/*-h- LWORD PAT_BUFF::write_wcm_image (STRM &image, LWORD wcm_load_adr, WORD wca_mux_off, PM_HEADER *phdr, STS &sts) 
 *
 *  STRM             &image_file  - image file to write into
 *  
 *  LWORD            wcm_load_adr - 1st adr to use loadin the wcm
 *
 *  PM_HEADER       *image - Ptr to header from the src image.
 *
 *  Sequences through the WCM table writing <adr><wcm_val>...<wcm_val> for each wcm 
 *  for both sides. The method returns the number of ADDRESSES used including those
 *  lost due to SHD adr adjustment.
 *
 *  NOTE: If there is any SHD entries it will write the shd entries first and insure
 *          that the address is even.  This may cause one wcm adr to be lost.
 *  
 *=======================================================================================*/  
LWORD PAT_BUFF::write_wcm_image (STRM &image, LWORD wcm_load_adr, WORD wca_mux_off, PM_HEADER *phdr, STS &sts)
    {
    WORD       adr_cnt = 0;
    WORD       adr;
    WORD       index;
    LCOUNT     len = 0;
    WCM_DATA  *wcm_d;
    WCM        &wcm_tbl = *get_wcm_table();
    WORD        data_len;      // Length in BYTES of wcm vector data
                               // Total data length is data_len + 2 for [adr + data]

    //===================================================================================
    //  Find out how many BYTES/VECTOR and write that out 1st
    //===================================================================================
    for(index = 0; index <= wcm_tbl.max_index(); index++)
        {                                    
        if ( (wcm_d = wcm_tbl[index]) )
            {
            data_len = wcm_d->num;
            break;
            }
        }   
    image.write (&data_len, sizeof(WORD), sts);
    //===================================================================================
    //         1st the 'A' Side
    //===================================================================================
    // Send out the SHD wcm vectors 1st on an even adr boundary
    //===================================================================================
    adr = (WORD)wcm_load_adr;
    if (phdr->number_shd_wcm)
        {
        if (adr & 0x01)  //If the 1st adr is odd & there's shd, incr to even #
            {
            adr++;
            adr_cnt++;
            }
        for(index = 0; index <= wcm_tbl.max_index(); index++)
            {                                    
            if ( (wcm_d = wcm_tbl[index]) )
                {
                //update the shd bit to indicate whether or not this wcm is shd
                if (wcm_d->set_shd())
                    adr_cnt += wcm_d->image_write(adr, wca_mux_off, image, WCM_A_SIDE, sts);
                }
            }   
        }   
    //===================================================================================
    // Now Send out the non-SHD wcm vectors
    //===================================================================================
    for(index = 0; index <= wcm_tbl.max_index(); index++)
        {                                    
        if ( (wcm_d = wcm_tbl[index]) )
            {
            //Check the SHD bit and update the shd bit to indicate whether or not this wcm is shd
            if (!wcm_d->set_shd())
                adr_cnt += wcm_d->image_write(adr, wca_mux_off, image, WCM_A_SIDE, sts);
            }
        }
    //===================================================================================
    //         Then the 'B' Side
    //===================================================================================
    // Send out the SHD wcm vectors 1st on an even adr boundary
    //===================================================================================
    adr = (WORD)wcm_load_adr;
    if (phdr->number_shd_wcm)
        {
        if (adr & 0x01)  //If the 1st adr is odd & there's shd, incr to even #
            adr++;
        for(index = 0; index <= wcm_tbl.max_index(); index++)
            {                                    
            if ( (wcm_d = wcm_tbl[index]) )
                {
                //update the shd bit to indicate whether or not this wcm is shd
                if (wcm_d->set_shd())
                    wcm_d->image_write(adr, wca_mux_off, image, WCM_B_SIDE, sts);
                }
            }   
        }   
    //===================================================================================
    // Now Send out the non-SHD wcm vectors
    //===================================================================================
    for(index = 0; index <= wcm_tbl.max_index(); index++)
        {                                    
        if ( (wcm_d = wcm_tbl[index]) )
            {
            //Check the SHD bit and update the shd bit to indicate whether or not this wcm is shd
            if (!wcm_d->set_shd())
                wcm_d->image_write(adr, wca_mux_off, image, WCM_B_SIDE, sts);
            }
        }
    //===================================================================================
    //         Lastly the ACM
    //===================================================================================
    // Send out the SHD wcm vectors 1st on an even adr boundary
    //===================================================================================
    adr = (WORD)wcm_load_adr + wca_mux_off;
    if (phdr->number_shd_wcm)
        {
        if (adr & 0x01)  //If the 1st adr is odd & there's shd, incr to even #
            adr++;
        for(index = 0; index <= wcm_tbl.max_index(); index++)
            {                                    
            if ( (wcm_d = wcm_tbl[index]) )
                {
                //update the shd bit to indicate whether or not this wcm is shd
                if (wcm_d->set_shd())
                    {
                    image.write (&adr, sizeof(WORD), sts);
                    adr++;
                    wcm_d->write_acm_rec(phdr, image, sts);
                    // Each SHD generates 2 wcm's which mean that 2 acm are needed
                    // but shd has no effect on the acm so the info is the same
                    image.write (&adr, sizeof(WORD), sts);
                    adr++;
                    wcm_d->write_acm_rec(phdr, image, sts);
                    }
                }
            }   
        }   
    //===================================================================================
    // Now Send out the non-SHD wcm vectors
    //===================================================================================
    for(index = 0; index <= wcm_tbl.max_index(); index++)
        {                                    
        if ( (wcm_d = wcm_tbl[index]) )
            {
            //Check the SHD bit and update the shd bit to indicate whether or not this wcm is shd
            if (!wcm_d->set_shd())
                {
                image.write (&adr, sizeof(WORD), sts);
                adr++;
                wcm_d->write_acm_rec(phdr, image, sts);
                }
            }
        }
    return (adr_cnt);   
    }

/*-h- VOID  create_image(args) ==========================================================
 *
 *  PAT_IMAGE_ARGS  *args  - Ptr to structure of make image arguments.  They are
 *                              passed by reference so that they can be updated for 
 *                              subsequent calls to create image.
 *    typedef struct                                                                           
 *        {                                                                                    
 *        TEXT    *pat_name;                         - Name of pattern                      
 *        LWORD   cpm_load_adr;                      - Address of CPM data and code         
 *        LWORD   dpm_load_adr;                      - Address of DPM data and code         
 *        LWORD   wcm_load_adr;                      - Address of WCM data                  
 *        LWORD   dsp_load_adr;                      - Address of dsp code image            
 *        WORD    vms8_in_adr[NO_DSP_PINS];          - Address of VMS8 input blocks         
 *        WORD    vms20_in_adr[NO_DSP_PINS];         - Address of VMS20 input blocks        
 *        WORD    vms8_out_adr[NO_DSP_PINS];         - Address of VMS8 output blocks        
 *        WORD    vms20_out_adr[NO_DSP_PINS];        - Address of VMS20 output blocks       
 *        } PAT_IMAGE_ARGS;                                                                    
 *
 *  Creates a pattern image file from the pattern filename given.  Uses either the 
 *  the .pat file, or the collection of files.
 *
 *  Revision History:
 *      30-Dec-88   JTM     Standardized structure member references
 *
 */
VOID create_image(PAT_IMAGE_ARGS  *args)
    {
    PAT_BUFF        *l_pat_buff;
    PM_HEADER       *phdr;
    LCOUNT          wcm_cnt = 0;
    WORD            *vms8i_adrs[NO_DSP_PINS];
    WORD            *vms8m_adrs[NO_DSP_PINS];
    WORD            *vms20i_adrs[NO_DSP_PINS];

    // The following three arrays are used to hold the allocated load  addresses of the 
    // MUXED sides of the VMS blocks.
    WORD            *vms8i_adrs_mux[NO_DSP_PINS];
    WORD            *vms8m_adrs_mux[NO_DSP_PINS];
    WORD            *vms20i_adrs_mux[NO_DSP_PINS];

    // The following five arrays are used when processing the muxed half of the 
    // VMS blocks.  These arrays supply the correct starting addresses, but will
    // not cause problems if overwritten with MUXED values.
    WORD            vms8_m_mux_adrs[NO_DSP_PINS];
    WORD            vms8_i_mux_adrs[NO_DSP_PINS];
    WORD            vms20_i_mux_adrs[NO_DSP_PINS];
    WORD            vms8_o_mux_adrs[NO_DSP_PINS];
    WORD            vms20_o_mux_adrs[NO_DSP_PINS];


    TEXT        name[MAX_PNAME+1],dir_name[MAX_PNAME+1], lbl_name[MAX_PNAME+1];
    STS         sts;
    F_STRM      image_file;
    F_STRM      lbl_file;
    ASTAT       status;
    INT         err_flg;

    LWORD       dpm_overflow = 0;
    WORD        pflags;

    BOOL        lbl = (args->lbl_flags & (MK_IMAGE_L | MK_IMAGE_LA | MK_IMAGE_LF));
    BOOL        lbl_f = ((args->lbl_flags & MK_IMAGE_LF) != 0);    // a label file is req'd
    BOOL        npr_f = ((args->lbl_flags & MK_IMAGE_NPR) == 0);   // don't print values to screen
    BOOL        at_flag = (args->lbl_flags & MK_IMAGE_AT) != 0;    // flag to indicate -at was used
    BOOL        range_error = NO; 

    //---------------------------------------------------------------------------------------
    //  Get the pat_buff for this pattern & fill in the PM_HEADER struct
    //---------------------------------------------------------------------------------------
    l_pat_buff = (PAT_BUFF *)pc_info;
    l_pat_buff->fill_tc_globals(sts);
    phdr = &l_pat_buff->pm_hdr();

    //---------------------------------------------------------------------------------------
    // Check to see if there is an image file argument, if there is open it and 
    //    copy the addresses and sizes into the args struct
    //---------------------------------------------------------------------------------------
    if ((args->lbl_flags & (MK_IMAGE_AF | MK_IMAGE_AT)))
        if (!get_image_args (args, phdr))
            return;

    //---------------------------------------------------------------------------------------
    //  Figure out the image filename and open the image file......
    //---------------------------------------------------------------------------------------
    dir_name[0] = '\0';
    if ((cur_mod) && ((args->lbl_flags & MK_IMAGE_LCL) == 0))
        {
        ltxDirname( dir_name, cur_mod->path);
        strcat( dir_name, leafname(args->pat_name) );
        }
    else
        strcat( dir_name, args->pat_name);
                        
    name[0] ='\0';
    strcat( name, dir_name);          
    if (args->lbl_flags & MK_IMAGE_MUX)
        strcat( name, ".ptnm" );
    else
        strcat( name, ".ptn" );

    if (file_exist(name))
        {
#ifdef OLD_EDITOR
        status = delete_file(name);
        check( status, "Deleting existing pattern image file" );
#else
		err_flg = unlink (name);
		status.all = err_flg ? errno : 0;
        check(status, "Deleting existing pattern image file");
#endif // OLD_EDITOR
        }

    image_file.open (name, "w", sts);

    led_print("Creating pattern image for %s into %s\n",args->pat_name,name);

    //---------------------------------------------------------------------------------------
    //  If -la, - lf or -l  has been specified then open up a <pname>.lbl file
    //---------------------------------------------------------------------------------------
    if (lbl_f)
        {
        lbl_name[0] ='\0';
        strcat( lbl_name, dir_name);          
        strcat( lbl_name, ".lbl" );

        if (file_exist(lbl_name))
            {
#ifdef OLD_EDITOR
            status = delete_file(lbl_name);
            check( status, "Deleting existing pattern lable file" );
#else
			err_flg = unlink (lbl_name);
    		status.all = err_flg ? errno : 0;
            check(status, "Deleting existing pattern lable file");
#endif // OLD_EDITOR
            }
        lbl_file.open(lbl_name, "w", sts);
        if (!sts.ok())
            {
            lbl = 0;
            led_print("ERROR: Unable to create pattern label file: %s", lbl_name);
            }
        else
            lbl_file.printf("-- Label file for %s\n", args->pat_name);

        led_print("Creating pattern label file for %s into %s\n",args->pat_name,lbl_name);
        }

    phdr->cpm_load_adr = args->cpm_load_adr;
    phdr->dpm_load_adr = args->dpm_load_adr;     
    phdr->wcm_load_adr = args->wcm_load_adr;     

    phdr->flags |= (args->flags & (PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B));
    if (args->lbl_flags & MK_IMAGE_MUX)
        phdr->flags |= PMGR_MUXED_IMAGE;

    //=============================================================================//
    //                                                                             //
    //     Check for legal range of adrs...   start + size <= max adr              //
    //                                                                             //
    //=============================================================================//

    range_error = NO;
    if ((args->cpm_load_adr + phdr->cpm_required) > MAX_CPM ) range_error++;                
    if ((args->wcm_load_adr + phdr->number_wcm_entries) > MAX_WCM ) range_error++;                

    if (range_error)
        {
        led_print ("ERROR: Pattern %s exceeds available memory limits.\n", args->pat_name);
        lbl_file.close(sts);
        image_file.close(sts);
        return;
        }

    //=============================================================================//
    //                                                                             //
    //     DPM error checking -- Make sure the user is following the rules         //
    //                                                                             //
    //=============================================================================//
    dpm_overflow = 0;

    if (phdr->dpm_required)
        {
        pflags = phdr->flags & (PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B);

        /* Will the pattern cross the 512K boundary? */

        if ( (phdr->dpm_load_adr < DP_512K) && ( (phdr->dpm_load_adr + phdr->dpm_required) > DP_512K))
            {
            //=============================================================================//
            //                                                                             //
            //  TEMPORARILY:  Do not allow any cross boundary patterns to go through.      //
            //                                                                             //
            //=============================================================================//
            led_print ("ERROR: Patterns across the 512K boundary are not yet supported, %s.ptn has not been created.\n", args->pat_name);
            return;
            //=============================================================================//

            /* Has the user recognized it will cross 512K? */

/* EYM 06-13-91 Removed the folowing code as not accessible after return 
            if (phdr->flags & PMGR_LOAD_DPM_CROSS)
                {
                if (phdr->num_dual)
                    {
                    led_print ("ERROR: Patterns with dual pins may not cross 512K boundary, %s.ptn has not been created.\n", args->pat_name);
                    lbl_file.close(sts);
                    image_file.close(sts);
                    return;
                    }
                if (pflags)   
                    {
                    if (pflags == (PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B))
                        {
                        led_print ("ERROR: Cannot specify both A and B as start of cross 512K pattern, %s.ptn has not been created.\n", args->pat_name);
                        lbl_file.close(sts);
                        image_file.close(sts);
                        return;
                        }
                    }   
                else    
                    {
                    phdr->flags |= PMGR_LOAD_DPM_A;
                    }
                }
            else    
                {
                led_print ("ERROR: Cannot cross 512K boundary without cross specified, %s.ptn has not been created.\n", args->pat_name);
                lbl_file.close(sts);
                image_file.close(sts);
                return;
                }
             set up the overflow value to know when to switch 
            dpm_overflow = DP_512K - phdr->dpm_load_adr;
 EYM 06-13-91 end of removed  code*/
            }   
        /* Does the user think it will cross when it won't? */
        else if (phdr->flags & PMGR_LOAD_DPM_CROSS)
            {
            led_print ("ERROR: This pattern will not cross the 512K boundary but cross was specified, %s.ptn has not been created.\n", args->pat_name);
            lbl_file.close(sts);
            image_file.close(sts);
            return;
            }

        /* Has the user told us where to load the pattern */
        else if (pflags)
            {
            /* Are both A & B indicated? */
            if (pflags == (PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B))
                {
                if (phdr->num_dual == 0)
                    {
                    led_print ("ERROR: Patterns without dual pins do not load on both A and B but -d was specified, %s.ptn has not been created.\n", args->pat_name);
                    lbl_file.close(sts);
                    image_file.close(sts);
                    return;
                    }
                }   
            else if (phdr->num_dual)   
                {
                led_print ("ERROR: Patterns with dual pins must load on both A and B, %s.ptn has not been created.\n", args->pat_name);
                lbl_file.close(sts);
                image_file.close(sts);
                return;
                }
            }   
        else   
            {
            if (phdr->num_dual)   
                {
                phdr->flags |= (PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B);
                }
            if (phdr->dpm_load_adr < DP_512K)
                {
                phdr->flags = (phdr->flags & ~(PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B)) | PMGR_LOAD_DPM_A;
                }
            else   
                {
                phdr->flags = (phdr->flags & ~(PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_B)) | PMGR_LOAD_DPM_B;
                }
            }   
        }   

    //=============================================================================//
    //                                                                             //
    //  Initialize the load addrs and the size of the block adr arrays             //
    //                                                                             //
    //=============================================================================//
    WORD vms8i_size = (WORD)vms8i.max_alloc();
    WORD vms8m_size = (WORD)vms8m.max_alloc();
    WORD vms20i_size = (WORD)vms20i.max_alloc();
    LWORD dsp_tmp;

    for (WORD cntr = 0; cntr < NO_DSP_PINS; cntr++)
        {
      // Init the starting load adrs for all pin types
        dsp_tmp  = alignGetLong(&args->dsp_load_adr[cntr]) ;
        alignAssignLong(&(phdr->dsp_load_adr[cntr]), alignGetLong(&args->dsp_load_adr[cntr]));
        phdr->vms8_in_adr[cntr]   = args->vms8_in_adr[cntr];
        phdr->vms8_out_adr[cntr]  = args->vms8_out_adr[cntr];
        phdr->vms8_meas_adr[cntr] = args->vms8_meas_adr[cntr];
        phdr->vms20_in_adr[cntr]  = args->vms20_in_adr[cntr];
        phdr->vms20_out_adr[cntr] = args->vms20_out_adr[cntr];
        vms8_m_mux_adrs[cntr]     = args->vms8_meas_adr[cntr];
        vms8_o_mux_adrs[cntr]     = args->vms8_out_adr[cntr];
        vms8_i_mux_adrs[cntr]     = args->vms8_in_adr[cntr];
        vms20_i_mux_adrs[cntr]    = args->vms20_in_adr[cntr];
        vms20_o_mux_adrs[cntr]    = args->vms20_out_adr[cntr];

      // Init the per chan & per block load adr array sizes
        vms8i_adrs[cntr] = new WORD[vms8i_size];
        vms8m_adrs[cntr] = new WORD[vms8m_size];
        vms20i_adrs[cntr] = new WORD[vms20i_size];
        vms8i_adrs_mux[cntr] = new WORD[vms8i_size];
        vms8m_adrs_mux[cntr] = new WORD[vms8m_size];
        vms20i_adrs_mux[cntr] = new WORD[vms20i_size];
        }

    //=============================================================================//
    //                                                                             //
    //  Write out the header now, but will use overwrite to fill in gathered info  //
    //                                                                             //
    //=============================================================================//

    image_file.write ((VOID *)phdr, sizeof(PM_HEADER));

    //###################################################################################
    //#                                                                                 #
    //#                             W C M   D A T A                                     #
    //#                                                                                 #
    //#  NOTE: 1) This is one of the sections that gets written twice if the user       #
    //#             specified muxed.                                                    #
    //#                                                                                 #
    //###################################################################################
    wcm_cnt = 0;
    if (phdr->number_wcm_entries)
        {
        wcm_cnt = l_pat_buff->write_wcm_image (image_file, args->wcm_load_adr, 0, phdr, sts);

        if (args->lbl_flags & MK_IMAGE_MUX)
            l_pat_buff->write_wcm_image( image_file,  args->wcm_load_adr, MKI_WCA_MUX_OFF, phdr, sts);
        }                     

    if (args->lbl_flags & MK_IMAGE_MUX)
        {
        lbl_print(YES, lbl_f, lbl_file, "--\tHead 1: WCA -> First Adr: %08d  Last Adr: %08d \n", 
                     args->wcm_load_adr, args->wcm_load_adr + wcm_cnt - 1);
        lbl_print(YES, lbl_f, lbl_file, "--\tHead 2: WCA -> First Adr: %08d  Last Adr: %08d \n", 
                     args->wcm_load_adr + MKI_WCA_MUX_OFF, 
                     args->wcm_load_adr + MKI_WCA_MUX_OFF + wcm_cnt - 1);
        }
    else
        lbl_print(YES, lbl_f, lbl_file, "--\tWCA -> First Adr: %08d  Last Adr: %08d \n", 
                                 args->wcm_load_adr, args->wcm_load_adr + wcm_cnt - 1);

    args->wcm_load_adr += wcm_cnt;  /* update the load address to next empty */
                                
   //####################################################################################
   //#                                                                                  #
   //#                       C P M   D A T A                                            #
   //#                                                                                  #
   //#    NOTE: 1) Sending the A side data has the side effect of updating the offset   #
   //#               values for the labels define in the CPM section of the pattern     #
   //#          2) Always writes AT LEAST the record header.                            #
   //#                                                                                  #
   //####################################################################################

    if (phdr->cpm_required)
        {
        l_pat_buff->write_cpm_data (YES, image_file, sts);    // Send the A side data
        l_pat_buff->write_cpm_data (NO, image_file, sts);     // Send the B side data
        if (l_pat_buff->get_num_ssd_drv())
            l_pat_buff->write_ssd_data(SSD_DRV_TYPE_REC, l_pat_buff->ssd_drv_offset(), 
                l_pat_buff->get_num_ssd_drv(), image_file, sts);
        if (l_pat_buff->get_num_ssd_cmp())
            l_pat_buff->write_ssd_data(SSD_CMP_TYPE_REC, l_pat_buff->ssd_cmp_offset(), 
                ((l_pat_buff->get_num_ssd_cmp()) * 2), image_file, sts);
        if (l_pat_buff->get_num_ssd_rec())
            l_pat_buff->write_ssd_data(SSD_REC_TYPE_REC, l_pat_buff->ssd_rec_offset(), 
                (((l_pat_buff->get_num_ssd_rec()) + 15) >> 4), image_file, sts);
        }
   //####################################################################################
   //#                                                                                  #
   //#                       D P M   D A T A                                            #
   //#                                                                                  #
   //#   NOTE:  1) Sending the A side of the dpm data has the side effect of updating   #
   //#               the offset values for the labels defined within the DPM pattern.   #
   //#          2) Always writes AT LEAST the record header.                            #
   //#                                                                                  #
   //####################################################################################

    if (phdr->dpm_required)
        {
        if (phdr->flags & PMGR_LOAD_DPM_A)
            l_pat_buff->write_dpm_data (YES, image_file, sts);    // Send the A side data
        if (phdr->flags & PMGR_LOAD_DPM_B)
            l_pat_buff->write_dpm_data (NO, image_file, sts);     // Send the B side data
        }

    //###################################################################################
    //#                                                                                 #
    //#                             L A B E L S                                         #
    //#                                                                                 #
    //#    Sequence through the vectors and if they declare a label.... process it      #
    //#                                                                                 #
    //###################################################################################

    if (lbl)
        l_pat_buff->print_label_vals(npr_f, lbl_f, lbl_file, (VOID *)args);
        
    //####################################################################################
    //#                                                                                  #
    //#                             C P M   C O D E                                      #
    //#                                                                                  #
    //####################################################################################
    if (phdr->cpm_required)
        {
        l_pat_buff->write_cpm_mcode_image (image_file, (LWORD) NULL, args->cpm_load_adr, 
                                                                     args->dpm_load_adr, sts);
        if (args->lbl_flags & MK_IMAGE_MUX)
            l_pat_buff->write_cpm_mcode_image (image_file, (LWORD) MKI_WCA_MUX_OFF, 
                                             args->cpm_load_adr + MKI_CPM_MUX_OFF,
                                             args->dpm_load_adr + MKI_DPM_MUX_OFF, sts);
        args->cpm_load_adr += phdr->cpm_required;
        }
    //####################################################################################
    //#                                                                                  #
    //#                       D P M   C O D E                                            #
    //#                                                                                  #
    //#   NOTE: 1) Depends on the DATA_MICROCODE structure being a 3 WORD structure!     #
    //#         2) Assumes same # of pins for data pattern, may not be true for          #
    //#              rectangular pattern definitions.                                    #
    //#                                                                                  #
    //####################################################################################
    if (phdr->dpm_required)
        {
        l_pat_buff->write_dpm_mcode_image (image_file, (LWORD) NULL, args->cpm_load_adr, 
                                                                     args->dpm_load_adr, sts);
        if (args->lbl_flags & MK_IMAGE_MUX)
            l_pat_buff->write_dpm_mcode_image (image_file, MKI_WCA_MUX_OFF, 
                                             args->cpm_load_adr + MKI_CPM_MUX_OFF,
                                             args->dpm_load_adr + MKI_DPM_MUX_OFF, sts);
        args->dpm_load_adr += phdr->dpm_required;
        }
       
    /************************************************************************************
     *                                                                                  *
     *                       S P G   C O D E                                            *
     *                                                                                  *
     ************************************************************************************
     */
    if (phdr->cpm_required)
        {
        l_pat_buff->write_dsp_mcode (SPGS_MCODE_TYPE_REC, image_file, sts);
        l_pat_buff->write_dsp_mcode (SPGR_MCODE_TYPE_REC, image_file, sts);
        }
    /************************************************************************************
     *                                                                                  *
     *                   V M S   I N P U T   B L O C K S                                *
     *                                                                                  *
     ************************************************************************************
     */
    if (phdr->cpm_required)
        {
        if (phdr->vms8_pins[0] != 0)    // If there are ANY vms8 pins
            {
            l_pat_buff->write_vms_blk_image (VMS8_IBLK_TBL_TYPE_REC, phdr->vms8_pins, vms8i_adrs,  
                       vms8i, args->vms8_in_adr, args->vms8_out_adr, 0, 0, image_file, sts);
            if (args->lbl_flags & MK_IMAGE_MUX)
                {
                l_pat_buff->write_vms_blk_image (VMS8_IBLK_TBL_TYPE_REC, phdr->vms8_pins, 
                                    vms8i_adrs_mux, vms8i, vms8_i_mux_adrs, vms8_o_mux_adrs,
                                    MKI_VMS8O_MUX_OFF, MKI_VMS8I_MUX_OFF, image_file, sts);
                }
            l_pat_buff->write_vms_mblk_image (VMS8_MSR_BLK_TYPE_REC, phdr->vms8_pins, vms8m_adrs,  
                                vms8m, args->vms8_meas_adr, vms8i_adrs, 0, 0, image_file, sts);
            if (args->lbl_flags & MK_IMAGE_MUX)
                {
                l_pat_buff->write_vms_mblk_image (VMS8_MSR_BLK_TYPE_REC, phdr->vms8_pins, vms8m_adrs_mux,  
                                vms8m, vms8_m_mux_adrs, vms8i_adrs_mux, MKI_VMS8M_MUX_OFF, 
                                MKI_VMS8M_MUX_OFF, image_file, sts);
                }
            }
        if (phdr->vms20_pins[0] != 0)    // If there are ANY vms20 pins
            {
            l_pat_buff->write_vms_blk_image (VMS20_IBLK_TBL_TYPE_REC, phdr->vms20_pins, vms20i_adrs,
                             vms20i, args->vms20_in_adr, args->vms20_out_adr, 0, 0, image_file, sts);
     
            if (args->lbl_flags & MK_IMAGE_MUX)
                {
                l_pat_buff->write_vms_blk_image (VMS20_IBLK_TBL_TYPE_REC, phdr->vms20_pins, 
                                    vms20i_adrs_mux, vms20i, vms20_i_mux_adrs, vms20_o_mux_adrs,
                                    MKI_VMS20O_MUX_OFF, MKI_VMS20I_MUX_OFF, image_file, sts);
                }
            }
    
        /************************************************************************************
         *                                                                                  *
         *                   V M S   M I C R O C O D E                                      *
         *                                                                                  *
         ************************************************************************************
         */
        if (phdr->vms20_pins[0] != 0)    // If there are ANY vms20 pins
            {
            l_pat_buff->write_vms_mcode_image (VMS20_MCODE_TYPE_REC, phdr->vms20_pins, vms20i_adrs,
                             0, image_file, sts);
     
            if (args->lbl_flags & MK_IMAGE_MUX)
                {
                l_pat_buff->write_vms_mcode_image (VMS20_MCODE_TYPE_REC, phdr->vms20_pins, vms20i_adrs_mux,
                             MKI_VMS20I_MUX_OFF, image_file, sts);
                }
            }
        if (phdr->vms8_pins[0] != 0)    // If there are ANY vms8 pins
            {
            l_pat_buff->write_vms_mcode_image (VMS8_MCODE_TYPE_REC, phdr->vms8_pins, vms8m_adrs,  
                                0, image_file, sts);
            if (args->lbl_flags & MK_IMAGE_MUX)
                {
                l_pat_buff->write_vms_mcode_image (VMS8_MCODE_TYPE_REC, phdr->vms8_pins, vms8m_adrs_mux,  
                                MKI_VMS8M_MUX_OFF, image_file, sts);
                }
            }
        }
    //===================================================================================
    //  Write out the final version of the header now.
    //===================================================================================
    set_adr_args (args, phdr);

    image_file.seek(0, sts);
    image_file.write ((VOID *)phdr, sizeof(PM_HEADER));
    image_file.close(sts);

    if (args->lbl_flags & MK_IMAGE_MUX)
        {
        lbl_print(YES, lbl_f, lbl_file, "--\tHead 1: CPA -> First Adr: %06d  Last Adr: %06d \n",phdr->cpm_load_adr, args->cpm_load_adr - 1);
        lbl_print(YES, lbl_f, lbl_file, "--\tHead 2: CPA -> First Adr: %06d  Last Adr: %06d \n",phdr->cpm_load_adr + MKI_CPM_MUX_OFF, args->cpm_load_adr - 1 + MKI_CPM_MUX_OFF);
        }
    else   
        lbl_print(YES, lbl_f, lbl_file, "--\tCPA -> First Adr: %06d  Last Adr: %06d \n",phdr->cpm_load_adr, args->cpm_load_adr - 1);

    if (phdr->dpm_required)
        {
        if (args->lbl_flags & MK_IMAGE_MUX)
            {
            lbl_print(YES, lbl_f, lbl_file, "--\tHead 1: DPA -> First Adr: %08d  Last Adr: %08d \n",phdr->dpm_load_adr, args->dpm_load_adr - 1);
            lbl_print(YES, lbl_f, lbl_file, "--\tHead 2: DPA -> First Adr: %08d  Last Adr: %08d \n",phdr->dpm_load_adr + MKI_DPM_MUX_OFF, args->dpm_load_adr - 1 + MKI_DPM_MUX_OFF);
            }
        else   
            lbl_print(YES, lbl_f, lbl_file, "--\tDPA -> First Adr: %08d  Last Adr: %08d \n",phdr->dpm_load_adr, args->dpm_load_adr - 1);
        }
    lbl_print(YES, lbl_f, lbl_file, "\n");
    }

/*-h- VOID  dump_image(fname, flag)
 *
 *  TEXT    *fname;     - Ptr to filename
 *  LWORD    flag;      - BITMAPPED DUMP OPTIONS
 *
 *  Dumps the contents of a pattern image file in readable format
 *
 */
    
VOID dump_image (TEXT *fname, LWORD flag)
    {
    PM_HEADER *ifile, image;
    STS         sts;
    WORD        acm_data_len;
    WORD        wcm_data_len;
    WORD        wcm_side_len;
    WORD        wcm_num;
    WORD        wcm_index;
    REC_HEADER  rec_hdr;
    MCODE_HDR   mcode_hdr;
    DATA_HEAD   data_hdr;
    LWORD       num_vect;
    WORD        spg_pins[NO_SPG_PINS];
    WORD        vms_pins[NO_DSP_PINS];
    SPG_UCODE_ENTRY   spg_data;
    VMS20_UCODE_ENTRY   vms20_data;
    VMS8_UCODE_ENTRY   vms8_data;
    WORD        num_chans;
    LWORD       num_blks;
    INPUT_BLOCK     *ib;
    BLK_USE         *bu;
    VMS8_MBLOCK     *mb;

    TEXT        dir_name[MAX_PNAME];
    TEXT        in_name[MAX_PNAME];
    TEXT        buffer[2048];
    TEXT       *b_ptr;
    F_STRM      im_file;
    LWORD       cntr;
    WORD        pins;
    LWORD       adr_cntr;
    WORD        addr;
    WORD        loop_val, loop_cnt;
    WORD        mux_offset;


    if (file_exist(fname))
        {
        in_name[0] ='\0';
        strcat( in_name, fname);
        }
    else
        {
        led_print("Cannot find image file '%s'.\n",fname);
        dir_name[0] = '\0';
        strcat( dir_name, fname);
        if (flag & DP_MUX)
            strcat( dir_name, ".ptnm" );
        else
            strcat( dir_name, ".ptn" );
    
        if (file_exist(dir_name))
            {
            in_name[0] ='\0';
            strcat( in_name, dir_name);
            }
        else
            {
            led_print("Cannot find image file '%s'.\n",dir_name);
            dir_name[0] = '\0';
            if (cur_mod)
                {
                ltxDirname( dir_name, cur_mod->path);
                strcat( dir_name, leafname(fname) );
                }
            else
                strcat( dir_name, fname);
                       
            in_name[0] ='\0';
            strcat( in_name, dir_name);          
            if (flag & DP_MUX)
                strcat( in_name, ".ptnm" );
            else
                strcat( in_name, ".ptn" );

            if (!(file_exist(in_name)))
                {
                led_print("Cannot find image file '%s'. Exiting...\n",in_name);
                return;
                }
            }   
        }

    led_print("Dumping pattern image from %s\n",in_name);

    im_file.open(in_name, "r", sts);
    CHECK_STS;
 
    ifile = &image;     /* Leave the header on the stack since it's temporary */

    im_file.read_data((VOID *)ifile, sizeof(PM_HEADER), sts, YES);
    if (!sts.ok())
        {
        led_print ("Couldn't read header in image, exiting\n");
        im_file.close(sts);
        return;
        }

    if (flag & DP_HDR)
        d_print_image_hdr(ifile);
    else 
        d_print_user_hdr(ifile);

    b_ptr = buffer;

    loop_val = (ifile->flags & PMGR_MUXED_IMAGE) ? 1: 0;

    /*
     * Read in the WCM data.
     */
    wcm_num = (WORD)(ifile->number_wcm_entries);// + ifile->number_shd_wcm);
    loop_cnt = loop_val;
    // 
    // The do loop will have the wcm printed twice for MUX'd images and only once 
    //  for regular or non-MUX'd images
    //
    do
        {
        im_file.read_data((VOID *)&wcm_data_len, sizeof(WORD), sts, YES);
        if (!sts.ok())
            {
            led_print ("FAILED: wcm_data_len read, exiting\n");
            im_file.close(sts);
            return;
            }
        wcm_side_len = wcm_data_len / 2;    // Each side is 1/2 the data length
        mux_offset = loop_val * (1 - loop_cnt) * MKI_WCA_MUX_OFF;
        //
        // Total # of wcm's is number_wcm_entries + number_shd_wcm 
        //  This is becuse each shd is -2- adrs, and number_wcm_entries includes
        //  the number of shd, so adding the number of shd to it effectively doubles
        //  the number of adrs due to shd which is EXACTLY what is needed.
        // 
        if (wcm_num)
            {
            /*
             * First Data A
             */
            if (flag & DP_WCM)
                {
                if (loop_val)
                    debug_pf("HEAD %d:", 1 + (1 - loop_cnt));
                d_print_wdata_image(NULL, (LWORD) NULL, (WORD) NULL, "WCM Data for A side of pin:");
                }
            adr_cntr = ifile->wcm_load_adr + mux_offset;
            if ((ifile->number_shd_wcm) && ((adr_cntr & 0x01) == 0x01))
                adr_cntr++;
            for (cntr = wcm_num ; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data((VOID *)&addr, sizeof(WORD), sts, YES);
                if ((LWORD)addr != adr_cntr)
                    debug_pf("***");
                else
                    debug_pf("---");
    
                im_file.read_data((VOID *)b_ptr, wcm_side_len, sts);
                if ((flag & DP_WCM) && sts.ok())
                    d_print_wdata_image((WORD *)b_ptr, (LWORD)addr, wcm_side_len, NULL);
                }
            /*
             * Then  Data B
             */
            if (flag & DP_WCM)
                {
                if (loop_val)
                    debug_pf("HEAD %d:", 1 + (1 - loop_cnt));
                d_print_wdata_image(NULL, (LWORD) NULL, (WORD) NULL, "WCM Data for B side of pin:");
                }
            adr_cntr = ifile->wcm_load_adr + mux_offset;
            if ((ifile->number_shd_wcm) && ((adr_cntr & 0x01) == 0x01))
                adr_cntr++;
            for (cntr = wcm_num ; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data((VOID *)&addr, sizeof(WORD), sts, YES);
                if ((LWORD)addr != adr_cntr)
                    debug_pf("***");
                else
                    debug_pf("---");
    
                im_file.read_data((VOID *)b_ptr, wcm_side_len, sts);
                if ((flag & DP_WCM) && sts.ok())
                    d_print_wdata_image((WORD *)b_ptr, (LWORD)addr, wcm_side_len, NULL);
                }
            
            }
        //===============================================================================
        //        Read in the Teach/Learn data.
        //===============================================================================
        acm_data_len = image.formatter_boards[0] * sizeof (WORD);
        if (wcm_num)
            {
            if (flag & DP_WTL)
                {
                if (loop_val)
                    debug_pf("HEAD %d:", 1 + (1 - loop_cnt));
                d_print_wdata_image(NULL, (LWORD) NULL, (WORD) NULL, "Teach/Learn data");
                }
            for (cntr = wcm_num ; cntr; adr_cntr++, cntr--)
                {
                im_file.read_data((VOID *)&addr, sizeof(WORD), sts, YES);
                im_file.read_data((VOID *)&wcm_index, sizeof(WORD), sts, YES);
                im_file.read_data((VOID *)b_ptr, acm_data_len, sts);

                if ((flag & DP_WTL) && sts.ok())
                    d_print_wdata_image((WORD *)b_ptr, (LWORD)addr, acm_data_len, NULL);
                }
            }    
        if (!sts.ok())
            {
            led_print ("FAILED: WCM, exiting\n");
            im_file.close(sts);
            return;
            }
        } while (loop_cnt--);

    //===================================================================================
    //        Read in the CPM data.
    //===================================================================================

    if (ifile->cpm_required)
        {
        /*
         * First Data A
         */
        im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
        im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
        if (flag & DP_CTRL)
            d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "CPM Data for A side of pin:");
        pins = (WORD)(data_hdr.data_size * sizeof(WORD));
        adr_cntr = ifile->cpm_load_adr;
        for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
            {
            im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
            if ((flag & DP_CTRL) && sts.ok())
                 d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
            }
        /*
         * Then  Data B
         */
        im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
        im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
        if (flag & DP_CTRL)
            d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "CPM Data for B side of pin:");
        pins = (WORD)(data_hdr.data_size * sizeof(WORD));
        adr_cntr = ifile->cpm_load_adr;
        for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
            {
            im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
            if ((flag & DP_CTRL) && sts.ok())
                d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
            }
        if ((!sts.ok()) || (rec_hdr.rec_type != CPM_DATA_TYPE_REC))
            {
            led_print ("FAILED: CPM Data, exiting\n");
            im_file.close(sts);
            return;
            }
        /*
         * Then  SSD Drive
         */
        if (ifile->number_ssd_drv)
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
            if (flag & DP_CTRL)
                d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "CPM SSD Drive Data:");
            pins = (WORD)(data_hdr.data_size * sizeof(WORD));
            adr_cntr = ifile->cpm_load_adr;
            for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
                if ((flag & DP_CTRL) && sts.ok())
                    d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
                }
            if ((!sts.ok()) || (rec_hdr.rec_type != SSD_DRV_TYPE_REC))
                {
                led_print ("FAILED: CPM SSD Drive, exiting\n");
                im_file.close(sts);
                return;
                }
            }
        /*
         * Then  SSD Compare
         */
        if (ifile->number_ssd_cmp)
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
            if (flag & DP_CTRL)
                d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "CPM SSD Compare Data:");
            pins = (WORD)(data_hdr.data_size * sizeof(WORD));
            adr_cntr = ifile->cpm_load_adr;
            for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
                if ((flag & DP_CTRL) && sts.ok())
                    d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
                }
            if ((!sts.ok()) || (rec_hdr.rec_type != SSD_CMP_TYPE_REC))
                {
                led_print ("FAILED: CPM SSD Compare, exiting\n");
                im_file.close(sts);
                return;
                }
            }
        /*
         * Then  SSD Record
         */
        if (ifile->number_ssd_rec)
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
            if (flag & DP_CTRL)
                d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "CPM SSD Record Data:");
            pins = (WORD)(data_hdr.data_size * sizeof(WORD));
            adr_cntr = ifile->cpm_load_adr;
            for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
                if ((flag & DP_CTRL) && sts.ok())
                    d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
                }
            if ((!sts.ok()) || (rec_hdr.rec_type != SSD_REC_TYPE_REC))
                {
                led_print ("FAILED: CPM SSD Record, exiting\n");
                im_file.close(sts);
                return;
                }
            }
        }   
    //===================================================================================
    //        Read in the DPM data.
    //===================================================================================
    if (ifile->dpm_required)
        {
        if (ifile->flags & (PMGR_LOAD_DPM_A | PMGR_LOAD_DPM_CROSS))
            {
            /*
             * First Data A
             */
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
            pins = (WORD)(data_hdr.data_size * sizeof(WORD));
            if (flag & DP_DATA)
                d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "DPM Data for A side of pin:");
            adr_cntr = ifile->dpm_load_adr;
            for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
                if ((flag & DP_DATA) && sts.ok())
                     d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
                }
            }
        if (ifile->flags & (PMGR_LOAD_DPM_B | PMGR_LOAD_DPM_CROSS))
            {
            /*
             * Then  Data B
             */
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&data_hdr, sizeof(DATA_HEAD), sts, YES);
            if (flag & DP_DATA)
                d_print_bdata_image(NULL, (LWORD) NULL, (WORD) NULL, "DPM Data for B side of pin:");
            pins = (WORD)(data_hdr.data_size * sizeof(WORD));
            adr_cntr = ifile->dpm_load_adr;
            for (cntr = data_hdr.num_vect; cntr && sts.ok(); adr_cntr++, cntr--)
                {
                im_file.read_data(b_ptr, data_hdr.data_size * sizeof(WORD), sts, YES);
                if ((flag & DP_DATA) && sts.ok())
                    d_print_bdata_image( (BYTE *)b_ptr, adr_cntr, pins, NULL);
                }
            if ((!sts.ok()) || (rec_hdr.rec_type != DPM_DATA_TYPE_REC))
                {
                led_print ("FAILED: DPM Data, exiting\n");
                im_file.close(sts);
                return;
                }
            }   
        }
    //===================================================================================
    //        Read in the CPM microcode
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        if (ifile->cpm_required)
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&num_vect, sizeof(LWORD), sts, YES);
            if (flag & DP_CTRL_CD)
                {
                if (loop_val)
                    debug_pf("HEAD %d:", 1 + (1 - loop_cnt));
                d_print_ccode_image(NULL);
                }
            for (cntr = num_vect; cntr && sts.ok(); cntr--)
                {
                im_file.read_data(b_ptr, sizeof(CPM_UCODE_ENTRY), sts, YES);
                if ((flag & DP_CTRL_CD) && sts.ok())
                    d_print_ccode_image((CPM_UCODE_ENTRY *)b_ptr);
                }
            if ((!sts.ok()) || (rec_hdr.rec_type != CPM_MCODE_TYPE_REC))
                {
                led_print ("FAILED: CPM Microcode, exiting\n");
                im_file.close(sts);
                return;
                }
            }   
        } while (loop_cnt--);
    //###################################################################################
    //        If there's no CPM required then we're done
    //###################################################################################
    if (!ifile->cpm_required)
        {
        im_file.close (sts);
        return;
        }
    //===================================================================================
    //        Read in the DPM microcode
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        if (ifile->dpm_required)
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&num_vect, sizeof(LWORD), sts, YES);
            if (flag & DP_DATA_CD)
                {
                if (loop_val)
                    debug_pf("HEAD %d:", 1 + (1 - loop_cnt));
                d_print_dcode_image(NULL);
                }
            for (cntr = num_vect; cntr && sts.ok(); cntr--)
                {
                im_file.read_data(b_ptr, sizeof(DPM_UCODE_ENTRY), sts, YES);
                if ((flag & DP_DATA_CD) && sts.ok())
                    d_print_dcode_image((DPM_UCODE_ENTRY *)b_ptr);
                }
            if ((!sts.ok()) || (rec_hdr.rec_type != DPM_MCODE_TYPE_REC))
                {
                led_print ("FAILED: DPM Microcode, exiting\n");
                im_file.close(sts);
                return;
                }
            }   
        } while (loop_cnt--);

    //===================================================================================
    //        Read in the SPGS microcode
    //===================================================================================

    if (ifile->spgs_pins[0])
        {
        im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
        im_file.read_data (&mcode_hdr, sizeof(MCODE_HDR), sts, YES);
        if ((!sts.ok()) || (rec_hdr.rec_type != SPGS_MCODE_TYPE_REC))
            {
            led_print ("FAILED: SPGS Microcode, exiting\n");
            im_file.close(sts);
            return;
            }
        led_print ("SPGS Microcode section %d vectors & %d channels\n",
                                          mcode_hdr.num_cpm_vect, mcode_hdr.num_chans);

        im_file.read_data (spg_pins, mcode_hdr.num_chans * sizeof(WORD), sts, YES);

      //Print out the list of channels
        led_print ("SPGS CHANS: ");
        for (INT i = 0; i < mcode_hdr.num_chans; i++)
            {
            led_print ("%d ", spg_pins[i]);
            }
        led_print ("\n");

        for (INT nc = 0; nc < mcode_hdr.num_chans; nc++)   //For each channel in list
            {
            d_print_spgscode_image(spg_pins[nc], NULL);
            for (INT j = 0; j < (int) mcode_hdr.num_cpm_vect; j++)
                {
                im_file.read_data (&spg_data, sizeof(SPG_UCODE_ENTRY), sts, YES);
                if (!sts.ok())
                    {
                    led_print ("FAILED: SPGS Microcode, exiting\n");
                    im_file.close(sts);
                    return;
                    }
              //NOTE: The casting on the spg_data is due to prototype problems in dp_debug.h
                d_print_spgscode_image(spg_pins[nc], &spg_data);
                }
            }
        }
    //===================================================================================
    //        Read in the SPGR microcode
    //===================================================================================

    if (ifile->spgr_pins[0])
        {
        im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
        im_file.read_data (&mcode_hdr, sizeof(MCODE_HDR), sts, YES);
        if ((!sts.ok()) || (rec_hdr.rec_type != SPGR_MCODE_TYPE_REC))
            {
            led_print ("FAILED: SPGR Microcode, exiting\n");
            im_file.close(sts);
            return;
            }
        led_print ("SPGR Microcode section %d vectors & %d channels\n",
                                          mcode_hdr.num_cpm_vect, mcode_hdr.num_chans);

        im_file.read_data (spg_pins, mcode_hdr.num_chans * sizeof(WORD), sts, YES);

      //Print out the list of channels
        led_print ("SPGR CHANS: ");
        for (INT i = 0; i < mcode_hdr.num_chans; i++)
            {
            led_print ("%d ", spg_pins[i]);
            }
        led_print ("\n");

        for (INT nc = 0; nc < mcode_hdr.num_chans; nc++)   //For each channel in list
            {
            d_print_spgscode_image(spg_pins[nc], NULL);
            for (INT j = 0; j < (int)mcode_hdr.num_cpm_vect; j++)
                {
                im_file.read_data (&spg_data, sizeof(SPG_UCODE_ENTRY), sts, YES);
                if (!sts.ok())
                    {
                    led_print ("FAILED: SPGR Microcode, exiting\n");
                    im_file.close(sts);
                    return;
                    }
              //NOTE: The casting on the spg_data is due to prototype problems in dp_debug.h
                d_print_spgrcode_image(spg_pins[nc], &spg_data);
                }
            }
        }

    //===================================================================================
    //        Read in the VMS8 input blocks
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        LWORD blk_size = 0;
        if (ifile->vms8_pins[0] != 0)    // If there are ANY vms8 pins
            {  //--- even if there are pins there may be no input blocks
            for (cntr = 1; cntr <= ifile->vms8_pins[0]; cntr++)
                {
                INT l_pins = ifile->vms8_pins[cntr];
                blk_size += ifile->vms8_input_size[l_pins-1];
                }
            if (blk_size)
                {
                im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
                im_file.read_data (&num_chans, sizeof(WORD), sts, YES);
                if ((!sts.ok()) || (rec_hdr.rec_type != VMS8_IBLK_TBL_TYPE_REC))
                    {
                    led_print ("FAILED: VMS8 input blocks, exiting\n");
                    im_file.close(sts);
                    return;
                    }
                for (INT nc = 0; nc < num_chans; nc++)
                    {
                    im_file.read_data (&num_blks, sizeof(LWORD), sts, YES);
                    ib = new INPUT_BLOCK;
                    bu = new BLK_USE;
                    for (INT nb = 0; nb < (int)num_blks; nb++)
                        {
                        im_file.read_data (&addr, sizeof(WORD), sts, YES);
                        led_print ("------> Load Address: %08X <----------\n", addr);
                        bu->read_use_obj_entry (im_file, sts);
                        ib->read_image (im_file, sts);
                        ib->print(strm_stdout);
                        }
                    delete (bu);
                    delete (ib);
                    }
                }
            }   
        } while (loop_cnt--);

    //===================================================================================
    //        Read in the VMS8 measure blocks
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        if (ifile->vms8_pins[0] != 0)    // If there are ANY vms8 pins
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&num_chans, sizeof(WORD), sts, YES);
            if ((!sts.ok()) || (rec_hdr.rec_type != VMS8_MSR_BLK_TYPE_REC))
                {
                led_print ("FAILED: VMS8 input blocks, exiting\n");
                im_file.close(sts);
                return;
                }
            for (INT nc = 0; nc < num_chans; nc++)
                {
                im_file.read_data (&num_blks, sizeof(LWORD), sts, YES);
                mb = new VMS8_MBLOCK;
                bu = new BLK_USE;
                for (INT nb = 0; nb < (int)num_blks; nb++)
                    {
                    im_file.read_data (&addr, sizeof(WORD), sts, YES);
                    led_print ("------> Load Address: %08X <----------\n", addr);
                    bu->read_use_obj_entry (im_file, sts);
                    mb->read_image (im_file, sts);
                    mb->print(strm_stdout);
                    }
                delete (bu);
                delete (mb);
                }
            }   
        } while (loop_cnt--);

    //===================================================================================
    //        Read in the VMS20 input blocks
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        LWORD blk_size = 0;
        if (ifile->vms20_pins[0] != 0)    // If there are ANY vms20 pins
            {   //--- even if there are pins there may be no input blocks
            for (cntr = 1; cntr <= ifile->vms20_pins[0]; cntr++)
                {
                INT l_pins = ifile->vms20_pins[cntr];
                blk_size += ifile->vms20_input_size[l_pins-1];
                }
            if (blk_size)
                {
                im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
                im_file.read_data (&num_chans, sizeof(WORD), sts, YES);
                if ((!sts.ok()) || (rec_hdr.rec_type != VMS20_IBLK_TBL_TYPE_REC))
                    {
                    led_print ("FAILED: VMS20 input blocks, exiting\n");
                    im_file.close(sts);
                    return;
                    }
                for (INT nc = 0; nc < num_chans; nc++)
                    {
                    im_file.read_data (&num_blks, sizeof(LWORD), sts, YES);
                    ib = new INPUT_BLOCK;
                    bu = new BLK_USE;
                    for (INT nb = 0; nb < (int)num_blks; nb++)
                        {
                        im_file.read_data (&addr, sizeof(WORD), sts, YES);
                        led_print ("------> Load Address: %08X <----------\n", addr);
                        bu->read_use_obj_entry (im_file, sts);
                        ib->read_image (im_file, sts);
                        ib->print(strm_stdout);
                        }
                    delete (bu);
                    delete (ib);
                    }
                }
            }   
        } while (loop_cnt--);
    //===================================================================================
    //        Read in the VMS20 ucode blocks
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        if (ifile->vms20_pins[0])
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&mcode_hdr, sizeof(MCODE_HDR), sts, YES);
            if ((!sts.ok()) || (rec_hdr.rec_type != VMS20_MCODE_TYPE_REC))
                {
                led_print ("FAILED: VMS20 Microcode, exiting\n");
                im_file.close(sts);
                return;
                }
            led_print ("VMS20 Microcode section %d vectors & %d channels\n",
                                              mcode_hdr.num_cpm_vect, mcode_hdr.num_chans);
    
            im_file.read_data (vms_pins, mcode_hdr.num_chans * sizeof(WORD), sts, YES);
    
          //Print out the list of channels
            led_print ("VMS20 CHANS: ");
            for (INT i = 0; i < mcode_hdr.num_chans; i++)
                {
                led_print ("%d ", vms_pins[i]);
                }
            led_print ("\n");
    
            for (INT nc = 0; nc < mcode_hdr.num_chans; nc++)   //For each channel in list
                {
                d_print_dspcode_image(vms_pins[nc], NULL);
                for (INT j = 0; j < (int) mcode_hdr.num_cpm_vect; j++)
                    {
                    im_file.read_data (&vms20_data, sizeof(VMS20_UCODE_ENTRY), sts, YES);
                    if (!sts.ok())
                        {
                        led_print ("FAILED: VMS20 Microcode, exiting\n");
                        im_file.close(sts);
                        return;
                        }
                    d_print_dspcode_image(vms_pins[nc], &vms20_data);
                    }
                }
            }
        } while (loop_cnt--);

    //===================================================================================
    //        Read in the VMS8 ucode blocks
    //===================================================================================

    loop_cnt = loop_val;
    do
        {
        if (ifile->vms8_pins[0])
            {
            im_file.read_data (&rec_hdr, sizeof(REC_HEADER), sts, YES);
            im_file.read_data (&mcode_hdr, sizeof(MCODE_HDR), sts, YES);
            if ((!sts.ok()) || (rec_hdr.rec_type != VMS8_MCODE_TYPE_REC))
                {
                led_print ("FAILED: VMS8 Microcode, exiting\n");
                im_file.close(sts);
                return;
                }
            led_print ("VMS8 Microcode section %d vectors & %d channels\n",
                                              mcode_hdr.num_cpm_vect, mcode_hdr.num_chans);
    
            im_file.read_data (vms_pins, mcode_hdr.num_chans * sizeof(WORD), sts, YES);
    
          //Print out the list of channels
            led_print ("VMS8 CHANS: ");
            for (INT i = 0; i < mcode_hdr.num_chans; i++)
                {
                led_print ("%d ", vms_pins[i]);
                }
            led_print ("\n");
    
            for (INT nc = 0; nc < mcode_hdr.num_chans; nc++)   //For each channel in list
                {
                d_print_vms8code_image(spg_pins[nc], NULL);
                for (INT j = 0; j < (int)mcode_hdr.num_cpm_vect; j++)
                    {
                    im_file.read_data (&vms8_data, sizeof(VMS8_UCODE_ENTRY), sts, YES);
                    if (!sts.ok())
                        {
                        led_print ("FAILED: VMS8 Microcode, exiting\n");
                        im_file.close(sts);
                        return;
                        }
                    d_print_vms8code_image(vms_pins[nc], &vms8_data);
                    }
                }
            }
        im_file.close (sts);
        } while (loop_cnt--);
    }


