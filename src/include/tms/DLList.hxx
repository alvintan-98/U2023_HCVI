#ifndef DLLIST_HXX
#define DLLIST_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Dynamicly Linked List Classes and Templates
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stddef.h>

class DLListCore {
	private:
		DLListCore *next;
		DLListCore *prev;
	public:
		// Constructor
		DLListCore();

		// Destructor
		virtual ~DLListCore() { };

		// Next: Get the node that is after us
		DLListCore *Next() const {
			return next;
		}

		// Prev: Get the node which is before us
		DLListCore *Prev() const {	
			return prev;
		}

		// Head: Get the node which is the first in the list
		DLListCore *Head() const {
			DLListCore *beg_node = (DLListCore*) this;

			// Walk back to the head
			while( beg_node->prev != (DLListCore*) NULL )
				beg_node = beg_node->prev;

			return beg_node;
		}

		// Tail: Get the node which is the last in the list
		DLListCore *Tail() const {
			DLListCore *end_node = (DLListCore*) this;

			// Walk forward to the head
			while( end_node->next != (DLListCore*) NULL )
				end_node = end_node->next;

			return end_node;
		}

		// Append: Put the list beginning with node after ourself
		//         (Return: pointer to last node of the inserted chain.)
		//         Body of this method is defined in /vobs/src/tms/tms/dpro_lite/DPROGlue.cxx
		DLListCore *Append(DLListCore *node); 
				
		// Insert: Put the list beginning with node before ourself
		//         (Return: pointer to first node of the inserted chain.)
		DLListCore *Insert(DLListCore *node) {
			// Don't append anything if it doesn't exist
			if( node != (DLListCore*) NULL ) {
				DLListCore *end_node = node->Tail();

				// Find the end of the chain (in case it is a list)
				while( end_node->next != (DLListCore*) NULL )
					end_node = end_node->next;

				// Set the node after us originally (if there is one) to the end of the chain
				if( prev != (DLListCore*) NULL ) {
					prev->next = node;
				}

				// Set the end node to point to the node that was originally after us
				node->prev = prev;

				// Set the previous of the inserted chain to ourself
				end_node->next = this;
				
				// Insert the chain after ourselves
				prev = end_node;

				// Return the first node of the inserted chain
				return node;
			}

			// Return this node because nothing got inserted
			return this;
		}
		
		// Extract: Pull ourself out of the list
		//          (Return: ourself.)
		DLListCore *Extract() {
			// Fix the next node if it exists.
			if( next != (DLListCore*) NULL ) {
				next->prev = prev;
			}

			// Fix the previous node if it exists
			if( prev != (DLListCore*) NULL ) {
				prev->next = next;
			}

			// Isolate ourself
			next = (DLListCore*) NULL;
			prev = (DLListCore*) NULL;

			// Return ourself
			return(this);
		}
};

template <class T> class DLList : public DLListCore {
	private:
		T data;
	public:
		DLList() : DLListCore() { };
		DLList(T &data_ref) : DLListCore() { data = data_ref; };

		virtual ~DLList() { };
		
		DLList *Next() const { return (DLList*)( DLListCore::Next() ); }
        //DLList *Next() const;
		//DLList *Prev() const { return (DLList*)( DLListCore::Prev() ); }
        DLList *Prev() const;
		DLList *Tail() const { return (DLList*)( DLListCore::Tail() ); }
		DLList *Append(DLList *node) { return (DLList*)( DLListCore::Append(node) ); }
		DLList *Extract() { return (DLList*)( DLListCore::Extract() ); }
		
// To eliminate warning DLList::Append hides DLListCore::Append
                DLList *Append(DLListCore *node) { return (DLList*) (DLListCore::Append(node)); };
// To eliminate warning DLList::Insert hides DLListCore::Insert
                DLList *Insert(DLListCore *node) { return (DLList*) (DLListCore::Insert(node)); };

		T& Data() {
			return data;
		}
};

template <class T> class PDLList : public DLListCore {
	private:
		T *data;

		PDLList() : DLListCore() {
			data = (T*) NULL;
		}
	public:
		PDLList(T *data_ptr) : DLListCore() {
			data = data_ptr;
		}

		virtual ~PDLList() { };
		PDLList *Next() const { return (PDLList*)( DLListCore::Next() ); }
		PDLList *Tail() const { return (PDLList*)( DLListCore::Tail() ); }
		PDLList *Append(PDLList *node) { return (PDLList*)( DLListCore::Append(node) ); }
		PDLList *Extract() { return (PDLList*)( DLListCore::Extract() ); }
		
		T* Data() const {
			return data;
		}
};

#endif /* DLLIST_HXX */
