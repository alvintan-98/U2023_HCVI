/* 
 *  pin_tbl.cxx  --  pin table routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  16-May-94	bsa	We go to a lot of trouble to declare WORD to be
 *			unsigned and then we are constantly checking to
 *			make sure it is not less than zero.  Well, the
 *			gnu compiler (rightly) points out that this is
 *			not possible.  Therefore, I have removed the
 *			check (in order to make the compiler happy).
 *  06-30-91    JHP     Removed lookup_pin, provided lookup() as an inline 
 *                       in include file
 *  06-01-91    JHP     Changed initialization of pin table from 128 elements 
 *                       to PIN_TABLE_SIZE
 *  05-02-91    EYM     Added lookup_pin() method
 *  03-18-91    Ken     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"

#include "include/pat_chan.hxx"
#include "include/pin_tbl.hxx" 
 
/*-h-   CONSTRUCTOR PIN_TBL::PIN_TBL() 
 * 
 *      Creates an empty pin table 
 */ 
 
CONSTRUCTOR PIN_TBL::PIN_TBL() 
    {
    PIN_DECL **p = arr;
    for (INT i = PIN_TABLE_SIZE; --i >= 0; ) 
        *p++ = NULL; 
    }

/*-h-   DESTRUCTOR PIN_DECL::~PIN_DECL()
 *
*/
DESTRUCTOR PIN_DECL::~PIN_DECL()
   {
   delete(ppf_a);
   delete(ppf_b);
   ppf_a = ppf_b = NULL;
   }

/*-h-   PIN_DECL *PIN_TBL::decl (pin_no) 
 * 
 *      WORD        pin_no      - pin number to declare 
 * 
 *      decl() tries to add the pin number to the table.  If it already 
 *      exists, it returns the existing entry.  Otherwise it creates an entry, 
 *      adds it to the table, and returns it.
 * 
 *      If pin_no is out of range, it returns NULL
 */ 
 
PIN_DECL *PIN_TBL::decl (WORD pin_no) 
    { 
  //check for out of bounds format
    if (pin_no >= PIN_TABLE_SIZE)
        return (NULL);

  //if an entry does not yet exist, create one
    if (!arr[pin_no]) 
        arr[pin_no] = new PIN_DECL(pin_no); 
        
  //return the entry
    return (arr[pin_no]); 
    } 


