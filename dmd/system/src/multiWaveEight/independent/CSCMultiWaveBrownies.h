/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveBrownies.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2008-06-24 10:18:09 +0200 (Tue, 24 Jun 2008) $
\version    1.0
\par        $Revision: 3732 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_BROWNIES_H
#define MULTIWAVE_8_BROWNIES_H

// stc

#include <string.h>
#include <stdarg.h>
#include <stdio.h>

// std

// GCC 4.4 throws deprecation error on hash_set and recommends to use
// unordered_set instead.
#include <tr1/unordered_set>

#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// diamond


// mw

namespace multiwave{
namespace extended{

// validator

class validInterface;
class validator
{
	public:     validator();
				~validator();
				
				typedef enum 
				{
					UNINITIALIZED_VALUES	= 1<<0,
					DUPLICATED_VALUES		= 1<<1,
					
					CHECK_ALL				= 0xffffffff
				
				} checkTypes_t;
				
				bool check(checkTypes_t);
		
				void add(validInterface *);
				void remove(validInterface *);
				
				void enable();
				void disable();
				
				bool isEnabled();
				
				void clear();	// remove all 

				unsigned int size();

		private:
				
				bool m_enable;
				
				typedef std::set<validInterface*> 	validVector_t;
				typedef validVector_t::iterator		validVectorIt_t;
				validVector_t m_validVector;
};

// extended algorithm

class argConvert
{
	public:	argConvert(const char *format,...);
			
			operator char*() ;
			operator std::string();
			
	private:
		
			static const unsigned int  m_maxParameterStringlengt = 4096;
			char tStr[m_maxParameterStringlengt];		
};

// sector

template <typename T_TYPE, const unsigned int T_CNT> class sector
{
	public:    sector()
			{
			}

			sector(T_TYPE value)
			{
				fill(value);
			}

			sector(const T_TYPE data[T_CNT])    // no secure
			{
				copy(&data);
			}
	
			~sector()
			{
			}    

			inline void operator =(const T_TYPE data[T_CNT])    // no secure
			{
				copy(&data);
			}

			inline T_TYPE &operator [](unsigned int i)
			{
				if(i < T_CNT)
				{
					return m_data[i];
				}
				else
				{    
					std::cerr << "sector: Warning out of Range (" << i << " >= " << T_CNT << ")" << std::endl;
	
					static T_TYPE unknown;
					return unknown;
				}
			}

			inline T_TYPE &first()
			{
				return m_data[0];
			}

			inline T_TYPE &last()
			{
				return m_data[T_CNT-1];
			}
	
			inline unsigned int size()
			{
				return T_CNT;
			}

			inline void fill(T_TYPE value)
			{
				unsigned int count = T_CNT;
				while(count--)
				{
					m_data[count] = value;
				}
			}

	private:

			inline void copy(const T_TYPE *data[T_CNT])
			{
				unsigned int count = T_CNT;
				while(count--)
				{
					m_data[count] = (*data)[count];
				}
			}

			T_TYPE    m_data[T_CNT];
};

template <typename T_TYPE> class sector<T_TYPE,0>     // avoid sector<...,0>
{
	public:		~sector()	{}
    private:   	sector()	{}
};

// secure

class secure
{
	public:	~secure();
			
			typedef enum
			{
				CRC16,
				MD5
				
			} secure_type_t;
			
			static std::string calculate(unsigned char* data, unsigned int length,secure_type_t type);
			
	private:
	
			secure();
	
			class calculateAbstract
			{
				public:
                                                virtual ~calculateAbstract() {}

						virtual std::string calculate(unsigned char* data, unsigned int length) = 0;
			};
	
			class md5 : public calculateAbstract 
			{
				public:		md5();
							virtual ~md5();
							

							virtual std::string calculate(unsigned char* data, unsigned int length);

							void reset();
							void update (unsigned char *input,unsigned int inputLen);
							void decode (unsigned int *output,unsigned char * input,unsigned int len);
							void encode (unsigned char *output,unsigned int* input,unsigned int len);
							void transform (unsigned int *state, unsigned char block[64]);
							void final (unsigned char digest[16]) ;
							
							unsigned int m_state[4];                                  
							unsigned int m_count[2];       
							unsigned char m_buffer[64];                        
			};
			
			class crc16 : public calculateAbstract 
			{
				public:		crc16();
							virtual ~crc16();
							
							virtual std::string calculate(unsigned char* data, unsigned int length);
							
				private:	static const unsigned short crc16Table[256];	
			};

};	

// cstringContainer to manage frees

class cstringContainer
{
	public:	  	cstringContainer(bool autoDelete = true);
				~cstringContainer();

				char* throughDup(char* source);
				char* through(char* source);
				
				void setAutoDelete(bool autoDelete = true);
				
	private:	struct eqString
				{
					bool operator()(char* s1,char* s2) const
					{
						return strcmp(s1, s2) == 0;
					}
				};	
				typedef std::tr1::unordered_set<char*, std::tr1::hash<char*>, eqString> 	stringHash_t;


				typedef stringHash_t::iterator											stringHashIt_t;
				
				stringHash_t	m_stringHash;
				
				bool m_autoDelete;
};

// split vector in max parts

template<typename C_DATA> std::vector<C_DATA> vector_part_max(C_DATA iVector,unsigned int part)
{
	std::vector<C_DATA> rVector;
	
	if(part)
	{
		unsigned int iSize = iVector.size();
		unsigned int vDiv  = iSize / part;
		unsigned int vMod  = iSize % part;
		unsigned int vPos = 0;
		
		for(unsigned int i = 0;i < vDiv;i++)
		{
			C_DATA tVector;
			
			for(unsigned int j = 0;j < part; j++,vPos++)
			{
				tVector.push_back( iVector[vPos] );
			}
			
			rVector.push_back( tVector );
		}

		if(vMod)
		{
			C_DATA tVector;
			
			for(unsigned int j = 0;j < vMod; j++,vPos++)
			{
				tVector.push_back( iVector[vPos] );
			}
			
			rVector.push_back( tVector );
		}
	}
	
	return rVector;
}

// vector_add, add vectors 

template<typename C_DATA> void vector_add(std::vector<C_DATA> &dest,std::vector<C_DATA> &source)
{
      for(typename std::vector<C_DATA>::iterator it = source.begin();it != source.end();++it)
	  {
		 	dest.push_back(*it);
      }
}

// vector_to_set, convert vector to a set (remove duplicates) 

template<typename C_DATA> void vector_to_set(std::set<C_DATA> &dest,std::vector<C_DATA> &source)
{
      for(typename std::vector<C_DATA>::iterator it = source.begin();it != source.end();++it)
	  {
		 	dest.insert(*it);
      }
}
	
// variants

class variant
{
	public:	
			
			typedef enum
			{
				t_ccharp,
				t_char,
				t_uchar,
				t_short,
				t_ushort,
				t_int,
				t_uint,
				t_long,
				t_ulong,
				t_longlong,
				t_ulonglong,
				t_float,
				t_double,
				t_voidp,
				t_bool,
				t_stdstring,
				t_unkonwn
				
			} vu_type;

			variant();

			variant(const char* a);
			variant(char a);
			variant(unsigned char a);
			variant(short a);
			variant(unsigned short a);
			variant(int a);
			variant(unsigned int a);
			variant(long a);
			variant(unsigned long a);
			variant(long long a);
			variant(unsigned long long a);                             
			variant(float a);
			variant(double a);
			variant(void* a);
			variant(bool a);
			variant(std::string a);

			vu_type type() ;
			const char *typeAsString();
			std::string valueAsString();
			void fromString(variant::vu_type, std::string indata);

			const variant& operator= (const char*& a);
			const variant& operator= (const char* a);
			const variant& operator= (char a);
			const variant& operator= (unsigned char a);
			const variant& operator= (short a);
			const variant& operator= (unsigned short a);
			const variant& operator= (int a);
			const variant& operator= (unsigned int a);
			const variant& operator= (long a);
			const variant& operator= (unsigned long a);
			const variant& operator= (long long a);
			const variant& operator= (unsigned long long a);
			const variant& operator= (float a);
			const variant& operator= (double a);
			const variant& operator= (void* a);
			const variant& operator= (bool a);
			const variant& operator= (std::string a);
		
			operator const char*();
			operator char();
			operator unsigned char();
			operator short ();
			operator unsigned short ();
			operator int ();         
			operator unsigned int ();
			operator long ();
			operator unsigned long ();
			operator long long ();
			operator unsigned long long ();
			operator float ();
			operator double ();
			operator void*();
			operator bool();
			operator std::string();
			
	private:
			union vu_data
			{
				const char*			vu_ccharp;
				char 				vu_char;
				unsigned char 		vu_uchar;
				short 				vu_short;
				unsigned short 		vu_ushort;
				int 				vu_int;
				unsigned int		vu_uint;
				long 				vu_long;
				unsigned long		vu_ulong;
				long long 			vu_longlong;
				unsigned long long 	vu_ulonglong;
				float 				vu_float;
				double 				vu_double;
				void* 				vu_voidp;
				bool				vu_bool;
			};
			
			// types with construct
			
			std::string			vu_stdstring;
			
			
			
			vu_data	m_data;
			vu_type	m_type;
};

// store

template <class C_TYPE,class C_DATA> class typed_class
{
	public:		typed_class(C_TYPE t,C_DATA a) : m_t(t), m_a(a), m_e(false)	{}
				typed_class() : m_e(true) {}	
				
				C_TYPE type()		{	return m_t;		}
				
				operator C_DATA&()	{	return m_a;		}
				operator C_DATA()	{	return m_a;		}
				operator C_DATA*()	{	return &m_a;	}
				
				operator typed_class*()		// no copy with * anymore
				{
					return m_e?NULL:this;
				}
				
	
	private:	C_TYPE 	m_t;
				C_DATA 	m_a;
				bool    m_e;
};

// version 

template <class C_PARAMETER,class C_VERSION_0,class C_VERSION_1 = C_VERSION_0, class C_VERSION_2 = C_VERSION_1,class C_VERSION_3 = C_VERSION_2, class C_VERSION_4 = C_VERSION_3, class C_VERSION_5 = C_VERSION_4, class C_VERSION_6 = C_VERSION_5, class C_VERSION_7 = C_VERSION_6,class C_VERSION_8 = C_VERSION_7,class C_VERSION_9 = C_VERSION_8,class C_VERSION_10 = C_VERSION_9> class version_cast
{
	public:		version_cast(unsigned int version,C_PARAMETER *parameter)
				{
					m_version   = version;
					m_parameter = parameter;
				}
				
				~version_cast()
				{
				}
				
				operator C_VERSION_0*()
				{
					C_VERSION_0 *vp;
				
					switch(m_version)
					{
						case 0:		vp = new C_VERSION_0(m_parameter);break;
						case 1:     vp = new C_VERSION_1(m_parameter);break;
						case 2:     vp = new C_VERSION_2(m_parameter);break;
						case 3:		vp = new C_VERSION_3(m_parameter);break;
						case 4:     vp = new C_VERSION_4(m_parameter);break;
						case 5:     vp = new C_VERSION_5(m_parameter);break;
						case 6:     vp = new C_VERSION_6(m_parameter);break;
						case 7:     vp = new C_VERSION_7(m_parameter);break;
						case 8:     vp = new C_VERSION_8(m_parameter);break;
						case 9:     vp = new C_VERSION_9(m_parameter);break;
						case 10:    vp = new C_VERSION_10(m_parameter);break;
						
						default:	vp = NULL;
					}
					
					return vp;
				}
				
	private:	unsigned int 				m_version;
				C_PARAMETER					*m_parameter;
};

//********************************************************************//

template <class A ,class T = const char*> class rtyped_class
{
	public:		rtyped_class(A a,T t) : m_t(t), m_a(a), m_e(false)	{}
				rtyped_class() : m_e(true) {}	
				
				T type()		{	return m_t;		}
				
				operator A&()	{	return m_a;		}
				operator A()	{	return m_a;		}
				operator A*()	{	return &m_a;	}
				
				operator rtyped_class*()		// no copy with * anymore
				{
					return m_e?NULL:this;
				}

	private:	T 		m_t;
				A 		m_a;
				bool    m_e;
};
  
template<typename ENUM_TYPE> inline bool checkEnumerations(rtyped_class<ENUM_TYPE,const char*> *list,const ENUM_TYPE &check)
{
	while(rtyped_class<ENUM_TYPE> *element = *list++)
	{
		if( ( static_cast<ENUM_TYPE&>( *element )) == check )
		{
			return true;
		} 
	}
	
	return false;
}

template<typename ENUM_TYPE> std::string getEnumerationNames(rtyped_class<ENUM_TYPE,const char*> *list)
{
	std::string enumerationNames = "";
	
	while(rtyped_class<ENUM_TYPE> *element = *list++)
	{
		enumerationNames += element->type();
		enumerationNames += " ";
	}

	return enumerationNames;
}

}}

#endif
