#ifndef myThread_h
#define myThread_h


#include <exception>

/**
* This exception generates when myThread 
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
* This exception generates when myThread 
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

class myThread
{
	public:

		myThread(void * (*start_routine)(void *), void * arg);

		void myJoin();

		static bool myCondTimeWait(pthread_cond_t *cond,pthread_mutex_t *mutex,int timeSec,
							bool& conditionWhile);

		~myThread();

	private:

		pthread_t threadPtr;

};


#endif // #ifndef myThread_h