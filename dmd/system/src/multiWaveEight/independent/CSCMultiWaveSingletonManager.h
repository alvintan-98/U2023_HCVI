/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveSingeltonManager.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-03-27 14:26:23 +0200 (Mon, 27 Mar 2006) $
\version    1.0
\par        $Revision: 592 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_SINGELTON_MANAGER_H
#define MULTIWAVE_8_SINGELTON_MANAGER_H

#include <set>

namespace multiwave{
namespace extended{

class singeltonAbstract;
class singeltonManager
{
	friend class singeltonAbstract;
	
	public:
			~singeltonManager();
			static singeltonManager *getInstance();
			
	protected:
			
			void add(singeltonAbstract *);
			void remove(singeltonAbstract *);
			
	private:
			singeltonManager();
			
			typedef std::set<singeltonAbstract*>			singeltonAbstractVector_t;
			typedef singeltonAbstractVector_t::iterator		singeltonAbstractVectorIt_t;
			
			singeltonAbstractVector_t m_singeltonAbstractVector;
};

class singeltonAbstract
{
	public:		singeltonAbstract();
				virtual ~singeltonAbstract();
};
		
}} // namespace

#endif
