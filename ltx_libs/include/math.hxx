/* 
 *  math.hxx  --  general purpose math routines (not a class) 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  22-Dec-93   alski   Removing btow since it should be defined in sys/types.h.
 *  17-Dec-91   judd    ANSI Task Force: one definition of 'walign'
 *                          is now in 'ltx_std.h'.
 *  10-31-91    EYM     Changed '#ifndef util_h ' to '#ifndef UTIL_H'
 *  06-Sep-91   JHP     Removed all abs routines, others can be found in  
 *                      <math.h>
 *  06-Sep-91   sherryl took out abs routines for LCOUNT and DOUBLE
 *                      as they were conflicting with <math.h> int and double
 *  30-Aug-91   JHP     Added util_h #ifdef and set_bit() routines
 *  02-Aug-91   JHP     Added abs() routines
 *  06-Mar-91   JHP     Created 
 */

#ifndef MATH_HXX 
#define MATH_HXX 
#include "ltx_std.h"

// util.h defines these as macros 

//#ifndef util_h 
#ifndef UTIL_H 

/*-h-   LWORD walign (num) 
 * 
 *      LWORD       num     - number to word align 
 * 
 *      Walign word aligns num.  This simply implies returning 
 *      the next even number if num is odd 
 */ 
#ifndef walign
inline LWORD walign (LWORD num)      
    { 
    return (((num) + 1) & ~1); 
    }
#endif /* walign */

#ifdef OBSOLETE
/*-h-   LWORD btow (byt) 
 * 
 *      LWORD       byt     - number of bytes to change to words 
 * 
 *      Btow changes a byte count into a word count rounding up if 
 *      the count is odd. 
 */ 
 
inline LWORD btow (LWORD byt)      
    { 
    return (((byt) + 1) >> 1); 
    }
#endif // OBSOLETE

/*-h-   LWORD bit_to_word (bits) 
 * 
 *      LWORD       bits        - number of bits to change to words 
 * 
 *      Bit_to_word changes a bit count into a word count. 
 */ 
 
inline LWORD bit_to_word (LWORD bits)  
    { 
    return (((bits) + 15) / 16); 
    } 
 
#endif 

/*-h-   VOID set_bit (WORD &flags, WORD mask, BOOL on) 
 * 
 *      WORD        &flags      - flag word to set bit in 
 *      WORD        mask        - mask of bit to set 
 *      BOOL        on          - YES if bit should be set, NO if it should 
 *                                be turned off 
 * 
 *      sets the specified bit(s) in flags according to 'on' 
 */
 
inline VOID set_bit (WORD &flags, WORD mask, BOOL on) 
{ 
    if (on) 
        flags |= mask; 
    else 
        flags = (WORD) (flags & ~mask); 
} 

/*-h-   VOID set_bit (LWORD &flags, LWORD mask, BOOL on) 
 * 
 *      LWORD       &flags      - flag word to set bit in 
 *      LWORD       mask        - mask of bit to set 
 *      BOOL        on          - YES if bit should be set, NO if it should 
 *                                be turned off 
 * 
 *      sets the specified bit(s) in flags according to 'on' 
 */
 
inline VOID set_bit (LWORD &flags, LWORD mask, BOOL on) 
{ 
    if (on) 
        flags |= mask; 
    else 
        flags &= ~mask; 
} 

#endif 
