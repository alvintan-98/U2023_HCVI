#include "SECS2Msg.h"
#include <WinSock2.h>
#include <stack>
#include <iostream>

#ifdef WIN32

	#define is_bigEndian 0 		// Determining LittleEndian?
	#define int64 __int64 		

#else

	#define is_bigEndian 1		// Determining BigEndian?
	#define int64 long long		

#endif


#define ntohll(x) (is_bigEndian) ? x : \
(((int64)(ntohl((int)((x << 32) >> 32))) << 32) | \
(unsigned int)ntohl(((int)(x >> 32))))


#define htonll(x) ntohll(x)



// Maximum Length of Message
const int MAX_ENCODE_MSG_LENGTH = 100000;


// Number of bytes of Message Length
const int NUM_OF_MSG_LENGTH_BYTES = 4;		


// Number of bytes of Message Length
const int NUM_OF_MSG_HEADER_LENGTH_BYTES = 10;



//-----------------------------------SECS2Msg-------------------------------//


//------ Pointer Functions -------//

int SECS2Msg::getMsgLength() const
{		
	return ntohl(*(int*)m_ptrMsgStart);				
}

int SECS2Msg::getMsgDataLength() const
{
	return ntohl((*(int*)m_ptrMsgStart)) - NUM_OF_MSG_HEADER_LENGTH_BYTES;					
}

unsigned char* SECS2Msg::getMsgStartPtr() const
{
	return m_ptrMsgStart;
}

unsigned char* SECS2Msg::getMsgCurrPtr() const
{
	return m_ptrMsgCurr;
}

void SECS2Msg::setCurrToMsgStart()
{
	m_ptrMsgCurr = m_ptrMsgStart;
}

void SECS2Msg::setMsgStart(unsigned char* buffer)
{
	m_ptrMsgStart = buffer;
}

void SECS2Msg::setMsgCurr(unsigned char* buffer)
{
	m_ptrMsgCurr = buffer;
}


//------  Functions ------------//

unsigned char SECS2Msg::numberBytes(SECS2MsgType tp)
{
	if (tp == List  )  return 0;
	if (tp == Bin   )  return 1;
	if (tp == Bool  )  return 1;
	if (tp == ASCII )  return 1;
	if (tp == JIS8  )  return 1;
	if (tp == Ch2   )  return 2;
	if (tp == Sint1 )  return 1;
	if (tp == Sint2 )  return 2;
	if (tp == Sint4 )  return 4;
	if (tp == Sint8 )  return 8;
	if (tp == Uint1 )  return 1;
	if (tp == Uint2 )  return 2;
	if (tp == Uint4 )  return 4;
	if (tp == Uint8 )  return 8;
	if (tp == Float4)  return 4;	
	return 8; // if (tp == Float8)  
}

short int SECS2Msg::getDeviceID() const
{
	return 	ntohs(*(short int*)(m_ptrMsgStart +
				NUM_OF_MSG_LENGTH_BYTES + DevIDSh));				
}	

bool SECS2Msg::getW() const
{
	return 	(*(m_ptrMsgStart +
		NUM_OF_MSG_LENGTH_BYTES + WSh) & ((unsigned char)1<<7))!=0;
}

unsigned char SECS2Msg::getStream() const
{
	return 	*(m_ptrMsgStart + 
		NUM_OF_MSG_LENGTH_BYTES + StreamSh) & ~((unsigned char)1<<7);
}

unsigned char SECS2Msg::getFunction() const
{
	return *(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + FuncSh);
}

unsigned char SECS2Msg::getPtype() const
{
	return *(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + PTypeSh);
}

unsigned char SECS2Msg::getStype() const
{
	return *(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + STypeSh);
}

int SECS2Msg::getSystemBytes() const
{
	return ntohl(*(int*)(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES +SysBytesSh));
}

void SECS2Msg::setDeviceID(short int p)
{	
	*(short int*)(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + DevIDSh)= htons(p);
}

void SECS2Msg::setFunction(unsigned char p)
{
	*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + FuncSh)=p;
}

void SECS2Msg::setPtype(unsigned char p)
{
	*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + PTypeSh)=p;
}

void SECS2Msg::setStype(unsigned char p)
{
	*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + STypeSh)=p;
}

void SECS2Msg::setSystemBytes(int p)
{
	*((int*)(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + SysBytesSh)) = htonl(p);
}
void SECS2Msg::setW(bool p)

{
	if (p)	
		(*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + WSh)) |= 1 << 7;
	else
		(*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + WSh)) &= ~(1 << 7);
}

void SECS2Msg::setStream(unsigned char p)
{
	bool rem = ((*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + StreamSh))
				& (1 << 7))!=0;
	(*(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES + StreamSh)) = p;
	setW(rem);
}




short int SECS2Msg::getDeviceID(const unsigned char* msgPtr, int length)
{
	return ntohs(*(short int*)(msgPtr + NUM_OF_MSG_LENGTH_BYTES + DevIDSh));				
}	

bool SECS2Msg::getW(const unsigned char* msgPtr, int length)
{
	return (*(msgPtr + NUM_OF_MSG_LENGTH_BYTES + WSh) & 
				((unsigned char)1<<7))!=0;
}

unsigned char SECS2Msg::getStream(const unsigned char* msgPtr, int length)
{
	return *(msgPtr + NUM_OF_MSG_LENGTH_BYTES + StreamSh) & 
			~((unsigned char)1<<7);
}

unsigned char SECS2Msg::getFunction(const unsigned char* msgPtr, int length)
{
	return *(msgPtr + NUM_OF_MSG_LENGTH_BYTES + FuncSh);
}

unsigned char SECS2Msg::getPtype(const unsigned char* msgPtr, int length)
{
	return *(msgPtr + NUM_OF_MSG_LENGTH_BYTES + PTypeSh);
}

unsigned char SECS2Msg::getStype(const unsigned char* msgPtr, int length)
{
	return *(msgPtr + NUM_OF_MSG_LENGTH_BYTES + STypeSh);
}

int SECS2Msg::getSystemBytes(const unsigned char* msgPtr, int length)
{
	return ntohl(*(int*)(msgPtr + NUM_OF_MSG_LENGTH_BYTES + SysBytesSh));
}


//-----------------------------------SECS2MsgEncode-------------------------//

SECS2MsgEncode::SECS2MsgEncode()
{
	m_ptrMsgStart=new unsigned char[MAX_ENCODE_MSG_LENGTH];
	m_ptrMsgCurr =
		(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES
					   + NUM_OF_MSG_HEADER_LENGTH_BYTES);
	m_memory = true;
	*(int*)m_ptrMsgStart = htonl((int)NUM_OF_MSG_HEADER_LENGTH_BYTES);	
	for (int it = NUM_OF_MSG_LENGTH_BYTES;it < NUM_OF_MSG_LENGTH_BYTES + 
										   NUM_OF_MSG_HEADER_LENGTH_BYTES;it++)
		m_ptrMsgStart[it] = 0;

}

SECS2MsgEncode::SECS2MsgEncode(unsigned char* ptr, int length)
{
	m_ptrMsgStart=ptr;
	m_ptrMsgCurr = 
		(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES 
					   + NUM_OF_MSG_HEADER_LENGTH_BYTES );	
	*(int*)m_ptrMsgStart = htonl((int)NUM_OF_MSG_HEADER_LENGTH_BYTES);	
	for (int it = NUM_OF_MSG_LENGTH_BYTES;it < NUM_OF_MSG_LENGTH_BYTES + 
										   NUM_OF_MSG_HEADER_LENGTH_BYTES;it++)
		m_ptrMsgStart[it] = 0;
	m_memory = false;
	m_maxBuffLength = length;
	
}

SECS2MsgEncode::SECS2MsgEncode(const SECS2MsgEncode& obj)
{	
	if (this!=&obj)
	{
		m_ptrMsgStart=new unsigned char[MAX_ENCODE_MSG_LENGTH];
		m_ptrMsgCurr =
			(m_ptrMsgStart + (obj.getMsgCurrPtr() - obj.getMsgStartPtr()));
		m_memory = true;		
		for (int it = 0; it<obj.getMsgCurrPtr() - obj.getMsgStartPtr();it++)
			m_ptrMsgStart[it] = obj.getMsgStartPtr()[it];
	}
}

SECS2MsgEncode& SECS2MsgEncode::operator =(const SECS2MsgEncode& obj)
{
	if (this!=&obj)
	{
		delete [] m_ptrMsgStart;
		m_ptrMsgStart=new unsigned char[MAX_ENCODE_MSG_LENGTH];
		m_ptrMsgCurr =
			(m_ptrMsgStart + (obj.getMsgCurrPtr() - obj.getMsgStartPtr()));
		m_memory = true;		
		for (int it = 0; it<obj.getMsgCurrPtr() - obj.getMsgStartPtr();it++)
			m_ptrMsgStart[it] = obj.getMsgStartPtr()[it];
	}
	return (*this);
}

SECS2MsgEncode::~SECS2MsgEncode()
{	
	if (m_memory)
		delete [] m_ptrMsgStart;	
}

void SECS2MsgEncode::setData(SECS2MsgType tp, int n, const void* ptr)
{	
	unsigned char numSize = numberBytes(tp);
	unsigned char rem = tp;
	rem <<= 2;		
	int nByte = n * (numSize);
	if (numSize == 0)				// If Type is List
		nByte = n;

	
	if (!m_memory && m_ptrMsgCurr - m_ptrMsgStart + nByte + 2 >= m_maxBuffLength)
		throw OutBuffLengthExceeded();	
		
	if (m_memory && m_ptrMsgCurr - m_ptrMsgStart + nByte + 2>=MAX_ENCODE_MSG_LENGTH)
			throw MaxBufferLengthExceeded();	

	if ( nByte < 256 )				// If number of length bytes is 1byte number
	{
		rem |= (unsigned char)1;
		*(m_ptrMsgCurr) = rem;	
		*(m_ptrMsgCurr + 1) = (unsigned char)nByte;
		m_ptrMsgCurr = m_ptrMsgCurr + 2;
	}
	else
		if ( nByte < 256*256 )		// If number of length bytes is 2byte number
		{			
			rem |= (unsigned char)2;
			*(m_ptrMsgCurr) = rem;				
			*((short int*)(m_ptrMsgCurr + 1)) = htons((short int)nByte);			
			m_ptrMsgCurr = m_ptrMsgCurr + 3;			
		}
		else						// If number of length bytes is 3byte number
		{
			rem |= (unsigned char)3;
			*(m_ptrMsgCurr) = rem;	
			*((int*)(m_ptrMsgCurr + 1)) = htonl((int)nByte);
			*((int*)(m_ptrMsgCurr + 1)) >>=8;						
			m_ptrMsgCurr = m_ptrMsgCurr + 4;
		}		
	if (numSize ==0)
	{
		*((int*)m_ptrMsgStart) = htonl((int)(m_ptrMsgCurr - m_ptrMsgStart));
		return;
	}
	int step = numSize;			// Number of bytes of type tp
	
	for (int i = 0; i < nByte; i += step )
	{		
		if (step==1)		   // Encoding 1 byte information
			*(m_ptrMsgCurr + i) = *((unsigned char*)ptr + i);
		if (step==2)		   // Encoding 2 byte information
			*((short int*)(m_ptrMsgCurr + i)) = 
							   htons(*((short int*)((unsigned char*)ptr + i)));
		if (step==4)		   // Encoding 4 byte information
			*((int*)(m_ptrMsgCurr + i)) =
							htonl(*((int*)((unsigned char*)ptr + i)));
		if (step==8)		   // Encoding 8 byte information
			*((int64*)(m_ptrMsgCurr + i)) = 
							   htonll(*((int64*)((unsigned char*)ptr + i)));		
	}	
	m_ptrMsgCurr = m_ptrMsgCurr + nByte;

	// Changing message buffer length
	*((int*)m_ptrMsgStart) = htonl((int)(m_ptrMsgCurr - m_ptrMsgStart));
}


//-----------------------------------SECS2MsgDecode-------------------------//


SECS2MsgDecode::SECS2MsgDecode(unsigned char* ptr, int n)
{
	m_ptrMsgStart=ptr;
	m_ptrMsgCurr=(m_ptrMsgStart + NUM_OF_MSG_LENGTH_BYTES
							    + NUM_OF_MSG_HEADER_LENGTH_BYTES );
	*(int*)m_ptrMsgStart = htonl(n);
	unsigned char tp = *(m_ptrMsgCurr);
	tp >>= 2;				
	m_lastType = (SECS2MsgType)tp;	
}


SECS2MsgType SECS2MsgDecode::getDataType()
{
	if (isFinish())						// There is nothing to decode			
		throw DecodeFinishError();	
	unsigned char tp = *(m_ptrMsgCurr);
	tp >>= 2;				
	m_lastType = (SECS2MsgType)tp;
	return m_lastType;	
	
}

int SECS2MsgDecode::getDataCount()
{		
	if (isFinish())						// There is nothing to decode
		throw DecodeFinishError();
	int nByte = *m_ptrMsgCurr & (unsigned char)3;

	
	m_ptrMsgCurr = m_ptrMsgCurr + 1;
	
	
	if (nByte == 0)	
			throw  DataLengthZeroError  ();	  // Data Length must not be 0 !
	
	int rem = *(m_ptrMsgCurr);	 // When nByte == 1	
	
	if (nByte == 2) 
		rem = ntohs(*(short int*)m_ptrMsgCurr);	
	else
		if (nByte == 3) rem = ntohl(*(int*)(m_ptrMsgCurr))>>8;
	
	int step = numberBytes(m_lastType);

	if (step != 0)
		rem /= step;	


	m_lastCount = rem;	
	m_ptrMsgCurr = m_ptrMsgCurr - 1;
	return rem;	
}

void SECS2MsgDecode::getData(void* ptr, int n)
{		
	if (m_lastType == List)
	{
		m_ptrMsgCurr = m_ptrMsgCurr + (*m_ptrMsgCurr & (unsigned char)3) + 1;
		return;
	}
	
	if (isFinish())						// There is nothing to decode
		throw DecodeFinishError();
	int step = numberBytes(m_lastType);
	int nByte = n * step;
									  
	if (m_lastCount != n )			 		      // Data length must be n !!!
			throw SetCountError ();	

	m_ptrMsgCurr = m_ptrMsgCurr + (*m_ptrMsgCurr & (unsigned char)3) + 1;

	for (int i = 0; i < nByte;i += step)
	{
		if (step==1)			// Decoding 1 byte information
			*((unsigned char*)ptr + i) = *(m_ptrMsgCurr + i);
		if (step==2)			// Decoding 2 byte information
			*((short int*)((unsigned char*)ptr + i)) = 
								  ntohs(*((short int*)(m_ptrMsgCurr + i)));
		if (step==4)			// Decoding 4 byte information
			*((int*)((unsigned char*)ptr + i)) = 
									ntohl(*((int*)(m_ptrMsgCurr + i)));		
		if (step==8)			// Decoding 8 byte information
			*((int64*)((unsigned char*)ptr + i)) = 
								   ntohll(*((int64*)(m_ptrMsgCurr + i)));
	}
	m_ptrMsgCurr = m_ptrMsgCurr + nByte;
}

bool SECS2Msg::isFinish()  const
{
	if (m_ptrMsgCurr - m_ptrMsgStart >=(*this).getMsgLength())
		return true;
	return false;
}

bool SECS2Msg::isCheckFinish(unsigned char*& s_ptrMsgStart,
							 unsigned char*& s_ptrMsgCurr,
							 int& s_lastCount,SECS2MsgType& s_lastType,int &length)
{
	if (s_ptrMsgCurr - s_ptrMsgStart + 2 >= length)
		return true;
	return false;
}

bool SECS2Msg::checkDataType(unsigned char*& s_ptrMsgStart,
							 unsigned char*& s_ptrMsgCurr,
							 int& s_lastCount,SECS2MsgType& s_lastType)
{
	unsigned char tp = *(s_ptrMsgCurr);
	tp >>= 2;	
	if (tp == List  || tp == Bin   || tp == Bool   || tp == ASCII ||
		tp == JIS8  || tp == Ch2   || tp == Sint1  || tp == Sint2 ||
		tp == Sint4 || tp == Sint8 || tp ==	Uint1  || tp == Uint2 ||
		tp == Uint4 || tp == Uint8 || tp ==	Float4 || tp ==	Float8)
	{
		s_lastType = (SECS2MsgType)tp;
		return true;
	}
	return false;
}

bool SECS2Msg::checkDataCount(unsigned char*& s_ptrMsgStart,
							  unsigned char*& s_ptrMsgCurr,
							  int& s_lastCount,SECS2MsgType& s_lastType,int &length)
{		
	int nByte = *s_ptrMsgCurr & (unsigned char)3;

	s_ptrMsgCurr = s_ptrMsgCurr + 1;	
	
	if (nByte == 0)	
			return false;
	
	int rem = *(s_ptrMsgCurr);		// When nByte == 1		
	if (nByte == 2) 
	{
		rem = ntohs(*((short int*)s_ptrMsgCurr));
	}
	else
		if (nByte == 3)
		{
			rem = ntohl(*(int*)(s_ptrMsgCurr))>>8;						
		}
	
	int step =numberBytes(s_lastType);
	if (step != 0)
		rem /= step;	


	s_lastCount = rem;	
	s_ptrMsgCurr = s_ptrMsgCurr - 1;	
	return true;
}

bool SECS2Msg::checkData(unsigned char*& s_ptrMsgStart,
						 unsigned char*& s_ptrMsgCurr,
						 int& s_lastCount,SECS2MsgType& s_lastType,int &length)
{	
	if (s_lastType == List)
	{
		s_ptrMsgCurr = s_ptrMsgCurr + (*s_ptrMsgCurr & (unsigned char)3) + 1;		
		return true;
	}
	
	int step = numberBytes(s_lastType);
	int nByte = s_lastCount * step;
									  
	s_ptrMsgCurr = s_ptrMsgCurr + (*s_ptrMsgCurr & (unsigned char)3) + 1;

	s_ptrMsgCurr = s_ptrMsgCurr + nByte;	
	return true;
}

bool SECS2Msg::validate(unsigned char* buffer,int length)
{	
	if (length<=NUM_OF_MSG_LENGTH_BYTES
					       + NUM_OF_MSG_HEADER_LENGTH_BYTES)
						   return false;
	int s_lastCount = -1;
	SECS2MsgType s_lastType = List;	
	unsigned char* s_ptrMsgStart = buffer;
	unsigned char* s_ptrMsgCurr  = buffer + NUM_OF_MSG_LENGTH_BYTES
					       + NUM_OF_MSG_HEADER_LENGTH_BYTES;

	// Validating process	
	while (!isCheckFinish(s_ptrMsgStart,s_ptrMsgCurr,s_lastCount,s_lastType,length))
	{				
		if (!checkDataType(s_ptrMsgStart,s_ptrMsgCurr,s_lastCount,s_lastType))
			return false;

		if (!checkDataCount(s_ptrMsgStart,s_ptrMsgCurr,s_lastCount,s_lastType,length))
			return false;		

		checkData(s_ptrMsgStart,s_ptrMsgCurr,s_lastCount,s_lastType,length);		
	}	
	if (s_ptrMsgCurr - s_ptrMsgStart > length)
		return false;	
	return true;
}