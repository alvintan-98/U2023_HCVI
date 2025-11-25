/* 
 *  object_file.cxx  --  pattern object file creating
 * 
 *  For structures and formats used in pattern module object files 
 *  see include/object_file.hxx
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-06-24    rfw     SPR-8897 - Needed to check to see if pattern object sym existed. 
 *                      If not, then we have a bad pattern format, return to led with error
 *                      code set.
 *  96-04-26    rfw     Removed references to obsolete ssd_blk_modified to
 *                      fix SPR 8683
 *  96-03-14    Ken     SPR 5584 - Fix rpt counts of < 2
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  05-22-95    Ken     Added init of pm_header struct for non-pattern modules.
 *  02-09-95    Ken     Removed the type extensions .tp and .pmod when creating .po 
 *                          .vti, and .pvti filenames.
 *  11-30-94    Leo     Changed make_source_stamps to use get_dsp_file_name
 *                      which doesnt follow the link [SPR 6090], see
 *                      object_file.hxx for more info. 
 * 
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  19-May-94   alb     fixed another gnu warning in SRC_STAMP_CXX::dump 
 *  16-May-94	bsa	Fixed some minor stuff that made the gnu compiler
 *			complain.
 *  05-09-94    Ken     Fixed a another problem loading/saving after editing 
 *			a define vms added ssdp record blocks.
 *  03-14-94    Ken     Fixed a problem loading/saving after editing a define vms
 *                          function  [SPR 5109]
 *  02-25-94    alski   Added include of <sys/types.h> for <sys/stat.h>.
 *  02-17-94    Leo     Removed the obsolete version of write_pattern_data.
 *  02-14-94    alski   Added some love from Cupid and some parenthesis around
 *                      PAT_BUFF::dsp_channels()s chan_list refernces for the
 *                      Sun.
 *  02-04-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  01-27-94    judd    Unlined SRC_STAMP_CXX::dump.
#include <util/ltx_trans_path.h>
 *                      Commented out unnecessary #includes.
 *  11-23-93    Ken     SSDP record size was calculated wrong.
 *  08-23-93    Ken     Incr load of patterns with only ssdp pins is fixed.
 *  08-23-93    Ken     Patch locations were wrong for patterns with only SSDP pins
 *  08-23-93    jhp     Cleared pm_header.flags during fill_tc_globals
 *  08-20-93    Ken     Fixed problem with DPM incremental record size calculation 
 *  08-19-93    alb     write_pattern_data (version that writes to object files):
 *                      do not write cpm/dpm data if no valid header.  Can't
 *                      get valid data offset info in this case.  Correct
 *                      error in write_cpm_mcode: testing of 0 vector case.
 *  08-04-93    Ken     Fixed problem with DPM offset calculation that always wrote
 *                          a DPM record.
 *                      If there is no CPM data to send, still update the label offsets.
 *  07-30-93    Ken     Fixed calculation of ssd pattern block sizes... no longer
 *                          based on the differences of offsets
 *  07-30-93    Ken     Check for null acm record was incorrrect
 *  07-28-93    Ken     Fixed it so that null ssd records are not sent
 *                      Fixed incr ssd loads
 *  07-26-93    jhp     Changed PAT_BUFF::dsp_channels() and PAT_INFO::process_dsps()
 *                      to check for a null pat_hdr pointer
 *  07-21-93    JHP     chortle!! fixed return bug
 *  07-20-93    Ken     Added ssd capability
 *  07-15-93    JHP     Added check for incompatible object files
 *  06-08-93    JHP     Added debug_write_timing and a number of related
 *                      conditional timing printouts.  Cleaned up some code
 *                      and optimized writing object files.
 *  05-26-93    JHP     Changed incremental loading of vms and spg ucode to
 *                      use an lword address rather than a word address.  This
 *                      is more compatible with other incremental loads
 *  05-13-93    JHP     Added incr_load_dsp_mcode().  Changed the various load
 *                      routines to use it. Changed VMS8 measure blocks to be
 *                      written out as blocks and not as ucode
 *  05-11-93    alb     create_po_file: changed construction of pvti filename
 *                      so it's always written to current working directory
 *                      which is where .vti files are now written
 *  04-15-93    alb     corrected error in write_pattern_data, omitted
 *                      setting of local 'this_offset' in one case
 *  04-08-93    alb     changes to support dsp lib stamp in object files:
 *                      - make_source_stamps:  called set_dsp_lib_src()
 *  04-09-93    jhp     Changed incremental loading of wcm to only mark wcm as 
 *                      loaded after acm is loaded (because acm loading depend 
 *                      on the wcm new_list.
 *  04-05-93    alb     increase robustness when writing pattern with severe error
 *                      (no define dp header statement, all vectors bold):
 *                      write_chan_list: return if pins == 0
 *                      write_ucode_iist: return if ucode == 0
 *                      dsp_channels: if ucode == 0 return 0
 *  03-24-93    Ken     Moved the updating of label offsets from write_dpm_ucode
 *                      to write_dpm_data since the label table is written before
 *                      the dpm ucode!
 *  03-19-93    JHP     Changed the calls for writing input and output blocks 
 *                      for vms and spg to make them more generic.  Added 
 *                      incremental load for vms input and output blocks.
 *                      Changed users of OBLK_ENTRY and IBLK_ENTRY to use the 
 *                      new base class BLK_ENTRY (where appropriate). Added 
 *                      loading of the wcm table max index.
 *  03-03-93    Ken     Changed record size in incr_load_cpm_mcode & incr_load_dpm_mcode
 *                       to account for the address LWORD preceding the data.
 *  02-25-92    alb     defined check_no_data() and called it in 
 *                      write_pattern_data; defined DONT_WRITE_ERRORS and
 *                      set up conditional compilation of checking for
 *                      statement errors
 *  12-3-92     alb     changed spelling of param 1 of write_pattern_header
 *                      and spelling of pat_hdr variable in write_pattern
 *                      (changed to patt_hdr)
 *  12-1-92     alb     changed tests for pattern module environment section
 *                      from pat_no == 1 to PAT_INFO::is_module().
 *  11-12-92    alb     Changed sources of file names in  make_source_stamps
 *  11-06-92    alb     Added flag argument to create_po_file and changed to use
 *                      filename methods of PMOD_BUFF
 *  03-06-92    JHP     Restructured to support reading object files and  
 *                      incremental load
 *  03-05-92    Ken     Added new & restore pat state
 *  03-03-92    Ken     Added vms8 measure records
 *  02-11-92    Ken     Fixed bug in channel writing to object file (write_dsp_mcode)
 *  01-24-92    Ken     Added "define spgr/s block" statements
 *                          Fixed problem with input block objects
 *  12-16-91    JHP     Changed f_strm to strm
 *  12-13-91    Ken     Fixed problem where label values were not set when writing ucode
 *  11-22-91    Ken     Fixed WCM & ACM object creation
 *  15-Aug-91   EYM     Created 
 */ 
 
#include "include/ltx_std.h" 
#include <time.h>    
#include <sys/types.h>
#include <sys/stat.h>    
#include "include/version.h"
#include "include/ltx2_error.h"

//#include "include/base.h"                            
#include "include/list.hxx" 
#include "include/pmod_buff.hxx" 
#include "include/cpm_vector.hxx" 
#include "include/dpm_vector.hxx" 
#include "include/io_blk_entry.hxx"
#include "include/psym.hxx"  
#include "include/psym_dsp.hxx"  
#include "include/vms20.hxx"  
#include "include/vms8.hxx"  
#include "include/spg.hxx"  
#include "include/object_file.hxx" 
#include "include/patrn_defs.h" 
#include "include/pat_info.hxx" 
#include "include/filename.hxx"
//#include "include/cal.h"
#include "include/cedsubs.h"

#define CHECK_STS   if(!sts.ok()) return

IMPORT (main)       BOOL            debug_sq;
IMPORT (main)       BOOL            cmf_test;
IMPORT (pat_buff)   BOOL            debug_write_timing;

extern  TEXT        filename[];

// uncomment following line to omit writing of statements with errors

//#define DONT_WRITE_ERRORS


/*-h-   SRC_STAMP_CXX::SRC_STAMP_CXX (TEXT *pathname)
 *
 *  Leo moved from object_file.hxx when fixing spr 6090.
 */

SRC_STAMP_CXX::SRC_STAMP_CXX (TEXT *pathname)
    {
    FILENAME tmp;
    STS sts;
    struct stat  src_stat; 
    strcpy (link,pathname);
    tmp = link; 
    path[0] = EOS;
    if (!(strcmp (pathname, NO_PATH)))
        strcpy (path, pathname);
    else   
        tmp.full_path(path,sts);
    if (!sts.ok())
        return;
    if (strcmp (pathname, NO_PATH) != 0) 
        {
        ltx_stat(path, &src_stat);            
        modif_date = src_stat.st_mtime;
        }
    }

/*-h-   VOID check_no_data (this_offset, member)
 *      LCOUNT this_offset      -- current offset in object file
 *      LCOUNT *member          -- address of a member of pat_hdr_rec struct
 *
 *  Assigns the value NO_DATA_WRITTEN to a header member storing an offset
 *  of a data item which was not written to the pattern object file.
 *  This routine is called in write_pattern_data() below. 
 */

PRIVATE VOID check_no_data (LCOUNT this_offset, LCOUNT *member)
    {
    PRIVATE LCOUNT last_offset;

    if (!member)   // pass NULL to initialize the static
        {
        last_offset = this_offset;
        return;
        } 

    if (this_offset == last_offset)
        *member = NO_DATA_WRITTEN;
    else
        last_offset = this_offset;
    }


/*-h-   VOID PMOD_BUFF::create_po_file(file_type, sts) 
 *                               
 *  WORD    file_type  -- determines extension to use for object files
 *                        value is PB_ED_FLAGS or PB_VTI_FLAGS  (include/tp.h)
 *  STS    &sts - returned status
 *  
 *  Creates an object file for a pattern module 
*/
VOID PMOD_BUFF::create_po_file(WORD file_type, STS &sts) 
    {
    LCOUNT          index;                     
    MOD_HDR_REC     *mod_header_ptr;
    PAT_BUFF        *pattern;
    PAT_HDRP_LIST   pat_hdr_list;
    PAT_STATE       pstate;
    TEXT            *obj_name;
    FILENAME        &program_name = prog_info->program_name();
    FILENAME        tmp; 
    char            buf[MAXPATHLEN];

    if (debug_write_timing)
        print_time ("create_po_file: start\n");

    new_pat_state (pstate);

  //create the object file in the program directory with extension appropriate for
  // creating from debugger, or during make and -batch 

    switch (file_type)
        {
        case PB_ED_FLAGS:
            // file name has full path of Cadence source with .po extension            obj_name = debugger_obj_file_name (program_name);
            obj_name = debugger_obj_file_name (program_name);
            tmp = obj_name;
            if (tmp.is_link())
                {
                 tmp.del (sts);
                 CHECK_STS;
                }
            break; 

        case PB_VTI_FLAGS:
            // file name has "." implied as directory name with .pvti extension
            obj_name = vti_leaf_name (buf);
            tmp = obj_name;
            // uncomment following code if debugger-style object files are to
            // be replaced with links to vti-style object files created here.
            // As a result, the links will have no link targets if the
            // vti file is moved along with its corresponding object files.

            // FILENAME tmp1 = debugger_obj_file_name (program_name);
            // if (tmp1.exists())
            //      {
            //      tmp1.del ();
            //      tmp1.make_link (obj_name);
            //      }
            break;
        default:
            sts.error (STS_ERROR, "create_po_file: unknown value for file_type: %0d",
                                   file_type);
            return;
        }
        
    obj.open (obj_name, "w", sts);   
    CHECK_STS;

    if (debug_write_timing)
        print_time ("create_po_file: object file %s open\n", obj_name);

    mod_header_ptr = create_mod_header(); //create and write module header
    write_mod_header(mod_header_ptr, sts);
    CHECK_STS;

  //pointers to pattern offset records for later update
    PAT_OFF_LIST &pat_offs_list = mod_header_ptr->pat_offsets;          

  //offset of the record for the module (pattern 1)
    pat_offs_list[0].pat_offset.pat_hdr_offs = obj.offset();            

  //write the module information into pattern 1 (module itself)
    pat_hdr_list.append(write_pattern(obj,sts));                        
    CHECK_STS;

    //write patterns of the module 
    for (pattern = patterns.iterate(), index = 1; pattern; pattern = patterns.next(), index++)
        {
      //update pattern offset in the module header
        pat_offs_list[index].pat_offset.pat_hdr_offs = obj.offset(); 

        PAT_HDR_REC *tmp_pat_hdr = pattern->write_pattern (obj, sts);
        pat_hdr_list.append (tmp_pat_hdr); 
        CHECK_STS;

        if (debug_write_timing)
            print_time ("create_po_file: pattern %s written\n", pattern->name());
        }


  //rewrite mod header and pattern headers into the file
    obj.seek(0, sts);                      //go to the beginning of the object file
    CHECK_STS;
    write_mod_header(mod_header_ptr, sts); //rewrite module header record
    CHECK_STS;

    if (debug_write_timing)
        print_time ("create_po_file: module header rewritten\n");

  //position the file to the beginning of each pattern header and rewrite header record
    for(index = 0; index < pat_offs_list.len(); index++)
        {
        obj.seek(pat_offs_list[index].pat_offset.pat_hdr_offs, sts);
        CHECK_STS;
        write_pattern_header(pat_hdr_list[index], obj, sts);
        CHECK_STS;

        if (debug_write_timing)
            print_time ("create_po_file: pattern_header %d rewritten\n", index);
        }

    obj.close(sts); 
    CHECK_STS;

    if (debug_write_timing)
        print_time ("create_po_file: object file closed\n");

    restore_pat_state (pstate);

    delete (mod_header_ptr);

    if (debug_write_timing)
        print_time ("create_po_file complete\n");
    }
    
/*-h-  LWORD PMOD_BUFF::get_num_module_stmt()
 *
 *  Returns the number of statements in the module
 */
LWORD PMOD_BUFF::get_num_module_stmt()
    {
    LWORD     num_mod_stmt = 0;
    PAT_BUFF *pattern;

    num_mod_stmt = slist.size(); //number of stmt in the module scope

    //number of stmt in patterns scope
    for (pattern = patterns.iterate(); pattern; pattern = patterns.next())
        num_mod_stmt += pattern->slist_size();

    return(num_mod_stmt);
    }         

/*-h-   MOD_HDR_REC *PMOD_BUFF::create_mod_header() 
 * 
 *      Creates the module header;
 *      returns the pointer to a module header record structure.
 */

MOD_HDR_REC *PMOD_BUFF::create_mod_header() 				
    {
    LWORD         pat_offs_len = 0;                   
    MOD_HDR_REC  *mod_hdr_rec;

    mod_hdr_rec = new MOD_HDR_REC;       //create module header record object
    make_source_stamps (mod_hdr_rec);
    mod_hdr_rec->num_mod_stmt = get_num_module_stmt();    
    mod_hdr_rec->num_patterns = patterns.size();
    create_pat_offsets (mod_hdr_rec->pat_offsets);

  //calculate the length of the module header record 
    mod_hdr_rec->calc_rec_len();

    return(mod_hdr_rec);    
    }                            

/*-h-   VOID PMOD_BUFF::create_pat_offsets (PAT_OFF_LIST &off_list)
 * 
 *      PAT_OFF_LIST        &off_list       - list to fill with pattern offsets
 *
 *      Creates the list of pattern offset records
 */

VOID PMOD_BUFF::create_pat_offsets (PAT_OFF_LIST &off_list)
    {        
    PAT_BUFF    *pattern; 

  //empty out the list
    off_list.clear(); 
 
  //create an entry for the module 
    off_list.append (PAT_OFF_REC_CXX (pat_no(), 0, name()));

  //iterate through each pattern in this module
    for (pattern = patterns.iterate(); pattern; pattern = patterns.next()) 
        off_list.append (PAT_OFF_REC_CXX (pattern->pat_no(), 0, pattern->name())); 
    }                               

/*-h-   LWORD PMOD_BUFF::write_mod_header(MOD_HDR_REC *mod_hdr_rec,STS &sts) 
 * 
 *      MOD_HDR_REC     *mod_hdr_rec    - pointer to the module header record  
 *                                        strucure to be written into the obj file
 *      STS             &sts            - returned status
 *  
 *      Writes into the object file the module header record;
 *      returns the number of bytes written.
 */

LWORD PMOD_BUFF::write_mod_header(MOD_HDR_REC *mod_hdr_rec,STS &sts) 				
    {
    mod_hdr_rec->write (obj, sts); 

    return (mod_hdr_rec->length + sizeof (REC_HEADER));
    }

/*-h- BYTE *make_rec_hdr(OBJ_REC_TYPE type, LWORD len, BYTE *ptr ) 
 * 
 *  Puts type and lenght of the object file record
 *  into memory space pointed to by ptr.
 *  Returns the pointer to the next free byte in the space.
 *  
*/
BYTE *make_rec_hdr(OBJ_REC_TYPE type, LWORD len, WORD *ptr) 
    {
    WORD rec_type = type;
   
    *ptr = rec_type;
    ptr++;
    *ptr = *( (WORD *)&len);
    ptr++;
    *ptr = *( (WORD *)&len + 1);
    ptr++;
    return((BYTE *)ptr);
    }                  

/*-h- BYTE *copy_lword(VOID *dest, LWORD *src)
 *
 *   VOID   *dest   - buffer to copy into
 *   LWORD  *src    - long word to copy
 *   
 *   Copies a long word into buffer.
 *   Returns a pointer to next free byte in the buffer
 */
BYTE *copy_lword(VOID *dest, LWORD *src)
    {
    BYTE *into = (BYTE *)dest;
    BYTE *from = (BYTE *)src;

    for(COUNT i = 0; i < 4; *into = *from, into++, from++,i++);
    return(into);
    }


/*-h-   VOID PMOD_BUFF::make_source_stamps (MOD_HDR_REC *mod_hdr_rec) 
 * 
 *      MOD_HDR_REC     *mod_hdr_rec        - module header rec to set the 
 *                                            source stamps in 
 *
 *      Creates record with names and modification dates of pattern module,
 *      program and used modules sources.
 *  
 */
VOID PMOD_BUFF::make_source_stamps (MOD_HDR_REC *mod_hdr_rec) 
	{
    INT     index;

  //set the module and program source stamps
    mod_hdr_rec->set_mod_src (full_path()); 
    mod_hdr_rec->set_program_src (prog_info->program_name().name()); 
    mod_hdr_rec->set_dsp_lib_src (get_dsp_file_name());  

  //set each used module stamp 
    for (index = 0; index < modules.len(); index++)
		{
		if (!(strcmp(modules[index]->name(), NO_PATH)))  /* if path = NO_PATH */
	        mod_hdr_rec->used_mod_src.append (modules[index]->name());
		else
	        mod_hdr_rec->used_mod_src.append (modules[index]->full_path());
		}
	} 

/*-h- COUNT write_rec_hdr(OBJ_REC_TYPE type, LCOUNT len, STRM &obj, STS &sts) 
 * 
 *  OBJ_REC_TYPE  type  - type of the object file record
 *  LCOUNT        len   - length of the record
 *  STRM         &obj   - file to write into
 *  STS          &sts   - returned status
 *  
 *  Writes the type and length of a record into 
 *  the object file. Returns the number of bytes written
*/
COUNT write_rec_hdr(OBJ_REC_TYPE type, LCOUNT len, STRM &obj, STS &sts) 
    {                                                 
    REC_HEADER  rec_header;
    
    rec_header.rec_type = type;
    rec_header.length  = len;

    //write the header
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts);
    CHECK_STS(0);              

    return( sizeof(REC_HEADER));
    }

/*-h-   PAT_HDR_REC *PAT_BUFF::write_pattern(F_STRM &obj, STS &sts) 
 * 
 *      F_STRM   &obj       - the object file to write into
 *      STS    &sts         - returned status
 *  
 *      Creates and writes into the pattern object file
 *      the pattern header followed by the pattern related
 *      information as defined for the file format.
 *      Returns pointer to the pattern header record structure.
 */
PAT_HDR_REC *PAT_BUFF::write_pattern (F_STRM &obj, STS &sts) 
    {
    PAT_HDR_REC  *patt_hdr;
    PAT_STATE   pstate; 

    if (debug_write_timing)
        print_time ("write_pattern start\n");

    new_pat_state (pstate);
                             
    count_symbols();
    fill_tc_globals(sts);    
    patt_hdr = new PAT_HDR_REC;            //create pattern header structure
    patt_hdr->tc_load_length = 0;          //PAT_HDR_REC is a struct NOT a class
    patt_hdr->dsp_file_name_offs = 0; 
    patt_hdr->channels_list_offs = 0; 
    patt_hdr->ucode_list_offs = 0; 
    patt_hdr->wcm_table_offs = 0; 
    patt_hdr->acm_table_offs = 0; 
    patt_hdr->cpm_data_a_offs = 0; 
    patt_hdr->cpm_data_b_offs = 0; 
    patt_hdr->ssd_drv_offs = 0; 
    patt_hdr->ssd_cmp_offs = 0; 
    patt_hdr->ssd_rec_offs = 0; 
    patt_hdr->cpm_microcode_offs = 0; 
    patt_hdr->dpm_data_a_offs = 0; 
    patt_hdr->dpm_data_b_offs = 0; 
    patt_hdr->dpm_microcode_offs = 0; 
    patt_hdr->label_table_offs = 0; 
    patt_hdr->expr_table_offs = 0; 
    patt_hdr->ssd_rec_block_table_offs = 0; 
    patt_hdr->vms20_output_block_table_offs = 0; 
    patt_hdr->vms20_input_block_table_offs = 0; 
    patt_hdr->vms20_mcode_offs = 0; 
    patt_hdr->vms8_output_block_table_offs = 0; 
    patt_hdr->vms8_input_block_table_offs = 0; 
    patt_hdr->vms8_msr_blk_offs = 0; 
    patt_hdr->vms8_mcode_offs = 0; 
    patt_hdr->spgs_mcode_offs = 0; 
    patt_hdr->spgs_output_block_table_offs = 0; 
    patt_hdr->spgr_mcode_offs = 0; 
    patt_hdr->spgr_output_block_table_offs = 0; 
    patt_hdr->sym_tab_offs = 0; 
    patt_hdr->fmt_tab_offs = 0; 
    patt_hdr->txt_offs = 0;

    //copy PAT_INFO.pm_header into PAT_HDR_REC.tc_globals
    patt_hdr->tc_globals = pm_header;
    
    write_pattern_header(patt_hdr, obj, sts); //write hdr into the file
    CHECK_STS(0);
    
    if (!is_module())
        {
        write_pattern_data(patt_hdr,obj, sts);
        CHECK_STS(0);    

        if (debug_write_timing)
            print_time ("write_pattern: pattern data written\n");
        }

  //write the symbol table record 
    patt_hdr->sym_tab_offs = obj.offset();
    write_sym_tbl (obj, sts); 
    if (!sts.ok()) 
        return (NULL); 
    if (debug_write_timing)
        print_time ("write_pattern: symbol table written\n");
 
  //write the format table record 
    patt_hdr->fmt_tab_offs = obj.offset(); 
    write_fmt_tbl (obj, sts); 
    if (!sts.ok()) 
        return (NULL); 
    if (debug_write_timing)
        print_time ("write_pattern: format table written\n");

  //write the text offsets
    patt_hdr->txt_offs = obj.offset();     
    write_pat_text (obj, sts); 
    if (!sts.ok()) 
        return (NULL); 
    if (debug_write_timing)
        print_time ("write_pattern, text offsets written\n");

    restore_pat_state (pstate);
    if (debug_write_timing)
        print_time ("write_pattern: complete\n");
    return(patt_hdr);    
    }                                                              
    
/*-h-   VOID PAT_BUFF::update_pm_header (STS &sts) 
 * 
 *      performs all necessary calculations to fill the pattern manager  
 *      header with all the correct information.  The header can then be  
 *      written by write_pm_header()
 */ 
 
VOID PAT_BUFF::update_pm_header(STS &sts) 
    { 
    PAT_STATE   state; 
 
    new_pat_state (state);
    fill_tc_globals(sts); 
    restore_pat_state (state);
    } 
 
/*-h-   VOID PAT_BUFF::write_pm_header (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status
 *  
 *      Writes out the pattern manager header associated with this pattern.
 *      The header must have been previously updated by caling update_pm_header()
 */ 
 
VOID PAT_BUFF::write_pm_header (STRM &strm, STS &sts) 
    { 
    strm.write (&pm_header, sizeof (pm_header), sts); 
    }

/*-h- VOID write_dsp_name(TEXT *dsp_file_name, STRM &obj, STS &sts)
 *
 *   TEXT   *dsp_file_name   - name of used dsp functions file
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes the name of dsp file into the module object file.
 */
VOID write_dsp_name(TEXT *dsp_file_name, STRM &obj, STS &sts)
    {
    LCOUNT  len = strlen(dsp_file_name); 
    if (len++ == 0)         // incr past the trailing null & check for name
        return;

    write_rec_hdr(OBJ_STRING_TYPE_REC, len, obj, sts);
    CHECK_STS;

    obj.write_data(dsp_file_name, len, sts);     //write the dsp file name
    CHECK_STS;

    return;
    }

/*-h- VOID PAT_BUFF::write_pattern_data(PAT_HDR_REC *pat_hdr_arg, F_STRM &obj , STS &sts)
 *
 *   PAT_HDR_REC *pat_hdr_arg  - pattern header structure to be written
 *   F_STRM      &obj      - the object file to write into
 *   STS         &sts      - returned status
 *   
 *   Writes the pattern related information into object file.  If nothing
 *   is written, the corresponding offset is saved as NO_DATA_WRITTEN (-1) 
 *   via call to check_no_data()
 */
VOID PAT_BUFF::write_pattern_data(PAT_HDR_REC *pat_hdr_arg, F_STRM &obj , STS &sts)
    {    
    PAT_STATE   pat;
    LCOUNT this_offset; 
    LCOUNT start_offset;
    BOOL valid_header = hdr_defined();

    new_pat_state(pat); 

    // check_no_data must be called after every assignment of
    // pat_hdr_arg->xxx_offs so that internal static storing 
    // previous offset value is maintained consistently

    pat_hdr_arg->dsp_file_name_offs = start_offset = obj.offset();
    check_no_data (start_offset, NULL);  // initialize internal static
    write_dsp_name(module_buff()->dsp_file(), obj, sts);    CHECK_STS;

    pat_hdr_arg->channels_list_offs = this_offset = obj.offset();  
    check_no_data (this_offset, &pat_hdr_arg->dsp_file_name_offs);
    
    write_chan_list(obj, sts);                       CHECK_STS;
                                              
    pat_hdr_arg->ucode_list_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->channels_list_offs);

    write_ucode_list(obj, sts);                      CHECK_STS;

    pat_hdr_arg->wcm_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->ucode_list_offs);

    write_wcm_table(obj, sts);                       CHECK_STS;

    pat_hdr_arg->acm_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->wcm_table_offs);

    write_acm_table(obj, sts);                       CHECK_STS;

    pat_hdr_arg->cpm_data_a_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->acm_table_offs);
    
    if (valid_header)
        write_cpm_data(YES,obj, sts);               CHECK_STS;

    pat_hdr_arg->cpm_data_b_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->cpm_data_a_offs);
    
    if (valid_header)
        write_cpm_data(NO,obj, sts);                CHECK_STS;

    pat_hdr_arg->ssd_drv_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->cpm_data_b_offs);

    write_ssd_data(SSD_DRV_TYPE_REC, ssd_drv_offset(), 
                pm_header.number_ssd_drv, obj, sts); CHECK_STS;
                                                   
    pat_hdr_arg->ssd_cmp_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->ssd_drv_offs);

    write_ssd_data(SSD_CMP_TYPE_REC, ssd_cmp_offset(), 
          (pm_header.number_ssd_cmp * 2), obj, sts); CHECK_STS;
                                                   
    pat_hdr_arg->ssd_rec_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->ssd_cmp_offs);

    write_ssd_data(SSD_REC_TYPE_REC, ssd_rec_offset(), 
     ((pm_header.number_ssd_mstr + 15) >> 4), obj, sts); CHECK_STS;
                                                   
    pat_hdr_arg->dpm_data_a_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->ssd_rec_offs);
        
    if (valid_header)
        write_dpm_data(YES,obj, sts);               CHECK_STS;

    pat_hdr_arg->dpm_data_b_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->dpm_data_a_offs);   
                                        
    if (valid_header)
        write_dpm_data(NO,obj, sts);                CHECK_STS;

    pat_hdr_arg->label_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->dpm_data_b_offs);

    write_label_table(obj, sts);                     CHECK_STS;

    pat_hdr_arg->expr_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->label_table_offs);

    write_expr_table(obj, sts);                      CHECK_STS;

    pat_hdr_arg->cpm_microcode_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->expr_table_offs);
               
    if (valid_header)
        write_cpm_mcode(obj, sts);                   CHECK_STS;

    pat_hdr_arg->dpm_microcode_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->cpm_microcode_offs);
                                  
    if (valid_header)
        write_dpm_mcode(obj, sts);                   CHECK_STS;

    pat_hdr_arg->ssd_rec_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->dpm_microcode_offs);

    write_ssd_oblk_tbl (obj, sts);                      CHECK_STS;

    pat_hdr_arg->vms20_output_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->ssd_rec_block_table_offs);


    write_vms_oblk_tbl (VMS20_OBLK_TBL_TYPE_REC, iblks20, pm_header.vms20_pins, 
                        pm_header.number_vms20_output_blocks, vms20i, obj, sts);
    CHECK_STS;

    pat_hdr_arg->vms20_input_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms20_output_block_table_offs);

    write_blk_tbl (VMS20_IBLK_TBL_TYPE_REC, iblks20, pm_header.vms20_pins, 
                   vms20i, NO, obj, sts);                    
    CHECK_STS;
    
    pat_hdr_arg->vms20_mcode_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms20_input_block_table_offs);

    write_dsp_mcode(VMS20_MCODE_TYPE_REC, obj, sts); CHECK_STS;

    pat_hdr_arg->vms8_output_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms20_mcode_offs);

    write_vms_oblk_tbl (VMS8_OBLK_TBL_TYPE_REC, iblks8, pm_header.vms8_pins, 
                        pm_header.number_vms8_output_blocks, vms8i, obj, sts);
    CHECK_STS;

    pat_hdr_arg->vms8_input_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms8_output_block_table_offs);

    write_blk_tbl (VMS8_IBLK_TBL_TYPE_REC, iblks8, pm_header.vms8_pins, 
                   vms8i, NO, obj, sts);                    
    CHECK_STS;

    pat_hdr_arg->vms8_msr_blk_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms8_input_block_table_offs);

    write_blk_tbl (VMS8_MSR_BLK_TYPE_REC, mblks8, pm_header.vms8_pins,
                   vms8m, NO, obj, sts);
    if (!sts.ok()) return;
              
    pat_hdr_arg->vms8_mcode_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms8_msr_blk_offs);

    write_dsp_mcode(VMS8_MCODE_TYPE_REC, obj, sts);   CHECK_STS;

    pat_hdr_arg->spgs_mcode_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->vms8_mcode_offs);

    write_dsp_mcode(SPGS_MCODE_TYPE_REC, obj, sts);    CHECK_STS;

    pat_hdr_arg->spgs_output_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->spgs_mcode_offs);

    write_blk_tbl (SPGS_OBLK_TBL_TYPE_REC, oblk_spgs, pm_header.spgs_pins, 
                   spgso, NO, obj, sts);                    
    CHECK_STS;

    pat_hdr_arg->spgr_mcode_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->spgs_output_block_table_offs);

    write_dsp_mcode(SPGR_MCODE_TYPE_REC, obj, sts);    CHECK_STS;

    pat_hdr_arg->spgr_output_block_table_offs = this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->spgr_mcode_offs);

    write_blk_tbl (SPGR_OBLK_TBL_TYPE_REC, oblk_spgr, pm_header.spgr_pins, 
                   spgro, NO, obj, sts);                    
    CHECK_STS;

    this_offset = obj.offset();
    check_no_data (this_offset, &pat_hdr_arg->spgr_output_block_table_offs);

    //TC load length    
    pat_hdr_arg->tc_load_length = this_offset - start_offset;
   
    restore_pat_state(pat);
    }
                  

/*-h-   VOID PAT_BUFF::write_pattern_data (STRM &obj , STS &sts)
 *
 *      STRM       &obj      - the object file to write into
 *      STS        &sts      - returned status
 *   
 *      Writes the pattern related information to the specified stream.  It  
 *      differs from the previous write_pattern_data in that it doesn't fill 
 *      in any of the pattern header offsets for the various items in the 
 *      object.  It is thus normally used when loading a pattern directly from 
 *      the editor (when the offsets are not used).
 */
VOID PAT_BUFF::write_pattern_data (STRM &obj , STS &sts)
    {    
    PAT_STATE   pat;

    new_pat_state(pat);

    write_dsp_name(module_buff()->dsp_file(), obj, sts);   CHECK_STS;

    write_chan_list(obj, sts);                          CHECK_STS;
                                              
    write_ucode_list(obj, sts);                         CHECK_STS;

    write_wcm_table(obj, sts);                          CHECK_STS;

    write_acm_table(obj, sts);                          CHECK_STS;

    get_wcm_table()->clear_mod();  // mark wcm/acm as loaded

    write_cpm_data(YES,obj, sts);                       CHECK_STS;

    write_cpm_data(NO,obj, sts);                        CHECK_STS;

    write_ssd_data(SSD_DRV_TYPE_REC, ssd_drv_offset(), 
                   pm_header.number_ssd_drv, obj, sts); CHECK_STS;
                                                   
    write_ssd_data(SSD_CMP_TYPE_REC, ssd_cmp_offset(), 
             (pm_header.number_ssd_cmp * 2), obj, sts); CHECK_STS;
                                                   
    write_ssd_data(SSD_REC_TYPE_REC, ssd_rec_offset(), 
     ((pm_header.number_ssd_mstr + 15) >> 4), obj, sts); CHECK_STS;
                                                   
    write_dpm_data(YES,obj, sts);                       CHECK_STS;

    write_dpm_data(NO,obj, sts);                        CHECK_STS;

    write_label_table(obj, sts);                        CHECK_STS;

    write_expr_table(obj, sts);                         CHECK_STS;

    write_cpm_mcode(obj, sts);                          CHECK_STS;

    write_dpm_mcode(obj, sts);                          CHECK_STS;

    write_ssd_oblk_tbl (obj, sts);                      CHECK_STS;

    write_vms_oblk_tbl (VMS20_OBLK_TBL_TYPE_REC, iblks20, pm_header.vms20_pins, 
                        pm_header.number_vms20_output_blocks, vms20i, obj, sts);
    CHECK_STS;

    write_blk_tbl (VMS20_IBLK_TBL_TYPE_REC, iblks20, pm_header.vms20_pins, 
                   vms20i, YES, obj, sts);                    
    CHECK_STS;
    
    write_dsp_mcode(VMS20_MCODE_TYPE_REC, obj, sts);    CHECK_STS;

    write_vms_oblk_tbl (VMS8_OBLK_TBL_TYPE_REC, iblks8, pm_header.vms8_pins, 
                        pm_header.number_vms8_output_blocks, vms8i, obj, sts);
    CHECK_STS;

    write_blk_tbl (VMS8_IBLK_TBL_TYPE_REC, iblks8, pm_header.vms8_pins, 
                   vms8i, YES, obj, sts);                    
    CHECK_STS;

    write_blk_tbl (VMS8_MSR_BLK_TYPE_REC, mblks8, pm_header.vms8_pins,
                   vms8m, YES, obj, sts);
    if (!sts.ok()) return;
              
    write_dsp_mcode(VMS8_MCODE_TYPE_REC, obj, sts);     CHECK_STS;

    write_dsp_mcode(SPGS_MCODE_TYPE_REC, obj, sts);     CHECK_STS;

    write_blk_tbl (SPGS_OBLK_TBL_TYPE_REC, oblk_spgs, pm_header.spgs_pins, 
                   spgso, YES, obj, sts);                    
    CHECK_STS;

    write_dsp_mcode(SPGR_MCODE_TYPE_REC, obj, sts);     CHECK_STS;

    write_blk_tbl (SPGR_OBLK_TBL_TYPE_REC, oblk_spgr, pm_header.spgr_pins, 
                   spgro, YES, obj, sts);                    
    CHECK_STS;

    restore_pat_state(pat);
    }

/*-h-   VOID PAT_BUFF::reload_pattern_data (STRM &obj , STS &sts)
 *
 *      STRM       &obj      - strm to write to
 *      STS        &sts      - returned status
 *   
 *      Writes the pattern related information to the specified stream.  When 
 *      possible only sends incremental changes from currently loaded pattern. 
 *      Items that have not changed are not reloaded.  Should only be called 
 *      if the pattern is currently loaded.
 */
VOID PAT_BUFF::reload_pattern_data (STRM &obj , STS &sts)
    {    
    VECT_INFO_LL    cpm; 
    VECT_INFO_LL    dpm;

    write_dsp_name(module_buff()->dsp_file(), obj, sts);    CHECK_STS;

    write_chan_list(obj, sts);                       CHECK_STS;
                                              
    write_ucode_list(obj, sts);                      CHECK_STS;

    get_wcm_table()->incr_load_wcm (obj, sts); 
    if (!sts.ok()) return; 
 
    get_wcm_table()->incr_load_acm (&pm_header, obj, sts); 
    if (!sts.ok()) return;

  //mark the wcm/acm as loaded
    get_wcm_table()->clear_mod();

  //determine what vectors to load 
    incr_load_vects (cpm, dpm);

  //write label and expression tables
    lbl_table.incr_load (obj, sts); 
    if (!sts.ok()) return;
    expr_table.incr_load (obj, sts); 
    if (!sts.ok()) return;

  //write the cpm data
    incr_load_cpm_data (cpm, YES,obj, sts);                     
    if (!sts.ok()) return;
    incr_load_cpm_data (cpm, NO, obj, sts); 
    if (!sts.ok()) return;

    // Write the SSD data
    incr_load_ssd_data(cpm, SSD_IDRV_TYPE_REC, ssd_drv_offset(), 
                   pm_header.number_ssd_drv, obj, sts); CHECK_STS;
    if (!sts.ok()) return;
                                                   
    incr_load_ssd_data(cpm, SSD_ICMP_TYPE_REC, ssd_cmp_offset(), 
                   (pm_header.number_ssd_cmp * 2), obj, sts); CHECK_STS;
    if (!sts.ok()) return;
                                                   
    incr_load_ssd_data(cpm, SSD_IREC_TYPE_REC, ssd_rec_offset(), 
                   ((pm_header.number_ssd_mstr + 15) >> 4), obj, sts); CHECK_STS;
    if (!sts.ok()) return;
                                                   
  //write the cpm microcode 
    incr_load_cpm_mcode (cpm, obj, sts); 
    if (!sts.ok()) return;

  //write the dpm data
    incr_load_dpm_data (dpm, YES,obj, sts);                     
    if (!sts.ok()) return;
    incr_load_dpm_data (dpm, NO, obj, sts);                      
    if (!sts.ok()) return;

  //write the dpm microcode
    incr_load_dpm_mcode (dpm, obj, sts);                        
    if (!sts.ok()) return;

  //if any of the vms 20 blocks are new
    if (new_blks (iblks20, pm_header.vms20_pins))
        {
      //write the vms20 output blocks
        write_vms_oblk_tbl (VMS20_OBLK_TBL_TYPE_REC, iblks20, pm_header.vms20_pins, 
                        pm_header.number_vms20_output_blocks, vms20i, obj, sts);
        if (!sts.ok()) return;

      //write the vms20 input blocks 
        write_blk_tbl (VMS20_IBLK_TBL_TYPE_REC, iblks20, pm_header.vms20_pins, 
                   vms20i, YES, obj, sts);                    
        if (!sts.ok()) return;
        }
    
  //write the vms20 microcode
    incr_load_dsp_mcode (cpm, VMS20_MCODE_TYPE_REC, obj, sts);
    if (!sts.ok()) return;

  //if any of the vms8 blocks are new
    if (new_blks (iblks8, pm_header.vms8_pins))
        {
      //write the vms8 output block table
        write_vms_oblk_tbl (VMS8_OBLK_TBL_TYPE_REC, iblks8, pm_header.vms8_pins, 
                        pm_header.number_vms8_output_blocks, vms8i, obj, sts);
        if (!sts.ok()) return;

      //write the vms8 input block table
        write_blk_tbl (VMS8_IBLK_TBL_TYPE_REC, iblks8, pm_header.vms8_pins, 
                   vms8i, YES, obj, sts);                    
        if (!sts.ok()) return;
        }

  //write the vms8 measure blocks
    if (new_blks (mblks8, pm_header.vms8_pins))
        {
        write_blk_tbl (VMS8_MSR_BLK_TYPE_REC, mblks8, pm_header.vms8_pins,
                       vms8m, YES, obj, sts);
        if (!sts.ok()) return;
        }
              
  //write the vms8 microcode
    incr_load_dsp_mcode (cpm, VMS8_MCODE_TYPE_REC, obj, sts);   CHECK_STS;

  //write the spg send microcode
    incr_load_dsp_mcode (cpm, SPGS_MCODE_TYPE_REC, obj, sts);    CHECK_STS;

  //if any spg send output blocks are new, write them out 
    if (new_blks (oblk_spgs, pm_header.spgs_pins))
        {
        write_blk_tbl (SPGS_OBLK_TBL_TYPE_REC, oblk_spgs, pm_header.spgs_pins, 
                       spgso, YES, obj, sts);                    
        if (!sts.ok()) return;
        } 

  //write the spg receive microcode
    incr_load_dsp_mcode (cpm, SPGR_MCODE_TYPE_REC, obj, sts);    CHECK_STS;

  //write the spg receive output blocks
    if (new_blks (oblk_spgr, pm_header.spgr_pins)) 
        {
        write_blk_tbl (SPGR_OBLK_TBL_TYPE_REC, oblk_spgr, pm_header.spgr_pins, 
                   spgro, YES, obj, sts);                    
        if (!sts.ok()) return;
        }
    }

/*-h- VOID PAT_BUFF::write_pattern_header(PAT_HDR_REC *patt_hdr, STRM & obj, STS &sts)
 *
 *   PAT_HDR_REC *pat_hdr  - pattern header structure to be written
 *   STS     &sts          - returned status
 *   
 *   Writes the pattern header record into object file.
 */
VOID PAT_BUFF::write_pattern_header(PAT_HDR_REC *patt_hdr, STRM &obj, STS &sts)
    {    
    write_rec_hdr(PAT_HDR_TYPE_REC, sizeof(PAT_HDR_REC), obj, sts); 
    CHECK_STS;    

    obj.write_data(patt_hdr, sizeof(PAT_HDR_REC), sts);
    CHECK_STS;
    
    return;
    }

/*-h- VOID  PAT_BUFF::fill_tc_globals(STS &sts)
 * 
 *  Fills out the PM_HEADER structure with pattern information 
 *  for TC.
*/
VOID  PAT_BUFF::fill_tc_globals(STS &sts)
    {
    pm_header.pattern_number = pat_no();
    pm_header.compiler_version = COMPILER_OBJECT_VERSION;
    pm_header.header_size = sizeof(PM_HEADER);
    pm_header.flags = 0;
    find_num_stmt();
    find_name();
    // do nothing for module itself (environment section)
    //if(pm_header.pattern_number != 1) 
    if (!is_module())   
        {
  //    process_pins();       Now done during PAT_HDR::use
        process_labels();
        process_exprs();
        pm_header.cpm_required = num_cpm_vectors ();
        pm_header.dpm_required = num_dpm_vectors ();
        process_dsps();
        process_wcms();
        process_ioblks_20(sts); 
        process_ioblks_8(sts); 
#ifdef SPG_IMPLEMENTED
        process_spg_blks(sts);
#endif
        process_ssd_blks(sts);
        }
    else
        {
        pm_header.igen = 0;
        pm_header.num_dual = 0;
        pm_header.number_cpm_labels = 0;
        pm_header.number_dpm_labels = 0;
        pm_header.number_expression_terms = 0;
        pm_header.data_pins[0] = 0;
        pm_header.wcm_pins[0] = 0;
        pm_header.ssd_pins[0] = 0;
        pm_header.spgr_pins[0] = 0;
        pm_header.spgs_pins[0] = 0;
        pm_header.formatter_boards[0] = 0;
        pm_header.vms8_pins[0] = 0;
        pm_header.vms20_pins[0] = 0;
        pm_header.cpm_required = 0;
        pm_header.dpm_required = 0;
        pm_header.number_wcm_entries = 0;
        pm_header.number_shd_wcm = 0;
        pm_header.number_ssd_drv = 0;
        pm_header.number_ssd_cmp = 0;
        pm_header.number_ssd_rec = 0;
        pm_header.number_ssd_mstr = 0;
        pm_header.ssd_rate = 0;
        pm_header.number_ssd_record_blks = 0;
        pm_header.size_ssd_record_blks = 0;
        for (int i = 0; i < NO_DSP_PINS; i++)
            {
            pm_header.vms8_input_size[i] = 0;
            pm_header.vms8_output_size[i] = 0;
            pm_header.number_vms8_input_blocks[i] = 0;
            pm_header.number_vms8_output_blocks[i] = 0;
            pm_header.number_vms8_meas_blocks[i] = 0;
            pm_header.vms20_input_size[i] = 0;
            pm_header.vms20_output_size[i] = 0;
            pm_header.number_vms20_input_blocks[i] = 0;
            pm_header.number_vms20_output_blocks[i] = 0;
            pm_header.vms8_measure_required[i] = 0;
            }
        }
    }               

/*-h- VOID PAT_INFO::process_wcms()
 *
 *  Fills in wcm information of the PM_HEADER structure 
 *  for this pattern.
 */
VOID PAT_INFO::process_wcms()
    {
    WCM       &wcm_tbl = *get_wcm_table();
    
    pm_header.number_wcm_entries = wcm_tbl.wca_entries();
    pm_header.number_shd_wcm = wcm_tbl.shd_entries();
                      
    }

/*-h- VOID PAT_BUFF::find_name()
 *
 *  Fills in pattern name information of the PM_HEADER structure 
 *  for this pattern.
 */
VOID PAT_BUFF::find_name()
    {
    strcpy(pm_header.pattern_name, name());
    pm_header.size_pattern_name = strlen(pm_header.pattern_name);
    
    return;
    }


/*-h- VOID PAT_BUFF::find_num_stmt()
 *
 *  Calculates the number of statements in the pattern.
 *  Assignes this number to global in pat_info
 */
VOID PAT_BUFF::find_num_stmt()
    {
    pm_header.num_pat_stmt = slist.size();
    
    return;
    }


/*-h- VOID PAT_INFO::process_dsps()
 *
 *  Fills in dsp channels information of the PM_HEADER structure 
 *  for this pattern.
 */
VOID PAT_INFO::process_dsps()
    {
    UCODE_DATA *u_data;
    UCODE_DATA_LL   *ucode;
    PAT_HDR       *phdr;
    PAT_STMT      *active_stmt;

    pm_header.vms20_pins[0] = 0;
    pm_header.vms8_pins[0] = 0;
    pm_header.spgr_pins[0] = 0;
    pm_header.spgs_pins[0] = 0;

  /*make sure there is a pattern header*/
    if (!pat_hdr)
        return;
    active_stmt = pat_hdr->active();
    if (!active_stmt)
        return;

    phdr = (PAT_HDR *)active_stmt->pdata;
    ucode = &phdr->ucode;
    if (ucode)
        {
        for (u_data = ucode->iterate(); u_data; u_data = ucode->next())
            {
            switch(u_data->ucode)
                {
                case VMS8_UCODE_TYP :
                    pm_header.vms8_pins[pm_header.vms8_pins[0] + 1] = u_data->dev_num;
                    pm_header.vms8_pins[0]++;
                    break;
                case VMS20_UCODE_TYP :
                    pm_header.vms20_pins[pm_header.vms20_pins[0] + 1] = u_data->dev_num;
                    pm_header.vms20_pins[0]++;
                    break;
                case SPGS_UCODE_TYP :
                    pm_header.spgs_pins[pm_header.spgs_pins[0] + 1] = u_data->dev_num;
                    pm_header.spgs_pins[0]++;
                    break;
                case SPGR_UCODE_TYP :
                    pm_header.spgr_pins[pm_header.spgr_pins[0] + 1] = u_data->dev_num;
                    pm_header.spgr_pins[0]++;
                    break;
                case CPM_UCODE_TYP:
                    break;
                case SSD_VECTOR_TYP:
                    break;
                default :
                    break;              
                }
            }
        num_vms20 = pm_header.vms20_pins[0];    
        num_vms8 = pm_header.vms8_pins[0];     
        num_spgs = pm_header.spgs_pins[0];     
        num_spgr = pm_header.spgr_pins[0];     
        }             
                     
    return;
    }

/*-h- VOID PAT_INFO::process_ioblks_20(STS &sts)
 *
 *  Fills in VMS20 input and output blocks information
 *  of the PM_HEADER structure for this pattern.
 */
VOID PAT_INFO::process_ioblks_20(STS &sts)
    {
    LCOUNT      in, on, o, inum, isize, osize, len;
    COUNT       i;
    BLK_USE     *b;
    BLK_ENTRY   *iblk_entry;
    INPUT_BLOCK *iblk;
    PSYM_DSP    *psym_dsp;      
    COUNT       onum;

    //calculate numbers and sizes of input and output blocks for each vms channel
    for(i = 1; i <= pm_header.vms20_pins[0]; i++)
        {
        WORD_LIST  oblk_nums;
        in = 0; on = 0; isize = 0; osize = 0;
        BLK_USE_LL & bl = iblks20[pm_header.vms20_pins[i]];

        if(bl.size())   //input blocks were declared for i-th vms
            {           // find those blocks with use counts
            for(b = bl.iterate(); b; b = bl.next())
                {
                if( b->use_cnt())
                    {
                    inum = b->block(); //take iblock number
                    iblk_entry = vms20i[inum];              //find input block entry

                    // SPR-8897 - Check to see if pattern object sym exists. If
                    //            not, then we have a bad pattern format, return.
                    if (iblk_entry == NULL || 
                        (PSYM_DSP *)iblk_entry->sym() == NULL ||
                        (PSYM_DSP *)iblk_entry->sym()->val == NULL)
                        {
                        sts.error(BAD_FORMAT_PAT, "Non-recoverable pattern object error");
                        return;
                        }

                    psym_dsp = (PSYM_DSP *)iblk_entry->sym()->val;
                    if(psym_dsp->input_block())             //not only microcode in the function macro
                        {
                        iblk = psym_dsp->input_block();
                        in++;                                //increment number of input blocks
                        isize += iblk->iblk_size();          //add size of input blocks
                        onum = psym_dsp->output_blk_no();    //output block number
                        for(o = 0; o < oblk_nums.len(); o++) //check the output block was counted before
                            {
                            if(onum == oblk_nums[o])
                                break;
                            }
                        if(o == (len = oblk_nums.len()))     //oblk number is not in the list
                            {
                            on++;                            //increment number of output blocks
                            oblk_nums.append(onum);          //put block number on the list
                            osize += psym_dsp->input_block()->oblk_size();  //add size of output blocks
                            }
                        }
                    }
                }
            } //if bl.size  
        pm_header.number_vms20_input_blocks[pm_header.vms20_pins[i] - 1] = in;
        pm_header.vms20_input_size[pm_header.vms20_pins[i] - 1] = isize ;
        pm_header.number_vms20_output_blocks[pm_header.vms20_pins[i] - 1] = on;
        pm_header.vms20_output_size[pm_header.vms20_pins[i] - 1] = osize;
        } //end vms20_pins[]
    return;
    }

/*-h- VOID PAT_INFO::process_ioblks_8(STS &sts)
 *
 *  Fills in VMS8 input and output blocks information
 *  of the PM_HEADER structure for this pattern.
 */
VOID PAT_INFO::process_ioblks_8(STS &sts)
    {
    LCOUNT     mn, in, on, o, mnum, isize, osize, len;
    COUNT       i;
    BLK_USE     *b;
    BLK_ENTRY   *mblk_entry;
    INPUT_BLOCK *iblk;
    PSYM_DSP    *psym_dsp;      
    COUNT       onum;

    //calculate numbers and sizes of input and output blocks for each vms channel
    for(i = 1; i <= pm_header.vms8_pins[0]; i++)
        {
        WORD_LIST  oblk_nums;
        mn = 0; in = 0; on = 0; isize = 0; osize = 0;
        BLK_USE_LL & bl = mblks8[pm_header.vms8_pins[i]];
        if( bl.size())   //measure blocks were declared for i-th vms
            {           // find those blocks with use counts and any I/O blocks 
            for(b = bl.iterate(); b; b = bl.next())
                {
                if( b->use_cnt())
                    {
                    mnum = b->block(); //take meas block number
                    mblk_entry = vms8m[mnum];              //find input block entry

                    // SPR-8897 - Check to see if pattern object sym exists. If
                    //            not, then we have a bad pattern format, return.
                    if (mblk_entry == NULL || 
                        (PSYM_DSP *)mblk_entry->sym() == NULL ||
                        (PSYM_DSP *)mblk_entry->sym()->val == NULL)
                        {
                        sts.error(BAD_FORMAT_PAT, "Non-recoverable pattern object error");
                        return;
                        }

                    psym_dsp = (PSYM_DSP *)mblk_entry->sym()->val;
                    if (psym_dsp->meas_block())             //If there's no meas block there's no i/o blks
                        {
                        mn++;
                        if(psym_dsp->input_block())             //not only microcode in the function macro
                            {
                            iblk = psym_dsp->input_block();
                            in++;                                //increment number of input blocks
                            isize += iblk->iblk_size();          //add size of input blocks
                            onum = psym_dsp->output_blk_no();    //output block number
                            for(o = 0; o < oblk_nums.len(); o++) //check the output block was counted before
                                {
                                if(onum == oblk_nums[o])
                                    break;
                                }
                            if(o == (len = oblk_nums.len()))     //oblk number is not in the list
                                {
                                on++;                            //increment number of output blocks
                                oblk_nums.append(onum);          //put block number on the list
                                osize += psym_dsp->input_block()->oblk_size();  //add size of output blocks
                                }
                            }
                        }
                    }
                }
            } //if bl.size  
        pm_header.number_vms8_meas_blocks[pm_header.vms8_pins[i] - 1] = mn;
        pm_header.number_vms8_input_blocks[pm_header.vms8_pins[i] - 1] = in;
        pm_header.vms8_input_size[pm_header.vms8_pins[i] - 1] = isize ;
        pm_header.number_vms8_output_blocks[pm_header.vms8_pins[i] - 1] = on;
        pm_header.vms8_output_size[pm_header.vms8_pins[i] - 1] = osize;
        } //end vms8_pins[]
    return;
    }

#ifdef SPG_IMPLEMENTED
/*-h- VOID PAT_INFO::process_spg_blks(STS &sts)
 *
 *  Fills in spg output block information
 *  of the PM_HEADER structure for this pattern.
 */
VOID PAT_INFO::process_spg_blks(STS &sts)
    {
    LCOUNT     on,osize;
    COUNT      i;
    BLK_USE    *b;
    BLK_ENTRY    *oblk_entry;
    PSYM_SPG_BLK *psym_spg;
    COUNT       onum;

    //calculate numbers and sizes of output blocks for each spg channel
    for(i = 1; i <= pm_header.spgs_pins[0]; i++)
        {
        WORD_LIST  oblk_nums;
        on = 0; osize = 0;
        BLK_USE_LL & bl = oblk_spgs[pm_header.spgs_pins[i]];

        if(bl.size())   //output blocks were declared for i-th spg
            {           // find those blocks with use counts
            for(b = bl.iterate(); b; b = bl.next())
                {
                if( b->use_cnt())
                    {
                    onum = b->block(); //take oblock number
                    oblk_entry = spgso[onum];               //find output block entry

                    // SPR-8897 - Check to see if pattern object sym exists. If
                    //            not, then we have a bad pattern format, return.
                    if (oblk_entry == NULL || 
                        (PSYM_DSP *)oblk_entry->sym() == NULL ||
                        (PSYM_DSP *)oblk_entry->sym()->val == NULL)
                        {
                        sts.error(BAD_FORMAT_PAT, "Non-recoverable pattern object error");
                        return;
                        }

                    psym_spg = (PSYM_SPG_BLK *)oblk_entry->sym()->val;
                    on++;                            //increment number of output blocks
                    oblk_nums.append(onum);          //put block number on the list
                    osize += psym_spg->dim_size();   //add size of output blocks
                    }
                }
            } 
        pm_header.number_spgs_output_blocks[pm_header.spgs_pins[i] - 1] = on;
        pm_header.spgs_output_size[pm_header.spgs_pins[i] - 1] = osize;
        } 

    for(i = 1; i <= pm_header.spgr_pins[0]; i++)
        {
        WORD_LIST  oblk_nums;
        on = 0; osize = 0;
        BLK_USE_LL & bl = oblk_spgr[pm_header.spgr_pins[i]];

        if(bl.size())   //output blocks were declared for i-th spg
            {           // find those blocks with use counts
            for(b = bl.iterate(); b; b = bl.next())
                {
                if( b->use_cnt())
                    {
                    onum = b->block(); //take oblock number
                    oblk_entry = spgro[onum];               //find output block entry

                    // SPR-8897 - Check to see if pattern object sym exists. If
                    //            not, then we have a bad pattern format, return.
                    if (oblk_entry == NULL ||
                        (PSYM_DSP *)oblk_entry->sym() == NULL ||
                        (PSYM_DSP *)oblk_entry->sym()->val == NULL)
                        {
                        sts.error(BAD_FORMAT_PAT, "Non-recoverable pattern object error");
                        return;
                        }

                    psym_spg = (PSYM_SPG_BLK *)oblk_entry->sym()->val;
                    on++;                            //increment number of output blocks
                    oblk_nums.append(onum);          //put block number on the list
                    osize += psym_spg->dim_size();   //add size of output blocks
                    }
                }
            } 
        pm_header.number_spgr_output_blocks[pm_header.spgr_pins[i] - 1] = on;
        pm_header.spgr_output_size[pm_header.spgr_pins[i] - 1] = osize;
        } 
    return;
    }
#endif

/*-h- VOID PAT_INFO::process_ssd_blks(STS &sts)
 *
 *  Fills in ssd output block information
 *  of the PM_HEADER structure for this pattern.
 */
VOID PAT_INFO::process_ssd_blks(STS &sts)
    {
    PSYM_SSD_BLK    *sym;
    LCOUNT          len = 0;
    LCOUNT          num_blks = 0; 
    INT             i; 
    LWORD           num_blocks = 0; 
    WORD            index;
    BLK_ENTRY       *be;
    WORD            tot_size;
  //determine the total number of output blocks 
    num_blocks = (LWORD)ssd_blk_count();

  //if there aren't any blocks to write, don't bother 
    if (!num_blocks) 
        {
        pm_header.number_ssd_record_blks = 0;
        pm_header.size_ssd_record_blks = 0;
        return;
        }

  //loop through each block used in this pattern
    for (tot_size = 0,i = 0; i < (int)num_blocks; i++)
        { 
      // Get the index for each block
        index = ssd_get_blk(i);
        be = (BLK_ENTRY *)ssdo[index];

        // SPR-8897 - Check to see if pattern object sym exists. If
        //            not, then we have a bad pattern format, return.
        if (be == NULL || 
            (PSYM_DSP *)be->sym() == NULL ||
            (PSYM_DSP *)be->sym()->val == NULL)
            {
            sts.error(BAD_FORMAT_PAT, "Non-recoverable pattern object error");
            return;
            }

        sym = (PSYM_SSD_BLK *)be->sym()->val;

      //write out the record block 
        tot_size += sym->dim_size(); 
        }
    pm_header.number_ssd_record_blks = (WORD)num_blocks;
    pm_header.size_ssd_record_blks = tot_size;

    return;
    }


/*-h- LCOUNT PAT_BUFF::num_cpm_vectors()
 *
 *  Calculates the number of cpm vectors in a pattern.
 *  Returns this number
 */
LCOUNT PAT_BUFF::num_cpm_vectors()
    {
    PAT_STMT *stmt;
    LCOUNT    num_vect = 0;

    for(stmt = slist.iterate() ; stmt; stmt = slist.next())
        {
#ifdef DONT_WRITE_ERRORS
        if (stmt->error())
            continue;   
#endif
        if( stmt->stype() == CPM_VECTOR_STMT )
            num_vect++;
        }
    return(num_vect);
    }                        

/*-h- LCOUNT PAT_BUFF::num_dpm_vectors()
 *
 *  
 *  Calculates the number of dpm vectors in a pattern.
 *  Returns this number
 */
LCOUNT PAT_BUFF::num_dpm_vectors()
    {
    PAT_STMT *stmt;
    LCOUNT    num_vect = 0;

    for(stmt = slist.iterate() ; stmt; stmt = slist.next())
        {
#ifdef DONT_WRITE_ERRORS
        if (stmt->error())
            continue;   
#endif
        if(stmt->stype() == DPM_VECTOR_STMT)
            num_vect++;
        }
    return(num_vect);
    }


/*-h- VOID  PAT_INFO::process_exprs()
 * 
 *  Fills in expression information of the PM_HEADER structure
 *  for this pattern .
*/
VOID  PAT_INFO::process_exprs()
    {
    pm_header.number_expression_terms = expr_table.num_alloc(); 
    }

/*-h- VOID  PAT_INFO::process_labels()
 * 
 *  Fills in label information of the PM_HEADER structure for this
 *  pattern.
*/
VOID  PAT_INFO::process_labels()
    {
    LCOUNT      index; 
    PSYM_LABEL *lbl;
    
    pm_header.number_cpm_labels = pm_header.number_dpm_labels = 0;

    for(index = 0; index < lbl_table.max_alloc() + 1; index++)
        {
        if ( (lbl = lbl_table[index] ) )
            {
            switch (lbl->label_type()) 
                {
                case CPM_LTYPE: 
                    pm_header.number_cpm_labels++; 
                    break; 
 
                case DPM_LTYPE: 
                case CYCLE_LTYPE: 
                    pm_header.number_dpm_labels++;
                    break; 
 
                case NO_LTYPE: 
                case SPGS_LTYPE: 
                case SPGR_LTYPE: 
                case SSD_LTYPE: 
                    break;
                }            
            }
        }

    }


/*-h- VOID PAT_BUFF::write_chan_list(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file the list of pin numbers defined
 *   in pattern header.
 */
VOID PAT_BUFF::write_chan_list(STRM &obj, STS &sts)
    {
    WORD        num_chans;
    LCOUNT      len;
    PIN_DATA    *pd;
    PIN_DATA_LL *pins = cpm_pin_def();

    if (!pins)
        return;

    //calculate the length of the pin list; two bytes for each word of pin number
    num_chans = pins->size();
    if (num_chans == 0)
        return;
    len =  num_chans * sizeof(WORD) + sizeof(WORD);            

    //write the record header
    write_rec_hdr(CHAN_LIST_TYPE_REC, len, obj, sts);  
    CHECK_STS;

    //write the number of channels
    obj.write_data(&num_chans, sizeof(WORD), sts);  
    CHECK_STS;
    
    //write chan numbers    
    for (pd = pins->iterate(); pd; pd = pins->next())
        {
        obj.write_data(&(pd->pin_no), sizeof(WORD), sts); 
        CHECK_STS;
        }

    return;
    }

/*-h- VOID PAT_BUFF::write_ucode_list(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file the list of ucodes defined
 *   in pattern header.                              
 */
VOID PAT_BUFF::write_ucode_list(STRM &obj, STS &sts)
    {
    LCOUNT           len;
    WORD             list_size;
    UCODE_DATA      *u_data;                                  
    UCODE_DATA_LL   *ucode;

    ucode = pc_info->ucode_def();
    if (!ucode)
        return;

    //calculate the length of the ucode list
    list_size = ucode->size();
    if (list_size == 0)
        return;
    len = list_size * sizeof(UCODE_ENTRY) + sizeof(WORD); //1 word for number of ucodes
    
    write_rec_hdr(UCODE_LIST_TYPE_REC, len,  obj, sts);  //write type and lenth of record
    CHECK_STS;
                         
    //write the number of ucode fields
    obj.write_data(&list_size, sizeof(WORD), sts);
    CHECK_STS;
    
    //write ucode data   
    for (u_data = ucode->iterate(); u_data; u_data = ucode->next())
        {
        u_data->object_file_entry(obj, sts);
        CHECK_STS;
        }
    
    return;
    }


/*-h- VOID PAT_BUFF::write_ssd_data (OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts)
 *
 *   OBJ_REC_TYPE typ        - record type from obj_record_type.h
 *   INT          offset     - Offset in WORDS into the CPM variable data area
 *   LWORD        size       - Size in WORDS of the data
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file ssd data from cpm 
 */
VOID PAT_BUFF::write_ssd_data (OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts)
    {
    PAT_STMT   *stmt;
    DATA_HEAD   head;
    LCOUNT      len = 0;
    INT         entry_size;
    LCOUNT      cpm_offset = 0;

//Ken       Do we write out the data for vectors with parse errors???

    //define a number of cpm vectors in the pattern    
    head.num_vect = pm_header.cpm_required;
    head.data_size = size;                              // Calc'd as offset - offset

    if ((len = head.data_size * head.num_vect) == 0)    //cpm vectors variable data size in words
        return;
    len = len  * sizeof(WORD) + sizeof(DATA_HEAD);      //length of the record n bytes

    write_rec_hdr(typ, len, obj, sts);                  //write the record header
    CHECK_STS;

    obj.write_data(&head, sizeof(DATA_HEAD), sts);      //write the data header
    CHECK_STS;

    entry_size = (INT)(size * sizeof(WORD));

    for(stmt = slist.iterate() ; stmt; stmt = slist.next())
        { 
#ifdef DONT_WRITE_ERRORS
        if (stmt->error())
            continue;   
#endif
        if(stmt->stype() == CPM_VECTOR_STMT)
            {
            (CPM_VECTOR *)(stmt->pdata)->object_file_data(offset, entry_size, obj, sts);
            CHECK_STS;
            }
        }
    return;
    }

/*-h-   VOID PAT_BUFF::incr_load_ssd_data (VECT_INFO_LL &cpm, OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts)
 *
 *      VECT_INFO_LL    &cpm    - list of modified cpm vectors
 *      OBJ_REC_TYPE typ        - record type from obj_record_type.h
 *      INT          offset     - Offset in WORDS into the CPM variable data area
 *      LWORD        size       - Size in WORDS of the data
 *      STRM   &obj             - object file to write into
 *      STS    &sts             - returned status
 *   
 *      Writes into the specified strm ssd data from the cpm vector.  The record 
 *      consists of a record header followed by DATA_HEAD followed by the data 
 *      for each modified vector.  Each vector consists of the vector offset 
 *      followed by the vector data.
 */
VOID PAT_BUFF::incr_load_ssd_data (VECT_INFO_LL &cpm, OBJ_REC_TYPE typ, INT offset, LWORD size, STRM &obj, STS &sts)
    {
    DATA_HEAD   head;
    LCOUNT      len = 0;
    INT         entry_size;

  //determine the number of cpm vectors and the size of each vector
    head.num_vect = cpm.size(); 
    head.data_size = size;                              // Calc'd as offset - offset

  //if there are no, cpm vectors, or ssd pins do nothing 
    if (!(len = head.data_size * head.num_vect)) 
        return;

  //determine the size of the records (in bytes)
    len = (len  * sizeof(WORD)) + (head.num_vect * sizeof(LWORD)) + sizeof(DATA_HEAD);      //length of the record n bytes

  //write the record header
    write_rec_hdr (typ, len, obj, sts);     
    CHECK_STS;

  //write the data header
    obj.write_data(&head, sizeof(DATA_HEAD), sts);       
    CHECK_STS;

  //determine the data size to write and its offset within the record
    entry_size = (INT) head.data_size * sizeof (WORD);

  //write data for each cpm vector
    for (VECT_INFO *vect = cpm.iterate(); vect; vect = vect->next()) 
        { 
      //write the vector number 
        obj.write (vect->vect_offset(), sts); 
        if (!sts.ok()) return;
 
      //write the data for the vector;
        vect->cpm_vect()->object_file_data (offset, entry_size, obj, sts); 
        if (!sts.ok()) return; 
        }
    } 

/*-h- VOID PAT_BUFF::write_cpm_data (BOOL side, STRM &obj, STS &sts)
 *
 *   BOOL    side            - YES = data_a, NO = data_b
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file cpm data side A or B record
 */
VOID PAT_BUFF::write_cpm_data (BOOL side, STRM &obj, STS &sts)
    {
    PAT_STMT   *stmt;
    DATA_HEAD   head;
    LCOUNT      len = 0;
    INT         offset;
    INT         entry_size;
    CPM_VECTOR *cpv;
    WORD        lbl_idx, expr_idx;
    LCOUNT      cpm_offset = 0;
    E_REF_LIST  *el;
    E_REF       *pe;

//Ken       Do we write out the data for vectors with parse errors???


    //define a number of cpm vectors in the pattern    
    head.num_vect = pm_header.cpm_required;
    head.data_size = cpm_data_b_offset() - cpm_data_a_offset();    //head.data_size = cpm_data_size();

    if (head.num_vect == 0)               //NULL PATTERN
        return;

    if ((len = head.data_size == 0))        //Vectors but no CPM data [SSD only]
        {
        for(stmt = slist.iterate() ; stmt; stmt = slist.next())
            { 
            if(stmt->stype() == CPM_VECTOR_STMT)
                {
                // Update the Label offsets and expression dest offsets now.
                //  This is only done on data A side
                cpv =  (CPM_VECTOR *)(stmt->pdata);

                // Set the label value to the vector offset
                if ((lbl_idx = cpv->label_idx()))
                    lbl_table[lbl_idx]->addr(cpm_offset);

                // Set the expr store value to the vector offset
                if (cpv->cpm_ucode()->is_expr())
                    {
                    expr_idx = cpv->cpm_ucode()->get_igdat();
                    el = (E_REF_LIST *)pc_info->e_ref(expr_idx);
                    pe = (*el)[el->len() - 1];
                    pe->value = cpm_offset;
                    }
                cpm_offset++;
                }
            }
        return;
        }

    len = head.data_size * head.num_vect;
    len = len  * sizeof(WORD) + sizeof(DATA_HEAD);      //length of the record in bytes

    write_rec_hdr(CPM_DATA_TYPE_REC, len, obj, sts);    //write the record header
    CHECK_STS;

    obj.write_data(&head, sizeof(DATA_HEAD), sts);      //write the data header
    CHECK_STS;

    entry_size = (this->cpm_data_b_offset() - this->cpm_data_a_offset() ) * sizeof(WORD);

    if (side)  //write data for each cpm data A vector
        {
        offset  = this->cpm_data_a_offset();
        for(stmt = slist.iterate() ; stmt; stmt = slist.next())
            { 
#ifdef DONT_WRITE_ERRORS
            if (stmt->error())
                continue;   
#endif
            if(stmt->stype() == CPM_VECTOR_STMT)
                {
                (CPM_VECTOR *)(stmt->pdata)->object_file_data(offset, entry_size, obj, sts);
                CHECK_STS;

                // Update the Label offsets and expression dest offsets now.
                //  This is only done on data A side

                cpv =  (CPM_VECTOR *)(stmt->pdata);

                // Set the label value to the vector offset
                if ((lbl_idx = cpv->label_idx()))
                    lbl_table[lbl_idx]->addr(cpm_offset);

                // Set the expr store value to the vector offset
                if (cpv->cpm_ucode()->is_expr())
                    {
                    expr_idx = cpv->cpm_ucode()->get_igdat();
                    el = (E_REF_LIST *)pc_info->e_ref(expr_idx);
                    pe = (*el)[el->len() - 1];
                    pe->value = cpm_offset;
                    }
                cpm_offset++;

                }
            }
        }
    else       //write data for each cpm data B vector
        {
        offset  = this->cpm_data_b_offset();
        for(stmt = slist.iterate() ; stmt; stmt = slist.next())
            { 
#ifdef DONT_WRITE_ERRORS
            if (stmt->error())
                continue;   
#endif
            if(stmt->stype() == CPM_VECTOR_STMT)
                {
                (CPM_VECTOR *)(stmt->pdata)->object_file_data(offset, entry_size, obj, sts);
                CHECK_STS;
                }     
            } 
        } 

    return;
    }

/*-h-   VOID PAT_BUFF::incr_load_cpm_data (VECT_INFO_LL &cpm, BOOL side, STRM &obj, STS &sts)
 *
 *      VECT_INFO_LL    &cpm    - list of modified cpm vectors
 *      BOOL    side            - YES = data_a, NO = data_b
 *      STRM   &obj             - object file to write into
 *      STS    &sts             - returned status
 *   
 *      Writes into the specified strm cpm data side A or B record.  The record 
 *      consists of a record header followed by DATA_HEAD followed by the data 
 *      for each modified vector.  Each vector consists of the vector offset 
 *      followed by the vector data.
 */
VOID PAT_BUFF::incr_load_cpm_data (VECT_INFO_LL &cpm, BOOL side, STRM &obj, STS &sts)
    {
    DATA_HEAD   head;
    LCOUNT      len = 0;
    INT         offset;
    INT         entry_size;

  //if there are no, cpm vectors, do nothing 
    if (!cpm.size()) 
        return;

  //determine the number of cpm vectors and the size of each vector
    head.num_vect = cpm.size(); 
    head.data_size = cpm_data_b_offset() - cpm_data_a_offset();    //head.data_size = cpm_data_size();

  //determine the size of the records (in bytes)
    len = head.data_size * head.num_vect;               //cpm vectors variable data size in words
    if (len == 0)                                       // No vectors or no cpm pins
        return;

    len = (len  * sizeof(WORD)) + (head.num_vect * sizeof(LWORD)) + sizeof(DATA_HEAD);      //length of the record n bytes

  //write the record header
    write_rec_hdr (CPM_IDATA_TYPE_REC, len, obj, sts);     
    CHECK_STS;

  //write the data header
    obj.write_data(&head, sizeof(DATA_HEAD), sts);       
    CHECK_STS;

  //determine the data size to write and its offset within the record
    entry_size = (INT) head.data_size * sizeof (WORD);
    offset  = side ? cpm_data_a_offset() : cpm_data_b_offset();    

  //write data for each cpm vector
    for (VECT_INFO *vect = cpm.iterate(); vect; vect = vect->next()) 
        { 
      //write the vector number 
        obj.write (vect->vect_offset(), sts); 
        if (!sts.ok()) return;
 
      //write the data for the vector;
        vect->cpm_vect()->object_file_data (offset, entry_size, obj, sts); 
        if (!sts.ok()) return; 
        }
    } 

/*-h- VOID PAT_BUFF::write_dpm_data (BOOL side, STRM &obj, STS &sts)
 *
 *   BOOL    side            - YES = data_a, NO = data_b
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file dpm data side A or B record
 */
VOID PAT_BUFF::write_dpm_data (BOOL side, STRM &obj, STS &sts)
    {
    PAT_STMT *stmt;
    DATA_HEAD head;
    LCOUNT    len = 0;
    INT offset;
    INT entry_size;
    WORD        lbl_idx;
    LCOUNT      dpm_offset = 0;
    LCOUNT      dpm_count = 0;
    PSYM_LABEL *psym_label;
    DPM_VECTOR  *dpv;
    WORD        burst_val;

    //define a number of cpm vectors in the pattern    
    head.num_vect = pm_header.dpm_required;
    head.data_size = dpm_data_b_offset() - dpm_data_a_offset(); //    head.data_size = dpm_data_size();

    if ((len = head.data_size * head.num_vect) == 0)            //dpm vectors variable data size in words
        return;
    len = len  * sizeof(WORD) + sizeof(DATA_HEAD);              //length of the record n bytes

    write_rec_hdr(DPM_DATA_TYPE_REC, len, obj, sts);            //write the record header
    CHECK_STS;

    obj.write_data(&head, sizeof(DATA_HEAD), sts);              //write the data header
    CHECK_STS;

    entry_size = (this->dpm_data_b_offset() - this->dpm_data_a_offset() ) * sizeof(WORD);

    //write data for each dpm vector side A

    if (side)
        {
        offset  = this->dpm_data_a_offset();    
        for(stmt = slist.iterate() ; stmt; stmt = slist.next())
            {
#ifdef DONT_WRITE_ERRORS
            if (stmt->error())
                continue;   
#endif
            if(stmt->stype() == DPM_VECTOR_STMT)
                {
                dpv = (DPM_VECTOR *)(stmt->pdata);
                lbl_idx = dpv->label_idx();
                if (lbl_idx)
                    {
                    psym_label = (PSYM_LABEL *)lbl_table[lbl_idx];
                    if (psym_label->label_type() == DPM_LTYPE)
                        psym_label->addr(dpm_offset);
                    else if (psym_label->label_type() == CYCLE_LTYPE)
                        psym_label->addr(dpm_count);
    
                    }
                dpm_offset++;
                burst_val = dpv->burst();
                dpm_count += (1 + dpv->burst());
    
                dpv->object_file_data(offset, entry_size, obj, sts);
                CHECK_STS;
                }
            } 
        }
    else    //Write out the DPM B data, skip updating the label offsets
        {
        offset  = this->dpm_data_b_offset();    
        for(stmt = slist.iterate() ; stmt; stmt = slist.next())
            {
#ifdef DONT_WRITE_ERRORS
            if (stmt->error())
                continue;   
#endif
            if(stmt->stype() == DPM_VECTOR_STMT)
                {
                dpv = (DPM_VECTOR *)(stmt->pdata);
                dpv->object_file_data(offset, entry_size, obj, sts);
                CHECK_STS;
                }
            } // for stmt
        }

    return;
    }

/*-h-   VOID PAT_BUFF::incr_load_dpm_data (VECT_INFO_LL &dpm, BOOL side, STRM &obj, STS &sts)
 *
 *      VECT_INFO_LL    &dpm            - list of modified dpm vectors
 *      BOOL            side            - YES = data_a, NO = data_b
 *      STRM            &obj            - object file to write into
 *      STS             &sts            - returned status
 *   
 *      Writes the dpm data for the modified dpm vectors to the specified strm.  
 *      The dpm data record consists of the record header, followed by DATA_HEAD 
 *      followed by the data for each vector.  Each vector consists of the vector
 *      offset (LWORD) followed by the data for the vector. 
 * 
 *      If there are no modified dpm vectors, nothing is written.
 */
VOID PAT_BUFF::incr_load_dpm_data (VECT_INFO_LL &dpm, BOOL side, STRM &obj, STS &sts)
    {
    DATA_HEAD head;
    LCOUNT    len = 0;
    INT offset;
    INT entry_size;

  //if there are no modified vectors, don't do anything 
    if (!dpm.size())
        return; 

  //determine the number of dpm vectors in the pattern 
    head.num_vect = dpm.size(); 
    head.data_size = dpm_data_b_offset() - dpm_data_a_offset(); // Size of data per vector

  // *******TOTAL LENGTH OF THE RECORD ********
  //      ((|--- Size of data in bytes ----| + |--Address---|) * |-# vectors-|) + data_header;                       
    len = (((head.data_size * sizeof (WORD)) + sizeof (LWORD)) * head.num_vect) + sizeof(DATA_HEAD);

  //write the record header
    write_rec_hdr (DPM_IDATA_TYPE_REC, len, obj, sts);             
    CHECK_STS;

  //write the number of vectors and the size of each vector
    obj.write_data(&head, sizeof(DATA_HEAD), sts);               
    CHECK_STS;

  //determine the offset in the vector and the size of the data for each vector 
    offset = side ? dpm_data_a_offset() : dpm_data_b_offset(); 
    entry_size = (dpm_data_b_offset() - dpm_data_a_offset()) * sizeof (WORD);

  //write data for each dpm vector
    for (VECT_INFO *vect = dpm.iterate(); vect; vect = vect->next()) 
        { 
      //write the vector number 
        obj.write (vect->vect_offset(), sts); 
        if (!sts.ok()) return;
 
      //write the data for the vector;
        vect->dpm_vect()->object_file_data (offset, entry_size, obj, sts);
        if (!sts.ok()) return; 
        }
    }


/*-h- VOID PAT_BUFF::write_cpm_mcode(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes cpm microcode record into the object file.
 */
VOID PAT_BUFF::write_cpm_mcode(STRM &obj, STS &sts)
    {
    PAT_STMT   *stmt;
    LWORD       len = 0;                                      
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
            (CPM_VECTOR *)(stmt->pdata)->object_file_mcode( obj, sts);
            CHECK_STS;
            }
        }
    return;
    }       

/*-h-   VOID PAT_BUFF::incr_load_cpm_mcode (VECT_INFO_LL &cpm, STRM &obj, STS &sts)
 *
 *      VECT_INFO_LL    &cpm            - list of modified cpm vectors
 *      STRM            &obj            - object file to write into
 *      STS             &sts            - returned status
 *   
 *      Writes modified cpm microcode records into the object file.  The record 
 *      consists of a record header followed by the number of vectors (LWORD) 
 *      and the microcode for each vector.  Each vector contains the vector 
 *      offset (LWORD) and the microcode.
 * 
 *      If there are no modified records, nothing is written
 */
VOID PAT_BUFF::incr_load_cpm_mcode (VECT_INFO_LL &cpm, STRM &obj, STS &sts)
    {
    LWORD       len;
    LWORD       num_vect; 

  //determine the number of vectors 
    num_vect = cpm.size();
    if (!num_vect) 
        return;

  //calculate the length of the record
    len = sizeof(LWORD) + (num_vect * (sizeof(CPM_UCODE_ENTRY) + sizeof(LWORD))); 

  //write the record header
    write_rec_hdr (CPM_IMCODE_TYPE_REC, len, obj, sts);   
    CHECK_STS;

  //write the number of vectors 
    obj.write_data(&num_vect, sizeof(LWORD), sts);     
    CHECK_STS;

  //write microcode for each cpm vector
    for (VECT_INFO *vect = cpm.iterate(); vect; vect = vect->next()) 
        { 
      //write the vector number 
        obj.write (vect->vect_offset(), sts); 
        if (!sts.ok()) return;
 
      //write the data for the vector;
        vect->cpm_vect()->object_file_mcode (obj, sts); 
        if (!sts.ok()) return; 
        }

    }       

/*-h- VOID PAT_BUFF::write_dpm_mcode(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes dpm microcode record into the object file.
 */
VOID PAT_BUFF::write_dpm_mcode(STRM &obj, STS &sts)
    {
    PAT_STMT   *stmt;
    LWORD       len = 0;                                      
    LWORD       num_vect = pm_header.dpm_required;
    DPM_VECTOR  *dpv;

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
            dpv->object_file_mcode( obj, sts);
            CHECK_STS;
            }
        }
    return;
    }       

/*-h-   VOID PAT_BUFF::incr_load_dpm_mcode (VECT_INFO_LL &dpm, STRM &obj, STS &sts)
 *
 *      VECT_INFO_LL        &dpm        - list of modified dpm vectors
 *      STRM                &obj        - object file to write into
 *      STS                 &sts        - returned status
 *   
 *      Writes the microcode for modified dpm vectors to the specified strm.  
 *      The record consists of the record header followed by the number of 
 *      vectors (LWORD) and the values for each vector.  Each vector consists 
 *      of the vector offset (LWORD) and the microcode for that vector. 
 * 
 *      If there are no modified dpm vectors, nothing is written.
 */

VOID PAT_BUFF::incr_load_dpm_mcode (VECT_INFO_LL &dpm, STRM &obj, STS &sts)
    {
    LWORD       len = 0;                                      
    LWORD       num_vect; 

  //determine the number of vectors and return if there are none 
    num_vect = dpm.size(); 
    if (!num_vect) 
        return;

  //determine the total length of the dpm mcode record
    len = sizeof(LWORD) + (num_vect * (sizeof(DPM_UCODE_ENTRY) + sizeof(LWORD))); 

  //write the record header
    write_rec_hdr (DPM_IMCODE_TYPE_REC, len, obj, sts);   
    CHECK_STS;

  //write the number of vectors 
    obj.write (num_vect, sts);      
    CHECK_STS;

  //write microcode for each dpm vector
    for (VECT_INFO *vect = dpm.iterate(); vect; vect = vect->next()) 
        { 
      //write the vector number 
        obj.write (vect->vect_offset(), sts); 
        if (!sts.ok()) return; 
 
      //write the microcode for the vector;
        vect->dpm_vect()->object_file_mcode (obj, sts);
        if (!sts.ok()) return; 
        }
    }       

/*-h- VOID PAT_BUFF::write_wcm_table (STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file the wcm table
 *   See include/object_file.hxx for the records' format 
 */
VOID PAT_BUFF::write_wcm_table (STRM &obj, STS &sts)
    {
    WORD       index;
    LCOUNT     len = 0;
    WCM_HEAD   head;
    WCM_DATA  *wcm_d;
    WCM        &wcm_tbl = *get_wcm_table();
    
    head.num = 0;
                     
    if (wcm_tbl.wca_entries() == 0)  // If we have no wcm's to write..... return!
        return;
                     
//j Does the TC assume that the WCM numbers are contiguous?  ie, does it  
//j allocate an array based on the number of WCMs that it indexes into using 
//j the wcm indices?  If it does this it will blow up if they aren't contiguous 
//j (which is very possible during editing)

    //the length of hardware value array is the same for all WCM_DATA, 
    // so use one of them for the record
    for(index = 0; index < wcm_tbl.max_index() + 1; index++)
        {                                    
        wcm_d = wcm_tbl[index];
        if( wcm_d )
            {
            head.num = wcm_d->num;
            break;
            }
        }
    head.num_entries = (WORD)pm_header.number_wcm_entries;
    head.num_shd_entries = (WORD)pm_header.number_shd_wcm;
    head.max_index = wcm_tbl.max_index();

    len = sizeof(WCM_OBJ_ENTRY) + (head.num / 2);           //length of each wcm entry side
    len = len * (2 * (head.num_entries - head.num_shd_entries)) + sizeof(WCM_HEAD);  //length of wcm record
    
    write_rec_hdr(WCM_TBL_TYPE_REC, len, obj, sts);   //write the record header
    CHECK_STS;

    obj.write_data(&head, sizeof(WCM_HEAD), sts);     //write the WCM_HEAD struct
    CHECK_STS;

    //write the wcm table entries; num_entries of WCM_DATA
    for(index = 0; index < wcm_tbl.max_index() + 1; index++)
        {                                    
        wcm_d = wcm_tbl[index];
        if( wcm_d )
            {
            wcm_d->object_file_entry( obj, WCM_A_SIDE, sts);
            CHECK_STS;
 
          //set the shd bit to indicate whether or not this wcm is shd
            wcm_d->set_shd();
            }
        }
    for(index = 0; index < wcm_tbl.max_index() + 1; index++)
        {                                    
        wcm_d = wcm_tbl[index];
        if( wcm_d )
            {
            wcm_d->object_file_entry( obj, WCM_B_SIDE, sts);
            CHECK_STS;
            }
        }
    return;
    }

/*-h- VOID PAT_BUFF::write_acm_table(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file the acm table
 *   
 *   WCM word for side A or B includes three bits for acm
 *   ----------------------------------
 *   | 0 | 3 acm bits | 12 wcm bits   |
 *   ----------------------------------
 *   ACM bits: true - 0; false - 1;
 *
 *   See include/object_file.hxx for the records' format 
 */
VOID PAT_BUFF::write_acm_table(STRM &obj, STS &sts)
    {
    WORD       index;
    LCOUNT     len = 0, acm_size;
    ACM_HEAD   head;
    WCM        &wcm_tbl = *get_wcm_table();
    
    head.num_boards = pm_header.formatter_boards[0];
    head.num_entries = pm_header.number_wcm_entries;
    head.num_shd_entries = pm_header.number_shd_wcm;
    acm_size = head.num_boards * sizeof(WORD);
    
    // If we have no acm to write .... return
    if ((head.num_boards == 0) || (head.num_entries == 0))
        return;
    
    len = sizeof(WORD) + acm_size;     //length of each acm entry
    len = len * (head.num_entries - head.num_shd_entries) + sizeof(ACM_HEAD);  //length of acm record
    
    write_rec_hdr(ACM_TBL_TYPE_REC, len, obj, sts);   //write the record header
    CHECK_STS;

    obj.write_data(&head, sizeof(ACM_HEAD), sts);     //write the ACM_HEAD struct
    CHECK_STS;

    //write the acm table entries;
    for(index = 0; index < wcm_tbl.max_index() + 1; index++)
        {                                    
        WCM_DATA *wcm_d = wcm_tbl[index];
        if( wcm_d )
            {
            wcm_d->write_acm_rec (&pm_header, obj, sts); 
            if (!sts.ok()) return; 
            }
        }
    return;
    }


/*-h- VOID PAT_BUFF::write_label_table(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file the label table             
 *   See include/object_file.hxx for the records' format 
 */
VOID PAT_BUFF::write_label_table(STRM &obj, STS &sts)
    {
    lbl_table.write (obj, sts); 
    }

/*-h- VOID PAT_BUFF::write_expr_table(STRM &obj, STS &sts)
 *
 *   STRM   &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into object file the expression table .
 *   See include/object_file.hxx for the records' format 
 */
VOID PAT_BUFF::write_expr_table(STRM &obj, STS &sts)
    {
    expr_table.write (obj, sts); 
    }

/*-h-   VOID PAT_INFO::write_blk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
 *                                    BLK_ENTRY_TBL &btbl, BOOL tc, STRM &strm, STS &sts) 
 * 
 *      OBJ_REC_TYPE    type        - type of object record to write  
 *                                    (VMS20_IBLK_TBL_TYPE_REC...) 
 *      BLK_USE_LL      *bul        - array of blocks used by each channel of 
 *                                    the device (vms8, vms20, or spg) 
 *      WORD            *pin_list   - pin list of device pins.  First word [0] 
 *                                    is the count of valid pins
 *      BLK_ENTRY_TBL   &btbl       - table indexed by block number that  
 *                                    describes the block  
 *      BOOL            tc          - YES if loading to the TC, NO if loading 
 *                                    to anywhere else.  Necessary so that we 
 *                                    don't mark blocks as loaded when they are 
 *                                    being written to object/images.
 *      STRM            &strm       - strm to write to
 *      STS             &sts        - returned status 
 * 
 *      writes input, output or measure blocks for a pattern to the specified 
 *      strm. The lists of used blocks (in bul) must correspond to the block 
 *      table (ie. both must be vms8, vms20 or spg(s/r)) 
 * 
 *      These routine works for vms input and measure blocks and spg output 
 *      blocks.  The routine write_vms_oblk_tbl() must be used for vms output 
 *      blocks because they do not have a use list.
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
 
VOID PAT_INFO::write_blk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                              BLK_ENTRY_TBL &btbl, BOOL tc, STRM &strm, STS &sts) 
    { 
    LCOUNT      len = 0; 
    INT         i; 
    BLK_USE     *b; 
    LWORD       blk_cnt[MAX_BLOCK_CHANS+1];
    WORD        num_chans = pin_list[0]; 
 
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
                    }
                }
            }
        } 

  //if there's no data to be written, nothing to do 
    if (!len) 
        return; 
 
  //increment the length by the number of channels and the count of blocks 
  //per channel 
    len += sizeof (WORD) + (num_chans * sizeof (LWORD)); 
 
  //write out the record header 
    write_rec_hdr (type, len, strm, sts); 
    if (!sts.ok()) return; 
 
  //write the number of channels 
    strm.write (num_chans, sts); 
    if (!sts.ok()) return; 
 
  //loop through each channel 
    for (i = 1; i <= num_chans; i++) 
        { 
      //get the block use list for this channel 
        BLK_USE_LL  &bl = bul[pin_list[i]]; 
 
      //write out the number of blocks in this channel 
        strm.write (blk_cnt[i], sts); 
        if (!sts.ok()) return;

      //loop through each block used in this channel 
        for (b = bl.iterate(); b; b = bl.next()) 
            { 
            if( b->use_cnt())
                {
              //write out the data for this block 
                btbl[b->block()]->write_obj (b, strm, sts);  
                if (!sts.ok()) return;
     
              //mark this block as loaded 
                if (tc)
                    b->loaded();
                } 
            }
        } 
    }

/*-h-   VOID PAT_INFO::write_vms_oblk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul,  
 *                                         WORD *pin_list, LWORD *blk_cnt,  
 *                                         BLK_ENTRY_TBL &btbl, STRM &strm, STS &sts) 
 * 
 *      OBJ_REC_TYPE    type        - type of object record to write  
 *                                    (VMS20_IBLK_TBL_TYPE_REC...) 
 *      BLK_USE_LL      *bul        - array of input blocks used by each channel  
 *                                    of the device (vms8, vms20, or spg) 
 *      WORD            *pin_list   - pin list of device pins.  First word [0] 
 *                                    is the count of valid pins
 *      LWORD           blk_cnt     - array indexed by (pin # - 1) that contains 
 *                                    the number of output blocks per channel
 *      BLK_ENTRY_TBL   &btbl       - table indexed by block number that  
 *                                    describes the block  
 *      STRM            &strm       - strm to write to
 *      STS             &sts        - returned status 
 * 
 *      writes vms output blocks for a pattern to the specified strm. The lists  
 *      of used blocks (in bul) must correspond to the block table (ie. both  
 *      must be vms8 or vms20) 
 * 
 *      These routine works for vms output blocks only.  Use write_blk_tbl() 
 *      for all other blocks. VMS output blocks are unique because they do 
 *      not have a patttern/channel use list.  The output blocks used by a  
 *      pattern/channel are determined by following the input block list and 
 *      getting the output block associated with each input block.
 *  
 *      All block info is written in the following fashion 
 * 
 *          REC_HEADER              (type of record and length)
 *          WORD                    (number of channels)
 *          for each channel 
 *              LWORD               (number of blocks for this channel) 
 *              for each block 
 *                  OBLK_OBJ_ENTRY  (block number, size of output block)
 *          
 */ 
 
VOID PAT_INFO::write_vms_oblk_tbl (OBJ_REC_TYPE type, BLK_USE_LL *bul, WORD *pin_list,
                                  LWORD *blk_cnt, BLK_ENTRY_TBL &btbl, STRM &strm, STS &sts) 
    { 
    LCOUNT          len = 0; 
    INT             i; 
    BLK_USE         *b; 
    WORD            num_chans = pin_list[0]; 
    LWORD           num_blocks = 0; 
    OBLK_OBJ_ENTRY  o_obj_entry;

/******  I Know this is ugly but there is no other way to tell which
 ******    output blocks will really be loaded
 */
  //loop through each channel 
    for (i = 1; i <= num_chans; i++) 
        { 
        WORD_LIST   oblk_nums; 
        INT         pin = pin_list[i];
        blk_cnt[pin - 1] = 0;
      //get the block use list for this channel 
        BLK_USE_LL  &bl = bul[pin]; 
 
        for (b = bl.iterate(); b; b = bl.next())  //loop through each block used in this channel 
            {
            if( b->use_cnt())
                { 
                PSYM_DSP *psym_dsp = btbl[b->block()]->psym_dsp(); //get the dsp symbol associated with this input block
                if (psym_dsp->input_block())          //if there is an input block associated with this dsp function 
                    { 
                    INT onum = psym_dsp->output_blk_no(); //get the corresponding output block number
                    if (oblk_nums.find_elem (onum) == -1) //if we haven't already seen this output block 
                        {
                        blk_cnt[pin - 1]++;  //Add it to the count
                      //add this output block to the list of those already written 
                        oblk_nums.append (onum);
                        }
                    }
                }
            } 
        } 

  //determine the total number of output blocks 
    for (i = 1; i <= num_chans; i++) 
        num_blocks += blk_cnt[pin_list[i]-1];        

  //if there aren't any blocks to write, don't bother 
    if (!num_blocks) 
        return;

  //calculate the total length of the record 
    len = sizeof (WORD) + (num_chans * sizeof (LWORD))  
                        + (num_blocks * sizeof (OBLK_OBJ_ENTRY));

  //write out the record header 
    write_rec_hdr (type, len, strm, sts); 
    if (!sts.ok()) return; 
 
  //write the number of channels 
    strm.write (num_chans, sts); 
    if (!sts.ok()) return; 
 
  //loop through each channel 
    for (i = 1; i <= num_chans; i++) 
        { 
        WORD_LIST   oblk_nums; 
        INT         pin = pin_list[i];

      //get and write the number of output blocks in this channel 
        num_blocks = blk_cnt[pin-1]; 
        strm.write (num_blocks, sts); 
        if (!sts.ok()) return;

      //get the block use list for this channel 
        BLK_USE_LL  &bl = bul[pin]; 
 
      //loop through each block used in this channel 
        for (b = bl.iterate(); b; b = bl.next()) 
            { 
            if( b->use_cnt())
                {
              //get the dsp symbol associated with this input block
                PSYM_DSP *psym_dsp = btbl[b->block()]->psym_dsp(); 
                
              //if there is an input block associated with this dsp function 
                if (psym_dsp->input_block()) 
                    { 
                  //get the corresponding output block number
                    INT onum = psym_dsp->output_blk_no(); 
                    
                  //if we haven't already seen this output block 
                    if (oblk_nums.find_elem (onum) == -1) 
                        { 
                      //write out the output block 
                        o_obj_entry.oblk_number = onum; 
                        o_obj_entry.size = psym_dsp->input_block()->oblk_size(); 
                        strm.write (&o_obj_entry, sizeof (OBLK_OBJ_ENTRY), sts); 
                        if (!sts.ok()) return; 
     
                      //add this output block to the list of those already written 
                        oblk_nums.append (onum);
                        }
                    }
                }
            } 
        } 
    }


/*-h-   VOID PAT_INFO::write_ssd_oblk_tbl (STRM &strm, STS &sts) 
 * 
 *      STRM            &strm       - strm to write to
 *      STS             &sts        - returned status 
 * 
 *      Writes the SSD record block info in the format described in 
 *      object_file.hxx: 
 * 
 *          REC_HEADER              (type of record and length)
 *              LWORD               (number of blocks) 
 *              for each block 
 *                  OBLK_OBJ_ENTRY  (block number, size of output block)
 *          
 */ 
 
VOID PAT_INFO::write_ssd_oblk_tbl (STRM &strm, STS &sts) 
    { 
    PSYM_SSD_BLK    *sym;
    LCOUNT          len = 0;
    LCOUNT          num_blks = 0; 
    INT             i; 
    LWORD           num_blocks = 0; 
    OBLK_OBJ_ENTRY  o_obj_entry;
    WORD            index;
    BLK_ENTRY       *be;

  //determine the total number of output blocks 
    num_blocks = (LWORD)ssd_blk_count();

  //if there aren't any blocks to write, don't bother 
    if (!num_blocks) 
        return;

  //calculate the total length of the record 
    len = sizeof (LWORD) + (num_blocks * sizeof (OBLK_OBJ_ENTRY));

  //write out the record header 
    write_rec_hdr (SSD_BLK_TYPE_REC, len, strm, sts); 
    if (!sts.ok()) return; 

  //write the number of record blocks
    strm.write (num_blocks, sts); 
    if (!sts.ok()) return;

  //loop through each block used in this pattern
    for (i = 0; i < (int)num_blocks; i++)
        { 
      // Get the index for each block
        index = ssd_get_blk(i);
        be = (BLK_ENTRY *)ssdo[index];
        sym = (PSYM_SSD_BLK *)be->sym()->val;

      //write out the record block 
        o_obj_entry.oblk_number = index; 
        o_obj_entry.size = sym->dim_size(); 
        strm.write (&o_obj_entry, sizeof (OBLK_OBJ_ENTRY), sts); 
        if (!sts.ok()) return; 
        }
    } 

/*-h-   BOOL PAT_INFO::new_blks (BLK_USE_LL *bul, WORD *pin_list) 
 * 
 *      BLK_USE_LL      *bul        - array of blocks used by each channel of 
 *                                    the device (vms or spg) 
 *      WORD            *pin_list   - list of device pins.  First word ([0]) is 
 *                                    the count of valid pins 
 * 
 *      returns YES if any of the blocks in the 'bul' lists are new, NO otherwise
 */ 
 
BOOL PAT_INFO::new_blks (BLK_USE_LL *bul, WORD *pin_list) 
    { 
    WORD    num_chans = pin_list[0]; 
    BLK_USE *b; 
    INT     i;
 
    for (i = 1; i <= num_chans; i++)  
        {
        BLK_USE_LL &bl = bul[pin_list[i]]; 
        for (b = bl.iterate(); b; b = bl.next()) 
            if (b->is_new() && b->use_cnt()) 
                return (YES); 
        } 
 
    return (NO);
    }

/*-h- VOID PAT_INFO::write_meas_mcode(STRM &obj, STS &sts)
 *
 *   STRM           &obj       - object file to write into
 *   STS            &sts       - returned status
 *   
 *   Writes into object file the meas microcode record
 *   See include/object_file.hxx for the records' format 
 */
VOID PAT_INFO::write_meas_mcode(STRM &obj, STS &sts)
    {
    LCOUNT         mnum, len, size = 0;
    COUNT          i;
    BLK_USE       *b;
    VMS8_MBLOCK   *mblk;             //pointer to measure block
    BLK_ENTRY     *mblk_entry;
    PSYM_DSP      *psym_dsp;
    LCOUNT         num_blks = 0;
    COUNT          num_chans = pm_header.vms8_pins[0];


    if (num_chans == 0)
        return;

    //length of the record

    len = sizeof(WORD) + num_chans * sizeof(LWORD);

    for(i = 1; i <= num_chans; i++)
        {
        num_blks = pm_header.number_vms8_meas_blocks[pm_header.vms8_pins[i] - 1];

        len += (num_blks * sizeof(MBLK_OBJ_ENTRY));

        }

    write_rec_hdr( ( VMS8_MSR_BLK_TYPE_REC), len, obj, sts);
    CHECK_STS;

    obj.write_data(&num_chans, sizeof(WORD), sts);    //write the number of vms chans
    CHECK_STS;

    for(i = 1; i <= num_chans; i++)
        {
        num_blks = pm_header.number_vms8_meas_blocks[pm_header.vms8_pins[i] - 1];

        obj.write_data(&num_blks, sizeof(LWORD), sts);    //write the number of input blocks
        CHECK_STS;
  
        BLK_USE_LL & bl = pc_info->mblks8[pm_header.vms8_pins[i]];
        for(b = bl.iterate(); b; b = bl.next())
            {
            if(b->use_cnt())
                {
                mnum = b->block(); //take mblock number
                mblk_entry = vms8m[mnum]; //find measure block entry
                psym_dsp = (PSYM_DSP *)mblk_entry->sym()->val;
                mblk = psym_dsp->meas_block();
//j Why are there items if the list of measure blocks that are not measure blocks??
                if(mblk)   
                    {
                  //write the block number and use count
                    b->write_use_obj_entry (obj, sts);
                    CHECK_STS;
 
                  //write out the measure block itself
                    mblk->write (obj, sts); 
                    CHECK_STS;
                    }                          
                }
            }
        }
    return;
    }

/*-h- VOID PAT_BUFF::write_dsp_mcode(OBJ_REC_TYPE rec_type, STRM &obj, STS &sts)
 *
 *   OBJ_REC_TYPE   rec_type   - type of the record to be written out
 *   STRM           &obj       - object file to write into
 *   STS            &sts       - returned status
 *   
 *   Writes into object file the dsp microcode record
 *   See include/object_file.hxx for the records' format 
 */
VOID PAT_BUFF::write_dsp_mcode(OBJ_REC_TYPE rec_type, STRM &obj, STS &sts)
    {
    MCODE_HDR      mcode_hdr;
    PAT_STMT      *stmt;
    UCODE_TYP      ucode_type;
    LWORD          len = 0;                                      
    COUNT          index, entry_size;  //size of mcode entry to write
    INT            chan;
    INT            offset; //offset in data portion of a cpm vector
    WORD           chan_list[MAX_VMS8 + 1];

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

        case VMS8_MSR_BLK_TYPE_REC:
            entry_size = sizeof(VMS8_MBLOCK_ENTRY);
            ucode_type = VMS8_UCODE_TYP;
            break;
                    
        case  SPGS_MCODE_TYPE_REC:
            entry_size = sizeof(SPG_UCODE_ENTRY);
            ucode_type = SPGS_UCODE_TYP;
            break;

        case  SPGR_MCODE_TYPE_REC:
            entry_size = sizeof(SPG_UCODE_ENTRY);
            ucode_type = SPGR_UCODE_TYP;
            break;

        default :
            sts.error(BAD_TYPE, "Wrong dsp code type in write_dsp_mcode");
            break;
        }
    mcode_hdr.num_chans = dsp_channels(chan_list, ucode_type); //create list of chans

    if (!mcode_hdr.num_chans)
        return;
                                    
                                    
    //the length of the record
    len = sizeof(MCODE_HDR) + mcode_hdr.num_chans *
            ( sizeof(WORD) + mcode_hdr.num_cpm_vect * entry_size);
    
    write_rec_hdr(rec_type, len, obj, sts);  //write the record header
    CHECK_STS;

    obj.write_data(&mcode_hdr, sizeof(MCODE_HDR), sts);    //write the microcode header
    CHECK_STS;

    if(mcode_hdr.num_chans) //write microcode  for each cpm vector
        {
        obj.write_data (chan_list, mcode_hdr.num_chans * sizeof(WORD), sts); //write channels
        CHECK_STS;

        for(index = 0, chan = chan_list[index]; chan; index++, chan = chan_list[index]) //vms channels loop 
            {
            for(stmt = slist.iterate() ; stmt; stmt = slist.next()) //vectors loop
                {
#ifdef DONT_WRITE_ERRORS
                if (stmt->error())
                    continue;   
#endif
                if(stmt->stype() == CPM_VECTOR_STMT)
                    {
                    switch (rec_type)               //set up data for the record
                        {
                        case VMS20_MCODE_TYPE_REC:
                            offset = vms20_offset(chan);
                            break;
                        case VMS8_MCODE_TYPE_REC:
                            offset = vms8_offset(chan);
                            break;
                        case VMS8_MSR_BLK_TYPE_REC:    
                            offset = vms8_offset(chan) + sizeof(VMS8_UCODE_ENTRY) / 2;
                            break;
                        case  SPGS_MCODE_TYPE_REC:
                            offset = spgs_offset(chan);
                            break;
                        case  SPGR_MCODE_TYPE_REC:
                            offset = spgr_offset(chan);
                            break;
                        default:
                            sts.error(BAD_TYPE, "Wrong vms vector channel in write_dsp_mcode");
                            break;                            
                        }  // switch
                    
                    (CPM_VECTOR *)(stmt->pdata)->object_file_data( offset, entry_size, obj, sts);
                    CHECK_STS;
                    }  // if stmt->stype 
                }  // for stmt
            } // for index 
        }  // if mcode_hdr.num_chans
    return;
    }

/*-h-   VOID PAT_BUFF::incr_load_dsp_mcode (VECT_INFO_LL &cpm, OBJ_REC_TYPE rec_type, STRM &obj, 
 *                                          STS &sts)
 *
 *      VECT_INFO_LL    &cpm        - list of modified cpm vectors
 *      OBJ_REC_TYPE    rec_type    - type of the record to be written out
 *      STRM            &obj        - object file to write into
 *      STS             &sts        - returned status
 *   
 *      Writes out the specified ucode for the modified vectors.
 *      See include/object_file.hxx for the records' format 
 */
VOID PAT_BUFF::incr_load_dsp_mcode (VECT_INFO_LL &cpm, OBJ_REC_TYPE rec_type, STRM &obj, STS &sts)
    {
    MCODE_HDR       mcode_hdr;
    UCODE_TYP       ucode_type;
    LWORD           len = 0;                                      
    COUNT           index, entry_size;          //size of mcode entry to write
    INT             chan;
    INT             offset;                     //offset in data portion of a cpm vector
    WORD            chan_list[MAX_VMS8 + 1];

  //determine the number of vectors and return if there are none
    mcode_hdr.num_cpm_vect = cpm.size();
    if (!mcode_hdr.num_cpm_vect)
        return;

    switch (rec_type)               //set up data for the record
        {
        case VMS20_MCODE_TYPE_REC:
            entry_size = sizeof (VMS20_UCODE_ENTRY);
            ucode_type = VMS20_UCODE_TYP;
            break;

        case VMS8_MCODE_TYPE_REC:
            entry_size = sizeof(VMS8_UCODE_ENTRY);
            ucode_type = VMS8_UCODE_TYP;
            break;

        case VMS8_MSR_BLK_TYPE_REC:
            entry_size = sizeof(VMS8_MBLOCK_ENTRY);
            ucode_type = VMS8_UCODE_TYP;
            break;
                    
        case  SPGS_MCODE_TYPE_REC:
            entry_size = sizeof(SPG_UCODE_ENTRY);
            ucode_type = SPGS_UCODE_TYP;
            break;

        case  SPGR_MCODE_TYPE_REC:
            entry_size = sizeof(SPG_UCODE_ENTRY);
            ucode_type = SPGR_UCODE_TYP;
            break;

        default :
            sts.error(BAD_TYPE, "Wrong dsp code type in write_dsp_mcode");
            return;
        }
    mcode_hdr.num_chans = dsp_channels(chan_list, ucode_type); //create list of chans

    if (!mcode_hdr.num_chans)
        return; 
                                   
  //the length of the record is the sizeof the header plus the data for each channel
  //Each channel has a word for the channel number and data for each vector.
  //the data for each vector is the ucode plus the address (an lword)
    len = sizeof(MCODE_HDR) + mcode_hdr.num_chans *
            ( sizeof(WORD) + mcode_hdr.num_cpm_vect * (entry_size + sizeof (LWORD)));
    
  //write the record header
    write_rec_hdr(rec_type, len, obj, sts);  
    CHECK_STS;

  //write the microcode header
    obj.write_data(&mcode_hdr, sizeof(MCODE_HDR), sts);    
    CHECK_STS;

  //write the list of channels
    obj.write_data (chan_list, mcode_hdr.num_chans * sizeof(WORD), sts); 
    CHECK_STS;

  //loop through each channel
    for(index = 0, chan = chan_list[index]; chan; index++, chan = chan_list[index]) 
        {
      //determine where the data for this ucode is in the vector
        switch (rec_type)               
            {
            case VMS20_MCODE_TYPE_REC:
                offset = vms20_offset (chan);
                break;
            case VMS8_MCODE_TYPE_REC:
                offset = vms8_offset (chan);
                break;
            case VMS8_MSR_BLK_TYPE_REC:    
                offset = vms8_offset (chan) + sizeof (VMS8_UCODE_ENTRY) / 2;
                break;
            case  SPGS_MCODE_TYPE_REC:
                offset = spgs_offset (chan);
                break;
            case  SPGR_MCODE_TYPE_REC:
                offset = spgr_offset (chan);
                break;
            default:
                sts.error(BAD_TYPE, "Wrong dsp channel vector type in incr_load_dsp_mcode");
                break;
            }  // switch

      //loop through each modified vector
        for (VECT_INFO *vect = cpm.iterate(); vect; vect = vect->next())
            {
          //write the offset of this vector
            obj.write ((LWORD) vect->vect_offset());

          //write the ucode for this vector
            vect->cpm_vect()->object_file_data (offset, entry_size, obj, sts);
            if (!sts.ok())
                return; 
           }  // for stmt
        } // for index 
    return;
    }

/*-h- COUNT PAT_BUFF::dsp_channels(WORD *chan_list,UCODE_TYP ucode_typ )
 *
 *   WORD      *chan_list  - array of dsp channel numbers to fill out
 *   UCODE_TYP ucode_typ   - type of dsp microcode
 *   
 *   Fill out chan_list array with dsp channels numbers
 *   of ucode_typ type.
 *   Returns the number of dsp channels declared.
 */
COUNT PAT_BUFF::dsp_channels(WORD *chan_list, UCODE_TYP ucode_typ)
    {
    UCODE_DATA_LL *ucode;
    UCODE_DATA    *u_data;                                  
    COUNT          index;
    PAT_HDR       *phdr;
    PAT_STMT      *active_stmt;

    if (!pat_hdr || !(active_stmt  = pat_hdr->active()))
        return (0);
    phdr = (PAT_HDR *)active_stmt->pdata;
    ucode = &phdr->ucode;

    if (!ucode)
        return 0;

    for (u_data = ucode->iterate(), index = 0; u_data; u_data = ucode->next())
        {
        if(u_data->ucode == ucode_typ)
            {
            (chan_list)[index]  = u_data->dev_num;
            index++;
            }
        }                         
    (chan_list)[index] = 0;            
    return(index);

    }

/*-h- VOID dump_source_stamps(BYTE *src_rec,STRM &strm , STS &) 
 *                               
 *  BYTE *src_rec    - pointer to the source stamps record
 *  STRM &strm       - stream to dump to 
 *  STS  &           - returned status (not used)
 *  
 *  Dumps sources' names and modification dates of modules files
 *  
*/
VOID dump_source_stamps (BYTE *src_rec, STRM &strm, STS &) 
    {
    BYTE *ptr = src_rec;
    LCOUNT mod_used, index;
    char tb[32];

    ptr += sizeof(REC_HEADER); //skip record header; now points to pat module files' name
    strm.printf("Module file : %s\n", ptr);
    ptr += 1024;               //points to modification date
    strm.printf("Modification date : %s\n", ctime_r((LCOUNT *)ptr, tb));    
    ptr += sizeof(LCOUNT);     //points to programs' name
    strm.printf("Program file : %s\n", ptr);
    ptr += 1024;               //points to modification date
    strm.printf("Modification date : %s\n", ctime_r((LCOUNT *)ptr, tb));    
    ptr += sizeof(LCOUNT);     //points to number of used modules
    mod_used = *(LCOUNT *)ptr; //take the number of used modules
    ptr += sizeof(LCOUNT);
    strm.printf("Modules used : \n");
    for (index = 0; index < mod_used; index++)
        {
        strm.printf("\tFile : %s\n", ptr);
        ptr += 1024;  
        strm.printf("\tModification date : %s\n", ctime_r((LCOUNT *)ptr, tb));    
        ptr += sizeof(LCOUNT);
        }
    if(!index)
        strm.printf("\tNone\n\n", ptr);
    return;    
    }

/*-h- VOID dump_pat_offsets(BYTE *pat_offsets, LCOUNT num_patterns,STRM &strm, STS &sts)
 *                               
 *  BYTE   *pat_offsets   - pointer to pattern the beginning of offset records
 *  LCOUNT num_patterns   - number of patterns
 *  STRM   &strm          - stream to dump to 
 *  STS    &sts           - returned status
 *  
 *  Dumps names of the midule's patterns and offsets of 
 *  their headers in the object file.
 *  The num_patterns parameter does not include pattern 1(module itself)
 *  
*/
VOID dump_pat_offsets(BYTE *pat_offsets, LCOUNT num_patterns, STRM &strm, STS &sts)
    {
    LCOUNT index;
    BYTE *ptr = pat_offsets;
    REC_HEADER  *rec_header;
    PAT_OFF     *pat_off;
    
    for(index = 0; index < num_patterns + 1; index ++)
        {
        rec_header = (REC_HEADER *)ptr;
        if(rec_header->rec_type != PAT_OFFSET_TYPE_REC)
            {
            sts.error(BAD_TYPE, "Not a pattern offset record");
            return;
            }
        ptr += sizeof(REC_HEADER);
        pat_off = (PAT_OFF *)ptr;
        ptr += sizeof(PAT_OFF);
        strm.printf("Pattern %d: %s [offset %08X]\n", pat_off->pat_number,
                    (TEXT *)ptr, pat_off->pat_hdr_offs);
        ptr = (BYTE *)pat_off + rec_header->length;   //points to the next pat offset record
        }
    strm.printf("\n");
    return;
    }



/*-h- VOID check_obj_file(HDR_CONST *hdr_const, TEXT *pathname, STRM &strm, STS &sts) 
 *                               
 *  HDR_CONST  *hdr_const  - pointer to the information from 
 *                           an object file to check
 *  TEXT       *pathname   - pathname of the file to check
 *  STRM       &strm       - stream to dump to 
 *  STS        &sts        - returned status
 *  
 *  Checks the object file mark, and print out system statistics
*/
VOID check_obj_file(HDR_CONST *hdr_const,TEXT *pathname , STRM &strm, STS &sts) 
    {
    if(hdr_const->object_file_mark != OBJECT_FILE_MARK)
        {
        sts.error (INVALID_MODULE, "%s is not a pattern object file", pathname);
        return;
        }
    if (hdr_const->compat_version != OBJECT_FILE_VERSION)
        {
        sts.error (INVALID_MODULE, "%s is in an obsolete object module format", pathname);
        return;
        }
    strm.printf("OBJECT FILE : '%s'\n\n", pathname);
    strm.printf("File creation system: \n\tRelease - %d\n\tVersion - %d\n", 
                hdr_const->release, hdr_const->version);
    strm.printf("\nNumber of statements in module : %d\nNumber of patterns  in  module : %d\n",     
                hdr_const->num_mod_stmt, hdr_const->num_patterns);
                
    return;
    }

/*-h- VOID dump_offsets(PAT_HDR_REC *pat_header, STRM &strm)
 *                               
 *  PAT_HDR_REC *pat_header - pattern header record structure
 *  STRM        &strm       - stream to dump to 
 *                        
 *  Dumps offsets of various object file records for a pattern
*/
VOID dump_offsets(PAT_HDR_REC *pat_header, STRM &strm)
    {         
    strm.printf("\nPattern records offsets in the object file :\n");
    strm.printf("---------------------------------------------\n\n");
    strm.printf("DSP fcts file name :  %8X\n", pat_header->dsp_file_name_offs);
    strm.printf("Channels list :       %8X\n", pat_header->channels_list_offs);
    strm.printf("UCODE list :          %8X\n", pat_header->ucode_list_offs);
    strm.printf("WCM table :           %8X\n", pat_header->wcm_table_offs);
    strm.printf("ACM table :           %8X\n", pat_header->acm_table_offs);
    strm.printf("CPM data A  :         %8X\n", pat_header->cpm_data_a_offs);
    strm.printf("CPM data B  :         %8X\n", pat_header->cpm_data_b_offs);
    strm.printf("SSD Drive Data  :     %8X\n", pat_header->ssd_drv_offs);
    strm.printf("SSD Compare Data  :   %8X\n", pat_header->ssd_cmp_offs);
    strm.printf("SSD Record Data  :    %8X\n", pat_header->ssd_rec_offs);
    strm.printf("CPM microcode  :      %8X\n", pat_header->cpm_microcode_offs);
    strm.printf("DPM data A  :         %8X\n", pat_header->dpm_data_a_offs);
    strm.printf("DPM data B  :         %8X\n", pat_header->dpm_data_b_offs);
    strm.printf("DPM microcode  :      %8X\n", pat_header->dpm_microcode_offs);
    strm.printf("Label table :         %8X\n", pat_header->label_table_offs);
    strm.printf("Expression table :    %8X\n", pat_header->expr_table_offs);
    strm.printf("SSD Record blocks :   %8X\n", pat_header->ssd_rec_block_table_offs);
    strm.printf("VMS20 output blocks : %8X\n", pat_header->vms20_output_block_table_offs);
    strm.printf("VMS20 input blocks :  %8X\n", pat_header->vms20_input_block_table_offs);
    strm.printf("VMS20 microcode :     %8X\n", pat_header->vms20_mcode_offs);
    strm.printf("VMS8 output blocks :  %8X\n", pat_header->vms8_output_block_table_offs);
    strm.printf("VMS8 input blocks :   %8X\n", pat_header->vms8_input_block_table_offs);
    strm.printf("VMS8 measure blocks : %8X\n", pat_header->vms8_msr_blk_offs);
    strm.printf("VMS8 microcode :      %8X\n", pat_header->vms8_mcode_offs);
    strm.printf("SPGS microcode :      %8X\n", pat_header->spgs_mcode_offs);
    strm.printf("SPGS output blocks :  %8X\n", pat_header->spgs_output_block_table_offs);
    strm.printf("SPGR microcode :      %8X\n", pat_header->spgr_mcode_offs);
    strm.printf("SPGR output blocks :  %8X\n", pat_header->spgr_output_block_table_offs);
    
    strm.printf("\n");
    return;
    }

/*-h-   TEXT *fmt_pin_list (WORD *list, TEXT *buff, LCOUNT max_size) 
 * 
 *      WORD        *list       - list to format 
 *      TEXT        *buff       - destination buffer for list 
 *      LCOUNT      max_size    - maximum number of possible elements in list 
 * 
 *      formats the list into buff and returns a pointer to buff 
 */ 
 
TEXT *fmt_pin_list (WORD *list, TEXT *buff, LCOUNT max_size) 
    { 
    LCOUNT  len; 
    LCOUNT  i;
 
    len = list[0]; 
    if (len > max_size) 
        len = max_size; 
 
    strcpy (buff, "<: ");
    for (i = 1; i <= len; i++) 
        { 
        sprintf (buff + strlen(buff), "%d", list[i]); 
        if (i < len) 
            strcat (buff, ", "); 
        } 
    strcat (buff, " :>"); 
 
    return (buff);

    }            

/*-h- VOID dump_tc_globals(PM_HEADER & pm_header, STRM &strm)
 *                               
 *  PM_HEADER & pm_header - the structure with pattern global
 *                          information for TC
 *  STRM        &strm     - stream to dump to 
 *                        
 *  Dumps the information for a pattern contained in PM_HEADER structure
 *  of object file
 */
VOID dump_tc_globals(PM_HEADER & pm_header, STRM &strm)
    {           
    TEXT    buff[4096];

    strm.printf ("pattern number        = %d\n", pm_header.pattern_number);
    strm.printf ("pattern Name          = %s\n", pm_header.pattern_name);
    strm.printf ("Number of statements  = %d\n", pm_header.num_pat_stmt);
    strm.printf ("Pins                  = %s\n", fmt_pin_list (pm_header.data_pins, buff, NO_DIG_PINS));
    strm.printf ("Number of dual pins   = %d\n", pm_header.num_dual);
    strm.printf ("WCM pins              = %s\n", fmt_pin_list (pm_header.wcm_pins, buff, NO_DIG_PINS));
    strm.printf ("Formatter boards      = %s\n", fmt_pin_list (pm_header.formatter_boards, buff, NO_DIG_PINS/4));
    strm.printf ("Number of cpm labels  = %d\n", pm_header.number_cpm_labels);
    strm.printf ("Number of dpm labels  = %d\n", pm_header.number_dpm_labels);
    strm.printf ("Number of expressions = %d\n", pm_header.number_expression_terms);
    strm.printf ("Number of cpm vectors = %d\n", pm_header.cpm_required);
    strm.printf ("Number of dpm vectors = %d\n", pm_header.dpm_required);
    strm.printf ("SSD drive pins        = %s\n", fmt_pin_list (&pm_header.ssd_pins[0], buff, NO_DIG_PINS));
    strm.printf ("SSD compare pins      = %s\n", fmt_pin_list (&pm_header.ssd_pins[pm_header.number_ssd_drv + 1], buff, NO_DIG_PINS));
    strm.printf ("SSD record pins       = %s\n", fmt_pin_list (&pm_header.ssd_pins[pm_header.number_ssd_drv + pm_header.number_ssd_cmp + 2], buff, NO_DIG_PINS));
    strm.printf ("VMS20 channels        = %s\n", fmt_pin_list (pm_header.vms20_pins, buff, NO_DSP_PINS));
    strm.printf ("VMS8 channels         = %s\n", fmt_pin_list (pm_header.vms8_pins, buff, NO_DSP_PINS));
    strm.printf ("SPGS channels         = %s\n", fmt_pin_list (pm_header.spgs_pins, buff, NO_SPG_PINS));
    strm.printf ("SPGR channels         = %s\n", fmt_pin_list (pm_header.spgr_pins, buff, NO_SPG_PINS));
    strm.printf ("Number of WCM         = %d\n", pm_header.number_wcm_entries);
    strm.printf ("Number of shd WCM     = %d\n", pm_header.number_shd_wcm);
    strm.printf ("SSD rate multiplier   = %d\n", pm_header.ssd_rate);
    strm.printf ("SSD number rec blks   = %d\n", pm_header.number_ssd_record_blks);
    strm.printf ("SSD record blk size   = %d\n", pm_header.size_ssd_record_blks);
    }


/*-h- BYTE *check_record_header(STRM &obj, OBJ_REC_TYPE rec_type, STS & sts)
 *                               
 *  STRM            &obj      - object file with a record 
 *  OBJ_REC_TYPE    rec_type  - type of record
 *  STS             &sts      - returned status
 *
 *  Reads a records header from an  object file;
 *  checks the type of the record;
 *  allocates space for the record in memory;
 *  returns pointer to the allocated memory.
*/
BYTE *check_record_header(STRM &obj, OBJ_REC_TYPE rec_type, STS & sts)
    {
    REC_HEADER rec_header;
    BYTE      *record;

    obj.read_data(&rec_header, sizeof(REC_HEADER), sts, YES);
    CHECK_STS(0);
    if(rec_header.rec_type != rec_type)
        {
        sts.error(BAD_TYPE, "Can't find object file record %d", rec_type);
        return(0);
        }
    record = new BYTE[rec_header.length]; //allocate space for the record
    obj.read_data(record , rec_header.length, sts, YES);
    CHECK_STS(0);     

    return(record);
    }

/*-h- VOID dump_dsp_mcode(OBJ_REC_TYPE rec_type, F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  OBJ_REC_TYPE rec_type - type of a record
 *  F_STRM       &obj     - object file to dump a record from
 *  STRM         &strm    - stream to dump to 
 *  STS          &sts     - returned status
 *
 *  Dumps dsp microcode record from an object file 
*/
VOID dump_dsp_mcode(OBJ_REC_TYPE rec_type, F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD num_cpm_vect;
    WORD  num_chans;
    const char *mcode_type;
    COUNT  size ;      //how many words in mcode entry

    MCODE_HDR *mcode_hdr = (MCODE_HDR *)check_record_header(obj, rec_type , sts);
    CHECK_STS;
    num_cpm_vect = mcode_hdr->num_cpm_vect;
    num_chans = mcode_hdr->num_chans;
    WORD *chans = (WORD *)(mcode_hdr + 1);
    WORD *mcode = chans + num_chans;
    switch(rec_type)    
        {
        case VMS20_MCODE_TYPE_REC:
            mcode_type = "VMS20 MICROCODE ";
            size = sizeof(VMS20_UCODE_ENTRY) / sizeof(WORD);
            break;
        case VMS8_MCODE_TYPE_REC:
            mcode_type = "VMS8 MICROCODE ";
            size = sizeof(VMS8_UCODE_ENTRY) / sizeof(WORD);
            break;       
        case VMS8_MSR_BLK_TYPE_REC:    
            mcode_type = "VMS8 MEASURE BLK ";
            size = sizeof(VMS8_MBLOCK_ENTRY) / sizeof(WORD); 
            break;
        case SPGS_MCODE_TYPE_REC:
            mcode_type = "SPGS MICROCODE ";
            size = sizeof(SPG_UCODE_ENTRY) / sizeof(WORD);
            break;
        case SPGR_MCODE_TYPE_REC:
            mcode_type = "SPGR MICROCODE ";
            size = sizeof(SPG_UCODE_ENTRY) / sizeof(WORD);
            break;
        default:
            strm.printf("Wrong dsp micro record type in dump_dsp_mode");
            break;
        }

    strm.printf("%s \n", mcode_type);
    for(COUNT i = 0; i < num_chans; i++)  //number channels loop
        {
        strm.printf("Channel %d : ", chans[i]);
        for (LCOUNT index = 0; index < (int)num_cpm_vect; index++)  //num cpm vectors loop
            {
            for (COUNT ii = 0; ii < size; ii++, mcode++)  //size of entry loop
                strm.printf(" %04x", *mcode);
            } //end num cpm vectors loop
        strm.printf("\n");
        } //end number channels loop
    strm.printf("\n");
 
    delete(mcode_hdr);
    return;
    }


/*-h- VOID dump_meas_mcode(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM       &obj     - object file to dump a record from
 *  STRM         &strm    - stream to dump to 
 *  STS          &sts     - returned status
 *
 *  Dumps vms8 measure microcode record from an object file 
*/
VOID dump_meas_mcode(F_STRM &obj,  STRM &strm, STS & sts)
    {
    WORD    *data, *mem_ptr;
    WORD    num_tbls; 
    WORD    tcntr;
    LWORD   num_blks, bcntr;
    MBLK_OBJ_ENTRY *tbl;

    mem_ptr  = (WORD *)check_record_header(obj, VMS8_MSR_BLK_TYPE_REC , sts);
    CHECK_STS;

    data = mem_ptr;
    num_tbls = *data++;

    strm.printf("VMS8 INPUT BLOCKS TBL : [%d Tables]\n", num_tbls);

    for (tcntr = 0; tcntr < num_tbls; tcntr++)
        {
        num_blks = *(LWORD *)data;
        data += (sizeof(LWORD)/sizeof(WORD));

        strm.printf("    Table #%d [%d Measure Blocks]\n", tcntr+1, num_blks);

        for (tbl = (MBLK_OBJ_ENTRY *)data, bcntr = 0; bcntr < num_blks; bcntr++, tbl++)
            strm.printf("    MEAS BLOCK #%d - [B] 0X%04X [T] 0X%08X  [L] 0X%04X  [IBLK] 0X%04X  [CTRL] 0X%04X\n",
                      tbl->mblock_num, tbl->ucode.burst_ctrl, tbl->ucode.tgen_count, 
                      tbl->ucode.loop_ctrl, tbl->ucode.vms8_input_adr, tbl->ucode.control);

        data = (WORD *)tbl;
        }
    delete(mem_ptr);
    return;
    }


/*-h- VOID dump_dsp_file_name(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps dsp functions file name from an object file
*/
VOID dump_dsp_file_name(F_STRM &obj, STRM &strm,  STS & sts)
    {
    TEXT *name = (TEXT *)check_record_header(obj, OBJ_STRING_TYPE_REC , sts);
    CHECK_STS;
    strm.printf("DSP functions file name : %s\n", name);
    
    delete(name);
    return;
    }

/*-h- VOID dump_chan_list(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps dump channels list record from an object file 
*/
VOID dump_chan_list(F_STRM &obj, STRM &strm,  STS & sts)
    {
    WORD       *channels, num_chans;
    LCOUNT     index;

    channels = (WORD *)check_record_header(obj, CHAN_LIST_TYPE_REC, sts);
    CHECK_STS;
    num_chans = *channels;
                                        
    strm.printf("Number of channels defined : %d\n", num_chans);
    strm.printf("Channels defined :\t");
    for(index = 0; index < num_chans ; index ++)
        {
        if(index)
            strm.printf(",");
        strm.printf("%d", *(channels + 1 + index) );  //skip one word with num_chans
        }                                          
    strm.printf("\n");

    delete(channels);
    return;
    }

/*-h- VOID dump_ucode_list(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM   &strm  - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps ucode list record from an object file 
*/
VOID dump_ucode_list(F_STRM &obj, STRM &strm,  STS & sts)
    {
    WORD        *ucodes;
    WORD        num_ucodes;
    UCODE_ENTRY *ucode_entry;
    LCOUNT      index;

    ucodes = (WORD *)check_record_header(obj, UCODE_LIST_TYPE_REC , sts);
    CHECK_STS;
    num_ucodes = *ucodes;  //number of microcodes
    ucode_entry = (UCODE_ENTRY *)(ucodes + 1);   //points to microcode entries

    strm.printf("Microcode defined :\t");
    for(index = 0; index < num_ucodes; index ++, ucode_entry++)
        {
        if(index)
            strm.printf(", ");
        switch(ucode_entry->ucode)
            {
            case SSD_VECTOR_TYP:
                strm.printf("SSD ");
                break;
            case CPM_UCODE_TYP:
                strm.printf("CODE ");
                break;
            case VMS8_UCODE_TYP:
                strm.printf("VMS8 ");
                break;
            case VMS20_UCODE_TYP:
                strm.printf("VMS20 ");
                break;
            case SPGS_UCODE_TYP:
                strm.printf("SPGS ");
                break;
            case SPGR_UCODE_TYP:
                strm.printf("SPGR ");
                break;
            default:
                strm.printf("Wrong microcode in dump_ucode_list\n");
                break;
            }
        strm.printf("%d", ucode_entry->dev_num);
        }                                          
    strm.printf("\n");

    delete(ucodes);
    return;

    }
/*-h- VOID dump_wcm_table(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps wcm table record from an object file 
*/
VOID dump_wcm_table(F_STRM &obj,  STRM &strm, STS & sts)
    {
    WORD          num_chans, line, *val;
    LCOUNT        num_entries, elem, index;
    WCM_OBJ_ENTRY *entry;

    WCM_HEAD *wcm_head = (WCM_HEAD *)check_record_header(obj,WCM_TBL_TYPE_REC ,sts);
    CHECK_STS;
    num_chans = (wcm_head->num / sizeof(WORD))/2;   //num is in bytes and for both a & b
    num_entries = wcm_head->num_entries - wcm_head->num_shd_entries;
    entry = (WCM_OBJ_ENTRY *)(wcm_head + 1);        
    strm.printf("WCM table [%d entries] :\n", num_entries);
    for(index = 0; index < num_entries; index++)
        {  
        strm.printf ("Index = %d\n\tUse Count = %d  SHD Use Count = %d\n",
                             entry->wcm_index, entry->use_cnt, entry->shd_use_cnt);
        strm.printf("WCM Values :\n\tA: ");
        for (line = 0, elem = 0, val = (WORD *)(entry + 1); elem < num_chans; line = line + 2 ,elem++, val++)
            {
            strm.printf ("[%04X] ", *val);
            if (line == 10)
                {
                strm.printf ("\n"); 
                line = 0;
                }
            }
        entry = (WCM_OBJ_ENTRY *)val;  //points to next entry
        strm.printf ("\n");   
        }             
    for(index = 0; index < num_entries; index++)
        {  
        strm.printf ("Index = %d\n\tUse Count = %d  SHD Use Count = %d\n",
                             entry->wcm_index, entry->use_cnt, entry->shd_use_cnt);
        strm.printf("WCM Values :\n\tB: ");
        for (line = 0, elem = 0, val = (WORD *)(entry + 1); elem < num_chans; line = line + 2 ,elem++, val++)
            {
            strm.printf ("[%04X] ", *val);
            if (line == 10)
                {
                strm.printf ("\n"); 
                line = 0;
                }
            }
        entry = (WCM_OBJ_ENTRY *)val;  //points to next entry
        strm.printf ("\n");   
        }             
    delete(wcm_head);
    return;
    }      

/*-h- VOID dump_acm_table(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps acm table record from an object file 
*/
VOID dump_acm_table(F_STRM &obj,  STRM &strm, STS & sts)
    {
    WORD          *val;
    LCOUNT        num_boards, num_entries, elem, index;

    ACM_HEAD *acm_head = (ACM_HEAD *)check_record_header(obj,ACM_TBL_TYPE_REC ,sts);
    CHECK_STS;
    num_boards = acm_head->num_boards;
    num_entries = acm_head->num_entries - acm_head->num_shd_entries;
    val = (WORD *)(acm_head + 1);        
    strm.printf("ACM table [%d entries] :\n", num_entries);
    for(index = 0; index < num_entries; index++)
        {  
        strm.printf ("Index = %d\n", *val++);
        strm.printf("ACM Values :\n\t");
        for (elem = 0; elem < num_boards; elem++)
            {
            strm.printf (" [%04X] ", *val++);
            }
        strm.printf ("\n");   
        }             
           
    delete(acm_head);                                   
    return;
    }                

/*-h- VOID dump_ssd_d_data(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps ssd drive data record from object file 
*/
VOID dump_ssd_d_data(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD num_vect, data_size, cntr, index, chans;
    WORD *data;
    WORD               drv_bit;

    DATA_HEAD *data_head = (DATA_HEAD *)check_record_header(obj, SSD_DRV_TYPE_REC, sts);
    CHECK_STS;
    num_vect = data_head->num_vect;
    data_size = data_head->data_size;
    strm.printf("SSD DRIVE DATA:\n");
    for(index = 0; index < num_vect; index++)                 // For each vector
        {
        strm.printf ("Next Vector\n");
        for (chans = 0; chans < 16; chans++)  // For each of 16 bits
            {
            data = (WORD *)(data_head + 1); //points to data in the record
            strm.printf("\t");
            drv_bit = (WORD)(0x8000 >> chans);
            strm.printf ("[");
            for (cntr = 0; cntr < data_size; cntr++, data++)  // loop through pins
                {
                strm.printf (((*data & drv_bit) == 0) ? (TEXT*)"0" : (TEXT*)"1");
                }
            strm.printf ("]  ");
            }
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(data_head);
    return;
    }
/*-h- VOID dump_ssd_c_data(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps ssd compare data record from object file 
*/
VOID dump_ssd_c_data(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD num_vect, data_size, cntr, index, chans;
    WORD *d_cmp_h, *d_cmp_l;
    WORD  cmp_bit;

    DATA_HEAD *data_head = (DATA_HEAD *)check_record_header(obj, SSD_DRV_TYPE_REC, sts);
    CHECK_STS;
    num_vect = data_head->num_vect;
    data_size = data_head->data_size;
    strm.printf("SSD COMPARE DATA:\n");
    for(index = 0; index < num_vect; index++)                 // For each vector
        {
        strm.printf ("Next Vector\n");
        for (chans = 0; chans < 16; chans++)  // For each of 16 bits
            {
            d_cmp_l = (WORD *)(data_head + 1); //points to data in the record
            d_cmp_h = d_cmp_l + (data_size / 2);
            strm.printf("\t");
            cmp_bit = (WORD)(1 << (15 - chans));
            strm.printf ("[");
            for (cntr = 0; cntr < (data_size/2); cntr++, d_cmp_h++, d_cmp_l)  // loop through pins
                {
                if ((*d_cmp_h & cmp_bit) == 0)     // High bit = 0
                    {
                    if (((*d_cmp_l) & cmp_bit) == 0)
                        strm.printf("X");
                    else   
                        strm.printf("H");
                    }
                else                            // High bit = 1
                    {
                    if (((*d_cmp_l) & cmp_bit) == 0)
                        strm.printf("L");
                    else   
                        strm.printf("Z");
                    }
                }
            strm.printf ("]  ");
            }
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(data_head);
    return;
    }
/*-h- VOID dump_ssd_r_data(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps ssd record data record from object file 
*/
VOID dump_ssd_r_data(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD num_vect, data_size, cntr, index, chans;
    WORD *data;
    WORD               rec_bit;

    DATA_HEAD *data_head = (DATA_HEAD *)check_record_header(obj, SSD_DRV_TYPE_REC, sts);
    CHECK_STS;
    num_vect = data_head->num_vect;
    data_size = data_head->data_size;
    strm.printf("SSD RECORD DATA:\n");
    for(index = 0; index < num_vect; index++)                 // For each vector
        {
        strm.printf ("Next Vector\n");
        data = (WORD *)(data_head + 1); //points to data in the record
        for (chans = 0; chans < data_size; chans++)  // For however many words
            {
            strm.printf("\t");
            rec_bit = 0x8000;
            strm.printf ("[");
            for (cntr = 0; cntr < 16; cntr++, rec_bit >>= 1)  // loop through all 16 bits
                {
                strm.printf (((*data & rec_bit) == 0) ? (TEXT*)"-" : (TEXT*)"R");
                }
            strm.printf ("]  ");
            }
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(data_head);
    return;
    }
/*-h- VOID dump_cpm_data(BOOL side, F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  BOOL     side - YES if side A, NO if side B
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps cpm data record from object file 
*/
VOID dump_cpm_data(BOOL side,F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD num_vect, data_size, cntr, index;
    WORD *data;
    TEXT  sd = side ? 'A' : 'B';

    DATA_HEAD *data_head = (DATA_HEAD *)check_record_header(obj, CPM_DATA_TYPE_REC , sts);
    CHECK_STS;
    num_vect = data_head->num_vect;
    data_size = data_head->data_size;
    data = (WORD *)(data_head + 1); //points to data in the record
    strm.printf("CPM VECTORS DATA %c\n", sd);
    for(index = 0; index < num_vect; index++)
        {
        strm.printf("\t");
        for (cntr = 0; cntr < data_size; cntr++, data++)
            {
            strm.printf ("%04X ",*data);
            }
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(data_head);
    return;
    }

/*-h- VOID dump_dpm_data(BOOL side,F_STRM &obj, STRM &strm, STS & sts)
 *                                             
 *  BOOL     side - YES if side A, NO if side B
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps dpm data record from object file 
*/
VOID dump_dpm_data(BOOL side,F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD num_vect, data_size, cntr, index;
    WORD *data;
    TEXT  sd = side ? 'A' : 'B';

    DATA_HEAD *data_head = (DATA_HEAD *)check_record_header(obj, DPM_DATA_TYPE_REC , sts);
    CHECK_STS;
    num_vect = data_head->num_vect;
    data_size = data_head->data_size;
    data = (WORD *)(data_head + 1); //pints to data in the record
    strm.printf("DPM VECTORS DATA %c\n", sd);
    for(index = 0; index < num_vect; index++)
        {
        strm.printf("\t");
        for (cntr = 0; cntr < data_size; cntr++, data++)
            {
            strm.printf ("%04X ",*data);
            }
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(data_head);
    return;

    }
/*-h- VOID dump_cpm_mcode(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps cpm mcode record from an object file 
*/
VOID dump_cpm_mcode(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LCOUNT index;
    COUNT  i;
    COUNT  size = sizeof(CPM_UCODE_ENTRY) / sizeof(WORD); //how many words in CPM_UCODE_ENTRY

    LWORD *num_vect = (LWORD *)check_record_header(obj, CPM_MCODE_TYPE_REC , sts);
    CHECK_STS;
    WORD *entry = (WORD *)(num_vect + 1); //points to entries
    strm.printf("CPM VECTORS MICROCODE\n");
    for(index = 0; index < (LCOUNT)*num_vect; index++)
        {
        strm.printf("\t");
        for (i = 0; i < size; i++, entry++)
            strm.printf(" %04x", *entry);
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(num_vect);
    return;
    }                

/*-h- VOID dump_dpm_mcode(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps dpm mcode record from an object file 
*/                 
VOID dump_dpm_mcode(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LCOUNT index;
    COUNT  i;
    COUNT  size = sizeof(DPM_UCODE_ENTRY) / sizeof(WORD); //how many words in DPM_UCODE_ENTRY

    LWORD *num_vect = (LWORD *)check_record_header(obj, DPM_MCODE_TYPE_REC , sts);
    CHECK_STS;
    WORD *entry = (WORD *)(num_vect + 1); //points to entries
    strm.printf("DPM VECTORS MICROCODE\n");
    for(index = 0; index < (LCOUNT)*num_vect; index++)
        {
        strm.printf("\t");
        for (i = 0; i < (int)size; i++, entry++)
            strm.printf(" %04x", *entry);
        strm.printf("\n");
        }
    strm.printf("\n");
    delete(num_vect);
    return;

    }
/*-h- VOID dump_label_table(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps label table record from an object file 
*/
VOID dump_label_table(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD index;
    
    LWORD *num_labels = (LWORD *)check_record_header(obj, LBL_TBL_TYPE_REC , sts);
    CHECK_STS;
    strm.printf("LABELS :\n");
    LBL_OBJ_ENTRY *lbl = (LBL_OBJ_ENTRY *)(num_labels + 1);
    for(index = 0; index < *num_labels; index++, lbl++)
        {
        switch (lbl->lab_type)
            {
            case NO_LTYPE:
                strm.printf ("NO TYPE:");
                break;
            case CPM_LTYPE:
                strm.printf ("CPM LABEL:");
                break;
            case DPM_LTYPE:
                strm.printf ("DPM LABEL:");
                break;
            case CYCLE_LTYPE:
                strm.printf ("COUNT LABEL:");
                break;
            case SPGS_LTYPE:
                strm.printf ("SPGS LABEL:");
                break;
            case SPGR_LTYPE:
                strm.printf ("SPGR LABEL:");
                break;
            case SSD_LTYPE:
                strm.printf ("SSD LABEL:");
                break;
            default:
                strm.printf ("UNKNOWN LABEL TYPE:");
                break;
            }   
        strm.printf(" Index %d; Address: %08X; In pattern %d\n", lbl->label_index, lbl->label_addr, lbl->pat_num);
        }                     
    strm.printf("\n");
    delete(num_labels);
    return;
    }      

/*-h- VOID dump_expr_table(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump a record from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps expression table record from an object file 
*/
VOID dump_expr_table(F_STRM &obj,  STRM &strm, STS & sts)
    {
    LWORD index;
    COUNT i;
    
    LWORD *num_expr = (LWORD *)check_record_header(obj, EXPR_TBL_TYPE_REC , sts);
    CHECK_STS;
    EXPR_HEADER *expr_header = (EXPR_HEADER *)(num_expr + 1);
    strm.printf("EXPRESSIONS :\n");
    for(index = 0; index < *num_expr; index++)
        {
        strm.printf("\tIndex %2d: ", expr_header->tbl_index);  //expression index in the expr table
        EXPR_OBJ_ENTRY *er = (EXPR_OBJ_ENTRY *)(expr_header + 1);  //points to expressions' entries
        for(i = 0; i < expr_header->num_elem; i++, er++ )   //dump entries
            {
            if (er->label_ref)
                {
                if (er->cpm_or_dpm == DPM_LTYPE)
                    strm.printf ("DPM LABEL: ");
                else if (er->cpm_or_dpm == CPM_LTYPE) 
                    strm.printf ("CPM LABEL: ");
                else if (er->cpm_or_dpm == CYCLE_LTYPE) 
                    strm.printf ("DPM COUNT LABEL: ");
                else if (er->cpm_or_dpm == SPGS_LTYPE) 
                    strm.printf ("SPGS LABEL: ");
                else if (er->cpm_or_dpm == SPGR_LTYPE) 
                    strm.printf ("SPGR LABEL: ");
                else 
                    strm.printf ("NO LABEL TYPE: ");
                }
            else   
                strm.printf ("CONSTANT:  ");
            if (er->push_flag)
                strm.printf ("PUSH    ");
            else   
                strm.printf ("        ");
            switch (er->opcode)
                {
                case ER_PUSH:
                    strm.printf ("PUSH      ");
                    break;
                case ER_STORE:
                    strm.printf ("STORE     ");
                    break;
                case ER_STORE_HOW:
                    strm.printf ("STORE_HOW ");
                    break;
                case ER_ADD:
                    strm.printf ("ADD       ");
                    break;
                case ER_SUB:
                    strm.printf ("SUB       ");
                    break;
                case ER_RPT_SUB:
                    strm.printf ("RPT_SUB   ");
                    break;
                case ER_MUL:
                    strm.printf ("MUL       ");
                    break;
                case ER_DIV:
                    strm.printf ("DIV       ");
                    break;
                case ER_NEG:
                    strm.printf ("NEG       ");
                    break;
                case ER_MOD:
                    strm.printf ("MOD       ");
                    break;
                case ER_DOT:
                    strm.printf ("DOT       ");
                    break;
                default:
                    strm.printf ("UNKNOWN   ");
                }
            if ((er->cpm_or_dpm == DPM_LTYPE) || (er->cpm_or_dpm == CPM_LTYPE))
                strm.printf ("Pat #: %d  Offset: %d\n", cmf_test ? 0 : (er->value >>16) , er->value & 0xFFFF);
            else
                strm.printf ("Val: %d\n", er->value);
            }    
        strm.printf("\n");
        expr_header = (EXPR_HEADER *)er;
        }

    strm.printf("\n");      
    delete(num_expr);
    return;
    }

/*-h- VOID dump_ssd_oblk_tbl(F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  F_STRM  &obj  - object file to dump
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps ssd record blocks table record from an object file 
*/
VOID dump_ssd_oblk_tbl(F_STRM &obj, STRM &strm, STS & sts)
    {
    LWORD index, *num_blks;
    WORD  i;
    OBLK_OBJ_ENTRY *entry;

    //get the beginning of output blocks tables
    num_blks = (LWORD *)check_record_header(obj, SSD_BLK_TYPE_REC , sts);
    CHECK_STS;
    strm.printf("SSD RECORD BLOCKS TBL :\n");

    for(i = 0; i < *num_blks; i++)
        {
        strm.printf("\tTBL %d : NUMBER BLOCKS : %d\n", i + 1, *num_blks);
        entry = (OBLK_OBJ_ENTRY *)(num_blks + 1);  //beginning of blocks entries
        for(index = 0; index < *num_blks; index ++, entry++)
            {
            strm.printf("\t    BLK #: %4d ; SIZE : %3d\n", entry->oblk_number, entry->size);
            }
        }
                 
    strm.printf("\n");
    delete(num_blks);
    return;
    }

/*-h- VOID dump_oblk_tbl(BOOL vms20_8, F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  BOOL    vms20_8 - YES if vms20 tbl, NO if vms8 tbl
 *  F_STRM  &obj  - object file to dump
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps output blocks table record from an object file 
*/
VOID dump_oblk_tbl(BOOL vms20_8, F_STRM &obj, STRM &strm, STS & sts)
    {
    LWORD index, *num_blks;
    WORD  i;
    OBLK_OBJ_ENTRY *entry;

    //get the beginning of output blocks tables
    WORD *num_chans = (WORD *)check_record_header(obj, ( vms20_8 ? VMS20_OBLK_TBL_TYPE_REC : VMS8_OBLK_TBL_TYPE_REC) , sts);
    CHECK_STS;
    if(vms20_8)
        strm.printf("VMS20 OUTPUT BLOCKS TBL :\n");
    else
        strm.printf("VMS8 OUTPUT BLOCKS TBL :\n");

    num_blks = (LWORD *)(num_chans + 1); //points to the beginning of output blocks tables for specific vms channels    
    for(i = 0; i < *num_chans; i++)
        {
        strm.printf("\tTBL %d : NUMBER BLOCKS : %d\n", i + 1, *num_blks);
        entry = (OBLK_OBJ_ENTRY *)(num_blks + 1);  //beginnig of blocks entries
        for(index = 0; index < *num_blks; index ++, entry++)
            {
            strm.printf("\t    BLK #: %4d ; SIZE : %3d\n", entry->oblk_number, entry->size);
            }
        num_blks = (LWORD *) entry;
        }
                 
    strm.printf("\n");
    delete(num_chans);
    return;
    }

/*-h- VOID dump_iblk_tbl(BOOL vms20_8, F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  BOOL    vms20_8 - YES if vms20 tbl, NO if vms8 tbl
 *  F_STRM  &obj  - object file to dump
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps input blocks table record from an object file 
*/
VOID dump_iblk_tbl(BOOL vms20_8, F_STRM &obj, STRM &strm, STS & sts)
    {
    LWORD index, *num_blks;
    WORD  i;
    LWORD cntr, *block;
    LWORD o_off;
    LWORD val;
    IBLK_OBJ_ENTRY *entry;
    USE_OBJ_ENTRY  *use_entry;

    //get the beginning of input blocks tables
    WORD *num_chans = (WORD *)check_record_header(obj, ( vms20_8 ? VMS20_IBLK_TBL_TYPE_REC : VMS8_IBLK_TBL_TYPE_REC) , sts);
    CHECK_STS;
    if(vms20_8)
        strm.printf("VMS20 INPUT BLOCKS TBL :\n");
    else
        strm.printf("VMS8 INPUT BLOCKS TBL :\n");

    num_blks = (LWORD *)(num_chans + 1); //points to the beginning of input blocks tables for specific vms channels    
    for(i = 0; i < *num_chans; i++)
        {
        strm.printf("\tTBL %d : NUMBER BLOCKS : %d\n", i + 1, *num_blks);
        use_entry = (USE_OBJ_ENTRY *)(num_blks + 1);           //beginnig of blocks entries
        for(index = 0; index < *num_blks; index ++)
            {
            strm.printf ("\nINPUT BLOCK LISTING:\n");                         
            strm.printf ("\tInput Block Number       :   %4d\n", use_entry->block_no);
            strm.printf ("\tInput Block Use          :   %4d\n", use_entry->use);
            entry = (IBLK_OBJ_ENTRY *)(use_entry + 1);  
            strm.printf ("\tInput Block Size         :   %4d\n", entry->size);
            strm.printf ("\tOutput Block Desc Offset :   %4d\n", entry->off_to_out);
            strm.printf ("\tFunction Address         :   %4d  [0X%04X]\n", entry->fct_adr, entry->fct_adr);
            block = (LWORD *)(entry + 1);
            for (o_off = entry->off_to_out, cntr = 0; cntr < o_off; cntr++)
                {
                strm.printf ("\tArgument                 :   %4d  [0X%04X]\n", block[cntr], block[cntr]);
                }

            strm.printf ("\tOUTPUT DESCRIPTOR\n");
            if(o_off)                              //not only microcode in the macro
                {
                cntr = o_off;
                val = block[cntr++];
                strm.printf ("\t   Size of Output Record :   %4d  [0X%04X]\n", val, val);
                val = block[cntr++];
                strm.printf ("\t   Current Output Offset :   %4d  [0X%04X]\n", val, val);
                val = block[cntr++];
                if (!cmf_test)
                   strm.printf ("\t   Offset of Output      :   %4d  [0X%04X]  (Output block #)\n", val, val);
                for (o_off = entry->size; cntr < o_off; cntr++)
                    {
                    val = block[cntr];
                    strm.printf ("\tArgument                 :   %d  [0X%04X]\n", val, val);
                    }
                strm.printf ("\n");
                }

            use_entry = (USE_OBJ_ENTRY *)(&block[cntr]);
            }
        num_blks = (LWORD *) use_entry;
        }
                               
    strm.printf ("\n");
    delete(num_chans);
    return;
    }
                                  
/*-h- VOID dump_spg_oblk_tbl(BOOL spgs_bool, F_STRM &obj, STRM &strm, STS & sts)
 *                               
 *  BOOL    spgs_bool - YES if spgs tbl, NO if spgr tbl
 *  F_STRM  &obj  - object file to dump
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps output blocks table record from an object file 
*/
VOID dump_spg_oblk_tbl(BOOL spgs_bool, F_STRM &obj, STRM &strm, STS & sts)
    {
    LWORD index, *num_blks;
    WORD  i;
    OBLK_OBJ_ENTRY *entry;

    //get the beginning of output blocks tables
    WORD *num_chans = (WORD *)check_record_header(obj, ( spgs_bool ? SPGS_OBLK_TBL_TYPE_REC : SPGR_OBLK_TBL_TYPE_REC) , sts);
    CHECK_STS;
    if(spgs_bool)
        strm.printf("SPGS OUTPUT BLOCKS TBL :\n");
    else
        strm.printf("SPGR OUTPUT BLOCKS TBL :\n");

    num_blks = (LWORD *)(num_chans + 1); //points to the beginning of output blocks tables for specific spg channel
    for(i = 0; i < *num_chans; i++)
        {
        strm.printf("\tTBL %d : NUMBER BLOCKS : %d\n", i + 1, *num_blks);
        entry = (OBLK_OBJ_ENTRY *)(num_blks + 1);  //beginning of blocks entries
        for(index = 0; index < *num_blks; index ++, entry++)
            {
            strm.printf("\t    BLK #: %4d ; SIZE : %3d\n", entry->oblk_number, entry->size);
            }
        num_blks = (LWORD *) entry;
        }
                 
    strm.printf("\n");
    delete(num_chans);
    return;
    }

/*-h- VOID dump_pattern_data(F_STRM &obj, STRM &strm, STS & sts)
 *                                         
 *  F_STRM  &obj  - object file to dump records from
 *  STRM    &strm - stream to dump to 
 *  STS     &sts  - returned status
 *
 *  Dumps various object file records for a pattern
*/                    
VOID dump_pattern_data(F_STRM &obj, STRM &strm, STS & sts)
    {           
    dump_dsp_file_name(obj, strm, sts);
    CHECK_STS;
    dump_chan_list(obj, strm, sts);
    CHECK_STS;
    dump_ucode_list(obj, strm, sts);
    CHECK_STS;
    dump_wcm_table(obj, strm, sts);
    CHECK_STS;
    dump_acm_table(obj, strm, sts);
    CHECK_STS;
    dump_cpm_data(YES,obj, strm, sts);
    CHECK_STS;
    dump_cpm_data(NO,obj, strm, sts);
    CHECK_STS;
    dump_ssd_d_data (obj, strm, sts);
    CHECK_STS;
    dump_ssd_c_data (obj, strm, sts);
    CHECK_STS;
    dump_ssd_r_data (obj, strm, sts);
    CHECK_STS;
    dump_cpm_mcode(obj,strm, sts);
    CHECK_STS;
    dump_dpm_data(YES,obj,strm, sts);
    CHECK_STS;
    dump_dpm_data(NO,obj, strm, sts);
    CHECK_STS;
    dump_dpm_mcode(obj, strm, sts);
    CHECK_STS;
    dump_label_table(obj, strm, sts);
    CHECK_STS;
    dump_expr_table(obj, strm, sts);
    CHECK_STS;
    dump_ssd_oblk_tbl(obj, strm, sts);
    CHECK_STS;
    dump_oblk_tbl(YES,obj, strm, sts);
    CHECK_STS;
    dump_iblk_tbl(YES,obj, strm, sts);
    CHECK_STS;
    dump_dsp_mcode(VMS20_MCODE_TYPE_REC,obj, strm, sts);
    CHECK_STS;
    dump_oblk_tbl(NO,obj, strm, sts);
    CHECK_STS;
    dump_iblk_tbl(NO,obj, strm, sts);
    CHECK_STS;
    dump_meas_mcode(obj, strm, sts);
    CHECK_STS;
    dump_dsp_mcode(VMS8_MCODE_TYPE_REC,obj, strm, sts);
    CHECK_STS;
    dump_dsp_mcode(SPGS_MCODE_TYPE_REC,obj, strm, sts);
    CHECK_STS;
    dump_spg_oblk_tbl(YES, obj, strm, sts);
    CHECK_STS;
    dump_dsp_mcode(SPGR_MCODE_TYPE_REC,obj, strm, sts);
    CHECK_STS;
    dump_spg_oblk_tbl(NO, obj, strm, sts);
    CHECK_STS;
                       
    return;
    }

/*-h- VOID PMOD_BUFF::dump_po_file(STRM &strm, STS &sts) 
 *                               
 *  STRM   &strm - stream to dump to 
 *  STS    &sts  - returned status
 *  
 *  Prints out the information from a pattern module object file 
 *  on standard output.
*/
VOID PMOD_BUFF::dump_po_file(STRM &, STS &) 
    {           
#ifdef MATSKIN
    PAT_STATE   pstate; 
    new_pat_state (pstate);

    LCOUNT num_patterns;
    TEXT   pathname[MAX_PNAME];
                      
    strcpy(pathname, use_path());   // pathname of the module file
    strcat(pathname, ".po");        // add up '.po' suffix 

    obj.open (pathname, "r", sts);  //open the file 
    CHECK_STS;

    dump_sym_tbls(num_patterns, obj, strm, sts);
    CHECK_STS;    

    dump_mod_stmts(num_patterns, obj, strm, sts);
    CHECK_STS;    

    restore_pat_state (pstate);
    return;
#endif
    }

/*-h- BYTE *PMOD_BUFF::read_mod_header( BYTE ** src_rec, BYTE ** pat_offsets, STRM &strm, STS & sts)
 * 
 *  BYTE ** src_rec     - returned pointer to source stamps record
 *  BYTE ** pat_offsets - returned pointer to pattern offsets records
 *  STS   &sts          - returned status
 *  
 *  Reads the Pattern Module Header record from the object file
 *  into allocated memory.
 *  Returns pointers to HDR_CONST structure, Source Date Stamp 
 *  and Pattern Offset records.
 */
BYTE *PMOD_BUFF::read_mod_header(BYTE ** src_rec, BYTE ** pat_offsets, STRM &strm, STS &sts)
    {
    BYTE *mod_header, *src, *pat;
    LCOUNT src_rec_size;
    
    mod_header = check_record_header(obj, MOD_HDR_TYPE_REC, sts);
    CHECK_STS(0);
    
    check_obj_file((HDR_CONST *)mod_header, full_path(),strm, sts);        
    CHECK_STS(0);
    
    src = mod_header + sizeof(HDR_CONST); //pointer to source stamps record
    src_rec_size = *(LWORD *)(src + sizeof(WORD)); //read the size of source stamps record
    pat = src + sizeof(REC_HEADER) + src_rec_size;    
    *src_rec = src;
    *pat_offsets = pat;
    
    return(mod_header);
    }

void SRC_STAMP_CXX::dump (STRM &strm)
   {
   // gnu didn't like tm, changed to tmbuf 
   TEXT    tmbuf[100];
   char tb[32];
   if (modif_date == 0)
       strm.printf ("\n");
   else
       {
       strcpy (tmbuf, ctime_r (&modif_date, tb));
       tmbuf[24] = EOS;
       strm.printf ("%s - %s\n", tmbuf, path);
       }
   }

