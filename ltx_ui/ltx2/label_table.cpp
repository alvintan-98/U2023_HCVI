/* 
 *  label_table.cxx  --  label table routines 
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  01-Apr-93   JHP     Changed the writing of label tables to include the  
 *                      maximum label index as well as the number of entries
 *  09-Mar-92   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
 
#include "include/label_table.hxx" 
#include "include/object_file.hxx" 
#include "include/obj_record_type.h"

/*-h-   VOID LABEL_TABLE::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps the label table to the specified strm 
 */ 
 
VOID LABEL_TABLE::dump (STRM &strm) 
{ 
    INT         i; 
    PSYM_LABEL  *label;
     
    for (i = 0; i <= max_alloc(); i++) 
        { 
        label = operator[] (i); 
        if (label) 
            strm.printf ("%3d: %s\n", i, label->decl_txt()); 
        } 
 
} 
 
/*-h-   VOID LABEL_TABLE::write (STRM &obj, STS &sts)
 *
 *      STRM   &obj             - strm to write to
 *      STS    &sts             - returned status
 *   
 *      Writes into object file the label table             
 *      See include/object_file.hxx for the records' format 
 */

VOID LABEL_TABLE::write (STRM &obj, STS &sts)
{
    LCOUNT          index, len; 
    LBL_TBL_HDR     hdr; 

  //determine the number of labels in the table 
    hdr.num_labels = num_alloc();
    hdr.max_lbl_index = max_alloc(); 

  //calculate the total length of the table
    len = sizeof (LBL_OBJ_ENTRY) * hdr.num_labels + sizeof (LBL_TBL_HDR);
    
  //write the record header
    REC_HEADER_CXX  rec_hdr (LBL_TBL_TYPE_REC, len);
    rec_hdr.write (obj, sts); 
    if (!sts.ok()) return;

  //write the label table header 
    obj.write (&hdr, sizeof (hdr), sts); 
    if (!sts.ok()) return;

  //write the label table entries
    for(index = 0; index <= max_alloc(); index++)
        {
        PSYM_LABEL *psym_label = operator[] (index);
        if (psym_label) 
            {
            psym_label->object_file_entry (obj, sts);
            if (!sts.ok()) return;
            }
        }
 
  //mark the table as loaded
    modified = NO; 

    return;
}

/*-h-   VOID LABEL_TABLE::incr_load (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      incr_load() loads any changes that have been made to the label table 
 *      since it was last loaded.  If no changes have been made, nothing is 
 *      written.  If any changes have been made, the entire table is reloaded. 
 * 
 *      If desired, this could be optimized to load only the modified labels 
 *      rather than the entire table. 
 */ 
 
VOID LABEL_TABLE::incr_load (STRM &strm, STS &sts) 
{ 
    if (modified) 
        write (strm, sts); 
 
}
