#include "CSCMultiWaveBrownies.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveValidator.h"
#include <vector>
#include <string>
#include <stdarg.h>

// std

#include <iostream>
#include <sstream>
#include <typeinfo>
#include <cstdlib>

using namespace std;

namespace multiwave{
namespace extended{
	// validator
	
	/**
******************************************************************************

@brief validator

@param

return 

*****************************************************************************/

validator::validator()
{	
	enable();
}  

/**
******************************************************************************

@brief ~validator

@param

return 

*****************************************************************************/

validator::~validator()
{
}

/**
******************************************************************************

@brief add

@param class validAbstract *valid

return

*****************************************************************************/

void validator::add(validInterface *valid)
{
	if(isEnabled())
	{
		/*validVectorIt_t it = m_validVector.find(valid);
		if(it != m_validVector.end())
		{
			printf("validator::add get valid again\n");
		} */
	
		m_validVector.insert(valid);
	}
}

/**
******************************************************************************

@brief remove

@param class validAbstract *valid

return

*****************************************************************************/

void validator::remove(validInterface *valid)
{
	if(isEnabled())
	{
		m_validVector.erase(valid);
	}
}

void validator::clear()
{
	m_validVector.clear();
}

/**
******************************************************************************

@brief enable

@param 

return

*****************************************************************************/

void validator::enable()
{
	m_enable = true;
}

/**
******************************************************************************

@brief disable

@param

return

*****************************************************************************/

void validator::disable()
{
	m_enable = false;
}

/**
******************************************************************************

@brief isEnabled

@param m_enable

return

*****************************************************************************/

bool validator::isEnabled()
{
	return m_enable;
}

/**
******************************************************************************

@brief check

@param unsigned int offset

@return bool

*****************************************************************************/

class compareValidInterface
{
	public:
	
			static bool compare(validInterface *p1,validInterface *p2) 
			{
				return p1->compare(p2);
			}
};

/**
 ******************************************************************************

@brief size

@return count of validators

 *****************************************************************************/

unsigned int validator::size()
{
	return m_validVector.size();
}

/**
 * check against given types 
 *
 * @param types uninit ...
 *
 */

bool validator::check(checkTypes_t types)
{
	MW_LOG << "validator::check()" << MW_LOG_END;

	if(!isEnabled())
	{
		printf("validator::check called but validator is not enabled");
		return false;
	}

	bool ok = true;
	
	MW_LOG << "validator::check: Check against uninitilized Values" << MW_LOG_END;
	
	if(types & UNINITIALIZED_VALUES)
	{
		for(std::set<validInterface*>::iterator it = m_validVector.begin();it != m_validVector.end(); ++it)
		{		                            
			validInterface *vInterface = *it;
			
			const std::type_info &vType = vInterface->type();
			
			abstractValid *vAbstract = NULL;
			
			// check unsigned int / int / double
			
			if(typeid(unsigned int) == vType)
			{
				valid<unsigned int> *vReal	= static_cast<valid<unsigned int> *>( vInterface );
				vAbstract = static_cast<abstractValid*>( *vReal );
			}
			else if(typeid(int) == vType)
			{
				valid<int> *vReal = static_cast<valid<int> *>( vInterface );
				vAbstract = static_cast<abstractValid*>( *vReal );
			} 
			else if(typeid(double) == vType)
			{
				valid<double> *vReal = static_cast<valid<double> *>( vInterface );
				vAbstract = static_cast<abstractValid*>( *vReal );
			}  
			
			// if cast ok
			
			if(vAbstract)
			{
				unsigned int 			iCount 	= vAbstract->getInitCount();
				std::string 	parameterString	= vAbstract->getParameter(); 
				
				MW_LOG << "validator::check: '" << parameterString.c_str() << "' initCount = " << iCount << MW_LOG_END;
			
				// unit value check
				
				
				if(iCount != 1)
				{
					std::stringstream textStream;
					textStream << "validator::check: Critical warning! ";
					
					if(parameterString.empty() == true)
					{
						textStream << "Variable (unknown) ";
						
					}
					else
					{
						textStream << "Variable defined at " << parameterString; 
					}
					
					textStream  << " is " << std::dec << iCount << " times initialised" << std::ends;
					
					std::cerr << textStream.str() << std::endl;
					ok = false;
				}
			}
			else
			{
				cerr << "validator::check: Unknown Interface Type is '" << vType.name() << "'" << endl;
			} 
		}
	}
		
	
	/*if((types & DUPLICATED_VALUES) && ok == true)
	{
		MW_LOG << "validator::check: Against duplicated Values ..." << MW_LOG_END;
		
		typedef std::map<std::string, std::vector<validInterface *> >	typeAbstact_t;
		typedef typeAbstact_t::iterator									typeAbstactIt_t;
		
		typeAbstact_t m_typeAbstact;                 
										
		for(std::set<validInterface*>::iterator it = m_validVector.begin();it != m_validVector.end(); ++it)
		{
			validInterface *vInterface = *it;
			m_typeAbstact[ vInterface->type().name() ].push_back( vInterface );
			
		}
										
		for(typeAbstactIt_t it = m_typeAbstact.begin();it != m_typeAbstact.end(); ++it)
		{
			std::string 					type 			= it->first;
			std::vector<validInterface *>	&vInterfaces	= it->second;
						
			// sort by value
			
			std::sort(vInterfaces.begin(),vInterfaces.end(),compareValidInterface::compare);
			
			unsigned long vICount = vInterfaces.size(); 
			
			if(vICount > 1)
			{			
				for(unsigned long i = 0; i < vICount-1; i+=2 )
				{
					validInterface *v1 = vInterfaces[i];
					validInterface *v2 = vInterfaces[i+1];
					
					if(v1->compare(v2) == true)
					{
						abstractValid *va1 = NULL;
						abstractValid *va2 = NULL;
											
						if(typeid(unsigned long) == v1->type())  // v1 and v2 has the same type
						{
							va1 = (abstractValid*) *((valid<unsigned long> *) v1);
							va2 = (abstractValid*) *((valid<unsigned long> *) v2);
						}
						
						if(!va1 && !va2)
						{
							cout << "validator::check: " << va1->getParameter() << " is equal to " << va2->getParameter() << endl;
						}						
					}
				}
			}
		} */  
			
			
		
		
		/*typedef std::map<std::string, std::vector<abstractValid *> >	typeAbstact_t;
		typedef typeAbstact_t::iterator									typeAbstactIt_t;
		
		typeAbstact_t m_typeAbstact;
		
		// sort by type
		
		for(std::set<abstractValid*>::iterator it = m_validVector.begin();it != m_validVector.end(); ++it)
		{
			abstractValid *valid = *it;
			m_typeAbstact[ valid->getTypeName() ].push_back( valid );
		} */
		
		// 
		
		/*for(typeAbstactIt_t it = m_typeAbstact.begin();it != m_typeAbstact.end(); ++it)
		{
			std::string 						type 	= it->first;
			std::vector<abstractValid *>   &abstracts	= it->second;
			
			
			
			
		} 
	} */  
	
	return ok;
}

// secure

// string hasher

/**
 * constructor (true if hashed string will freed after delete this container)
 *
 * @param autoDelete see head
 *
 */

cstringContainer::cstringContainer(bool autoDelete)
{
	MW_LOG << "cstringContainer::cstringContainer(" << autoDelete << ");" << MW_LOG_END;

	setAutoDelete( autoDelete ); 
}

void cstringContainer::setAutoDelete(bool autoDelete)
{
	m_autoDelete = autoDelete; 
}

/**
 * destructor (if autoDelete true all hashed strings will be freed)
 *
 */

cstringContainer::~cstringContainer()
{
	MW_LOG << "cstringContainer::~cstringContainer();" << MW_LOG_END;

	if(m_autoDelete)
	{
		unsigned int dictSize = m_stringHash.size();
		
		MW_LOG << "cstringContainer::~cstringContainer: dictSize = " << dictSize << MW_LOG_END;
		
		if(dictSize)
		{
			char *strings[dictSize];
			for(unsigned long i = 0;i < dictSize; i++)
			{
				strings[i] = NULL;
			}

			unsigned int i = 0;
			for(stringHashIt_t it = m_stringHash.begin(); it != m_stringHash.end(); ++it,i++)
			{
				strings[i] = *it; 
			}
			
			for(i = 0;i < dictSize; i++)
			{
				free( strings[i] ); 
			}
		}
	}
}

/**
 *  hash the given string (will be copied if not in hash)
 *
 * @param source string to hash
 * 
 * @return string (from hash or NULL if a error occure)
 *
 */

char* cstringContainer::throughDup(char* source)
{
	MW_LOG << "cstringContainer::throughDup(" << source << ");" << MW_LOG_END;

	if(source)
	{
		return through(strdup(source));
	}
	else
	{
		return NULL;
	}
}

/**
 *  hash the given string 
 *
 * @param source string to hash
 * 
 * @return string (from hash or NULL if a error occure)
 *
 */

char* cstringContainer::through(char* source)
{
	MW_LOG << "cstringContainer::through(" << source << ");" << MW_LOG_END;

	if(!source)
	{
		return NULL;
	}

	char *dest = source;
	
	stringHashIt_t it = m_stringHash.find(source);
	if(it != m_stringHash.end())
	{
		free(source);
		dest = *it;
	}
	else
	{
		m_stringHash.insert(source);
	}
	
	return dest;
}

// cast

/**
 * try to cast a value from type S to type D
 *
 * @param a value to cast
 * 
 * @return 0 and/or casted value
 *
 */

template<typename D,typename S> D cast(S a)		
{
	if(typeid(S) == typeid(const char*) && (typeid(D) != typeid(const char*) && typeid(D) != typeid(void*)))
	{
		return 0;	// cant cast
	}
	else
	{
		return dynamic_cast<D>( a );	
	}
}

const char vu_typeNames[][32] = 
{
	"const char *",
	"char",
	"unsigned char",
	"short",
	"unsigned short",
	"int",
	"unsigned int",
	"long",
	"unsigned long",
	"longlong",
	"unsigned longlong",
	"float",
	"double",
	"void *",
	"bool",
	"std::string",
	"unknown"
};

}}

using namespace multiwave::extended;

 variant::variant::variant::variant()					{	m_type = t_unkonwn;  }

variant::variant::variant::variant(const char* a)		{	m_data.vu_ccharp = a;		m_type = t_ccharp;		}
variant::variant(char a)								{	m_data.vu_char = a;			m_type = t_char;		}
variant::variant(unsigned char a)						{	m_data.vu_uchar = a;		m_type = t_uchar;		}
variant::variant(short a)								{	m_data.vu_short = a;		m_type = t_short;		}
variant::variant(unsigned short a)						{	m_data.vu_ushort = a;		m_type = t_ushort;		}
variant::variant(int a)									{	m_data.vu_int = a;			m_type = t_int;			}
variant::variant(unsigned int a)						{	m_data.vu_uint = a;			m_type = t_uint;		}
variant::variant(long a)								{	m_data.vu_long = a;			m_type = t_long;		}
variant::variant(unsigned long a)						{	m_data.vu_ulong = a;		m_type = t_ulong;		}
variant::variant(long long a)							{	m_data.vu_longlong = a;		m_type = t_longlong;	}
variant::variant(unsigned long long a)					{	m_data.vu_ulonglong = a;	m_type = t_ulonglong;	}
variant::variant(float a)								{	m_data.vu_float = a;		m_type = t_float;		}
variant::variant(double a)								{	m_data.vu_double = a;		m_type = t_double;		}
variant::variant(void* a)								{	m_data.vu_voidp = a;		m_type = t_voidp;		}
variant::variant(bool a)								{	m_data.vu_bool = a;			m_type = t_bool;		}
variant::variant(std::string a)							{	vu_stdstring = a;			m_type = t_stdstring;	}

variant::vu_type variant::type()
{
	return  m_type;
}

const char *variant::typeAsString()
{
	return vu_typeNames[m_type];
}

std::string variant::valueAsString()
{
	std::ostringstream o;
		
	switch( m_type )
	{
		case	t_ccharp:		o << m_data.vu_ccharp;						break;
		case	t_char:			o << m_data.vu_char;						break;
		case	t_uchar:		o << m_data.vu_uchar;						break;
		case	t_short:		o << m_data.vu_short;						break;
		case	t_ushort:		o << m_data.vu_ushort;						break;
		case	t_int:			o << m_data.vu_int;							break;
		case	t_uint:			o << m_data.vu_uint;						break;
		case	t_long:			o << m_data.vu_long;						break;
		case	t_ulong:		o << m_data.vu_ulong;						break;
		case	t_longlong:		o << m_data.vu_longlong;					break;
		case	t_ulonglong:	o << m_data.vu_ulonglong;					break;
		case	t_float:		o << m_data.vu_float;						break;
		case	t_double:		o << m_data.vu_double;						break;
		case	t_voidp:		o << "0x" << m_data.vu_voidp;				break;
		case	t_bool:			o << (m_data.vu_bool?"true":"false");		break;
		case	t_stdstring:	return vu_stdstring;						
		case	t_unkonwn:		o << "invalid value";						break;
	}
	  
	return o.str();
}

void variant::fromString(variant::vu_type itype, std::string indata)
{
    std::istringstream i(indata);
	

	switch( itype )
	{
		case	t_ccharp:		{m_type = t_unkonwn;} break;
		case	t_char:			{char  data; i >> data; *this = data;} break;
		case	t_uchar:		{unsigned char data; i >> data; *this = data;} break;
		case	t_short:		{short data; i >> data; *this = data;} break;
		case	t_ushort:		{unsigned short data; i >> data; *this = data;} break;
		case	t_int:			{int data; i >> data; *this = data;} break;
		case	t_uint:			{unsigned int data; i >> data; *this = data;} break;
		case	t_long:			{long data; i >> data; *this = data;} break;
		case	t_ulong:		{unsigned long data; i >> data; *this = data;} break;
		case	t_longlong:		{long long data; i >> data; *this = data;} break;
		case	t_ulonglong:	{unsigned long long data; i >> data; *this = data;} break;
		case	t_float:		{float data; i >> data; *this = data;} break;
		case	t_double:		{double data; i >> data; *this = data;} break;
		case	t_voidp:		{void *data; i >> data; *this = data;} break;
		case	t_bool:			{bool data; i >> data; *this = data;} break;
		case	t_stdstring:	{*this = indata;} break;
		case	t_unkonwn:		{m_type = t_unkonwn;} break; 
	}  
}

const variant& variant::operator= (const char*& a) 		{	m_data.vu_ccharp = a;		m_type = t_ccharp;		return *this;	}
const variant& variant::operator= (const char* a)		{	m_data.vu_ccharp = a;		m_type = t_ccharp;		return *this;	}
const variant& variant::operator= (char a)				{	m_data.vu_char = a;			m_type = t_char;		return *this;	}
const variant& variant::operator= (unsigned char a)		{	m_data.vu_uchar = a;		m_type = t_uchar;		return *this;	}
const variant& variant::operator= (short a)				{	m_data.vu_short = a;		m_type = t_short;		return *this;	}
const variant& variant::operator= (unsigned short a)	{	m_data.vu_ushort = a;		m_type = t_ushort;		return *this;	}
const variant& variant::operator= (int a)				{	m_data.vu_int = a;			m_type = t_int;			return *this;	}
const variant& variant::operator= (unsigned int a)		{	m_data.vu_uint = a;			m_type = t_uint;		return *this;	}
const variant& variant::operator= (long a)				{	m_data.vu_long = a;			m_type = t_long;		return *this;	}
const variant& variant::operator= (unsigned long a)		{	m_data.vu_ulong = a;		m_type = t_ulong;		return *this;	}
const variant& variant::operator= (long long a)			{	m_data.vu_longlong = a;		m_type = t_longlong;	return *this;	}
const variant& variant::operator= (unsigned long long a){	m_data.vu_ulonglong = a;	m_type = t_ulonglong;	return *this;	}
const variant& variant::operator= (float a)				{	m_data.vu_float = a;		m_type = t_float;		return *this;	}
const variant& variant::operator= (double a)			{	m_data.vu_double = a;		m_type = t_double;		return *this;	}
const variant& variant::operator= (void* a)				{	m_data.vu_voidp = a;		m_type = t_voidp;		return *this;	}
const variant& variant::operator= (bool a)				{	m_data.vu_bool = a;			m_type = t_bool;		return *this;	}
const variant& variant::operator= (std::string a)		{	vu_stdstring = a;			m_type = t_stdstring;	return *this;	}

variant::operator const char*()				{	return m_type == t_ccharp?m_data.vu_ccharp:NULL;	}
variant::operator char()					{	return m_data.vu_char;		}
variant::operator unsigned char()			{	return m_data.vu_uchar;		}
variant::operator short ()					{	return m_data.vu_short;		}
variant::operator unsigned short ()			{	return m_data.vu_ushort;	}
variant::operator int ()					{	return m_data.vu_int;		}
variant::operator unsigned int ()			{	return m_data.vu_uint;		}
variant::operator long ()					{	return m_data.vu_long;		}
variant::operator unsigned long ()			{	return m_data.vu_ulong;		}
variant::operator long long ()				{	return m_data.vu_longlong;	}
variant::operator unsigned long long ()		{	return m_data.vu_ulonglong;	}
variant::operator float ()					{	return m_data.vu_float;		}
variant::operator double ()					{	return m_data.vu_double;	}
variant::operator void*()					{	return m_data.vu_voidp;		}
variant::operator bool()					{	return m_data.vu_bool;		}
variant::operator std::string()				{	return vu_stdstring;		}


namespace multiwave{
namespace extended{

//

/**
 * constructor from hash system
 *
 */

secure::secure()
{
}

/**
 * dsstructor for hash system
 *
 */
			
secure::~secure()
{
}

/**
 * try to generate a hast string from given data
 *
 * @param data		array of bytes
 * @param length	length of data in byte
 * @param type		type of hash generator
 *
 * @return hash
 *
 */

std::string secure::calculate(unsigned char* data, unsigned int length,secure_type_t type)
{
	calculateAbstract	*typeClass;
	
	switch( type )
	{
		case  CRC16:	typeClass = new crc16(); break;
		case  MD5:		typeClass = new md5(); break;
		
		default:		return "";
	}
	
	std::string returnCode = typeClass->calculate(data,length);

	delete typeClass;
	
	return returnCode;
}

// --------------------------------------------- crc16  ---------------------------------------


/**
 * constructor from crc16 hash
 *
 */

secure::crc16::crc16()
{
}

/**
 * destructor from crc16 hash
 *
 */

secure::crc16::~crc16()
{
}

/**
 * try to generate a crc16 hash string
 *
 * @param data		array of bytes
 * @param length	length of data in byte
 *
 * @return hash
 *
 */

std::string secure::crc16::calculate(unsigned char* data, unsigned int length)
{
	unsigned short crc = 0;
	
	while (length--)
		crc = crc16Table[(crc >> 8 ^ *(data++)) & 0xffU] ^ (crc << 8);
	
	
	std::ostringstream outs; 
	outs << std::hex << crc;
	
	return outs.str();
}

const unsigned short secure::crc16::crc16Table[256] = 
{
	0x0000U, 0x1021U, 0x2042U, 0x3063U, 0x4084U, 0x50a5U, 0x60c6U, 0x70e7U,
	0x8108U, 0x9129U, 0xa14aU, 0xb16bU, 0xc18cU, 0xd1adU, 0xe1ceU, 0xf1efU,
	0x1231U, 0x0210U, 0x3273U, 0x2252U, 0x52b5U, 0x4294U, 0x72f7U, 0x62d6U,
	0x9339U, 0x8318U, 0xb37bU, 0xa35aU, 0xd3bdU, 0xc39cU, 0xf3ffU, 0xe3deU,
	0x2462U, 0x3443U, 0x0420U, 0x1401U, 0x64e6U, 0x74c7U, 0x44a4U, 0x5485U,
	0xa56aU, 0xb54bU, 0x8528U, 0x9509U, 0xe5eeU, 0xf5cfU, 0xc5acU, 0xd58dU,
	0x3653U, 0x2672U, 0x1611U, 0x0630U, 0x76d7U, 0x66f6U, 0x5695U, 0x46b4U,
	0xb75bU, 0xa77aU, 0x9719U, 0x8738U, 0xf7dfU, 0xe7feU, 0xd79dU, 0xc7bcU,
	0x48c4U, 0x58e5U, 0x6886U, 0x78a7U, 0x0840U, 0x1861U, 0x2802U, 0x3823U,
	0xc9ccU, 0xd9edU, 0xe98eU, 0xf9afU, 0x8948U, 0x9969U, 0xa90aU, 0xb92bU,
	0x5af5U, 0x4ad4U, 0x7ab7U, 0x6a96U, 0x1a71U, 0x0a50U, 0x3a33U, 0x2a12U,
	0xdbfdU, 0xcbdcU, 0xfbbfU, 0xeb9eU, 0x9b79U, 0x8b58U, 0xbb3bU, 0xab1aU,
	0x6ca6U, 0x7c87U, 0x4ce4U, 0x5cc5U, 0x2c22U, 0x3c03U, 0x0c60U, 0x1c41U,
	0xedaeU, 0xfd8fU, 0xcdecU, 0xddcdU, 0xad2aU, 0xbd0bU, 0x8d68U, 0x9d49U,
	0x7e97U, 0x6eb6U, 0x5ed5U, 0x4ef4U, 0x3e13U, 0x2e32U, 0x1e51U, 0x0e70U,
	0xff9fU, 0xefbeU, 0xdfddU, 0xcffcU, 0xbf1bU, 0xaf3aU, 0x9f59U, 0x8f78U,
	0x9188U, 0x81a9U, 0xb1caU, 0xa1ebU, 0xd10cU, 0xc12dU, 0xf14eU, 0xe16fU,
	0x1080U, 0x00a1U, 0x30c2U, 0x20e3U, 0x5004U, 0x4025U, 0x7046U, 0x6067U,
	0x83b9U, 0x9398U, 0xa3fbU, 0xb3daU, 0xc33dU, 0xd31cU, 0xe37fU, 0xf35eU,
	0x02b1U, 0x1290U, 0x22f3U, 0x32d2U, 0x4235U, 0x5214U, 0x6277U, 0x7256U,
	0xb5eaU, 0xa5cbU, 0x95a8U, 0x8589U, 0xf56eU, 0xe54fU, 0xd52cU, 0xc50dU,
	0x34e2U, 0x24c3U, 0x14a0U, 0x0481U, 0x7466U, 0x6447U, 0x5424U, 0x4405U,
	0xa7dbU, 0xb7faU, 0x8799U, 0x97b8U, 0xe75fU, 0xf77eU, 0xc71dU, 0xd73cU,
	0x26d3U, 0x36f2U, 0x0691U, 0x16b0U, 0x6657U, 0x7676U, 0x4615U, 0x5634U,
	0xd94cU, 0xc96dU, 0xf90eU, 0xe92fU, 0x99c8U, 0x89e9U, 0xb98aU, 0xa9abU,
	0x5844U, 0x4865U, 0x7806U, 0x6827U, 0x18c0U, 0x08e1U, 0x3882U, 0x28a3U,
	0xcb7dU, 0xdb5cU, 0xeb3fU, 0xfb1eU, 0x8bf9U, 0x9bd8U, 0xabbbU, 0xbb9aU,
	0x4a75U, 0x5a54U, 0x6a37U, 0x7a16U, 0x0af1U, 0x1ad0U, 0x2ab3U, 0x3a92U,
	0xfd2eU, 0xed0fU, 0xdd6cU, 0xcd4dU, 0xbdaaU, 0xad8bU, 0x9de8U, 0x8dc9U,
	0x7c26U, 0x6c07U, 0x5c64U, 0x4c45U, 0x3ca2U, 0x2c83U, 0x1ce0U, 0x0cc1U,
	0xef1fU, 0xff3eU, 0xcf5dU, 0xdf7cU, 0xaf9bU, 0xbfbaU, 0x8fd9U, 0x9ff8U,
	0x6e17U, 0x7e36U, 0x4e55U, 0x5e74U, 0x2e93U, 0x3eb2U, 0x0ed1U, 0x1ef0U
};

// --------------------------------------------- md5  -----------------------------------------

#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))

// ROTATE_LEFT rotates x left n bits.

#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32-(n))))

// FF, GG, HH, and II transformations for rounds 1, 2, 3, and 4.
// Rotation is separate from addition to prevent recomputation.

#define FF(a, b, c, d, x, s, ac) { \
 (a) += F ((b), (c), (d)) + (x) + static_cast<unsigned int>(ac); \
 (a) = ROTATE_LEFT ((a), (s)); \
 (a) += (b); \
  }
#define GG(a, b, c, d, x, s, ac) { \
 (a) += G ((b), (c), (d)) + (x) + static_cast<unsigned int>(ac); \
 (a) = ROTATE_LEFT ((a), (s)); \
 (a) += (b); \
  }
#define HH(a, b, c, d, x, s, ac) { \
 (a) += H ((b), (c), (d)) + (x) + static_cast<unsigned int>(ac); \
 (a) = ROTATE_LEFT ((a), (s)); \
 (a) += (b); \
  }
#define II(a, b, c, d, x, s, ac) { \
 (a) += I ((b), (c), (d)) + (x) + static_cast<unsigned int>(ac); \
 (a) = ROTATE_LEFT ((a), (s)); \
 (a) += (b); \
  }
    
#define S11 7
#define S12 12
#define S13 17
#define S14 22
#define S21 5
#define S22 9
#define S23 14
#define S24 20
#define S31 4
#define S32 11
#define S33 16
#define S34 23
#define S41 6
#define S42 10
#define S43 15
#define S44 21

/**
 * constructor from md5 hash
 *
 */

secure::md5::md5()
{
}

/**
 * destructor from md5 hash
 *
 */

secure::md5::~md5()
{
}

/**
 * try to generate a md5 hash string
 *
 * @param data		array of bytes
 * @param length	length of data in byte
 *
 * @return hash
 *
 */

std::string secure::md5::calculate(unsigned char* data, unsigned int length)
{
	std::ostringstream outs; 
	unsigned char digest[16];
	
	reset();	
	update(data,length);
	final(digest);
					
	for (unsigned int i = 0; i < 16; i++)
	{
		outs << std::hex << (static_cast<unsigned int>(digest[i]));
	}
	
	return outs.str();
}

/**
 * reset internal values
 *
 */

void secure::md5::reset()
{
	m_count[0] = 0;
	m_count[1] = 0;

	m_state[0] = 0x67452301;
	m_state[1] = 0xefcdab89;
	m_state[2] = 0x98badcfe;
	m_state[3] = 0x10325476;
}

/**
 * generate md5 from input
 *
 * @param input		array of bytes
 * @param inputLen	length of data in byte
 *
 */

void secure::md5::update (unsigned char *input,unsigned int inputLen)
{
	unsigned int i, index, partLen;

	// Compute number of bytes mod 64 
	
	index = static_cast<unsigned int>((m_count[0] >> 3) & 0x3F);
	
	// Update number of bits 
	
	if ((m_count[0] += (static_cast<unsigned int>(inputLen << 3))) < (static_cast<unsigned int>(inputLen << 3)))
	{
		m_count[1]++;
	}
	
	m_count[1] += static_cast<unsigned int>(inputLen >> 29);
	
	partLen = 64 - index;
	
	// Transform as many times as possible.
	
	if (inputLen >= partLen)
	{
		memcpy(&m_buffer[index], input, partLen);

		transform (m_state, m_buffer);
		
		for (i = partLen; i + 63 < inputLen; i += 64)
		{
			transform (m_state, &input[i]);
		}
		
		index = 0;
	}
	else
	{
		i = 0;
	}
	
	/* Buffer remaining input */
	
	memcpy(&m_buffer[index],&input[i],inputLen-i);
}

/**
 * decode data from input to output woth given length
 *
 * @param output	array of bytes
 * @param input		array of bytes
 * @param len    	length of data in byte
 *
 */

void secure::md5::decode (unsigned int *output,unsigned char * input,unsigned int len)
{
	unsigned int i, j;

	for (i = 0, j = 0; j < len; i++, j += 4)
	{
		output[i] = 		static_cast<unsigned int>(input[j]) | 
					(( 		static_cast<unsigned int>(input[j+1]) ) << 8) | 
					((		static_cast<unsigned int>(input[j+2])) << 16) | 
					((		static_cast<unsigned int>(input[j+3])) << 24);
	}
}

/**
 * encode data from input to output woth given length
 *
 * @param output	array of bytes
 * @param input		array of bytes
 * @param len    	length of data in byte
 *
 */

void secure::md5::encode (unsigned char *output,unsigned int* input,unsigned int len)
{
	unsigned int i, j;
	
	for (i = 0, j = 0; j < len; i++, j += 4)
	{
		output[j]   = static_cast<unsigned char>(input[i] & 0xff);
		output[j+1] = static_cast<unsigned char>((input[i] >> 8) & 0xff);
		output[j+2] = static_cast<unsigned char>((input[i] >> 16) & 0xff);
		output[j+3] = static_cast<unsigned char>((input[i] >> 24) & 0xff);
	}
}

/**
 * transform a 64 byte block to a 4 byte hash
 *
 * @param state		return data
 * @param block		input data
 *
 */

void secure::md5::transform (unsigned int *state, unsigned char block[64])
{
	unsigned int a = state[0];
	unsigned int b = state[1];
	unsigned int c = state[2]; 
	unsigned int d = state[3];
	
	unsigned int buffer[16];
	
	decode (buffer, block, 64);
	
	// Round 1 
	FF (a, b, c, d, buffer[ 0], S11, 0xd76aa478); // 1 
	FF (d, a, b, c, buffer[ 1], S12, 0xe8c7b756); // 2 
	FF (c, d, a, b, buffer[ 2], S13, 0x242070db); // 3 
	FF (b, c, d, a, buffer[ 3], S14, 0xc1bdceee); // 4 
	FF (a, b, c, d, buffer[ 4], S11, 0xf57c0faf); // 5 
	FF (d, a, b, c, buffer[ 5], S12, 0x4787c62a); // 6 
	FF (c, d, a, b, buffer[ 6], S13, 0xa8304613); // 7 
	FF (b, c, d, a, buffer[ 7], S14, 0xfd469501); // 8 
	FF (a, b, c, d, buffer[ 8], S11, 0x698098d8); // 9 
	FF (d, a, b, c, buffer[ 9], S12, 0x8b44f7af); // 10 
	FF (c, d, a, b, buffer[10], S13, 0xffff5bb1); // 11 
	FF (b, c, d, a, buffer[11], S14, 0x895cd7be); // 12 
	FF (a, b, c, d, buffer[12], S11, 0x6b901122); // 13 
	FF (d, a, b, c, buffer[13], S12, 0xfd987193); // 14 
	FF (c, d, a, b, buffer[14], S13, 0xa679438e); // 15 
	FF (b, c, d, a, buffer[15], S14, 0x49b40821); // 16 
	
	// Round 2 
	GG (a, b, c, d, buffer[ 1], S21, 0xf61e2562); // 17 
	GG (d, a, b, c, buffer[ 6], S22, 0xc040b340); // 18 
	GG (c, d, a, b, buffer[11], S23, 0x265e5a51); // 19 
	GG (b, c, d, a, buffer[ 0], S24, 0xe9b6c7aa); // 20 
	GG (a, b, c, d, buffer[ 5], S21, 0xd62f105d); // 21 
	GG (d, a, b, c, buffer[10], S22,  0x2441453); // 22 
	GG (c, d, a, b, buffer[15], S23, 0xd8a1e681); // 23 
	GG (b, c, d, a, buffer[ 4], S24, 0xe7d3fbc8); // 24 
	GG (a, b, c, d, buffer[ 9], S21, 0x21e1cde6); // 25 
	GG (d, a, b, c, buffer[14], S22, 0xc33707d6); // 26 
	GG (c, d, a, b, buffer[ 3], S23, 0xf4d50d87); // 27 
	GG (b, c, d, a, buffer[ 8], S24, 0x455a14ed); // 28 
	GG (a, b, c, d, buffer[13], S21, 0xa9e3e905); // 29 
	GG (d, a, b, c, buffer[ 2], S22, 0xfcefa3f8); // 30 
	GG (c, d, a, b, buffer[ 7], S23, 0x676f02d9); // 31 
	GG (b, c, d, a, buffer[12], S24, 0x8d2a4c8a); // 32 
	
	// Round 3 
	HH (a, b, c, d, buffer[ 5], S31, 0xfffa3942); // 33 
	HH (d, a, b, c, buffer[ 8], S32, 0x8771f681); // 34 
	HH (c, d, a, b, buffer[11], S33, 0x6d9d6122); // 35 
	HH (b, c, d, a, buffer[14], S34, 0xfde5380c); // 36 
	HH (a, b, c, d, buffer[ 1], S31, 0xa4beea44); // 37 
	HH (d, a, b, c, buffer[ 4], S32, 0x4bdecfa9); // 38 
	HH (c, d, a, b, buffer[ 7], S33, 0xf6bb4b60); // 39 
	HH (b, c, d, a, buffer[10], S34, 0xbebfbc70); // 40 
	HH (a, b, c, d, buffer[13], S31, 0x289b7ec6); // 41 
	HH (d, a, b, c, buffer[ 0], S32, 0xeaa127fa); // 42 
	HH (c, d, a, b, buffer[ 3], S33, 0xd4ef3085); // 43 
	HH (b, c, d, a, buffer[ 6], S34,  0x4881d05); // 44 
	HH (a, b, c, d, buffer[ 9], S31, 0xd9d4d039); // 45 
	HH (d, a, b, c, buffer[12], S32, 0xe6db99e5); // 46 
	HH (c, d, a, b, buffer[15], S33, 0x1fa27cf8); // 47 
	HH (b, c, d, a, buffer[ 2], S34, 0xc4ac5665); // 48 
	
	// Round 4 
	II (a, b, c, d, buffer[ 0], S41, 0xf4292244); // 49 
	II (d, a, b, c, buffer[ 7], S42, 0x432aff97); // 50 
	II (c, d, a, b, buffer[14], S43, 0xab9423a7); // 51 
	II (b, c, d, a, buffer[ 5], S44, 0xfc93a039); // 52 
	II (a, b, c, d, buffer[12], S41, 0x655b59c3); // 53 
	II (d, a, b, c, buffer[ 3], S42, 0x8f0ccc92); // 54 
	II (c, d, a, b, buffer[10], S43, 0xffeff47d); // 55 
	II (b, c, d, a, buffer[ 1], S44, 0x85845dd1); // 56 
	II (a, b, c, d, buffer[ 8], S41, 0x6fa87e4f); // 57 
	II (d, a, b, c, buffer[15], S42, 0xfe2ce6e0); // 58 
	II (c, d, a, b, buffer[ 6], S43, 0xa3014314); // 59 
	II (b, c, d, a, buffer[13], S44, 0x4e0811a1); // 60 
	II (a, b, c, d, buffer[ 4], S41, 0xf7537e82); // 61 
	II (d, a, b, c, buffer[11], S42, 0xbd3af235); // 62 
	II (c, d, a, b, buffer[ 2], S43, 0x2ad7d2bb); // 63 
	II (b, c, d, a, buffer[ 9], S44, 0xeb86d391); // 64 
	
	state[0] += a;
	state[1] += b;
	state[2] += c;
	state[3] += d;
	

	memset(buffer,0,sizeof (buffer));  
}

/**
 * generate md5 hash
 *
 * @param digest	16 byte hash
 *
 */

void secure::md5::final (unsigned char digest[16])
{
	static unsigned char PADDING[64] =  {
											0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
											0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
											0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
										};

	unsigned char bits[8];
	unsigned int index, padLen;

	// Save number of bits 
	encode (bits, m_count, 8);

	// Pad out to 56 mod 64.

	index = static_cast<unsigned int>((m_count[0] >> 3) & 0x3f);
	padLen = (index < 56) ? (56 - index) : (120 - index);
	
	update (PADDING, padLen);

	// Append length (before padding)
	update (bits, 8);

	// Store state in digest 
	encode (digest, m_state, 16);

	// Zeroize sensitive information.
	
	reset();
}

///// argconvert

/**
 * constructor of formated arglist
 *
 * @param format formatstring
 * @param ... values
 *
 */

argConvert::argConvert(const char *format,...)
{
	va_list ap;
	va_start(ap, format);
	vsnprintf(tStr,m_maxParameterStringlengt, format,ap);
	va_end(ap); 
}

/**
 * return the c string
 *
 * @return string
 *
 */

argConvert::operator char*()
{
	return reinterpret_cast<char*>( &tStr );  
}

/**
 * return the std string
 *
 * @return string
 *
 */

argConvert::operator std::string()
{
	return std::string(tStr);  
}



}}
