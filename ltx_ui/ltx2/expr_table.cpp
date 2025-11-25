/* 
 *  expr_table.cxx  --  expression table routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  10/26/93    Ken     Added initializing num_expr_elems in object header
 *  01-Apr-93   JHP     Changed writing of the expression table to include the 
 *  01-Apr-93   JHP     Changed writing of the expression table to include the 
 *                      maximum index as well as the current number of entries
 *  09-Mar-92   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
 
#include "include/expr_table.hxx" 
#include "include/indent_strm.hxx"
#include "include/object_file.hxx"

/*-h-   VOID EXPR_TABLE::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 *  
 *      dumps the expression table to the specified strm 
 */ 
 
VOID EXPR_TABLE::dump (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);
    INT         i; 
    E_REF_LIST  *e_list;
 
    for (i = 0; i <= max_alloc(); i++) 
        { 
        e_list = operator[] (i);
        if (e_list) 
            { 
            iout.printf ("Expression %d:\n", i);
            iout.push_indent();
            e_list->print (iout); 
            iout.pop_indent();
            } 
        }
 
}

/*-h-   VOID EXPR_TABLE::write (STRM &obj, STS &sts)
 *
 *      STRM   &obj             - strm to write into
 *      STS    &sts             - returned status
 *   
 *      Writes into strm the expression table .
 *      See include/object_file.hxx for the records' format 
 */

VOID EXPR_TABLE::write (STRM &obj, STS &sts)
{
    LCOUNT          i, index, len;
    EXPR_HEADER     expr_header;
    EXPR_TBL_HDR    hdr;

  //determine the number of expressions in the table
    hdr.num_expr = num_alloc();
    hdr.max_expr_index = max_alloc(); 
    hdr.num_expr_elem = num_expr_elem;

  //length of the record    
    len = sizeof (EXPR_TBL_HDR) + (sizeof(EXPR_HEADER) * hdr.num_expr)  
            + (sizeof (EXPR_OBJ_ENTRY) * num_expr_elem) ; 

  //write the record header
    REC_HEADER_CXX  rec_hdr (EXPR_TBL_TYPE_REC, len);
    rec_hdr.write (obj, sts); 
    if (!sts.ok()) return;

  //write the expression table hdr 
    obj.write (&hdr, sizeof (EXPR_TBL_HDR)); 
    if (!sts.ok()) return;

  //write each expression
    for(i = 0; i <= max_alloc(); i++)
        {
        E_REF_LIST *expr_list = operator[] (i); 
        if (expr_list) 
            {            
          //write the expression header
            expr_header.tbl_index = i;
            expr_header.num_elem = (WORD)expr_list->len();
            obj.write (&expr_header, sizeof(EXPR_HEADER), sts); 
            if (!sts.ok()) return;

          //write each expression element
            for(index = 0; index < expr_header.num_elem; index++) 
                (*expr_list)[index]->object_file_entry (obj, sts);
            }
        }
 
  //the expression table is now up to date
    modified = NO;
}                   

/*-h-   VOID EXPR_TABLE::incr_load (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      incr_load() loads any changes that have been made to the expression table 
 *      since it was last loaded.  If no changes have been made, nothing is 
 *      written.  If any changes have been made, the entire table is reloaded. 
 * 
 *      If desired, this could be optimized to load only the modified expressions 
 *      rather than the entire table. 
 */ 
 
VOID EXPR_TABLE::incr_load (STRM &strm, STS &sts) 
{ 
    if (modified) 
        write (strm, sts); 
 
}
