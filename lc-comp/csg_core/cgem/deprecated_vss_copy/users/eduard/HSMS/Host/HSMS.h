#ifndef HSMS_h
#define HSMS_h

//-----------------------------------------------------------------------------

//  Workfile:       HSMS.h

//-----------------------------------------------------------------------------

//  Copyright(c)    Credence Systems Armenia

//  Created:        08/07/2007 (dd/mm/yyyy)

//  Author:         Eduard Piliposyan

//  Description:    HSMS protocol

//-----------------------------------------------------------------------------

#include <exception>
#include <queue>
#include "Thread.h"
#include "HSMShelper.h"
#include "Select.h"

#define SEND_MSG_MAX_LENGTH 40
#define MAX_NUMBER_OF_DATA_MSG 40

struct HSMSMsg
{
	char msg[SEND_MSG_MAX_LENGTH];

	int length;

	int ticketNum;

	bool isDataMsg;

};

/**
* This exception generates when 
* one side can't connect to other.
*/
class TCPConnectError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	TCPConnectError() throw () : m_message("Error During TCP/IP Connect"){ }
	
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
* This exception generates when 
* socket can't be created.
*/
class SocketCreateError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	SocketCreateError() throw () : m_message("Can't create Socket"){ }
	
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
* Class for sending and receiving HSMS
* messaged.
*/
class HSMS
{
	public:		
		
		/**
		* Creats Data message with data arr and sends given message
		* to other side of connection.		
		* @param arr is message to send
		* @param length is length of the message to send.		
		* @return ticket number of Data message.
		*/
		int sendDataMsg(char SECSWandStream,char SECSfunction,
			             const char* arr, int length);

		int sendDataReplyMsg(const char* headerMsg,char* msg,int lnegth);

		/*
		* Checks if answer message for message 
		* with given ticket have been recieved or not.
		* @param ticket ticket number of message
		* @return true,false
		*/
		bool rcvDataMsg(int ticket,HSMSMsg msg);

		/*
		* Constructor.
		*/
		HSMS();

	protected:

		/**
		* Receivs maximum maxLength bytes message 
		* from given socket.
		* @param sockDescr is socket descripter of other side.
		* @param arr is received message buffer.
		* @param maxLength is maximal number of bytes to receive.
		* @return -1 if message was not received correctly, and 
		*         length of therwise.
		*/
		static int rcv(SOCKET sck,char* arr,int maxLength);

		/*
		* This function sends messages to other side.		
		* @param ptr is pointer for getting parameters.
		* @note this function works in his own thread.
		*/
		static void* sendingMsg(void* ptr);

		/**
		* Sends given message to other side of connection.
		* @param arr is message to send.
		* @param length is length of the message to send.
		* @return SOCKET_ERROR if connection between host
		* and equipment has been disconnected and 0 otherwise.
		*/
		int sendControlMsg(const char* arr, int length);

		/**
		* Sends given message to other side of connection 
		* with given socket descripter.
		* @param sockDescr is socket descripter of other side.
		* @param arr is message to send
		* @param length is length of the message to send.
		* @return 0 if message was not sended correctly, and 1 otherwise.
		*/
		static int sendMsg(SOCKET sockDescr, const char* arr, int length);

				/*
		* This is virtual function that gets all information
		* about state changing.
		* @param msg is message that contains infomration 
		*            about state changing
		*/
		virtual void stateChangeLog(const char *msg,int length){}

		/*
		* This is virtual function that gets all informations
		* about data message exchange.
		* @param msg is message that contains infomration 
		*            about data message exchange.
		*/
		virtual void dataMsgLog(const char *msg,int length){}

		/*
		* This is virtual function that gets all informations
		* about any recieved message.
		* @param msg is message that contains infomration 
		*            about recieved messages.
		*/
		virtual void msgGetLog(const char *msg,int length){}

		/*
		* This is virtual function that gets all informations
		* about any sended message.
		* @param msg is message that contains infomration 
		*            about sended messages.
		*/
		virtual void msgSendLog(const char *msg,int length){}

		/*
		* This is virtual function that gets all log informations.
		* @param msg is message that contains log infomration.
		*/
		virtual void allInformLog(const char *msg,int length){}

		/*
		* This is state of entity.
		* It can be Not Connected,Connected Not Selected,Selected.
		* m_state == 1 for Not Connected
		* m_state == 2 for Connected Not Selected
		* m_state == 3 for Selected
		*/
		int m_state;		

		/*
		* Number of sende messages.
		*/
		int m_numberOfMessages;

		/*
		* Connection PORT.
		*/
		int m_port;

		/*
		* Connection IP.
		*/
		char* m_ip;

		/*
		* This is message box for sending and receiving
		* small messages between threads.
		*/
		int m_messageBox;

		/*
		* This is message box for sending and receiving
		* big data between threads.
		*/
		char* m_messagePtr;

		/*
		* Mutex for making connection between host 
		* and equipment.
		*/
		Mutex m_conditionSelectMutex;
		
		/*
		* Conditional variable for making connection between host 
		* and equipment.
		*/
		Cond  m_conditionCond;

		/*
		* This is other side socket descriptor.
		*/
		SOCKET m_sockDescr;	

		/*
		* This is queue of messages to send to the other side.
		*/
		std::queue <HSMSMsg> m_msgQueue;

		/*
		* False -  if Connection between host and 
		* equipment is on disconnect state, and true otherwise.
		*/
		bool m_isConnected;

		Timer m_dataMsgTimer;

		HSMSMsg m_messages[MAX_NUMBER_OF_DATA_MSG];

		bool m_isMsg[MAX_NUMBER_OF_DATA_MSG];

		int m_numberOfDataMsg;

		int m_timeForAnswerMsg;

};

struct hostParam
{
	int port;
	char* ip;
	int timeRsp;
	int timeReq;
	int timeLinktest;
	int answerTime;
};


/*
* Class for automatic work with
* host using HSMS.
*/
class HSMShost : public HSMS
{
	public:

		/*
		* Constructer.
		* @param port is connection equipment PORT number
		* @param ip   is connection equipment IP
		* @param timeRsp is time limit to wait rsp message from equipment.
		* @param timeReq is time limit to wait req message from equipment.
		* @param timeLinktest is time period to send linktest.req 
		*         message to equipment.
		*/
		HSMShost(hostParam hs);				

		/*
		* Destructer.
		*/
		~HSMShost();

		/*
		* This function separates connection between 
		* host and equiment.It sends Separate.req
		* message to equipment.
		*/
		void SeparateConnection();

		void Connect();

	private:

		/*
		* This function receives messages from equipment,
		* analyse them and sends answer messages.
		* @param ptr is pointer for getting parameters.
		* @note this function works in his own thread.
		*/
		static void* rcvMsg(void*);

		/*
		* This function makes connection between 
		* host and equipment
		* @param ptr is pointer for getting parameters.
		* @note this function works in his own thread.
		*/
		static void* connectToEquip(void* ptr);	

		/*
		* This function periodical sends linktest.req messages
		* to equipment, and in case that doesn't receive linktest.rsp
		* in time, separates connection.
		* @param ptr is pointer for getting parameters.
		* @note this function works in his own thread.
		*/	
		static void* linktest(void *ptr);

		/*
		* This function sets m_state to new state.
		* @param newState is new state to set.
		*/
		void setState(int newState);

		/*
		* This function works if m_state is Not Connected
		* and it sets to state Connected Not Selected.It makes
		* connection between host and equipment.In case
		* that connection can't be established Not Connected state
		* sets to m_state.
		*/
		void notConnToNotSelected();

		/*
		* This function works if m_state is Connected Not Selected
		* and it sets to state Selected.It sends Select.rew and waits 		
		* for appropriate message.
		*/
		void notSelectedToSelected();

		/*
		* This function works if m_state is Connected Not Selected
		* and it sets to state Not Connected.It breaks connection 
		* between host and equipment,closes all open threads, and 
		* set m_state to Not Connected.
		*/
		void notSelectedToNotConnected();

		/*
		* This function works if m_state is Selected
		* and it sets to state Not Connected.It breaks connection 
		* between host and equipment,closes all open threads, and 
		* set m_state to Not Connected.
		*/
		void selectedToNotConnected();
		
		/*
		* This function analyse given message, and sends appropriate
		* answer message to equipment.
		* @param inBuff is pointer for buffer with message to ananlyse.
		* @param length is length of message to analyse,
		*/
		void HSMShostAnalyse(char *inBuff,int length);		

		bool m_separate;

		/*
		* This is type of message that host is waiting.
		*/
		HSMSmsgType m_msgWaitingFor;

		/*
		* Time limit to wait rsp message from equipment.
		*/
		int m_timeForWaitingRspMsg;

		/*
		* Time limit to wait req message from equipment.
		*/
		int m_timeForWaitingReqMsg;

		/*
		* Time period to send linktest.req message to equipment.
		*/
		int m_timeForSendingLinktestReq;

};


#endif // #ifndef HSMS_h
