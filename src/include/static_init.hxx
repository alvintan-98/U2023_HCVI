/*******************************************************************************
Static Initialization Utilities
-------------------------------

Copyright (C) LTX Corp. 2008 ALL RIGHTS RESERVED

Module : static_init.hxx

Purpose:
Support for static object initialization issues.

Tabs: set at 4 places.

History:
	2008.04.02 - Michael Holman
		-Original.

*******************************************************************************/

#ifndef STATIC_INIT_HXX
#define STATIC_INIT_HXX

#include <pthread.h>



/*******************************************************************************
lazy_instance_container
-----------------------
Helps implement singletons using lazy initialization to avoid the static
initialization problem. Access the singleton via the instance() function which
will create an instance of type T if it does not already exist. Once initialized
the only overhead is an inline pointer check and branch. The instance of T is
deleted when the static objects are destroyed.

Provides cast operators for access via this object instance.

Does not directly provide static dependency mechanisms. However, if each static
object is wrapped in a lazy_instance_container and accessed via an access routine
as shown below, then dependency issues are eliminated insofar as the objects are
guaranteed to be initialized. Any specific order requirements can be dealt with
separately by the access routines or other mechanisms.

NOTE: Use only as a static instance.

Example usage:
// singleton instance
static lazy_instance_container<my_type> my_type_instance;

my_type& get_my_type() // singleton access
{
	return my_type_instance; // note implicit use of cast operator
}
*******************************************************************************/
template<typename T> class lazy_instance_container
{
	public:
	lazy_instance_container() : p_instance(NULL)
	{
#       if defined(_REENTRANT)
		pthread_mutex_init(&mutex, NULL);
#       endif
	}
	~lazy_instance_container()
	{
#       if defined(_REENTRANT)
		// use trylock since there should not be any threads using this when static
		// destruction is being done; in theory we don't need the lock at all here
		pthread_mutex_trylock(&mutex);
#       endif
		if (p_instance)
		{	delete p_instance;
			p_instance = NULL;
		}
#       if defined(_REENTRANT)
        pthread_mutex_unlock(&mutex);
        pthread_mutex_destroy(&mutex);
#       endif
	}
	T& instance()
	{
		// implement a pthread_once type of thing since pthread_once cannot take
		// a pointer to a member
		if (!p_instance)
		{
#           if defined(_REENTRANT)
			pthread_mutex_lock(&mutex);
			// re-check in case another thread created it while we waited
			// done this way to avoid mutex overhead in normal case
			if (!p_instance)
			{
			    p_instance = new T;
			}
			pthread_mutex_unlock(&mutex);
#           else
			p_instance = new T;
#           endif
		}
		return *p_instance;
	}
	// cast operators
	operator T&()  	          { return instance(); }     // allows using object as T&
	operator const T&() const { return instance(); }     // allows using object as const T&

	private:
	T* p_instance;
#   if defined(_REENTRANT)
    pthread_mutex_t mutex;
#   endif
};


#endif // STATIC_INIT_HXX

