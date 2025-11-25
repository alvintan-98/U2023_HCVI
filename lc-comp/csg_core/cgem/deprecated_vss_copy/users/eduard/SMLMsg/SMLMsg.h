#ifndef SMLMsg_h
#define SMLMsg_h

//-----------------------------------------------------------------------------

//  Workfile:       SMLMsg.h

//-----------------------------------------------------------------------------

//  Copyright(c)    Credence Systems Armenia

//  Created:        10/12/2007 (dd/mm/yyyy)

//  Author:         Eduard Piliposyan

//  Description:    Constructing SML from SECS2 message and vice-versa

//-----------------------------------------------------------------------------



#include <exception>
#include <vector>
#include <string>
#include "SECS2MSG.h"


/**
* This exception generates when user tries get SML message
* with invalid arguments.
*/
class OutOfSMLMsgRangesError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description std::string.
	*/
	OutOfSMLMsgRangesError() throw () : m_message(
						"Invalid arguments for getting SML message"){ }
	
	/**
	* Gets the error description std::string.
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
* This exception generates when user tries get SECS2 message
* with invalid arguments.
*/
class OutOfSECS2MsgRangesError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description std::string.
	*/
	OutOfSECS2MsgRangesError() throw () : m_message(
						"Invalid arguments for getting SECS2 message"){ }
	
	/**
	* Gets the error description std::string.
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
* Class for translating SECS2 message
* to SML message.
*/
class SECS2ToSML
{
	public:

		/**	
		* Constructor.
		* This constructor gets SECS2 message buffer,and 
		* necessary parameters for constructing SML message.
		* @param buffer is SECS2 message buffer start point.
		* @param length is SECS2 message buffer length.
		* @param colDelimiter is indentation symbol.
		* @param maxArrount is maximum number of elements
		* on one row of SML message.
		* @param base is base for SML message numbers.
		*/	
		SECS2ToSML(const unsigned char* buffer,int length,char colDelimiter = '\t',
				   int maxArrCount = 10,int base = 10);

		/**
		* Destructor.
		*/
		~SECS2ToSML();

		/**			
		* This function returns part of translated SML message
		* @param startRow is row number for SML message start.
		* @param count is number of rows to be returned.		
		* @return part of SML message [startRow,startRow + count].
		* @note if given numbers for rows are out of ranges
		* then exception OutOfSMLMsgRangesError generates. 
		*/
		std::string getSmlMsgRows(int startRow,int count);

		/**			
		* This function returns translated SML message,
		* with stream and function.		
		* @param rowDelimiter is delimiter between two rows 
		* of SML message.
		* @return translated SML message.
		* @note if SECS2 message is constructed wrong then
		* WrongSECS2msgConstrError exception generates.
		*/
		std::string getSmlMsgFull();

		/**			
		* For given SECS2 message standard data type,
		* finds corresponding name in SML message standard.
		* @param tp is one of SECS2 message data types.
		* @return name of corresponding data type in SML message standard.
		*/
		static std::string SECS2MsgTypeToSML(SECS2MsgType tp);	
		
		/**
		* Sets row delimiter for SML message.
		* @param rowDelimiter is delimiter between two rows.
		*/
		void setRowDelimiter(char rowDelimiter);
		
		/**
		* This function returns SECS2 message Header Function.
		*/
		unsigned char getFunction();

		/**
		* This function returns SECS2 message Header Stream.
		*/
		unsigned char getStream();

		/**
		* This function returns SECS2 message Header W.
		*/
		bool getW();

	private:
		
		/**			
		* This function constructs string from buffer ans.
		* String is equal to number or symbol, in one of 
		* SECS2 message data types.
		* @param ans is buffer.		
		* @param base  is base for SML message numbers
		* (base can be 8,10,16).
		* @return string, that is constructed from given buffer.
		*/
		std::string makeStr(void* ans, SECS2MsgType tp,int base);

		/**			
		* This function translates all SECS2 message to SML message.		
		*/
		void SECS2MsgToSMLmsg();
		
		/**
		* This is SECS2 message, to translate to SML message.
		*/
		SECS2Msg m_SECS2msg;

		/**
		* Translated SML message array.
		* This array can be empty if SECS2 message is 
		* constructed wrong.
		*/
		std::vector <std::string> m_SMLmsg;

		/**
		* This is indentation symbol for translated SML message.
		*/
		char m_colDelimiter;

		/**
		* This is delimiter between two rows.
		*/
		char m_rowDelimiter;

		/**
		* This is is maximum number of elements
		* on one row of SML message.
		*/
		int m_maxArrCount;

		/**
		* This is is base for SML message numbers.
		*/
		int m_base;

		/**
		* This flag shows if SECS2Msg is already 
		* translated to SML message.
		*/
		bool m_isSolved;

		/**
		* Pointer to start of SECS2 message.
		*/
		unsigned char* m_memory;

};



/**
* Class for translating SML message
* to SECS2 message.
*/
class SMLToSECS2
{
	public:
		
		/**	
		* Constructor.
		* This constructor gets SML message buffer,and 
		* necessary parameters for constructing SECS2 message.
		* @param SMLmsg is SML message std::string.		
		* @param rowDelimiter is row delimiter symbol.
		* @param colDelimiter is indentation symbol.				
		* @param base is base for SML message numbers.
		*/	
		SMLToSECS2(const std::string& SMLmsg,char rowDelimiter,
			       char colDelimiter,int base);

		/**
		* Checks if given string is SMLmessage data type?
		* @param type is string to check
		* @return true if type is SML message type
		*		  false otherwise
		*/
		static bool isType(std::string type);

		/**
		* Checks if SML message is constructed correctly or not.
		* @param SMLmsg is SML message string to validate.
		* @param rowDelimiter is delimiter symbol between two rows.
		* @param colDelimiter is indentation symbol for SML message.
		* @return true if SML message is constructed correctly.
		* false, otherwise.
		*/
		static bool validate(const std::string& SMLmsg,char rowDelimiter,
			                 char colDelimiter);

		/**
		* From translated SECS2 message returns header stream.
		* @return stream of message.
		*/
		unsigned char getStream();

		/**
		* From translated SECS2 message returns header function.
		* @return function of message.
		*/
		unsigned char getFunction();

		/**
		* From translated SECS2 message returns header W.
		* @return W of message.
		*/
		bool getW();
		
		/**
		* This function returns translated SECS2 message buffer length
		* @return SECS2 message buffer length.
		*/
		int	getSECS2MsgCount();

		/**
		* This function returns part of translated SECS2 message buffer.
		* @param ptrSECS2Msg is translated SECS2 message buffer start point.
		* @param length is length of part of SECS2 message buffer,
		* that return this function.
		*/
		void getSECS2Msg(unsigned char* ptrSECS2Msg,int length);

		/**
		* This function returns translated SECS2 message.		
		* @return translated SECS2 message.
		*/
		SECS2MsgEncode getSECS2Msg();

		
	private:

		/**			
		* For given SML message standard data type,
		* finds corresponding SECS2 message standard data type.
		* @param st is data type in SML message standard.
		* @return name of corresponding SECS2 message data types.
		*/
		static SECS2MsgType SMLToSECS2MsgType(const std::string& st);

		/**
		* For given SML message type,makes corresponding message for SECS2.
		* @param st is string in SML standard.
		* @param type is SML standard data type.
		* @param buffer is SECS2 message buffer.
		*/
		static void stringToVoid(const std::string& st,const std::string& type,void*& buffer);
		
		/**
		* Increment index until finds not delimeter symbol.
		* @param SMLmsg is SML message.	
		* @param rowDelimiter is delimiter symbol between two rows.
		* @param colDelimiter is indentation symbol for SML message.
		* @param index is index to increment.
		*/
		static void stepDelim(const std::string& SMLmsg,char rowDelimiter,
			                 char colDelimiter,int& index);

		/**
		* Translates SML message to SECS2 message.		
		*/
		void SMLMsgToSECS2Msg();

		/**
		* This is SML message std::string.
		* It can be initialized only using constructor.
		*/
		std::string m_SMLmsg;

		/**
		* Translated SECS2 message.
		* This message can be not initialized, if SML message 
		* is constructed not correctly.
		*/
		SECS2MsgEncode m_SECS2msg;

		/**
		* This flag shows if SMLMsg is already 
		* translated to SECS2 message.
		*/
		bool m_isSolved;

		/*
		* This is base for SML message numbers.
		*/
		int m_base;

		/**
		* This is delimiter between two rows.
		*/		
		int m_rowDelimiter;
		
		/**
		* This is indentation symbol for SML message.
		*/		
		int m_colDelimiter;

};



#endif // #ifndef SMLMsg_h
