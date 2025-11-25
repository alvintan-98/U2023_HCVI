
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 1990-99, Compiler Resources, Inc.
//
//  FILENAME:              yy_bktrk
//
//  FILE DESCRIPTION:      parser backtrack queue and stack objects
//
//  MODIFICATION HISTORY:
//
//    08/28/99   cc	Moved virtual functions from header.
//    01/04/99	 bz/cc	Removed yy_no_myref_inlines_ as it didn't work with
//			several compilers.
//    12/21/98   bz     Reordered constructor to match the sequence of protected
//                      data members in yy_psr_bktrk_obj class declaration.
//    04/03/98   bz/cc  extracted from yy_psr.h.
//  
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_bktrk_c_
#define yy_bktrk_c_ 1
#endif /* yy_bktrk_c_ */

#include "yy_ansi.h"
#include "yy_stdio.h"
#include "yy_stdlb.h"
#include "yy_strng.h"
#include "yy_trace.h"
#include "yy_asrt.h"
#include "yy_bool.h"
#include "yy_bktrk.h"


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_obj(
//				yy_psr_bktrk_queue_max)
//
//  This is the constructor for the yy_psr_bktrk_queue_obj which initializes 
//  the parser backtracking queue object.
//
//  yy_psr_bktrk_queue_max	is the maximum value for the queue size.
//
//////////////////////////////////////////////////////////////////////////////

yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_obj(
    const yy_ref_factory_obj	&yy_new_ref_factory,
    size_t			yy_new_psr_bktrk_queue_max
    )
    : yy_ref_stack_obj(yy_new_ref_factory, yy_new_psr_bktrk_queue_max),
      yy_bktrk_read_ix(0)
{
}   // constructor for yy_psr_bktrk_queue_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   destructor yy_psr_bktrk_queue_obj::~yy_psr_bktrk_queue_obj()
//
//  This is the destructor for the parser backtracking queue object.  
//
//////////////////////////////////////////////////////////////////////////////

yy_psr_bktrk_queue_obj::~yy_psr_bktrk_queue_obj() 
{
}   // destructor for yy_psr_bktrk_queue_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_bktrk_stack_obj::yy_psr_bktrk_stack_check_grow()
//			
//  yy_psr_bktrk_stack_check_grow makes the parser backtrack stack larger
//  when needed.
//
//  D. Snitily, 3/2000, LTXun09237: move this here from header file to 
//  remove inline and eliminate warning
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_bktrk_stack_obj::yy_psr_bktrk_stack_check_grow(
    size_t			yy_new_psr_bktrk_stack_top)
{
    
//  do nothing, if the array still fits

    if (yy_new_psr_bktrk_stack_top <= yy_psr_bktrk_stack_max) return;
    
//  grow array 

    yy_psr_bktrk_stack_grow(yy_new_psr_bktrk_stack_top);
    
}   // yy_psr_bktrk_stack_check_grow


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   const char *yy_restore_data(yy_data_ptr)
//
//  yy_restore_data copies a parser input stack object from the space
//  reserved for it in a memento object.
//
//  yy_data_ptr		the space reserved in the memento object.
//
//////////////////////////////////////////////////////////////////////////////

const char *yy_psr_bktrk_queue_obj::yy_restore_data(
    const char		*yy_data_ptr)
{
    
    yy_data_ptr = yy_ref_stack_obj::yy_restore_data(yy_data_ptr);
    
    yy_memmove(&yy_bktrk_read_ix, yy_data_ptr, 
	       sizeof(yy_bktrk_read_ix));
    
    yy_data_ptr += sizeof(yy_bktrk_read_ix);
    
    return(yy_data_ptr);
    
}  // yy_restore_data


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   char *yy_save_data(yy_data_ptr)
//			
//  yy_save_data copies a parser input stack object to the space reserved
//  for it in a memento object.
//
//  yy_data_ptr		the space reserved in the memento object.
//
//////////////////////////////////////////////////////////////////////////////

char *yy_psr_bktrk_queue_obj::yy_save_data(
    char		*yy_data_ptr) const
{
    
    yy_data_ptr = yy_ref_stack_obj::yy_save_data(yy_data_ptr);
    
    yy_memmove(yy_data_ptr, &yy_bktrk_read_ix, 
	       sizeof(yy_bktrk_read_ix));
    
    yy_data_ptr += sizeof(yy_bktrk_read_ix);
    
    return(yy_data_ptr);
    
}  // yy_save_data


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   size_t yy_sizeof_data()
// 
//  yy_sizeof_data returns the amount of space required in a memento object
//  to hold a parser input stack object.
//
//////////////////////////////////////////////////////////////////////////////

size_t yy_psr_bktrk_queue_obj::yy_sizeof_data(void) const
{

    return(yy_ref_stack_obj::yy_sizeof_data() + sizeof(yy_bktrk_read_ix));

}  // yy_sizeof_data

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_ref_obj &yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_entry()
//
//  yy_psr_bktrk_queue_entry returns the first entry (the entry to parse next)
//  from the parser backtrack queue.
//
//  This function uses the yy_ref_factory to manipulate elements on the
//  stack when compiled without a UNION declaration visible (as in the
//  library builds), so that it can adjust to the users union without a
//  compilation dependency.  This function manipulates the reference objects
//  and arrays directly when compiled with a UNION declaration visible for
//  efficiency.
//
//////////////////////////////////////////////////////////////////////////////

yy_ref_obj &yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_entry(void) const
{
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max);
    assert(0 <= yy_bktrk_read_ix && yy_bktrk_read_ix <= yy_ref_stack_ix);

#ifdef yy_decl_union
    return(yy_ref_stack_area[yy_bktrk_read_ix]);
#else
    return(yy_ref_factory.yy_ref_factory_array_deref(
        yy_ref_stack_area, yy_bktrk_read_ix));
#endif /* yy_decl_union */

}   // yy_psr_bktrk_queue_entry

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_push(
//                              yy_new_value)
//
//  yy_psr_bktrk_queue_push pushes the information for a new entry onto the
//  parser backtrack queue.
//
//  yy_new_value                the reference object to be pushed onto the
//                              parser backtrack queue.  This item becomes
//                              the newest (last) entry in the queue.
//
//  This function uses the yy_ref_factory to manipulate elements on the
//  stack when compiled without a UNION declaration visible (as in the
//  library builds), so that it can adjust to the users union without a
//  compilation dependency.  This function manipulates the reference objects
//  and arrays directly when compiled with a UNION declaration visible for
//  efficiency.
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_push(
    yy_ref_obj          &yy_new_value)
{
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max);

    // if the new entry overflows the current stack, grow a larger one

    yy_ref_stack_check_grow();

    // now that we have a new entry, copy the info into it

#ifdef yy_decl_union
    yy_ref_stack_area[yy_ref_stack_ix] = yy_new_value;
#else
    yy_ref_factory.yy_ref_factory_array_assign(
        yy_ref_stack_area, yy_ref_stack_ix, yy_new_value);
#endif

    // take a new entry

    ++yy_ref_stack_ix;

}   // yy_psr_bktrk_queue_push

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_redo(
//                      yy_redo_count)
//
//  yy_psr_bktrk_queue_redo restores the desired number of entries to the
//  parser backtrack queue.  This function moves the read index backward in
//  the queue, so that entries which were previously read will be read
//  again.
//
//  yy_redo_count       the number of entries to restore to the queue.
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_redo(
    size_t              yy_redo_count)
{
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max);
    assert(0 <= yy_bktrk_read_ix && yy_bktrk_read_ix <= yy_ref_stack_ix);
    assert(yy_redo_count <= yy_bktrk_read_ix);
   
//  redo the desired number of entries

    if (yy_redo_count < yy_bktrk_read_ix) {
        yy_bktrk_read_ix -= yy_redo_count;
        }
    else {
        yy_bktrk_read_ix = 0;
        }

}   // yy_psr_bktrk_queue_redo

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_remove(
//                      yy_remove_count)
//
//  yy_psr_bktrk_queue_remove removes the number of entries desired from the
//  front of the parser backtrack queue.  This function moves the read index
//  forward in the queue, so that entries which are read are removed and
//  will not be read again unless they are restored to the queue.
//
//  yy_remove_count     the number of entries to remove from the queue.
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_bktrk_queue_obj::yy_psr_bktrk_queue_remove(
    size_t              yy_remove_count)
{
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max);
    assert(0 <= yy_bktrk_read_ix && yy_bktrk_read_ix <= yy_ref_stack_ix);
    assert(yy_remove_count <= (yy_ref_stack_ix - yy_bktrk_read_ix));

//  remove the desired number of entries

    if (yy_remove_count < (yy_ref_stack_ix - yy_bktrk_read_ix)) {
        yy_bktrk_read_ix += yy_remove_count;
        }
    else {
        yy_bktrk_read_ix = yy_ref_stack_ix;
        }

}   // yy_psr_bktrk_queue_remove




//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_psr_bktrk_stack_obj::yy_psr_bktrk_stack_obj(
//				yy_new_psr_bktrk_stack_max)
//
//  This is the constructor for the yy_psr_bktrk_stack_obj which initializes 
//  the parser backtracking stack object.
//
//  yy_new_psr_bktrk_stack_max  is the maximum value for the depth of
//			   	nesting allowed in the backtracking stack.
//
//////////////////////////////////////////////////////////////////////////////

yy_psr_bktrk_stack_obj::yy_psr_bktrk_stack_obj(
    size_t				yy_new_psr_bktrk_stack_max
    )
    : yy_psr_bktrk_stack_area(0),
      yy_psr_bktrk_stack_ix(0),
      yy_psr_bktrk_stack_max(yy_new_psr_bktrk_stack_max)
{

    //  create the backtracking stack

    assert(yy_psr_bktrk_stack_max < (UINT_MAX / sizeof(size_t)));
    yy_psr_bktrk_stack_area = new size_t [yy_psr_bktrk_stack_max];
    if (yy_psr_bktrk_stack_area == NULL) {
        yy_err_report(406);
        yy_assert_fail("space unavailable from new", __FILE__, __LINE__);
	return;
        }

}   // constructor for yy_psr_bktrk_stack_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   destructor yy_psr_bktrk_stack_obj::~yy_psr_bktrk_stack_obj()
//
//  This is the destructor for the parser backtracking stack object.  
//
//////////////////////////////////////////////////////////////////////////////

yy_psr_bktrk_stack_obj::~yy_psr_bktrk_stack_obj() 
{

    //  delete parser stack work areas

    if (yy_psr_bktrk_stack_area != NULL) {
        delete [] yy_psr_bktrk_stack_area;
        yy_psr_bktrk_stack_area = NULL;
        }
    
}   // destructor for yy_psr_bktrk_stack_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   const char *yy_restore_data(yy_data_ptr)
//
//  yy_restore_data copies a parser backtrack stack object from the space
//  reserved for it in a memento object.
//
//  yy_data_ptr		the space reserved in the memento object.
//
//////////////////////////////////////////////////////////////////////////////

const char *yy_psr_bktrk_stack_obj::yy_restore_data(
    const char		*yy_data_ptr)
{
    size_t		yy_new_psr_bktrk_stack_max;

    yy_memmove(&yy_psr_bktrk_stack_ix, yy_data_ptr, 
	       sizeof(yy_psr_bktrk_stack_ix));
    
    yy_data_ptr += sizeof(yy_psr_bktrk_stack_ix);
    
    yy_memmove(&yy_new_psr_bktrk_stack_max, yy_data_ptr, 
	       sizeof(yy_new_psr_bktrk_stack_max));
    
    yy_data_ptr += sizeof(yy_new_psr_bktrk_stack_max);
    
    yy_psr_bktrk_stack_check_grow(yy_new_psr_bktrk_stack_max);

    if (0 < yy_psr_bktrk_stack_ix) {
	yy_memmove(yy_psr_bktrk_stack_area, yy_data_ptr,
		   yy_psr_bktrk_stack_ix * sizeof(size_t));

	yy_data_ptr += yy_psr_bktrk_stack_ix * sizeof(size_t);
	}
    
    return(yy_data_ptr);
    
}  // yy_restore_data


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   char *yy_save_data(yy_data_ptr)
//			
//  yy_save_data copies a parser backtrack stack object to the space
//  reserved for it in a memento object.
//
//  yy_data_ptr		the space reserved in the memento object.
//
//////////////////////////////////////////////////////////////////////////////

char *yy_psr_bktrk_stack_obj::yy_save_data(
    char		*yy_data_ptr) const
{

    yy_memmove(yy_data_ptr, &yy_psr_bktrk_stack_ix, 
	       sizeof(yy_psr_bktrk_stack_ix));
    
    yy_data_ptr += sizeof(yy_psr_bktrk_stack_ix);
    
    yy_memmove(yy_data_ptr, &yy_psr_bktrk_stack_max, 
	       sizeof(yy_psr_bktrk_stack_max));
    
    yy_data_ptr += sizeof(yy_psr_bktrk_stack_max);
    
    if (0 < yy_psr_bktrk_stack_ix) {
	yy_memmove(yy_data_ptr, yy_psr_bktrk_stack_area,
		   yy_psr_bktrk_stack_ix * sizeof(size_t));
    
	yy_data_ptr += yy_psr_bktrk_stack_ix * sizeof(size_t);
	}
    
    return(yy_data_ptr);
    
}  // yy_save_data


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   size_t yy_sizeof_data()
// 
//  yy_sizeof_data returns the amount of space required in a memento object
//  to hold a parser backtrack stack object.
//
//////////////////////////////////////////////////////////////////////////////

size_t yy_psr_bktrk_stack_obj::yy_sizeof_data(void) const
{
    return(sizeof(yy_psr_bktrk_stack_ix) + sizeof(yy_psr_bktrk_stack_max) +
	yy_psr_bktrk_stack_ix * sizeof(size_t));

}  // yy_sizeof_data
