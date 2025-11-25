/* 
 *  psym_table.cxx  --  pattern symbol table 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.  
 *  02-02093    alb     added dump
 *  08-Mar-92   JHP     changed name from psym_tbl to psym_table so that it 
 *                      wouldn't conflict with the tbl class
 *  15-Feb-91   JHP     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/psym_table.hxx"

/*-h-   PSYM *PSYM_TABLE::decl (name) 
 * 
 *      TEXT        *name       - name of symbol to declare
 * 
 *      declare creates a symbol with name and adds it to the symbol table 
 *      if name already existed it will return the current symbol.  The caller 
 *      must check the DECL_DEFINED bit to determine if the symbol is already 
 *      declared.
 */ 
 
PSYM *PSYM_TABLE::decl (TEXT *name) 
{ 
  //create the symbol to add to the table
    PSYM *psym = new PSYM (name);
 
  //add the symbol 
    PSYM *nsym = add (name, psym); 
 
  //if we found a current symbol, throw away the one we allocated
    if (nsym != psym) 
        delete psym; 
 
  //return the symbol 
    return (nsym); 
} 


/*-h-   void dump ()
 * 
 *  Dumps contents of symbol table to stdout.
 */

VOID PSYM_TABLE::dump (VOID)
    {
    printf ("dumping table %0x\n", (unsigned int)this);
    for (PSYM *psym = iterate(); psym; psym = next())
        printf ("  %0x %s\n", (unsigned int)psym, psym->name()); 
    printf ("\n");
    }













































           
