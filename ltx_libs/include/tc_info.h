/*  Tc_info.h   -   defines ancillary TC generated program-related
**                  data structure
** Revision History:
**
**  04-22-02    phud    Modified all to be MC_LIST_MEMBER * pointer.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
*/

#include "include/rrt.h"   /* for MC_LIST_MEMBER */

typedef struct tc_info TC_INFO;

struct tc_info
    {
    MC_LIST_MEMBER *all ; /* points to list of "all" TMs which are used by this program */
    };

