#ifndef Thread_h
#define Thread_h


#include <exception>
#include <pthread.h>


const int TIME_OUT_ERROR  = ETIMEDOUT;


class Cond;
/**
* This exception generates when Thread 
* can't create thread.
*/
class ThreadCreateError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	ThreadCreateError() throw () : m_message("Can't create thread"){ }
	
	/**
	* Gets the error description string.
	*/
	inline virtual const char* what() const throw ()
	{
		return m_message;
	}

	protected:

	/**
	* Error description message
	*/
	const char *m_message;

};

/**
* This exception generates when Thread 
* can't join thread.
*/
class ThreadJoinError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	ThreadJoinError() throw () : m_message("Can't join thread"){ }
	
	/**
	* Gets the error description string.
	*/
	inline virtual const char* what() const throw ()
	{
		return m_message;
	}

	protected:

	/**
	* Error description message
	*/
	const char *m_message;

};

/*
* This is class for working with threads.
* It provides creating , joining threads.
*/
class Thread
{
	public:

		/*
		* Constructor.
		* Creates new thread.The new thread applies the function
		* start_routine passing it arg as first argument.
		* The new thread terminates by returning from 
		* the start_routine function.
		* @param start_routine is name of function 
		*	     applied for new thread.
		*/
		Thread(void * (*start_routine)(void *), void * arg);
		
		/*
		* Suspends the execution of the calling thread until
		* the thread terminates.
		*/
		void Join();

		/*
		* Destructor.
		*/
		~Thread();

	private:

		/*
		* Thread identifier.
		*/
		pthread_t m_threadPtr;

};

/*
* Class for working with mutexes.
*/
class Mutex
{
	public:

		/*
		* Constructor.
		* Creates new mutex and initialize it.
		*/
		Mutex();

		
	private:

		/*
		* Mutex identifier.
		*/
		pthread_mutex_t m_mut;

		/*
		* Locks given mutex.
		* @param mut is mutex to lock.
		*/
		friend void Lock(Mutex* mut);

		/*
		* Unlocks given mutex.
		* @param mut is mutex to unlock.
		*/
		friend void Unlock(Mutex* mut);

		/*
		* Atomically unlocks mutex and waits on cond.
		* If cond has not been signalled within the amount 
		* of time specified by ts, the mutex mutex is re-acquired
		* and function returns the error TIME_OUT_ERROR.
		* @param cond is conditional variable to wait.
		* @param mutex is mutex for working with this function.
		* @param ts is time to wait untill.
		* @return returns TIME_OUT_ERROR in case that cond has 
		* not been signalled, 0 otherwise.
		*/
		friend int CondTimeWait(Cond* cond,Mutex* mutex,struct timespec ts);

		/*
		* Atomically unlocks mutex and waits on cond.
		* @param cond is conditional variable to wait.
		* @param mutex is mutex for working with this function.
		* @returns EINVAL in case that cond isinvalid,0 otherwise.
		*/
		friend int CondWait(Cond* cond, Mutex* mutex);

};

/*
* Class for lockng mutex.
*/
class MutexLocker
{
	public:
		
		/*
		* Constructor.
		* Locks given mutex. It would be unlocked only
		* when destructor will work.
		* @param mut is mutex to lock.
		*/
		MutexLocker(Mutex* mut);

		/*
		* Destructor.
		* Unlocks mutex.
		*/
		~MutexLocker();		

	private:
		
		/*
		* Mutex that is being locked in constructor
		* and unlocked in destructor.
		*/
		Mutex* m_mut;

};

/*
* Class for working with conditional variables.
*/
class Cond
{
	public:
		
		/*
		* Constructor.
		* Creates conditional variable, and initialize it.
		*/
		Cond();


		/*
		* Atomically unlocks mutex and waits on cond.
		* If cond has not been signalled within the amount 
		* of time specified by ts, the mutex mutex is re-acquired
		* and function returns the error TIME_OUT_ERROR.
		* @param cond is conditional variable to wait.
		* @param mutex is mutex for working with this function.
		* @param ts is time to wait untill.
		* @return returns TIME_OUT_ERROR in case that cond has 
		* not been signalled, 0 otherwise.
		*/
		friend int CondTimeWait(Cond* cond,Mutex* mutex,struct timespec ts);

		/*
		* Atomically unlocks mutex and waits on cond.
		* @param cond is conditional variable to wait.
		* @param mutex is mutex for working with this function.
		* @returns EINVAL in case that cond isinvalid,0 otherwise.
		*/
		friend int CondWait(Cond* cond, Mutex* mutex);

		/*
		* Signals m_cond;
		*/
		void CondSignal();


	private:

		/*
		* Identifier for conditional variable
		*/
		pthread_cond_t m_cond;
};


#endif // #ifndef Thread_h