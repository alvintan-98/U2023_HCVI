/* 
 *  obj_sym_tbl.cxx  --  creation of symbol tables records in pattern object file
 * 
 *  For structures and formats used in pattern module object files 
 *  see include/object_file.hxx
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  02-04-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  01-27-94    judd    Needed {...} around case statements with initializers
 *                      in them (for HP compiler).
 *  07-20-93    Ken     Added ssd capability
 *  06-08-93    JHP     deleted PAT_STMT::write_obj_stmt (moved to pat_stmt.cxx)
 *  12-1-92     alb     Changed tests on pat_no == 1 to is_module()
 *  03-08-92    JHP     Made changes to support incremental loading and reading 
 *                      object files
 *  01-24-92    Ken     Added spg psym type
 *  19-Sep-91   EYM     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/ltx2_error.h"
                            
#include "include/list.hxx" 
#include "include/pmod_buff.hxx" 
#include "include/psym.hxx"  
#include "include/psym_dsp.hxx"  
#include "include/cpm_vector.hxx"  
#include "include/dpm_vector.hxx"  
#include "include/fmt_tbl.hxx"  
#include "include/object_file.hxx" 

#define CHECK_STS   if(!sts.ok()) return
IMPORT (pat_buff)   BOOL    debug_write_timing;

/*-h- VOID PAT_BUFF::write_pat_text(F_STRM &obj, STS &sts)
 *
 *   F_STRM &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes pattern statements record into the object file
 *   See object_file.hxx for the records' format
 *   
 */
VOID PAT_BUFF::write_pat_text(F_STRM &obj, STS &sts)
    {
    LWORD          start_offset, end_offset;   //object file positions
    REC_HEADER     rec_header;
    PAT_STMT       *s;
    PAT_STATE      pstate; 
    TEXT_HEADER    txt_hdr;

    new_pat_state (pstate);

    txt_hdr.pat_num = pat_no();
    txt_hdr.num_stmts = pm_header.num_pat_stmt;
    txt_hdr.c_d_size  = PAT_INFO::cpm_data_size();
    txt_hdr.d_d_size  = PAT_INFO::dpm_data_size();

    start_offset  = obj.offset(sts);         //remember the beginning of the record
    CHECK_STS;
    rec_header.rec_type = (is_module()) ? MOD_TEXT_TYPE_REC : PAT_TEXT_TYPE_REC;
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts); //write record header just skip over in obj file
    CHECK_STS;              
    obj.write_data(&txt_hdr, sizeof(TEXT_HEADER), sts);   //text header
    CHECK_STS;

    for(s = slist.iterate(); s; s = slist.next())
        {
        s->write_obj_stmt(obj, sts);
        CHECK_STS;
        }

    //calculate the real length of the record
    end_offset = obj.offset(sts);            
    CHECK_STS;
    rec_header.length = end_offset - start_offset - sizeof(REC_HEADER);
    obj.seek(start_offset, sts);    //rewrite record header 
    CHECK_STS;
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts); //write record header just skip over in obj file
    CHECK_STS;
    obj.seek(end_offset, sts);      //go to the last byte in the file
    CHECK_STS;

    restore_pat_state (pstate);
    return;               
    }                                            


/*-h- VOID PMOD_BUFF::write_obj_text( STS &sts)
 *
 *   STS    &sts             - returned status
 *   
 *   Calls routines to write into an object file
 *   pattern statements records
 */
VOID PMOD_BUFF::write_obj_text( STS &sts)
    {      
    PAT_BUFF   *pattern;
    PAT_STATE   pstate; 
    new_pat_state (pstate);

    //write module statements information
    write_pat_text(obj, sts);
    CHECK_STS;

    //write pattern statements information
    for (pattern = patterns.iterate(); pattern; pattern = patterns.next())
        {
        pattern->write_pat_text(obj,sts);
        CHECK_STS;
        }
    restore_pat_state (pstate);
    return;
    }

                                                   
/*-h- VOID  PAT_BUFF::count_symbols()
 * 
 * Assigns unique numbers to pattern's declared symbols and formats
*/
VOID  PAT_BUFF::count_symbols()
    {
    PSYM           *sym;    
    FMT_DECL       *fmt;    
    LCOUNT         num = 0;

    for( sym  = sym_table.iterate(); sym; sym = sym_table.next())
        {
        num++;
        sym->set_num(num);
        }
        
    for (INT i = 128; --i >= 0; ) 
        {
        if ((fmt  = fmt_table[i]))
            {
            num++;
            fmt->set_num(num);
            }
        }
    return;
    }
        
/*-h- VOID PAT_INFO::active_list(LCOUNT_LIST & list, PAT_STMT *stmt)
 *
 * LCOUNT_LIST & list  - list to fill out
 * PAT_STMT *stmt - statement of active declarations
 * 
 * Returns the list with numbers of declarations
 * active for the stmt.
 */
VOID PAT_INFO::active_list(LCOUNT_LIST & list, PAT_STMT *stmt)
    {
    PSYM           *sym;    
    FMT_DECL       *fmt;    

    for( sym  = sym_table.iterate(); sym; sym = sym_table.next())
        {
        if(sym->active(stmt))
            list.append(sym->decl_number());
        }
        
    for (INT i = 128; --i >= 0; ) 
        {
        if ((fmt  = fmt_table[i]))
            {
            if(fmt->active(stmt))
                list.append(fmt->decl_number());
            }
        }
    return;
    }

/*-h- VOID PMOD_BUFF::write_sym_tables( STS &sts)
 *
 *   STS    &sts             - returned status
 *   
 *   Calls routines to write into object file the symbol and format tables
 *   for a module and patterns in the module .
 */
VOID PMOD_BUFF::write_sym_tables( STS &sts)
    {      
    PAT_BUFF    *pattern;
    PAT_STATE   pstate;     

    new_pat_state (pstate);

    //write module symbol and format tables    
    write_sym_tbl(obj, sts);
    CHECK_STS;
    write_fmt_tbl(obj, sts);
    CHECK_STS;

    //write patterns symbol and format tables
    for (pattern = patterns.iterate(); pattern; pattern = patterns.next())
        {
        pattern->write_sym_tbl(obj,sts);
        CHECK_STS;
        pattern->write_fmt_tbl(obj,sts);
        CHECK_STS;
        }

    restore_pat_state (pstate);
    return;
    }

/*-h- VOID PAT_BUFF::write_sym_tbl(F_STRM &obj, STS &sts)
 *
 *   F_STRM &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into an object file a symbol table for a module or pattern.
 */
VOID PAT_BUFF::write_sym_tbl(F_STRM &obj, STS &sts)
    {
    LCOUNT         num_symbols = 0;
    LCOUNT         pat_number;
    LWORD          start_offset, end_offset;   //object file positions
    REC_HEADER     rec_header;
    SYM_OBJ_ENTRY  *sym_obj_entry;
    PSYM           *sym;      
    PAT_STATE   pstate; 
    WORD            s_type;

    new_pat_state (pstate);
             
    pat_number = pat_no();

    start_offset  = obj.offset(sts);         //remember the beginning of the record
    CHECK_STS;
    rec_header.rec_type = (is_module()) ? MOD_SYM_TYPE_REC : PAT_SYM_TYPE_REC;
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts); //write record header just skip over in obj file
    CHECK_STS;
    obj.write_data(&pat_number, sizeof(LCOUNT), sts);  //write pattern number just skip over in obj file
    CHECK_STS;
    obj.write_data(&num_symbols, sizeof(LCOUNT), sts);  //write number of symbols just skip over in obj file
    CHECK_STS;

    //write symbol entries
    sym_obj_entry = new SYM_OBJ_ENTRY;
    for( sym  = sym_table.iterate(); sym; sym = sym_table.next())
        {
        sym_obj_entry->flags = 0; 

        if (sym->defined()) 
            {
          //set the type specific index number 
            s_type = (sym->val->psym_type()); 
            switch (sym->val->psym_type()) 
                { 
                case DSP_PTYPE: 
                    { 
                    PSYM_DSP    *dsp = (PSYM_DSP *) sym->val;
                    if (dsp->ucode_typ() == VMS8_UCODE_TYP) 
                        {
                        sym_obj_entry->index = dsp->meas_blk_no(); 
                        if (sym_obj_entry->index) 
                            sym_obj_entry->flags |= VMS8_MBLK; 
                        } 
                    else // must be vms20 
                        { 
                        sym_obj_entry->index = dsp->input_blk_no(); 
                        if (sym_obj_entry->index) 
                            sym_obj_entry->flags |= VMS20_IBLK; 
                        } 
                    break;
                    } 
     
#ifdef SPG_IMPLEMENTED
                case SPG_PTYPE: 
                    {
                    PSYM_SPG_BLK    *spg = (PSYM_SPG_BLK *)sym->val; 
     
                    sym_obj_entry->index = spg->index(); 
                    if (spg->label_type() == SPGS_LTYPE) 
                        sym_obj_entry->flags |= SPGS_LABEL; 
                    else 
                        sym_obj_entry->flags |= SPGR_LABEL;
                    break;                
                    }
#endif

                case SSD_PTYPE: 
                    {
                    PSYM_SSD_BLK    *ssd = (PSYM_SSD_BLK *)sym->val; 
     
                    sym_obj_entry->index = ssd->index(); 
                    if (ssd->label_type() == SSD_LTYPE) 
                        sym_obj_entry->flags |= SSD_LABEL; 
                    break;                
                    }
     
                default: 
                    sym_obj_entry->index = 0; 
                    break; 
                } 
            } 

        sym_obj_entry->sym_num = sym->decl_number();

        sym_obj_entry->use_count = sym->use_count();
        sym_obj_entry->use_bit = sym->u_bit();
        sym_obj_entry->name_len = strlen(sym->name()) + 1;
        if(sym->val)                                           //symbol was declared
            sym_obj_entry->sym_type = sym->val->psym_type();
        else
            sym_obj_entry->sym_type = 0;

        obj.write_data(sym_obj_entry, sizeof(SYM_OBJ_ENTRY), sts);        
        CHECK_STS;
        obj.write_data(sym->name(), sym_obj_entry->name_len, sts);
        CHECK_STS;
        
        num_symbols++;
        }
                                  
    //calculate the real length of the record
    end_offset = obj.offset(sts);            
    CHECK_STS;
    rec_header.length = end_offset - start_offset - sizeof(REC_HEADER);
    obj.seek(start_offset, sts);    //rewrite record header and number of symbols
    CHECK_STS;
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts); //write record header 
    CHECK_STS;
    obj.write_data(&pat_number, sizeof(LCOUNT), sts);  //write pattern number
    CHECK_STS;
    obj.write_data(&num_symbols, sizeof(LCOUNT), sts);  //write number of symbols
    CHECK_STS;
    
    obj.seek(end_offset, sts);      //go to the last byte in the file
    CHECK_STS;

    restore_pat_state (pstate);
    delete(sym_obj_entry);
    return;
    }

/*-h- VOID PAT_BUFF::write_fmt_tbl(F_STRM &obj, STS &sts)
 *
 *   F_STRM &obj             - object file to write into
 *   STS    &sts             - returned status
 *   
 *   Writes into an object file a format table for a module or pattern.
 */
VOID PAT_BUFF::write_fmt_tbl(F_STRM &obj, STS &sts)
    {
    LWORD          num_formats = 0;
    LWORD          start_offset, end_offset;   //object file positions
    REC_HEADER     rec_header;
    FMT_DECL       *fmt;    
    PAT_STATE   pstate; 

    new_pat_state (pstate);

    start_offset  = obj.offset(sts);         //remember the beginning of the record
    CHECK_STS;
    rec_header.rec_type = (is_module()) ? MOD_FMT_TYPE_REC : PAT_FMT_TYPE_REC;
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts); //write record header just skip over in obj file
    CHECK_STS;
    obj.write_data(&num_formats, sizeof(LWORD), sts);  //write number of formats just skip over in obj file
    CHECK_STS;

    //write format entries
    SYM_OBJ_ENTRY *sym_obj_entry = new SYM_OBJ_ENTRY;                     
    FMT_OBJ_ENTRY *fmt_obj_entry = new FMT_OBJ_ENTRY;
    for (INT i = 128; --i >= 0; ) 
        {
        if ((fmt  = fmt_table[i]))
            {
            sym_obj_entry->sym_num = fmt->decl_number();
            sym_obj_entry->flags = fmt->flags;
            sym_obj_entry->sym_type = 0;
            sym_obj_entry->use_count = fmt->use_count();
            sym_obj_entry->use_bit = fmt->u_bit();
            sym_obj_entry->name_len = strlen(fmt->name()) + 1;
            obj.write_data(sym_obj_entry, sizeof(SYM_OBJ_ENTRY), sts);        
            CHECK_STS;
    
            strcpy((TEXT *)(&fmt_obj_entry->name), fmt->name());      //fmt has only two characters in its name
            fmt_obj_entry->fmt_a = fmt->fmt_val.fmt_a;
            fmt_obj_entry->fmt_b = fmt->fmt_val.fmt_b;
            fmt_obj_entry->fmt_flags = fmt->fmt_val.flags;
            obj.write_data(fmt_obj_entry, sizeof(FMT_OBJ_ENTRY), sts);        
            CHECK_STS;
            
            num_formats++;
            }
        }
                                  
    //calculate the real length of the record
    end_offset = obj.offset(sts);            
    CHECK_STS;
    rec_header.length = end_offset - start_offset - sizeof(REC_HEADER);
    obj.seek(start_offset, sts);    //rewrite record header and number of symbols
    CHECK_STS;
    obj.write_data(&rec_header, sizeof(REC_HEADER), sts); //rewrite record header
    CHECK_STS;
    obj.write_data(&num_formats, sizeof(LWORD), sts);  //rewrite number of formats
    CHECK_STS;
    
    obj.seek(end_offset, sts);      //go to the last byte in the file
    CHECK_STS;

    restore_pat_state (pstate);
    delete(sym_obj_entry);
    return;

    }

/*-h- VOID  dump_sym_tbls(LCOUNT num_patterns, F_STRM &obj,  STRM & strm, STS &sts) 
 *   
 *  LCOUNT  num_patterns  - number patterns in module
 *  F_STRM &obj           - object file to read from 
 *  STRM   &strm          - stream to dump to 
 *  STS    &sts           - returned status
 *  
 *  Dumps symbol and format tables information from a module object file.
 *  See object_file.hxx for Symbol Tables record format.
 */
VOID  dump_sym_tbls(LCOUNT num_patterns, F_STRM &obj, STRM & strm, STS &sts) 
    {
    LWORD *pat_sym, *pat_fmt;
    COUNT i;

    strm.printf("SYMBOL & FORMAT INFORMATION\n");
    strm.printf("===============\n\n");
    for(i = 0; i < num_patterns + 1; i++)   //add one pattern for module
        {
        pat_sym = (LWORD *)check_record_header(obj, (i ? PAT_SYM_TYPE_REC : MOD_SYM_TYPE_REC), sts); CHECK_STS;
        pat_fmt = (LWORD *)check_record_header(obj, (i ? PAT_FMT_TYPE_REC : MOD_FMT_TYPE_REC), sts); CHECK_STS;
        
        strm.printf("(Pattern %d)\n", *pat_sym);
        pat_sym++;                            
        strm.printf("\nSYMBOLS\n");
        strm.printf("-------\n");
        dump_sym_tbl(pat_sym, strm, sts);
        CHECK_STS;
        strm.printf("\nFORMATS\n");
        strm.printf("-------\n");
        dump_fmt_tbl(pat_fmt, strm, sts);
        CHECK_STS;

        delete(pat_sym);
        delete(pat_fmt);
        }

    return;
    }

/*-h- VOID dump_sym_tbl(LWORD *pat_sym, STRM & strm, STS &sts)
 *
 *  LWORD    *pat_sym - pattern symbol information to dump
 *  STRM     &strm    - stream to dump to 
 *  STS      &sts     - returned status
 *  
 *  Dumps the pattern symbol information from an object file.
 *  See object_file.hxx for Symbol Table record format.
 */
VOID dump_sym_tbl(LWORD *pat_sym, STRM & strm, STS &sts)
    {
    LWORD i;
    TEXT  *sym_name = NULL;
    TEXT  *type = NULL;
                     
    LWORD num_sym = *pat_sym;
    SYM_OBJ_ENTRY *sym_entry = (SYM_OBJ_ENTRY *)(pat_sym + 1);
          
    for(i = 0; i < num_sym; i++)
        {
        sym_entry = (SYM_OBJ_ENTRY*)( ((TEXT *)dump_sym_entry(sym_entry, YES, strm, sts)) + sym_entry->name_len);  //now points to the next symbol in the record
        CHECK_STS;
        }
    return;    
    }               

/*-h- VOID dump_fmt_tbl(LWORD *pat_fmt, STRM & strm, STS &sts)
 *
 *  LWORD    *pat_fmt - pattern format information to dump
 *  STRM     &strm    - stream to dump to 
 *  STS      &sts     - returned status
 *  
 *  Dumps the pattern format information from an object file.
 *  See object_file.hxx for Format Table record format.
 */
VOID dump_fmt_tbl(LWORD *pat_fmt, STRM & strm, STS &sts)
    {
    LWORD            i;
    TEXT            *sym_name = NULL;
    TEXT            *type = NULL;
    LWORD num_fmt = *pat_fmt;
    SYM_OBJ_ENTRY   *sym_entry = (SYM_OBJ_ENTRY *)(pat_fmt + 1);
    FMT_OBJ_ENTRY   *fmt_entry = NULL;

    for(i = 0; i < num_fmt; i++)
        {
        dump_sym_entry(sym_entry, NO, strm, sts);
        CHECK_STS;
        fmt_entry = (FMT_OBJ_ENTRY *)(sym_entry + 1);                               
        dump_fmt_entry(fmt_entry, strm);
        sym_entry = (SYM_OBJ_ENTRY*)(fmt_entry + 1);
        }
    return;    
    }               

/*-h- VOID dump_fmt_entry(FMT_OBJ_ENTRY *fmt_entry, STRM &strm)
 *
 *  SYM_OBJ_ENTRY *sym_entry - format entry in an object file record
 *  STRM          &strm      - stream to dump to 
 *  
 *  Dumps the pattern format hardware information from an object file.
 *  See object_file.hxx for Format Table record format.
 */
VOID dump_fmt_entry(FMT_OBJ_ENTRY *fmt_entry, STRM &strm)
    {
    strm.printf("Hardware data  : ");
    strm.printf("A[%04X] B[04X] FLAGS[04X]\n\n", fmt_entry->fmt_a, fmt_entry->fmt_b, fmt_entry->fmt_flags);

    return;
    }


/*-h- VOID *dump_sym_entry(SYM_OBJ_ENTRY *sym_entry, BOOL sym_fmt, STRM &strm, STS &sts)
 *
 *  SYM_OBJ_ENTRY *sym_entry - symbol entry in an object file record
 *  BOOL          sym_fmt    - YES if entry of symbol table, NO if format table
 *  STRM          &strm      - stream to dump to 
 *  STS           &sts       - returned status
 *  
 *  Dumps information about the pattern symbol from an object file.
 *  See object_file.hxx for Symbol Table record format.
 */
VOID *dump_sym_entry(SYM_OBJ_ENTRY *sym_entry, BOOL sym_fmt, STRM &strm, STS &sts)
    {
    const char *type;
    TEXT *sym_name = (TEXT *)(sym_entry + 1);      //skip over SYM_OBJ_ENTRY structure in the record
    
    switch(sym_entry->sym_type)
        {
        case CONST_PTYPE:
            type = "CONST";
            break;
        case LABEL_PTYPE:           
            type = "LABEL";
            break;
        case DSP_PTYPE:             
            type = "DSP";
            break;
        case PAT_PTYPE:
            type = "PATTERN";
            break;
#ifdef SPG_IMPLEMENTED
        case SPG_PTYPE:
            type = "SPG";
            break;
#endif
        case SSD_PTYPE:
            type = "SSD";
            break;
        case 0:              
            if(sym_fmt)
                type = "Symbol not declared";
            else
                type = "Format symbol";
            break;
        default :
            {
            sts.error(BAD_TYPE, "Wrong symbol type in dump_sym_tbl");
            return(0);
            }
        }     //end switch
    
    strm.printf("\nSymbol %3d: %s\n", sym_entry->sym_num, sym_name);
    strm.printf("Type      : %s\n", type);
    strm.printf("Use count : %d\n", sym_entry->use_count);
    strm.printf("Use bit   : %d\n", sym_entry->use_bit);
    strm.printf("Flags     : %o\n", sym_entry->flags);

    return( (VOID *)(sym_entry + 1));
    }


/*-h- VOID dump_pat_stmts(TEXT_HEAER *txt_hdr, STRM &strm)
 *
 *  TEXT_HEAER *txt_hdr   - pattern text information record read into memory 
 *                          from an object file
 *  STRM       &strm      - stream to dump to 
 *  
 *  Dumps patterns statements information from a module object file.
 *  See object_file.hxx for Module Text zone format.
 */
VOID dump_pat_stmts(TEXT_HEADER *txt_hdr, STRM &strm)
    {
//    COUNT     i;        
    STMT_OBJ_ENTRY *stmt_obj_entry = NULL;

    strm.printf("Pattern %d\n", txt_hdr->pat_num);
    strm.printf("\n Number statements : %d\n", txt_hdr->num_stmts);
    strm.printf("\n CPM data size : %d\n", txt_hdr->c_d_size);
    strm.printf("\n DPM data size : %d\n", txt_hdr->d_d_size);
    stmt_obj_entry = (STMT_OBJ_ENTRY *)(txt_hdr + 1); //the first stmt entry
    
#ifdef MATSKIN
    for(i = 0; i < txt_hdr->num_stmts; i++)           //dump stmts information
        stmt_obj_entry = dump_stmt_info(stmt_obj_entry, strm);
#endif 

    return;
    }

/*-h- STMT_OBJ_ENTRY *dump_stmt_info(STMT_OBJ_ENTRY *stmt_obj_entry, STRM &strm)
 *
 *  STMT_OBJ_ENTRY *stmt_obj_entry - statement information to dump
 *  STRM           &strm           - stream to dump to 
 *  
 *  Dumps pattern statement information read from an object file.
 *  Returns the pointer to the next statements' information block in memory
 *  See object_file.hxx for Module Text zone format.
 */
#ifdef MATSKIN
STMT_OBJ_ENTRY *dump_stmt_info(STMT_OBJ_ENTRY *stmt_obj_entry, STRM &strm)
    {
    WORD  *set;
    LWORD *a_list, *d_list, *u_list, d_num, u_num, i;
    INT   *u_set, u_set_num;

    strm.printf("\nSTMT TYPE  : %d   FLAGS : %o SRC LENGTH : %d\n", stmt_obj_entry->stmt_type, stmt_obj_entry->flags, stmt_obj_entry->src_len);
    if(stmt_obj_entry->flags & DO_DECLS)
        {
        a_list = (LWORD *)(stmt_obj_entry + 1);
        d_num = *a_list;
        strm.printf("Active symbols  : ");
        for(i = 0; i < d_num; i++)
            {
            if(i)
                strm.printf(",");
            strm.printf("%d", *(a_list + i + 1));
            }
        strm.printf("\n");       
        d_list = a_list + d_num + 1;
        d_num = *d_list;
        strm.printf("Symbols declared : ");
        for(i = 0; i < d_num; i++)
            {
            if(i)
                strm.printf(",");
            strm.printf("%d", *(d_list + i + 1));
            }
        strm.printf("\n");
        u_list = d_list + d_num + 1;
        u_num = *u_list;
        strm.printf("Symbols used in list : ");
        for(i = 0; i < u_num; i++)
            {
            if(i)
                strm.printf(",");
            strm.printf("%d", *(u_list + i + 1));
            }
        strm.printf("\n");
        u_set = (INT *)(u_list + u_num + 1);
        u_set_num = *u_set;
        set = (WORD *)(u_set + 1);
        strm.printf("Symbols used in set : ");
        for(i = 0; i < u_set_num; i++)
            strm.printf("%X", *set++);
        strm.printf("\n");
        }  //end if DO_DECLS

    if(stmt_obj_entry->flags & DO_LABEL)
        strm.printf("LABEL INDEX : %d\n", *set++);
   
    return( next_stmt_obj_entry(stmt_obj_entry));
    }
#endif 

/*-h- VOID dump_mod_stmts(LCOUNT num_patterns, F_STRM &obj, STRM & strm, STS &sts) 
 *
 *  LCOUNT  num_patterns  - number patterns in module
 *  F_STRM &obj           - object file to read from 
 *  STRM   &strm          - stream to dump to 
 *  STS    &sts           - returned status  
 *  
 *  Dumps module statements information from a module object file.
 *  See object_file.hxx for Module Text zone format.
 */
VOID dump_mod_stmts(LCOUNT num_patterns,  F_STRM &obj, STRM & strm, STS &sts) 
    {
    TEXT_HEADER    *txt_hdr;
    COUNT           i;

    strm.printf("\n\nMODULE TEXT INFORMATION\n");
    strm.printf("=======================\n\n");
    for(i = 0; i < num_patterns + 1; i++)   //add one pattern for module
        {
        txt_hdr = (TEXT_HEADER *)check_record_header(obj, (i ? PAT_TEXT_TYPE_REC : MOD_TEXT_TYPE_REC), sts);
        CHECK_STS;
        
        dump_pat_stmts(txt_hdr, strm);
        delete(txt_hdr);
        }

    return;

    }
