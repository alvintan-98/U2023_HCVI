#ifndef SECS2Msg_h
#define SECS2Msg_h

//-----------------------------------------------------------------------------

//  Workfile:       SECS2Msg.h

//-----------------------------------------------------------------------------

//  Copyright(c)    Credence Systems Armenia

//  Created:        11/01/2007 (dd/mm/yyyy)

//  Author:         Eduard Piliposyan

//  Description:    SECS II Data Message Encoding and Decoding

//-----------------------------------------------------------------------------



#include <exception>


/**
* This exception generates when user tries to decode data,
* but whole data is already decoded.
*/
class DecodeFinishError: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	DecodeFinishError() throw () : m_message("Whole data is decoded!"){ }
	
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
* Exception for inside buffer length exceed.
* This exception generates when message buffer is allocated inside of object
* and user tries to encode data, that will overflow allocated buffer.
*/
class MaxBufferLengthExceeded: public std::exception
{
	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	MaxBufferLengthExceeded() throw () : 
		  m_message("Inside Buffer Maximum Length Exceeded"){ }
	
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
* Exception for outside buffer length exceed.
* It generates when buffer for encoding data message is allocated outside
* of the SECS2MsgEncode class, and allocated length is going to exceed.
* @note see also constructor SECS2MsgEncode(unsigned char* buffer, int length)
*/
class OutBuffLengthExceeded: public std::exception
{

	public:	

	/**
	* Constructor.
	* Sets error description string.
	*/
	OutBuffLengthExceeded() throw () : 
		  m_message("Outside Buffer Length Exceeded"){ }
	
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
	const char  *m_message;



};


/**
* Exception for 0 data length
* It generates when in message headers format byte, last two bits 
* (that show number of bytes of message) are 0.
* This Exception can be generated in function getCount()
* of class SECS2MsgDecode.
*/
class  DataLengthZeroError: public std::exception
{

public:	

	/**
	* Constructor.
	* Sets error description string.
	*/	
	DataLengthZeroError() throw () : m_message("Data length is 0"){ }
	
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
	const  char  *m_message;


};



/**
* Exception.
* It generates, when one tries to get not full data
* (some part of data or more then the data length).
* This exception can be generated in function getData()
* of class SECS2MsgDecode.
*/
class  SetCountError: public std::exception
{

public:		

	/**
	* Constructor.
	* Sets error description string.
	*/
	SetCountError() throw () : m_message("Data length is not equal to "
		"number of bytes you want to get"){ }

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
	const char  *m_message;

};


/**
* SECS2 Message Header component shifts.
* Values of types are equal to the number of bytes,
* that appropriate components is shifted from 
* Message Header start.
*/
enum SECS2MsgHeaderShifts 
{	
	/**
	* DevIDSh,	Device ID shift from start 
	*/
	DevIDSh = 0,

	/**
	* StreamSh,	Stream shift from start 
	*/
	StreamSh = 2,

	/**
	* WSh,	W shift from start
	*/
	WSh = 2,

	/**
	* FuncSh, Function shift from start
	*/
	FuncSh = 3,

	/**
	* PTypeSh, PType shift from start
	*/
	PTypeSh = 4,

	/**
	* STypeSh, SType shift from start
	*/
	STypeSh = 5,

	/**
	* SysBytesSh, System Bytes shift from start
	*/
	SysBytesSh = 6,

};




/**
* SECS2 Message standard data Types
* Value of types are equal to their octal codes for 
* SECS2 message standard data Types.
*/
enum SECS2MsgType 
{	
	/**
	* List,	0-byte data type
	*/
	List=000,	     

	/**
	*  Binary, 1-byte data type
	*/
	Bin=010,

	/**
	*  Boolean, 1-byte data type
	*/
	Bool=011,

	/**
	*  ASCII, 1-byte data type
	*/
	ASCII=020,

	/**
	*  JIS8, 1-byte data type
	*/
	JIS8=021,

	/**
	*  unsigned char, 2-byte data type
	*/
	Ch2=022,

	/**
	*  Signed int, 1-byte data type
	*/
	Sint1=031,

	/**
	*  Signed int, 2-byte data type
	*/
	Sint2=032,

	/**
	*  Signed int, 4-byte data type
	*/
	Sint4=034,

	/**
	*  Signed int, 8-byte data type
	*/
	Sint8=030,

	/**
	*  Unsigned int, 1-byte data type
	*/
	Uint1=051,

	/**
	*  Unsigned int, 2-byte data type		
	*/
	Uint2=052,

	/**
	*  Unsigned int, 4-byte data type
	*/
	Uint4=054,

	/**
	*  Unsigned int, 8-byte data type	
	*/
	Uint8=050,

	/**
	*  Float, 4-byte data type
	*/
	Float4=044,

	/**
	* Float, 8-byte data type
	*/
	Float8=040
	
};




/**
* Class for working with SECS2 message
* This class contains functions for working with message header and buffer.
*/
class SECS2Msg
{

public:

	/**		
	* Buffer for encoding or decoding message starts from m_ptrMsgStart, 
	* and it includes message header and message length describing bytes.
	* This function returns pointer to the start of the buffer.
	* @return pointer to start of the SECS2 message buffer.
	*/
	unsigned char* getMsgStartPtr() const;

	/**		
	* Buffer for encoding message is (m_ptrMsgStart , m_ptrMsgCurr), it means
	* that current position pointer shows point where should be putted 
	* next encoded data.
	* Current position for decode message buffer is position to decode 
	* next data.
	* @return pointer to current position of the SECS2 message buffer.
	*/
	unsigned char* getMsgCurrPtr() const;

	/**	
	* Data length is contained in first 4 bytes of message buffer.	
	* @return whole data length, including message header
	*/
	int   getMsgLength() const;

	/**	
	* Data length is contained in first 4 bytes of message buffer.
	* Message header is 10 bytes, starting from 4th byte.
	* This function returns whole data length - 10.
	* @return data length, without message header lengths
	*/
	int   getMsgDataLength() const;

	/**	
	* Sets current buffer pointer to buffer start point.
	* For decode it means starting message decoding from beginning.
	*/
	void  setCurrToMsgStart();
	
	/*
	* This function sets SECS2 message buffer start point.
	* @param buffer is point to set as start.
	*/
	void setMsgStart(unsigned char* buffer);

	/*
	* This function sets SECS2 message buffer current point.
	* @param buffer is point to set as current.
	*/
	void setMsgCurr(unsigned char* buffer);
	
	/**	
	* Device ID is first 2 bytes of message header.
	* @return Device ID 
	*/	
	short int  getDeviceID() const;

	/**	
	* Stream is 3rd byte of message header,without first bit.
	* @return Stream
	*/
	unsigned char  getStream() const;

	/**	
	* W is first bit of 3rd byte of message header.
	* @return W
	*/
	bool  getW() const;

	/**	
	* Function is 4th byte of message header.
	* @return Function
	*/
	unsigned char  getFunction() const;

	/**	
	* Ptype is 5th byte of message header.
	* @return Ptype
	*/
	unsigned char  getPtype() const;

	/**	
	* Stype is 6th byte of message header.
	* @return Stype
	*/
	unsigned char  getStype() const;

	/**	
	* SystemBytes are bytes 6 - 10 of message header.
	* @return SystemBytes
	*/
	int   getSystemBytes() const;

	/**	
	* Sets Device ID, that is first 2 bytes of message header.
	* @param device, which is Device ID to set
	*/
	void  setDeviceID(short int device);

	/**	
	* Sets stream, that is 3rd byte of message header, without first bit.
	* @param stream, which is Stream to set
	*/
	void  setStream(unsigned char stream);

	/**	
	* Sets w, that is first bit of 3rd byte of message header.
	* @param w, which is W to sets
	*/
	void  setW(bool w);

	/**	
	* Sets function, that is 4th byte of message header.
	* @param function, which is function to set
	*/
	void  setFunction(unsigned char function);

	/**	
	* Sets Ptype, that is 5th byte of message header.
	* @param ptype, which is Ptype to set
	*/
	void  setPtype(unsigned char ptype);

	/**	
	* Sets Stype, that is 6th byte of message header.
	* @param stype, which is Stype to set
	*/
	void  setStype(unsigned char stype);

	/**	
	* Sets SystemBytes, that are byte 6-10 of message header.
	* @param sysBytes, which is SystemBytes to set
	*/
	void  setSystemBytes(int sysBytes);


						//---- Static Funtions----//

	/**	
	* This function gets message buffer and founds Device ID 
	* from message header.
	* Device ID is first 2 bytes of message header.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return Device ID
	*/	
	static short int  getDeviceID(const unsigned char* msgPtr, int length);

	/**	
	* This function gets message buffer and founds Stream 
	* from message header.
	* Stream is 3rd byte of message header,without first bit.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return Stream
	*/
	static unsigned char  getStream(const unsigned char* msgPtr, int length);

	/**	
	* This function gets message buffer and founds W 
	* from message header.
	* W is first bit of 3rd byte of message header.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return W
	*/
	static bool  getW(const unsigned char* msgPtr, int length);

	/**	
	* This function gets message buffer and founds Function
	* from message header.
	* Function is 4th byte of message header.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return Function
	*/
	static unsigned char  getFunction(const unsigned char* msgPtr, int length);

	/**	
	* This function gets message buffer and founds Ptype
	* from message header.
	* Ptype is 5th byte of message header.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return Ptype
	*/
	static unsigned char  getPtype(const unsigned char* msgPtr, int length);

	/**	
	* This function gets message buffer and founds Stype 
	* from message header.
	* Stype is 6th byte of message header.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return Stype
	*/
	static unsigned char  getStype(const unsigned char* msgPtr, int length);

	/**	
	* This function gets message buffer and founds System Bytes 
	* from message header.
	* SystemBytes are bytes 6 - 10 of message header.
	* @para, msgPtr is data message buffer.
	* @para, length is number of bytes of data message buffer.
	* @return SystemBytes
	*/
	static int   getSystemBytes(const unsigned char* msgPtr, int length);
	

	/**	
	* This function returns number of bytes of SECS2Msg standard data type.
	* SECS2 message standard data types are described in SECS2MsgType.
	* @param   tp, which is one of SECS2Msg standard data types
	* @return  number of bytes of type tp
	*/	
	static unsigned char numberBytes(SECS2MsgType tp);
	
	/**
	* Checks if whole message is decoded or not ?
	* True means that whole data is decoded
	* False otherwise
	*/
	bool isFinish() const;

	/**
	* Checks if whole message is decoded or not for static message?
	* True means that whole data is decoded
	* False otherwise
	*/
	static bool isCheckFinish(unsigned char*& ptrMsgStart,unsigned char*& ptrMsgCurr,
							 int& lastCount,SECS2MsgType& lastType,int &length);
	
	/**
	* Checks if current data type is constructed correctly.
	* True means that data type is constructed correctly,
	* False otherwise.
	*/

	static bool checkDataType(unsigned char*& ptrMsgStart,unsigned char*& ptrMsgCurr,
							 int& lastCount,SECS2MsgType& lastType);

	/**
	* Checks if current data count is constructed correctly.
	* True means that data count is constructed correctly,
	* False otherwise.
	*/
	static bool checkDataCount(unsigned char*& ptrMsgStart,unsigned char*& ptrMsgCurr,
							 int& lastCount,SECS2MsgType& lastType,int &length);

	/**
	* Checks if current data is constructed correctly.
	* True means that data is constructed correctly,
	* False otherwise.
	*/
	static bool checkData(unsigned char*& ptrMsgStart,unsigned char*& ptrMsgCurr,
							 int& lastCount,SECS2MsgType& lastType,int &length);
	
	/**
	* Checks if SECS2 message is constructed correctly.
	* True means that message is constructed correctly
	* False otherwise
	*/
	static bool validate(unsigned char* buffer,int length);

protected:

	/**	
	* Message buffer start pointer. 
	* This is pointer to encode or decode message buffer start
	*/	
	unsigned char* m_ptrMsgStart;

	/**	
	* Message buffer current position pointer.
	* Buffer for encoding message is (m_ptrMsgStart , m_ptrMsgCurr), it means
	* that current position pointer shows point where should be putted 
	* next encoded data.
	* Current position for decode message buffer is position to decode 
	* next data.
	*/	
	unsigned char* m_ptrMsgCurr;

};




/**
* Class For SECS2 Message Encoding.
* This class inherits class SECS2Msg.
*/
class SECS2MsgEncode : public SECS2Msg
{	

public:

	/**	
	* Constructor.
	* This constructor allocates buffer of length MAX_ENCODE_MSG_LENGTH 
	* starting from m_ptrMsgStart.If user tries to encode more then 
	* allocated buffer length, then exception 
	* MaxBufferLengthExceeded will be generated.
	*/	
	SECS2MsgEncode();	

	/**	
	* Constructor.
	* This constructor gets allocated buffer of given length.
	* If user tries to encode more then
	* allocated buffer length, then exception OutBuffLengthExceeded
	* will be generated.
	* @param buffer is encode message buffer start point.
	* @param length is encode message buffer length.
	*/		
	SECS2MsgEncode(unsigned char* buffer, int length);

	/**	
	* Copy constructor	
	* @param obj is SECS2MSgEnocde object to copy.
	*/	
	SECS2MsgEncode(const SECS2MsgEncode& obj);

	/**	
	* Operator =.
	* @param obj is SECS2MSgEnocde object to copy.
	*/	
	SECS2MsgEncode& operator =(const SECS2MsgEncode& obj);

	/**	
	* Destructor.
	* if encode message buffer is allocated inside the object then this 
	* destructor will delete allocated memory.
	*/	
	~SECS2MsgEncode();

	/**		
	* This function encodes data of given type and size, 
	* puts starting from m_ptrMsgCurr, and shifts m_ptrMsgCurr to 
	* end of encoded data.	
	* @param  tp, which is type of data to set
	* @param  count, size of buffer
	* @param  buffer, data message buffer to encode
	*/	
	void setData(SECS2MsgType tp, int count, const void* buffer = NULL);
	

private:
	
	/**	
	* Define if message buffer was allocated inside the object or outside.
	* True  means buffer was allocated inside the object.
	* False otherwise.
	*/	
	bool m_memory;

	/**	
	* If encode message buffer was allocated outside of the object,
	* then this contains length of allocated buffer.
	*/	
	int m_maxBuffLength;

};




/**
* Class For SECS2 Message Decoding
* This class inherits class SECS2Msg.
*/
class SECS2MsgDecode : public SECS2Msg
{		

public:		

	/**
	* Constructor
	* This constructor gets TCP/IP buffer to decode.
	* @param buffer is TCP/IP buffer start point.
	* @param length is buffer length.
	*/	
	SECS2MsgDecode(unsigned char* buffer, int length);

	/**
	* Defines number of elements of next data to be decoded.
	* This function doesn't shift current position,it means it would return
	* same value while user doesn't call function getData().
	* @return number of elements of current data.
	* @note if whole data is already decoded then exception 
	* DecodeFinishError will be generated.
	*/
	int	  getDataCount();
	
	/**
	* Defines type of next data to be decoded.
	* This function doesn't shift current position,it means it would return
	* same value while user doesn't call function getData().
	* @return type of next data to be decoded.
	* @note if whole data is already decoded then exception 
	* DecodeFinishError will be generated.
	*/
	SECS2MsgType getDataType();

	/**
	* This function decodes data and returns.
	* If count is not equal to real length of data then exception
	* SetCountError will be generated.	
	* @param buffer decoded data buffer
	* @param count  number of elements to decode	
	* @note If whole data is already decoded then exception 
	* DecodeFinishError will be generated.
	* @note This function must be called for List to shift current position.	
	*/
	void  getData(void* buffer, int count);


private:

	/**
	* Number of elements of last decoded data.
	* During decoding m_lastCount remembers number of elements of
	* last decoded data.
	*/	
	int m_lastCount;		

	/**
	* Type of last decodeddata.
	* During decoding m_lastType remembers type of last decoded data.
	*/	
	SECS2MsgType m_lastType;

};




#endif // #ifndef SECS2Msg_h