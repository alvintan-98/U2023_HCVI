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
#include "Select.h"

#define MAX_LISTEN 3	

#define MAX_BUF_LENGTH 40

#define SEND_MSG_MAX_LENGTH 40

#define MAX_NUMBER_OF_DATA_MSG 40

#define HSMS_NOT_CONNECTED 1
#define HSMS_CONNECTED_NOT_SELECTED 2
#define HSMS_SELECTED 3
#define HSMS_HEADER_LENGTH 14

#define DEFUALT_TIME_REQ 500
#define DEFUALT_PORT_NUM 5010
#define DEFUALT_ANSWER_TIME 100
//#define MAXINT 2147483647


struct HSMSMsg
{
	char msg[MAX_BUF_LENGTH];

	int length;

	int ticketNum;

	bool isDataMsg;	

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
		std::priority_queue <HSMSMsg> m_msgQueue;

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

/*
* Class for automatic work with
* equipment using HSMS.
*/
class HSMSequip : public HSMS
{
	public:
		/*
		* Constructor.
		* @param port_num is port number for 
		*        making connection with host.
		* @param timeReq is time limit 
		*        to wait req message from host.
		*/
		HSMSequip(int port_num = DEFUALT_PORT_NUM,int timeReq = DEFUALT_TIME_REQ,
			      int timeForAnswerMsg = DEFUALT_ANSWER_TIME);
		
		/*
		* Destructor.
		*/
		~HSMSequip();
		
		/*
		* This function separates connection between 
		* host and equiment.It sends Separate.req
		* message to host.
		*/
		void SeparateConnection();

	private:
		
		/*
		* This function receives messages from host,
		* analyse them and sends answer messages.
		* @param ptr is pointer for getting parameters.
		* @note this function works in his own thread.
		*/
		static void* rcvMsg(void* ptr);

		/*
		* This function makes connection between 
		* host and equipment
		* @param ptr is pointer for getting parameters.
		* @note this function works in his own thread.
		*/
		static void* connectToHost(void* ptr);		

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
		* and it sets to state Selected.It gets Select.req and answers
		* with appropriate message.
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
		* answer message to host.
		* @param inBuff is pointer for buffer with message to ananlyse.
		* @param length is length of message to analyse,
		*/
		void HSMSequipAnalyse(char *inBuff,int length);

		/*
		* Time limit to wait req message from host.
		*/
		int m_timeForWaitingReqMsg;

			
};


#endif // #ifndef HSMS_h
