
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 1990-98, Compiler Resources, Inc.
//
//  FILENAME:              yy_rdcsk
//
//  FILE DESCRIPTION:      parser reduce stack object
//
//  MODIFICATION HISTORY:
//
//  12/21/98    bz      changed variable index to yy_index to avoid any
//                      potential conflict with index string function.
//  04/03/98	bz/cc	extracted from yy_psr.h.
//  
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_rdcsk_c_
#define yy_rdcsk_c_ 1
#endif /* yy_rdcsk_c_ */

#include "yy_ansi.h"
#include "yy_stdio.h"
#include "yy_stdlb.h"
#include "yy_strng.h"
#include "yy_trace.h"
#include "yy_asrt.h"
#include "yy_bool.h"
#include "yy_err.h"
#include "yy_rdcsk.h"


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_psr_rdc_stack_obj::yy_psr_rdc_stack_obj(yy_new_psr_rdc_max)
//
//  This is the constructor for the yy_psr_rdc_stack_obj which initializes 
//  the parser reduce stack object.
//
//  yy_new_psr_rdc_max     is the maximum value for the depth of production
//			   nesting allowed in the parser stack.
//
//////////////////////////////////////////////////////////////////////////////

yy_psr_rdc_stack_obj::yy_psr_rdc_stack_obj(
    const yy_ref_factory_obj	&yy_new_ref_factory,
    size_t 			yy_new_psr_rdc_max
    )
    : yy_ref_stack_obj(yy_new_ref_factory, yy_new_psr_rdc_max),
      yy_psr_rdc_area(0)
{

//  create the reduce area of the parser stack (for non-terminals in 
//  process)

    assert(yy_ref_stack_max < (UINT_MAX / sizeof(yy_psr_rdc_entry_obj)));
    yy_psr_rdc_area = new yy_psr_rdc_entry_obj [yy_ref_stack_max];

    if (yy_psr_rdc_area == NULL) {
        yy_err_report(406);
        yy_assert_fail("space unavailable from new", __FILE__, __LINE__);
	return;
        }

//  initialize the 1st entry to protective values

    yy_psr_rdc_area[0].yy_psr_rdc_state = 0;
    yy_psr_rdc_area[0].yy_psr_rdc_start = 0;
    
}   // constructor for yy_psr_rdc_stack_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   destructor yy_psr_rdc_stack_obj::~yy_psr_rdc_stack_obj()
//
//  This is the destructor for the parser stack object.  
//
//////////////////////////////////////////////////////////////////////////////

yy_psr_rdc_stack_obj::~yy_psr_rdc_stack_obj() 
{

    //  delete the parser reduce stack area

    if (yy_psr_rdc_area != NULL) {
        delete [] yy_psr_rdc_area;
        yy_psr_rdc_area = NULL;
        }
    
}   // destructor for yy_psr_rdc_stack_obj

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int &yy_psr_rdc(yy_new_type)
//
//  yy_psr_rdc sets the reduce type for the top non-terminal on the
//  parser reduce stack.
//
//  This function uses the yy_ref_factory to manipulate elements on the
//  stack when compiled without a UNION declaration visible (as in the
//  library builds), so that it can adjust to the users union without a
//  compilation dependency.  This function manipulates the reference objects
//  and arrays directly when compiled with a UNION declaration visible for
//  efficiency.
//
//////////////////////////////////////////////////////////////////////////////

int &yy_psr_rdc_stack_obj::yy_psr_rdc(
    int                 yy_new_type)
{
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max);

#ifdef yy_decl_union
    yy_ref_stack_area[yy_ref_stack_ix].yy_type() = yy_new_type;

    return(yy_ref_stack_area[yy_ref_stack_ix].yy_type());
#else
    yy_ref_factory.yy_ref_factory_array_deref_type(
        yy_ref_stack_area, yy_ref_stack_ix) = yy_new_type;

    return(yy_ref_factory.yy_ref_factory_array_deref_type(
        yy_ref_stack_area, yy_ref_stack_ix));
#endif /* yy_decl_union */

}   // yy_psr_rdc


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_rdc_stack_obj::yy_ref_stack_grow(void)
//			
//  yy_ref_stack_grow makes the stack larger.
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_rdc_stack_obj::yy_ref_stack_grow(
    size_t			yy_new_ref_stack_top)
{
    yy_psr_rdc_entry_ptr	yy_psr_rdc_area_temp;
    size_t			yy_old_ref_stack_max;
    size_t			yy_index;

//  save the original array size

    yy_old_ref_stack_max = yy_ref_stack_max;

//  call the base objects growth function

    yy_ref_stack_obj::yy_ref_stack_grow(yy_new_ref_stack_top);
    
//  do some error checking

    assert(yy_old_ref_stack_max < yy_ref_stack_max);
    assert(yy_ref_stack_max < (UINT_MAX / sizeof(yy_psr_rdc_entry_obj)));

//  if the array does not exist create a new array

    if (yy_psr_rdc_area == NULL) {

	// create the new array

	yy_psr_rdc_area = new yy_psr_rdc_entry_obj [yy_ref_stack_max];
    
	//  check that space was actually created 

	if (yy_psr_rdc_area == NULL) {
	    yy_err_report(406);
	    yy_assert_fail("space unavailable from new", __FILE__, __LINE__);
	    return;
	    }

	//  initialize the 1st entry to protective values

	yy_psr_rdc_area[0].yy_psr_rdc_state = 0;
	yy_psr_rdc_area[0].yy_psr_rdc_start = 0;

	return;
	}

//  create a new array

    yy_psr_rdc_area_temp = new yy_psr_rdc_entry_obj [yy_ref_stack_max];

//  check that space was actually created 

    if (yy_psr_rdc_area_temp == NULL) {
	yy_err_report(406);
	yy_assert_fail("space unavailable from new", __FILE__, __LINE__);
	return;
	}

//  copy the current contents into the new array

    for (yy_index = 0; yy_index < yy_ref_stack_ix; ++yy_index) {
	yy_psr_rdc_area_temp[yy_index] = yy_psr_rdc_area[yy_index];
	}

//  delete the old area

    delete [] yy_psr_rdc_area;

//  save the information in the actual object

    yy_psr_rdc_area = yy_psr_rdc_area_temp;
    
}   // yy_ref_stack_grow


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_rdc_stack_push(
//			yy_new_psr_rdc_state, yy_new_psr_rdc_start,
//			yy_new_psr_rdc_rslt)
//
//  yy_psr_rdc_stack_push pushes the information for a new partially
//  processed non-terminal onto the reduce stack.  This is done at the
//  start of each rule.
//
//  yy_new_psr_rdc_state	the state the non-terminal will be processed 
//				in when it reduces.
//
//  yy_new_psr_rdc_start	the index of the yy_psr_left_area containing
//			    	the first token or non-terminal which comprises
//                      	this partially recognized non-terminal.
//
//  yy_new_psr_rdc_rslt 	the reference variable for the result of 
//                      	reducing this non-terminal.  This holds the 
//                      	information the user manipulates with the 
//				yy_psr_rslt macro.
//
// D. Snitily, 3/2000, LTXun09237: move this here from header file so it's not
// inline and eliminate warning
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_rdc_stack_obj::yy_psr_rdc_stack_push(
    int			yy_new_psr_rdc_state,
    size_t		yy_new_psr_rdc_start,
    yy_ref_obj		&yy_new_psr_rdc_rslt)
{
    // push the result onto the base object, this will expand the arrays
    // if needed

    yy_ref_stack_obj::yy_ref_stack_push(yy_new_psr_rdc_rslt);
    
    // store the information specific to this class
 
    yy_psr_rdc_area[yy_ref_stack_ix].yy_psr_rdc_state = yy_new_psr_rdc_state;
    yy_psr_rdc_area[yy_ref_stack_ix].yy_psr_rdc_start = yy_new_psr_rdc_start;

}   // yy_psr_rdc_stack_push


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_psr_rdc_stack_push_if_empty(
//			yy_new_psr_rdc_state, yy_new_psr_rdc_start,
//			yy_new_psr_rdc_rslt)
//
//  yy_psr_rdc_stack_push_if_empty pushes the information for a new partially
//  processed non-terminal onto the reduce stack, but only if the stack is
//  empty.  This is used to guarantee that the stack has one entry in error
//  cases where nothing has been pushed yet.
//
//  yy_new_psr_rdc_state	the state the non-terminal will be processed 
//				in when it reduces.
//
//  yy_new_psr_rdc_start	the element of the yy_psr_left_area containing
//			    	the first token or non-terminal which comprises
//                      	this partially recognized non-terminal.
//
//  yy_new_psr_rdc_rslt 	the reference variable for the result of 
//                      	reducing this non-terminal.  This holds the 
//                      	information the user manipulates with the 
//				yy_psr_rslt macro.
//
// D. Snitily, 3/2000, LTXun09237: move this here from header file so it's not
// inline and eliminate warning
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_rdc_stack_obj::yy_psr_rdc_stack_push_if_empty(
    int			yy_new_psr_rdc_state,
    size_t		yy_new_psr_rdc_start,
    yy_ref_obj		&yy_new_psr_rdc_rslt)
{
    // if the stack isn't empty, do nothing

    if (! yy_ref_stack_empty()) return;

    // push the result onto the base object

    yy_ref_stack_obj::yy_ref_stack_push(yy_new_psr_rdc_rslt);
    
    // store the information specific to this class
 
    yy_psr_rdc_area[yy_ref_stack_ix].yy_psr_rdc_state = yy_new_psr_rdc_state;
    yy_psr_rdc_area[yy_ref_stack_ix].yy_psr_rdc_start = yy_new_psr_rdc_start;

}   // yy_psr_rdc_stack_push_if_empty


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_psr_rslt_int(yy_ix) const
//
//  yy_psr_rslt_int returns the semantic value (as an int) for the desired
//  non-terminal in the parser reduce stack.
//
//  yy_ix    		the index of the desired entry in the parser reduce
//			stack.  The index of 0 represents the newest entry 
//			in the stack with less recently added entries having
//			higher indexes.
//
// D. Snitily, 3/2000, LTXun09237: move this here from header file so it's not
// inline and eliminate warning
//
//////////////////////////////////////////////////////////////////////////////

int yy_psr_rdc_stack_obj::yy_psr_rslt_int(
    size_t		yy_ix) const
{ 
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max); 
    assert(0 <= yy_ix && yy_ix < yy_ref_stack_ix); 

    return(yy_ref_stack_int(yy_ix));

}   // yy_psr_rslt_int


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int &yy_psr_rslt_int(yy_ix)
//
//  yy_psr_rslt_int returns the semantic value (as an int) for the desired
//  non-terminal in the parser reduce stack.
//
//  yy_ix    		the index of the desired entry in the parser reduce
//			stack.  The index of 0 represents the newest entry 
//			in the stack with less recently added entries having
//			higher indexes.
//
// D. Snitily, 3/2000, LTXun09237: move this here from header file so it's not
// inline and eliminate warning
//
//////////////////////////////////////////////////////////////////////////////

int &yy_psr_rdc_stack_obj::yy_psr_rslt_int(
    size_t		yy_ix)
{ 
    assert(0 <= yy_ref_stack_ix && yy_ref_stack_ix < yy_ref_stack_max); 
    assert(0 <= yy_ix && yy_ix < yy_ref_stack_ix); 

    return(yy_ref_stack_int(yy_ix));

}   // yy_psr_rslt_int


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

const char *yy_psr_rdc_stack_obj::yy_restore_data(
    const char		*yy_data_ptr)
{

    yy_data_ptr = yy_ref_stack_obj::yy_restore_data(yy_data_ptr);
    
    if (0 < yy_ref_stack_ix) {
	yy_memmove(yy_psr_rdc_area, yy_data_ptr, 
		   (yy_ref_stack_ix + 1) * sizeof(yy_psr_rdc_entry_obj));
    
	yy_data_ptr += (yy_ref_stack_ix + 1) * sizeof(yy_psr_rdc_entry_obj);
    
	}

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

char *yy_psr_rdc_stack_obj::yy_save_data(
    char		*yy_data_ptr) const
{
    
    yy_data_ptr = yy_ref_stack_obj::yy_save_data(yy_data_ptr);
    
    if (0 < yy_ref_stack_ix) {
	yy_memmove(yy_data_ptr, yy_psr_rdc_area, 
		   (yy_ref_stack_ix + 1) * sizeof(yy_psr_rdc_entry_obj));
    
	yy_data_ptr += (yy_ref_stack_ix + 1) * sizeof(yy_psr_rdc_entry_obj);
	}
    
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

size_t yy_psr_rdc_stack_obj::yy_sizeof_data(void) const
{

    return(yy_ref_stack_obj::yy_sizeof_data() +
	   (yy_ref_stack_ix + 1) * sizeof(yy_psr_rdc_entry_obj));

}  // yy_sizeof_data


