/* Revision History
 *
 *    94-Feb-01   judd     Created.  Moved inlined code out of use_sts.hxx
 *                         file since it was creating problems for the
 *                         HP compiler.
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.hxx"
#include "include/use_sts.hxx"

VOID USE_STS::get_err (STS &sts)
{ 
   if (use_sts) 
   {
      LWORD code = use_sts->code();
      sts.error (code, "%s", use_sts->msg()); 
   }
   else 
      sts.clear();  
}
