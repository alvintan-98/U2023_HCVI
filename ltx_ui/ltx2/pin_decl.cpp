/* 
 *  pin_decl.cxx  --  pin (channel) declaration routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  07-20-93    Ken     Added find_import_decl method
 *  30-Jun-91   JHP     Added find_decl()
 *  01-Jun-91   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 

#include "include/cmanag.h"
#include "include/util.h"
#include "include/dp_pattern.h"

#include "include/pin_tbl.hxx" 
#include "include/pat_info.hxx"
#include "include/pmod_buff.hxx"
 
/*-h-   TEXT *PIN_DECL::mame() 
 * 
 *      Returns the name of the pin declaration (the channel number)
 */ 
 
TEXT *PIN_DECL::name() 
{ 
    static TEXT nm[20]; 

    sprintf (nm, "%d", pin_no);
    return (nm); 
} 
 
/*-h-   TEXT *PIN_DECL::decl_txt () 
 * 
 *      Returns a short (one line) description of the declaration 
 */ 
 
TEXT *PIN_DECL::decl_txt() 
{ 
    static TEXT dtxt[100]; 
 
    sprintf (dtxt, "channel %s (%02X %c %c %d) %s", name(), cflags,  
                    const_fmt1 ? const_fmt1 : '_',  
                    const_fmt2 ? const_fmt2 : '_', cols, flag_txt());
    return (dtxt); 
} 
 
/*-h-   DECL *PIN_DECL::find_decl (pc_info) 
 * 
 *      PAT_INFO        *pc_info        - pattern (or module) in which to look 
 *                                        for pin 
 * 
 *      Looks up this pin in the specified pattern. 
 */ 
 
DECL *PIN_DECL::find_decl (PAT_INFO *pc_info_arg)
{ 
    return (pc_info_arg->find_pin (pin_no));  
}

/*-h-   DECL *PIN_DECL::find_import_decl (PMOD_BUFF *mbuff)
 * 
 *      PMOD_BUFF        *mbuff          - module in which to look for decl 
 * 
 *      find_decl looks for a pin with the same number as this one in the 
 *      specified modules' import table. It returns a pointer to the pin
 *      or NULL if it can't find it.
 */ 
 
DECL *PIN_DECL::find_import_decl (PMOD_BUFF *mbuff)
{ 
    return (mbuff->lookup_import_pin (pin_no));
}


