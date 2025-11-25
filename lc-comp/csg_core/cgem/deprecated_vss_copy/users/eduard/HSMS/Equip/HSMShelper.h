#ifndef HSMShelper_h
#define HSMShelper_h



#if defined(_MSC_VER) || defined(_MSC_EXTENSIONS)
  #define DELTA_EPOCH_IN_MICROSECS  11644473600000000Ui64
#else
  #define DELTA_EPOCH_IN_MICROSECS  11644473600000000ULL
#endif
 

#ifdef WIN32


#define HSMS_MSG_LENGTH 14


#include <exception>



/**
* This exception generates when winsock
* is not initializes.
*/
class winsockInitError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	winsockInitError() throw () : m_message("Winsock isn't initialized."){ }
	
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

	struct timezone 
	{
	  int  tz_minuteswest; /* minutes W of Greenwich */
	  int  tz_dsttime;     /* type of dst correction */
	};
	
	int gettimeofday(struct timeval *tv);
	
	int gettimeofday( struct timeval *tvp, struct timezone *tzp );

	/*
	* This is enumeration for HSMS message types.
	*/
	enum HSMSmsgType
	{	
		/**
		*  Select.req for making connection between entities.
		*/
		Select_req = 1,

		/**
		* Answer message for Select.req.
		*/
		Select_rsp = 2,

		/**
		* Message for disconnecting HSMS connection.
		*/
		Deselect_req = 3,

		/**
		* Answer message for Deselect.req
		*/
		Deselect_rsp = 4,

		/**
		* Message for checking connection between entities.
		*/
		Linktest_req = 5,

		/**
		* Answer message for Linktest.req
		*/
		Linktest_rsp = 6,

		/**
		* Message for breaking connection between entities.
		*/
		Separate_req = 7,

		/**
		* Answer message for Separate.req
		*/
		Separate_rsp = 8,

		/*
		* Message to send,if entity gets bad message.
		*/
		Reject_req = 9,

		/*
		* Other, not known message.Error.
		*/

		Other = 99,

	};
	
	/*
	* This function creates message of given type,
	* with given options.
	* @param tp is type of message to create.
	* @param ptr is message for which answer message is being created.
	* @param opt is option parameters for creating message.
	* @param numberOfMessages is number of messages already created.
	*/
	void createMessage(HSMSmsgType tp,char* ptr,char opt,int numberOfMessages);

	/*
	* Analyses and returns type of given message.
	* @param msgPtr is message to analyse.
	* @param msgLength is length of given message.
	* @return returns type of given message.
	*/
	HSMSmsgType findType(const char* msgPtr,int msgLength);

	/*
	* This function do socket initialization.
	*/
	void socketInit();


	int findTicket(char* buff);

#endif


#endif // #ifndef myTime_h
