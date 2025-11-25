/* 
 *  listlib.h -- Prototype include file for listlib.cxx
 *
 *  Revision History:
 *  	07-28-94    Ken     Added list_copy function
 *  	06-Nov-91   Wendy	ANSI task force 
 */
#ifndef LISTLIB_H 
#define LISTLIB_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx2.h"
#include "include/symbol.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern     LIST *list_add 
	(
	LIST *list1, 
	LIST *list2
	);
extern     LIST *list_remove 
	(
	LIST *list1, 
	LIST *list2
	);
extern     BOOL list_equal 
	(
	LIST *list1, 
	LIST *list2
	);
extern     BOOL list_include 
	(
	LIST *list1, 
	WORD  element
	);
extern     WORD list_len (LIST *list1);
extern     LIST *list_set (T_SET *set1 );
extern     LIST *list_copy (LIST *list_s, LIST *list_d);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
                                        
extern     LIST *list_add ();
extern     LIST *list_remove ();
extern     BOOL list_equal ();
extern     BOOL list_include ();
extern     WORD list_len ();
extern     LIST *list_set ();
extern     LIST *list_copy ();

#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




