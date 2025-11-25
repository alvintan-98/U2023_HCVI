/* 
 *  fmt_tbl.cxx  --  format table routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *  12-May-94	bsa	Since characters are always signed we don't need
 *			to verify that the value is less than 128.  In fact,
 *			the gnu compiler is upset that you ask the question.
 *			Therefore, I removed the check.
 *  19-Feb-91   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/fmt_tbl.hxx" 
 
/*-h-   CONSTRUCTOR FMT_TBL::FMT_TBL() 
 * 
 *      Creates an empty format table 
 */ 
 
CONSTRUCTOR FMT_TBL::FMT_TBL() 
{
    FMT_DECL **p = arr;
    for (INT i = 128; --i >= 0; ) 
        *p++ = NULL; 
}

/*-h-   FMT_DECL *FMT_TBL::decl (fmt_ch) 
 * 
 *      TEXT        fmt_ch      - format character to declare 
 * 
 *      decl() tries to add the format character to the table.  If it already 
 *      exists, it returns the existing entry.  Otherwise it creates an entry, 
 *      adds it to the table, and returns it.  The caller must check the 
 *      DECL_DEFINED flag to determine if the fmt_ch was successfully declared 
 * 
 *      If fmt_ch is out of range, it returns NULL
 */ 
 
FMT_DECL *FMT_TBL::decl (TEXT fmt_ch) 
{ 
  //check for out of bounds format
    if (fmt_ch < 0)
        return (NULL);

  //if an entry does not yet exist, create one
    if (!arr[fmt_ch]) 
        arr[fmt_ch] = new FMT_DECL (fmt_ch); 

  //return the entry
    return (arr[fmt_ch]); 
} 
