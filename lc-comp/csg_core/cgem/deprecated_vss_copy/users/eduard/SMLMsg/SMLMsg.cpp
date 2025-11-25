#pragma warning(disable:4786)
 
#include "SMLMsg.h"
#include "WinSock2.h"
#include "NumToStr.h"
#include <stack>
#include <sstream>
#include <string>
#include <iomanip>
#include <iostream>


#ifdef WIN32

	#define int64  __int64 		
	#define Uint64 unsigned __int64 		

#else

	#define int64 long long		
	#define Uint64 unsigned long long		

#endif

// Number of bytes of Message Length
const int NUM_OF_MSG_LENGTH_BYTES = 4;


// Number of bytes of Message Length
const int NUM_OF_MSG_HEADER_LENGTH_BYTES = 10;


SECS2ToSML::SECS2ToSML(const unsigned char* buffer,int length,char col,
					   int count,int base)
{		
	m_memory = new unsigned char[length];
	for (int i =0;i<length;i++)
		m_memory[i] = buffer[i];
	m_SECS2msg.setMsgStart(m_memory);
	m_SECS2msg.setMsgCurr(m_SECS2msg.getMsgStartPtr() + NUM_OF_MSG_LENGTH_BYTES
							    + NUM_OF_MSG_HEADER_LENGTH_BYTES );
	*(int*)m_SECS2msg.getMsgStartPtr() = htonl(length);
	m_colDelimiter = col;
	m_maxArrCount = count;
	m_base = base;
	m_isSolved = false;
	m_rowDelimiter = '\n';		
}

SECS2ToSML::~SECS2ToSML()
{
	delete [] m_memory;
}

std::string SECS2ToSML::getSmlMsgRows(int startRow,int count)
{
	if (!m_isSolved)
	{
		SECS2MsgToSMLmsg();
		m_isSolved = true;
	}
	if (startRow<0 || startRow + count - 1 >= m_SMLmsg.size())
		throw OutOfSMLMsgRangesError();	
	std::string ans;

	// Making string ans, from rows [startRow,startRow+count-1]
	for (int i = startRow; i <= startRow + count - 1; i++)
	{
		ans = ans + m_SMLmsg[i];
		if (i < startRow + count - 1)	// If not last symbol
			 ans =ans + m_rowDelimiter;
	}
	return ans;
}

std::string SECS2ToSML::getSmlMsgFull()
{		
	
	if (!m_isSolved)
	{
		SECS2MsgToSMLmsg();
		m_isSolved = true;
	}	
	if (!getW())   // If W==0 then returning Stream,Function and full message
		return "S" + toString(getStream()) + "F" + toString(getFunction()) +
		       m_rowDelimiter + 
			   getSmlMsgRows(0,m_SMLmsg.size()) + ".";
	else		   // If W==1 then returning Stream,Function,W and full message
		return "S" + toString(getStream()) + "F" + toString(getFunction()) + 
			   " [W]" +  m_rowDelimiter +
			   getSmlMsgRows(0,m_SMLmsg.size()) + ".";
}

std::string SECS2ToSML::SECS2MsgTypeToSML(SECS2MsgType tp)
{
	if (tp == List  )  return "L";
	if (tp == Bin   )  return "B";
	if (tp == Bool  )  return "Boolean";
	if (tp == ASCII )  return "A";
	if (tp == JIS8  )  return "J";
	if (tp == Ch2   )  return "C";	     // Not in SML ???!!!
	if (tp == Sint1 )  return "I1";
	if (tp == Sint2 )  return "I2";
	if (tp == Sint4 )  return "I4";
	if (tp == Sint8 )  return "I8";
	if (tp == Uint1 )  return "U1";
	if (tp == Uint2 )  return "U2";
	if (tp == Uint4 )  return "U4";
	if (tp == Uint8 )  return "U8";
	if (tp == Float4)  return "F4";
	if (tp == Float8)  return "F8";	
}

void SECS2ToSML::setRowDelimiter(char rowDelimiter)
{
	m_rowDelimiter = rowDelimiter;
}

unsigned char SECS2ToSML::getFunction()
{
	return m_SECS2msg.getFunction();
}

unsigned char SECS2ToSML::getStream()
{
	return m_SECS2msg.getStream();
}

bool SECS2ToSML::getW()
{
	return m_SECS2msg.getW();
}

void SECS2ToSML::SECS2MsgToSMLmsg()
{		
	SECS2MsgDecode decode(m_SECS2msg.getMsgStartPtr(),m_SECS2msg.getMsgLength());		
	int deep = 1,number = 0,i;
	std::string s = "";
	
	void* ans;	

	// Stack for List controling
	std::stack <int> st;


	while (!decode.isFinish())
	{
		SECS2MsgType tp = decode.getDataType();		
		if (tp == List)
		{			
			number = decode.getDataCount();
			if (number > 0)
			{
				s = "";
				for (i = 0;i < deep;i++)
					s = s + m_colDelimiter;
				s = s + "<L [" + toString(number) + "]";			
				m_SMLmsg.push_back(s);
				s="";
				deep ++;

				// If List then pushing number of elements to stack
				st.push(number);
				decode.getData(ans,number);
			}
			else
			{				
				s = "";
				for (i = 0;i < deep;i++)
					s = s + m_colDelimiter;
				s = s + "<L>";
				m_SMLmsg.push_back(s);
				s = "";			
				
				decode.getData(ans,number);
				
				/*
				* If symbol is '>' then do following operation with stack!
				* While stack is not empty take top element, if it > 1 
				* decrease it by one and finish!.If it <= 1 then pop it!
				*/
				while (!st.empty())
				{
					int u = st.top();
					u--;
					st.pop();
					if (u==0)
					{
						deep--;
						s = "";
						for (i = 0;i < deep;i++)
							s = s + m_colDelimiter;
						s = s +">";
						m_SMLmsg.push_back(s);
					}
					else
					{
						st.push(u);
						break;
					}
				}
			}
		}
		else
		{
			s = "";
			for (i = 0;i < deep;i++)
				s = s + m_colDelimiter;
			s = s + "<";
			s = s + SECS2MsgTypeToSML(tp);
			number = decode.getDataCount();			

			if (number == 0)		// If message is empty like this <B>
			{				
				s = s +">";
				m_SMLmsg.push_back(s);
				decode.getData(ans,number);

				/*
				* If symbol is '>' then do following operation with stack!
				* While stack is not empty take top element, if it > 1 
				* decrease it by one and finish!.If it <= 1 then pop it!
				*/
				while (!st.empty())
				{
					int u = st.top();
					u--;
					st.pop();
					if (u==0)
					{
						deep--;
						s = "";
						for (i = 0;i < deep;i++)
							s = s + m_colDelimiter;
						s = s +">";
						m_SMLmsg.push_back(s);
					}
					else
					{
						st.push(u);
						break;
					}
				}
			}
			else
			{		
				// If number of element > 1 then write at form [numElements]
				s = s + " [" + toString(number) + "]";
				int sizee = number*SECS2Msg::numberBytes(tp);
				int numBytes = SECS2Msg::numberBytes(tp);											
				ans=(void*) new char[sizee+1];
				for (i=0;i<=sizee;i++)
					*((char*)ans+i) = 0;
				int put = 0;
				int qanak = 0;
				decode.getData(ans,number);				

				// Making string from message!
				for (int j=0;j<sizee;j+=numBytes)
				{
					put++;
					qanak++;
					s = s + " " +makeStr((char*)ans+j,tp,m_base);
					if (put >= m_maxArrCount && qanak<number)
					{
						put = 0;
						m_SMLmsg.push_back(s);						
						s = "";
						for (i = 0;i < deep;i++)
							s = s + m_colDelimiter;
					}
				}
				s = s + ">";
				m_SMLmsg.push_back(s);
				
				delete [] ans;
				/*
				* If symbol is '>' then do following operation with stack!
				* While stack is not empty take top element, if it > 1 
				* decrease it by one and finish!.If it <= 1 then pop it!
				*/
				while (!st.empty())
				{
					int u = st.top();
					u--;
					st.pop();
					if (u==0)
					{
						deep--;
						s = "";
						for (i = 0;i < deep;i++)
							s = s + m_colDelimiter;
						s = s +">";
						m_SMLmsg.push_back(s);
					}
					else
					{
						st.push(u);
						break;
					}
				}
			}
		}
	}

	m_isSolved =true;	
}

std::string SECS2ToSML::makeStr(void* ptr,SECS2MsgType tp,int base)
{		
	std::ostringstream s;	
	switch (tp)
	{

	case Bin:
		{
			s << std::setbase(base) << (unsigned short int)(*((char*)ptr));
		}
		break;

	case Bool:
		{
			s << (*(unsigned char*)ptr == (unsigned char)1);
		}
		break;

	case ASCII:
		{
			s << *(char*)ptr;
		}
		break;

	case JIS8:
		{
			s << *(char*)ptr;
		}
		break;

	case Sint1:
		{
			s << std::setbase(base) << *(short int*)ptr;
		}
		break;

	case Sint2:
		{
			s << std::setbase(base) << *(short int*)ptr;
		}
		break;

	case Sint4:
		{
			s << std::setbase(base) << *(int*)ptr;
		}
		break;

	case Sint8:
		{
			s << std::setbase(base) << toString(*(int64*)ptr);
		}
		break;

	case Uint1:
		{
			s << std::setbase(base) << (short int)(*((unsigned char*)ptr));
		}
		break;

	case Uint2:
		{
			s << std::setbase(base) << *(unsigned short int*)ptr;
		}
		break;

	case Uint4:
		{
			s << std::setbase(base) << *(unsigned int*)ptr;
		}
		break;

	case Uint8:
		{
			s << std::setbase(base) << toString(*(Uint64*)ptr);
		}
		break;
	case Float4:
		{
			s << *(float*)ptr;
		}
		break;

	case Float8:
		{
			s << *(double*)ptr;
		}
		break;
	}

	if (tp == Bool   || tp == ASCII || tp == JIS8 || 
		tp == Float4 || tp == Float8)
		return s.str();
	if (base==16)
		return "0x" + s.str();
	if (base==8)
		return "0" + s.str();
	return s.str();
}


SMLToSECS2::SMLToSECS2(const std::string& SMLmsg,char rowDelimiter,
					   char colDelimiter,int base)
{	
	m_SMLmsg ="";
	for (int i=0;i<SMLmsg.size();i++)
		if (SMLmsg[i]!=m_rowDelimiter && SMLmsg[i]!=colDelimiter)
			m_SMLmsg = m_SMLmsg + SMLmsg[i];
	m_isSolved = false;
	m_base = base;
	m_rowDelimiter = rowDelimiter;
	m_colDelimiter = colDelimiter;
}

unsigned char SMLToSECS2::getFunction()
{
	if (!m_isSolved)
		SMLMsgToSECS2Msg();
	return m_SECS2msg.getFunction();	
}

unsigned char SMLToSECS2::getStream()
{
	if (!m_isSolved)
		SMLMsgToSECS2Msg();	
	return m_SECS2msg.getStream();
}

bool SMLToSECS2::getW()
{
	if (!m_isSolved)
		SMLMsgToSECS2Msg();
	return m_SECS2msg.getW();
}

SECS2MsgType SMLToSECS2::SMLToSECS2MsgType(const std::string& st)
{
	if (st == "L")			return List;  
	if (st == "B")			return Bin;   
	if (st == "Boolean")	return Bool;
	if (st == "A")			return ASCII ;
	if (st == "J")			return JIS8;	
	if (st == "I1")			return Sint1;
	if (st == "I2")			return Sint2;
	if (st == "I4")			return Sint4;
	if (st == "I8")			return Sint8;
	if (st == "U1")			return Uint1;
	if (st == "U2")			return Uint2;
	if (st == "U4")			return Uint4;
	if (st == "U8")			return Uint8;
	if (st == "F4")			return Float4;
	if (st == "F8")			return Float8;	
}

void SMLToSECS2::stringToVoid(const std::string& st,const std::string& type,void*& buffer)
{	
	SECS2MsgType tp = SMLToSECS2MsgType(type);
	std::istringstream s(st);	

	// Finding answer and changing buffer !!!
	switch (tp)
	{
	case Bin:
		{
			short int f;
			f = changeToDecimal(st); 
			*(char*)buffer = f;
			buffer = (char*)buffer + 1;
		}
		break;

	case Bool:
		{
			short int f;
			s >> f; 
			*(char*)buffer = (f!=0);
			buffer = (char*)buffer + 1;
		}
		break;

	case ASCII:
		{
			char f; 
			s >> f; 
			*(char*)buffer = f;
			buffer = (char*)buffer + 1;
		}
		break;

	case JIS8:
		{
			char f;
			s >> f;
			*(char*)buffer = f;
			buffer = (char*)buffer + 1;
		}
		break;

	case Sint1:
		{
			short int f;
			f = changeToDecimal(st); 
			*(char*)buffer = f;
			buffer = (char*)buffer + 1;
		}
		break;

	case Sint2:
		{
			short int f;
			f = changeToDecimal(st);
			*(short int*)buffer = f;
			buffer = (char*)buffer + 2;
		}
		break;

	case Sint4:
		{
			int f; 
			f = changeToDecimal(st);
			*(int*)buffer = f;
			buffer = (char*)buffer + 4;
		}
		break;

	case Sint8:
		{
			int64 f;
			f = changeToDecimal(st);
			*(int64*)buffer = f;
			buffer = (char*)buffer + 8;
		}
		break;

	case Uint1:
		{
			unsigned short int f;
			f = changeToDecimal(st); 
			*(char*)buffer = f;
			buffer = (char*)buffer + 1;
		}
		break;

	case Uint2:
		{
			unsigned short int f; 
			f = changeToDecimal(st); 
			*(short int*)buffer = f;
			buffer = (char*)buffer + 2;
		}
		break;

	case Uint4:
		{
			unsigned int f;
			f = changeToDecimal(st); 
			*(int*)buffer = f;
			buffer = (char*)buffer + 4;
		}
		break;

	case Uint8:
		{
			Uint64 f; 
			f = changeToDecimal(st);
			*(int64*)buffer = f;
			buffer = (char*)buffer + 8;
		}
		break;

	case Float4:
		{
			float f;
			s >> f; 
			*(float*)buffer = f;
			buffer = (char*)buffer + 4;
		}
		break;

	case Float8:
		{
			double f;
			s >> f;
			*(double*)buffer = f;
			buffer = (char*)buffer + 8;
		}
		break;
	}
}

void SMLToSECS2::stepDelim(const std::string& SMLmsg,char rowDelimiter,
			                 char colDelimiter,int& index)
{
	while ((SMLmsg[index]==' ' || SMLmsg[index]==rowDelimiter || 
		SMLmsg[index]==colDelimiter)  && index < SMLmsg.size())
		index++;
}

bool SMLToSECS2::isType(std::string type)
{
	if (type == "L")			return true;  
	if (type == "B")			return true;  
	if (type == "Boolean")	return true;  
	if (type == "A")			return true;  
	if (type == "J")			return true;  	
	if (type == "I1")			return true;
	if (type == "I2")			return true;
	if (type == "I4")			return true;
	if (type == "I8")			return true;
	if (type == "U1")			return true;
	if (type == "U2")			return true;
	if (type == "U4")			return true;
	if (type == "U8")			return true;
	if (type == "F4")			return true;
	if (type == "F8")			return true;
	return false;
}

bool SMLToSECS2::validate(const std::string& SMLmsg,char rowDelimiter,
						  char colDelimiter)
{		

	// Stack for list controlling
	std::stack <int> st;
	std::string s="";

	int index = 0;	

	//Miss Stream and Function SxFy
	
	while (index < SMLmsg.size() && SMLmsg[index]!='<')
			index++;
	if (index<4)			 // There is no SxFy
		return false;
	while (index < (int)SMLmsg.size()-1)
	{			
		if (SMLmsg[index]=='<')		  // Finds new data
		{
			index++;			
			if (SMLmsg[index]=='L')   // If new data is List
			{
				index++;
				stepDelim(SMLmsg,rowDelimiter,colDelimiter,index);				
				if (index >= SMLmsg.size())
					return false;
				if (SMLmsg[index]=='[') // If number of elements is given
				{
					index++;
					s = "";
					while (SMLmsg[index]!=']')
					{
						if (SMLmsg[index]>='0' && SMLmsg[index]<='9')
							s = s + SMLmsg[index];
						else
							if (SMLmsg[index]!=']' && SMLmsg[index]!='[' &&
								SMLmsg[index]!=' ')
								return false;
						index++;
						if (index >= SMLmsg.size())
							return false;
					}
					index++;
					int number = toNumber(s);

					// Pushing into the stack number of elements
					st.push(number);
				}
				else
				{
					if (SMLmsg[index]=='<')		// If there is only one element
					{
						st.push(1);
						continue;
					}
					else
						if (SMLmsg[index]!='>') // If data is empty <L>.
							return false;
						else
							index++;
				}
			}
			else		// If not List
			{
				// Finding data type.
				std::string type = "";
				while (index < SMLmsg.size() && SMLmsg[index]!=' ' && 
						SMLmsg[index]!='>')
				{
					type = type + SMLmsg[index];
					index++;
				}	
				if (!isType(type))		// Wrong data Type
					return false;
				stepDelim(SMLmsg,rowDelimiter,colDelimiter,index);				
				if (index >= SMLmsg.size())
					return false;
				// If number of elements is given				
				if (SMLmsg[index]=='[')
				{
					index++;
					s = "";
					while (SMLmsg[index]!=']')
					{
						if (SMLmsg[index]>='0' && SMLmsg[index]<='9')
							s = s + SMLmsg[index];
						else
							if (SMLmsg[index]!=']' && SMLmsg[index]!='[' &&
								SMLmsg[index]!=' ')
								return false;
						index++;
						if (index >= SMLmsg.size())
							return false;
					}
					index++;					
					int number = toNumber(s);
					s="";
					index++;
					if (index >= SMLmsg.size())
							return false;

					while (SMLmsg[index]!='>')
					{
						if (index >= SMLmsg.size())
							return false;
						s = s + SMLmsg[index];
						index++;
					}
					std::istringstream is(s);
					std::string st;
					while (is >> st)
						number--;
					if (number!=0)
						return false;
					index++;
				}
				else	// If number of elements is 0.
				{					
					index++;
					stepDelim(SMLmsg,rowDelimiter,colDelimiter,index);
				}
				if (st.empty())
					return false;
				int rem = st.top();
				st.pop();
				rem--;				
				st.push(rem);				
			}
		}	
		else
		{			
			// Reconstructing stack
			
			if (st.top()==0)
			{
				st.pop();					
				if (!st.empty())
				{
					int rem = st.top();
					st.pop();
					st.push(rem-1);
				}
			}
			else
				return false;						
			index++;
		}		
		stepDelim(SMLmsg,rowDelimiter,colDelimiter,index);								
	}	
	if (SMLmsg[SMLmsg.size()-1]!='.')	// End is not given
		return false;
	return st.empty();
}

void SMLToSECS2::SMLMsgToSECS2Msg()
{		
	std::string s = "";
	int index = 0;
	// Finding  Stream
	while (m_SMLmsg[index]!='F')
	{
		if (m_SMLmsg[index]>='0' && m_SMLmsg[index]<='9')
			s = s +m_SMLmsg[index];
		index++;
	}	
	m_SECS2msg.setStream(toNumber(s));
	s = "";
	index++;
	// Finding  Function
	while (m_SMLmsg[index]>='0' && m_SMLmsg[index]<='9')
	{		
		s = s +m_SMLmsg[index];
		index++;
	}
	m_SECS2msg.setFunction(toNumber(s));
	stepDelim(m_SMLmsg,m_rowDelimiter,m_colDelimiter,index);
	if (m_SMLmsg[index]=='[')
	{
		while (m_SMLmsg[index]!='<')
			index++;		
		m_SECS2msg.setW(true);
	}
	else
		m_SECS2msg.setW(false);		
	
	while (index < (int)m_SMLmsg.size()-1)
	{			
		if (m_SMLmsg[index]=='<')	  // Finds new data
		{
			index++;			
			if (m_SMLmsg[index]=='L') // If new data is List
			{
				index++;
			    stepDelim(m_SMLmsg,m_rowDelimiter,m_colDelimiter,index);								
				if (m_SMLmsg[index]=='[') // If number of elements is given
				{
					index++;
					s = "";
					while (m_SMLmsg[index]!=']')
					{
						if (m_SMLmsg[index]>='0' && m_SMLmsg[index]<='9')
							s = s + m_SMLmsg[index];						
						index++;						
					}
					index++;
					int number = toNumber(s);
					// Sets data of type list, with number of element number.
					m_SECS2msg.setData(List,number);					
				}
				else
				{
					if (m_SMLmsg[index]=='<')  // If there is only one element.
					{
						m_SECS2msg.setData(List,1);						
						continue;
					}
					index++;
					m_SECS2msg.setData(List,0); // If data is empty <L>
				}
			}
			else	// If data is not List
			{
				std::string type = "";
				// Finding data type
				while (index < m_SMLmsg.size() && m_SMLmsg[index]!=' ' &&
						m_SMLmsg[index]!='>')
				{
					type = type + m_SMLmsg[index];
					index++;
				}				
				stepDelim(m_SMLmsg,m_rowDelimiter,m_colDelimiter,index);			
				if (m_SMLmsg[index]=='[') // If number of elements is given
				{
					index++;
					s = "";
					while (m_SMLmsg[index]!=']')
					{
						if (m_SMLmsg[index]>='0' && m_SMLmsg[index]<='9')
							s = s + m_SMLmsg[index];						
						index++;						
					}
					index++;
					int number = toNumber(s);					
					s="";
					index++;
					while (m_SMLmsg[index]!='>')
					{						
						s = s + m_SMLmsg[index];
						index++;
					}							
					std::istringstream is(s);

					// Finds elements from string s

					void* buffer = 
						(void*) new char [(number+1) *
						  SECS2Msg::numberBytes(SMLToSECS2MsgType(type))];
					std::string st;
					void* bufferStart = buffer;
					while (is >> st)
					{						
						stringToVoid(st,type,buffer);
					}		
					/* Sets data of type type,with number of element
					*  number and buffer bufferStart.
					*/
					m_SECS2msg.setData(SMLToSECS2MsgType(type),number,bufferStart);					
					delete [] bufferStart;
					index++;
				}
				else	// If number of elements ==0
				{
					void* buffer = 
						(void*) new char [10];
					// If one element.
					m_SECS2msg.setData(SMLToSECS2MsgType(type),0,buffer);					
					delete [] buffer;					
					index++;
					// If data is empty
					stepDelim(m_SMLmsg,m_rowDelimiter,m_colDelimiter,index);
				}
			}
		}	
		else
		{			
			index++;
		}		
		stepDelim(m_SMLmsg,m_rowDelimiter,m_colDelimiter,index);				
	}
	m_isSolved = true;
}

int SMLToSECS2::getSECS2MsgCount()
{
	if (!m_isSolved)
		SMLMsgToSECS2Msg();
	return m_SECS2msg.getMsgLength();
}

void SMLToSECS2::getSECS2Msg(unsigned char* ptrSECS2Msg,int length)
{
	if (!m_isSolved)
		SMLMsgToSECS2Msg();
	if (length>m_SECS2msg.getMsgLength())
		throw OutOfSECS2MsgRangesError();
	
	for (int i=0;i<length;i++)
		ptrSECS2Msg[i] = m_SECS2msg.getMsgStartPtr()[i];
}

SECS2MsgEncode SMLToSECS2::getSECS2Msg()
{
	if (!m_isSolved)
		SMLMsgToSECS2Msg();
	return m_SECS2msg;
}

