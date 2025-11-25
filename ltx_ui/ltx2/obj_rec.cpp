/* 
 *  obj_rec.cxx  --  routines that implement the methods used in records from 
 *                   pattern object files.  The definitions of these classes 
 *                   are in object_file.hxx 
 * 
 *  Revision History:  
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  20-May-94   alb     Added cases for private constant blocks in obj_rec_txt
 *  07-20-93    Ken     Added ssd capability
 *  15-Jul-93   JHP     Changed MOD_HDR_REC::read() to check for incompatible
 *                      and/or invalid pattern object files
 *  15-Jun-93   JHP     Fixed problem with STMT_OBJ_ENTRY::read().  The first
 *                      implementation was not updated to match the second
 *  08-Jun-93   JHP     Fixed bug with allocating use_sets, and added a second
 *                      faster version of STMT_OBJ_ENTRY::read
 *  09-Apr-93   alb     support for dsp lib time stamp in object file:
 *                      - MOD_HDR_REC::read, added reading of dsp stamp
 *                      - MOD_HDR_REC::dump, added dumping of dsp stamp
 *                      - MOD_HDR_REC::write, added writing of dsp stamp
 *  19-Mar-93   alb     obj_rec_txt(): added incremental record types, added
 *                      dates parameter to MOD_HDR_REC::dump
 *  28-Jan-92   JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include <stdio.h>
 
#include "include/ltx_std.h"
#include "include/object_file.hxx"
#include "include/indent_strm.hxx"
#include "include/files.h"
#include "include/ltx2_error.h"
#include "include/align.hxx"

/* 
 * Forward Declarations 
 */ 

PRIVATE LWORD *read_lword_list (STRM &strm, STS &sts);
PRIVATE TEXT *fmt_lword_list (LWORD *list);

/*-h-   VOID MOD_HDR_REC::read (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to read from
 *      STS         &sts        - returned status
 * 
 *      reads a module header record from the specified strm.  The strm should be 
 *      positioned at the beginning of the record. 
 */ 
 
VOID MOD_HDR_REC::read (STRM &strm, STS &sts) 
{ 
    REC_HEADER_CXX  rec_hdr; 

  //read in the module record header 
    REC_HEADER_CXX::read_check (MOD_HDR_TYPE_REC, strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //read in the hdr constants 
    HDR_CONST_CXX::read (strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //make sure this is a valid and compatible object file
    if (object_file_mark != OBJECT_FILE_MARK)
        {
        sts.error (INVALID_MODULE, "The file is not a valid object file");
        return;
        }
    if (compat_version != OBJECT_FILE_VERSION)
        {
        sts.error (INVALID_MODULE, "The object module is in an obsolete format");
        return;
        }

  //read in the record header for the timestamps 
    rec_hdr.read_check (DATE_STAMP_TYPE_REC, strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //read in the module source timestamp 
    mod_src.read (strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //read in the program source timestamp 
    program_src.read (strm, sts); 
    if (!sts.ok()) 
        return; 

  //read in the dsp library timestamp
    dsp_lib_src.read (strm, sts);
    if (!sts.ok())
        return;
 
  //read in the timestamp of each used module 
    LWORD           cnt; 
    SRC_STAMP_CXX   src_stamp;
    strm.read (cnt, sts, YES); 
    if (!sts.ok()) 
        return; 
    while (cnt--) 
        {
        src_stamp.read (strm, sts); 
        if (!sts.ok()) 
            return; 
        used_mod_src.append (src_stamp); 
        } 
 
  //read in the offset of each pattern 
    PAT_OFF_REC_CXX pat_off;
    for (cnt = num_patterns + 1; cnt; cnt--) // add 1 for module record
        { 
        pat_off.read (strm, sts); 
        if (!sts.ok()) 
            return; 
        pat_offsets.append (pat_off); 
        } 
 
}        

/*-h-   VOID MOD_HDR_REC::write (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to write from
 *      STS         &sts        - returned status
 * 
 *      writes a module header record to the specified strm.   
 */ 
 
VOID MOD_HDR_REC::write (STRM &strm, STS &sts) 
{ 
  //calculate the length of the record 
    calc_rec_len();

  //write in the module record header 
    REC_HEADER_CXX::write (strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //write in the hdr constants 
    HDR_CONST_CXX::write (strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //write the record header for the timestamps 
    REC_HEADER_CXX rec_hdr (DATE_STAMP_TYPE_REC, stamp_len());
    rec_hdr.write (strm, sts); 
    if (!sts.ok()) 
        return; 
 
  //write in the module source timestamp 
    mod_src.write (strm, sts); 
    if (!sts.ok()) 
        return; 

 
  //write in the program source timestamp 
    program_src.write (strm, sts); 
    if (!sts.ok()) 
        return; 

  //write in the dsp library timestamp
    dsp_lib_src.write (strm, sts);
    if (!sts.ok())
        return;
 
  //write in the timestamp of each used module 
    int cnt = (int)used_mod_src.len();
    strm.write (cnt, sts); 
    if (!sts.ok()) 
        return; 
    for (cnt = 0; cnt < (int) used_mod_src.len(); cnt++) 
        {
        used_mod_src[cnt].write (strm, sts); 
        if (!sts.ok()) 
            return; 
        } 
 
  //write the offset of each pattern 
    for (cnt = 0; cnt < (int) pat_offsets.len(); cnt++) 
        { 
        pat_offsets[cnt].write (strm, sts); 
        if (!sts.ok()) 
            return; 
        }

}        
 
/*-h-   LWORD MOD_HDR_REC::pat_rec_len() 
 *  
 *      Returns the length of the pattern offset records (in bytes) 
 */ 
 
LWORD MOD_HDR_REC::pat_rec_len() 
{
    INT     index; 
    LWORD   pat_offs_len = 0;

    for (index = 0; index < pat_offsets.len(); index++)
        pat_offs_len += pat_offsets[index].header.length + sizeof (REC_HEADER);

    return (pat_offs_len); 
} 

/*-h-   VOID MOD_HDR_REC::check_timestamps (STS &sts) 
 * 
 *      STS         &sts        - returned status
 * 
 *      returns a bad status if any of the timestamps are out of date 
 */ 
 
VOID MOD_HDR_REC::check_timestamps (STS &sts) 
{ 
    mod_src.check_timestamp(sts); 
    if (!sts.ok()) 
        return; 
 
    program_src.check_timestamp (sts); 
    if (!sts.ok()) 
        return; 
 
    for (INT i = 0; i < used_mod_src.len(); i++) 
        { 
        used_mod_src[i].check_timestamp (sts); 
        if (!sts.ok()) 
            return; 
        } 
 
}    

/*-h-   VOID PAT_OFF_REC_CXX::read (strm, sts) 
 * 
 *      STRM        &strm       - strm to read from 
 *      STS         &sts        - returned status 
 * 
 *      reads a pattern offset record from the specified stream 
 */ 
 
VOID PAT_OFF_REC_CXX::read (STRM &strm, STS &sts) 
{ 
  //read in the record header and make sure its the right type
    ((REC_HEADER_CXX *) &header)->read_check (PAT_OFFSET_TYPE_REC, strm, sts); 
    if (!sts.ok())  
        return;
 
  //read in the pattern offset 
    strm.read (&pat_offset, sizeof (pat_offset), sts, YES); 
    if (!sts.ok()) 
        return; 
 
  //read in the pattern name (name length determined by record length) 
    LCOUNT  len = header.length - sizeof (pat_offset); 
    strm.read (pat_name, len, sts, YES); 
    if (!sts.ok()) 
        return; 
    pat_name[len] = EOS; 
}

/*-h-   VOID PAT_OFF_REC_CXX::write (strm, sts) 
 * 
 *      STRM        &strm       - strm to write from 
 *      STS         &sts        - returned status 
 * 
 *      writes a pattern offset record to the specified stream 
 */ 
 
VOID PAT_OFF_REC_CXX::write (STRM &strm, STS &sts) 
{ 
  //determine the length of the record 
    header.length = sizeof (pat_offset) + strlen (pat_name);

  //write in the record header 
    ((REC_HEADER_CXX *) &header)->write (strm, sts); 
    if (!sts.ok())  
        return;
 
  //write in the pattern offset 
    strm.write (&pat_offset, sizeof (pat_offset), sts); 
    if (!sts.ok()) 
        return; 
 
  //write in the pattern name  
    strm.write (pat_name, strlen (pat_name), sts); 
    if (!sts.ok()) 
        return; 
}

/*-h-   VOID MOD_HDR_REC::dump (STRM &strm, BOOL dates) 
 * 
 *      STRM        &strm       - strm to dump to
 *      BOOL        dates       - YES: (default), dump date stamps 
 *  
 *      dumps out the contents of the module hdr record to the specified strm 
 */ 
 
VOID MOD_HDR_REC::dump (STRM &strm, BOOL dates) 
{    

    INT i;
    strm.printf ("record length             = %d bytes\n", length); 
    strm.printf ("object file mark          = %08X\n", object_file_mark); 
    strm.printf ("object file version       = %d\n", compat_version);
    strm.printf ("release                   = %d\n", release); 
    strm.printf ("version                   = %d\n", version); 
    strm.printf ("number of module stmts    = %d\n", num_mod_stmt); 
    strm.printf ("number of patterns        = %d\n", num_patterns); 
                                                     
    if (dates)
        {
        strm.printf ("Module timestamp          = "); 
        mod_src.dump (strm); 
        strm.printf ("Program timestamp         = "); 
        program_src.dump (strm); 
        strm.printf ("Dsp library timestamp     = ");
        dsp_lib_src.dump (strm);
        for ( i = 0; i < used_mod_src.len(); i++) 
            { 
            if (i == 0)
                strm.printf ("Used Modules timestamps   = ");
            else 
                strm.printf ("                            ");
            used_mod_src[i].dump (strm); 
            } 
        }

    for (i = 0; i < pat_offsets.len(); i++) 
        { 
        strm.printf ("pattern '%s':\n", pat_offsets[i].pat_name); 
        strm.printf ("    pattern offset        = %d\n", pat_offsets[i].pat_offset.pat_hdr_offs); 
        strm.printf ("    pattern number        = %d\n", pat_offsets[i].pat_offset.pat_number); 
        } 
 
}  
 
/*-h-   VOID PAT_HDR_REC_CXX::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps the contents of the pattern header to the specified strm 
 */ 
 
VOID PAT_HDR_REC_CXX::dump (STRM &strm) 
{ 
    strm.printf ("DSP fcts file name offset  = %d\n", dsp_file_name_offs);
    strm.printf ("Channels list offset       = %d\n", channels_list_offs);
    strm.printf ("UCODE list offset          = %d\n", ucode_list_offs);
    strm.printf ("WCM table offset           = %d\n", wcm_table_offs);
    strm.printf ("ACM table offset           = %d\n", acm_table_offs);
    strm.printf ("CPM data A offset          = %d\n", cpm_data_a_offs);
    strm.printf ("CPM data B offset          = %d\n", cpm_data_b_offs);
    strm.printf ("CPM ssd drive offset       = %d\n", ssd_drv_offs);
    strm.printf ("CPM ssd compare offset     = %d\n", ssd_cmp_offs);
    strm.printf ("CPM ssd record offset      = %d\n", ssd_rec_offs);
    strm.printf ("CPM microcode offset       = %d\n", cpm_microcode_offs);
    strm.printf ("DPM data A offset          = %d\n", dpm_data_a_offs);
    strm.printf ("DPM data B offset          = %d\n", dpm_data_b_offs);
    strm.printf ("DPM microcode offset       = %d\n", dpm_microcode_offs);
    strm.printf ("Label table offset         = %d\n", label_table_offs);
    strm.printf ("Expression table offset    = %d\n", expr_table_offs);
    strm.printf ("VMS20 output blocks offset = %d\n", vms20_output_block_table_offs);
    strm.printf ("VMS20 input blocks offset  = %d\n", vms20_input_block_table_offs);
    strm.printf ("VMS20 microcode offset     = %d\n", vms20_mcode_offs);
    strm.printf ("VMS8 output blocks offset  = %d\n", vms8_output_block_table_offs);
    strm.printf ("VMS8 input blocks offset   = %d\n", vms8_input_block_table_offs);
    strm.printf ("VMS8 measure blocks offset = %d\n", vms8_msr_blk_offs);
    strm.printf ("VMS8 microcode offset      = %d\n", vms8_mcode_offs);
    strm.printf ("SPGS microcode offset      = %d\n", spgs_mcode_offs);
    strm.printf ("SPGS output blocks offset  = %d\n", spgs_output_block_table_offs);
    strm.printf ("SPGR microcode offset      = %d\n", spgr_mcode_offs);
    strm.printf ("SPGR output blocks offset  = %d\n", spgr_output_block_table_offs);
    strm.printf ("Symbol table offset        = %d\n", sym_tab_offs); 
    strm.printf ("Format table offset        = %d\n", fmt_tab_offs); 
    strm.printf ("Text record offset         = %d\n", txt_offs);
    strm.printf ("\nPM_HEADER contents:\n"); 

    INDENT_STRM iout (&strm); 
    iout.push_indent();
    dump_tc_globals ((PM_HEADER&)tc_globals, iout);
}     
 
/*-h-   VOID SRC_STAMP_CXX::check_timestamp (STS &sts) 
 * 
 *      STS         &sts        - returned status 
 * 
 *      Returns a bad status if the timestamp is out of date 
 */ 
 
VOID SRC_STAMP_CXX::check_timestamp (STS &sts) 
{
    struct stat  src_stat;
    
    if (!file_exist (path))
        {
        sts.error (STS_ERROR, "File %s does not exist\n", path);
        return;
        }

    stat (path, &src_stat);           //take the file statistics     
    if (modif_date != src_stat.st_mtime)
        {
        sts.error (STS_ERROR, "File %s modified\n", path);
        return;
        }
} 
 
/*-h-   TEXT *obj_rec_txt (WORD obj_rec_type) 
 * 
 *      WORD        obj_rec_type        - the object record type (from 
 *                                        obj_record_type.h)
 * 
 *      Returns a textual description of the specified record type 
 */ 
 
const char *obj_rec_txt (WORD obj_rec_type) 
{ 
    PRIVATE TEXT    buff[50];

    switch (obj_rec_type) 
        { 
        case NO_OBJ:                      return ("no type");
        case OBJ_STRING_TYPE_REC:         return ("string");
        case MOD_HDR_TYPE_REC:            return ("module header");
        case DATE_STAMP_TYPE_REC:         return ("modules & program date stamp");
        case PAT_OFFSET_TYPE_REC:         return ("record with a pattern header offset");
        case PAT_HDR_TYPE_REC:            return ("pattern header");
        case CHAN_LIST_TYPE_REC:          return ("list of channels");
        case UCODE_LIST_TYPE_REC:         return ("ucode list");
        case WCM_TBL_TYPE_REC:            return ("wcm table");
        case ACM_TBL_TYPE_REC:            return ("acm table");
        case CPM_DATA_TYPE_REC:           return ("cpm data A or B");
        case DPM_DATA_TYPE_REC:           return ("dpm data A or B");
        case CPM_MCODE_TYPE_REC:          return ("cpm microcode");
        case DPM_MCODE_TYPE_REC:          return ("dpm microcode");
        case LBL_TBL_TYPE_REC:            return ("label table");
        case EXPR_TBL_TYPE_REC:           return ("expression table");
        case VMS20_OBLK_TBL_TYPE_REC:     return ("vms20 output block table");
        case VMS20_IBLK_TBL_TYPE_REC:     return ("vms20 input block table");
        case VMS20_MCODE_TYPE_REC:        return ("vms20 microcode");
        case VMS8_OBLK_TBL_TYPE_REC:      return ("vms8 output block table");
        case VMS8_IBLK_TBL_TYPE_REC:      return ("vms8 input block table");
        case VMS8_MSR_BLK_TYPE_REC:       return ("vms8 measure block table");
        case VMS8_MCODE_TYPE_REC:         return ("vms8 microcode");
        case SPGS_MCODE_TYPE_REC:         return ("spgs microcode");
        case SPGR_MCODE_TYPE_REC:         return ("spgr microcode");
        case MOD_SYM_TYPE_REC:            return ("module symbol table");
        case MOD_FMT_TYPE_REC:            return ("module format table");
        case PAT_SYM_TYPE_REC:            return ("pattern symbol table");
        case PAT_FMT_TYPE_REC:            return ("pattern format table");
        case MOD_TEXT_TYPE_REC:           return ("module stmts");
        case PAT_TEXT_TYPE_REC:           return ("pattern stmts");
        case SPGS_OBLK_TBL_TYPE_REC:      return ("spgs output block table");
        case SPGR_OBLK_TBL_TYPE_REC:      return ("spgr output block table"); 
        case WCM_ITBL_TYPE_REC:           return ("wcm table - incremental load");
        case ACM_ITBL_TYPE_REC:           return ("acm table - incremental load");
        case CPM_IDATA_TYPE_REC:          return ("cpm data - incremental load");
        case CPM_IMCODE_TYPE_REC:         return ("cpm microcode - incremental load");
        case DPM_IDATA_TYPE_REC:          return ("dpm data - incremental load");
        case DPM_IMCODE_TYPE_REC:         return ("dpm microcode - incremental load");
        case SSD_DRV_TYPE_REC:            return ("ssd drive data");
        case SSD_CMP_TYPE_REC:            return ("ssd compare data ");
        case SSD_REC_TYPE_REC:            return ("ssd record data");
        case SSD_IDRV_TYPE_REC:           return ("ssd drive data - incremental load ");
        case SSD_ICMP_TYPE_REC:           return ("ssd compare data - incremental load ");
        case SSD_IREC_TYPE_REC:           return ("ssd record data - incremental load ");

        default: 
            sprintf (buff, "unknown record %d", obj_rec_type); 
            return (buff); 
        } 
 
} 

/*-h-   TEXT *pat_stype_txt (PAT_STYPE typ) 
 * 
 *      PAT_STYPE       typ     - pattern statement type whose text is desired
 * 
 *      Returns a textual description of the specified pattern stmt type 
 */ 
 
const char *pat_stype_txt (PAT_STYPE typ) 
{ 
    PRIVATE TEXT    buff[50];

    switch (typ) 
        { 
        case NO_STMT:                 return ("not a statement");
        case CONST_STMT:              return ("constant declaration ");
        case BEGIN_CONST_STMT:        return ("Start of CONST block");
        case END_CONST_STMT:          return ("End of CONST block");
        case BEGIN_PRIVATE_STMT:      return ("Start of PRIVATE CONST block");
        case END_PRIVATE_STMT:        return ("End of PRIVATE CONST block");
        case USE_STMT:                return ("use statement ");
        case DEF_FMT_STMT:            return ("define format statement");
        case DEF_HDR_STMT:            return ("define header statement");
        case DEF_CHAN_STMT:           return ("define channel statement");
        case DEF_VMS20_FCT:           return ("define vms20 function statement");
        case DEF_VMS20_BLK:           return ("define vms20 block statement");
        case DEF_VMS8_FCT:            return ("define vms8 function statement");
        case DEF_VMS8_BLK:            return ("define vms8 block statement");
        case DEF_SPGR_BLK:            return ("define vms8 block statement");
        case DEF_SPGS_BLK:            return ("define vms8 block statement");
        case PAT_MOD_STMT:            return ("pattern module statement");
        case USE_DP_STMT:             return ("use dp [pinset] statement");
        case USE_DSP_FCT:             return ("use dsp function statement");
        case DP_EXPORT_STMT:          return ("Surprise! a dp_export statement");
        case PAT_START_STMT:          return ("dp_pattern <name> statement");
        case PAT_END_STMT:            return ("end_dp_pattern");
        case CPM_START_STMT:          return ("start of dp control pattern");
        case CPM_END_STMT:            return ("end_dp_control_pattern ");
        case DPM_START_STMT:          return ("start of dp data pattern");
        case DPM_END_STMT:            return ("end_dp_data_pattern ");
        case CPM_VECTOR_STMT:         return ("Vector within the cpm scope");
        case DPM_VECTOR_STMT:         return ("Vector within the dpm scope");
        case NEW_MODULE_SCOPE:        return ("Synthetic statement type for new module scope");
        case NULL_STMT:               return ("Blank line or comment");
        case PAT_SCOPE_STMT:          return ("Synthetic scoping statement for entire pattern");
        case DEF_SSD_RATE_STMT:       return ("define dp ssd data rate scaler");
        case DEF_SSD_BLK_STMT:        return ("define dp ssd record block");
        default: 
            sprintf (buff, "unknown pat stmt %d", typ); 
            return (buff); 
        } 
 
} 
 
/*-h-   VOID SYM_TBL_REC::read_sym_list (list, strm, sts) 
 * 
 *      SYM_OBJ_LIST        &list       - list to read into 
 *      STRM                &strm       - stream to read from 
 *      STS                 &sts        - returned status 
 * 
 *      read_sym_list reads the symbols from the object file and places 
 *      them in list.  SYM_TBL_REC::read() must have been performed 
 *      immediately before this call
 */ 
 
VOID SYM_TBL_REC::read_sym_list (SYM_OBJ_LIST &list, STRM &strm, STS &sts) 
{ 
    INT                 i; 
    SYM_OBJ_ENTRY_CXX   sym;
 
    list.clear();

    for (i = 0; i < (int)num_symbols; i++) 
        { 
        sym.read (strm, sts);
        if (!sts.ok()) 
            return;         
        list.append (sym); 
        } 
 
} 
 
/*-h-   VOID SYM_OBJ_ENTRY_CXX::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps a description of the symbol to the specified strm 
 */ 
 
VOID SYM_OBJ_ENTRY_CXX::dump (STRM &strm) 
{ 
    strm.printf ("Symbol '%s':\n", name);
    strm.printf ("    Symbol Number         = %d\n", sym_num); 
    strm.printf ("    Symbol Name Length    = %d\n", name_len); 
    strm.printf ("    Symbol Flags          = "); 
    switch (flags) 
        { 
        case VMS8_MBLK:     strm.printf ("vms8 measure block\n"); break; 
        case VMS20_IBLK:    strm.printf ("vms20 input block\n"); break; 
        case SPGS_LABEL:    strm.printf ("spg send label\n"); break;
        case SPGR_LABEL:    strm.printf ("spg receive label\n"); break;
        case SSD_LABEL:     strm.printf ("ssd record label\n"); break;
        default:            strm.printf ("%04X\n", flags);
        } 

    strm.printf ("    Symbol Type           = %s\n", psym_type_txt ((PSYM_TYPE) sym_type)); 
    strm.printf ("    use count             = %d\n", use_count); 
    strm.printf ("    use_bit               = %d\n", use_bit); 
    strm.printf ("    index                 = %d\n", index);
} 
 
/*-h-   CONSTRUCTOR SYM_OBJ_ENTRY_CXX (num, sym_name, sflags, typ, ucount, ubit) 
 * 
 *      LCOUNT          num         - symbol number (identifies it in sym tbl) 
 *      TEXT            *sym_name   - symbol name 
 *      WORD            sflags      - symbol flags 
 *      LWORD           typ         - symbol typ (PSYM_TYPE) 
 *      LWORD           ucount      - use count 
 *      INT             ubit        - use bit 
 * 
 *      builds a symbol table object entry with the specified settings 
 */ 
 
CONSTRUCTOR SYM_OBJ_ENTRY_CXX::SYM_OBJ_ENTRY_CXX (LCOUNT num, TEXT *sym_name, 
                WORD sflags, LWORD typ, LWORD ucount, INT ubit) 
{ 
    sym_num = num; 
    flags = sflags; 
    sym_type = typ; 
    use_count = ucount; 
    use_bit = ubit; 
    if (sym_name) 
        {
        name_len = strlen (sym_name); 
        strcpy (name, sym_name); 
        } 
    else 
        { 
        name_len = 0; 
        name[0] = EOS; 
        }
}
 
/*-h-   VOID FMT_OBJ_ENTRY_CXX::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps a description of the format to the specified strm 
 */ 
 
VOID FMT_OBJ_ENTRY_CXX::dump (STRM &strm) 
{ 
    TEXT    char1;
    TEXT    char2;
 
    char1 = name >> 8; 
    if (!char1) 
        char1 = ' '; 
 
    char2 = name & 0xFF; 
    if (!char2) 
        char2 = ' ';

    strm.printf ("format chars '%c%c':\n", char1, char2); 
    strm.printf ("    format Number         = %d\n", sym_num); 
    strm.printf ("    format Name Length    = %d\n", name_len); 
    strm.printf ("    symbol Flags          = %04X\n", flags); 
    strm.printf ("    format Type           = %d\n", sym_type); 
    strm.printf ("    use count             = %d\n", use_count); 
    strm.printf ("    use_bit               = %d\n", use_bit); 
    strm.printf ("    format a side         = %04X\n", fmt_a); 
    strm.printf ("    format b side         = %04X\n", fmt_b); 
    strm.printf ("    format flags          = %04X\n", fmt_flags);
} 
 
/*-h-   VOID FMT_TBL_REC::read_fmt_list (list, strm, sts) 
 * 
 *      FMT_OBJ_LIST        &list       - list to read into 
 *      STRM                &strm       - stream to read from 
 *      STS                 &sts        - returned status 
 * 
 *      read_fmt_list reads the formats from the object file and places 
 *      them in list.  FMT_TBL_REC::read() must have been performed 
 *      immediately before this call
 */ 
 
VOID FMT_TBL_REC::read_fmt_list (FMT_OBJ_LIST &list, STRM &strm, STS &sts) 
{ 
    INT                 i; 
    FMT_OBJ_ENTRY_CXX   fmt;
 
    list.clear();

    for (i = 0; i < (int)num_formats; i++) 
        { 
        fmt.read (strm, sts);
        if (!sts.ok()) 
            return;         
        list.append (fmt); 
        } 
 
} 
  
/*-h-   VOID STMT_OBJ_ENTRY::read (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to read from 
 *      STS         &sts        - returned status 
 * 
 *      Reads in the stmt record 
 */ 
 
VOID STMT_OBJ_ENTRY::read (STRM &strm, STS &sts) 
{ 
    LWORD    typ; 
    WORD     len;

  //read in the length of the record
    strm.read (len, sts, YES);
    if (!sts.ok()) return;
 
    strm.read (typ, sts, YES); 
    if (!sts.ok()) 
        return; 
    stmt_type = (PAT_STYPE) typ; 
 
    strm.read (flags, sts, YES); 
    if (!sts.ok()) 
        return; 
 
    strm.read (src_len, sts, YES); 
    if (!sts.ok()) 
        return; 
 
    if (flags & DO_DECLS) 
        { 
      //read in the declaration and use lists
        active_decl = read_lword_list (strm, sts); 
        if (!sts.ok()) 
            return; 
        decl = read_lword_list (strm, sts); 
        if (!sts.ok()) 
            return; 
        use = read_lword_list (strm, sts); 
        if (!sts.ok()) 
            return; 
 
      //read in the use set
        WORD    use_len; 
        strm.read (use_len, sts, YES); 
        if (!sts.ok())
            return; 
        if (use_len) 
            {
            use_set = new WORD [use_len + 1]; 
            use_set[0] = (WORD) use_len; 
            strm.read (use_set + 1, use_len * sizeof (WORD), sts, YES); 
            if (!sts.ok()) 
                return;
            }
        } 
 
    if (flags & DO_LABEL) 
        { 
        strm.read (lbl_index, sts, YES); 
        if (!sts.ok()) 
            return; 
        strm.read (&lab_type, sizeof (lab_type), sts, YES);
        if (!sts.ok()) 
            return; 
        } 
    else 
        {
        lbl_index = 0; 
        lab_type = NO_LTYPE;
        }
} 
 
/*-h-   VOID STMT_OBJ_ENTRY::read (STRM &strm, BYTE *buff, INT size, STS &sts) 
 * 
 *      STRM        &strm       - strm to read from 
 *      BYTE        *buff       - buffer to use for temporary storage
 *      INT         size        - size of buffer (bytes)
 *      STS         &sts        - returned status 
 * 
 *      Reads in the stmt record 
 */ 
 
VOID STMT_OBJ_ENTRY::read (STRM &strm, BYTE *buff, INT , STS &sts) 
{ 
    INT     offset = 0;

#   define GET_VAL(p, typ) *((typ *)p); p += sizeof (typ)

    WORD    len;
    BYTE    *bp = buff;

  //read the length
    strm.read (len, sts, YES);
    if (!sts.ok()) return;

  //read the entire record
    strm.read (buff, len, sts, YES);
    if (!sts.ok()) return; 

    stmt_type = GET_VAL (bp, PAT_STYPE);
    flags = GET_VAL (bp, WORD);
    src_len = GET_VAL (bp, WORD);

    if (flags & DO_DECLS) 
        { 
      //read in the active declaration list
        if (*(LWORD *)bp)
            {
            active_decl = (LWORD *) bp;
            bp += *active_decl * sizeof (LWORD) + sizeof (LWORD);
            }
        else
            {
            bp += sizeof (LWORD);
            active_decl = (LWORD *)NULL;
            }

      //read in the decl list
        if (*(LWORD *)bp)
            {
            decl = (LWORD *) bp;
            bp += *decl * sizeof (LWORD) + sizeof (LWORD);
            }
        else
            {
            bp += sizeof (LWORD);
            decl = (LWORD *)NULL;
            }

      //read in the use list
        if (*(LWORD *)bp)
            {
            use = (LWORD *) bp;
            bp += *use * sizeof (LWORD) + sizeof (LWORD);
            }
        else
            {
            bp += sizeof (LWORD);
            use = (LWORD *)NULL;
            }

      //read in the use set
        if (*(WORD *)bp)
            {
            use_set = (WORD *) bp;
            bp += *use_set * sizeof (WORD) + sizeof (WORD);
            }
        else
            {
            use_set = (WORD *)NULL;
            bp += sizeof (WORD);
            }
        } 
 
    if (flags & DO_LABEL) 
        { 
        lbl_index = GET_VAL (bp, WORD);
        /*lab_type = GET_VAL (bp, LAB_TYPE);    removed for Sun Alignment problem */
        lab_type = (LAB_TYPE)(alignGetLong ((VOID *)bp));
        bp += sizeof(LAB_TYPE);
        } 
    else 
        {
        lbl_index = 0; 
        lab_type = NO_LTYPE;
        }
} 
 
/*-h-   VOID STMT_OBJ_ENTRY::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps out the contents of the stmt entry 
 */ 
 
VOID STMT_OBJ_ENTRY::dump (STRM &strm) 
{ 
    INT     i; 

    strm.printf ("statement type            = %s\n", pat_stype_txt (stmt_type)); 
    strm.printf ("statement entry flags     = %04X\n", flags); 
    strm.printf ("source len                = %d\n", src_len); 
    strm.printf ("active decls              = %s\n", fmt_lword_list (active_decl));
    strm.printf ("decls                     = %s\n", fmt_lword_list (decl)); 
    strm.printf ("used decls                = %s\n", fmt_lword_list (use)); 
    strm.printf ("use set                   = "); 
    if (!use_set) 
        strm.printf ("[]\n"); 
    else 
        { 
        strm.printf ("["); 
        for (i = 1; i <= use_set[0]; i++)
            strm.printf ("%04X ", use_set[i]); 
        strm.printf ("]\n"); 
        } 
    strm.printf ("label index               = %d\n", lbl_index);
    strm.printf ("Label type                = %d\n", lab_type);
} 
 
/*-h-   TEXT *fmt_lword_list (LWORD *list) 
 * 
 *      LWORD       *list       - lword list with length in first element 
 * 
 *      returns a textual description of the list.  The list must fit in a 
 *      1024 character buffer 
 */ 
 
TEXT *fmt_lword_list (LWORD *list) 
{ 
    PRIVATE TEXT    buff[1024]; 
    LWORD           len;
    INT             i; 

    if (!list) 
        return (const_cast<char*>("<>")); 

    len = list[0];
    strcpy (buff, "<: ");
    for (i = 1; i <= (int)len; i++) 
        { 
        sprintf (buff + strlen(buff), "%d", (int)list[i]); 
        if (i < (int)len) 
            strcat (buff, ", "); 
        } 
    strcat (buff, " :>"); 
 
    return (buff);
} 

/*-h-   LWORD *read_lword_list (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to read from 
 *      STS         &sts        - returned status 
 * 
 *      reads an lword list (lword length (in lwords) followed by length 
 *      entries); allocates space for it and returns a pointer to it 
 */ 
 
LWORD *read_lword_list (STRM &strm, STS &sts) 
{ 
    LWORD   len; 
    LWORD   *arr;
 
    strm.read (len, sts, YES); 
    if (!sts.ok()) 
        return (NULL); 
    if (len == 0) 
        return (NULL);
 
    arr = new LWORD[len+1];     
    arr[0] = len; 
    strm.read (arr+1, len * sizeof (LWORD), sts, YES); 
    return (arr); 
}
