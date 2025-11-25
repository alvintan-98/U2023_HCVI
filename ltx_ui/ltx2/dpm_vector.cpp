/* DPM_VECTOR.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 * 
 *  98-06-30    jhj     SPR 10800:
 *                        DPM_VECTOR::parse (PAT_STYPE, VOID*&, STS&):
 *                          Removed newline from error messages.
 *                        DPM_VECTOR::use_err (PAT_STMT*, STS&):
 *                          Changed to delete returned data from stmt->parse()
 *                          to eliminate memory leak.
 *                          Changed to call pc_info->declare_label() to return
 *                          a more specific error message.
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
 *  08-03-94    Ken     Explicitly cast the arguments to get_dpm_data
 *  08-17-93    alb     object_file_data: check for null data pointer before
 *                      calling F_STRM::write
 *  07-29-93    jhp     changed unuse() to no longer check for a valid pattern
 *                      header.  unuse() must work in this situation
 *  07-28-93    Ken     Now handle the case when no formats are used in vectors.
 *  07-10-93    JHP     Changed DPM_VECTOR constructor to initialize debug_ucode_d
 *                      and label_d to 0.  Changed the calculation of the number of
 *                      words required to store x pins of data to (x + 15) >> 4
 *  03-04-93    Ken     Moved expression table handling to use/unuse instead of parse
 *  12-16-91    JHP     Changed f_strm to strm
 *  12-13-91    Ken     Fixed problem so that count labels could be declared 
 *  10-29-91    JHP     Added use_err()
 *  09-23-91    JHP     Added PAT_STMT parameter to unuse() (because there is 
 *                      no other way to find the statement from PAT_DATA)
 *  09-03-91    EYM     Added object_file_data() and object_file_mcode() methods to DPM_VECTOR
 *  08-23-91    Ken     Now set the label index in the DPM_VECTOR struct
 *  08-16-91    Ken     Do not call unuse_fmt if index wcm index is 0
 *  08-15-91    Ken     Created real DPM compilation
 *                                      
 *                                      
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/symbol.h"
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/psym_dsp.hxx"
#include "include/wcm.hxx"
#include "include/lbl_term.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/dpm_vector.hxx"
#include "include/sts.hxx"
#include "include/spg.hxx"
#include "include/pat_stmt.hxx"

IMPORT (main)        BOOL            debug_sq;

extern "C" {
IMPORT (subs)        BOOL            found(LEX_VAL t);
IMPORT (subs)        COUNT           next_pos();
IMPORT (subs)        BOOL            found_id(const char *id);
}
            
/*-h-    CONSTRUCTOR DPM_VECTOR::DPM_VECTOR (INT data_sz) 
 * 
 *      INT     data_sz         - Size of the varying data area in the vector class
 * 
 *      The constructor allcoates a section of memory for the varying data
 *      area and initializes the area to all zeros.
 * 
 */ 
CONSTRUCTOR DPM_VECTOR::DPM_VECTOR(INT data_sz)
    {
    if (data_sz)
        {
        data = (WORD *) pc_info->dpm_vd_heap().malloc (data_sz * sizeof (WORD));

        // initialize the use set to be empty
        memset (data + pc_info->dpm_offset_use(), 0, pc_info->dpm_use_size());
        }
    else
        data = NULL;
    label_d = 0;
    debug_ucode_d = 0;
    }
/*-h-   DESTRUCTOR DPM_VECTOR::~DPM_VECTOR()
 *
 *      releases all of the memory allocated for dpm vector
 */

DESTRUCTOR DPM_VECTOR::~DPM_VECTOR()
    {
    STS sts;
    pc_info->dpm_vd_heap().free (data, sts);
    data = NULL;
}

/*-h-VOID DPM_VECTOR::print (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Print does a dump of the data associated with a DPM vector.
 *      The information printed is:
 *          - List of channels defined for vector
 *          - Raw vector data for a & b
 *          - dump of each individual ucode field
 *
 */
VOID DPM_VECTOR::print (STRM &strm, STS &sts)
    {
    strm.printf ("\nDPM Vector\t---------- DPM_VECTOR::print --------------------------------\n ");
    print_data_a(strm, sts);
    print_data_b(strm, sts);

    dpm_ucode_d.print(strm, sts);
    strm.printf("\n");
    }

/*-h-VOID DPM_VECTOR::print_data_a (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Prints the raw vector data for the A side of the pins
 *
 */
VOID DPM_VECTOR::print_data_a (STRM &strm, STS &)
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
/*-h-VOID DPM_VECTOR::print_data_b (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Prints the raw vector data for the B side of the pins
 *
 */
VOID DPM_VECTOR::print_data_b (STRM &strm, STS &)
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

/*-h-   WORD *DPM_VECTOR::use_set (len)
 *
 *      INT     &len        - returned length of the set in bits
 *
 *      use_set() returns a pointer to the array of words that contains the
 *      use set for this vector.  The array and the length are in the format
 *      expected by the KSET constructor so that KSET methods can be used to
 *      manipulate the array
 */

WORD *DPM_VECTOR::use_set (INT &len)
{
  //if no data area, there can be no use set
    if (!data)
        {
        len = 0;
        return (NULL);
        }

    len = pc_info->dpm_use_size() * 8;
    if (len)
        return (data + pc_info->dpm_offset_use());
    else /* zero sized set */
        return (NULL);
}

/*-h- VOID DPM_VECTOR::parse (PAT_STYPE , VOID *&use_info, STS &sts)
 *
 *  Parse method for the DPM_VECTOR class.  
 *
 *      - Declares static DPM_VECT_USE_INFO to be passed around in use_info
 *      - Calls get_dpm_data() to parse the vector data 
 *      - Depending on the define hdr format, it will:
 *            Parse the DPM ucode
 *            Parse the VMS8/20 ucode
 *            Parse the SPGR/S ucode
 *      - Currently prints debugging info that needs to be deleted. 
 */

VOID DPM_VECTOR::parse (PAT_STYPE , VOID *&use_info, STS &sts)
    {
    static DPM_VECT_USE_INFO v_use_info;


    UCODE_DATA_LL *cd_ll = pc_info->ucode_def();
    UCODE_DATA  *cd;

  //if no pattern header -- error and exit
    if (!pc_info->hdr_defined())
        {
        sts.error (STS_ERROR, "No valid pattern header");
        return;
        }

    use_info = (VOID *)&v_use_info;
    v_use_info.label[0] = 0;
    v_use_info.wcm_list[0] = 0;

    if (!cd_ll)
        {
        sts.error (STS_ERROR, "No valid pattern header");
        return;
        }

    get_dpm_data(this, (DPM_VECT_USE_INFO *)&v_use_info, sts);
    if (!sts.ok())
        return;

    cd = cd_ll->iterate();

    label_d = 0;

    dpm_ucode_d.get_ucode((VOID *)&v_use_info, sts);
    if (!sts.ok())
        return;

    if (debug_sq)
        {
        printf ("Data from use_info for DPM_VECT:\n");
        if (!(v_use_info.label[0]))
            printf ("\tNo label defined\n");
        else   
            printf ("\tLabel %s defined.\n", v_use_info.label);
        }
    }
/*-h- VOID DPM_VECTOR::use (VOID *&use_info, STS &sts)
 *
 *  Use method for the DPM_VECTOR class.  
 *
 *      - Declares dpm ucode labels defined in the vector.
 *      -
 */

VOID DPM_VECTOR::use (VOID *&use_info, STS &sts)
    {
    PSYM              *sym;
    DPM_VECT_USE_INFO *ui;

    ui = (DPM_VECT_USE_INFO *)use_info;

    if (ui->byte_size)  // If we've used formats
        dpm_ucode()->wca = pc_info->get_wcm_table()->use_fmt(ui->wcm_list, 
                 ui->byte_size, dpm_ucode()->is_shd());

    if (ui->type != NO_LTYPE)    // Do we have a label definition?
        {
        sym = pc_info->declare_label(ui->label, ui->type, sts);
        if (!sts.ok())
            return;
        label_d = ((PSYM_LABEL *)sym->val)->lbl_index();
        }
    }

/*-h-   VOID DPM_VECTOR::use_err (stmt, sts) 
 * 
 *      PAT_STMT        *stmt       - associated stmt 
 *      STS             &sts        - returned status 
 * 
 *      The only use error that can occur in dpm_vector is a previously  
 *      defined label.  The difficulty is that the label name is not stored 
 *      in pdata.  To regenerate the label name we reparse the line and pull 
 *      the name out of the use info.   
 * 
 *      Since this routine is not supposed to be called unless there is known 
 *      to be a use error, we don't have to check to insure that the label is 
 *      really already declared.  We also don't check to insure that there  
 *      really is a label on this line.
 */ 
 
VOID DPM_VECTOR::use_err (PAT_STMT *stmt, STS &sts) 
{ 
    VOID     *use_info; 
    PAT_DATA *l_data;

    l_data = stmt->parse (use_info, sts);
    pc_info->declare_label (((DPM_VECT_USE_INFO *)use_info)->label,
                            DPM_LTYPE, sts);
    delete l_data;
} 

/*-h- VOID DPM_VECTOR::unuse (PAT_STMT *s)
 * 
 *      PAT_STMT        *s      - dpm vector statement (unused here)
 *
 *  Unuse method for the DPM_VECTOR class.  
 *
 *      - Undeclares dpm ucode labels defined in the vector.
 *      -
 */

VOID DPM_VECTOR::unuse (PAT_STMT *)
    {
    WORD    wca_val;

    if ((wca_val = (WORD)(dpm_ucode()->wca)))
        pc_info->get_wcm_table()->unuse(wca_val, dpm_ucode()->is_shd());

//----- THERE ARE NO LONGER EXPRESSIONS IN DPM   REMOVE THE FOLLOWING CODE AT SOME POINT
//
//    if ((dpm_ucode()->expr_offset) && (dpm_ucode()->label_ref == 0))
//        pc_info->free_expr(dpm_ucode()->expr_offset);


    }
/*-h-   VOID DPM_VECTOR::resize_use (dsize, old_heap, old_size, new_heap, new_size)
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

VOID DPM_VECTOR::resize_use (INT dsize, S_HEAP *old_heap, INT old_size,  
                             S_HEAP *new_heap, INT new_size)
{
    if (!data) 
        return;
    STS sts;
    
    WORD    *ndata = (WORD *) new_heap->malloc (new_size * sizeof (WORD));

  //copy the data
    memcpy (ndata, data, dsize * sizeof (WORD)); 

  //copy the set to the end of the new area
    memcpy (ndata + dsize + (new_size - old_size), data + dsize,  
            (old_size - dsize) * sizeof (WORD)); 
    
  //zero out the beginning of the set 
    memset (ndata + dsize, 0, (new_size - old_size) * sizeof (WORD));

    old_heap->free (data, sts);
    data = ndata;
}

//BOOL DPM_VECTOR::operator==(PAT_DATA & /*pdata*/)
//    {
//    return(NO);
//    }

/*-h- LCOUNT DPM_VECTOR::object_file_data(INT offset,INT entry_size, STRM &obj, STS & sts)
 *
 *  PAT_INFO *pat_buff  - pointer to pattern for this vector
 *  BOOL      side      - YES = data_a, NO = data_b
 *  STRM     & obj      - file to write into
 *  STS      & sts      - returned status
 *  
 *  Writes dpm vector data side A or B into stream file 'obj'.
 *  Returns the number of bytes written
 */

LCOUNT DPM_VECTOR::object_file_data (INT offset,INT entry_size, STRM &obj, STS & sts)
    {
    WORD *data_ptr = data + offset ;
    if (!data)   // happens when every vector in error since header in error
        return 0;

    obj.write(data_ptr, entry_size , sts);
    if(!sts.ok())
        return(0);

    return(entry_size);
    }

/*-h- LCOUNT DPM_VECTOR::object_file_mcode (STRM &obj, STS & sts)
 *
 *  STRM     & obj      - file to write into
 *  STS      & sts      - returned status
 *  
 *  Writes dpm vector microcode into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT DPM_VECTOR::object_file_mcode (STRM &obj, STS & sts)
    {
    return(dpm_ucode_d.object_file_mcode(obj,sts));
    }


