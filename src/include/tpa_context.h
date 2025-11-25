#ifndef TPA_CONTEXT_H
#define TPA_CONTEXT_H

/**************************************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

 **************************************************************************************************/


/**************************************************************************************************
		Requesite #include files.
 **************************************************************************************************/

#include <stddef.h>
#ifndef TPA_TEST_CONTEXT_H
#include <tpa_test_context.h>
#endif
#ifndef __D_LIST_H__
#include <d_list.h>
#endif

#define TP_NULL	(tp_rec_t_list *) NULL

#ifdef __m88k	/* this is only to satisfy 88K C++ compiler */
void * operatornew (int sz); /* MMS - this is non-mangled */
void operatordelete (void *thing);
#define HACK88K_OPERATOR_STATIC	static
#else
#define HACK88K_OPERATOR_STATIC	
#endif	/* __m88k */

class tp_rec_t;

/**************************************************************************************************
		The Test Program List
 **************************************************************************************************/

class tp_rec_t_list;
tp_rec_t_list &context_list();

class tp_rec_t_list : public d_list {
    friend class tp_rec_t;
    friend tp_rec_t_list &context_list();
    private:
	tp_rec_t *Context;

    public:

	tp_rec_t_list() {
		TR_DEBUG0(TPA_CXT_INIT, BIT_8, 0, "tp_rec_t_list::Default Constructor");
		
		Context = (tp_rec_t *) NULL;
	}

	tp_rec_t_list(int32 TCID, int32 tpa_num = 0, int32 TestHead = 0);

	~tp_rec_t_list();
		
	tp_rec_t *FindContext(int32 TCID);

	tp_rec_t *AddContext(int32 TCID, int32 tpa_num = 0, int32 TestHead = 0);


	void DeleteContext(tp_rec_t *cxt);
				
	void DeleteContext(int32 TCID); 

	void DeleteAllInId(int32 id);
				
		
};


/**************************************************************************************************
		Extern Definitions
 **************************************************************************************************/

//extern tp_rec_t_list context_list;  /* list of test contexts */

#endif
