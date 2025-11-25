#ifndef LINKEDLIST_HXX
#define LINKEDLIST_HXX
/**
 * template link list class 
 *
 * -WBrune 7/2003
 */

#include <mtplib/mtp_boolean.h>
#include <stddef.h>

template< class T> class ListItem
{
	public:
		ListItem(T* obj, ListItem<T> *last)
		: data(obj), next(NULL), prev(last) 
		{
			if( last != NULL )
			{
				last->setNext(this);
			}
		};

		~ListItem()
		{
		}

		ListItem( const ListItem<T>& other )
		: data(other.data), next(other.next), prev(other.prev) {};

		void setNext( ListItem<T> *item )
		{
			next = item;
		}
		T *getData() { return data; }
		ListItem<T> *getNext()
		{
			return next;
		}
		ListItem<T> *getPrev()
		{
			return prev;
		}
		void setPrev( ListItem<T> *p)
		{
			prev = p;
		}

	private:
		ListItem() {};

		T* data;
		ListItem<T> *next;
		ListItem<T> *prev;
};


template< class T> class LinkedList
{
	public:

		LinkedList()
		: _first(NULL), _last(NULL), current(NULL), used(0) {};

		LinkedList( LinkedList<T>& other)
		: _first(NULL), _last(NULL), current(NULL), used(0) 
		{
			// deep copy
			// how do I specify this iterator??
			//LinkedListIterator<T> itr(other); // compiler says this needs an lvalue ??
			//ok, well just do it the hard way...
			if(other.entries() != 0)
			{
				T* item = NULL;
				append(other.top());  // get the first one
				while(( item = other.next() ) != NULL ) // next get the rest
				{
					append(item);
				}
			}
		}


		~LinkedList()
		{
			clear();
		}

		//LinkedList( const T* other);
		//LinkedList( const T* other);

		//LinkedList<T>& operator = ( const LinkedList<T>& other );
		//LinkedList<T>& operator = ( const T& other );
		//LinkedList<T>& operator = ( const T* other );

		// clear out the list, lets go from the back forward
		void clear()
		{
			//T* data = NULL;
			if( _last != NULL )
			{
				while( (_last != NULL) && (_last != _first) )
				{
					current = _last->getPrev();
					delete _last;
					_last = current;
				}
				if(_first) 
				{
					delete _first;
				}
			}
			_last = _first = current = NULL;
			used = 0;
		}
		// wipe out the list, lets go from the back forward
		void clearAndDestroy()
		{
			T* data = NULL;
			if( _last != NULL )
			{
				while( (_last != NULL) && (_last != _first) )
				{
					current = _last->getPrev();
					data = _last->getData();
					delete data;
					delete _last;
					_last = current;
				}
				if(_first) 
				{
					data = _first->getData();
					delete data;
					delete _first;
				}
			}
			_last = _first = current = NULL;
			used = 0;
		}

		T* getcp() { return current; }
		void setcp(T *ptr) { current = ptr; }

		boolean isEmpty()
		{
			return (used == 0);
		}

		int entries() const
		{
			return used;
		}
		// remove and return the first element
		T* get()
		{
			return removeFirst();
		}

		T* removeFirst()
		{
			T* elem = top();
			return (remove(elem));
		}

		T* remove(T* element)
		{
			T* elem = top();
			while( elem  != NULL ) 
			{
				if( elem == element )
				{
					ListItem<T> *p = current->getPrev();
					ListItem<T> *n = current->getNext();
					if( p != NULL ) 
						p->setNext(n);
					else
						_first = n;
					if( n != NULL )
						n->setPrev(p);
					else
						_last = p;

					delete current;
					current = _first;
					used--;
					return elem;

				}
				elem = next();
			}
			return NULL;
		}

		// append obj to end of list
		void append( T* obj );

		// return the element at the specified position
		T* at(int n)
		{
			T* elem = top();
			int count = 0;
			while(( count != n) && (elem != NULL ))
			{
				count++;
				elem = next();
			}
			if( count == n ) return elem;
			else return NULL;


		}
		T* first()
		{
			return top();
		}
		T* last()
		{
			return bot();
		}

		T* top() 
		{ 
			current = _first; 
			if( current != NULL )
				return current->getData(); 
			else
				return NULL;
		}
		T* bot() 
		{ 
			current = _last; 
			if( current != NULL )
				return current->getData();
			else
				return NULL;
		}
		int size() { return used; }
		T* next()
		{
			current = current->getNext();
			if( current != NULL )
				return current->getData();
			else
				return NULL;
		}
		T* prev()
		{
			current = current->getPrev();
			if( current != NULL )
				return current->getData();
			else
				return NULL;
		}
		T* find( T* match)
		{
			T* elem = top();
			do
			{

				if(match == elem)
				{
					return elem;
				}
			} while((elem = next()) != NULL);
			return NULL;
		}
		// move q above p in the list
                void above(ListItem<T> *p, ListItem<T> *q);
		void sort(int sort_type, int (*compare_func)(int type, T* d1, T* d2), void (*dump_func)(T* d) = 0)
		{
		    int n_ref,n_cmp,i,j,x;
		    ListItem<T> *ref, *cmp, *save_cmp, *dbg;

		    if (used < 2) return;

		    ref = _first;
		    n_ref = used - 1;
  		    while (n_ref != 0) 
    		    {
			    if( dump_func != NULL )
			    {
			    dbg = _first;
			    while(dbg != NULL)
			    {
				    dump_func(dbg->getData());
				    dbg = dbg->getNext();
			    }
			    }
			cmp = ref->getNext();
			n_cmp = n_ref;
			while (n_cmp != 0)
	  		{
			    x = compare_func(sort_type, ref->getData(),cmp->getData());
	      		    if (x > 0) 
			    {
		    	        save_cmp = cmp->getPrev();
		    	        above(ref,cmp);
		    	        ref = cmp;
		    	        cmp = save_cmp;
			    }
	      		    cmp = cmp->getNext();
	      		    n_cmp--;
			}
			
	                ref = ref->getNext();
	                n_ref--;
	  	    }

                    _last = _first;
  		    current = _first;

  		    i = used;
                    for (j=1;j<i;j++)
                        _last = _last->getNext();

		}

		ListItem<T>* getFirst()
		{
			return _first;
		}
		ListItem<T>* getLast()
		{
			return _last;
		}

	private:
		ListItem<T>* _first;
		ListItem<T>* _last;
		ListItem<T>* current;
		int used;
};


		// move q above p in the list
template <class T>
void LinkedList<T>::above(ListItem<T> *p, ListItem<T> *q)
		{
			q->getPrev()->setNext(q->getNext());
			if( q->getNext() != NULL )
				q->getNext()->setPrev(q->getPrev());
			q->setPrev(p->getPrev());
			q->setNext(p);
			if( p->getPrev() != NULL )
				p->getPrev()->setNext(q);
			else
				_first = q;
			p->setPrev(q);
		}
template <class T>
void LinkedList<T>::append( T* obj )
{
		ListItem<T> *item = new ListItem<T>(obj,_last);

		if( _first == NULL )
		{
			_first = item;
			_last = item;
		}
		else
		{
			_last = item;
		}
		used++;
		current = item;
}


template <class T> class LinkedListIterator 
{
	public:
	LinkedListIterator(LinkedList<T>& list)
		: _list(list) 
	{
		_current = list.getFirst(); 
	}

	T* operator()();
	boolean operator+=(int n);
	boolean operator--();
	T* key()
	{
		if(_current != NULL)
			return _current->getData();
		else
			return NULL;
	}
	void reset()
	{
		_current = _list.getFirst();
	}

	private:

	LinkedList<T>& _list;
	ListItem<T>*   _current;
	
};

template <class T>
T* LinkedListIterator<T>::operator()()
{
	T* ret = NULL;
	if( _current != NULL )
	{
		ret = _current->getData();
		_current = _current->getNext();
	}
	return ret;
}
template <class T>
boolean LinkedListIterator<T>::operator+=(int n)
{
	while (n--)
	{
		if(_current != NULL) _current = _current->getNext();
		else
		{
			_current = _list.getLast();
			return false;	// we overstepped the list
		}
	}
	// don't let the list get beyond the last element
	if( _current == NULL ) _current = _list.getLast();
	return true;
}
template <class T>
boolean LinkedListIterator<T>::operator--()
{
	if(_current != NULL ) 
	{
		_current = _current->getPrev();
	}
	if(_current == NULL )
	{
		_current = _list.getFirst();
		return false;
	}
	return true;

}
#endif
