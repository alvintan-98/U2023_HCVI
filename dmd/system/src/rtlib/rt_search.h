#ifndef rt_search_DEFINED
#define rt_search_DEFINED

#include <math.h>
#include <assert.h>
#include "rt_tg.h"


#ifdef __cplusplus
extern "C" {
#endif

#if 0  //lisa 5/14/2004  Moved into rt_common.h
/******************************************
 ***           Search Routine           ***
 ******************************************/
//##ModelId=3FCF75B5010D
#define LINEAR  0
#define BINARY  1
#define PULSE   2

typedef struct{ 
  int search_type;            /* binary or linear */
  UINT *vplist;               /* pointer to vplist */
  REAL lo_limit;              /* low end of the search */
  REAL hi_limit;              /* high end of the search */
  REAL lsb;                   /* system resolution */
  int low_pass;               /* flag, true if no fails are expected at lo_limit */
  UINT rule;                  /* number of fails which determines value has been found */
  REAL fail_val;              /* value assigned to channel if it failed */
  REAL *search_val;           /* pointer to array of search results values*/
  void (*setup_run)(UINT*);   /* this functions will load up the hardware, run the
                                 patgen burst, and collect the fail counter data 
                                 into fail-results array */
  RtTgFmt* drvFmts ;			/* The next four are in effect bypass arguments to setup_run*/
  RtTgFmt* cmpFmts ;			/* these arguments are not the business of search itself */
  RtTgEdge* drvEdges ;			/* so they need not be added to the formal argument list */
  RtTgEdge* cmpEdges ;
} SEARCH;

#endif // lisa 5/14/2004

extern STATUS rt_search(SEARCH* src_pack);


#ifdef __cplusplus
}
#endif

#endif /* rt_search_DEFINED */
