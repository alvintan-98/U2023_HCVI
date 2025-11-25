
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 2000-2003, Compiler Resources, Inc.
//
//  FILENAME:             yy_prof
//
//  FILE DESCRIPTION:     profile object definitions
//
//  MODIFICATION HISTORY:
//
//  03/25/03	cc	added yy_in_lol_.
//  02/09/03	cc	removed erroneous default values on function
//			definition parameters.
//    10/19/00   cc    	  coding and final review completed.  
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_prof_c_ 
#define yy_prof_c_ 1
#endif /* yy_prof_c_ */

#ifndef yy_prof_code_
#define yy_prof_code_ 1
#endif /* yy_prof_code_ */

#ifndef yy_in_lol_
#define yy_in_lol_ 1
#endif /* yy_in_lol_ */

#include "yy_ansi.h"
#include "yy_stdio.h"
#include "yy_stdlb.h"
#include "yy_strng.h"
#include "yy_trace.h"
#include "yy_asrt.h"
#include "yy_bool.h"
#include "yy_err.h"
#include "yy_inp.h"
#include "yy_prof.h"
#include "yy_psr.h"


//////////////////////////////////////////////////////////////////////////////
//
//  STATIC FIELD INITIALIZATIONS:
//
//  yy_prof_top_ptr	    static initialized to NULL
//
//////////////////////////////////////////////////////////////////////////////

yy_prof_ptr	yy_far yy_prof_obj::yy_prof_top_ptr = NULL;

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_prof_obj::yy_prof_obj(...)
//
//  This is the constructor for the profile object.
//
//////////////////////////////////////////////////////////////////////////////

yy_prof_obj::yy_prof_obj(
    char 	    *yy_new_filename,
    size_t 	    yy_new_lineno)
    : yy_filename(yy_new_filename),
      yy_lineno(yy_new_lineno),
      yy_count(0),
      yy_prof_next_ptr(yy_prof_top_ptr)
{

    yy_prof_top_ptr = this;
    
}   // constructor for yy_prof_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   destructor yy_prof_obj::~yy_prof_obj()
//
//  This is the destructor for the profile object.  
//
//////////////////////////////////////////////////////////////////////////////

yy_prof_obj::~yy_prof_obj() 
{
}   // destructor for yy_prof_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_prof_dmp(yy_this_err_obj, yy_dmp_title)
//
//  yy_prof_dmp() displays the values of the profile state variables.
//
//  yy_this_err_obj  is an error object where this dump is to be displayed.
//           
//  yy_dmp_title  a character string to identify the dump.  For example, 
//                sometimes you might want to identify your symbol table dump
//                with the breakpoint location.  Otherwise, just pass in NULL.
//
//////////////////////////////////////////////////////////////////////////////

void yy_prof_obj::yy_prof_dmp(
    yy_err_ptr   yy_this_err_obj, 
    const char   *yy_dmp_title)
{

//  if the top of stack pointer is set, dump from that pointer down

    if (yy_prof_top_ptr != NULL) {
	yy_prof_ptr yy_prof_save_ptr = yy_prof_top_ptr;
	yy_prof_ptr yy_prof_display_ptr;
	yy_prof_ptr yy_prof_pivot_prev_ptr = yy_prof_top_ptr;
	yy_prof_ptr yy_prof_pivot_ptr;
	int	    swaps_maybe_needed;
	int 	    count = 0;
#define ovfchk()	if (1000 < ++count) goto ovf;

	yy_prof_top_ptr = NULL;
	
	for (swaps_maybe_needed = 1;
	     swaps_maybe_needed;
	     yy_prof_pivot_prev_ptr = yy_prof_save_ptr) {
	    
	    swaps_maybe_needed = 0;
	    ovfchk();
	    
	    yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;

	    while (yy_prof_pivot_ptr) {

		ovfchk();
		printf("save %lu pivot_prev %lu pivot %lu\n",
		       yy_prof_save_ptr->yy_lineno,
		       yy_prof_pivot_prev_ptr->yy_lineno,
		       yy_prof_pivot_ptr->yy_lineno);

		if (yy_prof_pivot_ptr->yy_lineno < yy_prof_pivot_prev_ptr->yy_lineno) {
		    swaps_maybe_needed = 1;
		    for (yy_prof_display_ptr = yy_prof_save_ptr; 
			 yy_prof_display_ptr;
			 yy_prof_display_ptr = yy_prof_display_ptr->yy_prof_next_ptr) {
			yy_prof_display_ptr->yy_prof_dmp(
			    yy_this_err_obj, 
			    yy_dmp_title);
			} 

		    // smallest, move to front
		    if (yy_prof_pivot_ptr->yy_lineno < yy_prof_save_ptr->yy_lineno) {
			printf("moving %lu to front of %lu\n",
			       yy_prof_pivot_ptr->yy_lineno,
			       yy_prof_save_ptr->yy_lineno);
			
			yy_prof_pivot_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr->yy_prof_next_ptr;
			yy_prof_pivot_ptr->yy_prof_next_ptr = yy_prof_save_ptr;
			yy_prof_save_ptr = yy_prof_pivot_ptr;
			yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;
			}
		    // not smallest, use as pivot
		    else {
			yy_prof_ptr yy_prof_less_ptr;
			yy_prof_ptr yy_prof_less_prev_ptr;
			yy_prof_ptr yy_prof_more_ptr;
			yy_prof_ptr yy_prof_more_prev_ptr;
			
			yy_prof_more_prev_ptr = yy_prof_save_ptr;
			
			for (yy_prof_more_ptr = yy_prof_more_prev_ptr->yy_prof_next_ptr;
			     yy_prof_more_ptr->yy_lineno < yy_prof_pivot_ptr->yy_lineno;
			     yy_prof_more_ptr = yy_prof_more_prev_ptr->yy_prof_next_ptr) {
			    ovfchk();
			    printf("more scan %lu %lu (pivot %lu)\n",
				   yy_prof_more_prev_ptr->yy_lineno,
				   yy_prof_more_ptr->yy_lineno,
				   yy_prof_pivot_ptr->yy_lineno);
			    yy_prof_more_prev_ptr = yy_prof_more_ptr;
			    }

			if (yy_prof_more_ptr == yy_prof_pivot_ptr) {
			    break;
			    }

			assert(yy_prof_pivot_ptr->yy_lineno < yy_prof_more_ptr->yy_lineno);
			yy_prof_less_prev_ptr = yy_prof_pivot_ptr;
			yy_prof_less_ptr = yy_prof_less_prev_ptr->yy_prof_next_ptr;
			if (yy_prof_less_ptr == NULL) {
			    assert(yy_prof_pivot_prev_ptr->yy_prof_next_ptr == yy_prof_pivot_ptr);
			    printf("moving %lu to between %lu and %lu\n",
				   yy_prof_pivot_ptr->yy_lineno,
				   yy_prof_more_prev_ptr->yy_lineno,
				   yy_prof_more_ptr->yy_lineno);

			    yy_prof_pivot_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr->yy_prof_next_ptr;
			    yy_prof_more_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr;
			    yy_prof_pivot_ptr->yy_prof_next_ptr = yy_prof_more_ptr;
			    yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;
			    continue;
			    }

			while (yy_prof_less_ptr) {
			    
			    ovfchk();
			    if (yy_prof_pivot_ptr->yy_lineno <= yy_prof_less_ptr->yy_lineno) {
				printf("less scan %lu %lu (pivot %lu)\n",
				       yy_prof_less_prev_ptr->yy_lineno,
				       yy_prof_less_ptr->yy_lineno,
				       yy_prof_pivot_ptr->yy_lineno);
				yy_prof_less_prev_ptr = yy_prof_less_ptr;
				yy_prof_less_ptr = yy_prof_less_prev_ptr->yy_prof_next_ptr;
				if (yy_prof_less_ptr == NULL) {
				    assert(yy_prof_pivot_prev_ptr->yy_prof_next_ptr == yy_prof_pivot_ptr);
				    printf("moving (prev %lu) %lu to between %lu and %lu\n",
					   yy_prof_pivot_prev_ptr->yy_lineno,
					   yy_prof_pivot_ptr->yy_lineno,
					   yy_prof_more_prev_ptr->yy_lineno,
					   yy_prof_more_ptr->yy_lineno);
				    
				    yy_prof_pivot_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr->yy_prof_next_ptr;
				    yy_prof_more_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr;
				    yy_prof_pivot_ptr->yy_prof_next_ptr = yy_prof_more_ptr;
				    yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;
				    
				    break;
				    }
				
				continue;
				}
			    
			    assert(yy_prof_less_ptr->yy_lineno < yy_prof_pivot_ptr->yy_lineno);
			    assert(yy_prof_pivot_ptr->yy_lineno < yy_prof_more_ptr->yy_lineno);

			    printf("swapping %lu with %lu (pivot %lu)\n",
				   yy_prof_less_ptr->yy_lineno,
				   yy_prof_more_ptr->yy_lineno,
				   yy_prof_pivot_ptr->yy_lineno);
			    yy_prof_less_prev_ptr->yy_prof_next_ptr =
				yy_prof_more_ptr;
			    yy_prof_more_prev_ptr->yy_prof_next_ptr =
				yy_prof_less_ptr;
			    yy_prof_less_prev_ptr = yy_prof_more_ptr;
			    yy_prof_more_prev_ptr = yy_prof_less_ptr;

			    yy_prof_more_ptr = yy_prof_less_prev_ptr->yy_prof_next_ptr;
			    yy_prof_less_ptr = yy_prof_more_prev_ptr->yy_prof_next_ptr;
			    yy_prof_less_prev_ptr->yy_prof_next_ptr = yy_prof_less_ptr;
			    yy_prof_more_prev_ptr->yy_prof_next_ptr = yy_prof_more_ptr;

			    if (yy_prof_less_ptr == NULL) {
				if (yy_prof_more_ptr == yy_prof_pivot_ptr) {
				    printf("yy_prof_more_ptr == yy_prof_pivot_ptr\n");
				    break;
				    }
				printf("moving pivot %lu to between %lu and %lu\n",
				       yy_prof_pivot_ptr->yy_lineno,
				       yy_prof_more_prev_ptr->yy_lineno,
				       yy_prof_more_ptr->yy_lineno);
				yy_prof_pivot_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr->yy_prof_next_ptr;
				yy_prof_more_prev_ptr->yy_prof_next_ptr = yy_prof_pivot_ptr;
				yy_prof_pivot_ptr->yy_prof_next_ptr = yy_prof_more_ptr;
				yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;
				break;
				}
			    
			    printf("after swap %lu %lu and %lu %lu (pivot %lu)\n",
				   yy_prof_less_prev_ptr->yy_lineno,
				   yy_prof_less_ptr->yy_lineno,
				   yy_prof_more_prev_ptr->yy_lineno,
				   yy_prof_more_ptr->yy_lineno,
				   yy_prof_pivot_ptr->yy_lineno);

			    if (yy_prof_more_ptr == yy_prof_pivot_ptr) {
				printf("yy_prof_more_ptr == yy_prof_pivot_ptr\n");
				break;
				}
			    }
			
			yy_prof_pivot_prev_ptr = yy_prof_save_ptr;
			yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;
			}
		    }
		else {
		    yy_prof_pivot_prev_ptr = yy_prof_pivot_ptr;
		    yy_prof_pivot_ptr = yy_prof_pivot_prev_ptr->yy_prof_next_ptr;
		    }
		}
	    }
	
	// to avoid depending on optimization of tail recursion,
	// do the loop explicitly, rather than recursing on the
	// next pointer at the end of the function
	for (yy_prof_display_ptr = yy_prof_save_ptr; 
	     yy_prof_display_ptr;
	     yy_prof_display_ptr = yy_prof_display_ptr->yy_prof_next_ptr) {
	    yy_prof_display_ptr->yy_prof_dmp(
		yy_this_err_obj, 
		yy_dmp_title);
	    } 
	     
	yy_prof_top_ptr = yy_prof_save_ptr;

	return;

ovf:	printf("Sort aborted.\n");
	count = 0;
	
	yy_prof_top_ptr = NULL;
	
	// to avoid depending on optimization of tail recursion,
	// do the loop explicitly, rather than recursing on the
	// next pointer at the end of the function
	for (yy_prof_display_ptr = yy_prof_save_ptr; 
	     yy_prof_display_ptr;
	     yy_prof_display_ptr = yy_prof_display_ptr->yy_prof_next_ptr) {
	    ++count; if (count == 100) break;
	    yy_prof_display_ptr->yy_prof_dmp(
		yy_this_err_obj, 
		yy_dmp_title);
	    } 
	     
	yy_prof_top_ptr = yy_prof_save_ptr;

	return;
	}
    
//  otherwise, dump the current object

//  use the failsafe error object, if no error object to dump to

    if (yy_this_err_obj == NULL) {
        yy_this_err_obj = yy_err_failsafe_obj();
        }

//  display the title for the dump, if any

    if (yy_dmp_title != NULL) {
        yy_this_err_obj->yy_err_printf("TITLE: %s\n", yy_dmp_title);
        }

//  dump using the filename if present, just the lineno if not

    if (yy_filename) {
	yy_this_err_obj->yy_err_printf(
	    "%s:%d = %d\n", yy_filename, yy_lineno, yy_count);
	}
    else {
	yy_this_err_obj->yy_err_printf(
	    "line %d = %d\n", yy_lineno, yy_count);
	}
    

}   // yy_prof_dmp
