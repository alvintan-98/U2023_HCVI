/* PAT_INFO.CXX        
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first 
 * 
 *  98-06-30    jhj     SPR 10800:
 *                        PAT_INFO::declare_label (TEXT*, LAB_TYPE, STS&):
 *                          Added check making sure label being declared is not
 *                          being used in the current pattern by a statement
 *                          that would cause the vector to be recompiled.
 *  96-07-11    bobg    SPR 8903 - In PAT_INFO::declare_label(), added
 *                         is_module() check.
 *  96-03-26    Ken     Modified SPR8408 change to allow exported labels
 *  96-03-13    Ken     Added a check for duplicate module symbol before
 *                         declaring label [SPR 8408]
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732  
 *  95-04-07    Ken     Fix alignment in cpm ucode data section.
 *  02-23-95    Ken     Fixed problem with ssd record > 64 pins [SPR 5608]
 *  08-22-94    Leo     added methods set_8iblk_new, set_8mblk_new,
 *                      set_20iblk_new which will be called from
 *                      PAT_VMS8_FCT::use to set the new_blk bits in the
 *                      BLK_USE for each block that changed.
 *  02-01-94    judd    Put in return statements in routines that required
 *                          a return value.  The HP compiler was complaining
 *                          that it could potentially fall off the end
 *                          of these routines without encountering a
 *                          return statement.
 *  11-23-93    Ken     SSD record pins versus master channels were not being
 *                          calculated and/or maintained correctly
 *  10-05-93    alb     PAT_INFO constructor: initialized ssd_rate_decl to NULL
 *  08-30-93    alb     PAT_INFO constructor: initialized 
 *                      pm_header.number_ssd_mstr to 0
 *  08-20-93    alb     commented out some traces in expanded symbol macros;
 *                      undefine_hdr: moved position of declaration of local 'i'
 *                      to conditionally compiled code so compiler doesn't warn
 *  07-29-93    JHP     Changed the way that the side effects of changing headers
 *                      are handled.  Problems resulted because in order to 
 *                      uncompile vectors correctly the current header information
 *                      is required (it is used to access data in the varying data
 *                      area of each vector).  However, when the vector is 
 *                      compiled (in recompile) the header must not be present (so
 *                      that the correct error is generated).  This problem is
 *                      'solved' by leaving all of the header information when a
 *                      header is uncompiled but also setting a flag so that 
 *                      recompiles fail with the same error.
 *  07-20-93    Ken     Added ssd capability
 *                      Moved process_pins from object_file create to hdr use
 *  07-10-93    jhp     changed calculation of the size of the data area given
 *                      x pins to (x + 15) >> 4.  This matches the calculation
 *                      in the driver.
 *  06-18-93    alb     define_hdr: commented out printf that puts out
 *                      CPM data section size message
 *  02-02-93    alb     Added expansion of symbol macros for debugging
 *  03-08-92    JHP     Changed define_hdr() to calculate the offset of the use 
 *                      set for dpm data 
 *                      Made add_expr_to_table an inline 
 *                      Added dump_blk_use()
 *  03-02-92    Ken     Added vms8 measure blocks
 *  01-24-92    Ken     Added support for spg output blocks
 *  11-22-91    Ken     Added add_expr_to_table method
 *  10-29-91    JHP     Added declare_pname() to enforce the restriction of 
 *                      one pattern name per pattern
 *  09-23-91    JHP     Added declare_dsp_lib() to enforce the restrictions on 
 *                      using dsp libraries
 *  09-11-91    Ken     Added input block usage methods.
 *  08-30-91    JHP     changed MOD_BUFF to PMOD_BUFF
 *  08-16-91    Ken     Fixed dpm variable data size calculation
 *  08-15-91    Ken    Added calculation of just the pin data size of a vector
 *                          for DPM vector variable data allocation
 *  07-16-91    JHP    Turned on debug in the heap (should be turned off at
 *                      some point)
 *  06-30-91    JHP    Added support for modules
 *  06-28-91    Ken    Got rid of index 0 in offset arrays
 *  06-27-91    Ken    Moved creation of IBLK_ENTRY & OBLK_ENTRY tables.
 *  06-13-91    Ken    Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-10-91    EYM    Removed get_format_tok(TBOOL spc_ok); there is
 *                      get_fmt_tok()  in pat_util.cxx
 *  06-11-91    Ken    Added init of global i/o block tables
 *  06-09-91    JHP    Added debug flag to constructor 
 *                     Added initialization of vms20, vms8, and spg microcode 
 *                      offset lists to -1 (so we can tell which ones are  
 *                      actually present in the header).  Identical code also 
 *                      added to undefine header 
 *                     Added header comments for declare_label(), get_format_tok(), 
 *                      lookup_dsp(), and declare_dsp() 
 *                     Changed lookup_dsp() and declare_dsp() to match the 
 *                      functionality provided by the other lookup and declare 
 *                      methods
 *  06-06-91    EYM    Set tmp->flags |= DECL_DEFINED in temp_sym().                      
 *  06-04-91    Ken    Added STS to define_hdr, creation of I/O blocks during
 *                          define_hdr, and declare_pin_ok method
 *  06-04-91    JHP    Removed import of pc_info (now in pat_info.hxx) 
 *                     Added globals used to track symbols during compile 
 *                      (pc_use_decl, pc_make_decl, pc_curs) 
 *                     Expanded constructor, Added grow_use_set() 
 *                     Commented and modified the lookup and declare methods  
 *                      for formats, pins, and symbols
 *  05-14-91    JHP    Added space for use_set as part of define_hdr()
 *                     Added grow_use_set()
 *  05-08-91    Ken    Fixed problem with declare_label (index = 0 is OK)
 *  05-02-91    EYM    Changed PAT_INFO::lookup_pin() to call PIN_TBL::lookup_pin()
 *  04-23-91    EYM    Put the use() part of define_hdr() into PAT_HDR::use();
 *  04-09-91    EYM    Implemented lookup_sym & declare_sym methods
 *  04-04-91    EYM    Added get_format_tok(TBOOL spc_ok);
 *  03-15-91    Ken    Created file to hold methods for pattern compiler objects
 * 
 *  Notes: 
 *  ~~~~~~ 
 * 
 *  05-15-91    JHP     the declare and lookup routines need to be updated to 
 *                      handle modules 
 */

 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>

#include "include/ltx_std.h"
#include "include/util.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_error.h"

#include "include/dp_pattern.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/cpm_vector.hxx"
#include "include/wcm.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_stmt.hxx"
#include "include/sts.hxx"
#include "include/io_blocks.hxx"
#include "include/psym_dsp.hxx"
#include "include/pmod_buff.hxx"
#include "include/io_blk_entry.hxx"
#include "include/indent_strm.hxx"
#include "include/cedsubs.h"

// uncomment following line to use expanded versions of symbol macros
//#define EXPANDED_PSYM_MACROS 

IMPORT (main)        BOOL            debug_sq;

EXPORT BOOL cmf_test = NO;
EXPORT BOOL read_obj = NO;

/* 
 * Globals that keep track of declarations made and used by a statement 
 */ 
 
DECLP_LIST  pc_use_decl;        // list of declarations used by current stmt
DECLP_LIST  pc_make_decl;       // list of declarations made be current stmt
PAT_STMT    *pc_curs;           // pointer to current pattern statement
PAT_INFO    *pc_info = NULL;    // pattern information for current pattern
 
/*-h-   CONSTRUCTOR PAT_INFO::PAT_INFO (mod_buff, debug) 
 * 
 *      PMOD_BUFF   *mod_buff   - module for this pattern
 *      BOOL        debug       - debug flag
 * 
 *      PAT_INFO creates a new pat_info structure.
 */ 

PAT_INFO::PAT_INFO (PMOD_BUFF *mod_buff, BOOL debug)  
{
    INT i;

    module = mod_buff;

  //create the heaps used for cpm and dpm varying data
    i_cpm_vd_heap = new S_HEAP; 
    i_dpm_vd_heap = new S_HEAP;
    if (debug) 
        { 
        i_cpm_vd_heap->debug_state (YES); 
        i_dpm_vd_heap->debug_state (YES); 
        i_heap.debug_state (YES);
        }

    c_data_size = 0; 
    d_data_size = 0; 

    pat_hdr = NULL;
    no_active_hdr = NO;
    pat_name = NULL;
    dsp_lib = NULL; 
 
    for (i = 0; i <= MAX_VMS20; i++) 
        offset_vms20[i] = -1; 
    for (i = 0; i <= MAX_VMS8; i++) 
        offset_vms8[i] = -1; 
    for (i = 0; i <= MAX_SPG; i++) 
        {
        offset_spgr[i] = -1; 
        offset_spgs[i] = -1;
        }
    pm_header.ssd_rate = 0;
    pm_header.number_ssd_mstr = 0; 
    ssd_rate_decl = NULL;

}
 
/*-h-   VOID PAT_INFO::undefine_hdr() 
 * 
 *      Returns the pattern header related information to its default state
 */ 
 
VOID PAT_INFO::undefine_hdr() 
{ 

  //all of the sizes are zero
    c_data_size = 0;
    d_data_size = 0;
 
    /*
     *  Intuitively, it would seem to be correct to reset all of the offset
     *  information when undefining the hdr.  This fails, because vectors
     *  will still exist that require the current hdr information.  We set
     *  The data sizes (above) to 0 so that new vectors will not allocate
     *  a varying data area.  Thus, once recompile is called for each of the
     *  vectors, these offsets will no longer be needed.
     */

#ifdef UNSET_OFFSETS_JHP 
    INT i;
    offset_use_cpm = -1;
    offset_use_dpm = -1;

  //no valid offset information for any of the microcode fields
    offset_data_a = -1;
    offset_data_b = -1;
    offset_ssd_drv = -1;
    offset_ssd_cmp = -1;
    offset_ssd_rec = -1;
    for (i = 0; i <= MAX_VMS20; i++) 
        offset_vms20[i] = -1; 
    for (i = 0; i <= MAX_VMS8; i++) 
        offset_vms8[i] = -1; 
    for (i = 0; i <= MAX_SPG; i++) 
        {
        offset_spgr[i] = -1; 
        offset_spgs[i] = -1;
        }
#endif
}

/*-h-   VOID PAT_INFO::define_hdr (PAT_HDR &p_hdr, STS &sts)
 *
 *      PAT_HDR     &p_hdr          - pattern header information 
 *      STS         &sts            - returned status 
 *
 *      Called by PAT_HDR.use to set the offsets in PAT_INFO
 */

VOID PAT_INFO::define_hdr(PAT_HDR &p_hdr, STS &)
    {
    UCODE_DATA      *cd;
    INT              ptr;                
    INT             mstr_cnt;
    UCODE_DATA_LL   *ucode = &(p_hdr.ucode);

    ptr = 0;
    
    c_data_size = (num_pins + 15) >> 4;
    mstr_cnt = (pm_header.number_ssd_mstr + 15) >> 4;

    offset_data_a = ptr;
    ptr += c_data_size;
    offset_data_b = ptr;
    ptr += c_data_size;

    offset_use_dpm = ptr;           // The rest is specific to the CPM

    offset_ssd_drv = ptr;
    ptr += pm_header.number_ssd_drv;        // ssd drive requires 1 word/pin
    offset_ssd_cmp = ptr;
    ptr += (pm_header.number_ssd_cmp * 2);   // ssd compare requires 2 words/pin
    offset_ssd_rec = ptr;
    ptr += mstr_cnt;                // ssd rec requires 1 bit/mstr chan


    for (cd = ucode->iterate(); cd; cd = ucode->next())
        {
        // Make sure from here on out, they are LWORD aligned, or even # of words
        if (ptr & 0x0001)
            ptr++;
        switch (cd->ucode)
            {
            case CPM_UCODE_TYP:
                break;
            
            case VMS8_UCODE_TYP:
                //Set up the data ptr
                offset_vms8[cd->dev_num] = ptr;
                ptr += ((sizeof(struct VMS8_UCODE) + 1) / sizeof (WORD));
                break;
    
            case VMS20_UCODE_TYP:
                //Set up the data ptr
                offset_vms20[cd->dev_num] = ptr;
                ptr += ((sizeof(struct VMS20_UCODE) + 1) / sizeof (WORD));
                break;
    
            case SPGS_UCODE_TYP:
                offset_spgs[cd->dev_num] = ptr;
                ptr += ((sizeof(struct SPGS_UCODE) + 1) / sizeof (WORD));
                break;
    
            case SPGR_UCODE_TYP:
                offset_spgr[cd->dev_num] = ptr;
                ptr += ((sizeof(struct SPGR_UCODE) + 1) / sizeof (WORD));
                break;

            case SSD_VECTOR_TYP:
                break;

            default:
                printf ("ILLEGAL ucode type found\n");
                break;
            } // end of switch
        }   

  //set up the location of the use set (should always be last item in varying data)
    offset_use_cpm = ptr; 
    ptr += use_set.byte_size() / sizeof (WORD);
    d_data_size = offset_use_dpm + (use_set.byte_size() / sizeof (WORD));
    c_data_size = ptr;

    //printf ("CPM data section size: %d words\n", ptr); 
    }
 
/*-h- VOID  PAT_INFO::process_pins(PAT_HDR &p_hdr)
 * 
 *      PAT_HDR     &p_hdr        - pattern header information 
 * 
 *  Fills in pins information of the PM_HEADER structure for this
 *  pattern.
*/
VOID  PAT_INFO::process_pins(PAT_HDR &p_hdr)
    {
    PIN_DATA        *pd;
    COUNT            i;
    COUNT            index;
    COUNT            n_pins = 0;
    COUNT            num_fmt_boards = 0;
    COUNT            board_num = 0;
    WORD_LIST        drv;
    WORD_LIST        cmp;
    WORD_LIST        rec;
    WORD             mstr_chan;
    LCOUNT           search;
    WORD             *ssd_ptr = (WORD *)&pm_header.ssd_pins[0];
    PIN_DATA_LL     *pins = &(p_hdr.pins);
    UCODE_DATA_LL   *ucode = &(p_hdr.ucode);

    num_cols = 0;
    num_pins = 0;

    pm_header.num_dual = 0;
    pm_header.data_pins[0] = num_pins;
    pm_header.wcm_pins[0] = num_pins;
    pm_header.formatter_boards[0] = 0;   //no pins

    pm_header.number_ssd_drv = 0;
    pm_header.number_ssd_cmp = 0;
    pm_header.number_ssd_rec = 0;
    pm_header.number_ssd_mstr = 0;

    // First loop compiles the list

    for (pd = pins->iterate(), index = 0; pd; pd = pins->next())
        {
        if (pd->ssd_drv_pin())
            {
            pm_header.number_ssd_drv++;
            drv.append(pd->pin_no);
            }
        else if (pd->ssd_cmp_pin())
            {
            pm_header.number_ssd_cmp++;
            cmp.append(pd->pin_no);
            }
        else if (pd->ssd_rec_pin())
            {
            pm_header.number_ssd_rec++;
            mstr_chan = ((pd->pin_no - 1) & 0xFFFC) + 1; // Mask off lower 2 bits, add 1
            search = rec.find_elem (mstr_chan);
            if (search == -1)
                {
                pm_header.number_ssd_mstr++;
                rec.append(mstr_chan);
                search = rec.find_elem (mstr_chan);
                }
            // Set the bit pattern based on the list index
            pd->ssd_rec_off = (WORD)(search >> 4);  // index % 16 
            pd->ssd_rec_bit = (WORD)(0x8000 >> (search & 0xF) ); // don't shift too far
            }
        else    // It's not an SSD pin
            {
            num_pins++;
            pm_header.data_pins[index + 1] = pd->pin_no;
            pm_header.wcm_pins[index + 1] = pd->pin_no;
            index++;

                 
            //add a board to array ,if is not there yet
            board_num = (pd->pin_no - 1) >> 2 ;  //divide by 4
            board_num = (board_num << 2) + 1;    // convert to master chan
            for(i = 0; i < pm_header.formatter_boards[0]; i++)
                {
                if(pm_header.formatter_boards[i + 1] == board_num) //board is in array
                    break;
                }
            if(i == pm_header.formatter_boards[0]) //board is not in array yet
                {
                pm_header.formatter_boards[0] = pm_header.formatter_boards[0] + 1;
                pm_header.formatter_boards[i + 1] = board_num;
                }   

            }
        if(pd->flags & DUAL_PIN) 
            pm_header.num_dual++;

        if (!(pd->flags & (REF_PIN | CONST_PIN)))
            num_cols += (pd->flags & DUAL_PIN) ? 2 : 1;
        }

    // Copy over the WORD lists of ssd pins

    *ssd_ptr = pm_header.number_ssd_drv;
    (WORD *)ssd_ptr++;

    if (pm_header.number_ssd_drv)
        drv.to_arr((VOID *)ssd_ptr);    // Copy the pin list
    ssd_ptr += pm_header.number_ssd_drv;

    *ssd_ptr = pm_header.number_ssd_cmp;
    (WORD *)ssd_ptr++;
    if (pm_header.number_ssd_cmp)
        cmp.to_arr((VOID *)ssd_ptr);    // Copy the pin list
    ssd_ptr += pm_header.number_ssd_cmp;

    *ssd_ptr = pm_header.number_ssd_mstr;
    (WORD *)ssd_ptr++;
    if (pm_header.number_ssd_mstr)
        rec.to_arr((VOID *)ssd_ptr);    // Copy the pin list
    ssd_ptr += pm_header.number_ssd_mstr;

    pm_header.data_pins[0] = num_pins;
    pm_header.wcm_pins[0] = num_pins;

    return;
    }

/*-h-   VOID PAT_INFO::grow_use_set (INT increase) 
 * 
 *      INT     increase        - increase in use size (in bytes) 
 * 
 *      grow_use_set changes all of the offset information to reflect the 
 *      new size of the use_info set.  Since the set is always the last item 
 *      in the varying data, this is an easy change to make 
 * 
 *      Note that this routine does not change any of the vectors to reflect 
 *      the new size, it only changes the offsets of data within the varying 
 *      data segment maintained by PAT_INFO
 */ 
 
VOID PAT_INFO::grow_use_set (INT increase) 
{ 
    c_data_size += increase / sizeof (WORD); 
    d_data_size += increase / sizeof (WORD); 
}

/*-h-   MACRO LOOKUP (name, val_typ, decl_typ, lookup_rtn, temp_lookup, import_lookup, err_fmt) 
 * 
 *      routine name    name        - name of routine to create.  All routines 
 *                                    are assummed to methods of PAT_INFO
 *      type name       val_typ     - type of the value to be looked up (TEXT 
 *                                    for formats, WORD for pins etc) 
 *      type name       decl_typ    - type of declaration (FMT_DECL for formats, 
 *                                    PIN_DECL for pins, etc) 
 *      decl table      table       - table that contains declarations of this 
 *                                    type.  The table must provide lookup() and 
 *                                    decl() methods that each accept on parameter 
 *                                    of type 'val_type' and return a pointer to 
 *                                    'decl_type'           
 *      method          temp_lookup - method that will perform a lookup in the 
 *                                    list of temporary declarations for this 
 *                                    statement.  Should return NULL if not 
 *                                    found or (decl_typ *) if found
 *      method          import_lookup 
 *                                  - method that will perform a lookup in the 
 *                                    table of imported declarations.  Should 
 *                                    return NULL if not found or (decl_typ *)  
 *                                    if found.
 *      TEXT            *err_fmt    - format string to use when there is an error
 *                                    in the declaration.  Should consist of the 
 *                                    type of the declaration (format, symbol etc) 
 *                                    followed by the printf conversion character
 *                                    (%c, %s etc) appropriate for val_typ, 
 *                                    followed by a %s for the actual error 
 *                                    message.   
 * 
 *      LOOKUP creates a routine named 'name' that accepts one parameter (named 
 *      val) of type 'val_typ'.  It returns a pointer to 'decl_typ'.
 * 
 *      The routine looks up val using 'lookup_rtn'.  It first looks in the local 
 *      table and then in the module level table.  If it does not exist it is  
 *      created in the local table.  It also adds the declaration corresponding  
 *      to val to the global list pc_use_decl which keeps track of all of the  
 *      declarations used by the current statement.  If the declaration was  
 *      found in the module table, the pattern tables version of the declaration  
 *      is placed in pc_use_decl list.  This allows statements to be kept track  
 *      of on a pattern by pattern basis.   
 * 
 *      A bad status is returned if the declaration is not defined. 
 *
 *      Note that the 'lookup_rtn' should ONLY be called when the statement is  
 *      going to use the specified declaration. 
 */ 
 
#define LOOKUP(name, val_typ, decl_typ, table, temp_lookup, import_lookup, err_fmt) \
\
decl_typ *PAT_INFO::name (val_typ val, STS &sts) \
{ \
    decl_typ    *temp;      /* declaration corresponding to val */ \
    decl_typ    *use_temp;  /* declaration that tracks statements in this pattern */ \
\
  /*lookup up the declaration in the temporary list */ \
    if ((temp = temp_lookup (val))) \
        return (temp); \
\
  /*lookup the declaration in the local table */ \
    use_temp = temp = table.lookup (val); \
\
  /*if not defined in the local table */ \
    if (!temp || !temp->defined()) \
        { \
      /*look in the module table*/ \
        temp = module->table.lookup (val); \
\
      /*if not in module table, look in import table*/ \
        if (!temp || !temp->defined()) \
            { \
            temp = module->import_lookup (val); \
            if ((temp && temp->defined())) \
                { \
                if (temp->multiple_imports()) \
                    sts.error (MULTIPLY_RESOLVED, err_fmt, val, \
                        "is resolved in multiple modules that are used by this one"); \
                temp = (decl_typ *)temp->import_decl(); \
                } \
            } \
\
      /*if in module but no entry in local, create local entry */ \
        if (temp && temp->defined() && !use_temp) \
            use_temp = table.decl (val); \
\
      /*else if not defined in module, use local entry */ \
        else if ((!temp || !temp->defined())) \
            temp = use_temp; \
        } \
\
  /*if name does not currently exist, create it */ \
    if (!temp) \
        use_temp = temp = table.decl (val); \
\
  /*append the pin to the global list of declarations used by this stmt */ \
    pc_use_decl.append_uniq (use_temp); \
\
  /*check for errors*/ \
    if (!temp->defined()) \
        sts.error (UNDEF_VAR, err_fmt, val, "is not defined"); \
\
    return (temp); \
}

/*-h-   PIN_DECL *PAT_INFO::lookup_pin (pin, sts) 
 * 
 *      WORD        pin         - pin to look up
 *      STS         &sts        - returned status
 * 
 *      pin version of lookup.  See complete explanation of lookup... above
 */ 
 
LOOKUP (lookup_pin, WORD, PIN_DECL, pin_table, lookup_pin_temp,  
        lookup_import_pin, "Pin '%d' %s")

/*-h-   PSYM *PAT_INFO::lookup_sym (name, sts) 
 * 
 *      TEXT        *name       - symbol name to lookup 
 *      STS         &sts        - returned status
 * 
 *      lookup_sym looks up name in the symbol table.  If it does not exist 
 *      it is created.  It also adds sym to the global list pc_use_decl which 
 *      keeps track of all of the declarations used by the current statement. 
 *      lookup_sym() should ONLY be called when the statement is going to use 
 *      the specified symbol. 
 * 
 *      For a more complete explanation of lookup see the LOOKUP macro above
 */

#ifndef EXPANDED_PSYM_MACROS

LOOKUP (lookup_sym, TEXT *, PSYM, sym_table, temp_syms.find,  
        lookup_import_sym, "Symbol '%s' %s")

#else 

PSYM *PAT_INFO::lookup_sym (TEXT * val, STS &sts) 
{ 
    PSYM    *temp;      /* declaration corresponding to val */ 
    PSYM    *use_temp;  /* declaration that tracks statements in this pattern */ 

  /*lookup up the declaration in the temporary list */ 
    if (temp = temp_syms.find (val)) 
        return (temp); 

  /*lookup the declaration in the local sym_table */ 
    use_temp = temp = sym_table.lookup (val); 

  /*if not defined in the local sym_table */ 
    if (!temp || !temp->defined()) 
        { 
      /*look in the module sym_table*/ 
        temp = module->sym_table.lookup (val); 

      /*if not in module sym_table, look in import sym_table*/ 
        if (!temp || !temp->defined())
            { 
            temp = module->lookup_import_sym (val); 
            if (temp && temp->defined()) 
                { 
                if (temp->multiple_imports()) 
                    sts.error (MULTIPLY_RESOLVED, "Symbol '%s' %s", val, 
                        "is resolved in multiple modules that are used by this one"); 
                temp = (PSYM *)temp->import_decl(); 
                } 
            } 

      /*if in module but no entry in local, create local entry */ 
        if (temp && temp->defined() && !use_temp) 
            {
            use_temp = sym_table.decl (val); 

  //          printf ("adding %0x %0s in lookup_sym\n", use_temp, val);
  //          printf ("found in module, adding to local\n");
  //          sym_table.dump ();
            }

      /*else if not defined in module, use local entry */ 
        else if (!temp || !temp->defined()) 
            temp = use_temp; 
        } 

  /*if name does not currently exist, create it */ 
    if (!temp) 
        {
        use_temp = temp = sym_table.decl (val); 
    //    printf ("adding %0x %0s in lookup_sym\n", use_temp, val);
    //    printf ("created new\n");
    //    sym_table.dump ();
        }

  /*append the pin to the global list of declarations used by this stmt */ 
    pc_use_decl.append_uniq (use_temp);

  /*check for errors*/ 
    if (!temp->defined()) 
        sts.error (UNDEF_VAR, "Symbol '%s' %s", val, "is not defined"); 

    return (temp); 
}


#endif // EXPANDED_PSYM_MACROS 

/*-h-   DSP_FUNC *PAT_INFO::lookup_dsp (name, sts) 
 * 
 *      TEXT        *name       - dsp function name to lookup 
 *      STS         &sts        - returned status
 * 
 *      lookup_dsp looks up name in the dsp table.  If it does not exist 
 *      it is created.  It also adds it to the global list pc_use_decl which 
 *      keeps track of all of the declarations used by the current statement. 
 *      lookup_dsp() should ONLY be called when the statement is going to use 
 *      the specified dsp function. 
 * 
 *      for a more complete explanation, see the LOOKUP macro above
 */

LOOKUP (lookup_dsp, TEXT *, DSP_FUNC, dsp_table, lookup_dsp_temp,  
        lookup_import_dsp, "DSP Function '%s' %s"); 

/*-h-   FMT_DECL *PAT_INFO::lookup_fmt (ch, sts) 
 * 
 *      TEXT        ch          - fmt to lookup 
 *      STS         &sts        - returned status
 * 
 *      lookup_fmt looks up ch in the format table.  If it does not exist 
 *      it is created.  It also adds it to the global list pc_use_decl which 
 *      keeps track of all of the declarations used by the current statement. 
 *      lookup_fmt() should ONLY be called when the statement is going to use 
 *      the specified format character. 
 * 
 *      For a more complete explanation, see the LOOKUP macro above
 */

LOOKUP (lookup_fmt, TEXT, FMT_DECL, fmt_table, lookup_fmt_temp,  
        lookup_import_fmt, "Format char '%c' %s") 

/*-h-   MACRO DECLARE (name, val_typ, decl_typ, table, err_fmt) 
 * 
 *      routine name    name        - name of routine to create.  All routines 
 *                                    are assummed to methods of PAT_INFO
 *      type name       val_typ     - type of the value to be declared (TEXT 
 *                                    for formats, WORD for pins etc) 
 *      type name       decl_typ    - type of declaration (FMT_DECL for formats, 
 *                                    PIN_DECL for pins, etc) 
 *      decl table      table       - table that contains declarations of this 
 *                                    type.  The table must provide lookup() and 
 *                                    decl() methods that each accept on parameter 
 *                                    of type 'val_type' and return a pointer to 
 *                                    'decl_type'           
 *      TEXT            *err_fmt    - format string to use if declaration has 
 *                                    already been defined 
 *
 *
 *      DECLARE creates a routine named 'name' that acdepts one parameter (named 
 *      val) of type 'val_typ' and returns a pointer to 'decl_typ'. 
 * 
 *      The routine looks up val in local (pattern) 'table'.  If it does not  
 *      exist, it is created.  The declaration is added to the global list 
 *      pc_make_decl which keeps track of all of the declarations made by the 
 *      current statement.  It uses the global pc_curs to allow the declaration  
 *      to keep track of the statement making the declaration.  
 * 
 *      A bad status will be returned if the declaration has already been made. 
 *      The DECL_DEFINED flag will be set if the declaration has not already 
 *      been made
 * 
 *      The declare routine should ONLY be called when declaring a symbol.  Calling 
 *      it at other times will result in incorrect incremental linkages 
 */

#define DECLARE(name, val_typ, decl_typ, table, err_fmt) \
\
decl_typ *PAT_INFO::name (val_typ val, STS &sts) \
{ \
    decl_typ    *temp; \
    PAT_INFO    *save_pat_info = pc_info; \
\
    pc_info = this; \
\
    temp = table.decl (val); \
\
    temp->define (pc_curs); \
\
    pc_info = save_pat_info; \
\
    if (temp->defined()) \
        sts.error (MULTIPLY_DEF, err_fmt, val); \
    else /* not yet defined */ \
        temp->defined (YES); \
\
    return (temp); \
}

/*-h-   FMT_DECL *PAT_INFO::declare_fmt (ch, sts) 
 * 
 *      TEXT        ch      - format character to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_fmt() looks up ch in the format table.  If it does not exist, 
 *      it is created.  It also adds the format to the global list pc_make_decl  
 *      which keeps track of all of the declarations made by the current  
 *      statement.  It uses the global pc_curs to allow the declaration to keep  
 *      track of the statement making the declaration.  
 * 
 *      For a more complete explanation, see the DECLARE macro above
 */

DECLARE (declare_fmt, TEXT, FMT_DECL, fmt_table, "Format char '%c' is already declared")

/*-h-   PSYM *PAT_INFO::declare_sym (name, sts) 
 * 
 *      TEXT        *name       - name of symbol to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_sym looks up name in the symbol table.  If it does not exist, 
 *      it is created.  It also adds sym to the global list pc_make_decl which  
 *      keeps track of all of the declarations made by the current statement.   
 *      It uses the global pc_curs to allow the declaration to keep track of the  
 *      statement making the declaration.  
 * 
 *      For a more complete explanation, see the DECLARE macro above
 */ 

#ifndef EXPANDED_PSYM_MACROS

DECLARE (declare_sym, TEXT *, PSYM, sym_table, "Symbol '%s' is already declared")
    
#else
 
PSYM *PAT_INFO::declare_sym (TEXT *val, STS &sts) 
{ 
    PSYM    *temp; 
    PAT_INFO    *save_pat_info = pc_info; 

    pc_info = this; 

    temp = sym_table.decl (val); 

//    printf ("adding %s %0x in declare_sym\n", val, temp);
//    sym_table.dump();

    temp->define (pc_curs); 

    pc_info = save_pat_info; 

    if (temp->defined()) 
        sts.error (MULTIPLY_DEF, "Symbol '%s' is already declared", val); 
    else /* not yet defined */ 
        temp->defined (YES); 

    return (temp); 
}


#endif // EXPANDED_PSYM_MACROS

/*-h-   PIN_DECL *PAT_INFO::declare_pin (WORD pin, sts) 
 * 
 *      WORD        pin         - pin to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_pin looks up pin in the pin table.  If it does not exist, 
 *      it is created.  It also adds the pin to the global list pc_make_decl  
 *      which keeps track of all of the declarations made by the current  
 *      statement.  It uses the global pc_curs to allow the declaration to keep  
 *      track of the statement making the declaration.  
 * 
 *      For a more complete explanation, see the DECLARE macro above
 */

DECLARE (declare_pin, WORD, PIN_DECL, pin_table, "Pin '%d' is already declared")

/*-h-   DSP_FUNC *PAT_INFO::declare_dsp (name, sts) 
 * 
 *      TEXT        *name       - name of dspb function to declare 
 *      STS         &sts        - returned status
 * 
 *      declare_dsp looks up name in the dsp table.  If it does not exist, 
 *      it is created.  It also adds the dsp to the global list pc_make_decl  
 *      which keeps track of all of the declarations made by the current  
 *      statement.  It uses the global pc_curs to allow the declaration to keep  
 *      track of the statement making the declaration.  
 * 
 *      For a more complete explanation, see the DECLARE macro above
 */

DECLARE (declare_dsp, TEXT *, DSP_FUNC, dsp_table, "DSP Function '%s' is already declared")


/*-h-   MACRO DECLARE_OK (name, val_typ, decl_typ, table)
 *
 *      routine name    name        - name of routine to create.  All routines 
 *                                    are assummed to methods of PAT_INFO
 *      type name       val_typ     - type of the value to be declared (TEXT 
 *                                    for formats, WORD for pins etc) 
 *      type name       decl_typ    - type of declaration (FMT_DECL for formats, 
 *                                    PIN_DECL for pins, etc) 
 *      decl table      table       - table that contains declarations of this 
 *                                    type.  The table must provide lookup() and 
 *                                    decl() methods that each accept on parameter 
 *                                    of type 'val_type' and return a pointer to 
 *                                    'decl_type'           
 *
 *      DECLARE_OK creates a routine named 'name' that accepts one parameter  
 *      (named val) of type 'val_typ' and returns a BOOL. 
 * 
 *      The routine checks to see if it would be legal to make a declaration of 
 *      val.  It returns YES if it is legal, NO if it is not.  This routine is  
 *      used when more than one declaration is made by a single statement. 
 *      A statement can make a declaration only if there are no errors on the 
 *      statement.  If one of the declarations is already declared, that is an 
 *      error.  Thus, unless all of the declarations can be made, none of them 
 *      can be made. 
 * 
 *      The declare_<typ>_ok() routine should only be called by a use() 
 *      method.  It does not add the declaration to the list of declarations made
 *      by the statement.  Thus, declare() should be called for the first 
 *      declaration that cannot be made (so that the statement will be recompiled
 *      when that declaration is undefined)
 */ 
 
#define DECLARE_OK(name, val_typ, decl_typ, table) \
\
BOOL PAT_INFO::name (val_typ val) \
{ \
    decl_typ        *temp; \
\
  /*lookup the declaration in the local table */ \
    temp = table.lookup (val); \
\
  /*See if the declaration is defined */ \
    if (temp && (temp->flags & DECL_DEFINED)) \
        return (NO); \
    else \
        return (YES); \
}


/*-h-   BOOL PAT_INFO::declare_pin_ok (WORD pin) 
 * 
 *      WORD        pin     - pin to look up
 * 
 *      declare_pin_ok checks to see if it will be legal to declare pin.  It 
 *      returns YES if it is legal, no if it is not.  See completion explanation 
 *      with DECLARE_OK macro above
 */ 
 
DECLARE_OK (declare_pin_ok, WORD, PIN_DECL, pin_table)

/*-h-   BOOL PAT_INFO::declare_fmt_ok (ch) 
 * 
 *      TEXT        ch      - format character to declare 
 * 
 *      declare_fmt_ok checks to see if it will be legal to declare ch.  It 
 *      returns YES if it is legal, no if it is not 
 * 
 *      For a more complete explanation, see the DECLARE_OK macro above
 */ 
 
DECLARE_OK (declare_fmt_ok, TEXT, FMT_DECL, fmt_table)

/*-h-   BOOL PAT_INFO::declare_sym_ok (name) 
 * 
 *      TEXT        *name       - symbol name to declare 
 * 
 *      declare_sym_ok checks to see if it will be legal to declare name.  It 
 *      returns YES if it is legal, no if it is not 
 * 
 *      For a more complete explanaation, see the DECLARE_OK macro above
 */ 


#ifndef EXPANDED_PSYM_MACROS
 
DECLARE_OK (declare_sym_ok, TEXT *, PSYM, sym_table)
                            
#else

BOOL PAT_INFO::declare_sym_ok (TEXT *val) 
{ 
    PSYM        *temp; 

  /*lookup the declaration in the local sym_table */ 
    temp = sym_table.lookup (val); 

  /*See if the declaration is defined */ 
    if (temp && (temp->flags & DECL_DEFINED)) 
        return (NO);
    else 
        return (YES); 
}

#endif // EXPANDED_PSYM_MACROS

/*-h-   DECL *PAT_INFO::declare_hdr() 
 * 
 *      declare_hdr looks for a header declaration for the current pattern. 
 *      If one is present, it returns it.  Otherwise it creates one and returns 
 *      it.  THe DECL_DEFINED bit should be checked to see if the declaration 
 *      is new or not. 
 * 
 *      declare_hdr() should only be called when declaring a header.  Calling 
 *      it at other times will result in incorrect linkages 
 */ 
 
DECL *PAT_INFO::declare_hdr() 
{ 
  //if declaration does not exist, create one
    if (!pat_hdr) 
        pat_hdr = new DECL; 
 
  //attempt to define the header 
    pat_hdr->define (pc_curs);

  //remove pat_hdr from the list of declarations for this statement (headers 
  //are handled specially in compile/uncompile 
    pc_make_decl.del_elem (pat_hdr); 

    return (pat_hdr); 
}

/*-h-   DECL *PAT_INFO::declare_ssd_rate() 
 * 
 *      declare_hdr looks for a ssd rate declaration for the current pattern. 
 *      If one is present, it returns it.  Otherwise it creates one and returns 
 *      it.  The DECL_DEFINED bit should be checked to see if the declaration 
 *      is new or not. 
 * 
 *      declare_ssd_rate() should only be called when declaring an ssd rate.
 */ 
 
DECL *PAT_INFO::declare_ssd_rate() 
    { 
  //if declaration does not exist, create one
    if (!ssd_rate_decl) 
        ssd_rate_decl = new DECL; 
 
  //attempt to define the new ssd rate
    ssd_rate_decl->define (pc_curs);

    return (ssd_rate_decl); 
}

/*-h-   DECL *PAT_INFO::declare_pname() 
 * 
 *      declare_pname looks for a dp_pattern declaration for the current pattern. 
 *      If one is present, it returns it.  Otherwise it creates one and returns 
 *      it.  THe DECL_DEFINED bit should be checked to see if the declaration 
 *      is new or not. 
 * 
 *      declare_pname() should only be called when declaring a pattern name.   
 *      Calling it at other times will result in incorrect linkages 
 */ 
 
DECL *PAT_INFO::declare_pname() 
{ 
  //if declaration does not exist, create one
    if (!pat_name) 
        pat_name = new DECL; 
 
  //attempt to define the header 
    pat_name->define (pc_curs);

    return (pat_name); 
}

/*-h-   DECL *PAT_INFO::lookup_hdr() 
 * 
 *      Lookup_hdr looks for the header declaration for the current pattern. 
 *      If one is not present, it creates one and returns it.  The DECL_DEFINED 
 *      bit must be checked to insure that the header is valid. 
 */ 
 
DECL *PAT_INFO::lookup_hdr() 
{ 
  //if declaration does not exist, create one 
    if (!pat_hdr) 
        pat_hdr = new DECL; 
 
    return (pat_hdr); 
} 

/*-h-   DECL *PAT_INFO::lookup_ssd_rate() 
 * 
 *      lookup_ssd_rate looks for the ssd rate declaration. If one is not present,
 *      it creates one and returns it.  The DECL_DEFINED 
 *      bit must be checked to insure that the ssd rate is valid. 
 */ 
 
DECL *PAT_INFO::lookup_ssd_rate() 
{ 
  //if declaration does not exist, create one 
    if (!ssd_rate_decl) 
        ssd_rate_decl = new DECL; 
 
    pc_use_decl.append_uniq (ssd_rate_decl);
    return (ssd_rate_decl); 
} 

/*-h-   DECL *PAT_INFO::declare_dsp_lib (TEXT *pathname, STS &sts) 
 * 
 *      TEXT        *pathname       - full pathname of dsp library to use 
 *      STS         &sts            - returned status 
 * 
 *      Used within the use() method of PAT_USE_DSP to declare a dsp library.
 *      A bad status is returned if a dsp library has already been declared 
 *      within this module or if a different dsp library has been used in 
 *      another module within this program.  Currently, due to loading 
 *      constraints, only one dsp library can be used per program.
 */ 
 
DECL *PAT_INFO::declare_dsp_lib (TEXT *pathname, STS &sts) 
{ 
  //if the declaration does not exist, create one 
    if (!dsp_lib) 
        dsp_lib = new DECL; 
 
  //attempt to define the library 
    if (!dsp_lib->define (pc_curs)) 
        sts.error (MULTIPLY_DEF, "A dsp library is already defined for this module"); 
    else /* not yet defined */ 
        dsp_lib->defined (YES); 
 
  //make sure that the global dsp library is the same 
    prog_info->declare_dsp_lib (pathname, pc_curs, sts); 
 
    return (dsp_lib);
} 

/*-h-   PSYM *PAT_INFO::temp_sym (name) 
 * 
 *      TEXT        *name       - name of symbol to declare temporarily 
 * 
 *      temp_sym creates a temporary pattern symbol declaration.  The declaration
 *      must be removed at the end of the parse of the current statement. 
 *      temp_sym() is used when a statement uses a declaration it also makes. 
 *      examples of this are using the label of the current vector and using 
 *      a constant that is declared earlier on the same line. 
 * 
 *      Since the symbol is assummed to be defined by the statement, the  
 *      DECL_DEFINED flag is automatically turned on.
 */ 
 
PSYM *PAT_INFO::temp_sym (TEXT *name) 
{ 
    PSYM *tmp = new PSYM (name);     
 
    tmp->flags |= DECL_DEFINED;
    temp_syms.append (tmp); 
    return (tmp); 
 
} 

/*-h-   VOID PAT_INFO::del_temp_syms () 
 * 
 *      Removes all of the temporary symbol declarations.  See temp_sym() for 
 *      an explanation of temporary symbols 
 */ 
 
VOID PAT_INFO::del_temp_syms() 
{ 
    PSYM    *tmp;

    while ( (tmp = temp_syms.del_head()) ) 
        delete (tmp); 
}

/*-h-   PSYM *PAT_INFO::declare_label (name, typ, sts) 
 * 
 *      TEXT        *name       - name of label 
 *      LAB_TYP     typ         - label type (normal or cycle count) 
 *      STS         &sts        - returned status 
 * 
 *      declare_label declares the specified label with declare_sym().  It 
 *      allocates and fills in the index into the label table.  free_label() 
 *      should be called to free up the index if the label is ever deleted
 */ 

PSYM *PAT_INFO::declare_label (TEXT *name, LAB_TYPE typ, STS &sts)
    {
    PSYM        *sym = 0;
    LCOUNT       index = 0;
    PSYM_LABEL  *val;

    // SPR 8903: If pc_info->is_module() is true, then we are in the global
    //           declarations window where a pattern label cannot be declared.
    //           Without this check, the call:
    //                  sym = pc_info->module->sym_table.lookup (name);
    //           causes a crash since pc_info->module is NULL.
    if (pc_info->is_module()) 
        {
        sts.error (GENERIC, 
                   "Attempt to declare pattern label %s in global declarations window", name); 
        return (NULL);
        }

    if (typ != NO_LTYPE)    // Do we have a label definition?
        {
        // We need to see if we have a non-label symbol with
        // the same name in the module level symbol table .[SPR 8408]
        sym = pc_info->module->find_sym (name);
        if (sym && sym->defined() && !sym->is_label()) 
            {
            sts.error (GENERIC,
                      "%s is defined in the pattern module as a different type",
                      name);
            return (NULL);
            }

        // make sure label being declared is not in a vector and used by
        // statements which could cause vector to be recompiled (SPR 10800)

        sym = pc_info->find_sym (name);
        if (sym && sym->used_as_non_label())
            {
            sts.error (GENERIC,
                       "%s is used in this pattern as a different type", name);
            return (NULL);
            }

        sym = pc_info->declare_sym(name, sts);
        if (!sts.ok()) 
            return (NULL);
    
        index = pc_info->lbl_table.alloc(sts);

        if (index > 0xFFFF)
            sts.error(GENERIC, "Unable to allocate label table entry for %s", name); 
        else
            {
            val = new PSYM_LABEL (pat_buff->pat_no(), WORD(index), typ, sym);
            sym->val = val;
    
            pc_info->lbl_table.set((WORD)index , (PSYM_LABEL *)sym->val, sts);
            if (!(sts.ok()))
                return (0);
            }
        }
    return (sym);
    }

/*-h-   VOID PAT_INFO::new_vd_heaps (new_cpm_heap, new_dpm_heap) 
 * 
 *      S_HEAP      *new_cpm_heap       - new cpm varying data heap 
 *      S_HEAP      *new_dpm_heap       - new dpm varying data heap 
 * 
 *      new_vd_heaps() deletes the existing heaps for varying data and  
 *      replaces them with the specified heaps.  The current heaps must 
 *      be empty 
 */ 
 
VOID PAT_INFO::new_vd_heaps (S_HEAP *new_cpm_heap, S_HEAP *new_dpm_heap) 
{ 
    delete (i_cpm_vd_heap); 
    delete (i_dpm_vd_heap); 
 
    i_cpm_vd_heap = new_cpm_heap; 
    i_dpm_vd_heap = new_dpm_heap; 
} 

/*-h-   VOID PAT_INFO::new_vd_heaps ()
 * 
 *      new_vd_heaps() deletes the existing heaps for varying data and  
 *      replaces them with new ones. The current heaps must 
 *      be empty.
 *
 *      This routine must be called whenever the pattern header 
 *      changes (because the size of the varying data will change)
 */ 
 
VOID PAT_INFO::new_vd_heaps ()
{ 
    STS sts;

    i_cpm_vd_heap->dangling_ref_ok (sts);
    if (!sts.ok())
        {
        debug_pf ("Warning: PAT_INFO::new_vd_heaps: cpm: %s\n", sts.msg());
        sts.clear();
        }

    i_dpm_vd_heap->dangling_ref_ok (sts);
    if (!sts.ok())
        {
        debug_pf ("Warning: PAT_INFO::new_vd_heaps: dpm: %s\n", sts.msg());
        sts.clear();
        }

    delete (i_cpm_vd_heap); 
    delete (i_dpm_vd_heap); 
 
    i_cpm_vd_heap = new S_HEAP;
    i_dpm_vd_heap = new S_HEAP;
} 

/*-h-   VOID PAT_INFO::inc_20iblk_use(WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS20 device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Increments the use count in pat_info for this VMS in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::inc_20iblk_use(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &iblks20[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->inc_use();
            if (debug_sq && !cmf_test)
                printf ("Inc use to %d for vms20 %d IBLK # %d \n", use_cnt, vms_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("NEW use cntr for vms20 %d IBLK # %d \n", vms_no, block_no);
    b = new BLK_USE(block_no, 1);   
    bl->append(b);

    } 
/*-h-   VOID PAT_INFO::dec_20iblk_use(WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS20 device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Decrements the use count in pat_info for this VMS in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::dec_20iblk_use(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &iblks20[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->dec_use();
            if (use_cnt == 0)
                bl->del(b);
            if (debug_sq && !cmf_test)
                printf ("Dec use to %d for vms20 %d IBLK # %d \n", use_cnt, vms_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to decr use cntr for vms20 %d IBLK # %d \n", vms_no, block_no);
    } 

/*-h-   VOID PAT_INFO::zero_20iblk_use(WORD block_no)
 * 
 *      WORD    block_no    - Block number if input block
 * 
 *      Zeroes the use count in pat_info for ALL VMS's in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::zero_20iblk_use(WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD        vms_no;

    for (vms_no = 1; vms_no <= MAX_VMS20; vms_no++)
        {
        bl = &iblks20[vms_no];
        for (b = bl->iterate(); b ; b = bl->next())
            {
            if (b->block() == block_no) 
                {
                b->zero_use();
                if (debug_sq && !cmf_test)
                    printf ("Zeroing use for vms20 %d IBLK # %d \n", vms_no, block_no);
                break;
                }
            }
        }
    } 
/*-h-   WORD PAT_INFO::iblk_20use_cnt (WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS20 device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Reports the use count in pat_info for this VMS in the
 *      array of use counts for input blocks
 */ 
 
WORD PAT_INFO::iblk_20use_cnt(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt = 0;

    bl = &iblks20[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->use_cnt();
            if (debug_sq && !cmf_test)
                printf ("Use %d for vms %d IBLK # %d \n", use_cnt, vms_no, block_no);
            return(use_cnt);
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to report use cnt for vms %d IBLK # %d \n", vms_no, block_no);

    return use_cnt; //Should not really be here!
    } 

/*-h-   VOID PAT_INFO::set_20iblk_new(WORD vms_no,WORD block_no)
 *
 *      WORD    vms_no      - VMS20 device using input block
 *      WORD    block_no    - Block number if input block
 *
 *      Sets block_no's new_blk to 1.
 */
VOID PAT_INFO::set_20iblk_new(WORD vms_no,WORD block_no)
{
    BLK_USE_LL  *bl;
    BLK_USE     *b;

    bl = &iblks20[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        if (b->block() == block_no) {
            b->is_new(YES);
            if (debug_sq && !cmf_test)
                printf ("Set new_blk for vms20 %d IBLK # %d \n", vms_no, block_no);
            break;
        }
}

/*-h-   VOID PAT_INFO::inc_8iblk_use(WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS8 device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Increments the use count in pat_info for this VMS in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::inc_8iblk_use(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &iblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->inc_use();
            if (debug_sq && !cmf_test)
                printf ("Inc use to %d for vms8 %d IBLK # %d \n", use_cnt, vms_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("NEW use cntr for vms8 %d IBLK # %d \n", vms_no, block_no);
    b = new BLK_USE(block_no, 1);   
    bl->append(b);

    } 
/*-h-   VOID PAT_INFO::dec_8iblk_use(WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS8 device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Decrements the use count in pat_info for this VMS in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::dec_8iblk_use(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &iblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->dec_use();
            if (use_cnt == 0)
                bl->del(b);
            if (debug_sq && !cmf_test)
                printf ("Dec use to %d for vms8 %d IBLK # %d \n", use_cnt, vms_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to decr use cntr for vms8 %d IBLK # %d \n", vms_no, block_no);
    } 

/*-h-   VOID PAT_INFO::zero_8iblk_use(WORD block_no)
 * 
 *      WORD    block_no    - Block number if input block
 * 
 *      Zeroes the use count in pat_info for ALL VMS's in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::zero_8iblk_use(WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD        vms_no;

    for (vms_no = 1; vms_no <= MAX_VMS8; vms_no++)
        {
        bl = &iblks8[vms_no];
        for (b = bl->iterate(); b ; b = bl->next())
            {
            if (b->block() == block_no) 
                {
                b->zero_use();
                if (debug_sq && !cmf_test)
                    printf ("Zeroing use for vms8 %d IBLK # %d \n", vms_no, block_no);
                break;
                }
            }
        }
    } 

/*-h-   VOID PAT_INFO::set_8iblk_new(WORD vms_no,WORD block_no)
 *
 *      WORD    vms_no      - VMS20 device using input block
 *      WORD    block_no    - Block number if input block
 *
 *      Sets block_no's new_blk to 1.
 */
VOID PAT_INFO::set_8iblk_new(WORD vms_no,WORD block_no)
{
    BLK_USE_LL  *bl;
    BLK_USE     *b;

    bl = &iblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        if (b->block() == block_no) 
            {
                b->is_new(YES);
                if (debug_sq && !cmf_test)
                    printf ("Set new_blk for vms8 %d IBLK # %d \n", vms_no, block_no);
                break;
            }
}


/*-h-   WORD PAT_INFO::iblk_8use_cnt (WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS8 device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Reports the use count in pat_info for this VMS in the
 *      array of use counts for input blocks
 */ 
 
WORD PAT_INFO::iblk_8use_cnt(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt = 0;

    bl = &iblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->use_cnt();
            if (debug_sq && !cmf_test)
                printf ("Use %d for vms %d IBLK # %d \n", use_cnt, vms_no, block_no);
            return(use_cnt);
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to report use cnt for vms %d IBLK # %d \n", vms_no, block_no);

    return use_cnt; //Should not really be here!
    } 

/*-h-   VOID PAT_INFO::inc_8mblk_use(WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS8 device using measure block
 *      WORD    block_no    - Block number if measure block
 * 
 *      Increments the use count in pat_info for this VMS in the
 *      array of use counts for measure blocks
 */ 
 
VOID PAT_INFO::inc_8mblk_use(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &mblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->inc_use();
            if (debug_sq && !cmf_test)
                printf ("Inc use to %d for vms8 %d MBLK # %d \n", use_cnt, vms_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("NEW use cntr for vms8 %d MBLK # %d \n", vms_no, block_no);
    b = new BLK_USE(block_no, 1);   
    bl->append(b);

    } 
/*-h-   VOID PAT_INFO::dec_8mblk_use(WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS8 device using measure block
 *      WORD    block_no    - Block number if measure block
 * 
 *      Decrements the use count in pat_info for this VMS in the
 *      array of use counts for measure blocks
 */ 
 
VOID PAT_INFO::dec_8mblk_use(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &mblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->dec_use();
            if (use_cnt == 0)
                bl->del(b);
            if (debug_sq && !cmf_test)
                printf ("Dec use to %d for vms8 %d MBLK # %d \n", use_cnt, vms_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to decr use cntr for vms8 %d MBLK # %d \n", vms_no, block_no);
    } 

/*-h-   VOID PAT_INFO::zero_8mblk_use(WORD block_no)
 * 
 *      WORD    block_no    - Block number if measure block
 * 
 *      Zeroes the use count in pat_info for ALL VMS's in the
 *      array of use counts for measure blocks
 */ 
 
VOID PAT_INFO::zero_8mblk_use(WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD        vms_no;

    for (vms_no = 1; vms_no <= MAX_VMS8; vms_no++)
        {
        bl = &mblks8[vms_no];
        for (b = bl->iterate(); b ; b = bl->next())
            {
            if (b->block() == block_no) 
                {
                b->zero_use();
                if (debug_sq && !cmf_test)
                    printf ("Zeroing use for vms8 %d MBLK # %d \n", vms_no, block_no);
                break;
                }
            }
        }
    } 

/*-h-   VOID PAT_INFO::set_8mblk_new(WORD vms_no,WORD block_no)
 *
 *      WORD    vms_no      - VMS20 device using input block
 *      WORD    block_no    - Block number if input block
 *
 *      Sets block_no's new_blk to 1.
 */

VOID PAT_INFO::set_8mblk_new(WORD vms_no,WORD block_no)
{
    BLK_USE_LL  *bl;
    BLK_USE     *b;

    bl = &mblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        if (b->block() == block_no) {
            b->is_new(YES);
            if (debug_sq && !cmf_test)
                printf ("Set new_blk for vms8 %d MBLK # %d \n", vms_no, block_no);
            break;
        }
}

/*-h-   WORD PAT_INFO::mblk_8use_cnt (WORD vms_no, WORD block_no)
 * 
 *      WORD    vms_no      - VMS8 device using measure block
 *      WORD    block_no    - Block number if measure block
 * 
 *      Reports the use count in pat_info for this VMS in the
 *      array of use counts for measure blocks
 */ 
 
WORD PAT_INFO::mblk_8use_cnt(WORD vms_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt = 0;

    bl = &mblks8[vms_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->use_cnt();
            if (debug_sq && !cmf_test)
                printf ("Use %d for vms %d MBLK # %d \n", use_cnt, vms_no, block_no);
            return(use_cnt);
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to report use cnt for vms %d MBLK # %d \n", vms_no, block_no);

    return use_cnt; //Should not really be here!
    } 

/*-h-   VOID PAT_INFO::inc_spgs_use(WORD spg_no, WORD block_no)
 * 
 *      WORD    spg_no      - spgs device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Increments the use count in pat_info for this spgs in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::inc_spgs_use(WORD spg_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &oblk_spgs[spg_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->inc_use();
            if (debug_sq && !cmf_test)
                printf ("Inc use to %d for spgs %d IBLK # %d \n", use_cnt, spg_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("NEW use cntr for spgs %d IBLK # %d \n", spg_no, block_no);
    b = new BLK_USE(block_no, 1);   
    bl->append(b);

    } 
/*-h-   VOID PAT_INFO::dec_spgs_use(WORD spg_no, WORD block_no)
 * 
 *      WORD    spg_no      - spgs device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Decrements the use count in pat_info for this spgs in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::dec_spgs_use(WORD spg_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &oblk_spgs[spg_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->dec_use();
            if (use_cnt == 0)
                bl->del(b);
            if (debug_sq && !cmf_test)
                printf ("Dec use to %d for spgs %d IBLK # %d \n", use_cnt, spg_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to decr use cntr for spgs %d IBLK # %d \n", spg_no, block_no);
    } 

/*-h-   VOID PAT_INFO::zero_spgs_use(WORD block_no)
 * 
 *      WORD    block_no    - Block number if input block
 * 
 *      Zeroes the use count in pat_info for ALL SPGS's in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::zero_spgs_use(WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD        spg_no;

    for (spg_no = 1; spg_no <= MAX_VMS20; spg_no++)
        {
        bl = &oblk_spgs[spg_no];
        for (b = bl->iterate(); b ; b = bl->next())
            {
            if (b->block() == block_no) 
                {
                b->zero_use();
                if (debug_sq && !cmf_test)
                    printf ("Zeroing use for spgs %d IBLK # %d \n", spg_no, block_no);
                break;
                }
            }
        }
    } 
/*-h-   WORD PAT_INFO::spgs_use_cnt (WORD spg_no, WORD block_no)
 * 
 *      WORD    spg_no      - spgs device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Reports the use count in pat_info for this SPGS in the
 *      array of use counts for input blocks
 */ 
 
WORD PAT_INFO::spgs_use_cnt(WORD spg_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt = 0;

    bl = &oblk_spgs[spg_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->use_cnt();
            if (debug_sq && !cmf_test)
                printf ("Use %d for spgs %d IBLK # %d \n", use_cnt, spg_no, block_no);
            return(use_cnt);
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to report use cnt for spgs %d IBLK # %d \n", spg_no, block_no);

    return use_cnt; //Should not really be here!
    } 
/*-h-   VOID PAT_INFO::inc_spgr_use(WORD spg_no, WORD block_no)
 * 
 *      WORD    spg_no      - spgr device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Increments the use count in pat_info for this spgr in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::inc_spgr_use(WORD spg_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &oblk_spgr[spg_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->inc_use();
            if (debug_sq && !cmf_test)
                printf ("Inc use to %d for spgr %d IBLK # %d \n", use_cnt, spg_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("NEW use cntr for spgr %d IBLK # %d \n", spg_no, block_no);
    b = new BLK_USE(block_no, 1);   
    bl->append(b);

    } 
/*-h-   VOID PAT_INFO::dec_spgr_use(WORD spg_no, WORD block_no)
 * 
 *      WORD    spg_no      - spgr device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Decrements the use count in pat_info for this spgr in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::dec_spgr_use(WORD spg_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt;

    bl = &oblk_spgr[spg_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->dec_use();
            if (use_cnt == 0)
                bl->del(b);
            if (debug_sq && !cmf_test)
                printf ("Dec use to %d for spgr %d IBLK # %d \n", use_cnt, spg_no, block_no);
            return;
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to decr use cntr for spgr %d IBLK # %d \n", spg_no, block_no);
    } 

/*-h-   VOID PAT_INFO::zero_spgr_use(WORD block_no)
 * 
 *      WORD    block_no    - Block number if input block
 * 
 *      Zeroes the use count in pat_info for ALL SPGS's in the
 *      array of use counts for input blocks
 */ 
 
VOID PAT_INFO::zero_spgr_use(WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD        spg_no;

    for (spg_no = 1; spg_no <= MAX_VMS20; spg_no++)
        {
        bl = &oblk_spgr[spg_no];
        for (b = bl->iterate(); b ; b = bl->next())
            {
            if (b->block() == block_no) 
                {
                b->zero_use();
                if (debug_sq && !cmf_test)
                    printf ("Zeroing use for spgr %d IBLK # %d \n", spg_no, block_no);
                break;
                }
            }
        }
    } 
/*-h-   WORD PAT_INFO::spgr_use_cnt (WORD spg_no, WORD block_no)
 * 
 *      WORD    spg_no      - spgr device using input block
 *      WORD    block_no    - Block number if input block
 * 
 *      Reports the use count in pat_info for this SPGS in the
 *      array of use counts for input blocks
 */ 
 
WORD PAT_INFO::spgr_use_cnt(WORD spg_no, WORD block_no)
    { 
    BLK_USE_LL  *bl;
    BLK_USE     *b;
    WORD         use_cnt = 0;

    bl = &oblk_spgr[spg_no];
    for (b = bl->iterate(); b ; b = bl->next())
        {
        if (b->block() == block_no) 
            {
            use_cnt = b->use_cnt();
            if (debug_sq && !cmf_test)
                printf ("Use %d for spgr %d IBLK # %d \n", use_cnt, spg_no, block_no);
            return(use_cnt);
            }
        }
    if (debug_sq && !cmf_test)
        printf ("Unable to report use cnt for spgr %d IBLK # %d \n", spg_no, block_no);

    return use_cnt; //Should not really be here!
    } 

/*-h-   VOID PAT_INFO::dump_blk_use (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      Dumps out the vms20 and vms8 input blocks and the spg blocks used 
 *      by this pattern for all devices 
 */ 
 
VOID PAT_INFO::dump_blk_use (STRM &strm) 
{ 
    INT         i;
    STS sts(STS_DIE);
    INDENT_STRM iout (&strm);
 
    iout.push_indent(); 

    for (i = 0; i <= MAX_VMS20; i++) 
        { 
        BLK_USE_LL  &bu = iblks20[i]; 
        if (bu.size()) 
            { 
            strm.printf ("VMS20 #%d\n", i); 
            bu.print (iout, sts); 
            } 
        } 
 
    for (i = 0; i <= MAX_VMS20; i++) 
        { 
        BLK_USE_LL  &bu = iblks8[i]; 
        if (bu.size()) 
            { 
            strm.printf ("VMS8 #%d input blocks\n", i); 
            bu.print (iout, sts); 
            } 
        } 
 
    for (i = 0; i <= MAX_VMS20; i++) 
        { 
        BLK_USE_LL  &bu = mblks8[i]; 
        if (bu.size()) 
            { 
            strm.printf ("VMS8 #%d measure blocks\n", i); 
            bu.print (iout, sts); 
            } 
        } 
 
    for (i = 0; i <= MAX_SPG; i++) 
        { 
        BLK_USE_LL  &bu = oblk_spgs[i]; 
        if (bu.size()) 
            { 
            strm.printf ("SPG SEND #%d\n", i); 
            bu.print (iout, sts); 
            } 
        } 
 
    for (i = 0; i <= MAX_SPG; i++) 
        { 
        BLK_USE_LL  &bu = oblk_spgr[i]; 
        if (bu.size()) 
            { 
            strm.printf ("SPG SEND #%d\n", i); 
            bu.print (iout, sts); 
            } 
        } 
 
}  

/*-h-  PIN_DATA_LL PAT_INFO::cpm_pin_def()
 * 
 *      Returns a pointer to the pin list from the active header definition
 *      Returns 0 if there is no active header.
 */ 
PIN_DATA_LL  *PAT_INFO::cpm_pin_def()
    {
    PAT_HDR *phdr;
    if (!pat_hdr)
        return (NULL);
    if (!(pat_hdr->defined()))   
        return (NULL);
    phdr = (PAT_HDR *)(pat_hdr->active()->pdata);
    return(&phdr->pins);
    }

/*-h-  PIN_DATA_LL PAT_INFO::dpm_pin_def()
 * 
 *      Returns a pointer to the pin list from the active header definition
 *      Returns 0 if there is no active header.
 */ 
PIN_DATA_LL  *PAT_INFO::dpm_pin_def()  
    {
    PAT_HDR *phdr;
    if (!pat_hdr)
        return (NULL);
    if (!(pat_hdr->defined()))   
        return (NULL);
    phdr = (PAT_HDR *)(pat_hdr->active()->pdata);
    return(&phdr->pins);
    }

/*-h-  UCODE_DATA_LL PAT_INFO::ucode_def()
 * 
 *      Returns a pointer to the ucode list from the active header definition
 *      Returns 0 if there is no active header.
 */ 
UCODE_DATA_LL *PAT_INFO::ucode_def()    
    {
    PAT_HDR *phdr;
    if (!pat_hdr)
        return (NULL);
    if (!(pat_hdr->defined()))   
        return (NULL);
    phdr = (PAT_HDR *)(pat_hdr->active()->pdata);
    return(&phdr->ucode);
    }

/*-h-  BOOL PAT_INFO::hdr_defined()
 * 
 *      Returns a pointer to the ucode list from the active header definition
 *      Returns 0 if there is no active header.  A pattern can be forced to appear
 *      without an active header (by setting no_active_hdr to YES).  This is done
 *      when recompiling the header statement to force errors on each vector w/out
 *      removing all of the global information provided by the header.
 */ 
BOOL PAT_INFO::hdr_defined ()
        {
        if (!pat_hdr || no_active_hdr)
            return(NO);
        return (pat_hdr->defined());
        }






