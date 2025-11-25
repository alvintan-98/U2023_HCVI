/* 
 *  read_object.cxx  --  pattern object file reading into editor
 * 
 *  For structures and formats used in pattern module object files 
 *  see include/object_file.hxx
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *

 *  96-02-06    Ken     It was possible to get a psym table entry alloc'd
 *                          without a complete sym.  Recr_sym_table
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  02-09-95    Ken     Removed obsoleted code. & Fixed bug involving add() returning
 *                          a bad sts.
 *  12-06-94    Leo     read_po_pattern: added a status error if a line in the pattern
 *                      compiles ok and it was an error before. [SPR 6090]
 *  16-May-94	bsa	Changed label() to label_idx() to make the 
 *			gnu compiler happy
 *  03-17-94    alb     recr_sym_tbl: do not export module level constants
 *                      when they are installed in symbol table
 *  02-25-94    alski   Added include of <sys/types.h> for <sys/stat.h>.
 *  02-13-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
#include <util/ltx_trans_path.h>
 *  02-01-94    judd    Commented out unnecessary #includes.
 *  11-09-93    alb     call check_use_stamps and stamps_checked in read_po_file
 *  11-04-93    alb     recr_expr_tbl: add sts argument to add_expr call
 *  10-25-93    alb     spr 4478: added call to check_program_path() in 
 *                      read_po_file().
 *  09-10-93    Ken     Removed error checks for sts for tbl class functions
 *  08-21-93    alb     recr_sym_tbl: set pc_curs to dummy_stmt if at
 *                      module level
 *  08-20-93    Ken     Added error checks for sts for tbl class functions
 *  08-19-93    alb     recr_stmt: handle case in which use_set is null and 
 *                      case in which data_size is 0
 *  08-04-93    alb     set pc_curs to NULL in recr_sym_tbl;  and if in module
 *                      and is label, do not define the symbol since this does
 *                      an incorrect auto-export.
 *  07-28-93    Ken     Fixed problem in constructor with no use set
 *  07-26-93    JHP     Fixed read_vector_data() to read cpm_b data from
 *                      the b side of the object file (rather than from
 *                      the a side).  Changed reading object files to 
 *                      recreate patterns with the same pattern number
 *                      as in the object file.
 *  07-21-93    jhp     Added support for continuation statements
 *  07-10-93    jhp     Added printout that indicates when pattern object
 *                      files are being read
 *  06-15-93    jhp     removed inadvertant cpm_vector declaration that was blowing
 *                      up object file reads
 *  06-08-93    jhp     Added debug_read_timing boolean for optimization
 *                      Optimized recr_stmt().  Changed the way that dp_export
 *                      statements are recompiled when vectors declare labels
 *                      used by the dp_export statements.
 *  04-24-93    alb     recr_vect_links: remove statements fron use lists that
 *                      are vectors -- only non-vector statements (dp_export)
 *                      should be re-compiled.
 *  04-21-93    alb     recr_vect_links: added code to recompile statements
 *                      that use a declaration
 *  04-06-93    alb     read_po_file:  added sts argument to call to
 *                      pat_hdr.read so would not default to STS_DIE.
 *  04-05-93    alb     read_po_pattern: reset values of pat_buff and 
 *                      pc_info to 'this' after calling add to fix crash
 *                      when pattern module uses more than one pat. module
 *                      and reading from pattern object files.
 *  04-01-93    jhp     changed reading of expression tables to support the 
 *                      new expression table header
 *  02-23-93    alb     1- changed recr_vms_blk_use  so it does not attempt to 
 *                         read non-existent headers in cases where no data
 *                         was written.  Changed parameter type of offset in
 *                         recr_vms_blk_use from LWORD to LCOUNT.
 *                      2- tested offsets for NO_DATA_WRITTEN value before
 *                         calling goto_rec method 
 *  12-09-92    alb     obsoleted is_cadence_user and portions of read_po_file
 *  11-19-92    alb     defined is_cadence_user and call it in read_po_file
 *  11-12-92    alb     changed code in read_po_file that
 *                      checks time stamps, read_po_file now returns BOOL;
 *                      added calls to check_timestamps_strictly(), obj_exists() 
 *                      in  read_po_file. 
 *  11-09-92    alb     Changed open_po_file so it looks for object file
 *                      in Cadence program directory  and does nothing with
 *                      the module source file.  Added open_po_source () to
 *                      open pattern module source file.
 *  03-08-92    JHP     Reworked read object files
 *  01-24-92    Ken     Added support for "define spgr/s block" statements
 *  09_Oct-91   EYM     Created 
 */ 
 
#include "include/ltx_std.h" 
#include <time.h>    
#include <sys/types.h>
#include <sys/stat.h>    
#include "include/version.h"
#include "include/ltx2_error.h"
#include "include/max_line_size.h"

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
#include "include/util.h"
#include "include/cmanag.h" 
#include "include/cedsubs.h"
//#include "include/pat_stmt.hxx"
//#include "include/cal.h"
       
extern int file_exist(TEXT *path);
#define CHECK_STS   if(!sts.ok()) return

BOOL        debug_read_timing = NO;
PAT_STMT    *vect_scope = NULL;
 
PRIVATE VOID recr_vms_blk_use (F_STRM &obj, OBJ_REC_TYPE rec_typ, LCOUNT offset,  
                               WORD *pins, BLK_USE_LL *blk_use, STS &sts); 

// timing variables
DOUBLE  tr1, tr2, tr3, tr4, tr5, tr6 = 0.0;

/*-h-   VOID PMOD_BUFF::open_po_file(F_STRM &obj, STS &sts) 
 *                               
 *      F_STRM &obj - object file stream 
 *      STS    &sts - returned status
 *  
 *      Opens the object object file for reading. 
 *      Returns a bad status if there is any problem in opening the file. 
 *
 *      Looks for the object file in the Cadence program directory rather
 *      than in the directory containing the pattern module source. 
 */
VOID PMOD_BUFF::open_po_file (F_STRM &obj_arg, STS &sts) 
    {
    TEXT   *obj_file;

  // 11-09-92: formerly, this routine also opened the module source file.
  // Now, open_po_source() below does this.

  // the next method (pmod_buff.hxx) is
  // written so if prog_info program name is unset, the current working
  // directory is used

    obj_file = debugger_obj_file_name (prog_info->program_name());
    obj_arg.open (obj_file, "r", sts);  
         
    } 

/*-h-   VOID PMOD_BUFF::open_po_source (F_STRM &src, STS &sts)
 *      F_STRM &src         -- module source file stream
 *      STS &sts            -- error object
 *
 *  Opens the the pattern module source file for reading.
 */

VOID PMOD_BUFF::open_po_source (F_STRM &src, STS &sts)
    {

    src.open (full_path(), "r", sts);

    }

/*-h-   VOID WCM::recr_wcm (STRM &po, STS &sts) 
 * 
 *      STRM        &po         - pattern object file  
 *      STS         &sts        - returned status
 *
 *      Recreates the WCM table for the pattern by reading from the object file
 */
VOID WCM::recr_wcm (STRM &po, STS &sts) 
    {
    WCM_HEAD_CXX        wcm_head; 
    WCM_DATA            *wcm;
    WCM_DATA            wcm_entry;
    LCOUNT              i;

  //read in the WCM header
    wcm_head.read (po, sts);
    if (!sts.ok())
        return;

  //read in each entry from the A side
    for (i = wcm_head.num_obj_entries()/2; --i >= 0; ) 
        {
      //read in the wcm entry 
        wcm = new WCM_DATA; 
        wcm->read_entry (po, sts); 
        if (!sts.ok())
            return;
 
      //read in the hardware data for the A side 
        wcm->read_data_a (po, wcm_head.num, sts); 
        if (!sts.ok())
            return;

      //add the entry into the table at the same position as last time 
        tbl.alloc (wcm->wcm_index, sts); 
        tbl.set (wcm->wcm_index, wcm, sts);
 
      //increment the use counts 
        num_wca_entries++; 
        if (wcm->shd_use_cnt) 
            { 
            num_wca_entries++; 
            num_shd_entries++; 
            }
        } 
 
  //read in the data from the B side and add the item into the hash table
    for (i = wcm_head.num_obj_entries()/2; --i >= 0; ) 
        {
      //read in the wcm entry and find the corresponding A side entry
        wcm_entry.read_entry (po, sts);
        if (!sts.ok())
            return;
        wcm = tbl[wcm_entry.wcm_index]; 
        if (!wcm) 
            {
            sts.error (STS_ERROR, "Can't find WCM index %d in WCM table",  
                        wcm_entry.wcm_index); 
            return; 
            }

      //read the B side data into the entry  
        wcm->read_data_b (po, sts); 
        if (!sts.ok())
            return;
 
      //add the entry into the hash table 
        WCM_DATA_ENTRY *entry = new WCM_DATA_ENTRY;
        entry->wcm_data = wcm;
        hash.add (wcm->value, wcm->num, entry); 
        } 
    } 
           
/*-h-   VOID PAT_INFO::recr_sym_tbl (STRM &po, STS &sts)
 *
 *      STRM        &po         - pattern object file to read from.  Positioned 
 *                                at the beginning of the symbol table record
 *      STS         &sts        - returned status
 *  
 *      Recreates the pattern's symbol table using information
 *      read from an object file.
 *      All symbols are created undefined, and with declaration numbers
 *      from the object file record.
 *      See object_file.hxx for Symbol Tables record format.
 */

VOID PAT_INFO::recr_sym_tbl (STRM &po, STS &sts)
    {
    SYM_OBJ_ENTRY_CXX   entry;
    SYM_TBL_REC         sym_tbl; 
    LCOUNT              i; 
    PSYM                *sym;
    PAT_STMT            *curs = pc_curs;  


  //read in the symbol table header 
    sym_tbl.read (po, sts); 
    if (!sts.ok())
        return;
 
    for (i = sym_tbl.num_syms(); --i >= 0; ) 
        {   
      //read the symbol from the object file
        entry.read (po, sts); 
        if (!sts.ok())
            return;

      //create the corresponding symbol
        pc_curs = NULL; 
        if ( is_module())
            pc_curs = dummy_stmt; 

        // Do not export constants -- this will be done later in 
        // PAT_CONST::use once it's known if the constant is private or not. 
        // It is also not necessary to export symbols of type 0 (unknown)
        // because these appear on the right sides of assignment statements,
        // and doing so causes problems with constants that are shared by
        // Cadence and patterns -- they show up as either undefined or
        // or multiply-defined.  virtual PAT_INFO::declare_sym does not
        // export; PMOD_BUFF::declare_sym does.  I suspect that no symbols
        // of any type need to be exported at this stage since all 
        // declarations except labels are recompiled later, and labels are
        // explicitly exported by dp_export statements which are also 
        // recompiled (alb). 
        

        if (entry.sym_type == CONST_PTYPE || entry.sym_type == 0)
            sym = PAT_INFO::declare_sym (entry.sym_name(), sts);
        else
            sym = declare_sym (entry.sym_name(), sts);

        if (!sts.ok())
            {
            pc_curs = curs;
            return; 
            }
        sym->defined (NO); 
        sym->set_num (entry.sym_num); 
        sym->set_use_count (entry.use_count); 
        sym->set_use_bit (entry.use_bit); 
        if (entry.use_bit) 
            alloc_use_bit (sym); 

      //Add this entry into the declaration table
        decl_tbl.alloc (entry.sym_num, sts); 
        decl_tbl.set (entry.sym_num, sym, sts);
 
      //if this entry defines a vms20 input block, vms8 measure block  or spg  
      //block, add it into the table that relates the old block number to the  
      //new symbol.  More than one symbol may define the same block number  
      //(blocks exported from patterns or from other modules will create another  
      //symbol with the same value).  Subsequent definitions are ignored (since  
      //all with give the same block number)
        if (entry.flags & VMS8_MBLK) 
            { 
            if (!prog_info->vms8_measure[entry.index])
	        {
                prog_info->vms8_measure.alloc (entry.index, sts); 
                prog_info->vms8_measure.set (entry.index, sym, sts); 
	        }
	    else if (!prog_info->vms8_measure[entry.index]->val)
                prog_info->vms8_measure.set (entry.index, sym, sts); 
            } 
        else if (entry.flags & VMS20_IBLK) 
            { 
            if (!prog_info->vms20_input[entry.index]) 
	        {
                prog_info->vms20_input.alloc (entry.index, sts); 
                prog_info->vms20_input.set (entry.index, sym, sts); 
	        }
	    else if (!prog_info->vms20_input[entry.index]->val)
                prog_info->vms20_input.set (entry.index, sym, sts); 
            } 
        else if (entry.flags & SPGS_LABEL) 
            { 
            if (!prog_info->spgs_blks[entry.index]) 
	        {
                prog_info->spgs_blks.alloc (entry.index, sts); 
                prog_info->spgs_blks.set (entry.index, sym, sts); 
	        }
	    else if (!prog_info->spgs_blks[entry.index]->val)
                prog_info->spgs_blks.set (entry.index, sym, sts); 
            }
        else if (entry.flags & SPGR_LABEL) 
            { 
            if (!prog_info->spgr_blks [entry.index]) 
	        {
                prog_info->spgr_blks.alloc (entry.index, sts); 
                prog_info->spgr_blks.set (entry.index, sym, sts); 
	        }
	    else if (!prog_info->spgr_blks[entry.index]->val)
                prog_info->spgr_blks.set (entry.index, sym, sts); 
            }
        else if (entry.flags & SSD_LABEL) 
            { 
            if (!prog_info->ssd_blks[entry.index]) 
	        {
                prog_info->ssd_blks.alloc (entry.index, sts); 
                prog_info->ssd_blks.set (entry.index, sym, sts); 
	        }
	    else if (!prog_info->ssd_blks[entry.index]->val)
                prog_info->ssd_blks.set (entry.index, sym, sts); 
            }
        } 
        pc_curs = curs;
    }

/*-h-   VOID PAT_INFO::recr_fmt_tbl (STRM &po, STS &sts)
 *
 *      STRM        &po         - pattern object strm.  Should be positioned at 
 *                                the beginning of the format table record
 *      STS         &sts        - returned status
 *  
 *      Recreates the pattern's format table by reading the format table record 
 *      from the object file 
 *      All formats are created undefined, and with declaration numbers
 *      from the object file record.
 *      See object_file.hxx for Format Tables record format.
 */
VOID PAT_INFO::recr_fmt_tbl (STRM &po, STS &sts)
    {
    FMT_TBL_REC         fmt_tbl; 
    LCOUNT              i;
    FMT_OBJ_ENTRY_CXX   entry;
    FMT_DECL            *fmt;
 
  //read in the format table header
    fmt_tbl.read (po, sts); 
    if (!sts.ok())
        return;

  //read each of the format entries 
    for (i = fmt_tbl.num_fmts(); --i >= 0; ) 
        { 
      //read the format table entry
        entry.read (po, sts); 
        if (!sts.ok())
            return;
                
      //add the format to the format table 
        fmt = declare_fmt (entry.name >> 8, sts); 
        if (!sts.ok())
            return;

      //initialize the format from the object file entry 
        fmt->defined (NO); 
        fmt->set_num (entry.sym_num); 
        fmt->set_use_bit (entry.use_bit); 
        if (entry.use_bit) 
            alloc_use_bit (fmt); 
        fmt->fmt_val.fmt_a = entry.fmt_a; 
        fmt->fmt_val.fmt_b = entry.fmt_b; 
        fmt->fmt_val.flags = entry.fmt_flags; 

      //Add this entry into the declaration table
        decl_tbl.alloc (entry.sym_num, sts); 
        decl_tbl.set (entry.sym_num, fmt, sts);
        } 
 
    }
  

    

/*-h-   VOID PAT_BUFF::read_po_pattern (mod, obj, inp, pat_hdr_arg, sts)
 *                               
 *      BOOL            mod       - YES if module, NO if pattern
 *      F_STRM          &obj      - object file to read pattern data from.  Should 
 *                                  be positioned at the start of the text records 
 *                                  for this pattern
 *      F_STRM          &inp      - module source file to read statements from. 
 *                                  Should be positioned at the top of the file
 *      PAT_HDR_REC_CXX *pat_hdr_arg  - the pattern header structure in memory                            
 *      STS             &sts      - returned status
 *  
 *      Recreates the pattern from the module object file.  Reads each statement 
 *      from the object file and finds its associated text in the source file.
 *      If the statement should be compiled, it calls add() to add the stmt to 
 *      the buffer and compile it.  Otherwise it calls recr_stmt() to add 
 *      the statement without compiling.
 */

VOID PAT_BUFF::read_po_pattern (BOOL mod, F_STRM &obj, F_STRM &inp,
                                PAT_HDR_REC_CXX *pat_hdr_arg , STS &sts)
    {
    TEXT            *bp;
    TEXT_HEADER_CXX text_hdr;
    LCOUNT          i;
    PAT_STATE       pstate; 
    REC_HEADER_CXX  rec_hdr;
    STMT_OBJ_ENTRY  stmt; 
    BYTE            list_buff[16 * 1024];
    DOUBLE          t1, t2, t3;
    STS             addsts;

    { // force inside block to allow label
    PAT_STMTP_LIST  exports;

    if (debug_read_timing)
        print_time ("read_po_pattern: start\n");

    new_pat_state (pstate);

    pm_header = pat_hdr_arg->tc_globals;   
 
  //recreate the vms and spg use block lists
    if (!mod) 
        { 
        recr_blk_use (obj, pat_hdr_arg, sts); 
        if (!sts.ok()) goto err_rtn; 
        }
    if (debug_read_timing)
        print_time ("read_po_pattern: recreated use block lists\n");

  //read the symbol table from object file
    obj.seek (pat_hdr_arg->sym_tab_offs, sts); 
    if (!sts.ok()) goto err_rtn;
    recr_sym_tbl (obj, sts); 
    if (!sts.ok()) goto err_rtn; 
    if (debug_read_timing)
        print_time ("read_po_pattern: recreated symbol table\n");
 
  //read the format table from the object file 
    obj.seek (pat_hdr_arg->fmt_tab_offs, sts); 
    if (!sts.ok()) goto err_rtn;
    recr_fmt_tbl (obj, sts); 
    if (!sts.ok()) goto err_rtn;
    if (debug_read_timing)
        print_time ("read_po_pattern: recreated format table\n");
                                   
  //read the hdr for the statement record
    obj.seek (pat_hdr_arg->txt_offs, sts); 
    if (!sts.ok()) goto err_rtn;
    text_hdr.read (obj, sts); 
    if (!sts.ok()) goto err_rtn;
    if (debug_read_timing)
        print_time ("read_po_pattern: read text header\n");

    if (debug_read_timing)
        t1 = t2 = t3 = 0;

  //process each statement in the pattern 
    for (i = text_hdr.num_stmts; --i >= 0; )
        { 
      //read the statement descriptor from the object file
        stmt.read (obj, list_buff, sizeof (list_buff), sts); 
        if (!sts.ok()) goto err_rtn;

      //read the statement text from the source file
        bp = (TEXT *) pc_info->heap().malloc (stmt.src_len + 1);
        inp.read (bp, stmt.src_len + 1, sts, YES); 
        if (!sts.ok()) goto err_rtn;
        bp[stmt.src_len] = EOS;

      //process the statement 
        if (stmt.flags & NOT_COMPILE) 
            { 
            recr_stmt (bp, stmt.src_len, &stmt, sts); 
            if (!sts.ok()) goto err_rtn;
            } 
        else
            {
            addsts = add (bp);
            sts.clear();  // This is ok to do, because sts must have been ok before 
            if (addsts.ok() && (stmt.flags & ERR_STMT)) {
                // Leo: this happens if the line was in error before but compiles
                // ok now. In that case we need to bomb, because it is too late to
                // recompile. This happens if a link was invalid when the .po file
                // was saved, and the link is now valid.
                sts.error(STS_ERROR,"Line is no longer in error");
                goto err_rtn;
            }
            pc_info->heap().free (bp, sts);
            pc_info = pat_buff = this;

          /*keep track of all dp export stmts, they have to be recompiled
           *after all of the vectors are read in*/
            if (cur_s()->stype() == DP_EXPORT_STMT)
                exports.append (cur_s());
            } 
        } 
    if (debug_read_timing)
        print_time ("read_po_pattern: read stmt text\n");

  //if this is a pattern
    if (!mod) 
        {
      //read in the contents of the vectors
        read_vector_data (obj, pat_hdr_arg, sts); 
        if (!sts.ok()) goto err_rtn;

      //recreate the WCM table 
        if (pat_hdr_arg->wcm_table_offs != NO_DATA_WRITTEN)
            {
            rec_hdr.goto_rec (pat_hdr_arg->wcm_table_offs, 
                              WCM_TBL_TYPE_REC, obj, sts);
            if (!sts.ok()) goto err_rtn;
            get_wcm_table ()->recr_wcm (obj, sts);     
            if (!sts.ok()) goto err_rtn;
            }
 
      //recreate the expression table
        if (pat_hdr_arg->expr_table_offs != NO_DATA_WRITTEN)
            {
            obj.seek (pat_hdr_arg->expr_table_offs, sts); 
            if (!sts.ok()) goto err_rtn;
            recr_expr_tbl (obj, sts); 
            if (!sts.ok()) goto err_rtn;
            }  
        } 

    if (debug_read_timing)
        print_time ("read_po_pattern: recreated vectors\n");

  //recompile all of the dp_export stmts (since they depend on label 
  //declarations that don't exist until the vectors are read in
    for (i = 0; i < exports.len(); i++)
        exports[i]->recompile();
    if (debug_read_timing)
        print_time ("read_po_pattern: recompiled %d dp_export stmts\n", 
                    exports.len());
    }

    if (debug_read_timing)
        {
        printf ("read_stmt: %f msecs, read_text: %f msecs, recr_stmt: %f msecs\n",
               t1, t2, t3);
        printf ("new PAT_STMT: %f msecs, set scope: %f msecs, add: %f msecs\n",
                tr1, tr2, tr3);
        printf ("new CPM_VECTOR: %f msecs, init use_set: %f msecs\n", tr4, tr5);
        printf ("overhead = %f msecs\n", tr6);
        }

err_rtn: 
    restore_pat_state (pstate); 

    }            

/*-h-   VOID PAT_BUFF::read_vector_data (obj, pat_hdr_arg, sts) 
 * 
 *      F_STRM          &obj        - pattern object file
 *      PAT_HDR_REC_CXX *pat_hdr_arg    - the pattern header structure in memory                            
 *      STS             &sts        - returned status
 * 
 *      reads the compiled data for each vector in the pattern into the vector.  
 *      The varying data area should already be allocated 
 */ 
 
VOID PAT_BUFF::read_vector_data (F_STRM &obj, PAT_HDR_REC_CXX *pat_hdr_arg, STS &sts) 
    { 
    PAT_STMT        *cpm = NULL; 
    PAT_STMT        *dpm = NULL;
    PAT_STMT        *s;
    REC_HEADER_CXX  rec_hdr;
    DATA_HEAD       head;
    LCOUNT          i;
    LCOUNT          size;
    LWORD           cpm_num;
    LWORD           dpm_num;

  //find the first cpm and dpm vectors in the pattern
    for (s = slist.top(); s; s = s->next()) 
        { 
        if (!cpm && (s->stype() == CPM_VECTOR_STMT))
            {
            cpm = s; 
            if (dpm) 
                break; 
             }
        else if (!dpm && (s->stype() == DPM_VECTOR_STMT))
            {
            dpm = s; 
            if (cpm) 
                break;
            }
        } 
 
  //read in cpm data a 
    if (pat_hdr_arg->cpm_data_a_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->cpm_data_a_offs, CPM_DATA_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = cpm; --i >= 0; s = s->next_cpm()) 
            { 
            obj.read (((CPM_VECTOR *)(s->pdata))->data_a(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in cpm data b 
    if (pat_hdr_arg->cpm_data_b_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->cpm_data_b_offs, CPM_DATA_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = cpm; --i >= 0; s = s->next_cpm()) 
            { 
            obj.read (((CPM_VECTOR *)(s->pdata))->data_b(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in ssd drive data
    if (pat_hdr_arg->ssd_drv_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->ssd_drv_offs, SSD_DRV_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = cpm; --i >= 0; s = s->next_cpm()) 
            { 
            obj.read (((CPM_VECTOR *)(s->pdata))->ssd_drv(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in ssd compare data
    if (pat_hdr_arg->ssd_cmp_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->ssd_cmp_offs, SSD_CMP_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = cpm; --i >= 0; s = s->next_cpm()) 
            { 
            obj.read (((CPM_VECTOR *)(s->pdata))->ssd_cmp(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in ssd record data
    if (pat_hdr_arg->ssd_rec_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->ssd_rec_offs, SSD_REC_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = cpm; --i >= 0; s = s->next_cpm()) 
            { 
            obj.read (((CPM_VECTOR *)(s->pdata))->ssd_rec(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in the cpm microcode
    if (pat_hdr_arg->cpm_microcode_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->cpm_microcode_offs, 
                          CPM_MCODE_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (cpm_num, sts, YES); 
        if (!sts.ok()) return; 
        for (i = cpm_num, s = cpm; --i >= 0; s = s->next_cpm()) 
            {   
            s->cpm_vect()->cpm_ucode()->read (obj, sts); 
            if (!sts.ok()) return; 
            }
        }
 
  //read in the vms20 microcode 
    read_vms20_ucode (cpm, pat_hdr_arg, obj, sts); 
    if (!sts.ok()) return; 
 
  //read in the vms8 microcode 
    read_vms8_ucode (cpm, pat_hdr_arg, obj, sts); 
    if (!sts.ok()) return; 
 
  //read in the spg send microcode 
    read_spgs_ucode (cpm, pat_hdr_arg, obj, sts); 
    if (!sts.ok()) return; 
 
  //read in the spg receive microcode 
    read_spgr_ucode (cpm, pat_hdr_arg, obj, sts); 
    if (!sts.ok()) return; 
 
  //read in the dpm data for the a side
    if (pat_hdr_arg->dpm_data_a_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->dpm_data_a_offs, DPM_DATA_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = dpm; --i >= 0; s = s->next_dpm()) 
            { 
            obj.read (s->dpm_vect()->data_a(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in the dpm data for the b side 
    if (pat_hdr_arg->dpm_data_b_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->dpm_data_b_offs, DPM_DATA_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (&head, sizeof (DATA_HEAD), sts, YES);  
        if (!sts.ok()) return; 
        size = head.data_size * sizeof (WORD);
        for (i = head.num_vect, s = dpm; --i >= 0; s = s->next_dpm()) 
            { 
            obj.read (s->dpm_vect()->data_b(), size, sts, YES); 
            if (!sts.ok()) 
                return; 
            }
        }

  //read in the dpm microcode 
    if (pat_hdr_arg->dpm_microcode_offs != NO_DATA_WRITTEN)
        {
        rec_hdr.goto_rec (pat_hdr_arg->dpm_microcode_offs, DPM_MCODE_TYPE_REC, obj, sts);
        if (!sts.ok()) return; 
        obj.read (dpm_num, sts, YES); 
        if (!sts.ok()) return; 
        for (i = dpm_num, s = dpm; --i >= 0; s = s->next_dpm()) 
            { 
            s->dpm_vect()->dpm_ucode()->read (obj, sts); 
            if (!sts.ok()) return; 
            }
        }
    }

/*-h-   VOID PAT_BUFF::read_vms20_ucode (cpm, pat_hdr_arg, obj, sts) 
 * 
 *      PAT_STMT        *cpm        - first cpm vector in buffer 
 *      PAT_HDR_REC_CXX *pat_hdr_arg    - the pattern header structure in memory                            
 *      F_STRM          &obj        - pattern object file
 *      STS             &sts        - returned status
 * 
 *      reads in the vms20 microcode for all of the vms20 channels. 
 */ 
 
VOID PAT_BUFF::read_vms20_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr_arg, 
                                 F_STRM &obj, STS &sts) 
    { 
    REC_HEADER_CXX  rec_hdr;
    MCODE_HDR       mcode_hdr;
    WORD            devices[NO_DSP_PINS];
    WORD            device;
    VMS20_UCODE     *vms;
    INT             i; 
    LCOUNT          j;
    PAT_STMT        *s; 

    if (pat_hdr_arg->vms20_mcode_offs == NO_DATA_WRITTEN)
        return;

  //find the vms20 microcode record
    rec_hdr.goto_rec (pat_hdr_arg->vms20_mcode_offs, VMS20_MCODE_TYPE_REC, obj, sts);
    if (!sts.ok()) return; 
 
  //read in the microcode header
    obj.read (&mcode_hdr, sizeof (MCODE_HDR), sts, YES); 
    if (!sts.ok()) return; 
    
  //read in the device numbers of the vms20 devices
    obj.read (devices, mcode_hdr.num_chans * sizeof (WORD), sts, YES); 
    if (!sts.ok()) return; 
 
  //loop over each vms20 
    for (i = 0; i < mcode_hdr.num_chans; i++) 
        { 
      //determine the device number for this channel 
        device = devices[i];

      //loop over each cpm vector 
        for (j = mcode_hdr.num_cpm_vect, s = cpm; --j >= 0; s = s->next_cpm()) 
            {
          //read in the vms20 microcode
            vms = s->cpm_vect()->vms20_ucode (device); 
            vms->read (obj, sts); 
            if (!sts.ok()) return; 

          //patch the input block reference (if any) 
            vms->patch_dsp();
            } 
        } 
 
    }

/*-h-   VOID PAT_BUFF::read_vms8_ucode (cpm, pat_hdr_arg, obj, sts) 
 * 
 *      PAT_STMT        *cpm        - first cpm vector in buffer 
 *      PAT_HDR_REC_CXX *pat_hdr_arg    - the pattern header structure in memory                            
 *      F_STRM          &obj        - pattern object file
 *      STS             &sts        - returned status
 * 
 *      reads in the vms8 microcode for all of the vms8 channels. 
 */ 
 
VOID PAT_BUFF::read_vms8_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr_arg, 
                                 F_STRM &obj, STS &sts) 
    { 
    REC_HEADER_CXX  rec_hdr;
    MCODE_HDR       mcode_hdr;
    WORD            devices[NO_DSP_PINS];
    WORD            device;
    INT             i; 
    LCOUNT          j; 
    PAT_STMT        *s;

    if (pat_hdr_arg->vms8_mcode_offs == NO_DATA_WRITTEN)
        return;

  //find the vms8 microcode record
    rec_hdr.goto_rec (pat_hdr_arg->vms8_mcode_offs, VMS8_MCODE_TYPE_REC, obj, sts);
    if (!sts.ok()) return; 
 
  //read in the microcode header
    obj.read (&mcode_hdr, sizeof (MCODE_HDR), sts, YES); 
    if (!sts.ok()) return; 
    
  //read in the device numbers of the vms8 devices
    obj.read (devices, mcode_hdr.num_chans * sizeof (WORD), sts, YES); 
    if (!sts.ok()) return; 
 
  //loop over each vms8 
    for (i = 0; i < mcode_hdr.num_chans; i++) 
        { 
      //determine the device number for this channel 
        device = devices[i];

      //loop over each cpm vector 
        for (j = mcode_hdr.num_cpm_vect, s = cpm; --j >= 0; s = s->next_cpm()) 
            {
            VMS8_UCODE *vms = s->cpm_vect()->vms8_ucode (device); 
            vms->read (obj, sts);
            if (!sts.ok()) return; 
 
          //patch the vms8 measure block address 
            vms->patch_dsp();
            } 
        } 
 
    }

/*-h-   VOID PAT_BUFF::read_spgs_ucode (cpm, pat_hdr_arg, obj, sts) 
 * 
 *      PAT_STMT        *cpm        - first cpm vector in buffer 
 *      PAT_HDR_REC_CXX *pat_hdr_arg    - the pattern header structure in memory                            
 *      F_STRM          &obj        - pattern object file
 *      STS             &sts        - returned status
 * 
 *      reads in the spgs microcode for all of the spgs channels. 
 */ 
 
VOID PAT_BUFF::read_spgs_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr_arg, 
                                 F_STRM &obj, STS &sts) 
    { 
    REC_HEADER_CXX  rec_hdr;
    MCODE_HDR       mcode_hdr;
    WORD            devices[NO_SPG_PINS];
    WORD            device;
    INT             i; 
    LCOUNT          j; 
    PAT_STMT        *s; 

    if (pat_hdr_arg->spgs_mcode_offs == NO_DATA_WRITTEN)
        return;

  //find the spgs microcode record
    rec_hdr.goto_rec (pat_hdr_arg->spgs_mcode_offs, SPGS_MCODE_TYPE_REC, obj, sts);
    if (!sts.ok()) return; 
 
  //read in the microcode header
    obj.read (&mcode_hdr, sizeof (MCODE_HDR), sts, YES); 
    if (!sts.ok()) return; 
    
  //read in the device numbers of the spgs devices
    obj.read (devices, mcode_hdr.num_chans * sizeof (WORD), sts, YES); 
    if (!sts.ok()) return; 
 
  //loop over each spgs 
    for (i = 0; i < mcode_hdr.num_chans; i++) 
        { 
      //determine the device number for this channel 
        device = devices[i];

      //loop over each cpm vector 
        for (j = mcode_hdr.num_cpm_vect, s = cpm; --j >= 0; s = s->next_cpm()) 
            {
            s->cpm_vect()->spgs_ucode (device)->read (obj, sts);
            if (!sts.ok()) return; 
            } 
        } 
 
    }

/*-h-   VOID PAT_BUFF::read_spgr_ucode (cpm, pat_hdr_arg, obj, sts) 
 * 
 *      PAT_STMT        *cpm        - first cpm vector in buffer 
 *      PAT_HDR_REC_CXX *pat_hdr_arg    - the pattern header structure in memory                            
 *      F_STRM          &obj        - pattern object file
 *      STS             &sts        - returned status
 * 
 *      reads in the spgr microcode for all of the spgr channels. 
 */ 
 
VOID PAT_BUFF::read_spgr_ucode (PAT_STMT *cpm, PAT_HDR_REC_CXX *pat_hdr_arg, 
                                 F_STRM &obj, STS &sts) 
    { 
    REC_HEADER_CXX  rec_hdr;
    MCODE_HDR       mcode_hdr;
    WORD            devices[NO_SPG_PINS];
    WORD            device;
    INT             i; 
    LCOUNT          j; 
    PAT_STMT        *s;

    if (pat_hdr_arg->spgr_mcode_offs == NO_DATA_WRITTEN)
        return;

  //find the spgr microcode record
    rec_hdr.goto_rec (pat_hdr_arg->spgr_mcode_offs, SPGR_MCODE_TYPE_REC, obj, sts);
    if (!sts.ok()) return; 
 
  //read in the microcode header
    obj.read (&mcode_hdr, sizeof (MCODE_HDR), sts, YES); 
    if (!sts.ok()) return; 
    
  //read in the device numbers of the spgr devices
    obj.read (devices, mcode_hdr.num_chans * sizeof (WORD), sts, YES); 
    if (!sts.ok()) return; 
 
  //loop over each spgr 
    for (i = 0; i < mcode_hdr.num_chans; i++) 
        { 
      //determine the device number for this channel 
        device = devices[i];

      //loop over each cpm vector 
        for (j = mcode_hdr.num_cpm_vect, s = cpm; --j >= 0; s = s->next_cpm()) 
            {
            s->cpm_vect()->spgr_ucode (device)->read (obj, sts);
            if (!sts.ok()) return; 
            } 
        } 
 
    }

/*-h-   VOID PAT_BUFF::recr_stmt (TEXT *stmt, INT stmt_len, STMT_OBJ_ENTRY *stmt_obj_entry, STS & sts)
 *
 *      TEXT            *stmt           - text of statement (this must be an allocated
 *                                        buffer than can be permanently used in the
 *                                        stmt)
 *      INT             stmt_len        - length of stmt (chars)
 *      STMT_OBJ_ENTRY  *stmt_obj_entry - stmt text information from an object fiile
 *      STS             & sts           - returned status
 *  
 *      Recreates the statement of the type and with data given through
 *      the parameters to the function.  If the statement is a vector, space 
 *      is allocated for the varying data, but none is read in here.  After 
 *      all of the vectors have been read in, the data and microcode fields 
 *      are read from their appropriate spots in the object file. 
 */
VOID PAT_BUFF::recr_stmt (TEXT *stmt, INT , STMT_OBJ_ENTRY *stmt_obj_entry, STS & sts)
    {
    PAT_STMT    *s; 
    WORD        lbl_index = 0;    //declared label index if vector
    INT         use_set_size = 0; 
    INT         data_size;

  //create the new statement
    s = new PAT_STMT();
    s->txt = stmt;

  //set the scope of the new statement
    s->scope = following_scope (cs); 

  //add the new statement into statement list
    if (cs) 
        { 
        slist.insert_after (cs, s); 
        cs = cs->next (); 
        } 
    else /* empty buffer */ 
        { 
        slist.append (s); 
        cs = slist.head (); 
        }                     

  //set the current statement
    pc_curs = s;                       
    
  //if the statement has a parse error, mark it 
    if (stmt_obj_entry->flags & ERR_STMT)
        s->flags |= PARSE_ERR | USE_ERR; 

     if (stmt_obj_entry->use_set)
        use_set_size = *stmt_obj_entry->use_set * sizeof (WORD);

    if (stmt_obj_entry->stmt_type == CPM_VECTOR_STMT)
        {
        if ( (data_size = cpm_data_size()) )
            s->pdata = new CPM_VECTOR (data_size, 
                                       stmt_obj_entry->use_set, 
                                       use_set_size); 
       else
            s->pdata = new CPM_VECTOR (0);
                                                 
        recr_vect_links (s, stmt_obj_entry, sts);
        if (!sts.ok()) return;
        }
    else if (stmt_obj_entry->stmt_type == DPM_VECTOR_STMT)
        {
        if ( (data_size = dpm_data_size()) )
            s->pdata = new DPM_VECTOR (data_size, 
                                       stmt_obj_entry->use_set, 
                                       use_set_size); 
       else
            s->pdata = new DPM_VECTOR (0);  

        recr_vect_links (s, stmt_obj_entry, sts);
        if (!sts.ok()) return;
        }        
    else if (stmt_obj_entry->stmt_type == NULL_STMT)
        s->pdata = new PAT_NULL;
    else 
        sts.error (STS_ERROR, "Unknown Statement type %d in PAT_BUFF::recr_stmt",
                   stmt_obj_entry->stmt_type);

    }
 
 
/*-h-   LCOUNT remove_vectors(DECLP_LIST &list)
 *      DECLP_LIST &list -- list of decls
 *
 *      Removes vector statements from the the use_lists of declarations on
 *      'list'.  If the use_list is emptied, its declaration is removed from
 *      'list'.  Returns the length of the list after the operation is complete.
 */

PRIVATE LCOUNT remove_vectors (DECLP_LIST &list)
    {
    LCOUNT len = list.len();
    LCOUNT use_list_len;
    DECL *d;

    for (LCOUNT i = 0; i < len; )
        {
        d = list[i];
        use_list_len = d->unuse_vectors();
        if (!use_list_len)
            {
            list.del_elem (d);
            len --;
            }
        else
            i++;
        }
        return len;
    }


/*-h-   VOID PAT_INFO::recr_vect_links (PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts)
 *
 *      PAT_STMT        *s              - statement to recreate link for
 *      STMT_OBJ_ENTRY  *stmt_obj_entry - stmt information from an object fiile
 *      STS             & sts           - returned status
 *  
 *      Recreates links between vector stmts and symbols in the pattern
 */

VOID PAT_INFO::recr_vect_links (PAT_STMT *s, STMT_OBJ_ENTRY *stmt_obj_entry, STS &sts)
    {
    PSYM        *psym;
    LCOUNT      i;
    LWORD       *ud;
    PSYM_LABEL  *label;
    WORD        index;


  // 
  // The only declaration that can be made by a vector is a label.  There can 
  // be only one label per vector.  If the active list does not match the  
  // declaration list, the statement must be an error.

  //if the vector actively declares a label, recreate the label
    if (stmt_obj_entry->active_decl) 
        { 
      //find the label symbol 
        psym = (PSYM *)decl_tbl [stmt_obj_entry->active_decl[1]]; 
        
      //declare the label with the same label number as before 
        index = stmt_obj_entry->lbl_index;
        psym->val = label = new PSYM_LABEL (pat_buff->pat_no(), index, stmt_obj_entry->lab_type, psym);
        lbl_table.alloc (index, sts);
        lbl_table.set (index, label, sts); 
        psym->define (s); 
        psym->defined (YES);
 
      //set the label number in the vector 
        if (s->stype() == CPM_VECTOR_STMT)
            s->cpm_vect()->label_idx (index);
        else 
            s->dpm_vect()->label_idx (index); 

      //recreate the decl list 
        pc_make_decl.clear();
        pc_make_decl.append (psym);
        } 
    else if (stmt_obj_entry->decl) 
        { 
      //find the attempted declaration 
        DECL *decl = decl_tbl [stmt_obj_entry->decl[1]]; 
 
      //make sure this statement gets on the declared list
        decl->define (s);
 
      //recreate the decl list (note that vectors can only make one declaration)
        pc_make_decl.clear();
        if (stmt_obj_entry->decl) 
            pc_make_decl.append (decl_tbl [stmt_obj_entry->decl[1]]);
        } 
    else 
        pc_make_decl.clear();

  //recreate the use list 
    pc_use_decl.clear(); 
    if (stmt_obj_entry->use) 
        { 
        for (ud = stmt_obj_entry->use + 1, i = stmt_obj_entry->use[0]; --i >= 0; ud++) 
            { 
            DECL *decl = decl_tbl[*ud]; 
            pc_use_decl.append (decl);  
            decl->use (s); 
            }
        }

  //store the lists of declarations made and used into this statement recompile statements on use list
    s->set_use_decl_list (pc_make_decl, pc_use_decl); 
    }

                     
/*-h-   VOID PAT_INFO::recr_expr_tbl (STRM &po, STS &sts) 
 * 
 *      STRM            &po         - pattern object file 
 *      STS             &sts        - returned status
 *
 *      recreates the patterns expression table by reading the expression 
 *      table from the object file.
 */

//j make sure we seek before calling this 
VOID PAT_INFO::recr_expr_tbl (STRM &po, STS &sts)
    {
    LCOUNT          i; 
    EXPR_HEADER     expr_hdr;
    E_REF_LIST      *e_list;
    LCOUNT          j;
    E_REF           *ref;
    REC_HEADER_CXX  rec_hdr;
    EXPR_TBL_HDR    hdr;
 
  //read the expression table record header
    rec_hdr.read_check (EXPR_TBL_TYPE_REC, po, sts); 
    if (!sts.ok()) 
        return;

  //read in the expression table header 
    po.read (&hdr, sizeof (EXPR_TBL_HDR)); 
    if (!sts.ok()) 
        return;
    
  //loop over each expression
    for (i = hdr.num_expr; --i >= 0; ) 
        { 
      //read the header for this expression
        po.read (&expr_hdr, sizeof (EXPR_HEADER), sts, YES); 
        if (!sts.ok()) 
            return; 
            
      //allocate an expression list  
        e_list = new E_REF_LIST;
 
      //read in the expression list 
        for (j = expr_hdr.num_elem; --j >= 0; ) 
            { 
          //read in the expression component and add it to the list
            ref = new E_REF;
            ref->read (po, sts); 
            if (!sts.ok()) 
                return; 
            e_list->append (ref); 

#ifdef SPG_IMPLEMENTED
          //patch any spg label references and update the use counts
            if (ref->cpm_or_dpm == SPGS_LTYPE)
                { 
                PSYM_SPG_BLK *spg = (PSYM_SPG_BLK *)(prog_info->spgs_blks[ref->value]->val);
                ref->value = spg->index();
                spg->inc_use(); 
                }
            else if (ref->cpm_or_dpm == SPGR_LTYPE) 
                {
                PSYM_SPG_BLK *spg = (PSYM_SPG_BLK *)(prog_info->spgr_blks[ref->value]->val);
                ref->value = spg->index();
                spg->inc_use();
                }
#endif
            } 
 
      //add the expression list into the table
        expr_table.add_expr (expr_hdr.tbl_index, e_list, sts); 
        } 
 
    }                            

/*-h-   PAT_DATA *PAT_BUFF::recr_cpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 
 *  
 *      STMT_OBJ_ENTRY      *stmt_obj_entry     - statement info from object file
 * 
 *      recr_cpm_vect allocates the space for the varying data and fills in the 
 *      use set.  It does not fill in any other information.  The remainder is 
 *      filled in later by reading the object file 
 */ 
 
PAT_DATA *PAT_BUFF::recr_cpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 
    { 
    CPM_VECTOR  *pdata;  
    INT         len, u_len;
    WORD        *use_set_var;
    pdata = new CPM_VECTOR (cpm_data_size());   
 
    use_set_var = stmt_obj_entry->use_set_val (u_len);
    if (use_set_var)
        move_words (pdata->use_set (len), use_set_var, u_len); 

    return (pdata);
    } 
    
/*-h-   PAT_DATA *PAT_BUFF::recr_dpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 
 * 
 *      STMT_OBJ_ENTRY      *stmt_obj_entry     - statement info from object file
 * 
 *      allocates the varying data space for the vector and fills in the use 
 *      set from the stmt_obj_entry.  The rest of the data and microcode will 
 *      be filled in later by reading the object file 
 */ 
 
PAT_DATA *PAT_BUFF::recr_dpm_vect (STMT_OBJ_ENTRY *stmt_obj_entry) 
    { 
    DPM_VECTOR  *pdata; 
    INT         u_len, len; 
    WORD        *use_set_var; 
 
    pdata = new DPM_VECTOR (dpm_data_size()); 
 
    use_set_var = stmt_obj_entry->use_set_val (u_len); 
    if (use_set_var) 
        move_words (pdata->use_set (len), use_set_var, u_len); 
 
    return (pdata); 
    }
                               
/*-h-   BOOL PMOD_BUFF::read_po_file (F_STRM &src, STS &sts) 
 *                               
 *      F_STRM &src         - stream object bound to module source
 *      STS    &sts         - returned status
 *  
 *      Reads in an object file for a pattern module when the object file
 *      does not need to be recompiled.  The caller checks the global
 *      recompile flag before calling this routine and sets it if this
 *      routine fails.
 */

BOOL PMOD_BUFF::read_po_file (STS &sts) 
    { 
    F_STRM      s_obj;        // stream for object file
    F_STRM      src;        // stream for source file
    MOD_HDR_REC mod_hdr;    // object module header
    FILENAME    tmp;
          
   //Obviously, if the object file does not exist, the source must be compiled
    if (!obj_exists ())
        return NO; 

  //open the module object file
    open_po_file (s_obj, sts);
    if (!sts.ok())
        return NO;  

  //read in the module header 
    mod_hdr.read (s_obj, sts); 
    if (!sts.ok())
        {
        s_obj.close();
        return NO; 
        }
              
 // Check that the modification time of the module source is the same as
 // that stored in the object file.
 // Check that the module source is the same file referred to in the object 
 // header. 
 // spr 4478: check that the current program is the same as referred to in
 // the object file.
        
    if (!stamps_checked() &&
       (!check_timestamps_strictly (mod_hdr) || !check_source_path (mod_hdr)
        || !check_program_path (mod_hdr) || !check_use_stamps (mod_hdr)))
        {
        s_obj.close();
        return NO;
        } 
    debug_pf ("Reading Pattern Object:   %s\n", 
              debugger_obj_file_name (prog_info->program_name()));

  // open module source

    open_po_source (src, sts);
    if (!sts.ok())
        {
        s_obj.close();
        return NO;
        }

        
  //process each pattern (the module is the first pattern in the file) 
    for (INT i = 0; i < mod_hdr.pat_offsets.len(); i++) 
        { 
      //read in the pattern header
        PAT_OFF_REC_CXX pat = mod_hdr.pat_offsets[i]; 
        s_obj.seek (pat.pat_offset.pat_hdr_offs, sts); 
        if (!sts.ok())
            { 
            src.close();
            s_obj.close();
            return NO;
            } 
            
        PAT_HDR_REC_CXX pat_hdr_arg;
        pat_hdr_arg.read (s_obj, sts); 
        if (!sts.ok())
            return NO;
 
      //read in the pattern or module 
        if (i == 0) 
            { 
          /*Change the pattern number to that specified in the header*/
            prog_info->realloc_pat_num (pat_num, (WORD) pat_hdr_arg.tc_globals.pattern_number, this);
            pat_num = (WORD) pat_hdr_arg.tc_globals.pattern_number;
                
          /*read in the environment page of the module*/
            pc_info = pat_buff = this; 
            read_po_pattern (YES, s_obj, src, &pat_hdr_arg, sts); 
            }
        else // must be a pattern 
            { 
            pc_info = pat_buff = new PAT_BUFF (this, (WORD) pat_hdr_arg.tc_globals.pattern_number); 
            patterns.append (pat_buff);
            pat_buff->read_po_pattern (NO, s_obj, src, &pat_hdr_arg, sts); 
            }
        if (!sts.ok())
            {
            s_obj.close();
            src.close();
            return NO;  
            }
        }

    s_obj.close();
    src.close();
    return YES; 
    }

/*-h-   VOID PAT_INFO::recr_blk_use (F_STRM &s_obj, PAT_HDR_REC_CXX *pat_hdr_arg, STS &sts) 
 * 
 *      F_STRM              &s_obj        - pattern object file 
 *      PAT_HDR_REC_CXX     pat_hdr_arg     - pattern header 
 *      STS                 &sts        - returned status 
 * 
 *      recreates the lists of vms and spg blocks used by this pattern.  This 
 *      is done by reading the corresponding block tables from the object file 
 */ 
 
VOID PAT_INFO::recr_blk_use (F_STRM &s_obj, PAT_HDR_REC_CXX *pat_hdr_arg, STS &sts) 
    { 
  //read in the vms20 input blocks
    recr_vms_blk_use (s_obj, VMS20_IBLK_TBL_TYPE_REC,  
                      pat_hdr_arg->vms20_input_block_table_offs,  
                      pat_hdr_arg->tc_globals.vms20_pins, iblks20, sts);
    if (!sts.ok()) return; 

  //read in the vms8 measure blocks
    recr_vms_blk_use (s_obj, VMS8_MSR_BLK_TYPE_REC,  
                      pat_hdr_arg->vms8_msr_blk_offs,  
                      pat_hdr_arg->tc_globals.vms8_pins, mblks8, sts);
    if (!sts.ok()) return; 

  //read in the vms8 input blocks
    recr_vms_blk_use (s_obj, VMS8_IBLK_TBL_TYPE_REC,  
                      pat_hdr_arg->vms8_input_block_table_offs,  
                      pat_hdr_arg->tc_globals.vms8_pins, iblks8, sts);
    if (!sts.ok()) return; 
    }
  

/*-h-   VOID recr_vms_blk_use (obj, rec_typ, offset, pins, blk_use, sts) 
 * 
 *      F_STRM          &obj        - object file 
 *      OBJ_REC_TYPE    rec_typ     - vms record type (VMS20_IBLK_TBL_TYPE_REC, 
 *                                    VMS8_IBLK_TBL_TYPE_REC, VMS8_MSR_BLK_TYPE_REC)
 *      LCOUNT          offset      - offset into object file  
 *      WORD            *pins       - list of vms pin numbers, pins[0] should 
 *                                    be the number of pins (from pm_header) 
 *      BLK_USE_LL      *blk_use    - array of use lists indexed by device number 
 *      STS             &sts        - returned status
 * 
 *      The use block list for each vms consists of a list of input blocks and 
 *      (for the vms8) measure blocks used in the pattern.  Each entry contains  
 *      the block number and the number of times that block is used in the  
 *      pattern (in this device). 
 * 
 *      This list is recreated by reading the input or measure block table from  
 *      the object file.  The input/measure block table contains the block  
 *      number and use count.  One table is written out for each active device  
 *      in the pattern.  The tables are written in the order the devices appear  
 *      in the pm_header.  This description should be passed to the 'pins' 
 *      parameter.
 */ 
 
VOID recr_vms_blk_use (F_STRM &obj, OBJ_REC_TYPE rec_typ, LCOUNT offset,  
                        WORD *pins, BLK_USE_LL *blk_use, STS &sts) 
    { 
    REC_HEADER_CXX  rec_hdr; 
    WORD            tbl_cnt;
    INT             i, j;
    LWORD           blk_cnt;
    WORD            device;
    USE_OBJ_ENTRY   use_obj;
    IBLK_OBJ_ENTRY  iblk; 

    if (offset == NO_DATA_WRITTEN)
        return;
 
    rec_hdr.goto_rec (offset, rec_typ, obj, sts);
    if (!sts.ok()) return;
 
  //read in the number of tables
    obj.read (tbl_cnt, sts, YES); 
    if (!sts.ok()) return;     
 
  //read in each table 
    for (i = 1; i <= tbl_cnt; i++) 
        { 
      //determine which device this is
        device = pins[i];

      //find the linked list for this device 
        BLK_USE_LL  &bu = blk_use[device];

      //read in the number of blocks
        obj.read (blk_cnt, sts, YES); 
        if (!sts.ok()) return; 
 
      //for each block 
        for (j = 1; j <= (int)blk_cnt; j++) 
            { 
          //read in the use info  
            obj.read (&use_obj, sizeof (USE_OBJ_ENTRY), sts, YES); 
            if (!sts.ok()) return; 
     
          //skip over the measure block or input block
            if (rec_typ == VMS8_MSR_BLK_TYPE_REC) 
                { 
                obj.seek (obj.offset() + sizeof (VMS8_MBLOCK_ENTRY), sts);
                if (!sts.ok()) return; 
                }                 
            else
                {
                obj.read (&iblk, sizeof (IBLK_OBJ_ENTRY), sts, YES); 
                if (!sts.ok()) return; 
                obj.seek (obj.offset() + (iblk.size * sizeof (LWORD)), sts); 
                if (!sts.ok()) return;
                }

          //add this block to the list
            bu.append (new BLK_USE (use_obj.block_no, use_obj.use)); 
            } 
        } 
    }
