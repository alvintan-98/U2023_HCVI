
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
//  FUNCTION:   void yy_psr_rdc_stack_obj::yy_ref_stack_grow(void)
//			
//  yy_ref_stack_grow makes the stack larger.
//
//////////////////////////////////////////////////////////////////////////////

void yy_psr_rdc_stack_obj::yy_ref_stack_grow(void)
{
    yy_psr_rdc_entry_ptr	yy_psr_rdc_area_temp;
    size_t			yy_old_ref_stack_max;
    size_t			index;

//  save the original array size

    yy_old_ref_stack_max = yy_ref_stack_max;

//  call the base objects growth function

    yy_ref_stack_obj::yy_ref_stack_grow();
    
//  create a new array

    assert(yy_old_ref_stack_max < yy_ref_stack_max);
    assert(yy_ref_stack_max < (UINT_MAX / sizeof(yy_psr_rdc_entry_obj)));
    yy_psr_rdc_area_temp = new yy_psr_rdc_entry_obj [yy_ref_stack_max];
    if (yy_psr_rdc_area_temp == NULL) {
	yy_err_report(406);
	yy_assert_fail("space unavailable from new", __FILE__, __LINE__);
	return;
	}

//  copy the current contents into the new array

    for (index = 0; index < yy_ref_stack_ix; ++index) {
	yy_psr_rdc_area_temp[index] = yy_psr_rdc_area[index];
	}

// delete the old area

    delete [] yy_psr_rdc_area;

// save the information in the actual object

    yy_psr_rdc_area = yy_psr_rdc_area_temp;
    
}   // yy_ref_stack_grow
