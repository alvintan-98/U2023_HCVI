#ifndef __D_LIST_H__
#define __D_LIST_H__
#include <stdio.h>
#include <stdlib.h>
#include <debug_statement.h>
#include <primitives.h>
#include <statement_id.h>

#define DNULL	(d_list *) NULL

class d_list {
	private:
		d_list *next;
		d_list *prev;
	public:
		d_list(void) {
//			TR_DEBUG0(EV_CAL_DEBUG, BIT_0, 0, 
//				"d_list::Default Constructor");
			next = DNULL;
			prev = DNULL;
		}
		virtual ~d_list();

		d_list *Next() const {
			return(next);
		}
		void Append(d_list *node) {	/* Append this node here */
//			TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0, 
//				"d_list::Append(%08x)",node);
			if (node != DNULL) {
				node->next = next;
				node->prev = this;
				if (next != DNULL) {
					next->prev = node;
				}
				next = node;
			}
		}
				

		d_list *Extract() {
//			TR_DEBUG0(EV_CAL_DEBUG, BIT_0, 0, 
//				"d_list::Extract");
			if (next != DNULL) {
				next->prev = prev;
			}
			if (prev != DNULL) {
				prev->next = next;
			}
			next = DNULL;
			prev = DNULL;
			return(this);
		}


		void Dump();
		
};
		
#endif /* __D_LIST_H__ */
