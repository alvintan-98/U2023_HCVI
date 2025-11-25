/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveValidator.h
\par        Project:
               Multiwave
\brief      Validator
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_VALID_T_H
#define MULTIWAVE_8_VALID_T_H

//std
        
#include <set>
#include <typeinfo>


#ifndef DOXYGEN_SHOULD_SKIP_THIS	

namespace multiwave{
namespace extended{

class abstractValid
{ 
	public:
			abstractValid() ;
			virtual ~abstractValid();
			
			const char *getParameter();
			void setParameter(const char *parameter);
			
			void incInitCount();
			void forbid();
			
				
			virtual void valueWrite();
   			virtual void valueRead();
				
			unsigned int getInitCount();
			bool isForbidden();
			
	private:
	       
			const char		*m_parameter;
			unsigned int	m_initForbitData;	// $0001 CCCC CCCC CCCC
			
};

class validInterface
{
	public:		validInterface()			{}
				virtual ~validInterface() 	{}
				virtual const std::type_info &type() = 0; 				// get type of template

				virtual bool compare(validInterface *second) = 0;	// virtual to compare in templates
};
 
template <typename C_TYPE,class C_VAILD = abstractValid> class valid : public validInterface
{
	public:	valid(const char *parameter = 0) // constuct
		  	{
				m_valid.setParameter(parameter);	
	     	}
			
			valid(C_TYPE v)  // constuct
			{
				m_valid.setParameter(0);
				
				m_value = v;			sendWrite();
			}  
			
			virtual ~valid()  
			{
			}
			
			// set data by value
			
			const valid& operator= (const C_TYPE& value)
			{
				m_value = value;		sendWrite();
				return *this;  
			}
			
			// read data by value
			
			operator C_TYPE() 
			{
				sendRead();
				
				return m_value;
			}
			
			// operator cast to sublcass
			
			operator C_VAILD*()	
			{
				return &m_valid;
			}
			
			virtual const std::type_info &type()
			{
				return typeid(C_TYPE);
			}  
			
			bool compare(validInterface *second) 
			{
				return m_value < static_cast<valid*>(second)->m_value;
			} 
			
			// +-*/ operator single and double arguments
			
			const valid operator+(C_TYPE v)
			{
				valid rValid(*this);
				rValid = ( static_cast<C_TYPE>(rValid) ) + v;
				
				return rValid;
			} 
			
			const valid operator-(C_TYPE v)
			{
				valid rValid(*this);
				rValid = ( static_cast<C_TYPE>(rValid) ) - v;
				
				return rValid;
			} 
			
			const valid operator*(C_TYPE v)
			{
				valid rValid(*this);
				rValid = ( static_cast<C_TYPE>(rValid) ) + v;
				
				return rValid;
			} 
			
			const valid operator/(C_TYPE v)
			{
				valid rValid(*this);
				rValid = ( static_cast<C_TYPE>(rValid) ) - v;
				
				return rValid;
			} 
			
			friend valid operator+(C_TYPE value, valid & source)
			{
				return source + value;
			}
			
			friend valid operator-(C_TYPE value, valid & source)
			{
				return source + value;
			}
			
			friend valid operator*(C_TYPE value, valid & source)
			{
				return source + value;
			}
			
			friend valid operator/(C_TYPE value, valid & source)
			{
				return source + value;
			}

	private:
		
			inline void sendRead()
			{
				m_valid.valueRead();
			}
			
			inline void sendWrite()
			{
				m_valid.incInitCount();
				m_valid.valueWrite();
			}
			
			C_VAILD	m_valid;
			C_TYPE	m_value;
			
};     

}} // namespaces

#endif /* DOXYGEN_SHOULD_SKIP_THIS */

#endif
