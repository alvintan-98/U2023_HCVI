/* 
 *  dsp_func.cxx  --  dsp declaration routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  13-Jun-91   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 

//#include "include/cmanag.h"
//#include "include/util.h"
//#include "include/dp_pattern.h"

#include "include/dsp_func.hxx" 
#include "include/pat_info.hxx"
 
/*-h-   TEXT *DSP_FUNC::decl_txt () 
 * 
 *      Returns a short (one line) description of the declaration 
 */ 
 
TEXT *DSP_FUNC::decl_txt() 
{ 
    static TEXT dtxt[100]; 
 
    sprintf (dtxt, "dsp function %s %s", name(), flag_txt()); 
    return (dtxt); 
} 
 
/*-h-   DECL *DSP_FUNC::find_decl (l_pc_info) 
 * 
 *      PAT_INFO        *l_pc_info        - pattern (or module) in which to look 
 *                                        for dsp 
 * 
 *      Looks up this dsp in the specified pattern. 
 */ 
 
DECL *DSP_FUNC::find_decl (PAT_INFO *l_pc_info)
{ 
    return (l_pc_info->find_dsp (dsp_name));  
}
