/* 
 *  dsp_func.cxx  --  dsp functions symbol table 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  03-May-91   EYM     Created 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/dsp_func.hxx"

/*-h-   DSP_FUNC *DSP_FUNC_TBL::decl (name, f_info) 
 * 
 *      TEXT           *name   - name of dsp function to declare
 *      FCT_INFO  *f_info  - pointer to function information    
 * 
 *      declare creates a symbol with name and adds it to the dsp functions symbol table 
 *      if name already existed it will return the current symbol.  The caller 
 *      must check the DECL_DEFINED bit to determine if the symbol is already 
 *      declared.
 */ 
 
DSP_FUNC *DSP_FUNC_TBL::decl (TEXT *name) 
{ 
  //create the symbol to add to the table
    DSP_FUNC *dsp_sym = new DSP_FUNC (name);
 
  //add the symbol 
    DSP_FUNC *ndsp = add (name, dsp_sym); 
 
  //if we found a current symbol, throw away the one we allocated
    if (ndsp != dsp_sym) 
        delete dsp_sym; 
 
  //return the symbol 
    return (ndsp); 
}
