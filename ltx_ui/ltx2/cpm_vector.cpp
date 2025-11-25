/* CPM_VECTOR.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 * 
 *  98-06-30    jhj     SPR 10800:
 *                        CPM_VECTOR::parse (PAT_STYPE, VOID*&, STS&):
 *                          Removed newline from error message.
 *                        CPM_VECTOR::use_err (PAT_STMT*, STS&):
 *                          Changed to delete returned data from stmt->parse()
 *                          to eliminate memory leak.
 *                          Changed to call pc_info->declare_label() to return
 *                          a more specific error message.
 *  96-04-16    Ken     SPR 8658 - Moved unused spg variable to inside ifdef
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.    
 *  03-10-94    Leo     Added a \n in a debug printout in CPM_VECTOR::unuse.
 *  01-26-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  12-28-93    alb     CPM_VECTOR::parse -- check for inconsistency with
 *                      currently active header before attempting to parse
 *                      a vector
 *  08-17-93    alb     object_file_data: check for null data pointer before
 *                      calling F_STRM::write
 *  07-29-93    jhp     Changed unuse() to no longer check to insure that a valid
 *                      pattern header exists.  unuse() must still work in this
 *                      circumstance.
 *  07-28-93    Ken     Now handle the case when no formats are used in vectors.
 *  07-10-93    jhp     changed calculation of the number of words required
 *                      to store data for x pins to (x + 15) >> 4
 *  06-15-93    alb     CPM_VECTOR::parse - added trap for unexpected tokens
 *                      at end of routine.
 *  06-08-93    JHP     Changed CPM_VECTOR constructor to be an inline
 *  04-20-93    alb     changed CPM_VECTOR constructor so entire data
 *                      buffer is set to zero
 *  03-19-93    JHP     changed IBLK_ENTRY to BLK_ENTRY CPM_VECTOR::unuse. 
 *                      The code there does not really need to know its an 
 *                      input block as opposed to a generic block
 *  03-04-93    Ken     Moved expression table handling to use/unuse instead of parse
 *  03-02-92    Ken     Modified the way the block use counts were handled
 *  01-24-92    Ken     Added "define spgr/s block" statements
 *  12-16-91    JHP     Changed f_strm to strm
 *  10-30-91    JHP     Fixed the calling sequence to dec_8iblk_use() and 
 *                      dec_20iblk_use()
 *  10-29-91    JHP     Added use_err()
 *  09-23-91    JHP     Changed CPM_VECTOR::unuse() to accept its pattern 
 *                      statement as a parameter
 *  09-12-91    Ken     Changes in the i/o block storage
 *  09-03-91    EYM     Added object_file_data(), object_file_dsp_mcode()
 *                      and object_file_mcode() methods to CPM_VECTOR
 *  08-16-91    Ken     Do not call unuse_fmt if index wcm index is 0
 *  08-15-91    Ken     Added unuse 
 *  07-16-91    JHP     Changed use() to remember the label it declares (if any)
 *  06-28-91    Ken     Cleaned up the structure of a couple of procedures
 *  06-12-91    Ken     Reformatted for review  Changed name to cpm_vector.cxx
 *  06-11-91    Ken     Removed VMS20, VMS8, and SPGx code to individual files
 *  06-09-91    JHP     changed use_set() to return length of set in bits
 *  06-04-91    Ken     Changed FUNCTION_INFO to FCT_INFO's 
 *  05-13-91    JHP     Changed constructor to allocate varying data from 
 *                       varying data heap.  Added destructor that frees the 
 *                       data
 *                      Changed print() method to print to strm rather than stdout  
 *                      Added implementation of use_set()
 *  05-23-91    Ken     Fixed bug with format checking
 *                      Added sts to calls
 *                      Added expression evaluation to cpm ucode
 *  04-26-91    JHP     Changed print to accept STRM and STS arguments
 *  03-21-91    Ken     Created file to hold methods for pattern compiler objects
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/symbol.h"
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/wcm.hxx"
#include "include/lbl_term.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/psym_dsp.hxx"
#include "include/cpm_vector.hxx"
#include "include/pat_util.hxx"
#include "include/sts.hxx"
#include "include/spg.hxx"
#include "include/pat_stmt.hxx" 
#include "include/cedsubs.h"
#include "include/pat_buff.hxx"

IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;

extern "C" {
IMPORT (subs)        BOOL            found(LEX_VAL t);
IMPORT (subs)        COUNT           next_pos();
IMPORT (subs)        BOOL            found_id(const char *id);
}
            
/*-h-   DESTRUCTOR CPM_VECTOR::~CPM_VECTOR()
 *
 *      releases all of the memory allocated for cpm vector
 */

DESTRUCTOR CPM_VECTOR::~CPM_VECTOR()
    {
    STS sts;
    pc_info->cpm_vd_heap().free (data, sts);
    data = NULL;
}

/*-h-VOID CPM_VECTOR::print (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Print does a dump of the data associated with a CPM vector.
 *      The information printed is:
 *          - List of channels defined for vector
 *          - Raw vector data for a & b
 *          - dump of each individual ucode field
 *
 */
VOID CPM_VECTOR::print (STRM &strm, STS &sts)
    {
    PIN_DATA_LL       *pd_ll;
    PIN_DATA          *pd;
    UCODE_DATA_LL     *cd_ll;
    UCODE_DATA        *cd;
    INT                ssd_cntr = 0;

    strm.printf ("\nCPM Vector\t---------- CPM_VECTOR::print --------------------------------\n ");
    strm.printf ("Channel List: [#] - const pin, {#} - trk pin :#: - dual pin\n\t\t");

    if (!pc_info->hdr_defined())
        {
        strm.printf ("ERROR: No active pattern header\n");
        return;
        }
    pd_ll = pc_info->cpm_pin_def();
    cd_ll = pc_info->ucode_def();

    for (pd = pd_ll->iterate(); pd; pd = pd_ll->next())
        {
        pd->print_num(strm, sts);
        strm.printf(" ");
        }
    strm.printf("\n");

    print_data_a(strm, sts);
    print_data_b(strm, sts);
    print_data_ssd (strm, ssd_cntr, sts);
    ssd_cntr++;

    if (!cd_ll)
        {
        strm.printf ("ERROR: No active pattern header\n");
        return;
        }
    for (cd = cd_ll->iterate(); cd; cd = cd_ll->next())
        {
        switch (cd->ucode)
            {
            case CPM_UCODE_TYP:
                cpm_ucode_d.print(strm, sts);
                break;
                
            case VMS8_UCODE_TYP:
                vms8_ucode(cd->dev_num)->print (cd->dev_num, strm, sts);
                break;

            case VMS20_UCODE_TYP:
                vms20_ucode(cd->dev_num)->print(cd->dev_num, strm, sts);
                break;

            case SPGS_UCODE_TYP:
                spgs_ucode(cd->dev_num)->print (cd->dev_num, strm, sts);
                break;

            case SPGR_UCODE_TYP:
                spgr_ucode(cd->dev_num)->print (cd->dev_num, strm, sts);
                break;

            case SSD_VECTOR_TYP:
                print_data_ssd(strm, ssd_cntr, sts);
                ssd_cntr++;
                break;

            default:
                strm.printf ("ILLEGAL ucode type found\n");
                break;
            }   
        }
    strm.printf("\n");
    }

/*-h-VOID CPM_VECTOR::print_data_a (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Prints the raw vector data for the A side of the pins
 *
 */
VOID CPM_VECTOR::print_data_a (STRM &strm, STS &)
    {
    WORD               data_limit;
    WORD               num_pins     = pc_info->get_num_pins();
    WORD              *d_a          = data_a();
    WORD               cntr;

    data_limit = (num_pins + 15) >> 4;

    strm.printf ("\tDATA A: ");
    for (cntr = 0; cntr < data_limit; cntr++)
        {
        strm.printf ("%04X ",d_a[cntr]);
        }
    strm.printf("\n");
    }
/*-h-VOID CPM_VECTOR::print_data_b (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Prints the raw vector data for the B side of the pins
 *
 */
VOID CPM_VECTOR::print_data_b (STRM &strm, STS &)
    {
    WORD               data_limit;
    WORD               num_pins     = pc_info->get_num_pins();
    WORD              *d_b          = data_b();
    WORD               cntr;

    data_limit = (num_pins + 15) >> 4;

    strm.printf ("\tDATA B: ");
    for (cntr = 0; cntr < data_limit; cntr++)
        {
        strm.printf ("%04X ",d_b[cntr]);
        }
    strm.printf("\n");
    }

/*-h-VOID CPM_VECTOR::print_data_ssd (STRM &strm, INT index, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      INT          index      - bit position in ssd data
 *      STS         &sts        - status class for errors
 *
 *      Prints the raw vector data for the SSD pins
 *
 */
VOID CPM_VECTOR::print_data_ssd (STRM &strm, INT index, STS &)
    {
    WORD               n_drv        = pc_info->get_num_ssd_drv();
    WORD               n_cmp        = pc_info->get_num_ssd_cmp();
    WORD               n_rec        = pc_info->get_num_ssd_rec();
    WORD              *d_drv;
    WORD              *d_cmp_l, *d_cmp_h;
    WORD              *d_rec          = ssd_rec();
    WORD               cntr;
    WORD               drv_bit, cmp_bit, rec_bit, rec_data;

    strm.printf ("\tDrive: ");
    
    if (n_drv)
        {
        drv_bit = 0x8000 >> index;
        d_drv = ssd_drv();
        strm.printf ("[");
        for (cntr = 0; cntr < n_drv; cntr++, d_drv++)  // loop through pins
            {
            strm.printf ((TEXT *)(((*d_drv & drv_bit) == 0) ? "0" : "1"));
            }
        strm.printf ("]  ");
        }
    else 
        strm.printf ("None ");

    strm.printf ("\tCompare: ");
    
    if (n_cmp)
        {
        cmp_bit = 1 << (pc_info->ssd_rate() - (1 + index));
        d_cmp_l = ssd_cmp();
        d_cmp_h = d_cmp_l + n_cmp;
        strm.printf ("[");
        for (cntr = 0; cntr < n_cmp; cntr++, d_cmp_l++, d_cmp_h++)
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
    else 
        strm.printf ("None ");

    strm.printf ("\tRecord: ");
    
    if (n_rec)
        {
        rec_bit = 0x8000;
        for (cntr = 0, rec_data = *d_rec; cntr < n_rec; cntr++, rec_bit >> 1)
            {
            if (rec_bit == 0)   //shifted the entire word already
                {
                rec_bit = 0x8000;
                d_rec++;
                rec_data = *d_rec;
                }
            strm.printf ((TEXT *)(((rec_data & rec_bit) == 0) ? "-" : "R"));
            }
        }
    else 
        strm.printf ("None ");

    strm.printf("\n");
    }

/*-h-   WORD *CPM_VECTOR::use_set (len)
 *
 *      INT     &len        - returned length of the set in bits
 *
 *      use_set() returns a pointer to the array of words that contains the
 *      use set for this vector.  The array and the length are in the format
 *      expected by the KSET constructor so that KSET methods can be used to
 *      manipulate the array
 */

WORD *CPM_VECTOR::use_set (INT &len)
{
  //if no data area, there can be no use set
    if (!data)
        {
        len = 0;
        return (NULL);
        }

    len = pc_info->cpm_use_size() * 8;
    if (len)
        return (data + pc_info->cpm_offset_use());
    else /* zero sized set */
        return (NULL);
}

/*-h- VOID CPM_VECTOR::parse (PAT_STYPE , VOID *&use_info, STS &sts)
 *
 *  Parse method for the CPM_VECTOR class.  
 *
 *      - Declares static CPM_VECT_USE_INFO to be passed around in use_info
 *      - Calls get_cpm_data() to parse the vector data 
 *      - Depending on the define hdr format, it will:
 *            Parse the CPM ucode
 *            Parse the VMS8/20 ucode
 *            Parse the SPGR/S ucode
 *      - Currently prints debugging info that needs to be deleted. 
 */

VOID CPM_VECTOR::parse (PAT_STYPE , VOID *&use_info, STS &sts)
    {
    static CPM_VECT_USE_INFO v_use_info;
    UCODE_DATA_LL *cd_ll = pc_info->ucode_def();
    INT         ssd_cntr = 0;
    BOOL        ssd_loop = NO;
    LEX_VAL tok;

  //if no pattern header -- error and exit
    if (!pc_info->hdr_defined())
        {
        sts.error (STS_ERROR, "No valid pattern header");
        return;
        }

    use_info = (VOID *)&v_use_info;
    v_use_info.cpm_vect_label[0] = 0;
    v_use_info.wcm_list[0] = 0;
    v_use_info.expr = 0;
    v_use_info.type = NO_LTYPE;
    v_use_info.spg_sym = 0; 

    // with 2 headers in same pattern, a header switch can occur
    // so that the current vector cannot be recompiled without crashing

    if (pc_info->ssd_rate() > 1) 
        {
        if ((pc_info->pm_hdr().number_ssd_drv + 
                pc_info->pm_hdr().number_ssd_cmp +
                  pc_info->pm_hdr().number_ssd_rec)  == 0) 
            {
            sts.error (STS_ERROR, 
            "vector does not match current pattern header or channel definitions");
            return;
            }
        parse_ssd_vector(cd_ll, &v_use_info, sts);
        }
    else
        parse_std_vector(cd_ll, &v_use_info, sts);

    if (!sts.ok())
        return; 

    tok = get_tok();
    if (tok != L_EOL)
        {
        sts.error (BAD_VCTR_FMT, "Unexpected token: '%s'", cur_lex_txt (tok));
        back_tok(tok);
        return;
        }
    back_tok(tok);


    }
/*-h- VOID CPM_VECTOR::parse_ssd_vector (UCODE_DATA_LL *, CPM_VECT_USE_INFO *, STS &)
 *
 *   UCODE_DATA_LL *cd_ll           - List of ucode types [including ssd vector]
 *   CPM_VECT_USE_INFO *v_use_info  - use_info ptr [passed to 'use' routine
 *   STS &sts                       - status class
 *
 *  Parse method for vectors that contain SSD pins
 *
 *      - Calls get_cpm_data() to parse the vector data & 1st ssd data
 *      - Depending on the define hdr format, it will:
 *            Parse the CPM ucode
 *            Parse the VMS8/20 ucode
 *            Parse the SPGR/S ucode
 */

VOID CPM_VECTOR::parse_ssd_vector (UCODE_DATA_LL *cd_ll, CPM_VECT_USE_INFO *v_use_info, STS &sts)
    {
    UCODE_DATA  *cd;
    INT         ssd_cntr = 0;
    BOOL        ssd_loop = NO;

    get_cpm_data(this, v_use_info, sts);
    if (!sts.ok())
        return;
    ssd_cntr++;     // We just did the first SSD vector data [ssd_cntr = 1]

    cd = cd_ll->iterate();

    do
        {
        switch (cd->ucode)
            {
            case CPM_UCODE_TYP:
                label_d = 0;
                cpm_ucode_d.get_ucode(v_use_info, sts);
                break;
                
            case VMS8_UCODE_TYP:
                vms8_ucode(cd->dev_num)->get_ucode(cd->dev_num, sts);
                break;

            case VMS20_UCODE_TYP:
                vms20_ucode(cd->dev_num)->get_ucode(cd->dev_num, sts);
                break;

            case SPGS_UCODE_TYP:
                spgs_ucode(cd->dev_num)->get_ucode(sts);
                break;

            case SPGR_UCODE_TYP:
                spgr_ucode(cd->dev_num)->get_ucode(sts);
                break;

            case SSD_VECTOR_TYP:
                ssd_loop = YES;
                break;

            default:
                printf ("ILLEGAL ucode type found\n");
                break;
            }   
        if (!sts.ok())
            return;
        cd = cd_ll->next();

        } while (cd && (cd->ucode != SSD_VECTOR_TYP) && (found(O_SEMI)));

    if (!found(O_SEMI)) // Required ';' before SSD continuation vectors
        {
        sts.error(BAD_VCTR_FMT, "';' field separator required"); 
        return;
        }

    do              //From here on out only ssd vectors and all ssd_vectors
        {
        found(O_SEMI);  // If it's there OK .... Not there OK too... Just Gobble
        if (cd->ucode != SSD_VECTOR_TYP)
            {
            sts.error(BAD_VCTR_FMT, "SSD vector field found where unexpected"); 
            return;
            }

        get_ssd_data(this, ssd_cntr, sts);
        if (!sts.ok())
            return;

        ssd_cntr++;

        cd = cd_ll->next();

        } while (cd && (cd->ucode == SSD_VECTOR_TYP));

    }
/*-h- VOID CPM_VECTOR::parse_std_vector (UCODE_DATA_LL *cd_ll, CPM_VECT_USE_INFO *v_use_info, STS &sts)
 *
 *   UCODE_DATA_LL *cd_ll           - List of ucode types [including ssd vector]
 *   CPM_VECT_USE_INFO *v_use_info  - use_info ptr [passed to 'use' routine
 *   STS &sts                       - status class
 *
 *  Parse method for the CPM_VECTOR class.  
 *
 *      - Calls get_cpm_data() to parse the vector data 
 *      - Depending on the define hdr format, it will:
 *            Parse the CPM ucode
 *            Parse the VMS8/20 ucode
 *            Parse the SPGR/S ucode
 */

VOID CPM_VECTOR::parse_std_vector (UCODE_DATA_LL *cd_ll, CPM_VECT_USE_INFO *v_use_info, STS &sts)
    {
    UCODE_DATA  *cd;

    get_cpm_data(this, v_use_info, sts);
    if (!sts.ok())
        return;

    cd = cd_ll->iterate();

    do
        {
        switch (cd->ucode)
            {
            case CPM_UCODE_TYP:
                label_d = 0;
                cpm_ucode_d.get_ucode(v_use_info, sts);
                break;
                
            case VMS8_UCODE_TYP:
                vms8_ucode(cd->dev_num)->get_ucode(cd->dev_num, sts);
                break;

            case VMS20_UCODE_TYP:
                vms20_ucode(cd->dev_num)->get_ucode(cd->dev_num, sts);
                break;

            case SPGS_UCODE_TYP:
                spgs_ucode(cd->dev_num)->get_ucode(sts);
                break;

            case SPGR_UCODE_TYP:
                spgr_ucode(cd->dev_num)->get_ucode(sts);
                break;

            case SSD_VECTOR_TYP:
                sts.error(BAD_VCTR_FMT, "SSD vector field found where unexpected"); 
                break;

            default:
                printf ("ILLEGAL ucode type found\n");
                break;
            }   
        if (!sts.ok())
            return;
        cd = cd_ll->next();

        } while (cd && (found(O_SEMI)));
    }
/*-h- VOID CPM_VECTOR::use (VOID *&use_info, STS &sts)
 *
 *  Use method for the CPM_VECTOR class.  
 *
 *      - Declares cpm ucode labels defined in the vector.
 *      -
 */

VOID CPM_VECTOR::use (VOID *&use_info, STS &sts)
    {
    UCODE_DATA_LL     *cd_ll = pc_info->ucode_def();
    UCODE_DATA        *cd;
    PSYM              *sym;
    CPM_VECT_USE_INFO *ui;

    if (!pc_info->hdr_defined())        // Can't do anything without a valid header!
        {
        debug_pf ("CPM_VECTOR::use: called without a valid pattern header!\n");
        return;
        }

    ui = (CPM_VECT_USE_INFO *)use_info;

    if (ui->byte_size)  // If we've used any formats
        cpm_ucode()->wca_cpa = pc_info->get_wcm_table()->use_fmt(ui->wcm_list, 
                 ui->byte_size, cpm_ucode()->is_shd());

    if (ui->type != NO_LTYPE)    // Do we have a label definition?
        {
        sym = pc_info->declare_label(ui->cpm_vect_label, CPM_LTYPE, sts);
        if (!sts.ok())
            return;
        label_d = ((PSYM_LABEL *)sym->val)->lbl_index();
        }

    // ui->expr is cleared in lbl_term_to_eref [lbl_term.cxx] and is only non-zero
    //      if an expression is found.  If non-zero, then an entry must be made into
    //      the expression table, and the index of that expression is put in the 
    //      the igdat field of the microcode, and a expr flag is set to indicate that
    //      igdat contains an expression table index.  Note that this limits the 
    //      compiler to 32K expressions/pattern
    
    if (ui->expr)
        {
        cpm_ucode()->igdat = (WORD)pc_info->add_expr_to_table(ui->expr, sts);
        cpm_ucode()->expr = 1;
        }

#ifdef SPG_IMPLEMENTED
    PSYM_SPG_BLK      *spg;

    if (ui->spg_sym)
        {
        spg = (PSYM_SPG_BLK *)ui->spg_sym->val;
        spg->inc_use();
        }
#endif
    for (cd = cd_ll->iterate(); cd; cd = cd_ll->next())
        {
        switch (cd->ucode)
            {
            case SSD_VECTOR_TYP:
            case SPGS_UCODE_TYP:
            case SPGR_UCODE_TYP:
            case CPM_UCODE_TYP:
                break;
                
            case VMS8_UCODE_TYP:
                vms8_ucode(cd->dev_num)->use(cd->dev_num, sts);
                break;

            case VMS20_UCODE_TYP:
                vms20_ucode(cd->dev_num)->use(cd->dev_num, sts);
                break;

            default:
                printf ("ILLEGAL ucode type found\n");
                break;
            }   
        }
    }
 
/*-h-   VOID CPM_VECTOR::use_err (stmt, sts) 
 * 
 *      PAT_STMT        *stmt       - associated stmt 
 *      STS             &sts        - returned status 
 * 
 *      The only use error that can occur in cpm_vector is a previously  
 *      defined label.  The difficulty is that the label name is not stored 
 *      in pdata.  To regenerate the label name we reparse the line and pull 
 *      the name out of the use info.   
 * 
 *      Since this routine is not supposed to be called unless there is known 
 *      to be a use error, we don't have to check to insure that the label is 
 *      really already declared.  We also don't check to insure that there  
 *      really is a label on this line.
 */ 
 
VOID CPM_VECTOR::use_err (PAT_STMT *stmt, STS &sts) 
{ 
    VOID     *use_info; 
    PAT_DATA *err_data;

    err_data = stmt->parse (use_info, sts);
    pc_info->declare_label (((CPM_VECT_USE_INFO *)use_info)->cpm_vect_label,
                            CPM_LTYPE, sts);
    delete err_data;
} 

/*-h- VOID CPM_VECTOR::unuse (PAT_STMT *s)
 * 
 *      PAT_STMT        *s      - cpm vector statement (unused here)
 *
 *  Unuse method for the CPM_VECTOR class.  
 *
 *      - Undeclares cpm ucode labels defined in the vector.
 *      -
 */

VOID CPM_VECTOR::unuse (PAT_STMT *)
    {
    UCODE_DATA_LL   *cd_ll = pc_info->ucode_def();
    UCODE_DATA      *cd;
    WORD             ob_idx;
    WORD             ib_idx; 
    WORD             mb_idx; 
    BLK_ENTRY       *mbe;
    BLK_ENTRY       *ibe;
    PSYM_DSP        *ob_sym = 0;
    PSYM_DSP        *mb_sym = 0;
    PSYM            *sym = 0;
    PSYM            *osym = 0;
    WORD             wca_val;
    WORD             oblk_size = 0;

    cd = cd_ll->iterate();
    do
        {
        switch (cd->ucode)
            {
            case CPM_UCODE_TYP:
                if ((wca_val = (WORD)(cpm_ucode()->wca_cpa)))
                    pc_info->get_wcm_table()->unuse(wca_val, cpm_ucode()->is_shd());

                //  If the microcode expr flag is set then the igdat field of the 
                //  microcode contains the index into the expression table of the
                //  expression to delete.

                if (cpm_ucode()->expr)
                    pc_info->free_expr(cpm_ucode()->igdat);

                break;
                
            case VMS8_UCODE_TYP:
                if(debug_sq && !cmf_test)
                    printf("Unuse VMS8 %d\n", cd->dev_num);

                if ((mb_idx = vms8_ucode(cd->dev_num)->meas_adr()))
                    {
                    if ((mbe = vms8m[mb_idx]))
                        {
                        pc_info->dec_8mblk_use (cd->dev_num, mb_idx);

                        if ((sym = mbe->sym()))
                            {
                            if ((mb_sym = (PSYM_DSP *)sym->val))
                                {
                                if ((ob_idx = ib_idx = mb_sym->input_blk_no()))
                                    {
                                    if ((ibe = vms8i[ib_idx]))
                                        {
                                        pc_info->dec_8iblk_use (cd->dev_num, ib_idx);
                                        }   
                                    }
                                }
                            }
                        }
                    }
                if(debug_sq && !cmf_test)
                    printf("\n");
                break;

            case VMS20_UCODE_TYP:
                if(debug_sq && !cmf_test)
                    printf("Unuse VMS20 %d\n", cd->dev_num);

                if ((ob_idx = ib_idx = vms20_ucode(cd->dev_num)->input_adr()))
                    {
                    if ((ibe = vms20i[ib_idx]))
                        {
                        pc_info->dec_20iblk_use (cd->dev_num, ib_idx);
                        }   
                    }
                if(debug_sq && !cmf_test)
                    printf("\n");
                break;

            case SPGS_UCODE_TYP:
                break;

            case SPGR_UCODE_TYP:
                break;

            case SSD_VECTOR_TYP:
                break;

            default:
                printf ("ILLEGAL ucode type found\n");
                break;
            }   
        } while ((cd = cd_ll->next()));
    }

/*-h-   VOID CPM_VECTOR::resize_use (dsize, old_heap, old_size, new_heap, new_size)
 *
 *      INT         dsize           - size of varying data without use set (words)
 *      S_HEAP      *old_heap       - heap from which current varying data
 *                                    is allocated
 *      INT         old_size        - old size (words) of varying data area
 *      S_HEAP      *new_heap       - heap from which new varying data should
 *                                    be allocated
 *      INT         new_size        - new size (words) of varying data area
 *
 *      resize_use allocates a new varying data area for the vector with the
 *      new size.  It is called when the size of the use set is increased.  The
 *      contents of the current varying data area are copied into the new one and
 *      the new bytes in the use set are zeroed out
 * 
 *      Note that the internal structure of sets requires some special effort 
 *      when making the copy.  When a set is grown in size, it grows at the 
 *      lower addresses not at the upper addresses. Thus, the current set must 
 *      be copied to the end of the new data area and the bytes between the rest 
 *      of the data and the set must be zeroed out.
 * 
 *      If there is currently no varying data element for this vector, the 
 *      call does nothing
 */

VOID CPM_VECTOR::resize_use (INT dsize, S_HEAP *old_heap, INT old_size,  
                             S_HEAP *new_heap, INT new_size)
{
    if (!data) 
        return;

    WORD    *ndata = (WORD *) new_heap->malloc (new_size * sizeof (WORD));

  //copy the data
    memcpy (ndata, data, dsize * sizeof (WORD)); 

  //copy the set to the end of the new area
    memcpy (ndata + dsize + (new_size - old_size), data + dsize,  
            (old_size - dsize) * sizeof (WORD)); 
    
  //zero out the beginning of the set 
    memset (ndata + dsize, 0, (new_size - old_size) * sizeof (WORD));

    STS sts;
    old_heap->free (data, sts);
    data = ndata;
}

/*-h- LCOUNT CPM_VECTOR::object_file_mcode (STRM &obj, STS & sts)
 *
 *  F_STRM   & obj      - file to write into
 *  STS      & sts      - returned status
 *  
 *  Writes cpm vector microcode into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT CPM_VECTOR::object_file_mcode (STRM &obj, STS & sts)
    {
    return(cpm_ucode_d.object_file_mcode(obj,sts));
    }

/*-h- LCOUNT CPM_VECTOR::object_file_data (INT offset, INT entry_size, STRM &obj, STS & sts)
 *
 *  INT      offset     - offset in the data portion of the vector
 *  INT      entry_size - number of bytes to write.
 *  F_STRM   & obj      - file to write into
 *  STS      & sts      - returned status
 *  
 *  Writes various cpm vectors' data into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT CPM_VECTOR::object_file_data(INT offset, INT entry_size, STRM &obj, STS & sts)
    {                                 
    WORD *data_ptr = data + offset ;
    if (!data)
        return 0;

    obj.write(data_ptr, entry_size , sts);
    if(!sts.ok())
        return(0);

    return(entry_size);
    }

/*-h- VOID CPM_VECTOR::del_chrs  (COUNT skip, WORD del)
 *
 *  Use method for the CPM_VECTOR class.  
 *
 *      - Deletes del characters after skip non-space chars
 *      -
 */

VOID CPM_VECTOR::del_chrs (TEXT *txt, WORD skip, WORD del)
    {
    COUNT   del_pos;

    if ((del_pos = skip_char_nsp (txt, skip + 1)))
        del_char_nsp (txt, del_pos, del); 
    }
///////////////////////////////////////////////////////////////////////////////////////// 
///////////////////////////////////////////////////////////////////////////////////////// 
/////////     THE FOLLOWING CODE COULD [SHOULD] GO INTO SSD.CXX              //////////// 
///////////////////////////////////////////////////////////////////////////////////////// 
///////////////////////////////////////////////////////////////////////////////////////// 
/*-h- VOID PAT_SSD_BLK::print(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *  
 *      Prints the info about a ssd learn block definition
 */

VOID PAT_SSD_BLK::print(STRM &strm, STS &)
    {                           
    strm.printf("SSD Learn Block Definition: %s[%d]\n", name, dim);
    }


/*-h- VOID PAT_SSD_BLK::parse(PAT_STYPE clev, VOID *&, STS &sts)
 *
 *      PAT_STYPE  clev           - the scope of this statement.
 *
 *      VOID *&                   - data required by the use() method for this
 *                                   statement that is not contained in the class.
 *                                  (not used)
 *
 *      STS        &sts           - returned status 
 *
 *      Parses 'define dp ssd learn block <name>[<dim>]' statement.
 *      Looks up the name of the block in the common symbol
 *      table for the pattern. The beginning of the statement 
 *      'define dp ssd ' is assummed
 *      to have been already read. 
 *
 *      The syntax of the stetement:
 *
 *      define dp ssd learn block <name>[<dim>] 
 *
 *      <dim>        => positive integer
 *      <name>       => any id
 */

VOID PAT_SSD_BLK::parse (PAT_STYPE  clev, VOID *&, STS &sts)
    {                          
    PSYM_CONST  *term  = NULL;   
    // check the scope
    if((clev != NEW_MODULE_SCOPE) && (clev != PAT_START_STMT) && 
       (clev != PAT_MOD_STMT) && (clev != PAT_SCOPE_STMT))
        {
        sts.error(BAD_STMT_POSITION, "Wrong statement place in module");
        return;
        }

    // get the word 'block'
    if(!pat_need_id("block",sts))
        return;

    if(!pat_need(L_IDENT,sts))
        return;

    strcpy(name, curval.vals.id);

    // check for dimension of output block
    if (!(dim = pat_get_dimension(sts)))
        dim = 1;
    if(!sts.ok())
        return;
    } 
/*-h- VOID PAT_SSD_BLK::use(VOID *&, STS &sts)
 *                                           
 *      WORD       &dim           - Declared dimension for the learn block
 *      STS        &sts           - returned status 
 *      
 *      Creates entry in the pattern symbol table for ssd blocks declared in the 
 *      'define dp ssd <n> learn block...' statement.
 */

VOID PAT_SSD_BLK::use(VOID *&, STS &sts)
    {                           
    PSYM            *sym;
    LCOUNT           b_index;
    SSD_BLK_ENTRY   *ob_entry;
    BLK_ENTRY_TBL   *obet = &ssdo;

    //assume good status 
    use_sts.clear();
  
    // declare symbol for ssd block

    sym = pc_info->declare_sym(name, sts);
    if (!sts.ok()) 
        return;

    // assign the value to symbol in the table

    PSYM_SSD_BLK *psym = new PSYM_SSD_BLK (pat_buff->pat_no(), (WORD)dim);
    sym->val = psym; 
    ssd_sym = psym;

    // Create the block entry

    b_index = obet->alloc(sts); 
    if (!sts.ok())
        return;

    pc_info->ssd_add_blk((WORD)b_index);  // Add to pattern specific list of indices

    ob_entry = new SSD_BLK_ENTRY;
    obet->set(b_index, ob_entry, sts);
    if (!sts.ok())
        {
        delete ob_entry;
        sts.clear();
        obet->free(b_index, sts);  
        return;
        }
    psym->index((WORD) b_index);
    ob_entry->sym(sym);                             // Set sym ptr in table

    if(debug_sq && !cmf_test)
        {
        printf("SSD Learn Entry created: SYMBOL %s [%04X] OBLK # %d [%04X] SIZE: %d  BLK_ENTRY ADDR: %04X\n",
                sym->name(), (unsigned int)sym, (int)b_index, (unsigned int)b_index, (int)dim, (unsigned int)ob_entry);
        }
//export the function to cadence 
    //pc_info->export_sym_to_cadence (sym);

    if (!sts.ok()) 
        use_sts.set (sts);
    }
/*-h- VOID PAT_SSD_BLK::unuse(PAT_STMT *)
 *                                           
 *      Deletes the entry in the pattern symbol table for ssd blocks declared in the 
 *      'define dp ssd <n> learn block...' statement.
 */

VOID PAT_SSD_BLK::unuse(PAT_STMT *)
    {                           
    PSYM_SSD_BLK    *psym = ssd_sym;
    WORD            idx;
    BLK_ENTRY       *obe;
    BLK_ENTRY_TBL   *obet = &ssdo;

    if (psym)
        {
        if (dim)   
            {
            dim = 0;
            }
        idx = psym->index();
        obe = (*obet)[idx];
        if (!cmf_test && debug_sq)
            printf("DEALLOCATING SSD OBLK # %d BLK_ENTRY ADDR %04X\n", idx, (unsigned int)obe);
    
        pc_info->ssd_del_blk(idx);  // delete from pattern specific list of indices
        delete obe;
        STS sts;
        obet->free(idx, sts);
        }
    }
/*-h- BOOL PAT_SSD_BLK::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_SSD_BLK structure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_SSD_BLK_STMT type, then that 
 *  pdata and current pat_ssd_blk have the same data.  They 
 *  are defined to have the same data if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_SSD_BLK::operator==(PAT_DATA &pdata)
    {
    PAT_SSD_BLK   *pd = (PAT_SSD_BLK *) &pdata;
    
    //check the type of pdata
    if(pdata.stype() != DEF_SSD_BLK_STMT)
        return(NO);
        
    //check dimension of output block
    if(dim != pd->dim)
        return(NO);
          
    //check the ucode_data
    if(pd->ucode_data) 
        return(NO);
    
    return(YES);
    }

    

