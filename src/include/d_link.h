#ifndef __D_LINK_H__
#define __D_LINK_H__
#include <stdio.h>
#include <stdlib.h>
#include <debug_statement.h>
#include <tr_typedefs.h>
#include <primitives.h>


class d_node {
	friend class d_link;
	private:
		d_node *next;
		int	data;
	protected:
		d_node(int input_data, d_node *next_ptr = (d_node *) NULL ) : data(input_data) {
			next = next_ptr;
		}
		~d_node() {
		}
		d_node *Next() {
			return(next);
		}
		int Data() {
			return(data);
		}
};
		

class d_link {
	private:
		d_node *root;	

		/****************** private member functions *******************/
		d_node *Pop() {
			if (root != (d_node *) NULL) {
				d_node *tmp = root;
				root = root->Next();
				return(tmp);
			} 
                        return((d_node *) NULL);
		}

	public:

		d_link() {
//			TR_DEBUG0(EV_CAL_DEBUG, BIT_0, 0, 
//				"d_link::Constructor");
			root = (d_node *) NULL;
		};

		~d_link() {
//			TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0,
//				"d_link::Destructor (root = %08x)",root);
			while (root != (d_node *) NULL) {
				d_node* tmp = Pop();
				if( tmp ) delete tmp;
			}
		};

		void Push(int data) {
			root = new d_node(data, root);
//			TR_DEBUG3(EV_CAL_DEBUG, BIT_0, 0,
//				"d_link::Push (root = %08x, data = %d, next = %08x)"
//				,root, root->Data(), root->Next());
		}

		int Pop(int &data) {
			if (root != (d_node *) NULL) {
				data = root->Data();
                                d_node* killed = root;
				root = root->Next();
                                if( killed ) delete killed;  // pop need to removed
				return(TRUE);
			}
                        return(FALSE);
		}


};
			
				
	
#endif /* __D_LINK_H__ */
